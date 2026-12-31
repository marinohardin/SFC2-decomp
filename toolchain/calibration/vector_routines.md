# The 3DNow! vector routines and the processor check

**`0x0062aa30` to `0x0062b550` is built with `/Od /Gy` where the libraries around it have `/O2`** (the profile
`plain-release`). Measured 2026-12-30 with the harness, on the 22 functions of that range.

| Functions | With `/O2` (`sdk-release`) | With `/Od /Gy` (`plain-release`) |
| --- | --- | --- |
| The 20 vector routines, `0x0062aa30` to `0x0062b2da` | 1 exact; 18 have the original's instructions and up to 15 bytes of filler; 1 at 81.82% | 20 exact |
| `CPU_CmpStrings`, `0x0062b350` | exact | exact |
| `CPU_Identify`, `0x0062b390` | 70.78% | exact |

**The vector routines** follow each other in the executable without filler, at addresses that are not multiples of
16. `/O2` aligns every function to 16 bytes. `/O1`, `/O2 /Os`, `/Os` and `/Od` do not, and all four give these routines
exactly. They are assembly, so no other flag shows in them.

**`CPU_Identify`** decides among those four. It keeps every variable in its frame and loads it again for each use,
which is code built without optimization. With `/O1` the same source does not match, and `CPU_CmpStrings` falls to 94.67%.

**Not decided:** whether the original had `/Gy`. The harness needs it to compare functions one by one, and it changes no
byte of them. The routines and the processor check may be two original files: the first ends at `0x0062b341`, and
the second starts at `0x0062b350`, a multiple of 16.

The range ends where `Tiger/tinifile.cpp` starts. The functions before and after it are exact with `/O2`.
