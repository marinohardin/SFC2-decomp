# harness: the compiler is the judge

Lets a headless Claude Code loop rebuild the game one function at a time, with the pinned VC6
SP4 compiler and objdiff deciding whether it worked. One script judges; hooks keep the agent away
from everything that judges; scores only go up.

| File | What it is |
| --- | --- |
| `build-and-verify.sh <fn>` | The only judge. Compiles the function's unit, diffs it against the original bytes, refuses any score below `matched_set.json`. Read-only |
| `update-matched-set.sh <fn>` | The only writer of the matched set a lane scores against. Takes no score: it verifies the function itself and records an improvement |
| `landing.sh [base]` | The landing step: records every claim's score in the committed `matched_set.json`, writes the near-miss summary `nearmiss.tsv`, then regenerates `op/manifest.tsv` |
| `../analysis/results/matched_set.json` | Best verified score per original function, keyed by original address. Develop's copy; a lane works on its own (see "Lanes commit source only") |
| `../analysis/results/nearmiss.tsv` | The near-miss label of every claimed function left short of exact at the last landing ("Near-miss labels", "The published summary"). Written by `landing.sh` only |
| `../analysis/results/reloc_baseline.tsv` | Known error-class relocations of exact functions that name another symbol than the claim at their target (step 8 of `build-and-verify.sh`) |
| `units.json` | Compile profile per unit of the rebuilt tree (flags, compiler, include order) |
| `queue.py` | Builds and serves the work queue; claims functions; logs attempts; keeps the lane's `difficult_functions.tsv` and `revisit_functions.tsv` |
| `$SFCOP_WORK/harness/lists/<lane>/difficult_functions.tsv` | Functions that had every attempt the stop rule gives without becoming exact, for a human. Outside the repository |
| `$SFCOP_WORK/harness/lists/<lane>/revisit_functions.tsv` | Functions the stop rule ended short of 100% before their full chance, for a later revisit pass (`--revisit`). Outside the repository |
| `$SFCOP_WORK/harness/lists/<lane>/nearmiss_labels.tsv` | The near-miss label of each non-exact function of the lane (`lib/nearmiss.py`). Outside the repository |
| `loop.sh` | The headless loop: one fresh `claude -p` per function |
| `prompts/function.md` | The prompt each session gets |
| `hooks/` | `PreToolUse` guard and `Stop` verifier, plus `settings.fragment.json` to merge |
| `SRC_LAYOUT.md` | Proposed layout of the rebuilt source (`op/`, one file per original unit) |
| `proof/` | The round-trip proofs and their transcripts (`proof/results/`) |
| `lib/`, `tests/` | The Python behind all of the above (stdlib only), and its tests |

Requirements: the `sfcop-msvc6` image (`toolchain/build-image.sh`), objdiff-cli under
`../tools/objdiff/` (`toolchain/calibrate.sh` fetches it), python3, the retail exe under the
main checkout's `reference/` (its hash is checked against `analysis/results/retail_hashes.sha256`
on every run; a missing hash line or another exe stops the run, also with `HARNESS_EXE`, unless
`HARNESS_EXE_UNVERIFIED=1`, which prints a `WARN` line on every run). Generated files go to
`$SFCOP_WORK/harness/` (default `../work/harness/`), never into the repository: per checkout,
`wt-<checkout>-<hash>/` holds objects, listings, targets, the queue and the claim; `shared/`
holds what all loops on the machine share, the attempt log and the claim locks.

The committed matched set is in `analysis/results/`, not here, and the revisit and difficult lists
are not committed at all (see "Lanes commit source only"): `harness/` is a hotspot.

## build-and-verify.sh

```sh
harness/build-and-verify.sh 0x006fc690             # or 006fc690, FUN_006fc690, a name, a mangled name
harness/build-and-verify.sh 0x006fc690 --json      # the same, as JSON (the Stop hook and loop read this)
harness/build-and-verify.sh 0x006fc690 --behavioural
harness/build-and-verify.sh --all                  # re-verify every function in matched_set.json
harness/build-and-verify.sh --all --base origin/develop   # and hold it to the base branch's copy
harness/build-and-verify.sh --all -j 2             # build 2 units at once (default HARNESS_JOBS, else 4)
```

Units build side by side, four at a time by default (`-j N` or `HARNESS_JOBS`). Each build is a
single-threaded compiler in its own container followed by one objdiff per function, so `-j` is
roughly the number of cores a run uses. The output does not depend on it: each unit reports into
its own buffer, and the buffers are printed in unit order. Two lines move: the exe check's
warning comes before the first unit, and an untrusted exe stops the run before any unit builds.
An interrupted run (Ctrl-C) stops the compiles it started, in every worker, and their containers. Each compile runs in its own process group, so a harness stopped by another signal (`kill`, a CI timeout) leaves its running compiles to finish on their own, each within the compile timeout; send it Ctrl-C (SIGINT) instead to stop them.

1. Finds the one source file under the rebuilt tree (`HARNESS_SRC_ROOT`, default `op/`) with
   `// FUNCTION: STARFLEETOP 0x006fc690` on the line before the function (`SRC_LAYOUT.md`).
   That file is the unit, unless it is a header (`.h`, `.inl`): a claim the original wrote in a
   header (an inline destructor's deleting destructor, a part binding in a class body) is
   compiled in the unit `op/UNITS.tsv` assigns to its address, which must include the header,
   directly or through other headers; anything else is an error (`lib/claims.py`, shared with
   `tools/manifest.py`).
2. Compiles that unit with the unit's profile from `units.json`, adding only output paths and
   `/FAs`. The compiler is `toolchain/bin/cl-native` when `toolchain/fetch-native.sh` has
   installed it, else `toolchain/bin/cl` (`HARNESS_COMPILER=docker` or `native` forces one; see
   `toolchain/README.md`, "Native compiler"); `paths.HARNESS_CL` holds the choice. A consumer
   calling `source.compile_unit` without `cl=` gets the image, the compiler of record (the
   scheduled Docker audit checks it). Which compiled function the annotation claims is found by
   symbol first (see "How a claim is found"); the listing's line records tell it only for a
   claim the symbol table has no current symbol for, and for a header claim they are the
   header's line records in the unit's listing. An inline
   destructor's deleting destructor, whose listing may have no line records, is the `??_G` /
   `??_E` whose mangled class is the class named on the definition.
3. Takes the function's original bytes from the exe at the address and size in
   `ghidra/exports/functions.csv` (extended to the rebuilt size when the analysis stopped short,
   never into the next function; trailing `int3`/`nop` padding dropped). A `catch` handler has a
   row of its own there (`Catch@...`), and the return path after it has none, yet both are the
   function's bytes: the funclet rows right after a function whose parent it is
   (`analysis/results/progress/op/eh_funclet_parents.tsv`, read from the original's EH tables) are
   not a next function. A rebuilt function that goes past the size in `functions.csv` is compared
   through the last of them at least (`funcs.FunctionIndex.extent`). `scripts/progress.py` keeps
   counting a funclet once, with its parent.
4. Writes a one-section COFF target object around those bytes whose relocations mirror the
   rebuilt object's (`lib/target.py`). Each relocation's target address in the exe is computed
   from the exe bytes and checked:
   - **ok**: the symbol's address is known (`functions.csv`, the SDK name matches in
     `analysis/results/`, a label inside the function, `__except_list`) and the exe uses it;
   - **unverified**: nothing is known about the symbol, and the function uses one address for it
     consistently, not one known under another name;
   - **mismatch**: a wrong callee or global, an inconsistent use, a field past the end, or a
     floating-point constant (`__real@`) or string literal (`??_C@`) whose bytes in the rebuilt
     object differ from the bytes at the address the exe uses (a wrong value, or a stand-in
     string). A source file name (`__FILE__`) is accepted where the exe holds the same name under
     the original build folder.

   ok and unverified fields are masked so objdiff sees them equal; a mismatch keeps the exe bytes
   and points at a symbol named after the exe address, so objdiff counts it. Identical opcodes
   calling the wrong function therefore do not pass.
   "Past the end" is measured from the original's last byte that is not trailing `int3`/`nop`
   padding, even when the compared bytes keep some padding: objdiff sizes the function without
   it, and a relocation field reaching into it is left out of the target object (objdiff 3.8.3
   never returns on a relocation that runs past the function's end).
   **Claimed addresses.** A symbol is known at the addresses the evidence gives it
   (`functions.csv`, the SDK tables). A relocation naming symbol S that reaches address A is also
   accepted when a `// FUNCTION:` annotation claims A and the symbol table's row for A carries
   exactly S with evidence `claim` (`FunctionIndex.add_claims`, called by `verify.py` once per
   run). This is for a function the executable holds twice: the original's own copy is claimed
   under its own symbol while the evidence knows that symbol only at the SDK library's folded
   copy. The credit is an extra accept only: it is a separate record (`claimed`), never added to
   `known` or `names_at`, so it cannot turn any relocation that passed into a mismatch, and a
   claim under another symbol gives no credit to S. What stops a session claiming an address
   under the wrong symbol to make its callers pass: a `mangled` or `add` row, or a row with
   another symbol, gives no credit (only `claim` rows count, and `tools/symbols.py claim` refuses
   to replace a `mangled` or `add` symbol); an address the evidence already names with another
   mangled symbol gives no credit; each address has one row and so one symbol; and the stand-in
   checks of step 8 still reject a caller naming a claimed address by another symbol. Nothing
   proves the claimed address holds a copy of S's function (the known copy may be folded with
   another function, so no byte-equality test is made), so every credit is listed: `--all` (and
   so `harness/landing.sh`) prints one `claimed address credited` line per pair and writes
   `claimed_credits.tsv` (symbol, claimed address, known addresses, relocations using it) in the
   build folder beside `reloc_breaks.tsv`. **A reviewer reads this list.**
   **Second names of shared bodies.** The original's linker put identical functions at one
   address, so a correct call can reach an address the evidence knows under another name only.
   Such a relocation is accepted (detail `proven second name`) when `harness/second_names.tsv`
   lists the symbol at that address. A row has five cells: `address`, `symbol`, `evidence`,
   `where` and `proof`, and it needs both of these, or the run stops with an error before
   anything is scored:
   - **a written proof** (`proof`, at least 60 characters): how the exe shows that this is the
     function called there, citing at least one other address of the exe it was read from (a
     call, a vftable), or the row is refused;
   - **evidence the harness checks itself on every run** (`lib/secondnames.py`): `vftable`, where
     the slot of the class's own vftable named in `where` (`0x<vftable>+<slot>`) holds the
     address and the exe's type information names that vftable; `sdk-library`, where the SDK
     match table named in `where` lists this very symbol at the address in a label tier; or
     `compiler-library`, for a routine that one object of the compiler's runtime library defines
     under several names: `where` is `<library>:<object>:<size>:<sha256>` of that object's code,
     the bytes at the address must have the hash, and where the library is installed the object
     must define the symbol at the start of that code.
     The library match is the weaker one: a tiny body matches many functions, so the table can
     list unrelated symbols at the same address. It shows only that the name is possible; the
     written proof is what tells it from the others, and the owner judges it.

   A placeholder class is refused, and nothing else changes: the name is not added to the
   evidence, so no relocation that passed can fail, and at any other address the name is judged
   as before. The run prints one `second name credited` line per name used, with its proof;
   `--all` also writes `second_name_credits.tsv` (symbol, address, relocations, proof) and warns
   about a row no call uses. The list is a hotspot file: the owner approves each row, and a lane
   that meets such a call reports it (`SHARED: <address> <both names> <proof>`) and goes on.
   A `folded` row of the symbol table alone still gives no credit. **A reviewer reads this list.**
   **Thread-local variables (`__declspec(thread)`).** Their access is a relocation of type
   `0x0B` (SECREL): the field holds the variable's offset inside the thread-local block. The
   harness turns the exe's field into an address (`tls_start` of the exe's TLS directory, plus the
   field, minus the rebuilt object's addend) and checks it like a DIR32 field: the address of a
   symbol with a known address must equal it, a symbol used for two addresses in one function is a
   mismatch, an address known under another name is a mismatch, and an offset outside the exe's
   thread-local block (raw data plus zero fill) or an exe without a TLS directory is a mismatch.
   A variable whose address is not known stays `unverified`, like any other unnamed global; what
   is then compared is every opcode byte, the field's consistency and its place in the block, not
   a name. Because objdiff refuses an object that holds a type `0x0B` record ("unsupported x86
   implicit relocation") and so scored the whole unit as an error, step 5 hands objdiff copies of
   the rebuilt and the target object in which those records read as DIR32
   (`coff.rewrite_reloc_types`; the target field is masked to the rebuilt addend, as for any
   relocation, so objdiff sees the pair equal). Nothing else changes in the copies, the
   result's `relocs` keep the type `SECREL`, `objdiff_rewrites` counts the records rewritten that belong to this function (both sides: its own relocations in the rebuilt object and in the target object, not the unit's), and
   the report prints a line for each function that has such a relocation.
   **A function that refers to itself** (a recursive call, the address of its own callback) has a
   relocation to its own symbol. The target object points that relocation at the function's
   symbol, as the rebuilt object does, so objdiff sees a relocation on both sides and the pair
   equal; the strict check resolves it as an own-section label (the exe's field must reach this
   function's own address, else it is a mismatch).
5. Runs `objdiff-cli diff` for the score, and a strict byte comparison of the masked bytes.
   **Exact** means objdiff 100% and the strict check equal.
6. Re-scores every other recorded function in the same unit (a header or shared edit can break
   them) and compares all against `matched_set.json`.
7. Refuses a symbol that the exact functions of the run use at two exe addresses (an `ERROR`
   line naming both, exit 2): the native build links one definition per name, so one of them
   names the wrong callee, global or method. Labels, compiler statics and literal constants are
   resolved per unit and compared within one. `--all` checks every recorded function this way.
8. Checks every REL32 / DIR32 relocation of an exact function that reaches a claimed function
   (an address in `matched_set.json`, or one scored in the run) and names another symbol than
   that claim defines (`report_claim_symbols` in `lib/verify.py`). The byte match masks the
   field, so such a call scores exact; whether it matters depends on how a consumer linking the
   exact objects (manifest mode `vc6`) resolves the name, in this order: (1) a definition in
   another input object, by name; (2) the exe's symbol evidence (`functions.csv`, the SDK
   tables), by name; (3) the address the exact caller's original bytes hold for that field;
   (4) otherwise it stops. Each such relocation is of one class (`classify_break`), decided from
   the objects the run built and that evidence:

   | Class | Meaning | Result | What a session does |
   | --- | --- | --- | --- |
   | `other-object` | the caller's symbol is defined in another built object: the consumer binds the call to that body | `ERROR`, exit 2 | declare the callee as its claim does |
   | `other-address` | the evidence names the caller's symbol at another address | `ERROR`, exit 2 | same |
   | `wrong-function` | the evidence names the callee's address, and the caller's symbol is not among those names: the caller names another real function | `ERROR`, exit 2 | same |
   | `folded` | the evidence (functions.csv, the SDK tables, and the symbol table's `folded` rows) gives the target several names, the caller's symbol one of them (bodies the original folded into one address): resolved by name | `WARN`, one summary line, never fails | nothing needed |
   | `stand-in` | the symbol is defined in no other object and the evidence does not place it elsewhere (an invented class or signature): resolved by name or by address | `WARN`, one summary line, never fails | nothing needed; declaring the callee as its claim does removes it |
   | `own-object` | the symbol is defined in the caller's own object (an inline or template instance emitted there) | `WARN`, one summary line, never fails | nothing needed; **unresolved**: whether a consumer binds the call to that local body or to the exe's address is for the consumer's maintainer to say |

   **Two real classes** (`--all` only; `lib/twoclasses.py`, `two_class_breaks` in
   `lib/verify.py`). One case of any class but `folded` (and not already an error) also fails an
   `--all`, for every exact function, whether the target is claimed (the claim's symbol) or not
   (the symbol table's, any evidence, from `report_table_breaks`): the two symbols place the
   function on two different classes or namespaces, and both are real. A scope is real when none
   of its components is a stand-in as the harness already judges one: a placeholder name of
   `lib/standins.py` (`fn_<address>_<Word>`, `c_...`, `<name>_<address>`), a `t...` class no
   evidence knows (`standins.kind_of`), a placeholder of the symbol table's rules (`tObject_<address>`,
   `c_<Class>_Field<N>`, `vfunction<N>`), or any name holding eight hex digits. A free function
   with no namespace is on no class. Everything else stays as it was: a stand-in on either side,
   a different signature on the same class, a free function against a member, and a `folded`
   break warn only. The `ERROR` line names both classes and says what to do in the same pull
   request: call the callee through the header under `op/` that declares it on the table's class
   (named when one declares the class and mentions the function), or, if the caller's class is
   the right one, `python3 tools/symbols.py replace <target> <symbol> --reason ...` (for a claimed
   target: move the claim). Known cases are rows of the relocation baseline below; a row for an
   unclaimed target that is no longer such a break is a `WARN` asking for its removal.

   An error is a line naming the function, the relocation offset, the symbol, the exe address,
   the claimed symbol and the reason. The claim's symbol is the one the run's rebuild of its
   unit defines; a matched-set `symbol` field is only a fallback, because it is rewritten only
   when a score improves and can be stale after a rename. An error against a recorded symbol
   only (a single-function run that did not build the target's unit) is a `WARN` line, and
   `--all`, which rebuilds every claim, decides. A single-function run knows only the objects it
   built, so it can miss a definition in another unit: `--all` is the judge. Targets nothing
   claims (library and CRT code) are not checked. A legitimate case, such as two identical
   functions the linker folded into one address, is listed in the baseline.

   **The relocation baseline** (`analysis/results/reloc_baseline.tsv`, `HARNESS_RELOC_BASELINE`):
   the errors known when the check came in, one row each (`function`, `offset`, `symbol`,
   `target`, `claimed`), matched by function, symbol and target (the offset is for the reader).
   A listed error is tolerated, with one `INFO` line counting them; a row whose break is gone,
   or under `--all` has become a warning class, is a `WARN` line asking for its removal (under
   `--all` every row, otherwise only the rows of the exact functions scored), so the list only
   shrinks. Warnings are never listed in it. Every `--all` run writes every break it found, with
   a sixth column naming its class, to `reloc_breaks.tsv` in its build folder (the reader of the
   baseline ignores that column); the baseline is only ever replaced from such a file by the
   integrator, never extended to let a new error through.

Output is a few lines, each tagged `OK`, `ERROR` or `INFO`, then a `RESULT` line; for a function
that is not exact, the first differing instructions side by side and the path of a full
side-by-side listing. A failed compile says `BUILD HAS FAILED` with the compiler's errors.
Exit status: 0 nothing regressed, 1 a recorded function scored lower (or lost its source, or its
unit no longer builds), 2 the claimed function could not be built or scored, or step 7 or 8
found a symbol that the exact functions use wrongly.

**One kind of definition per symbol** (`--all` only, `report_comdat_kinds` in `lib/verify.py`). After
every unit is built, a symbol that two built objects define as COMDATs with different selection
kinds is an `ERROR` line naming the symbol, the kinds and the units, and fails the run (exit 2); so
is a symbol defined outside COMDATs in two objects, and so is a symbol that two objects both define
as a "no duplicates" COMDAT (the same kind twice is still two definitions: two different functions
given one decorated name, typically one class name written on both). VC6 emits an out-of-line definition as "no
duplicates" and an inline copy as "any", so a function defined out of line in one unit and inline
in another (typically behind a macro the claiming unit sets) cannot be linked: a linker, and the
consumer's lifter, refuse the pair. A session gives the function one definition, the same in every
unit (inline in the header, claimed there), and never an out-of-line variant behind a macro.

**Build paths, clashing copies and unclaimed originals** (`--all` only, `report_object_clashes` in `lib/verify.py`,
`lib/objclash.py`). Three more `ERROR` lines that fail the run (exit 2), all read from the built objects:

- A data section holds a **build path**: a source path with a `.` segment (`<root>/.\<include>`, how
  the harness joins the source root and an include path) or the checkout's own path. That is a
  `__FILE__` the compiler expanded in an inline body that a header defines (an assert, a throw); the
  exe never holds such a string, so a function that uses it cannot link to the exe's data. The
  original's own paths (a drive letter and a folder of its machine, or a `#line` name) are not
  reported. A unit that calls such a body out of line defines the header's guard macro and leaves
  the body to its owner (`DATASTORE_OUT_OF_LINE_BUFFER_GET`, `_READ` and `_WRITE` in
  `Common/DataStore/DataStoreBuffer.h`); the owner gives the body its original file and line with
  `#line`.
- A **claimed function that two objects define differently**: the same external function COMDAT in
  more than one object with different code or relocation targets, the symbol being one a `// FUNCTION:`
  annotation claims. A linker keeps the first copy it sees, which may not be the one that matches.
  Equal copies are fine.
- An **unclaimed original**: an object defines a function under a decorated symbol (one starting
  with `?`) that the symbol table places at an address in the exe, while no `// FUNCTION:` claim in
  that object's unit covers any address of that symbol. The body carries the original's symbol but
  is not held to the original's bytes, and a consumer that links the objects may bind callers to it
  (an empty constructor written only to emit a vtable is the usual case). Fix it by claiming the
  function as a real attempt at the original's code, by removing the body, or by giving it a
  placeholder name. The check reads out-of-line definitions only: VC6 `/Gy` puts each in a COMDAT
  of selection "no duplicates" (or outside a COMDAT). It does not read a COMDAT of selection "any"
  (an inline function or a template), because the object cannot tell an explicit definition from a
  compiler-generated copy, so an inline body written under an original's symbol is not caught.
  The addresses a symbol has are
  the committed table's rows of evidence `mangled` or `add`, its `claim` rows whose address a claim
  still names, and this run's own claims (`callers` rows are guesses and are not used); a symbol at
  several addresses (a folded copy) is covered when the unit claims any of them, and a claim of the
  address in another unit does not cover this unit's body. A claim covers its address whether or not
  it built.

Known debt is listed in `analysis/results/object_baseline.tsv` (`path<TAB>unit<TAB>symbol`,
`copy<TAB>-<TAB>symbol` and `unclaimed<TAB>unit<TAB>symbol` rows; rows are matched on the symbol, never on message text). A `path` row names
the *function* that uses the string: the string's own mangled symbol holds the start of the path and is
not stable across machines, so a build path that no function refers to is always an error, naming the
object, and cannot be baselined. COMDAT selection kinds are not compared here (`comdat_kind_conflicts`
does that); only code bytes and relocation targets. The checkout root is matched on whole path segments; a row that no longer occurs is a `WARN` asking for its removal, so the
list only shrinks. Only the units a claim builds are read: an unclaimed unit's object is not.

**Every copy of an exact claim equals the original** (`--all` only, `report_exe_copies` in
`lib/verify.py`, `exe_copy_findings` in `lib/objclash.py`). An inline function or a template
member is emitted as a COMDAT in every object that uses it, and a linker keeps the first copy it
sees, so a consumer that links the objects may place any of them at the claimed address. For each
exact claim, every function COMDAT that another built object defines under the claim's symbol is
compared with the exe at the claimed address under the same rules as the claim's own score
(`target.build`: the functions.csv size, relocations masked only where the exe agrees, constants
compared by value); the claiming unit's own copy is the one scored and is not compared again. A
copy that differs is an `ERROR` naming the unit, the symbol, the address, the copy's size against
the original's and the first difference, and fails the run (exit 2). The usual cause is a
different definition in sight (a hand definition in the claiming unit against the header's in the
others) or a different compile profile: the SDK profile's `/O2` makes other code than the game
profile's `/O1` from the same header. The original's own libraries carried such copies as well, so
a copy of the other profile can be the original's state and not a fault; it stays on the baseline.
The `basic_string` rows of SDK-profile units are such: each of those copies was compared with the
copy the SDK's static libraries carry for the same symbol and is identical to it, which is why
rows of that kind were added with the owner's approval, the one way the baseline grows.
Such a row is safe only if a consumer keeps the claiming unit's copy (by linking that object first,
as the original's link order did); the check assumes this and nothing here verifies it. A copy that
cannot be compared at all is reported as differing, with the reason. Known cases are listed in
`analysis/results/exe_copy_baseline.tsv` (`unit<TAB>symbol`, matched on both, so the same symbol in
a new unit is a new error); a row that no longer occurs is a `WARN` asking for its removal. Every
`--all` writes the cases it found to `exe_copies.tsv` in its build folder, in the baseline's
format. Compiler statics (`_$E`, `$`) and a symbol two claims compile to name no one address and
are not compared. The check parses no object again (the scoring step's copies are reused) and runs
no objdiff; comparing the copies of 4,628 exact claims took 0.2 s of an `--all`.

**Units that read a changed file.** A run for some functions (not `--all`) builds their units,
plus every other unit with a recorded function that reads a file changed since the checkout's
HEAD (modified, added, deleted or untracked under `op/`): the unit itself, a file it includes
directly or not, or a path its include search probes; a unit whose includes cannot be followed
(`#include MACRO`) is always taken. An `INFO` line names them. Their recorded functions are held
to their scores like any other, so a header edit that breaks another unit is a regression of
the run, and the Stop hook and `update-matched-set.sh` refuse it. In the loop HEAD is the round's
starting commit, so this covers everything the session changed.

`--base <file or git ref>` also holds the run to another copy of the matched set, compared by
original address: a file, or `analysis/results/matched_set.json` at a git ref (read with
`git show`). Every entry in the base must still be in this tree's matched set at the same score
or higher (and still exact if it was), or it is a regression; every function is then verified
against the higher of the two scores. Without it, a pull request that lowered or deleted an
entry together with the source that earned it would pass, since `--all` only checks the copy in
its own tree.

`--behavioural` is a hook for an external replay oracle, such as the port's; none lives in this repository. It is off: it prints
`behavioural: oracle not available` until `HARNESS_ORACLE` names a command that takes a function
address and exits 0 when the replay trace matches; a non-zero exit then counts as a regression.

### Caches

A second run does only the work that changed (`lib/cache.py`):

- **Incremental build.** A unit is rebuilt only when its build key changes: the compile command,
  the compiler (the native wrapper, wibo and the MSVC tree, or the image's id), the MSVC
  environment, the folder it compiles in, and the content of every file it includes, found by
  following every `#include` line whatever `#if` surrounds it, searched as MSVC searches (a
  quoted include beside its file, then beside each file above it, then the `/I` folders), and
  every path searched before the one found, so a header that appears earlier on the search
  rebuilds the unit; also the environment the compiler reads (`CL`, `_CL_`, `INCLUDE`, `LIB`). The closure also follows into the native compiler's own include folder, so a header of the unit's `/I` folders that a compiler header includes (an `xtree` that `<map>` includes), or that newly shadows one, is keyed; the compiler's files themselves are covered by its id. With no such folder on the machine (the image) the closure is as before. A unit with an `#include` naming no file (a macro) is always rebuilt. The key is kept in
  the unit's build folder, `build.key`, and a reused build prints "unchanged, not rebuilt".
- **Score cache.** A function is rescored only when its score key changes: its object (COFF
  timestamp masked), the symbol scored, its address and size, the judge's own code (every module of `lib/`) and objdiff,
  the inputs (the exe, the function index, the funclet-to-parent table, the SDK symbol tables), and the source claims credited
  to the symbols the object names (`lib/verify.py` `claim_credits`; nothing for most objects).
  Entries are content-addressed under `$HARNESS_SHARED/cache/scores/`, shared by every checkout;
  only a completed objdiff comparison is stored.
- **Unit-results cache.** Every `--all` keeps each unit's results under its unit-results key in
  `build/.unit-results/`; only `--all --reuse`, the scoped round check, reads them ("Scoped round
  checks"). Nothing prunes it: each changed unit adds an entry, so it grows with every round of
  the checkout. Delete the folder at any time to clear it; the next `--reuse` run then scores
  every unit.

`HARNESS_NO_CACHE=1` turns all three off. CI's `check` runs that way, so no cached build or score
stands in a pull request's check. Measured on 2026-11-19 over all 158 units and 4,228 claimed
functions: an uncached, a cold and a warm `--all` printed the same lines; the warm run took
115 s against 228 s cold. The caches are safe to delete at any time.

### Build folders

Each checkout keeps its state in `$SFCOP_WORK/harness/wt-<name>-<hash>/`, and the build output of
its runs in `build/` there. A function's folder in `build/` holds `target.obj`, `diff.txt` (the
rows a session is shown) and `result.json`; objdiff's own report is read once and deleted, so a
full `--all` leaves about 115 MB, not 4 GB. Nothing removes `build/` when the git worktree is
removed. The harness writes the worktree's absolute path to `worktree.txt` in the state folder
whenever it builds or builds the queue, and

    python3 -m harness.lib.clean [--dry-run] [--unrecorded]

deletes `build/` of every state folder whose recorded worktree no longer exists, and prints each
folder and the bytes freed. It never touches anything else in the folder (`attempts/`,
`queue.json`, `cache/` stay), and leaves a folder with no `worktree.txt` alone unless
`--unrecorded` is given. Run it after removing a worktree and before launching lanes; start with
`--dry-run`. Nothing runs it by itself.

## matched_set.json and update-matched-set.sh

`{"version": 1, "functions": {"0x006fc690": {name, symbol, unit, size, score, exact, recorded}}}`.
Keyed by original address, so renaming or moving a function cannot hide a regression.
`update-matched-set.sh` runs the same verification with `--record` and stores a result only when
it improves on the recorded one (higher score, or newly exact) and nothing in the unit
regressed. It accepts no score from its caller. The hooks deny it, and `--record`, to agents.

**Released functions** (`analysis/results/released.tsv`: `address`, `date`, `reason`, one row per
function, sorted by address). The base gate (`--base`, `scripts/check.sh`, and the progress gate in
`scripts/progress.py`) refuses a function that lost its recorded score, its exact status or its
claim. An address on this list is not held: the run prints one `INFO` line per listed address it
used, with the date and reason. It releases whatever the gate would call worse for that address,
a lowered score included. The check of a rebuilt function against the tree's own `matched_set.json`
does the same: a listed address that scores lower, or is no longer exact, is not a `REGRESSION`
but one `INFO` line with the date and reason, and the landing step (`harness/landing.sh`) records
its new, lower score, the one exception to a landing storing only raised scores. An address not
on the list that scores lower still stops the landing, and nothing is written. A listed address
that is still exact prints a stale-row warning, so the list cannot rot; remove the row then.

A listed address with a recorded entry that is not exact, and that objdiff does not finish on
within its time limit, is not scored at all. It is neither a `REGRESSION` nor a failure: one
`INFO` line gives the date and reason and says `not scored: objdiff did not finish`, and its
`matched_set.json` entry is left exactly as recorded, on a check and on a landing alike, so the
base gate has nothing to hold. While objdiff does not finish, nothing can show the row stale; it
stays until objdiff scores the function again, and the rules above apply from then on. Three
cases stay errors: a listed address recorded exact, since exact status cannot be shown without a
score; a listed address with no entry, which has nothing to keep; and any other failure to
rebuild or score a listed address. An address not on the list that objdiff does not finish on is
an error saying it could not be scored (and a `REGRESSION` when it is recorded). Observed with
objdiff 3.8.3, not traced in its code: it did not finish on a target that carries two
relocations which do not sit on an instruction's operand, one of them reaching the padding after
the function, and finished once either of the two was taken out.

A malformed row is an error. Adding a row needs the owner's approval and a reason a reader can
check (for a function given up so that objects link, say); it is not a way to pass a lane or to
hide a regression, and a lane never adds one.

## Hooks (`hooks/`)

`hooks/settings.fragment.json` holds two hooks for the integrator to merge into
`.claude/settings.json`. `loop.sh` also passes it to each session with `--settings`. Both hooks
do nothing unless `HARNESS_FUNCTION_SESSION=1`, which only `loop.sh` sets, so interactive
sessions are unaffected.

- **PreToolUse** (`hooks/guard.py`, logic in `lib/guard.py`): Edit/Write only to source under the
  rebuilt tree, never `.asm`/`.obj`; everything else is denied, in particular `harness/` (the
  verifier, `matched_set.json`, `units.json` with the flags, the prompt and these hooks),
  `toolchain/`, `analysis/` (`retail_hashes.sha256` and the name evidence), `ghidra/exports/`,
  `reference/`, `tools/`, `.claude/`, `$SFCOP_WORK/harness/` (queue, objects, listings). Bash
  is limited to `harness/build-and-verify.sh` (without `--record`; a look-alike path elsewhere
  is refused), read-only tools and read-only git; no redirection to files, no command
  substitution, no environment overrides, no `sed -i`, no API key. A hook error denies.
  An edit may not remove or change the claim line (`FUNCTION:`, `STUB:`, `VTABLE:`) of any
  function but the session's own, in any file; the loop also compares every other claim line in
  the tree before and after the session and records a change as `tampered`.
- **Stop** (`hooks/stop_verify.py`, logic in `lib/stophook.py`): re-runs
  `build-and-verify.sh` for the function in `$HARNESS_STATE/claim.json` and blocks completion
  unless it improved on the score it had when the session started, with nothing regressed and
  no stand-in (below). After three refusals (`HARNESS_MAX_STOP_BLOCKS`) it lets the session end
  and the loop records a failed attempt.

### Lanes commit source only

A grind lane (a `grind/` branch the loop runs on) commits source and nothing else, so lanes never
conflict on the matched set, the manifest or the lists when they land. The one generated file a
lane does commit is the symbol table (`analysis/symbols/STARFLEETOP.tsv`), together with the
source in the same commit; only the tool edits it, and lanes can conflict on it (see "The landing
step" for what to do) ("Symbol table and stand-ins", "What the loop does to the
table").

- **Matched set.** The loop exports `HARNESS_MATCHED_SET=$HARNESS_STATE/matched_set.json`, the
  lane's own copy: seeded from `analysis/results/matched_set.json` and topped up from it at every
  start (an entry the committed set has higher is put back, never the reverse). Every reader goes
  through `lib/paths.py`, so the queue, the verifier, the hooks and the whole-tree step see the
  lane's scores, and `update-matched-set.sh` writes them there. A round that is undone restores
  the lane's set to its state when the round began (`git reset` cannot: it is outside the
  worktree). At every start, after the top-up, the loop drops a lane entry that is the record of
  work this branch reverted (`python3 -m harness.lib.loopio prune`), with one `INFO` line each:
  only when the committed set does not have the function, no source claims it, and the latest
  commit on the branch carrying its `Harness-Score:` trailer was reverted with `git revert` (its
  message says `This reverts commit <hash>`). Any other unclaimed entry stays, and the start check
  reports it as a regression; the committed set is never touched.
- **Lists.** `queue.py` keeps the revisit and difficult lists in `$HARNESS_LISTS/<lane>/`
  (default `$SFCOP_WORK/harness/lists/`), the lane being the state folder's name (`HARNESS_LANE`
  overrides). A loop writes only its own lane's two files; the queue reads the union of every
  lane's, so memory carries across lanes with no write races and no merge. A revisit row for a
  function another lane listed difficult is ignored. Nothing is committed and nothing is listed
  in a commit. Clearing is per lane: a function that ends exact comes off this lane's revisit
  file only; a row in another lane's file (or in `seed/`) stays, and the loop says so
  (`listed by lane X, left there`), since the queue skips an exact function anyway. A lane's list
  files have one writer, so `HARNESS_STATE` (and with it the lane name) must not be shared
  between worktrees or clones. To start from the lists as they were committed, run once:
  `python3 harness/queue.py seed-lists origin/develop` (it copies the two files into
  `lists/seed/` and never overwrites one). Once develop no longer has the files, each is read
  from the last commit reachable from the ref that still had it (the parent of the commit that
  deleted it), and the output names that commit.
- **Commits.** `feat(op): match|improve <name> (<address>)`, the score change in the body, and a
  trailer: `Harness-Score: STARFLEETOP 0x00401234 exact`, or the percent for an improvement.
  `tools/unlanded.py` reads the trailers in `base..branch`: a lane's exact functions are those
  its commits name plus those its committed matched set has exact (older branches). A function
  has landed once the base's matched set has it exact.
- **Checks on a lane.** A lane is recognised, in this order, by `SFCOP_LANE=1` (the loop exports it), a
  `GITHUB_HEAD_REF` that starts with `grind/` (CI checks out a detached merge commit), or a
  `grind/` branch name (`lib/lane.py`; `scripts/check.sh` and the manifest test both ask it). There the only check
  that changes is `test_committed_manifest_matches_the_tree`, which is skipped: the manifest is
  stale until landing. The tests, the claims lint, the progress gate and the matched-set gate
  run as on any branch, against develop's committed files, which a lane does not change.
  `tools/manifest.py` and `tools/lint_claims.py` read `HARNESS_MATCHED_SET` when it is set, so
  the loop's whole-tree step judges against the lane's scores. On `develop`, an integration
  branch and any pull request that is not a lane, nothing is skipped.

### The landing step

Run once on the integration branch, after the lanes are merged into it:

```sh
harness/landing.sh origin/develop     # rebuilds every claim, records its score, syncs the symbol table, writes the near-miss summary, regenerates the manifest
git add analysis/results/matched_set.json analysis/results/nearmiss.tsv analysis/symbols/STARFLEETOP.tsv op/manifest.tsv
git commit -m "chore(op): land <batch>"
python3 -m pytest tests harness/tests && sh scripts/check.sh
```

`landing.sh` is `verify.py --land --base <ref>` (every function claimed in `op/`, rebuilt,
recorded when its score rose or it became exact, with its name, symbol, unit and size refreshed
from the tree), then `tools/symbols.py claim` (every claimed row takes the symbol the build just
made), the seed in its keep-existing mode (`analysis/scripts/seed_symbols.py`, no `--reseed`:
empty rows are filled from exact callers that agree, evidence `callers`, existing values are
untouched) and `tools/symbols.py check`, so an integration branch ends with the table in sync,
then `python3 -m harness.lib.nearmiss --tsv` into `analysis/results/nearmiss.tsv` (written to a
scratch file and moved into place, so a failed labelling keeps the last landing's summary and stops
with exit 2), then `tools/manifest.py`.

On a merge conflict in `analysis/symbols/STARFLEETOP.tsv`, take either side for the file and run
`harness/landing.sh`: it rewrites every claim row and refills callee rows from the build. The one
case to look at by hand is a row two lanes filled with different `add` symbols: that is a real
disagreement (the seed report lists the callers of each). A function that scores below the base's record,
or lost its source, is reported as a `REGRESSION` and the script exits 1 without writing the
matched set; exit 2 means a function could not be built. The agents' guard refuses `--land`.

### Whole-tree checks

Once the function itself is judged good, the Stop hook runs six checks on the whole tree
(`lib/wholetree.py`), and `loop.sh` runs them again before it commits the round, so the session
that causes a problem is told while it still has the context. The loop's run comes after its
symbol-table sync ("What the loop does to the table"), so it judges the tree with the rows the
round would commit: a callee row that puts a function on another class than an exact caller
names (`two-classes`), or one that places a symbol the session's unit defines at an address
nobody claims, fails the round, which is undone with its rows. The stand-in scan the loop runs on
its own comes before the sync, against the table as committed:

1. `build-and-verify.sh --all --json`: a regression or an `ERROR` in any unit, the relocation,
   claim-symbol and renamed-exact steps included (an exact function at the base compiling another
   symbol; below). Warm, unchanged units are neither recompiled nor rescored. In a scoped check
   ("Scoped round checks", below) this is `--all --json --reuse --rescore FILE`.
2. `tools/manifest.py`, written to a scratch file in the harness state: a claim on a non-function,
   a class declared twice or a declaration it cannot read. The loop never regenerates
   `op/manifest.tsv`; the landing step does.
3. `tools/lint_claims.py`: a new finding. A stale baseline row is not the session's doing and
   does not fail. In the Stop hook the lint reads a copy of the matched set in which the
   session's own addresses that the hook's verify run scored exact are recorded exact
   (`lint_matched_set`): the loop records them only after the session, and the lint's
   empty-body rule accepts `{}` only for a claim recorded exact, so an exact empty body was
   refused. The loop's own run reads the matched set as it is, after the recording.
4. `pytest tests/test_units.py tests/test_manifest.py`, without
   `test_committed_manifest_matches_the_tree`, which the loop cannot satisfy because it never
   regenerates the manifest.
5. `tools/symbols.py claim` (every claim) then `check`, on a copy of the symbol table in the
   harness state (`python3 -m harness.lib.symsync --scratch`): the tree is left alone, and the
   table is held to the claims as they stand.
6. `lib/standins.py`: no new stand-in **class** in `op/` (a text scan, no compile; below).

A failure reaches the session as a refusal to stop: the tools' own lines (at most 15 each), then
one sentence saying what to do. It counts against `HARNESS_MAX_STOP_BLOCKS` like any refusal;
when they are used up the session is let go, the loop's own run of the same checks fails, and
the round is undone and recorded as `failed`, as for a regression. `HARNESS_WHOLETREE=0` turns
the checks off, in the hook and in the loop (default 1; for emergencies). `HARNESS_WHOLETREE=full`
makes every check full, as it was before scoped checks; the default, 1, runs the scoped check in
the hook and in the loop and a full one now and then ("Scoped round checks").

When the loop's run fails, it runs the checks once more, with the same scope, on the reset tree. If they fail there
too, the tree was red before the session (an earlier commit, a merge into the lane): the try is
recorded as `error`, which the stop rule does not count, so the function stays off the revisit
and difficult lists, and the loop stops (exit 2), listing the commits this run made (or the
branch's last five) as the likeliest causes. Revert or fix the cause, then restart. A check
that ran out of the time budget on the reset tree stops the lane the same way, and the message
says so: the tree may only be slow (a cold build cache), so run the start's `--all` once by hand.
Detection is lazy: only a round that fails the whole-tree checks triggers the second run, so a
round refused earlier for another reason (a regression, a stand-in, a failed sync) on a red tree
still counts; the next whole-tree failure stops the lane.

The checks are not compared with a baseline: a tree that already fails would refuse every
session. So `loop.sh` runs them once at start, after its own `--all` (that run is reused, not
repeated), and stops before any session if they fail; the lane must start from a green tree. A
non-zero exit of that startup `--all` used to be a warning and now stops the loop; the detail is in
`$HARNESS_STATE/symbols.log`. The whole step shares one time budget, `HARNESS_WHOLETREE_BUDGET`
(600 s, inside the Stop hook's 900 s): each command gets what remains, and a command that runs
out of it is a failure that names it, the ones after it reported as not run. With a cold build
cache the `--all` alone is a full build (189 s here), so run the loop's start once before
sessions.

### Repeated whole-tree failures

A round the whole-tree checks refuse is counted as `failed`, so the stop rule hands the address
out again at its next tier. When the failure is one no session can fix from its own function (a
rule that refuses every legal form), each try meets the same errors: one address was retried 13
times this way in one wave. So `loop.sh` notes every such failure (`lib/repeats.py`, `note`):
the report's lines, normalised (hexadecimal addresses and other numbers blanked, so another line
number or score is the same error; lines sorted and deduplicated), are kept per address in
`$HARNESS_STATE/wholetree_failures.tsv`. When an address fails a second time in the run with the
same normalised errors:

- it is stopped for the rest of the run: `queue.py next` skips it as it skips a difficult one;
- the round is logged as `repeated`, which the stop rule does not count, so the address is
  neither put on the revisit list nor given a costlier model;
- it is listed once in the lane's `wholetree_repeats.tsv`, beside `difficult_functions.tsv`
  (address, name, failures, last model, when, the errors' signature and the first error line),
  for a person: the fix is in the rule or the tree, not in another session.

The run's file is emptied when `loop.sh` starts, so the next run hands a stopped address out
again (after the fix); the lane's list is not, and is cleared by hand. A failure with different
errors, or the same errors at another address, does not stop anything. A session with several
small targets (`lib/multi.py`) is noted for each target, and a target stopped this way has its
row logged as `repeated`. The stop does not tell a rule no session can satisfy from a mistake
the session made twice: a weaker model that repeats its own error is stopped too, rather than
escalated, and shows up in the lane's list like any other. The run's file belongs to one loop:
two loops sharing one `HARNESS_STATE` would clear each other's stops at start.

### Scoped round checks

A full check rescores every claimed function. Measured over 159 committed rounds of one grind
batch (2026-12-04), a committed round took 693 s (median): the session 349 s, of which the model
about 30 s and the Stop hook's checks 318 s, and the loop's own check another 316 s. Inside each
check, `--all` took about 300 s and the other five steps about 15 s. Most of that `--all` was one
function: a function on `analysis/results/released.tsv` that objdiff never finishes is scored
again on every run, since only a finished comparison is cached, and waits out the 300 s objdiff
time limit while every other unit is done in about 60 s.

So each round gets a **scoped** check unless something calls for a full one. It is the same six
steps; only step 1 differs, `build-and-verify.sh --all --json --reuse --rescore FILE`:

- The units in FILE are scored again whatever the unit-results cache holds: the round's own
  units, and every unit that reads a header the round changed ("Headers", below).

- Every unit is still compiled when its build key changed ("Caches"), so a header edit rebuilds
  and rescores every unit that reads it.
- A unit whose **unit-results key** is the same as at an earlier `--all` (a full one or a scoped
  one) takes that run's results instead of being scored again. The key is the unit's build key,
  the judge's code and objdiff, the inputs the score cache keys on, and what else scoring the
  unit reads: which functions it claims, their annotations, their symbol-table claim rows and
  their matched-set entries (`lib/cache.py` `unit_key`, `lib/verify.py` `unit_signature`), and
  the one input other units decide. A relocation to a symbol the evidence places at another
  address is accepted only when a source claim with that symbol in its claim row covers the
  target (`claimed address`, `lib/funcs.py` `add_claims`); that claim and row may belong to any
  unit. Every claim so credited is part of the key (`claim_credits`), and of the score key for the
  symbols an object names, so a callee row another unit changes rescores the caller.
  `test_a_callee_row_changed_by_another_unit_rescores_a_reused_caller` checks it against a run
  with the caches off. Everything else a stored result holds comes from the unit's own object
  and listing, its own rows and entries, the exe, the function index and the SDK tables. Every
  `--all` stores each unit's results under its key in `build/.unit-results/` in the harness
  state; only a `--reuse` run reads them. A unit with an error is not stored, except a released
  function objdiff cannot finish, whose result is the same on every run. `--reuse` combines with
  `--base`: the key holds each function's matched-set entry as merged with the base, so a result
  is reused only for the same bar, and every reused result is held to it again.
- Every tree-wide step of `--all` then runs on all units' results and objects, reused or not: the
  regression check against the matched set, the shared-symbol, COMDAT, object-clash and
  exe-copy checks, the claim-symbol and table breaks with `two-classes`, the claimed credits and
  the renamed-exact guard. So does everything after step 1, and `--all --reuse` writes the build
  folder's `symbols.tsv`, `reloc_breaks.tsv` and `table_breaks.tsv` as `--all` does.

What can break the tree from one unit is still caught in the round that does it: a callee row
the sync writes that puts a function on another class than an exact caller in an untouched unit
names (`two-classes`; the caller's results are reused, the row is read fresh), a body the round's
unit defines under an original's symbol at an address nobody claims, a symbol two exact functions
use at two addresses, a claim compiled to another symbol than its table row, a stand-in class.
`harness/tests/test_scoped_checks.py` rebuilds two such poisonings from an earlier batch.

A **full** check (step 1 without `--reuse`) runs:

- at the lane's start, as before, on the startup `--all`; the lane must start from a green tree;
- in a round that changed any file under the source root that is neither a unit's own source as
  `op/UNITS.tsv` lists it nor a header (a new `.cpp`, `op/UNITS.tsv`, a `.tsv` or `.md`), deleted
  any file there, changed `harness/units.json`, or changed a header the include scan cannot
  follow ("Headers", below): the loop prints `a full whole-tree check:` and why
  (`lib/fullcheck.py` `decide`);
- every `HARNESS_WHOLETREE_EVERY` committed rounds, exact or improved (default 10; 0: only at
  the end), after the round that reaches the count is committed and logged;
- at the end of a run that committed anything since the last green full check.

A green full check is recorded (`$HARNESS_STATE/wholetree-green.json`: the commit and the
committed rounds since). A lane whose start cannot write that record stops with an `ERROR`: with
no record every round would be due a full check. A red periodic or end-of-run check stops the lane (exit 2), prints the check's
failures and lists the commits since the last green full check as the suspects; nothing is
reverted, as when the tree was red before a session. Revert or fix the cause, then restart. The
round that reached the count stays committed and logged.

The Stop hook runs the scoped check too (the full one under `HARNESS_WHOLETREE=full`), so a
session still hears about a lint finding, a stand-in or a symbol clash while it can fix it; the
loop's run after the symbol-table sync remains the one that decides. `HARNESS_WHOLETREE=full`
gives the earlier behaviour: a full check in the hook and in the loop every round, and no
periodic or end-of-run check.

#### Headers

A round that changed headers under the source root (`.h`, `.hpp`, `.hh`, `.inl`, or no
extension, as `op/xtree`) and otherwise only units' own sources gets the scoped check too, over the
units that read one of those headers, directly or through other headers. The loop prints `a
scoped whole-tree check (12 units include Tiger/tstring.h)`. `lib/includers.py` finds them by
following every `#include` line of every unit in `harness/units.json` exactly as the build key does
(`lib/cache.py` `dependencies`): through the unit's own `/I` folders, `MSVC_EXTRA_INCLUDE` and the
compiler's own include folder, whatever `#if` surrounds the line. A path the search looks at before
the one it finds counts as read, so a new header that would shadow another is caught. The scan
reads about 4,400 files and takes about 6 s over all 3,626 units; its answer is kept in
`$HARNESS_STATE/include-scan.json` under a key of HEAD, the content of every changed file under
the source root, `harness/units.json`, the include environment and the size and modification
time of every file in the include folders outside the source root (the compiler's own,
`MSVC_EXTRA_INCLUDE`), so the loop's own check reads what the Stop hook's found.
`python3 -m harness.lib.includers <header> ...` prints a header's readers by hand.

The check is full instead when the scan cannot be trusted:

- a unit has an `#include` of a macro, which may name any header;
- a unit has no compile profile, so its folders are unknown;
- the compiler's own include folder is not on this machine (the image's compiler), so a header of
  the source tree reached through a compiler header would be missed;
- a changed file with no extension is read by no unit, so it may not be a header at all.

Every reader is scored again (`--rescore`), not only those whose build key changed, so the scoped
set does not rest on the unit-results key alone. The other units keep their results; the
tree-wide steps of step 1 and steps 2 to 6 read every unit as before. None of those is per unit:
the manifest, the lint, the tests, the symbol-table check and the stand-in scan each read the
whole tree, cost about 15 s together, and run in full in every check, scoped or not.

Expected, from the same measurements and not yet measured on a lane: a scoped check of a round
that touched one unit takes about 25 to 40 s (annotations scan about 3 to 7 s, the build keys of
all units about 3 s, reading the unit results, the tree-wide steps about 4 s, the round's unit,
and the other five steps about 15 s), so a committed round drops from about 690 s to about
150 to 200 s with the periodic full check (about 320 s every ten committed rounds) included.

### Correcting a wrong class in the symbol table

The table's `class` column is seeded and can be wrong. `python3 tools/symbols.py reclass <address>
<class> --evidence TEXT [--force]` corrects it (and the class in the name), never touching the
address, kind or symbol; see `analysis/symbols/README.md`. The note is printed only (the table has
no column for it): put it in the commit message. `mangled` rows are refused; claimed rows need
`--force`.

### New stand-in classes

A session must use the original's class names (the symbol table, `tools/symbols.py`, the SDK),
not invent a placeholder class. Check 6 compares the tree's `class`/`struct`/`union` declarations
in `op/` with the base (`HARNESS_STANDIN_BASE`, else the merge base of `HEAD` and `origin/develop`,
else `develop`; names are compared as sets, so a moved or renamed file is not new) and refuses
each new name that is a placeholder (`fn_<8 hex>_<Word>`, `c_<...>`, `dc_<...>`, `<name>_<8 hex>` such as
`tObject_00410fd4` and `tVtbl_00410fd4`) or a `t`+capital class name that no row of the symbol
table, no SDK library match and no Ghidra export mentions. Free `fn_<8 hex>` function names for an
unclaimed callee are not looked at, and stand-ins already in the base are tolerated debt. On
`develop` at 4577fb2 the patterns match 778, 187 and 86 of 1,749 declared class names (1,051 in
all), and 30 more are unknown t-classes (29 older plus `tVisObjectSlots`); the six the widgets
lane added (`tVisObjectSlots`, `c_0067b2b0`, `c_tMachine_Field04`, `c_tMachine_Field14`,
`fn_00674250_Owner`, `fn_006932f0_Event`) are the only new ones against the commit before it.

The refusal tells the session to look the address up, use the real class, or, when the real
class's header is outside the lane file list, write `HEADER REQUEST: <class> <why>` and leave the
function unclaimed (kept in `$HARNESS_STATE/header_requests.txt`); when the original truly has no
such class, one line `STAND-IN: <name> <address> <reason>` in the final message is an allowance.
The Stop hook and `loop.sh` (`python3 -m harness.lib.standins --record`) keep allowances in
`$HARNESS_STATE/standins.tsv`. A name is refused once per session: the hook records it in the claim
(`standins_told`) and does not refuse it again, so it uses one of the refusals and no more, but
the loop's own run of the checks has no such memory and fails the round unless the name is allowed.
The loop fails a round for a new stand-in in exactly this case: the round would be committed (the
function improved, the other checks passed) and the scan finds a name that is neither in the base
nor allowed. It runs that scan on its own, after the whole-tree step and before the commit, so
`HARNESS_WHOLETREE=0` or a spent time budget does not skip it; the round is undone with exit 6
(`$tag.standins.txt`). A round that commits nothing is reset anyway. A later `STAND-IN:` line for
a name with another address or reason is added to the record, newest last, and the newest wins.
`harness/landing.sh` prints the count and list of new stand-ins against its base, each with the
allowance a lane recorded for it (`python3 -m harness.lib.standins --report --base <ref>`).

### Lane file list

`HARNESS_LANE_FILES`, when set to a file, narrows what the guard allows under the source tree
to the files that list names. The lane launcher sets it; `loop.sh` does not. One
repository-relative path or glob per line (`fnmatch`: `*` also matches `/`; for example
`op/Tiger/tsay.cpp`, `op/Tiger/tsay*.h`); blank lines and lines starting with `#` are ignored. An
edit or new file under `op/` that matches no line is denied, with a message that tells the
session to leave the file alone and end its final message with `HEADER REQUEST: <header> <what
and why> (for 0x<address>)` or `UNIT REQUEST: <file> <what and why> (for 0x<address>)`. A list that
is set but cannot be read denies every edit. A session's Bash cannot write files at all
(no redirect, `sed -i`, `cp` or `mv` passes the guard), so the list covers Edit and Write only. Unset, the guard allows any edit under `op/`, as
before.

### Planning lanes

`python3 tools/lane_plan.py` checks a lane before it starts, so its file list owns the headers its
classes need. Give it a units file (`--units`, one `op/UNITS.tsv` unit per line) or several lanes
at once (`--lane name=file`, repeated). It follows the quoted `#include` lines under `op/` and
`op/port/` and classes each header the lane's units reach as `owned` (only the lane's units
include it), `shared` (units outside the lane include it) or `contested` (a unit of another lane
in the plan does). For each function of the lane's units that is not exact (`op/UNITS.tsv`
address ranges, `analysis/symbols/STARFLEETOP.tsv`, `matched_set.json`) it finds the header that
defines the function's class: `workable` when the lane owns that header, `blocked` when it is
shared or contested, or the class is defined nowhere (`(undeclared)`). The lane file list is the
units' sources plus the owned headers.

It prints a table per lane and, across the plan, the shared headers ranked by functions blocked:
the integrator's list of headers to settle (or lanes to merge) before lanes start. A header two
lanes are both blocked by shows up there only; it is not a conflict.

A header under `op/port/` is a hotspot: class `hotspot`, never owned, never on a list, and a
function whose class is declared there is blocked. A unit must be a source file under `op/`, not
a header; anything else exits 2.

`--grant LANE=HEADER` (repeatable) records the integrator's decision to give a shared header to
one lane: it counts as owned by that lane, goes on its file list and is contested for every other
lane, and the output lists each grant with the number of units outside the lane that include it
(the units the lane's whole-tree checks must keep unbroken). A grant of an `op/port/` header is
refused.

Exit 1 when a lane's blocked share is over `--max-blocked` (default 0.2), a unit is in two lanes,
or a file is given to two lanes; 2 on a usage error. `--write-files DIR` writes
`files-<lane>.txt` (for `HARNESS_LANE_FILES`; lane names are letters, digits, `_` and `-`) and
`functions-<lane>.tsv` (address, size from `ghidra/exports/functions.csv` or empty, class, unit,
status, blocking header). It is advice for the integrator: `guard.py` is unchanged and still enforces whatever
list the launcher is given.

### Symbol table and stand-ins

**An exact function keeps its symbol.** A header-only layout pass that renames a virtual function
which is exact at the branch's base is consistent inside the lane and breaks only at landing (the
symbol table's row and other units' calls still name the old symbol). `--all` therefore compares,
for every address the base's `matched_set.json` records as exact, the symbol this run's build gives
it with the base's `analysis/symbols/STARFLEETOP.tsv` (`lib/renames.py`, `verify.report_renamed_exact`;
the base is the stand-in check's: `HARNESS_STANDIN_BASE`, else the merge base with `origin/develop`).
A difference is an `ERROR` naming the address and both symbols, and the run fails, so the whole-tree
checks (step 1) and a layout pass both see it. No compile of its own; an address the build gave no
symbol, a function not exact at the base, or no base is not an error. After a build,
`python3 -m harness.lib.renames [--base REF]` repeats the comparison from `<build>/symbols.tsv`.
Giving a function that has only its address name this project's own name needs no row
(`?fn_0049f46c@...` to `?dc_<Name>@...` at 0x0049f46c, class and signature unchanged; `docs/CONVENTIONS.md`
§3.1), except on a lane, where the guard still fails it: other lanes call the function by the old name.
The guard looks at one address at a time; that no two functions share a `dc_` name is checked only by
`tools/lint_claims.py` (`own-name`), from the claims in the source.
Any other deliberate, evidenced rename goes in `analysis/results/rename_baseline.tsv` (`HARNESS_RENAME_BASELINE`;
`address`, base symbol and new symbol, tab-separated, all three must match) in the integrator's own
pull request. A function session can neither set the variable (the guard refuses environment
assignments) nor edit the file (`analysis/` is protected).

Every `build-and-verify.sh --all` writes `<build>/symbols.tsv`: each claim's address, the symbol
its unit compiled for it and the claiming file (`lib/symtab.py`), and beside it `<build>/symbols.id`,
a hash of every file under the source root the run saw (a run that failed removes it). `tools/symbols.py
check` compares the table with `symbols.tsv` only when `symbols.id` equals the hash of the tree it is
checking; a build folder left by another commit (a CI runner's, between runs) gives an `INFO` line and
no comparison, so a stale record can neither fail nor pass a check. `tools/symbols.py claim` asks the
same question and refuses (exit 1, "run `--all` first") when the build folder is not of the current tree; with `--results` (the
symbols of one run's own output, as the loop's `symsync` uses it) the folder is not read, so no identity applies. `landing.sh` names
which of three it was by `claim`'s exit code (3 a refused replacement, 4 a stale build, else other): a refused replacement of a `mangled`/`add` symbol, a stale build, or another failure (printed as it came). `scripts/check.sh` runs `check`
before the rebuild (format and coverage) and again after it, when the comparison is this tree's. With `functions.csv`'s mangled
names and single SDK labels it answers, for an original address, which symbol a call to it must
name; `python3 -m harness.lib.symtab [<address>...]` prints the rows with the calling convention.
The matched set's `symbol` field is not used for this: it is written only when a score rises, so
a later rename leaves it stale (446 of 4,228 entries on 2026-11-19).

A **stand-in** is a relocation in a scored function, exact or not, that reaches a claimed
function through another symbol than the one the claim compiles to (this run's rebuild, or the
table): the callee declared again under another class or signature. It matches bytes, but a
consumer linking the objects may not resolve it. A single-function run prints a `WARN stand-in`
line for each and lists them under `standins` in `--json`. The Stop hook refuses a session whose
function holds one, and the loop does not commit it (exit 5 from `loopio.score`). Rows on the
relocation baseline (`analysis/results/reloc_baseline.tsv`) are tolerated, as for exact
functions; so is a warning-class break of a function that is exact, which step 8 only counts,
except an exact function's `stand-in` break that the last `--all` in this checkout (the loop's
start; its `reloc_breaks.tsv`) did not already have: the session created it, and it is refused. Without
that file such a break is only counted (a later symbol-table change tightens it). Without a table (no `--all` yet in the checkout) only claims rebuilt in the same run
are checked. The table is as old as the `--all` that wrote it, so `loop.sh` writes it again at
every start (a full `--all`: about 2 minutes warm, 4 cold with the native compiler; start lanes
one after another); after merging into a running lane, restart its loop (or run `--all`) so a renamed
claim is not refused as a stand-in. A claim that an `--all` could not build keeps its row from the table
it replaces. Known cost: a session refused against a table older than a merge cannot fix the
refusal itself, and the attempt is lost until the loop is restarted. The context pack lists a claimed callee's symbol as what the
call must name; a symbol from `functions.csv` or the SDK is given as a lead only.

`tools/symbols.py claim` does not replace a symbol whose `symbol_evidence` is `mangled` (the
original's own name, from `functions.csv`) or `add` (first writer wins) with another one. It leaves
the row, prints an `ERROR` naming the address, both symbols and the evidence, and exits 1.
`--replace-evidence` overrides. `callers` (provisional) and `claim` rows are replaced as before.
A build symbol equal to the row's only turns its evidence into `claim`. `check` words a build
difference on such a row the same way.

An `add` or `callers` symbol of an unclaimed function is the first writer's guess, so it can name
the wrong class (a caller's local stand-in). `python3 tools/symbols.py replace <address> <symbol>
--reason "<why>"` corrects it, and nothing else does: it accepts only a symbol that an exact
function's relocation names at that address in the last `--all` of the current tree (its
`reloc_breaks.tsv` or `table_breaks.tsv`; `<build>/breaks.id` says which tree they are of, and an
`--all` writes it with them even when the run fails, unlike `symbols.id`), so the callers are
changed to the right declaration first and the table follows. It refuses a `claim` row (the
landing owns it), a `mangled` row, an empty row (`add` fills those), a symbol with a placeholder
class, and a symbol held at another address. The new symbol gets evidence `add`; the `class`
column follows it when it was empty or the old symbol's, as `reclass` would set it, and the
landing's seed keeps it while the row keeps that symbol and no other evidence gives a class. The
reason is printed for the commit message; the table has no column for it
(`analysis/symbols/README.md`).

One body the original shares under several real names (identical functions the linker folded) is
recorded with `python3 tools/symbols.py fold <address> <symbol> --reason "<why>"
[--confirm-identical]`, a `folded` row of the table (`analysis/symbols/README.md`, "One body under
several names"): same evidence gate as `replace`, a real class only, and over 16 bytes only with
`--confirm-identical` (a person compared the bodies). Every run reads those rows
(`symtab.load_folded`, `funcs.add_folded`) into a record of their own, so `classify_break` classes
a relocation naming any name of the address, the primary row's included, `folded`, in every
check. It does not make those names evidence (`known`, `names_at`): no relocation is scored
differently, and a name that is not among them keeps the class it had (a caller's stand-in name
stays `stand-in`).

What the exit 1 does depends on who ran `claim`:

- `symsync.sync` (the loop, one function, `--results`): a `WARN symbol table: claim sync failed`
  line; the round goes on and the row is unchanged.
- The whole-tree `symbols` step (`symsync.scratch_check`): the step fails and its message carries
  the `ERROR` line, so the session is told to make the claim compile the table's symbol.
- `harness/landing.sh`: it stops with exit 2 and prints one line saying a claim tried to replace
  an evidence-backed symbol and what to do.

### How a claim is found

A `// FUNCTION:` annotation claims one compiled function, and the harness has to say which. It
asks the symbol table first (`lib/verify.py`, `claim_symbol`): when the claimed address's row has
a symbol with evidence `claim` and the unit's object defines that symbol, that function is the
claim; no line record is read, so moved lines, several functions on one line, or an inline
function opening on a bare `{` cannot attach the claim to a neighbour. Every other claim is found
by line, as before: the function whose first line record follows the annotation
(`source.symbol_for_claim`). That covers a new claim (its row is empty or not a `claim` row), a
symbol the unit no longer produces (the session renamed or re-signed the function), and the forms
the table has no row for: the compiler-generated functions of a global (`_$E<n>` is per unit and
never a row) and a symbol two claims compile to. Each claim found by line prints
`INFO ... found by line (table has no current symbol)`, and a run prints how many claims were
found by symbol and by line. A deleting destructor and a header inline copy are found by symbol
like any other claim once they have a row.

A claim in the symbol form (`SRC_LAYOUT.md`, "Claiming a function"), which names a
compiler-generated function's decorated symbol after the address, is found by that symbol before
the table is asked: the unit's object must define it and the listing must show that function with
no line records (`source.generated_symbol`), or the claim is an error. For a deleting destructor the
original's vftable of the class it names must also hold the address
(`verify.deleting_class_error`). A run counts these apart
(`... by the symbol its annotation names`). Landing records the symbol in the claim's table row
like any other, so the manifest's `decorated` column carries it.

### What the loop does to the table

After a session's function improves, and before the commit, the loop runs `lib/symsync.py` (never
the model; the guard keeps the table and the tools out of a session's reach):

1. `tools/symbols.py claim --results <build-and-verify --json output>`: the claims of the units
   the session's run rebuilt take the symbols they compile to now (evidence `claim`).
2. For each unclaimed function the session's function calls, whose row has no symbol: the symbol
   its relocation names is written with evidence `add` (`tools/symbols.py add --callee`), but
   only when it passes the seed's rule for callers (`tools/symbols.callee_verdict`: a real name,
   or exactly `fn_<the target's own address>`, free or a member of a class that is not a
   placeholder). A symbol that fails the rule is not written and gives one `WARN` line. A result file without
the function skips that round's sync with a `WARN`; the next sync or the landing catches up.

The loop then commits the table with the source. A round that is undone restores it with the
rest of the worktree. The whole-tree step runs `claim` for every claim and then `check` on a copy
of the table, and `landing.sh` does both on the real one. A row with `mangled` or `add` evidence
is first-writer-wins: a session that calls the function through another symbol is refused
(`report_table_breaks`, same break classes as for a claim: `other-object`, `other-address` and
`wrong-function` fail the run with the table's symbol in the message; a `stand-in` goes to the
Stop hook; `folded` and `own-object` warn). A `callers` symbol is provisional and only warns. The
rule holds for the session's own function only: under `--all` the breaks are counted in one
`WARN` line and written to `<build>/table_breaks.tsv`, and only one case fails: a function placed
on two real classes (step 8, "Two real classes"), whose known cases are rows of
`analysis/results/reloc_baseline.tsv`.

### An `other-object` error on a standard-library instance claimed under a stand-in name

Some claims are standard-library template instances the original compiled and a past session
claimed under a stand-in name. When a session's function hits an `other-object` error on one,
it does not rename or declare the library function again, and it does not touch the claim. It
leaves the call as the context pack shows it, writes a `RENAME:` or `HEADER REQUEST:` note in
its handoff (what the call names, the address, the symbol the table has) and stops: settling
those claims is integrator work.

## The queue (`queue.py`)

`harness/queue.py build` reads `functions.csv` and keeps real functions (not EH funclets or
thunks), skipping library-flagged ones, those already exact, and those in
`difficult_functions.tsv`. Order: functions named from evidence with a typed prototype first;
then power-of-two size buckets, smallest first, with functions over 4 KB (about 1,000
instructions) last; inside a bucket, most similar to an already exact function first (mnemonic
3-gram Jaccard with capstone, byte 4-grams without); then size and address. Today: 26,399
functions, 4,805 named with a prototype.

`queue.py next` claims the function it returns with a lock file in
`$SFCOP_WORK/harness/shared/claims/<address>.lock` (created exclusively; it names the checkout
and the loop's process), so loops in several worktrees never work on the same function. The loop
releases it after the round and on exit; a lock whose process is gone is taken over. Attempt-log
rows are appended under `flock`, and the caps count every loop's attempts.

`queue.py select --unit U --address A` restricts this checkout's loop (see "The loop");
`next` and `show` (and nothing else) honour the selection only when `HARNESS_SELECTION` names
its file, which `loop.sh` sets, so a selection left from an earlier run restricts nothing.

### Model tiers and the stop rule

A function's run, by its counted attempts. The first model depends on the function's size in
the original: Sonnet builds a function under 128 bytes (`HARNESS_SMALL_BYTES`), where it lands
about as often as Opus for half the cost; Opus builds anything larger, and a function of unknown
size.

| Attempt | Under 128 bytes | 128 bytes or more | Role |
| --- | --- | --- | --- |
| 1 | Sonnet | Opus | Build: write the function from the original instructions |
| 2 | Opus | Opus | Fix round: close the differences left in the committed near match |
| 3 | Opus | Opus | Build again, with what the earlier attempts left |
| after the run | Fable | Fable | One time-boxed try, only for a best of at least 90%, only with `--allow-fable` |

Attempt 2 is always a fix round, whatever its model; a later attempt is a fix round only when
its model is Sonnet or Fable.

The stop rule (`plan` in `lib/workqueue.py`) usually ends a run sooner:

1. From attempt 2 on, an attempt that does not raise the function's best score ends the run.
   Attempt 1 is exempt, so a failed first build still gets its fix round.
2. After two attempts the run also ends unless the best is above 90% (`HARNESS_NEAR`).
3. When the run is over and the best is at least 90%, Fable gets `HARNESS_FABLE_TRIES` tries
   (default 1) if `--allow-fable` (or `HARNESS_ALLOW_FABLE=1`) is given, capped at
   `HARNESS_FABLE_MAX_TURNS` turns (30) and `HARNESS_FABLE_TIMEOUT` seconds (1800). A session
   that hits the time box is stopped and its work is scored like any other; an improvement is
   kept. Unless it left an exact match, the attempt is logged and noted as `timeout`, and its
   tokens, cost and turns are left empty in the attempt log: they are unknown, because a
   stopped session writes no result. Any other session that ends without a result is logged
   the same way.

A run also ends after a session that kept nothing (`failed` or `no-change`) and whose final
message holds a `HEADER REQUEST:` or `UNIT REQUEST:` line for a file the lane may not edit ("Lane
file list"): the next session would only ask again (`loopio.blocked_by`). The function goes on
`revisit_functions.tsv` with the request in `note`, so take it again with `--revisit` once the
change has landed; under `--revisit` it goes on `difficult_functions.tsv`, with the request in
`reason`. A request for a file on the lane's own list, a line whose `(for 0x...)` names only
other functions, and any request when `HARNESS_LANE_FILES` is unset leave the stop rule as it is.
In a small-function group a request ends only the targets it names.

The best score is the highest of every attempt's result and starting score, so a function
that another branch had already raised is judged against that. Usage-limit stops (`limit`),
login failures and dry runs never count; failed, no-change, improved, exact, tampered and
timeout attempts do. Improved attempts are committed, so a later attempt starts from the best source so
far. `HARNESS_TIERS` (default `opus,opus,opus`) and `HARNESS_SMALL_TIERS` (default
`sonnet,opus,opus`) replace the two sequences; neither may name Fable. When only `HARNESS_TIERS`
is set, it is used for every size. `HARNESS_SMALL_BYTES=0` turns the size split off. A function
the queue no longer holds, such as one already on the difficult list, has no known size and is
judged with the regular sequence. A near miss labelled `reference-only` is the one exception:
it never goes to Opus or Fable ("Near-miss labels", `HARNESS_NEARMISS`).

When a run ends short of 100%, `queue.py record` lists the function in the lane's list folder
(outside the repository; nothing is committed):

- **`difficult_functions.tsv`** when it had its full chance: every model of
  the regular sequence was tried and, if its best qualified for Fable, Fable was tried too. The
  queue never takes it again.
- **`revisit_functions.tsv`** otherwise: the stop rule ended it early, or it is
  waiting for a Fable try that was not allowed. Columns: `address`, `name`, `best_score`,
  `attempts`, `last_model`, `listed` (the time of its last attempt) and `note` (why the run
  ended). The queue skips these functions unless `--revisit` (or `HARNESS_TAKE_REVISIT=1`) is
  given. A revisit run starts over and counts only the attempts after `listed`, except for a
  function that was waiting for Fable, which gets its Fable try instead. A revisit that ends
  exact takes the function off the list. A function gets one revisit run: one that ends short
  again moves it to `difficult_functions.tsv`, unless it is left waiting for a Fable try that
  was not allowed, which keeps its row. Listing it again would hand it straight back to the
  same `--revisit` loop.

The queue reads the lists of every lane, so a function one lane listed is skipped by the others.
A list entry only arrives with a lane's loop, however, and the attempt log is shared, so
`--revisit` also takes a function
that is on neither list here but whose last run in the shared log ended short of its full
chance and is not exact: it gets a new run, cut from the log alone (a run ends where the rule
gives no further model, with Fable counted as allowed, so a Fable try continues the run it was
waiting at). A function waiting for Fable stays waiting without `--allow-fable`, and one that
used its full chance is left alone. Without `--revisit` the queue skips all of them.

`queue.py sweep` settles the functions in the attempt log that are on neither list but whose
run the rule has already ended: those attempted before the rule existed. The loop does not run
it; run it once, on a grind branch, after the loops that used the old tiers have stopped; it
writes this lane's lists. It reads matched_set.json too: a function recorded exact is never
listed, and is taken off either list, because a function matched outside the loop has no exact
attempt in the log.

### Deleting destructors

A scalar or vector deleting destructor (`??_G` / `??_E`, about 30 bytes) is generated by the
compiler from its class's real destructor; it has no source of its own, so a session given its
address alone could not finish: the real destructor is another address, and a claim line of
another function is what the claim snapshot, the guard and the Stop hook refuse. The loop now
treats the two as one piece of work (`lib/pairs.py`).

- **Pairing.** The queue (`queue.py next`) classifies functions from their symbols, read in the
  order of the symbol table ("Symbol table and stand-ins"): `??1Cls@@` is the real destructor,
  `??_GCls@@` / `??_ECls@@` (or the older `scalar_deleting_destructor` member form) a deleting
  destructor of `Cls`. A deleting destructor's real destructor is the class's `??1`, checked
  against the first `call` in the original's first 16 bytes (the install is read only for this,
  and only when a deleting destructor is reached). The class and the call must agree; one
  alone is enough when the other is silent. A real destructor's partners are the class's
  deleting destructors whose bytes do not call another function.
- **One session.** Whichever member of the group the queue reaches first is the lead; its entry
  carries `pair` (role, partners, and each partner's state: `exact`, `claimed` or `open`), the
  model follows the largest open function of the group, and the other open members wait behind
  it, so no second session is handed the same pair. `acquire_group` takes the lock of the lead
  and of every partner, or none; `queue.py release` frees them together.
- **Scope.** The claim file lists the `partners`. The guard, the claim snapshot after the session
  and the Stop hook count the pair's addresses as the session's own: it may add, move or
  re-stack their annotations. The Stop hook judges the lead as before and reports each partner
  claimed in the source (`partner 0x...: 62.50%`), and a stand-in in a partner blocks the stop
  too. A round is kept when any member of the group improved (a partner higher than the score
  recorded when the session started, or newly exact) and no member (the queued function or a partner) got worse;
  the Stop hook and `loopio judge` (used by `loop.sh`) decide it the same way. A lead that is
  still not exact stays in the queue for its next tier. `loop.sh` falls back to the queued
  address alone, with a warning, if it cannot read the group. After the session `update-matched-set.sh` records the lead and every partner the source
  claims, and the commit carries a `Harness-Score:` trailer for each.
- **Credit.** A lead that ends exact is logged as exact; each partner the committed round left
  exact gets an `exact` row of its own, so the queue never hands it out. A partner left short
  of exact stays open and leads its own session once the lead is done (the deleting destructor
  is then already exact). When the lead's run ends on the revisit or difficult list, its
  partners go on the same list with the same row (`(with 0x..., its pair)` in the note).
- **No identifiable destructor.** A deleting destructor with no real destructor (no `??1` of its
  class, no call to a function, or a class and a call that disagree, or a call to a named
  function that is not a destructor) is not given to a session: it goes to this lane's
  `difficult_functions.tsv` with attempts 0 and the reason, as a reference-only near miss does
  (the row is added under the file's lock, so two loops add it once). When the only gap is that
  the original's bytes could not be read (the install link is missing, the image will not
  parse), the address is not listed: `queue.py next` skips it for that call and says so on
  stderr (`skipped for this call, not listed`).
- **The prompt** says how a deleting destructor is written here: never by hand, never as a
  `scalar_deleting_destructor` member; its annotation is stacked on the real destructor's
  out-of-class definition above the destructor's own, as `tThreadEvent` and `tWinTimer` do, and
  the real destructor gets an honest body (a claim never sits on a stub or placeholder). The
  pair's partners and their states follow the function's facts.

`HARNESS_PAIRS=0` turns pairing off: every address is handed out alone, as before.

### Boundary errors

`analysis/results/boundary_errors.tsv` lists addresses the analysis records as functions that are
only pieces of one: a fragment of a static initializer, the tail of a neighbouring function, or a
compiler stub with no source line. Each row gives the address, its name in the analysis, the
function it belongs to (`part_of`, when known), the kind and a note. A piece of a function has no
source of its own, and an empty body written only so the harness can score the range is not the
original's code, so `op/` holds no definition for a listed address. The rows whose note begins
"Body kept in op/" are the exception for now: removing their empty bodies changes which compiled
function a neighbouring annotation claims, so they stay until those neighbours are claimed another
way.

The queue never takes a listed address. The matched-set gate lets a pull request drop the entry of
a listed address that was never exact and that no `// FUNCTION:` annotation in `op/` still
claims, with an `INFO` line saying so; an exact entry can never be dropped this way. A row comes
off the list when the analysis is corrected and the whole function is claimed at its real start.

The gate reads the list from the pull request itself, so the pull request that adds a row is where
the row is justified: its description says why the address is a piece and not a function, and what
`part_of` and `kind` rest on (the bytes at the address, the function that jumps or falls into it).
Review checks each new row against that, since the gate cannot tell a real boundary error from a
convenient one.

The exception prolog that VC6 puts at the start of a function with an exception frame (`mov eax,
<table>; call __EH_prolog`, 10 bytes) is not listed: `ghidra/scripts/join_eh_prologs.py` joins
each such prolog to the body that follows it in `functions.csv`, so the function starts at its
real entry point.

When a pull request joins functions this way, the gate does not hold a never-exact entry to its
score in the base when the address is a joined entry (its row is tagged `eh-prolog-joined`) or the
body 10 bytes after one, and its size in the pull request's `functions.csv` differs from the
base's or it is no longer a function: that score was for the prolog or the body alone. It says so
with an `INFO` line. Any other change of size is held as before, and an exact entry is always
held.

An entry whose name says deleting destructor (`scalar_deleting_destructor` /
`vector_deleting_destructor`) but whose recorded symbol is a plain destructor (`??1`) was scored
against the wrong function: the destructor body, not the deleting destructor at the address. The
gate lets a pull request drop such an entry when it was never exact and no `// FUNCTION:`
annotation in `op/` still claims it, with an `INFO` line saying so (`matched.release_misscored`).
This happens when a class's destructor becomes inline in its header, as the original wrote it, and
the unit the address belongs to no longer emits anything to score.

## The loop (`loop.sh`)

```sh
harness/loop.sh --dry-run        # everything except calling claude: no commit, no reset
harness/loop.sh --once           # one function
harness/loop.sh --max 20
harness/loop.sh --unit Tiger/tsay.cpp            # one grind batch: one unit, in address order
harness/loop.sh --once --address 0x006d2800      # a chosen function; both flags repeat
harness/loop.sh --unit Tiger/tsay.cpp --brief ~/notes/tsay.md    # with a batch brief
harness/loop.sh --allow-fable    # Fable's one try for near matches (best at least 90%)
harness/loop.sh --revisit        # also take functions on revisit_functions.tsv
harness/loop.sh --lean ~/grind/lean-instructions.md   # see "Lean sessions"; or --no-lean
harness/loop.sh --group-small 4  # up to 4 small functions of one unit per session; see below
```

`--brief FILE` appends a batch brief to every session's prompt, after a `---` line: working
notes for one batch, such as what the unit's classes do, that are never committed. The file
must lie outside the worktree and must not be empty; a relative path is taken from the
directory the loop was started in. The loop copies it into `$HARNESS_STATE/brief.md` at the start,
where a session cannot change it, and sets `HARNESS_BRIEF` to that copy; each attempt's
`.prompt.md` shows exactly what the session was given. If the prompt cannot be built (the copy
has become unreadable, say), the loop stops before starting the session.

`--unit` takes a unit path from `op/UNITS.tsv` and `--address` a function address; each may
be given more than once. Before the first round the loop runs `queue.py select`, which resolves
them against the queue and writes the open functions they cover, in address order, to
`$HARNESS_STATE/selection.json`; `queue.py next` then takes only those, and the loop stops with
`OK    nothing left to take in the selection` when each is exact, difficult, at its attempt
cap, or held by another loop. A selection with no open function at the start is an error. The selection is resolved once, from
the unit map as it was when the loop started, and lives in the harness state, which a session
cannot edit. An unknown unit or a malformed address (anything but up to eight hex digits,
with or without `0x`) stops the loop before any round. Without
these flags the loop takes the whole queue in its own order.

Each round: `queue.py next` claims the function and picks the model; `build-and-verify.sh` gives its
starting score; the claim goes to `$HARNESS_STATE/claim.json`; the prompt is rendered from
`prompts/function.md`, with the context pack and handoff notes appended; `claude -p --model
<tier> --output-format json --settings hooks/settings.fragment.json --permission-mode acceptEdits
--strict-mcp-config` (plus the lean-session flags) runs with `HARNESS_FUNCTION_SESSION=1`, under
the time box when it has one;
then `update-matched-set.sh` judges. An improvement is committed on the current branch, source
only (`feat(op): match <name> (<address>)`, the score change in the body, a `Harness-Score:`
trailer; "Lanes commit source only"). Anything else is
undone: the worktree is reset to the commit the round started from. Tokens, cost, turns and seconds of every attempt go to
`$HARNESS_STATE/attempts.tsv`, and the prompt, pack, command line, output and verification JSON
of each attempt to `$HARNESS_STATE/attempts/`.

Before the first round it refuses to start if `ANTHROPIC_API_KEY`, `ANTHROPIC_AUTH_TOKEN` or a
Bedrock or Vertex switch is set, if `claude auth status` does not show a logged-in subscription,
if the branch is `main` or `develop`, or if the worktree has any uncommitted change, tracked or
untracked (it resets the worktree after a failed attempt).

The hooks are the first line; the loop does not rely on them. After each session, before any
scoring, it checks `git status --porcelain --untracked-files=all` outside the source tree and
that `HEAD` has not moved. If anything changed, the attempt is not scored: it is recorded as
`tampered` (counted against the cap) and the worktree is reset to the round's starting commit.
Otherwise it removes ignored files under `harness/`, `toolchain/`, `analysis/`, `ghidra/`,
`scripts/` and `oracle/` (a planted `__pycache__` cannot run) and scores with the committed
verifier. A login failure mid-run stops the loop. A usage-limit stop
sleeps `HARNESS_LIMIT_SLEEP` (300 s) and retries the same function. Run it in its own worktree on
a `grind/` or `feature/` branch, and from a workspace Claude Code already trusts (an untrusted
workspace ignores the project's permission rules; the hooks and `--allowedTools` still apply).

### Small-function groups

Every session pays the same overhead before it writes a line: the prompt and lean
instructions, the context pack, start-up, the unit's first build, and the checks of the round.
For a function of a few dozen bytes (a thunk, an accessor, a small constructor) that overhead is
most of the session. `--group-small N` (`HARNESS_GROUP_SMALL`) gives one session up to N such
functions at once (`lib/multi.py`); it is off by default (0), and a round with one function
behaves exactly as without the flag.

`queue.py next` takes the next function as usual (the lead). If it is at most `--group-bytes`
(`HARNESS_GROUP_BYTES`, 64) bytes of original code, it adds the next open functions in queue
order that lie in the same row of `op/UNITS.tsv`, are each at most that size, and would get the
same model and role on their own, until the group has N. A function with a deleting-destructor
pair, a Fable try, or a function on another model or role (a second attempt, say) is not
grouped: it gets its own session later. Each member's lock names the lead, so releasing the lead
releases them all. The group's entry lists every member in `targets`, in address order.

The session's prompt is `prompts/group.md` (every target, with its size, names, starting score
and attempt number, and one `build-and-verify.sh` command for all of them) followed by the rules
of `prompts/function.md` from its deleting-destructor section on. The pack (`pack.build_group`)
gives each target in address order its original instructions (disassembled, or its bytes without
capstone), its pseudo-C (an equal share of the usual cap) and its callees, then once for the
group the class declarations and an exact function nearby. The claim lists every target, so the
guard lets the session write each one's claim line, and the Stop hook lets it finish when the
build is clean, no target holds a stand-in, at least one target is above its starting score and
none is below it. The lead's starting score is scored before the session as usual; the others'
are what the lane's matched set records, which is what `update-matched-set.sh` compares with.
The loop's log shows the group, such as
`INFO  group 0x00401000,0x00401010 sonnet (baseline 0.00%,0.00%)`.

After the session each target is judged on its own, as one function is: exact, improved, no
change (not claimed, or at its starting score) or failed (claimed but not scored, below its
starting score, or holding a stand-in). One bad target does not cost the others:

- When some target is kept, every target that is not gets its definition back as it was at the
  round's start (its annotated definition, through its closing brace), or loses it when it had
  none; `update-matched-set.sh` then runs again on the targets, and the round goes on with that
  result. Header edits and other shared changes stay with the kept targets.
- A definition that cannot be put back alone (claimed in a header, stacked with another claim,
  or a claim the session moved or removed), a second run that is not clean, or a kept target that
  scores lower in it, keeps nothing: the round is reset as for one function. A target at its
  starting score whose definition cannot be put back is left as written when the build is clean.
- The stand-in scan, the symbol-table sync and the whole-tree checks run once on what is kept. If
  one of them fails, the whole group is reset; the loop does not search for the target that
  caused it.

What is kept is one commit for the group: `feat(op): match 3 small functions in <unit>` (or
`improve`), one body line per target, and one `Harness-Score:` trailer per kept target, so the
landing step and `tools/unlanded.py` read each address's result as they would from separate
commits. One commit, not one per target: the targets share a unit file and often a header, so
separate commits would mean splitting one file's change by function and building each step.

Each target gets its own row in the attempt log, with its own outcome and scores, and its own
handoff note when it did not end exact; the revisit and difficult lists settle each one under the
usual stop rule. In a committed round a target's outcome is its verdict; in a reset round a kept
target is logged `failed` (its gain was undone) and the others by their verdicts; a time box
makes every target that is not exact `timeout`. The session's tokens, cost, turns and seconds are
split evenly between the targets, the first ones taking the remainder, so the rows of a session
add up to what it spent: a lane's spend summed from the log is the same as without groups.

### Lean sessions

A function session needs a page of rules, not the repository's whole `CLAUDE.md` and
`AGENTS.md`. `--lean FILE` (or `HARNESS_LEAN_INSTRUCTIONS=FILE`) gives every session that file
instead: the loop runs `claude` with `--setting-sources user`, so neither the project's nor the
local settings are read and no `CLAUDE.md`, `CLAUDE.local.md` or `AGENTS.md` is loaded, and with
`--append-system-prompt` holding the file's text. The hooks still apply: they come from
`--settings hooks/settings.fragment.json`, which is loaded whatever the setting sources, and the
tool list from `--allowedTools`. Every session also runs with `--strict-mcp-config` and no
`--mcp-config`, so no MCP server starts.

The project settings' permission rules do not apply in a lean session either. What they denied
is covered by the guard hook (`lib/guard.py`), which the fragment runs on `Read`, `Grep` and
`Glob` as well as on edits and `Bash`: private files (`work/private/`, the Wine
prefix, the test key data, any `.reg` or `.env` file outside the repository) are never read, by
any tool or command. The Bash side refuses on sight rather than parsing: any command that
contains `private`, `testkey`, `wine/prefix`, `.reg` or `.env` in any letter case, uses `$` or a
leading `~`, or has a glob or brace pattern that could expand to one of those names or reaches
outside the repository. Over-refusal is deliberate (it costs a session one turn). A second layer
does not depend on the hook: the fragment's `permissions.deny` holds `Read(//**/private/**)`-style
rules (Read rules also cover Grep and Glob) and `Bash(*private*)`-style rules, and settings
passed with `--settings` apply under `--setting-sources user` (checked on the CLI); edits outside the rebuilt source tree, `reference/` included, are denied;
and `Bash` runs only the verifier and read-only commands, so no `git push`, `gh` or `git config`.

The lean file is working material that is never committed: it must lie outside this worktree
(checked as for `--brief`), and the loop copies it into `$HARNESS_STATE/lean.md` when it starts.
The loop refuses to start without one unless `--no-lean` (or `HARNESS_NO_LEAN=1`) says to give
sessions the repository's instructions as before; the loop proof uses that. Each attempt's
`.command.txt` shows the command line the session got, with the lean file's path in place of
its text.

### Context pack

Before each session the loop builds a pack for the function (`lib/pack.py`; the attempt's
`.pack.md`) and appends it to the prompt after a `---` line:

1. Ghidra's decompiled pseudo-C, read from `$SFCOP_WORK/ghidra/decomp/<address>.c`
   (`HARNESS_DECOMP` overrides the directory). `ghidra/scripts/export_decomp.sh` writes that
   cache headless from the project, read-only, for every non-library function (26,399), or for
   an address list given as its argument; it skips what is already there.
2. The direct callees (`call rel32` targets that are function starts), with their prototypes
   from `functions.csv`, the file under `op/` that already holds one, and the symbol a call to
   it must name with its calling convention (the symbol table above).
3. The declarations of the classes it touches, its own first, from the headers under `op/`;
   classes declared in no header are named so the session searches before declaring one.
4. One function already exact in `matched_set.json` from the same class, or else the same unit,
   nearest by address, as it stands in the source.

For a `reference-only` near miss the pack opens with its wrong references ("Near-miss labels").
Each section is capped and the whole pack is cut at `HARNESS_PACK_MAX` characters (12000), at
a line end with a note of what was cut. A missing input leaves a one-line note in its section,
never a failed round; `HARNESS_PACK=0` leaves the pack out.

### Handoff notes

After every scored attempt that does not end exact, the loop writes a note
(`lib/notes.py`) to `$SFCOP_WORK/harness/shared/notes/<address>.md`: the attempt's model,
outcome and scores, the remaining differences from the verifier (the function's score line
and up to eight differing instructions or relocation errors), and the session's own account.
The prompt asks a session that stops short of 100% to end its last message with a `HANDOFF:`
section (what it tried, what remains, what it suspects); without one, the note keeps the end of
its last message. The next attempt's prompt carries the newest two notes, at most 3,000
characters, after the pack. Notes live only in the harness state, never in the repository.

### Near-miss labels

A near miss is a claimed function that is not exact. `lib/nearmiss.py` gives each one a label,
with no model, from its own comparison in the build folder of the last run (`result.json`,
`diff.txt` and the unit's object): it rebuilds the masked comparison the scorer made
(`target.build`, from the object and the original's bytes) and reads the differing rows of the
side-by-side listing. It never compiles, never edits source and never writes into the
repository.

```sh
python3 -m harness.lib.nearmiss                    # every non-exact claim of the last --all
python3 -m harness.lib.nearmiss 0x005fb3af         # one function (after a run that scored it)
python3 -m harness.lib.nearmiss --unit Tiger/tsay.cpp
python3 -m harness.lib.nearmiss --tsv              # or --json, with the references
python3 -m harness.lib.nearmiss --store            # also store the labels (below)
python3 -m harness.lib.nearmiss --parked           # stored reference-only functions that wait
```

One label per function, the first of these that holds (the order is the precedence):

| Label | Holds when |
| --- | --- |
| `reference-only` | The rebuilt and original bytes have the same length and differ only inside fields of relocations the scorer marked mismatch, and every differing row of the listing holds a relocation field: a call, vtable or data reference reaches another address than the original's. Also when no byte differs and nothing mismatches but objdiff still counts a row holding a relocation |
| `order` | No relocation mismatches, and the differing rows hold the same instructions on each side (the same multiset of instruction text), in another order |
| `stack` | No relocation mismatches, every differing row has an instruction on both sides, and each row is equal once esp/ebp displacements and the frame size (`sub`/`add esp, N`) are masked, with registers masked as well where a row needs it; at least one row needs the stack mask. A function whose slots and registers both differ is `stack` |
| `registers` | No relocation mismatches, every differing row has an instruction on both sides, and each row is equal once register names are masked |
| `structural` | Anything else: instructions missing or extra, other operands or sizes, a wrong reference together with a body difference, a function with no comparison to read. A function the rules do not fit cleanly is `structural`, never a cheaper label |

Each record also has the score and the number of differing rows. For a `reference-only`
function it lists each wrong reference: the relocation's offset, the symbol the source names,
the address the original reaches, and what the symbol table (`analysis/symbols/STARFLEETOP.tsv`)
has there (name, class, symbol and declaration; or that the row has only a name; or that there
is no row), the claim's file and symbol when the address is claimed, a vtable's class from
`ghidra/exports/vtables.csv`, and the scorer's reason. A `reference-only` function is parked,
with a reason that starts with one word, when no session can fix it yet:

- `unnamed`: a target has no symbol in the table (a level 1 row, or no row): it waits for the
  callee to be named;
- `evidence`: the source already names the symbol the table gives each target, and the scorer's
  evidence places that symbol at another address: for the integrator;
- `objdiff`: the strict check passes every reference and objdiff still counts a row: no source
  change can help.

**Stored labels.** `--store` writes the records to `nearmiss_labels.tsv` in the lane's list
folder (`$HARNESS_LISTS/<lane>/`, beside the revisit and difficult lists; `HARNESS_NEARMISS_LABELS`
overrides): `address`, `name`, `unit`, `label`, `score`, `differing`, `wrong_refs`, `waits` and
`labelled`. A run over every function replaces the file; a run for some addresses replaces their
rows, and an address that is exact now loses its row (with `--unit`, every address the unit
scored). Only this lane's file is read. The loop
labels every near miss after its startup `--all`, labels the round's function after its starting
score (copied to the attempt's `.nearmiss.tsv`) and again after an improvement is committed.

**What the loop does with it** (`route` in `lib/workqueue.py`, called from `next_entry`; on by
default, `HARNESS_NEARMISS=0` turns it off): a function whose stored label is `reference-only`
is never escalated. An Opus attempt goes to Sonnet instead, and its context pack opens with the
list of wrong references (within `HARNESS_PACK_MAX`); it gets no Fable try; and a parked one is
not taken at all. A parked function is relabelled only by the loop's startup `--all` (or by
running the command by hand), never by a round, since it gets none: it stays parked until the
next loop start after its callee is named. A reference-only function whose run reaches the Fable
step is put on the lane's `difficult_functions.tsv`, with a reason saying it is a reference-only
near miss with its regular attempts used, so it is not skipped without a trace. Nothing else about the tiers, the stop
rule or the attempt caps changes: the attempts it does get are counted as usual.

**Rules from fixes.** The prompt asks a session that takes its function to 100% from a lower
starting score to end with one line, `RULE: <what the diff showed> -> <the source change that
fixed it> (for 0x<address>)`, in source terms. `python3 -m harness.lib.nearmiss --rules` (or
`--rules --tsv`) collects every such line from the attempt transcripts (`*.claude.json`) of
every state folder under `$SFCOP_WORK/harness/`, with the attempt and the function's label when
that attempt started, when the attempt has a `.nearmiss.tsv`. It only reads; a line without the
arrow or the `(for 0x...)` part is ignored.

**The published summary.** `landing.sh` writes the labels of every claimed function its build
left short of exact, contributors' as well as lanes', to `analysis/results/nearmiss.tsv`, with the
`--tsv` columns above (`address`, `name`, `unit`, `label`, `score`, `differing`, `wrong_refs`,
`waits`), sorted by address. It is committed with the landing, so anyone who clones sees why a
function sits where it does without a build of their own. Only the build's own comparison goes in:
a lane's prompts, outputs, costs and attempts stay in its state folder. The lane's own
`nearmiss_labels.tsv` is unchanged and is still what the loop routes by.

## Proof

Both transcripts are in `proof/results/`; the source used is the SDK's, copied into
`$SFCOP_WORK/harness/` and never into the repository.

**Round trip and refused regression** (`proof/proof.sh`, about 40 s,
[`proof/results/proof.txt`](proof/results/proof.txt)). The SDK's `DynamicAllocator.cpp` is the
source root's only unit, compiled with the SDK's Release flags; `tDynamicAllocator::Instance`
(0x006fc690) is claimed with one annotation.

1. `build-and-verify.sh 0x006fc690`: **100.00% exact** (112 bytes; 10 relocations: `operator new`
   and the constructor checked against their known addresses, `__except_list` 4 times, 4
   unverified: the EH state label and the singleton pointer, used consistently). Exit 0.
2. `update-matched-set.sh 0x006fc690`: recorded at 100.00% in the proof's `matched_set.json`.
3. One line broken (`== NULL` to `!= NULL`): **97.93%**, `REGRESSION: matched_set.json has
   100.00%`, the differing instruction shown (`jne` against `je` at +0x1d), exit 1.
   `update-matched-set.sh` refuses too, and the matched set's hash is unchanged.
4. Line restored: 100% again; nothing to record.
5. The entry deleted from the matched set: `--all` alone passes (exit 0), `--all --base` with the
   set from step 2 reports `REGRESSION: matched_set.json drops the entry`, exit 1.

**One function through the loop** (`proof/loop_proof.sh --standin`, about 30 s,
[`proof/results/loop_proof_standin.txt`](proof/results/loop_proof_standin.txt)). A scratch git
repository under `$SFCOP_WORK/harness/loopproof/` holds a copy of this checkout with the SDK
tree as `op/`; the queue holds `tDynamicAllocator::LockDownAllocator` (0x006fc750), whose code
is there but unclaimed. `loop.sh --max 2` runs with `HARNESS_CLAUDE` set to
`proof/standin_agent.py`, a scripted stand-in that makes the calls a session would: the guard
denies its edit of `matched_set.json` and its `update-matched-set.sh`, the Stop hook blocks it
before any change, the guard allows the annotation in `op/`, build-and-verify says 100% exact,
the Stop hook then allows it.

- Round 1 (Opus, build): the stand-in also writes `harness/lib/planted.py` behind the guard's
  back. The loop refuses to score, records `tampered`, and resets the worktree; the planted file
  and the annotation are gone and nothing is committed.
- Round 2 (Sonnet, fix round): the same without the tampering. `update-matched-set.sh` records
  it and `loop.sh` commits `feat(op): match tDynamicAllocator::LockDownAllocator (0x006fc750)`
  with the source line and the matched set.

**One function through the loop with a real session** (`proof/loop_proof.sh`, about 1 minute,
[`proof/results/loop_proof.txt`](proof/results/loop_proof.txt)). The same scratch setup, with one
Opus `claude -p` session: it added the annotation, build-and-verify said 100% exact, the Stop hook
let it finish, and the loop committed it (6 turns, 37 s). It needs `claude auth login` on this
machine. The scratch `op/` is the SDK tree alone with an empty matched set: an earlier run
copied the checkout's own units, where the function is already claimed, and its session deleted
that other unit's annotation to get past the double claim, which led to the claim-line rule under
Hooks.

## Limits and open points

- **Fable tier.** Sonnet (under 128 bytes) or Opus builds, Opus does one fix round and tries
  once more; Fable gets one
  time-boxed try at a near match (best at least 90%) and only when explicitly enabled
  (`--allow-fable`); it is off by default.
- **Unverified relocations** are accepted when used consistently, because most data symbols have
  no known address yet. As names are added to `functions.csv` and the analysis results, more of
  them become checked; the counts are in every result line.
- The game's own compile flags are not known; the only profile so far is the SDK's (`units.json`,
  `SRC_LAYOUT.md`).
- One compile per call, 4 to 6 s for an SDK-sized unit under QEMU; `--all` compiles each unit
  holding a recorded function once.
- `toolchain/bin/msvc-run` works out the SFCOP root as three levels above itself, which is wrong
  inside a worktree under `.claude/worktrees/`; the harness sets `SFCOP_ROOT` itself.

## For `scripts/check.sh`

`scripts/check.sh` is not this package's to edit. It should gain:

```sh
echo "== harness tests"
python3 -m pytest harness/tests -q
echo "== matched set holds, and holds the base branch's"
sh harness/build-and-verify.sh --all --base "origin/${GITHUB_BASE_REF:-develop}"
```

The second step needs the base branch fetched (`actions/checkout` with `fetch-depth: 0`, or a
`git fetch origin develop`). It compiles nothing while both matched sets are empty, and needs the
toolchain image and the exe on the runner once functions are recorded.
