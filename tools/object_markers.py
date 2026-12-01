#!/usr/bin/env python3
"""Where the original's objects start in .text: analysis/results/object_markers.tsv.

Each object compiled with the game's common header starts in .text with a pair of
compiler-generated static initializers guarded by one bit of one byte, shared by every object. The
first of the pair has one exact shape:

    F6 05 <guard> 01    test byte ptr [guard], 1
    75 07               jne  +7
    80 0D <guard> 01    or   byte ptr [guard], 1

This tool finds every instance of that shape in the first code section of the executable, keeps
those that test the guard most of them test (any other guard is data or another library's code),
and writes one row per instance: the marker (the address of the `test`) and the object's first
function, the first function of ghidra/exports/functions.csv after the marker that is not an EH
funclet. The pair itself is not in functions.csv and belongs to no unit; tools/units.py starts a
unit at each first function (op/README.md).

The file holds addresses only. A marker says that an object starts there, not that the next one
starts at the next marker: a stretch between two markers may still hold several objects (one that
does not include the header has no marker).

    python3 tools/object_markers.py generate [--exe EXE] [--out FILE]
    python3 tools/object_markers.py check    [--exe EXE] [--file FILE]

`check` exits 1 when the committed file differs from what the executable gives (after the
executable's hash is checked against analysis/results/retail_hashes.sha256), and prints an INFO
line and exits 0 when the executable is absent.
"""
import argparse
import bisect
import collections
import csv
import hashlib
import os
import re
import struct
import sys

REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, REPO)

from harness.lib import paths  # noqa: E402
from harness.lib.coff import CoffError, PeImage  # noqa: E402

COLUMNS = ('marker', 'first_function')
FILE_REL = 'analysis/results/object_markers.tsv'
COMMENT = ('# Where the original\'s objects start: one row per guarded static-initializer pair that '
           'opens an object in .text (the marker), with the object\'s first function.\n'
           '# Written by tools/object_markers.py from the executable and ghidra/exports/functions.csv; '
           'tools/units.py starts a unit at each first function (op/README.md).\n')
# test byte ptr [guard], 1 / jne +7 / or byte ptr [guard], 1
SHAPE = re.compile(rb'\xf6\x05(....)\x01\x75\x07\x80\x0d(....)\x01', re.S)


class MarkerError(Exception):
    pass


def scan(raw):
    """(guard, [marker addresses]) of an executable image: the instances of SHAPE in its first
    code section whose two guard operands are the same address, kept for the guard most of them
    use. (None, []) when there is none."""
    pe = PeImage(raw)
    for _, va, vsize, roff, rsize in pe.sections:
        if rsize:
            text, start = raw[roff:roff + min(vsize, rsize)], pe.image_base + va
            break
    else:
        return None, []
    hits = []
    pos = 0
    while True:
        m = SHAPE.search(text, pos)
        if not m:
            break
        if m.group(1) == m.group(2):
            hits.append((start + m.start(), struct.unpack('<I', m.group(1))[0]))
        pos = m.start() + 1
    if not hits:
        return None, []
    guard = collections.Counter(g for _, g in hits).most_common(1)[0][0]
    return guard, [a for a, g in hits if g == guard]


def read_functions(path=None):
    """[(address, kind)] of functions.csv, in address order."""
    with open(path or paths.FUNCTIONS_CSV, newline='') as f:
        return sorted((int(r['address'], 16), r['kind']) for r in csv.DictReader(f))


def first_functions(markers, functions):
    """[(marker, first function)]: for each marker the first function after it that is not an EH
    funclet; a marker with none after it is left out."""
    addresses = [a for a, _ in functions]
    out = []
    for marker in markers:
        i = bisect.bisect_right(addresses, marker)
        while i < len(functions) and functions[i][1] == 'eh-funclet':
            i += 1
        if i < len(functions):
            out.append((marker, functions[i][0]))
    return out


def text(rows):
    return COMMENT + '\t'.join(COLUMNS) + '\n' + ''.join(
        f'0x{m:08x}\t0x{f:08x}\n' for m, f in rows)


def read(path=None):
    """{first function: marker} of the committed file; {} when there is none."""
    path = path or os.path.join(REPO, FILE_REL)
    if not os.path.exists(path):
        return {}
    out = {}
    with open(path, newline='') as f:
        for row in csv.DictReader((line for line in f if not line.startswith('#')), delimiter='\t'):
            out[int(row['first_function'], 16)] = int(row['marker'], 16)
    return out


def exe_hash_problem(exe, hashes=None, rel=None):
    """None when the executable's SHA-256 is the one retail_hashes.sha256 lists for it, else why not."""
    rel = rel or paths.EXE_REL
    with open(hashes or paths.HASHES, encoding='utf-8') as f:
        want = {line.split('  ', 1)[1].strip(): line.split('  ', 1)[0]
                for line in f if '  ' in line}.get(rel)
    if want is None:
        return f'{rel} is not in {os.path.basename(hashes or paths.HASHES)}'
    with open(exe, 'rb') as f:
        got = hashlib.sha256(f.read()).hexdigest()
    return None if got == want else f'{exe} is not the retail file (sha256 {got})'


def generate(exe, functions_csv=None, check_hash=True):
    """(file text, guard, number of markers) for the executable."""
    if check_hash:
        problem = exe_hash_problem(exe)
        if problem:
            raise MarkerError(problem)
    with open(exe, 'rb') as f:
        guard, markers = scan(f.read())
    rows = first_functions(markers, read_functions(functions_csv))
    return text(rows), guard, len(rows)


def main(argv=None):
    p = argparse.ArgumentParser(description=__doc__.split('\n\n')[0])
    sub = p.add_subparsers(dest='cmd', required=True)
    g = sub.add_parser('generate')
    g.add_argument('--out', default=os.path.join(REPO, FILE_REL))
    c = sub.add_parser('check')
    c.add_argument('--file', default=os.path.join(REPO, FILE_REL))
    for s in (g, c):
        s.add_argument('--exe', default=paths.EXE)
        s.add_argument('--functions', default=paths.FUNCTIONS_CSV)
        s.add_argument('--no-hash', action='store_true', help='skip the retail hash check (tests)')
    a = p.parse_args(argv)
    if not os.path.isfile(a.exe):
        if a.cmd == 'check':
            print(f'INFO no executable at {a.exe}: the object markers are not compared with it')
            return 0
        print(f'ERROR no executable at {a.exe}', file=sys.stderr)
        return 1
    try:
        new, guard, n = generate(a.exe, a.functions, not a.no_hash)
    except (MarkerError, CoffError, OSError) as e:
        print(f'ERROR {e}')
        return 1
    what = f'{n} markers' + (f' (guard 0x{guard:08x})' if guard is not None else '')
    if a.cmd == 'generate':
        with open(a.out, 'w', encoding='utf-8', newline='') as f:
            f.write(new)
        print(f'wrote {what} to {a.out}')
        return 0
    try:
        with open(a.file, encoding='utf-8', newline='') as f:
            old = f.read()
    except OSError as e:
        print(f'ERROR {a.file}: {e.strerror}')
        return 1
    if old != new:
        have, want = old.split('\n'), new.split('\n')
        n = next((i for i, (x, y) in enumerate(zip(have, want)) if x != y), min(len(have), len(want)))
        print(f'ERROR {a.file} differs from the executable at line {n + 1}: run '
              'python3 tools/object_markers.py generate')
        return 1
    print(f'ok: {what} in {a.file}')
    return 0


if __name__ == '__main__':
    sys.exit(main())
