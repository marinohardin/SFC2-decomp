#!/usr/bin/env python3
"""Join the functions the analysis splits after a call or a prolog, and mend their starts (step 5d).

Ghidra starts a function in the middle of another one in a few places: after a call, mostly in the
long static initializers of global objects, and where a constructor or a destructor stores a
vftable. The second row is not something the compiler emits on its own, and the first is cut
short, so neither can be rebuilt. In order, this script:

1. Moves the start of a `function` row back over the exception-frame prolog (`mov eax, <unwind
   table>; call __EH_prolog`, 10 bytes) that directly precedes it and that no row covers.
2. Joins a `function` row to the `function` row that ends exactly where it starts, when that row
   ends with a direct call to a known function (a `call rel32`), or is an exception-frame prolog
   followed by register pushes and nothing else; and nothing outside the two refers to the second
   one: no jump or conditional jump from outside reaches it, no call from anywhere does (a call
   inside the pair is one function calling the next, after a call that never returns) and no
   dword of the image holds its address (so a catch block's continuation stays as it is). A row that is one `pop` and then
   a function's static guard test (`test byte ptr [guard], imm8`) stays too: a function starts
   inside it.
3. Splits a 10-byte static initializer (`mov ecx, <object>; jmp` to the next byte) from the
   exception-frame prolog of the constructor directly after it, which step 5b took for its body.
   The prolog's row is then the constructor's, and takes the second row's name.
4. Adds the functions in ADDED, which only a `push <address>` names, so the analysis missed them.

A joined row keeps the first row's address and name (the second's comes from the vftable stored
there, which is a base's or a member's as often as the class's own) and gains the tag
`split-joined`. When the first row is only a prolog and pushes, the second one holds the whole body
and its name stands, as in join_eh_prologs.py. It takes the second row's source file when the first has none, or has it only from
its neighbours. strings_to_functions.csv rows that name a second row are moved to the joined
function; unnamed_regions.csv is rebuilt as join_eh_prologs.py does.

Usage: join_split_functions.py <exports dir> <StarFleetOP.exe>. Rewrites the CSVs in place and
prints what it changed; running it again changes nothing.
"""
import csv
import os
import re
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from join_eh_prologs import (  # noqa: E402
    EH_PROLOG, PROLOG_SIZE, _rewrite, pe_reader, prolog_target, unnamed_regions)

csv.field_size_limit(1 << 24)

TAG = 'split-joined'
STUB_SIZE = 10
STUB = re.compile(rb'\xb9....\xe9\x00\x00\x00\x00', re.S)     # mov ecx, imm32; jmp $+5
GUARD = re.compile(rb'[\x58-\x5f]\xf6\x05', re.S)              # pop r32; test byte ptr [m32], imm8
# address: (size, why it is a function)
ADDED = {
    0x00401fe6: (16, 'the constructor of a 16-byte element that array constructions push'),
    0x0052132e: (20, 'the constructor of a 16-byte element that array constructions push'),
}


def is_prolog(read, address):
    t = prolog_target(read, address)
    return t is not None and read(t, len(EH_PROLOG)) == EH_PROLOG


def prolog_and_pushes(read, start, size):
    pushes = read(start + PROLOG_SIZE, size - PROLOG_SIZE) if size > PROLOG_SIZE else b''
    return bool(pushes) and all(0x50 <= x <= 0x57 for x in pushes) and is_prolog(read, start)


def falls_through(read, start, size, starts):
    """Whether the row ends with a direct call to a known function, or is a prolog and pushes."""
    if size >= 5:
        b = read(start + size - 5, 5)
        if len(b) == 5 and b[0] == 0xE8:
            if (start + size + struct.unpack_from('<i', b, 1)[0]) & 0xFFFFFFFF in starts:
                return True
    return prolog_and_pushes(read, start, size)


def references(image, code_start, code, wanted):
    """{address in wanted: [addresses of what refers to it]}: every dword of the image, and every
    call, jump and conditional jump of the code, at any alignment. A dword and a call are given as
    -1, since they block a join wherever they are. Bytes that only look like a reference count too,
    which can keep a row but never join one."""
    out = {a: [] for a in wanted}
    for a in wanted:
        if image.find(struct.pack('<I', a)) >= 0:
            out[a].append(-1)
    for m in re.finditer(rb'(?=(?:[\xe8\xe9]|\x0f[\x80-\x8f]))', code):
        i = m.start()
        at = i + (1 if code[i] != 0x0F else 2)
        if at + 4 <= len(code):
            t = code_start + at + 4 + struct.unpack_from('<i', code, at)[0]
            if t in out:
                out[t].append(-1 if code[i] == 0xE8 else code_start + i)
    # short jumps reach at most 128 bytes, so only the code around each address can hold one
    for a in wanted:
        for i in range(max(0, a - code_start - 129), min(len(code) - 1, a - code_start + 127)):
            if (code[i] == 0xEB or 0x70 <= code[i] <= 0x7F or 0xE0 <= code[i] <= 0xE3) and \
                    code_start + i + 2 + struct.unpack_from('b', code, i + 1)[0] == a:
                out[a].append(code_start + i)
    return out


def _tagged(row, **change):
    tags = [t for t in (row.get('tags') or '').split(';') if t]
    return dict(row, tags=';'.join(tags + ([] if TAG in tags else [TAG])), **change)


def _pass(rows, read, refs, added):
    """The rows mended once, and the map old start -> address of the row that holds it now. refs(set of
    addresses) gives references() for them."""
    rows = sorted((dict(r) for r in rows), key=lambda r: int(r['address'], 16))
    moved = {}

    def at(r):
        return int(r['address'], 16)

    def size(r):
        return int(r['size'] or 0)
    # 1. prologs no row covers
    end = 0
    for i, r in enumerate(rows):
        a = at(r)
        if r['kind'] == 'function' and a - PROLOG_SIZE >= end and is_prolog(read, a - PROLOG_SIZE):
            moved[a] = a - PROLOG_SIZE
            default = r['name'] == f'FUN_{a:08x}'
            rows[i] = _tagged(r, address=f'{a - PROLOG_SIZE:08x}', size=str(size(r) + PROLOG_SIZE))
            if default:
                rows[i]['name'] = f'FUN_{a - PROLOG_SIZE:08x}'
        end = max(end, a + size(r))
    # 2. second halves
    starts = {at(r) for r in rows}
    pairs = [(p, r) for p, r in zip(rows, rows[1:])
             if p['kind'] == r['kind'] == 'function' and at(p) + size(p) == at(r)
             and falls_through(read, at(p), size(p), starts)
             and not GUARD.match(read(at(r), 3))]
    found = refs({at(r) for _, r in pairs})
    second = {at(r) for p, r in pairs
              if all(at(p) <= x < at(r) + size(r) for x in found[at(r)])}
    out = []
    for r in rows:
        if at(r) not in second:
            out.append(r)
            continue
        head = out[-1]
        stub = read(at(head), STUB_SIZE)
        if size(head) == STUB_SIZE + PROLOG_SIZE and STUB.fullmatch(stub) \
                and is_prolog(read, at(head) + STUB_SIZE):       # 3.
            entry = at(head) + STUB_SIZE
            out[-1] = dict(head, size=str(STUB_SIZE), tags='')
            default = r['name'] == f'FUN_{at(r):08x}'
            out.append(_tagged(r, address=f'{entry:08x}', size=str(PROLOG_SIZE + size(r))))
            if default:
                out[-1]['name'] = f'FUN_{entry:08x}'
            moved[at(r)] = entry
        else:
            out[-1] = _tagged(head, size=str(size(head) + size(r)))
            if prolog_and_pushes(read, at(head), size(head)) and r['name'] != f'FUN_{at(r):08x}':
                for k in ('name', 'mangled', 'demangled', 'name_source', 'is_library'):
                    out[-1][k] = r[k]
            if r['translation_unit'] and head['tu_evidence'] in ('', 'neighbour'):
                for k in ('translation_unit', 'tu_evidence', 'headers'):
                    out[-1][k] = r[k]
            moved[at(r)] = at(head)
    # 4. missed functions
    have = {at(r) for r in out}
    for a, (n, _) in added.items():
        if a not in have and out:
            new = dict.fromkeys(out[0], '')
            new.update(address=f'{a:08x}', size=str(n), name=f'FUN_{a:08x}', name_source='default',
                       is_library='0', kind='function', tags='added')
            out.append(new)
    return sorted(out, key=at), moved


def mend(rows, read, refs, added=ADDED):
    """_pass() until nothing changes: a joined row can end with a call to a function too."""
    moved = {}
    while True:
        new, now = _pass(rows, read, refs, added)
        for a, b in now.items():
            moved[a] = b
        if new == rows:
            break
        rows = new
    for a in moved:
        while moved[a] in moved:
            moved[a] = moved[moved[a]]
    return rows, moved


def main(argv):
    exports, exe = argv[1], argv[2]
    data = open(exe, 'rb').read()
    read = pe_reader(data)
    pe = struct.unpack_from('<I', data, 0x3c)[0]
    base = struct.unpack_from('<I', data, pe + 24 + 28)[0]
    section = pe + 24 + struct.unpack_from('<H', data, pe + 20)[0]
    vsize, va, rsize, raw = struct.unpack_from('<IIII', data, section + 8)
    code = data[raw:raw + min(vsize, rsize)]
    with open(f'{exports}/functions.csv', newline='') as f:
        old = list(csv.DictReader(f))
    new, moved = mend(old, read, lambda wanted: references(data, base + va, code, wanted))
    names = {int(r['address'], 16): r['name'] for r in new}
    if new != old:
        _rewrite(f'{exports}/functions.csv', lambda _: new)
        _rewrite(f'{exports}/unnamed_regions.csv',
                 lambda regions: unnamed_regions(old, new, regions))

        def strings(rows):
            for r in rows:
                a = int(r['function_address'] or '0', 16)
                if a in moved:
                    a = moved[a]
                    r['function_address'] = f'{a:08x}'
                    r['function'] = names[a]
            return rows
        _rewrite(f'{exports}/strings_to_functions.csv', strings)
        with open(f'{exports}/vtables.csv', newline='') as f:
            for r in csv.DictReader(f):
                if int(r['function_address'] or '0', 16) in moved:
                    sys.exit(f'vtables.csv names {r["function_address"]}, which is no start')
    for a, owner in sorted(moved.items()):
        print(f'{a:08x} is part of {owner:08x}')
    print(f'moved {len(moved)} starts; {len(old)} rows before, {len(new)} after')


if __name__ == '__main__':
    main(sys.argv)
