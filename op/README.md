# op/: the decompiled original

One file per original translation unit, at the original's path with the drive and project root
dropped (`docs/CONVENTIONS.md` §2 and §3). `UNITS.tsv` maps every function in
`ghidra/exports/functions.csv` to exactly one unit; `harness/units.json` gives each unit its
compile profile. `X86_ASSEMBLY.tsv` lists everything here that is x86 assembly and must be replaced
in a port to another processor (`docs/INTERFACE.md`, "x86 assembly"). Until a unit's first function
is decompiled its file is a placeholder: a comment block with the unit's address range and evidence,
and no code.

## Layout

| Directory | Original | Evidence so far |
| --- | --- | --- |
| `Source/` | `SFC2_5\Source`: the game proper | assertion paths; the SDK's scripting and network objects |
| `Meta/` | `SFC2_5\Meta`: the Dynaverse client | assertion paths |
| `Common/` | Taldren's utility layer (`Common\`) | assertion paths; the SDK's shared library |
| `Switch/` | the `nSwitch` network layer (`Switch\`) | assertion paths |
| `Tiger/`, `dmp3d/` | the inherited platform and 3D libraries | assertion paths; the SDK's libraries |
| `unsorted/` | units whose original file is not known yet | class names, address pages |
| `port/` | not original: the headers the two compile modes need | |

`Tiger/` and `dmp3d/` are mostly the same code in Empires at War, and the game proper is about half the same (`docs/DESIGN.md` §7.5). When that second module starts, the two libraries move to a tree both games share; until then everything here is Orion Pirates 2.5.5.2 only, annotated `STARFLEETOP`.

## UNITS.tsv

One row per unit, in address order:

| Column | Meaning |
| --- | --- |
| `unit` | path under `op/` |
| `first`, `last` | address of the unit's first and last function |
| `functions` | number of functions (EH funclets and thunks included) in that range |
| `evidence` | `assert-path`, `sdk-member`, `class`, `marker` or `page` (below) |
| `profile` | compile profile in `harness/units.json` |
| `header` | path of the unit's own header under `op/`, where one is evidenced |

A function belongs to the unit whose `first`..`last` range holds its address; ranges never
overlap, because the linker kept each unit's functions together.

- `assert-path`: an absolute source path in an assertion string the function uses. A relative
  path (`.\DataStore\...`, `..\Common\...`) is where an `#include` led, so it marks code inlined
  from another file and is not evidence of the unit.
- `sdk-member`: the function's bytes match an SDK library function whose object was compiled
  from one source file (the object's `.file` record). Inline and template functions, which every
  object that uses them emits, are not evidence. The SDK's script projects keep their copy of the
  game's shared source under `SCRIPTS\Shared`; it maps to the same directories as the game's.
- `class`: functions of one class that no unit above holds, in `unsorted/<Class>.cpp`
  (`Outer__Inner.cpp` for a nested or namespaced class).
- `marker` and `page`: everything else, in `unsorted/fn_<page>.cpp` by 4 KB address page, with a
  new unit at each object start (below). Where a class unit or an object start splits a page into
  several runs, only the first run is `fn_<page>.cpp`; each later run is named by the address of
  its own first function, `fn_<first address>.cpp`, not by the page. A run that begins at an
  object start is labelled `marker`, any other `page`.

`analysis/results/unit_added_functions.tsv` lists the functions found after the tree was laid out.
They start no unit: each belongs to the unit beside it, so finding one renames no file. An object of
the original that holds nothing but such functions therefore has no file yet, and they sit in a
neighbour's range, past the object start.

`analysis/results/unit_names.tsv` gives such a `marker` or `page` unit a readable name: the class
of the game that alone has members in it and holds at least half of its functions and of their
bytes. A namespace is not a class, and a unit under an open claim keeps its address.
So does, for now, a unit whose class is nested or in a namespace. Where another
file has the class's name, the unit's first address follows it (`tFighterSpec_00401B2D.cpp`). The
name says what is in the file, not what the original called it: no function moves, the label stays,
and two files of one class stay two, because the executable shows no sign that they were one. Such
a unit with several classes, with none, or with a class whose name is not the original's keeps its
address as a name.

### Object starts

Each object the original compiled with the game's common header begins in `.text` with a pair of
compiler-generated static initializers that test and set one shared guard bit; the first of the
pair has one exact shape. `tools/object_markers.py` finds them in the executable and writes
`analysis/results/object_markers.tsv`: each marker's address and the object's first function, the
first function after the pair that is not an EH funclet (the pair itself is not in
`ghidra/exports/functions.csv` and belongs to no unit). `python3 tools/object_markers.py check`
compares the committed file with the executable.

An object start is a hard boundary: no `class`, `marker` or `page` unit runs across one, and a
class whose functions lie on both sides keeps its largest run, as for any other class split. An
`assert-path` or `sdk-member` unit, or a unit recorded functions hold together, is not split; an
`assert-path` or `sdk-member` unit that runs across a start stops the generator with an error,
because the evidence or the marker is wrong. A marker says only that an object starts there: the
stretch between two starts may still hold several objects (one that does not include the header
has no marker), so nothing is joined across a page because of it.

`analysis/results/object_marker_holds.tsv` lists starts the generator does not apply yet, each
with its reason: a start inside a unit whose claimed functions after it would have to move to the
new unit's file (the move and the removal of the row are a pull request of their own, checked
with `harness/build-and-verify.sh --all`), or inside a unit an open claim or reservation covers.

A function can also be recorded in a unit: `analysis/results/unit_evidence.tsv` lists its address,
the unit and the reason (a compiler experiment, the image's layout), for evidence that the
inputs above do not carry. A recorded function joins a unit that other evidence already names, and
the unit keeps that evidence's label; the generator stops with an error on a row that names any
other unit or no function.

Functions between two anchors of a unit belong to it, and EH funclets right after its last
function stay with it. When the evidence would put one unit in two places, the unit keeps its
largest run of anchors and the others are dropped. A directory or file name the evidence spells
in more than one case is spelled as the strongest evidence spells it (the exe's own strings first,
then the SDK, then header names): `Common/Database/`, although one header path says `DataBase`.

## The unsorted/ rule

A function goes to `unsorted/` only when no evidence names its unit. It moves the moment
evidence appears; the matched set is keyed by address, so a move cannot lose a score
(`harness/SRC_LAYOUT.md`).

## Moving a function when evidence appears

1. Record the evidence where the generator reads it: the analysis that writes
   `ghidra/exports/functions.csv` (an assertion path, a header), the SDK match results, or, for
   evidence neither carries, a row of `analysis/results/unit_evidence.tsv` with its reason.
2. Regenerate (below) and read the diff of `UNITS.tsv`: the function's row should now be in its
   unit's range.
3. If the function was already decompiled, move its source, `FUNCTION:` line included, to the
   new unit in address order, and run `harness/build-and-verify.sh --all`. The emptied file is
   yours to delete; the generator never deletes or rewrites a file with content.

## Regenerating

```sh
python3 tools/units.py           # rewrite UNITS.tsv, the placeholders and the harness/units.json entries
python3 tools/units.py --check   # exit 1 if UNITS.tsv is not what the evidence gives
```

It reads `ghidra/exports/functions.csv`, `analysis/results/StarFleetOP_2552_sdklib_matches.tsv`,
`analysis/results/unit_evidence.tsv` and the SDK's libraries and headers, beside the exe in the
install (`--sdk` or `SFCOP_SDK` to point elsewhere). It is idempotent. It writes a placeholder only where there is none or where the
file is still a placeholder, removes placeholders of units that left the map, and leaves every
file with content alone (it lists them). A file is a placeholder only when its text is exactly the
block the generator writes; any added line, a note under the marker included, makes it content.
It never writes `port/` or `Common/DynamicAllocator.*`, which other packages own.

In `harness/units.json` it adds an entry for each new unit and keeps every existing entry and
profile. An entry whose unit has left the map is dropped only when nothing is lost with it: no
file of that name is left under `op/`, and the entry holds nothing but the profile an address
range gives (`game-release`, `network-release` or `sdk-release`). An unmapped entry that holds more (a profile of its
own, another key) or whose file is still there is kept and listed in the output, for whoever moved
the unit to carry it to the unit that now holds its functions or remove it by hand.
