# The runtime library's compile flags

The compiler vendor's runtime library (`LIBCMT` and `LIBCPMT`) is linked into the game in two runs,
`0x00735c90` to `0x00757000` and `0x0075a650` to `0x0075ae00`. It was built for size, as the game's
own code was, and not with the `/O2` of the libraries around it. `tools/units.py` gives the 57 units
of these runs the `game-release` profile (`RUNTIME_RANGES`).

Reproduce the tables with:

```sh
python3 toolchain/calibration/runtime_library.py scan    # needs the install
python3 toolchain/calibration/runtime_library.py match   # also the libraries of toolchain/vc6-lib
python3 toolchain/calibration/runtime_library.py probe   # also the compiler
```

## Where it lies

`match` looks for every function of the two library sets in the exe, relocation fields masked:

| range | functions | in the initial set | in the SP6 set | in either | bytes in either |
|---|---|---|---|---|---|
| before | 60 | 0 | 0 | 0 | 0 of 10722 |
| runtime, first run | 1079 | 844 | 881 | 886 | 127189 of 132701 |
| between | 105 | 0 | 0 | 0 | 0 of 13065 |
| runtime, second run | 12 | 12 | 12 | 12 | 1953 of 1953 |

The exe has the SP4 runtime and neither set is SP4's, so some functions differ. Others are pieces
the analysis cut from one function (the jump tables of `memmove`) or too short to compare. Every
unit has a match but `fn_0073672D.cpp` and `fn_00737000.cpp`, which hold pieces of `memmove` and lie
between two others.

`scan` shows the same limits in the layout; "before" starts at `0x00733000`:

| range | functions | 16-byte aligned | next function follows at once | padded with nop | padded with int3 | other |
|---|---|---|---|---|---|---|
| before, 0x00733000 to 0x00735c90 | 60 | 98% | 8 | 50 | 0 | 0 |
| runtime, first run, 0x00735c90 to 0x00757000 | 1079 | 11% | 946 | 0 | 41 | 25 |
| between, 0x00757000 to 0x0075a650 | 105 | 100% | 13 | 89 | 0 | 0 |
| runtime, second run, 0x0075a650 to 0x0075ae00 | 12 | 0% | 10 | 0 | 2 | 0 |

From `0x0075ae00` the image holds exception funclets. They belong to their parents and are never
compiled on their own, so their units' profile has no effect; the second range in `tools/units.py`
runs to the end of its page, `0x0075b000`, so that the page stays one unit.

## The setting

`probe` compiles small functions written from the original's behaviour, spread over both runs and
over the C and the C++ library. "Exact" means the same length and every byte the same but the
relocation fields:

| profile | setting | exact | differs |
|---|---|---|---|
| game-release | `/O1` | 13 | none |
| sdk-release | `/O2` | 1 | all but 0x0074a0f5 |
| - | `/O1 /Oi` | 12 | 0x007535df |
| - | `/O1 /Oy-` | 3 | all but 0x00744d54 0x007526a8 0x00756f8d |
| - | `/Ox /Os` | 12 | 0x007535df |
| - | `/Og /Os /Oy /Ob1 /Gs` | 13 | none |

`0x0074a0f5` is straight-line code that `/O1` and `/O2` compile alike. `0x007535df` calls `strlen`,
which `/Oi` would put in line.

The other side of the limits, tried once on 2026-12-28: the 131 claimed functions from
`0x00733000` to `0x00735c90` and from `0x00757000` to `0x0075a650`, the same source under both profiles.

| profile | exact |
|---|---|
| `sdk-release` | 110 |
| `game-release` | 13, all of them among the 110 |

8 of the 97 that are lost are in the last unit before the first run, `fn_00735000.cpp`; the others
are on both sides of the first run. These units stay on `sdk-release`.

## Not settled

- `/Og /Os /Oy /Ob1 /Gs` reproduces every probe too. It is `/O1` without `/GF` and `/Gy`, which
  pool strings and split the object into sections but change no instruction of a probe.
- At least 97 functions (8,570 bytes) come from assembler objects: the matching library object
  carries the assembler's build stamp, not the compiler's. No C++ setting reproduces those on purpose.
- The probes cover both runs, not every unit. A unit that cannot match under `game-release` is
  evidence of its own flags, recorded per unit as `harness/SRC_LAYOUT.md` describes.
