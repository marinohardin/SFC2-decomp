# The build interface

What a program that builds on this decompilation may rely on. A native port pins this repository
as a git submodule and reads only what this file lists. Anything else may change without notice.

A change to anything below is made in two steps: first a pull request here that raises the format
version and says what changed, then the consumer's pull request that moves its pin and adapts.

## Format version

`18`, the only line of the file `INTERFACE_VERSION` at the root of this repository. A consumer
reads it and stops with an error on a version it does not know.

## Source

- **Source root:** `op/`, with every include path relative to it. `eaw/` is never part of this
  interface until this file says otherwise.
- **Units:** `op/UNITS.tsv` (one row per translation unit: unit, first and last address, function
  count, evidence, compile profile, header). `evidence` is one of `assert-path`, `sdk-member`,
  `class`, `marker` and `page` (`op/README.md`).
- **Compile profiles:** `harness/units.json`; a unit is compiled exactly as
  `harness/lib/source.py` `compile_unit` compiles it.
- **Guest mode:** `op/port/types.h` compiles `op/` source in a consumer's guest mode when
  `SFCOP_GUEST` is defined, through `op/port/guest.h`; under VC6 neither is seen.
- **The compiler:** the container `toolchain/` builds (`toolchain/build-image.sh`), with its
  version in `toolchain/VERSIONS.md`, run through `toolchain/bin/cl`, `toolchain/bin/link` and
  `toolchain/bin/msvc-run`.
- **Mission script DLLs:** `toolchain/build_scr.sh <srcdir> <out.scr>` builds one with the same
  container.
- **Harness library:** `harness/lib/paths.py`, `coff.py`, `funcs.py`, `target.py`, `matched.py`,
  `claims.py` and `source.py`, imported by a consumer's build to find, compile and read units as
  the harness does.

## Claims

- **`op/manifest.tsv`:** one row per claimed function of the Orion Pirates executable (module
  `STARFLEETOP`): `address` (hex, 8 digits), `size` (bytes), `symbol`, `source` (relative to
  `op/`), `modes`, `decorated`.
- **The `size` column** is the size `ghidra/exports/functions.csv` records for the address, not
  the size of the compiled function. It leaves out a function's catch funclets, which have rows of
  their own there, and the return path after them, which has none; it can also stop short of an
  inline jump table. A `vc6` function with a `catch` handler therefore compiles to more bytes than
  its row says: 0x006169e0 has `size` 136, and 192 bytes were compared. The `size` of an entry in
  `analysis/results/matched_set.json` is the number of original bytes compared.
- **The `decorated` column** (last; the columns before it keep their positions and meanings): the
  decorated (mangled) symbol the claim compiles to, such as `??1?$tQuery@VtServCharacter@@@nDatabase@@UAE@XZ`,
  exactly the symbol the harness finds the claim's compiled function by. It is the `symbol` of
  the row of `analysis/symbols/STARFLEETOP.tsv` whose `symbol_evidence` is `claim` for the
  address, copied at the time `tools/manifest.py` runs (that table is not part of this
  interface). It is empty where the table has no such row: the claim has no recorded compiled
  symbol (the initializer, registration and destructor claims of a global object, say). A
  consumer takes the symbol of a claim from this column and prefers it to deriving one from a
  listing line or from `ghidra/exports/functions.csv`, which fails for some claims (an inline
  function whose `{` opens on its own line); it falls back to deriving only when the cell is
  empty.
- **Modes:**
  - `vc6`: the function is byte-exact with the original; a consumer may link its compiled object in
    place of the original's code;
  - `vc6 guest`: as `vc6`, and the consumer may also call it through its guest table;
  - `partial`: claimed and scored, not exact; a consumer keeps the original's code for it;
  - `stub`: compiled, never scored; a consumer keeps the original's code.
- **The guest table:** `python3 tools/manifest.py --only-override --override <path>` writes the
  consumer's C++ table of guest entry points from the same annotations. This repository commits no
  copy.

## x86 assembly

A few functions of the original are x86 assembly, not C++: vector routines for one maker's
processors, locks, and the parts of Microsoft's runtime library that are linked into the game. They
are kept here as exact assembly. No other processor runs it, so **a port to another processor
replaces every one of them**. This repository holds no C++ version of them.

Find them in either of two ways. The list is the longer one: it also names the routines that have no
code here yet. `tests/test_x86_assembly.py` fails when the two or the code disagree:

- **Search for the marker:** `grep -rn "X86-ASSEMBLY" op`. Each function, and each inline helper, has
  above it the line `// X86-ASSEMBLY: a port to any other processor must replace this function.`
  (or `helper.`), then what it does, what goes in and out and by which registers, what it changes,
  the instructions it uses, and what to replace it with, in words for a reader who knows no assembly.
- **Read the list:** `op/X86_ASSEMBLY.tsv`, one row each: `address` (or `helper`), `name`, `file`
  (relative to `op/`, or `not written yet`), `group`, `instruction set`, `does`, `replace with`. Lines
  starting with `#` are comments; the first other line names the columns.

A port replaces them in its own tree, never here:

- **A function the row says to replace with "nothing":** the port's build leaves it out. Many of the
  library's functions are only helpers of others and go away with them, and the C++ exception routines
  come with the port's own compiler.
- **Any other function:** the port's build leaves the original out and supplies its own function with
  the same name and parameters. The file it stands in usually holds C++ functions as well, so what is
  left out is the function, not the file.
- **An inline helper** is in the C++ file that uses it: the port gives that file its own version.

Four things to know:

- A `Layout:` line marks a function that jumps by a short distance into a neighbour, or into the
  middle of one. It works only with that neighbour where the original has it: a consumer that links
  the compiled objects on x86 takes all the functions the line names, in the original's order, or
  none of them.
- A function whose `In:` line names registers does not follow the C calling convention. It is not to
  be called from C++ or through the guest table, whatever its mode in the manifest.
- `memcpy` (0x007365b0) and `memmove` (0x00736e90) hold tables of the original's own addresses, so they
  run only where the original has them. Both are unclaimed. Even a consumer for x86 must not link
  them from the compiled objects; it uses the original's bytes or another `memmove` for both.
- The x87 unit calculates with its own precision. Another mathematics library may give a result that
  differs in the last digit, which matters where two machines must agree.

A row whose function has no `// FUNCTION:` line (`Unclaimed` in its comment) is not in the manifest.

**Is the list complete?** For Microsoft's runtime library, yes. Every object of the compiler's library
records whether the assembler or the compiler made it. Each one the assembler made was compared with the
executable, and so was each compiled one that holds assembly; every routine found there has a row.
Two things are still open:

- **48 rows have `not written yet` for the file.** The original has these routines, but there is no
  code for them under `op/` so far, so searching for the marker does not find them. The row says what
  a port must do about each. The word goes away when the function is written.
- **The game's own code** has rows for all the assembly known in it. A search of the whole executable
  for instructions the compiler does not write by itself found no more. Functions that are not yet
  exact in C++ could still hide assembly made only of ordinary instructions; should one turn up, it
  gets a marker and a row like the others.

## Symbols and results

- `ghidra/exports/functions.csv`: every function of the executable, with address, size and name.
- `analysis/results/matched_set.json`: the best score of every claimed function, and whether it is
  exact.
- `analysis/results/StarFleetOP_2552_sdklib_*.tsv`: the SDK library matches.
- `analysis/results/retail_hashes.sha256`: the hashes of the retail files every tool checks.

## Install and progress tools

- `analysis/results/install_manifest.tsv`, written by `tools/install_manifest.py INSTALL`: one
  line per file of the game's run-time import set, with its size and SHA-256.
- `tools/install_scan.py DIR`: lists the visibly damaged files of an install; exits 1 when it
  finds one.
- `scripts/progress.py --lifter DIR`: counts code a consumer's lifter covers as lifted; without
  it nothing is lifted.

## Version history

- `18`: the units around the delayed results of `Switch/AsyncDataHandler.cpp` follow corrected names:
  0x00719990 and 0x00719a70 are members of the class whose constructor is 0x007197c0, not the SDK's
  `tOptex::Enter` and `Leave`. `unsorted/fn_007197C0.cpp` takes them and the functions of
  `unsorted/fn_00719AD0.cpp`, which is gone; `unsorted/tOptex.cpp` keeps 0x0070ee80, and the functions
  after it, 0x0070eef0 to 0x0070ef90, are in the new `unsorted/fn_0070EEF0.cpp`. All have the
  `sdk-release` profile; `harness/units.json` and `op/manifest.tsv` follow. A consumer that links the
  object of a unit takes the new unit from `op/UNITS.tsv`.
  Five more rows changed. In the function list, 0x00443409 is unnamed (it held the name of a class of
  Microsoft's library), and 0x00672a10 and 0x00672a30 are `tQBoxRectListEx`'s deleting destructor and
  destructor, not an SDK file class's; 0x00672a10 is newly claimed. In `op/manifest.tsv`, 0x00683590 and
  0x00720ee0 are members of helper classes with address names, not of `std::map`, and have new symbols.
- `17`: the function list gains the code that lay between its rows (`analysis/results/function_corrections.tsv`
  gives each row and the reason): 2,660 functions, most of them pieces the compiler writes for a global
  object (initializer bodies, `atexit` registrations and destructors), unnamed and unclaimed. 15 rows
  that were pieces of a function or filler are gone; 0x0040ac19, 0x0040ac4a, 0x0040ac84, 0x0040acb6 and
  0x0040ad0b of them were claimed as partials, and their code is in 0x0040ab74. 66 rows have a new size.
  No file under `op/` is renamed: the new functions belong to the units beside them, whose ranges in
  `op/UNITS.tsv` grow. A consumer that takes a function's extent from the list, or treats the space between
  rows as data, reads the new list.
- `16`: new: `op/X86_ASSEMBLY.tsv` and the `X86-ASSEMBLY` marker, which list and mark every function
  and inline helper written in x86 assembly ("x86 assembly" above). 84 functions of Microsoft's runtime
  library are newly claimed, under their original names where C++ allows them, among them `strlen`,
  `strcpy`, `strcat`, `memset`, `memcmp`, `memchr`, `strchr`, `strrchr`, `strstr`, `strncpy`, `strncmp`,
  `_ftol` the 64-bit arithmetic (`_alldiv`, `_allrem`, `_allmul`, `_allshr`, `_aulldiv`), and `sin`, `cos`,
  `tan`, `asin`, `atan`, `sqrt`, `pow` and `log10`. The list is complete for that library; 48 of its rows have no code under `op/` yet, and what it cannot promise
  for the game's own code is said above. Nine functions have their original names instead of placeholders:
  0x0062b2da and 0x00735cf0, 0x00735e7b, 0x00735eaf, 0x00735eb6, 0x00735ebd, 0x00735f0c, 0x00735f42 and
  0x00735f96; a consumer that calls one by its old symbol follows it. A consumer for x86 that links the
  compiled objects together with a C library of its own now has names such as `strlen` twice, and
  leaves one of them out; it needs no other change for these.
  A fourth compile profile, `plain-release`, holds for the two units from `0x0062aa30` to `0x0062b550`, the
  vector routines and the processor check: the flags of `sdk-release` with `/Od /Gy` for `/O2`
  (`toolchain/calibration/vector_routines.md`). A consumer that takes each unit's profile from
  `harness/units.json` needs no change for it. 18 functions of these units are newly claimed.
  The function list has 44 rows less and six more, all in the runtime library: the pieces of routines it cut
  are joined, wrong sizes are right, and six missing starts are added
  (`analysis/results/function_corrections.tsv` gives the reasons). None of the rows that went was claimed.
  Seven units under `unsorted/` go with them: `switchD_007365e5.cpp`, `fn_0073672D.cpp`, `switchD_00736767.cpp`,
  `switchD_00736ec5.cpp` and `switchD_00737047.cpp` held nothing else, and the functions of
  `fn_007368B5.cpp` and `fn_00737195.cpp` are in `fn_00736000.cpp` and `fn_00737000.cpp`.
  In the source, the calls of `sin` and `cos` were the wrong way round, and are corrected: 0x00737fa4 is `sin`
  and 0x007381c4 is `cos`. A consumer that supplied its own functions under the old names, `_fn_00737fa4` for
  sine and `_sin` for cosine, swaps them. `asin`, `atan`, `pow` and `exp` have their own names too, in
  place of `fn_007392a4`, `fn_007395f4`, `fn_00739769` and `fn_00739f20`.
  `strcpy` (0x007364c0) and `strcat` (0x007364d0) replace `fn_007364c0` and `fn_007364d0` in the 54 files that
  call them; they are C functions now (`_strcpy`, `_strcat`) and return their first argument.
- `15`: the function list is corrected again (`analysis/results/function_corrections.tsv` gives the
  reasons): 0x0040f868, 0x0040f86c, 0x005f4444, 0x0061236d and 0x006f2860 are not functions and are gone,
  and 0x0040f15a, 0x005f4429, 0x00611f90 and 0x0073a18d have their full or right size. 0x0040f86c was
  the only claimed one of the five, a stub, so it leaves `op/manifest.tsv` too. Four rows of `op/UNITS.tsv`
  get another range or count; no unit is added, renamed or removed. 27 claimed functions have another
  `decorated` symbol, because their name, class or signature was wrong; compare the column to find them.
  Among them, ten that were free functions are now members, and their mode goes from `vc6` to
  `vc6 guest`: 0x00416c58, 0x0045b6ec, 0x004828ad, 0x00500306, 0x00522e6d, 0x0052cf9c, 0x0052d0f5,
  0x0052d203, 0x0052d224 and 0x006183a0. Three are now members or specializations of a library template and
  go from `vc6 guest` to `vc6`: 0x00406355, 0x0040683e and 0x0055d1a4. `__Getcoll` is now 0x00756fce, and
  0x0074d25a, which had that name, is `__Getcvt`. A consumer that reads all of this from the files needs
  no change beyond the version; one that keeps symbols of its own, or calls one of the last three
  through the guest table, follows them.
- `14`: the function list is corrected (`analysis/results/function_corrections.tsv` gives each row and
  its reason): functions it cut in two are joined, wrong starts and sizes are right, and 502
  ten-byte exception handlers count as `eh-funclet`, not as functions. In `op/manifest.tsv` the
  size of 47 claimed functions changes, and three claimed functions are in a unit with a new name
  (`fn_004F36EF.cpp`, `fn_004FE827.cpp`, `fn_00568F29.cpp`, all under `unsorted/`). 30 units leave
  `op/UNITS.tsv` and 16 are new, all with the `game-release` profile; `harness/units.json` follows.
  Nine claimed functions have another name, and so another `decorated` symbol: 0x00403ff1,
  0x00404034 and 0x00404ece are `std::streambuf`'s `sbumpc`, `_Pninc` and `sputc`; 0x006f6730 and
  0x006f6750 are `tFunctionCallback<long>`'s destructors; 0x007064b0 and 0x00706890 are the
  `erase` and `_Erase` of one map; 0x0071d340 and 0x0071d350 are `tInterlockedType<long>`'s
  destructors. The first three and 0x00706890 are now explicit specializations of a library
  template, which the guest table does not take, so their mode goes from `vc6 guest` to `vc6`.
  0x005f500e and 0x0066f040 are newly claimed, both `partial`. No profile of a claimed function
  changes. A consumer that reads all of this from the files needs no change beyond the version; one
  that keeps symbols of its own, or calls one of those four through the guest table, follows them.
- `13`: 11 files under `Meta/MetaDatabase/StoredProcedures/` get back the rest of their original
  file: 120 claimed functions move there from units under `unsorted/`, and the units they leave
  empty are gone (`analysis/results/unit_evidence.tsv` gives the reason for each run). The rows of
  `op/UNITS.tsv`, the keys of `harness/units.json` and the paths in `op/manifest.tsv` follow. No
  symbol, score or profile of a function changes. A consumer that finds functions by address needs
  no change beyond the version; one that links the object of a unit takes the new unit from
  `op/manifest.tsv`.
- `12`: 212 units under `unsorted/` are named after their class instead of their address
  (`unsorted/fn_00401B2D.cpp` is `unsorted/tFighterSpec_00401B2D.cpp`), as
  `analysis/results/unit_names.tsv` lists. The `unit` column of `op/UNITS.tsv`, the keys of
  `harness/units.json` and the paths in `op/manifest.tsv` follow. No function changes unit, and no
  range, label or profile changes. A consumer that finds functions by address needs no change
  beyond the version; one that names a unit's path takes the new one from `op/UNITS.tsv`.
- `11`: the 57 units of the compiler's runtime library, `0x00735c90` to `0x00757000` and
  `0x0075a650` to `0x0075b000`, change compile profile from `sdk-release` to `game-release`: they
  were built for size (`toolchain/calibration/runtime_library.md`). The `profile` column of
  `op/UNITS.tsv` and `harness/units.json` say so. No profile, unit or column is new, and no claimed
  function is in these units. A consumer that takes each unit's profile from `harness/units.json`
  needs no change beyond the version; one that reads `game-release` as "the game's own code"
  compares the address with `0x0060f600` instead.
- `10`: a third compile profile, `network-release`, for the units from `0x006cdb50` to `0x006f3000`
  (the network library): the flags of `sdk-release` with the compiler `6.5pp`, VC6 SP5 with the
  Processor Pack's code generator (`toolchain/calibration/network_library.md`). The container and
  `toolchain/fetch-native.sh` install it beside `6.4` and `6.5`. A consumer that compiles these
  units rebuilds its container from `toolchain/` (or runs `toolchain/fetch-native.sh`) and passes
  the profile's `compiler` as `MSVC_VERSION`, as `compile_unit` does. One unit is new,
  `unsorted/fn_006CDB50.cpp`, split from `unsorted/fn_006CD000.cpp` where the profile changes.
- `9`: the harness accepts a proven second name of a shared body, additive.
  `harness/second_names.tsv` lists each name with a written proof, `harness/lib/secondnames.py`
  checks every row against the original, and `funcs.add_proven(index, symbol, address, proof)`
  fills a new `FunctionIndex.proven` (symbol -> {address: proof}). `target.build` then accepts a
  relocation to such an address under that symbol, with detail `proven second name`, where it used
  to report a mismatch. A consumer that scores with these modules calls `secondnames.credit(index,
  secondnames.load(paths.SECOND_NAMES), exe, symtab.load_vftables(), paths.SYMBOL_TSVS)` once after
  loading the index and stops on any error it returns, to agree with the harness; one that does
  not behaves as before and scores the callers just below exact. Callers of a shared body can now
  be exact, so their manifest mode can change at a landing; no column changed.
- `8`: the harness compares a function's own catch funclets and the return path after them, where
  it used to stop at the first funclet. `harness/lib/funcs.py`: `FunctionIndex` takes an optional
  third argument, `funclet_parents` (the path `paths.FUNCLET_PARENTS`, new), and has a new method
  `extent(address)`. `harness/lib/target.py`: `build` calls `index.extent`, so an index object that
  is not a `FunctionIndex` needs that method, and `target_length` takes an optional `own_end`. A
  consumer that scores with these modules passes `paths.FUNCLET_PARENTS` to agree with the harness;
  one that does not gets the old range, and scores such a function below exact. Functions with a
  `catch` handler can now be exact, so `vc6` rows appear for them in `op/manifest.tsv`; no column
  or `size` value changed. A consumer that places compiled code by `size` must take the length from
  the compiled object instead ("The `size` column", above).
- `7`: the `evidence` column of `op/UNITS.tsv` has a fifth value, `marker`: an `unsorted/` unit with
  no name evidence whose first function is an object start the executable shows. The map now
  starts a unit at each such start (`op/README.md`, "Object starts"): it grows from 3,353 to 3,626
  units, all under `unsorted/`, and `harness/units.json` gains and drops their entries the same
  way. No claimed function changes unit and no column moved. A consumer that reads only `unit`, `first`, `last` and `profile`
  needs no change beyond the version; one that checks `evidence` against a list of values adds
  `marker`.
- `6`: `harness/lib/funcs.py` gains a folded-name record, additive. `funcs.add_folded(index,
  folded)` (also `FunctionIndex.add_folded(folded)`) fills a new `FunctionIndex.folded`
  ({address: names}): for each address with `folded` rows in the symbol table
  (`analysis/symbols/STARFLEETOP.tsv`, written by `tools/symbols.py fold`), the folded rows'
  symbols and the primary row's, one body the original shares under several names.
  `harness/lib/symtab.py` `load_folded()` reads them. It never changes `known` or `names_at`, so
  no relocation is verified or refused differently and no score moves; `verify.classify_break`
  reads it to class a call through one of those names `folded`. A consumer that classes breaks
  with these modules calls `add_folded` once after loading the index, with
  `symtab.load_folded()`'s result, to agree with the harness; one that does not behaves as before.
  A consumer that only reads the matched set and the manifest needs no change.
- `5`: `analysis/results/retail_hashes.sha256` lists one server kit file where it listed two:
  `SFCOPServer2552_B36/ServerPlatform.exe`, the 2.5.5.2 kit's server, replaces the 2.5.0.0 kit's
  `SFCOPServer/ServerPlatform.exe` and `SFCOPServer/Assets/StarFleetOP.exe`. No tool here reads
  those lines, and the game executable's and the SDK libraries' lines are unchanged; a consumer
  that checks only those needs no change beyond the version.
- `4`: `analysis/results/retail_hashes.sha256` lists a different hash for the SDK's
  `dmp3D_MSVCR.lib`: that of the whole library (4,229,212 bytes, 56 objects). Version `3` listed
  the hash of a copy cut off in its tenth object (848,082 bytes). No other line changed. A
  consumer that checks an SDK against this list now accepts the whole library and refuses the
  cut-off copy; one that reads only the executable's line needs no change beyond the version.
- `3`: `harness/lib/funcs.py` and `harness/lib/target.py` gain a claimed-address rule, additive.
  `FunctionIndex.add_claims(addresses, table)` fills `FunctionIndex.claimed` (symbol -> addresses
  a source claim gives it), and `target.build` accepts a relocation to such an address, with
  detail `claimed address`, where it used to report a mismatch against the symbol's other known
  address. A consumer that scores with these modules calls `add_claims` once after loading the
  symbol table, with the annotated addresses and `symtab.load_table()`'s result, to agree with
  the harness; one that does not behaves as before. A consumer that only reads the matched set
  and the manifest needs no change.
- `2`: `op/manifest.tsv` gains a last column, `decorated`, the decorated symbol each claim compiles
  to (empty where the symbol table has none). No other column moved or changed. Version `1` had
  five columns.
