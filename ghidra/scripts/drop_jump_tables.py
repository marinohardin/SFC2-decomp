#!/usr/bin/env python3
"""Drop the functions the analysis starts inside a function's own switch tables (step 5c).

VC6 puts the tables of a `switch` directly after the function's code: a dword table of case
addresses for each `jmp [reg*4+table]`, and a byte table when the cases are looked up through one
(`mov r8, [reg+table]` or `movzx reg, byte [reg+table]`), each aligned with filler instructions
(`mov edi, edi`, `lea ecx, [ecx]`, nop). Ghidra reads a filler or a table as code in places and
starts a function there. Such a row is data, not a function, and it cuts the range the harness
compares for the function before it.

For each `function` row the tables are read from the end of its code: only a table that the
function's own code refers to counts, a dword table is as long as its entries point into the
function, a byte table as long as its values index the largest dword table before it, and
only filler may stand between two of them. A `function` row that starts in that range and has only
a default name is dropped. No other row changes: a function's size stops at its code, as it does
for every function whose tables Ghidra leaves alone. Where the code and the tables are not
contiguous, nothing is dropped.

strings_to_functions.csv and vtables.csv must not name a dropped row; the script stops if one
does. unnamed_regions.csv is rebuilt as join_eh_prologs.py does.

Usage: drop_jump_tables.py <exports dir> <StarFleetOP.exe>. Rewrites the CSVs in place and prints
what it dropped; running it again drops nothing.
"""
import csv
import os
import re
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from join_eh_prologs import _rewrite, pe_reader, unnamed_regions  # noqa: E402

csv.field_size_limit(1 << 24)

JUMP = re.compile(rb'\xff\x24[\x85\x8d\x95\x9d\xad\xb5\xbd](....)', re.S)
INDEX = re.compile(rb'(?:\x8a|\x0f\xb6)[\x80-\x83\x85-\x8b\x8d-\x93\x95-\x9b\x9d-\x9f\xa0-\xa3'
                   rb'\xa5-\xab\xad-\xb3\xb5-\xbb\xbd-\xbf](....)', re.S)
FILLER = re.compile(rb'(?:\x90|\xcc|\x8b\xff|\x8d\x49\x00|\x8d\x64\x24\x00|'
                    rb'\x8d\x9b\x00\x00\x00\x00|\x8d\xa4\x24\x00\x00\x00\x00)*', re.S)
REACH = 4096    # how far after its code a function's tables are looked for


def tables_end(read, start, size):
    """The end of the switch tables that directly follow the code at start, or its end when none
    do."""
    code, end = read(start, size), start + size
    if len(code) != size:
        return end

    def refs(pattern):
        found = {struct.unpack('<I', m.group(1))[0] for m in pattern.finditer(code)}
        return {t for t in found if end <= t < end + REACH}
    jumps = refs(JUMP)
    if not jumps:
        return end
    starts = sorted(jumps | refs(INDEX))
    cases, pos = 0, end
    for i, t in enumerate(starts):
        if t < pos or not FILLER.fullmatch(read(pos, t - pos)):
            break
        stop = starts[i + 1] if i + 1 < len(starts) else t + REACH
        p = t
        if t in jumps:
            while p + 4 <= stop:
                word = read(p, 4)
                if len(word) < 4 or not start <= struct.unpack('<I', word)[0] < end:
                    break
                p += 4
            cases = max(cases, (p - t) // 4)
        else:
            while p < stop:
                value = read(p, 1)
                if not value or value[0] >= cases:
                    break
                p += 1
        if p == t:
            break
        pos = p
    return pos


def drop(rows, read):
    """The rows without those that start inside another's switch tables, and the map dropped
    address -> address of the function that owns the tables."""
    order = sorted(((int(r['address'], 16), r) for r in rows), key=lambda x: x[0])
    dropped = {}
    for i, (a, r) in enumerate(order):
        if a in dropped or r['kind'] != 'function':
            continue
        end = None
        for b, other in order[i + 1:]:
            if end is None:
                if b >= a + int(r['size'] or 0) + REACH:
                    break
                end = tables_end(read, a, int(r['size'] or 0))
            if b >= end:
                break
            if b >= a + int(r['size']) and other['kind'] == 'function' \
                    and other['name_source'] == 'default':
                dropped[b] = a
    return [r for r in rows if int(r['address'], 16) not in dropped], dropped


def main(argv):
    exports, exe = argv[1], argv[2]
    read = pe_reader(open(exe, 'rb').read())
    with open(f'{exports}/functions.csv', newline='') as f:
        old = list(csv.DictReader(f))
    new, dropped = drop(old, read)
    for name in ('strings_to_functions.csv', 'vtables.csv'):
        with open(f'{exports}/{name}', newline='') as f:
            for r in csv.DictReader(f):
                if int(r['function_address'] or '0', 16) in dropped:
                    sys.exit(f'{name} names {r["function_address"]}, which is switch table data')
    if dropped:
        _rewrite(f'{exports}/functions.csv', lambda _: new)
        _rewrite(f'{exports}/unnamed_regions.csv',
                 lambda regions: unnamed_regions(old, new, regions))
    for a, owner in sorted(dropped.items()):
        print(f'{a:08x} is in the switch tables of {owner:08x}')
    print(f'dropped {len(dropped)} functions that are switch tables')


if __name__ == '__main__':
    main(sys.argv)
