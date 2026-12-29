#!/usr/bin/env python3
"""Evidence for the runtime library's place in the exe and its compile flags (runtime_library.md).

  python3 toolchain/calibration/runtime_library.py scan
      How the functions of the runtime's two runs and of their neighbours are aligned and padded.
  python3 toolchain/calibration/runtime_library.py match
      How many of those functions are, relocation fields masked, a function of the compiler
      vendor's LIBCMT or LIBCPMT (toolchain/vc6-lib). Prints counts only.
  python3 toolchain/calibration/runtime_library.py probe [--out DIR]
      Compile runtime_library/probe.cpp under several optimisation settings and compare each probe
      function with the exe at its address, relocation fields masked. Exit 1 unless game-release
      reproduces every probe and sdk-release none but the neutral one; exit 2 if a probe does
      not build.

All read the exe through the harness's paths (SFCOP_REFERENCE or HARNESS_EXE to override).
"""
import argparse
import bisect
import collections
import csv
import json
import os
import re
import struct
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, os.path.join(REPO, 'harness'))
sys.path.insert(0, os.path.join(REPO, 'tools'))
from lib import coff, paths  # noqa: E402
import units  # noqa: E402

PROBE = os.path.join(HERE, 'runtime_library', 'probe.cpp')
(FIRST, FIRST_END), (SECOND, SECOND_END) = units.RUNTIME_RANGES
FUNCLETS = 0x0075ae00      # the image's exception funclets start here, inside the second run's page
RANGES = (('before', 0x00733000, FIRST), ('runtime, first run', FIRST, FIRST_END),
          ('between', FIRST_END, SECOND), ('runtime, second run', SECOND, FUNCLETS))
SETS = ('initial', 'sp6')
LIBRARIES = ('LIBCMT.LIB', 'LIBCPMT.LIB')
MIN_FIXED = 6              # bytes outside the relocation fields a match must have
FIELD = {1: 2, 2: 2, 10: 2}   # i386 relocation types with a 2-byte field; the others have 4
NEUTRAL = {0x0074a0f5}     # straight-line code that both settings compile alike
# The settings tried beside the two profiles, as a replacement of the profile's /O flag.
VARIANTS = ('/O1 /Oi', '/O1 /Oy-', '/Ox /Os', '/Og /Os /Oy /Ob1 /Gs')


def functions(rows, lo, hi):
    """[(address, size)] of the functions of functions.csv rows in [lo, hi), funclets and import
    thunks left out."""
    return [(int(r['address'], 16), int(r['size'])) for r in rows
            if r['kind'] == 'function' and r['size'] and lo <= int(r['address'], 16) < hi]


def padding(fns, starts, read):
    """Counter of what lies between each function and the next start, for gaps under 16 bytes:
    'none', 'int3', 'nop' or 'other' (a jump table's end, data)."""
    c = collections.Counter()
    for a, n in fns:
        i = bisect.bisect_left(starts, a + n)
        if i == len(starts) or starts[i] - (a + n) >= 16:
            continue
        gap = set(read(a + n, starts[i] - (a + n)))
        c['none' if not gap else 'int3' if gap == {0xcc} else 'nop' if gap == {0x90} else 'other'] += 1
    return c


def pattern(code, relocs):
    """(regex over bytes, fixed byte count) of `code` with the fields of `relocs`,
    [(offset, type)], matching anything."""
    fixed = bytearray(b'\1' * len(code))
    for offset, typ in relocs:
        for k in range(offset, min(offset + FIELD.get(typ, 4), len(code))):
            if k >= 0:
                fixed[k] = 0
    text = b''.join(re.escape(bytes([c])) if k else b'.' for c, k in zip(code, fixed))
    return re.compile(text, re.S), sum(fixed)


def object_functions(obj):
    """(code, [(offset, relocation type)]) of each function of one i386 object: a code section cut
    at its function symbols, trailing padding dropped. Nothing for any other member."""
    if len(obj) < 20:
        return
    machine, nsec, _, symoff, nsym, opt, _ = struct.unpack_from('<HHIIIHH', obj, 0)
    if machine != 0x14c or symoff + nsym * 18 > len(obj):
        return
    starts = collections.defaultdict(set)
    i = 0
    while i < nsym:
        raw, value, section, typ, sclass, naux = struct.unpack_from('<8sIhHBB', obj, symoff + i * 18)
        if (sclass == 2 or (sclass == 3 and (typ >> 4) == 2)) and not raw.startswith(b'$'):
            starts[section].add(value)
        i += 1 + naux
    for s in range(1, nsec + 1):
        at = 20 + opt + 40 * (s - 1)
        size, data, relocs = struct.unpack_from('<III', obj, at + 16)
        count = struct.unpack_from('<H', obj, at + 32)[0]
        if not struct.unpack_from('<I', obj, at + 36)[0] & 0x20 or not size:
            continue
        code = obj[data:data + size]
        fixups = [(va, typ) for va, _, typ in
                  (struct.unpack_from('<IIH', obj, relocs + 10 * k) for k in range(count))]
        cuts = sorted(starts[s] | {0}) + [size]
        for lo, hi in zip(cuts, cuts[1:]):
            body = code[lo:hi].rstrip(b'\xcc\x90')
            if body:
                yield body, [(va - lo, t) for va, t in fixups if lo - 3 <= va < lo + len(body)]


def _rows():
    with open(paths.FUNCTIONS_CSV, newline='') as f:
        return list(csv.DictReader(f))


def _exe():
    with open(paths.EXE, 'rb') as f:
        return coff.PeImage(f.read())


def scan():
    rows, exe = _rows(), _exe()
    starts = sorted(int(r['address'], 16) for r in rows)
    print('| range | functions | 16-byte aligned | next function follows at once | padded with nop '
          '| padded with int3 | other |')
    print('|---|---|---|---|---|---|---|')
    for name, lo, hi in RANGES:
        fns = functions(rows, lo, hi)
        aligned = sum(a % 16 == 0 for a, _ in fns)
        c = padding(fns, starts, exe.read)
        print(f'| {name}, 0x{lo:08x} to 0x{hi:08x} | {len(fns)} | {100 * aligned / len(fns):.0f}% | '
              + ' | '.join(str(c[k]) for k in ('none', 'nop', 'int3', 'other')) + ' |')
    return 0


def match():
    folder = os.path.join(paths.TOOLS, 'vc6-lib')
    rows, exe = _rows(), _exe()
    lo, hi = RANGES[0][1], RANGES[-1][2]
    text = exe.read(lo, hi - lo)
    known = {a for _, first, end in RANGES for a, _ in functions(rows, first, end)}
    found = {s: set() for s in SETS}
    for s in SETS:
        for lib in LIBRARIES:
            path = os.path.join(folder, s, lib)
            if not os.path.isfile(path):
                print(f'runtime_library: no {s}/{lib} (toolchain/vc6-lib/fetch.sh)', file=sys.stderr)
                return 2
            with open(path, 'rb') as f:
                members = units.archive_members(f.read())
            for _, obj in members:
                for code, relocs in object_functions(obj):
                    regex, fixed = pattern(code, relocs)
                    if fixed >= MIN_FIXED:
                        found[s].update(a for a in (lo + m.start() for m in regex.finditer(text))
                                        if a in known)
    either = set().union(*found.values())
    print('| range | functions | in the initial set | in the SP6 set | in either | bytes in either |')
    print('|---|---|---|---|---|---|')
    for name, first, end in RANGES:
        fns = functions(rows, first, end)
        got = sum(n for a, n in fns if a in either)
        print(f'| {name} | {len(fns)} | ' + ' | '.join(
            str(sum(a in s for a, _ in fns)) for s in (found['initial'], found['sp6'], either))
            + f' | {got} of {sum(n for _, n in fns)} |')
    return 0


def _masked(data, offsets):
    b = bytearray(data)
    for o in offsets:
        b[o:o + 4] = b'\0\0\0\0'
    return bytes(b)


def _differs(differs, wanted):
    """The addresses that differ, or `all but` the others where that is shorter."""
    same = [a for a in wanted if a not in differs]
    names, lead = (same, 'all but ') if len(same) < len(differs) else (differs, '')
    if not names:
        return 'all' if differs else 'none'
    return lead + ' '.join(f'0x{a:08x}' for a in names)


def probe(out):
    with open(paths.UNITS) as f:
        profiles = json.load(f)['profiles']
    with open(PROBE) as f:
        wanted = [int(a, 16) for a in re.findall(r'^// STARFLEETOP (0x[0-9a-f]{8})\b', f.read(), re.M)]
    exe = _exe()
    size = {int(r['address'], 16): int(r['size'] or 0) for r in _rows()}
    line = profiles['game-release']['flags']
    runs = [(n, profiles[n]['flags']) for n in ('game-release', 'sdk-release')]
    runs += [('-', line.replace('/O1', v)) for v in VARIANTS]
    failed = False
    print('| profile | setting | exact | differs |')
    print('|---|---|---|---|')
    for i, (name, flags) in enumerate(runs):
        d = os.path.join(out, str(i))
        os.makedirs(d, exist_ok=True)
        p = subprocess.run([paths.HARNESS_CL] + flags.split() + [f'/Fo{d}/', 'probe.cpp'],
                           cwd=os.path.dirname(PROBE), capture_output=True, text=True,
                           env=dict(os.environ, SFCOP_ROOT=paths.SFCOP_ROOT))
        if p.returncode != 0:
            print(p.stdout + p.stderr, file=sys.stderr)
            return 2
        with open(os.path.join(d, 'probe.obj'), 'rb') as f:
            obj = coff.CoffObject(f.read())
        differs = []
        for addr in wanted:   # each probe's name carries the address it reproduces
            syms = [n for n in obj.function_names() if re.match(rf'\?(\w+@)?[Pp]robe_{addr:08x}@', n)]
            if len(syms) != 1:
                print(f'runtime_library: {len(syms)} symbols in probe.obj name 0x{addr:08x}',
                      file=sys.stderr)
                return 2
            sec, off, n = obj.function(syms[0])
            ours = sec.data[off:off + n].rstrip(b'\xcc\x90')
            fixups = [r[0] - off for r in sec.relocs if off <= r[0] < off + n]
            if len(ours) != size[addr] or _masked(ours, fixups) != _masked(exe.read(addr, len(ours)), fixups):
                differs.append(addr)
        if name == 'game-release':     # both halves of the claim: /O1 reproduces every probe
            failed |= bool(differs)
        elif name == 'sdk-release':    # and /O2 none, but the neutral one
            failed |= set(differs) != set(wanted) - NEUTRAL
        setting = ' '.join(f for f in flags.split() if re.match(r'/O|/Gs', f))
        print(f'| {name} | `{setting}` | {len(wanted) - len(differs)} | '
              + _differs(differs, wanted) + ' |')
    return 1 if failed else 0


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split('\n\n')[0])
    sub = ap.add_subparsers(dest='cmd', required=True)
    sub.add_parser('scan')
    sub.add_parser('match')
    pp = sub.add_parser('probe')
    pp.add_argument('--out', default=os.path.join(paths.WORK, 'calibration', 'runtime_library'))
    args = ap.parse_args(argv)
    return probe(args.out) if args.cmd == 'probe' else {'scan': scan, 'match': match}[args.cmd]()


if __name__ == '__main__':
    sys.exit(main())
