# The final pass: names, joined files, folders

Close to 100% of the game code, one pass goes over the whole tree: it names what still has an address for a name, joins the pieces of files that were one file in the original, and moves the rest into folders. Until then, new code is named as it is written (`docs/CONVENTIONS.md` §3.1). This page keeps what the trials found, so that the pass does not have to find it again. It describes work to do; it changes no rule.

## Why late

A rename or a move touches many files at once, breaks open claims, and needs the whole tree rebuilt. A function's purpose is also easier to prove when its callers are written.

## 1. Joining the pieces of one original file

The map cuts the executable into units by class. A class and the class nested in it (a request and its response) therefore got a file each, and the functions of the same source file whose assert holds the file's name a third one, in its real folder.

The trial joined 11 files under `op/Meta/MetaDatabase/StoredProcedures/`. All kept every score.

**What proves that pieces are one file**, strongest first:

1. The joined file, once compiled, emits its functions in the order of their addresses in the executable, with equal bytes. It also emits functions nobody claimed for it: those that follow in order belong to it.
2. The pieces lie in one interval of `analysis/results/object_markers.tsv`, and a function in it names the file (an assert, an exception). A marker between two pieces means two objects. A missing marker proves nothing: an object without the marked code has none.
3. A member of the class sits between two functions already proven.

Being close in address is not proof.

**How to do it**

- Give the first function of each run a row in `analysis/results/unit_evidence.tsv` with the reason, and the last one too where a run needs its end held (`MetaMapDataRequest.cpp`). Then run `tools/units.py`, and look at `git status`: it writes placeholder files and removes empty ones.
- Restore line numbers: every `#line` below added lines changes.
- After the join, try without the `MATCH-ONLY` helpers and the `DATASTORE_...` switches. Several existed only because the file was in pieces.
- `RepairShipsRequest.cpp` crashes the compiler unless its response header is included last.
- A claim on a function that the linker folded (one body, several classes) may carry another class's name. 0x00551971 is one: 15 response classes share it.

**To fix first:** a class's stray function far from its main run becomes a unit of its own once the run is joined, and `tools/units.py` then writes placeholder files around it (0x005eec60, 0x0042739e). It should leave such strays where they are.

**Known candidates**

| File | What | Evidence |
| --- | --- | --- |
| `ReadyToPlayRequest.cpp` | `op/unsorted/fn_00551857.cpp` (0x00551857, 0x005518c2) | strong: emitted in order, equal bytes |
| `AddPreparedMissionRequest.cpp` | `op/unsorted/fn_0054FAE2.cpp` (0x0054fae2, 0x0054fb4d) | strong: emitted in order |
| `ChooseMissionRequest.cpp` | 0x00550092, 0x005500fa, 0x00550150, 0x005501ee, in `op/unsorted/fn_00550000.cpp` | proven: with a real `std::vector<tMissionSelection>` the file emits the nine functions from 0x00550092 to 0x005503ac in order. Their callers and symbols need the vector's type first; with the stand-ins three scores fall |
| `MetaMapDataRequest.cpp` | 0x0054c64f, 0x0054c8f1, in `op/unsorted/fn_0054C000.cpp` | partial: emitted, not in order |
| `KillPreparedMissionRequest.cpp` | 0x0055f7f5, 0x0055f801 | another object: not a piece |
| the other files in `op/unsorted/` with `__` in their name | a class nested in a class or a namespace | not looked at |

The headers of the joined files are still in `op/unsorted/` or beside the units. Moving them changes the include lines of many files, so it is a change of its own.

**The functions added late.** `analysis/results/unit_added_functions.tsv` lists 2,660 functions that were found after the tree was laid out and joined the unit beside them. With the list emptied, `tools/units.py` places them by evidence like the rest: on 2026-12-30 that would have moved 1,117 written functions of 325 files. The addresses in `object_marker_holds.tsv` then have to name the first function after each marker as `object_markers.tsv` does. Do it in this pass, before joining.

## 2. Folders

- A file goes to its real folder and name when an assert, an exception text or a join proves them.
- Where the real folder is unknown, a namespace becomes a folder: `op/unsorted/nStoredProcedureArguments/tSellShipRequest.cpp`, not `nStoredProcedureArguments__tSellShipRequest.cpp`. The namespace keeps its full spelling.
- The outer class stays in the file's name only where the inner one alone says nothing (`tResponse`).
- Join before moving: a piece that is joined needs no folder.

## 3. Names

- The rules are `docs/CONVENTIONS.md` §3.1: original names as they are, `dc_` for what the code proves, the address where there is doubt.
- Name in groups of related classes: the callers and the texts a function uses are the best evidence, and they are shared.
- A second reader who sees only the code and the name tries to disprove it. In the first 264 function names, 14 were wrong or misleading. The usual mistakes: a direction turned round (packs, unpacks), a verb that claims too much (opens for loads), a name taken from one caller.
- The harness finds a renamed function in a unit with `#line` directives only through `analysis/symbols/STARFLEETOP.tsv`. Fix that lookup before a wide pass.

## 4. Order

1. Wait until no claim is open, or leave out every claimed file and every name such a file uses.
2. Fix the two tool problems above.
3. Join, then move, then name. Each step is its own pull request, with the whole tree rebuilt and no score lower.
4. Raise `INTERFACE_VERSION` where `docs/INTERFACE.md` says so. Consumers find functions by address.
