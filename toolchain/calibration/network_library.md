# The network library's compiler

The network library the game links, `0x006cdb50` to `0x006f3000`, was compiled with the VC6
Processor Pack's code generator, not with the SP4 one the rest of the executable uses. The flags are
the SDK's Release line. `harness/units.json` has it as `network-release` (compiler `6.5pp`), and
`tools/units.py` gives it to every unit in that range.

## The evidence

- **The executable's Rich header** counts its objects by compiler build. Most C++ objects are build
  8799 (1,062). Ten objects are build 9044 under other product numbers (0x30: 1, 0x31: 9). A C++
  object compiled with `6.5pp` carries exactly that stamp, `@comp.id 0x00312354` (product 0x31,
  build 9044); `6.4` and `6.5` stamp other builds under product 0x0b.
- **The code.** Before this change 85 of the 363 claimed functions of the range that are exact or at
  90% or more stopped short of exact, 23%; in the rest of the libraries it is 2% (86 of 4,133). Two differences kept
  coming back and no source form removed them: the original pushes a constant before it copies `ecx`
  into a saved register (`push 68h; mov esi, ecx`) where build 8799 does the reverse, and it takes
  `x / 1000` and `x % 1000` from one `div`.
- **The trial** (2026-12-28), the same source, only the compiler changed:

| Compiler and flags, on the units from `0x006cd070` to `0x006f2fff` | Newly exact | No longer exact |
| --- | --- | --- |
| 6.4 (SP4) `/O2`, as before | 0 | 0 |
| 6.4 `/O2 /G5`, 6.4 `/O2 /Zi`, 6.5 (SP5) `/O2` | 0 | 0 |
| 6.4 `/O2 /G6` | 3 | 206 |
| **6.5pp (SP5, Processor Pack) `/O2`** | **88** | **7** |

  The 7 lie from `0x006cd070` to `0x006cdaa0`. The next function, `0x006cdb50`, is the constructor
  of `WONAPI::AsyncSocket`, the library's first class; from there up no exact function is lost.
- **The limits.** On the 720 other library units the Processor Pack makes 2 functions exact and 1,370
  inexact, so nothing else moves. The first function above the range that only 6.4 reproduces is
  `0x006f3a20`.

`C1XX.DLL` is the same file in `msvc6.5` and `msvc6.5pp`; `C2.DLL`, the code generator, differs.

## Reproducing the header count

From the repository root, with the install linked, `python3 -` with this on standard input prints
one line per compiler build:

```python
import struct
from harness.lib import paths
d = open(paths.EXE, 'rb').read()
end = d.index(b'Rich'); key, = struct.unpack_from('<I', d, end + 4)
words = [w ^ key for w in struct.unpack_from('<%dI' % ((end - 0x80) // 4), d, 0x80)]
for ident, count in zip(words[4::2], words[5::2]):
    print(f'product 0x{ident >> 16:02x}  build {ident & 0xffff}  objects {count}')
```

The lines this page rests on are `product 0x31  build 9044  objects 9`,
`product 0x30  build 9044  objects 1` and `product 0x0b  build 8799  objects 1062`.
