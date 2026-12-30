#!/usr/bin/env python3
"""Give the exception handlers of functions.csv the kind `eh-funclet` (step 5f).

Every function with a C++ exception frame registers a handler of ten bytes that the compiler
writes beside the frame's unwind funclets:

    B8 <FuncInfo>            mov eax, <the function's FuncInfo record>
    E9 <rel32>               jmp __CxxFrameHandler

The analysis gives the unwind funclets and catch handlers the kind `eh-funclet`, but this handler
the kind `function`, so it counted as a function of the original although no source line makes it.
A `function` or `thunk` row becomes an `eh-funclet` when it is exactly ten bytes long, its bytes
have this form, the jump goes to __CxxFrameHandler and the record starts with the magic number of
VC6's FuncInfo. The bytes decide, never the address range.

Usage: mark_eh_handlers.py <exports dir> <StarFleetOP.exe>. Rewrites functions.csv and
unnamed_regions.csv in place and prints the count; running it again changes nothing.
"""
import csv
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from join_eh_prologs import _rewrite, pe_reader, unnamed_regions  # noqa: E402

csv.field_size_limit(1 << 24)

SIZE = 10
FRAME_HANDLER = 0x00735f0c      # __CxxFrameHandler
FUNCINFO_MAGIC = 0x19930520


def is_handler(read, address, frame_handler=FRAME_HANDLER):
    b = read(address, SIZE)
    if len(b) != SIZE or b[0] != 0xB8 or b[5] != 0xE9:
        return False
    info, rel = struct.unpack_from('<I', b, 1)[0], struct.unpack_from('<i', b, 6)[0]
    return ((address + SIZE + rel) & 0xFFFFFFFF == frame_handler
            and read(info, 4) == struct.pack('<I', FUNCINFO_MAGIC))


def mark(rows, read, frame_handler=FRAME_HANDLER):
    """(the rows with the handlers marked, how many were)."""
    out, n = [], 0
    for r in rows:
        if r['kind'] != 'eh-funclet' and int(r['size'] or 0) == SIZE \
                and is_handler(read, int(r['address'], 16), frame_handler):
            r = dict(r, kind='eh-funclet')
            n += 1
        out.append(r)
    return out, n


def main(argv):
    exports, exe = argv[1], argv[2]
    read = pe_reader(open(exe, 'rb').read())
    with open(f'{exports}/functions.csv', newline='') as f:
        old = list(csv.DictReader(f))
    new, n = mark(old, read)
    if n:
        _rewrite(f'{exports}/functions.csv', lambda _: new)
        _rewrite(f'{exports}/unnamed_regions.csv',
                 lambda regions: unnamed_regions(old, new, regions))
    print(f'{n} exception handlers marked eh-funclet')


if __name__ == '__main__':
    main(sys.argv)
