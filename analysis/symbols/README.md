# Symbol table

`STARFLEETOP.tsv` has one row per function of the original (Orion Pirates 2.5.5.2): every
function and thunk of `ghidra/exports/functions.csv`, so nobody invents a name for a function
that is not decompiled yet. Exception funclets are not functions and have no row. It is not
part of the interface (`docs/INTERFACE.md`) yet.

Tab-separated, one header line, sorted by address, LF, no quoting.

| Column | Meaning |
| --- | --- |
| `address` | `0x` and 8 lowercase hex digits |
| `kind` | `function`, `thunk`, or `folded` (a second real name for a body the original folded into the address above it) |
| `name` | The original identifier when evidence gives one, else `fn_<address>` |
| `class` | The class the evidence or the vtable export gives; `tVtbl_<vtable address>` for a vtable class that has no evidence name; else empty |
| `symbol` | Level 2: the MSVC mangled name a call to this function must use; empty until known |
| `symbol_evidence` | Where `symbol` came from; empty when `symbol` is empty. `claim`: what the claiming unit compiled, which always tracks the build (a seed replaces any other value of a claimed address, and `add` refuses a claimed row); `mangled`: functions.csv; `callers`: every exact caller's relocation names it; `add`: written by `tools/symbols.py add`. A `callers` symbol is provisional: `add` may replace it with another (evidence becomes `add`); `mangled` and `add` values are first-writer-wins |
| `declaration` | Level 2: optional C++ declaration text; empty until known |
| `evidence` | Where `name` came from: `claim` (the symbol the claiming unit compiled), `mangled` (functions.csv), `sdk` (an SDK library match), `rtti`, `fid` (Ghidra function id); `vtable` and `none` mean the name is the placeholder `fn_<address>` (`vtable`: the class is known from a vtable slot) |

A placeholder is never evidence: a name or class component such as `fn_<address>`, `FUN_<address>`,
`tObject_<address>`, `c_<address>`, `c_<Class>_Field<N>` or `vfunction<N>` is not recorded as a
name (`tVtbl_<address>` is the one placeholder class, naming a vtable that has no evidence name).

Level 1 (`address` to `evidence`) is complete from the start. Level 2 (`symbol`, `declaration`)
fills in as it becomes known. One address has one primary row; only a `folded` row (written by
`fold`, below; the seed writes none and keeps those it finds) may repeat an address, and one symbol appears once in
the whole table.

## Who edits it

The table is edited through `tools/symbols.py` only, never by hand:

```
python3 tools/symbols.py check
python3 tools/symbols.py add <address> <symbol> [--declaration TEXT]
python3 tools/symbols.py reclass <address> <class> --evidence TEXT [--force]
python3 tools/symbols.py replace <address> <symbol> --reason TEXT
python3 tools/symbols.py fold <address> <symbol> --reason TEXT [--confirm-identical]
python3 tools/symbols.py show <address>...
```

`add` fills level 2 for a row whose `symbol` is empty; the first writer wins. The first fill
of the whole table is `analysis/scripts/seed_symbols.py`, which reads a finished
`harness/build-and-verify.sh --all` build; a re-run keeps the values `add` wrote.

## When you add, rename or remove a claim

A claimed row's `symbol` is what the claiming unit compiled, so it changes with the claims. After
`harness/build-and-verify.sh --all`, run `python3 tools/symbols.py claim [<address>...]`: it sets
each current claim's row to the build's symbol (evidence `claim`), replacing a `callers` value
and printing each replacement, and, with no address, resets a `claim` row whose address is no
longer claimed. A `mangled` or `add` symbol that differs from the build's is not replaced: `claim`
prints an `ERROR` naming the address, both symbols and the evidence, and exits 1, unless
`--replace-evidence` is given. `check`, with a current build present (one made from this tree),
fails until the table agrees with it.

## Correcting a class

The `class` column is seeded from analysis and can be wrong. `reclass` sets a row's class and,
where the name starts with the old class, the class part of the name; a constructor or destructor
of the old class (compared by its last `::` component) becomes the placeholder `fn_<address>`
with evidence `vtable`: the table requires `vtable` or `none` for a placeholder name, and `vtable`
is what rows of a known class use, so the previous evidence is not kept. It never changes
address, kind or a symbol. `--evidence` is required; the table has no column for it, so it is
printed and belongs in the commit message. It refuses a row with `mangled` evidence, and a claimed
row, or a row that has a symbol (it still encodes the old class until rebuilt and claimed), unless `--force` is given. A repeat is a
no-op.

## Correcting a held symbol

An `add` or `callers` symbol is the first writer's guess, and a caller's local stand-in class can
make it a wrong one. `python3 tools/symbols.py replace <address> <symbol> --reason TEXT` corrects
it: the new symbol becomes the row's, with evidence `add`, and the `class` column follows the new
symbol's class when it was empty or the old symbol's (the name changes as `reclass` changes it);
a class from other evidence is left as it is. It refuses unless the last
`harness/build-and-verify.sh --all` was made from the current tree (its `breaks.id`; `--build`,
`--src-root`) and one of its exact functions' relocations names the new symbol at the address
(that build's `reloc_breaks.tsv` or `table_breaks.tsv`): make the callers use the right declaration first,
rebuild, then replace. It also refuses a `claim` row (the landing owns it), a `mangled` row, a
row with no symbol (use `add`), a symbol with a placeholder class (the rule `add --callee`
applies), a symbol held at another address, and a symbol whose name disagrees with a named row.
The reason is printed, not stored (the table has no column for it), and belongs in the commit
message. The landing's seed recomputes the `class` column of a row that is not claimed, but keeps
a class that a kept `add` symbol decodes to when no other evidence (a vtable, a name) gives one,
so the class `replace` sets survives a landing with its symbol; a `--reseed` drops it.

## One body under several names

The original's linker shares one body among identical functions, so one address can be called
under several real names (a four-byte getter of many classes, say). `python3 tools/symbols.py fold
<address> <symbol> --reason TEXT` records a second name as a `folded` row right after the
address's primary row: name `fn_<address>`, evidence `none`, the class the symbol decodes to,
`symbol_evidence` `add`. It has the same evidence gate as `replace` (an exact function's
relocation names the symbol at the address in the current tree's last `--all`), and it refuses a
placeholder or stand-in class (the harness's classifier, `harness/lib/twoclasses.py`), a symbol
already anywhere in the table, and an address whose primary row has no real symbol. A wrong fold
silences the harness's checks for that name, so `fold` prints the function's size from
`functions.csv` and refuses one over 16 bytes unless `--confirm-identical` says that a person
compared the bodies the names stand for. The reason is printed, not stored. The seed keeps folded
rows in both modes; the harness (`symtab.load_folded`, `funcs.add_folded`) classes a call through
any name of such an address `folded`. Folded names are not evidence for scoring: no relocation
is verified or refused because of them. A call through a second name is credited only by a proven
row of `harness/second_names.tsv` (`harness/README.md`, "Second names of shared bodies").

## The data symbols: `STARFLEETOP.data.tsv`

`STARFLEETOP.tsv` has function rows only. Objects built from `op/` that define a polymorphic class's
constructor or destructor also emit run-time type information, and the table gives a program that
places symbols by evidence from the executable no address for it. `STARFLEETOP.data.tsv` holds
those addresses. Like the table, it is not part of the declared interface (`docs/INTERFACE.md`);
it joins it on the same footing, and a program that builds on this repository may use it to place
data symbols.

Tab-separated, `#` comment lines first, then one header line (`address`, `kind`, `symbol`,
`evidence`), sorted by address, LF, no quoting.

| Column | Meaning |
| --- | --- |
| `address` | `0x` and 8 lowercase hex digits |
| `kind` | `type_descriptor` (`??_R0`: the record starting with the `type_info` vftable pointer) or `vftable` (`??_7`: address of the first slot) |
| `symbol` | The decorated symbol an object's definition has: `??_R0` + the descriptor's name string without its dot + `@8` (`.?AVfoo@@` gives `??_R0?AVfoo@@@8`; builtin and enum names derive the same way); `??_7<class>@@6B@`, or `??_7<class>@@6B<base>@@@` for a class's vftable at a nonzero offset |
| `evidence` | `rtti`: found in the executable by structure, not by a name list |

Not in it: `??_R1` to `??_R4` (the records an object defines for itself; their addresses are
derivable, but their decorated names are not written yet), the exception type tables
(`__TI...`), and any vftable whose name cannot be derived with certainty: a class with several
vftables gets a row for the one at offset 0 and for one at another offset only when exactly one
base of the class's `??_R2` array sits at that offset without a virtual base; the rest are left out
(99 of 2149 at the time of writing, all at nonzero offsets, plus one vftable that two places
reference). A class the original has no descriptor for has no row, whatever a source file
declares (a placeholder class, or `struct` where the original has `class`).

`python3 tools/rtti_symbols.py generate` writes it from the executable (after checking the
executable's hash against `analysis/results/retail_hashes.sha256`); `python3 tools/rtti_symbols.py
check` regenerates it in memory and fails when the committed file differs, and prints an INFO line
and passes where there is no install. `scripts/check.sh` runs `check`.
