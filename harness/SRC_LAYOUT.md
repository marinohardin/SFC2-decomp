# The source layout

Where rebuilt source lives, and how the harness finds it. The harness reads the tree through
`harness/units.json` and `HARNESS_SRC_ROOT` (default `op/`).

## The tree

```
op/                         rebuilt game code, compiled by VC6 SP4 and scored by the harness
  <original path>/<Unit>.cpp  one file per original translation unit, at its original path
  <original path>/<Unit>.h    headers beside their units, as in the original tree
  unsorted/<Class>.cpp        units whose original file is not known yet (see below)
harness/units.json            compile profile of every unit in op/ (protected)
```

## One file per original translation unit

- **Path.** The original path, from the strongest evidence available: `__FILE__` strings and
  assertion text (`translation_unit` in `ghidra/exports/functions.csv`, 1,658 functions today),
  the `.file` and member names in the SDK libraries, then the class. The prefix that was the
  original developers' drive and project root is dropped, so a unit compiled as
  `C:\...\Taldren\Common\DynamicAllocator.cpp` lives at `op/Common/DynamicAllocator.cpp`
  (`docs/CONVENTIONS.md` §2 and §3 give the tree; `op/UNITS.tsv` the map).
- **Unknown origin.** A function whose unit is not known goes into `op/unsorted/<Class>.cpp`
  with the rest of its class (or `op/unsorted/fn_<page>.cpp` for free functions, grouped by
  4 KB address page, since the linker kept units contiguous; `analysis/results/unit_names.tsv` gives
  some of those a readable name). A page unit, and a class unit, also
  ends where the executable shows the next object starting (`analysis/results/object_markers.tsv`,
  `op/README.md`). When evidence for its unit turns up, it moves; the matched set is keyed by
  address, so a move cannot lose a score.
- **Order.** Functions appear in the order of their original addresses. VC6 emitted a unit's
  functions in source order, so address order is the original source order.

## Claiming a function

The harness finds a function by an annotation on the line before its definition (the
convention `reccmp` uses):

```cpp
// FUNCTION: STARFLEETOP 0x006fc690
tDynamicAllocator* tDynamicAllocator::Instance()
{
```

- `FUNCTION:` claims a function for scoring. Exactly one per address in the whole tree.
- `STUB:` marks a placeholder (a declaration-compatible body so the unit compiles and, later,
  links) that is not scored yet.
- The compiled symbol is found from the compiler's own listing (`/FAs`): the function whose
  first source line follows the annotation, with no other annotation in between. The name in
  `functions.csv` is a fallback, not a requirement, so a function can be claimed before it has a
  name.
- Annotations stacked above a global object's definition (`tINIMgr g_tINIMgr;`) claim what VC6
  generates from it, counted upwards: the dynamic initializer (its line record is the
  definition), the function on the initializer's startup path that calls `_atexit`, and the
  destructor that function pushes. An annotation with nothing to claim there (a global with no
  destructor, or more than three) is an error.
- A scalar or vector deleting destructor (`??_G` / `??_E`) is claimed by an annotation stacked
  on its class's out-of-class destructor definition, directly above it or above the
  destructor's own annotation; a destructor written inline in the class gets an out-of-class
  definition for this, in the unit or as an `inline` definition after the class in its header. The address's evidence (a `??_G` / `??_E` symbol or a
  `scalar_deleting_destructor` / `vector_deleting_destructor` name in `functions.csv` or the
  matched set, read by `harness/lib/deleting.py` for the manifest and the harness
  alike) says which annotation it is; the harness then claims the `??_G` / `??_E` that
  calls that destructor. If the unit does not emit it, the address cannot be claimed yet.
  The destructor's own annotation stays in the stack: the body carries the original's symbol, so
  leaving it unclaimed fails the whole-tree check. An empty destructor (`T::~T() {}`) that is not
  exact is allowed only under an exact deleting destructor in the same stack, at 50% or more, with
  a `// HYPOTHESIS:` line directly above the stack saying what differs
  (`tools/lint_claims.py`, `empty-body`):

  ```cpp
  // HYPOTHESIS: the original stores no vftable before the member destructors.
  // FUNCTION: STARFLEETOP 0x0055f602
  // FUNCTION: STARFLEETOP 0x0055f61e
  tMetaMessage::~tMetaMessage()
  {
  }
  ```
- An annotation may sit in a header (`.h`, `.inl`) when the original wrote the code there: on
  an `inline` out-of-class destructor definition, for the class's deleting destructor, or on a
  part binding inside a class body. A header is not a unit, so the claim is compiled in the unit
  `op/UNITS.tsv` assigns to its address, which must include the header (directly or through
  other headers); anything else is an error (`harness/lib/claims.py`). The symbol is found by the
  usual rule for the claim form, from the header's line records in that unit's listing; an inline
  destructor's deleting destructor is the `??_G` / `??_E` whose mangled class is the class on the
  definition line. The manifest row names the unit, not the header.
- A function the compiler generates with no source line of its own and none of the forms above
  (a default constructor closure, `??_F`, which VC6 hands `eh vector constructor iterator` for
  an array of objects whose default constructor takes default arguments) is claimed by its
  decorated symbol after the address, in the unit that compiles it, at its address's place:

  ```cpp
  // FUNCTION: STARFLEETOP 0x004cf9b3 ??_F?$set@PAVtNotifiee@@U?$less@PAVtNotifiee@@@std@@V?$allocator@PAVtNotifiee@@@3@@std@@QAEXXZ
  ```

  It claims the address like any other annotation and nothing that follows it, so it stands
  alone: the nearest line above and below it that is not a comment is not an annotation. The
  harness accepts it only when the unit's object defines that symbol and the compiler's listing
  shows that function with no line records (`harness/lib/source.py`, `generated_symbol`); naming
  a function that has source lines is an error, since that one is claimed on the line before its
  definition. The functions of a global keep their stacked form, and so does a deleting
  destructor, with one exception: a `??_G` / `??_E` that no destructor definition leads to is
  claimed by its symbol. Its class's destructor is expanded in it (often an instance of a class
  template), or it calls one the compiler wrote as well, which the unit's listing shows with no
  line records:

  ```cpp
  // FUNCTION: STARFLEETOP 0x005602ac ??_G?$tCallback@PBVtBuffer@nDataStore@@@@UAEPAXI@Z
  ```

  One that calls a destructor with a definition, or one its unit does not compile, is refused in
  this form. The bytes of two classes' deleting
  destructors differ only in the vftable they store, so the harness also checks the class: a slot
  of the original's vftable of the class the symbol names (`analysis/symbols/STARFLEETOP.data.tsv`)
  must hold the claimed address, or the claim is an error (`harness/lib/verify.py`,
  `deleting_class_error`).
- Functions the compiler does not emit on their own (unused inlines, functions folded into
  their callers) cannot be claimed; they are covered by the functions they are inlined into.

## Stubs for what is not rebuilt yet

A unit only has to compile for the harness to score its claimed functions; nothing is linked.
So a unit holds the claimed functions plus whatever declarations they need. `STUB:` bodies are
for the later link step (the delink route or the native build), where every original function
must exist exactly once; a stub's body is the simplest one that compiles (`return 0;`,
`{}`), never a guess at behaviour.

## Compile profiles

`harness/units.json` maps each unit to a profile: compiler version, `/I` directories put first,
and the flags. The harness adds only output paths and `/FAs`, and drops `/Fr /FR /FD /YX /Gm`
and output options from a profile (they change no code bytes; see
`toolchain/calibration/report.md`). A `default_profile` applies to units without an entry.

The SDK's Release flags (`/MT /W3 /GR /GX /O2`, defines `WIN32 NDEBUG _WINDOWS`) reproduce the
SDK libraries byte for byte, and the exe's Rich header shows the same compiler build. They are
the `sdk-release` profile, for every unit at or above `0x0060f600`, where the linked libraries
start. The game's own objects, below that address, were built for size: `game-release` is the
same line with `/O1` for `/O2` (`toolchain/calibration/game_flags.md`). The network library,
`0x006cdb50` to `0x006f3000`, was compiled by the Processor Pack's code generator:
`network-release` is the `sdk-release` line with that compiler (`toolchain/calibration/network_library.md`).
The compiler's own runtime library, `0x00735c90` to `0x00757000` and `0x0075a650` to `0x0075b000`,
was built for size too and has the `game-release` profile (`toolchain/calibration/runtime_library.md`).
The 3DNow! vector routines and the processor check, `0x0062aa30` to `0x0062b550`, were built
without optimization: `plain-release` is the `sdk-release` line with `/Od /Gy` for `/O2`
(`toolchain/calibration/vector_routines.md`).
`tools/units.py` gives
each unit its profile from its address range. A unit that cannot match under its profile is
evidence of different flags, recorded per unit, never changed by an agent. Include directories
(`op/` itself, then vendored headers) are set when the first game units exist.

## Rules the harness enforces on this tree

- Function sessions may edit only files under `op/`, and never `.asm`/`.obj` output.
- `harness/units.json`, `analysis/results/matched_set.json` and everything else that judges are
  read-only to them (harness/hooks).
- `--all` re-verifies every recorded function, so moving a function between units, renaming
  it, or removing its annotation is caught as a regression.
