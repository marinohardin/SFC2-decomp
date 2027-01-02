"""Optional offline call-site index. Outputs addresses and counts, never instruction text."""
import argparse
from bisect import bisect_left
import csv
import hashlib
import json
from pathlib import Path
import re
import subprocess

RETAIL = '264da726075c30fea181273e29ac9c98a51936011a7fdf7a490bec4fe4d2c883'


def digest(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def decode(exe, bounds=()):
    args = ['objdump', '-D', '-j', '.text', '--no-show-raw-insn', '-Mintel']
    if bounds:
        args += ['--start-address='+hex(bounds[0]), '--stop-address='+hex(bounds[1])]
    pattern = re.compile(r'^\s*([a-fA-F0-9]+):\s+(\S+)\s*(.*)$')
    starts, calls, refs = set(), [], []
    with subprocess.Popen(args + [str(exe)], stdout=subprocess.PIPE, text=True,
                          encoding='ascii', errors='replace') as proc:
        for line in proc.stdout:
            match = pattern.match(line)
            if not match:
                continue
            addr, op, operand = match.groups()
            site = int(addr,16)
            starts.add(site)
            if op not in ('call','jmp') and not op.startswith('j'):
                for match in re.finditer(r'\b0x([a-fA-F0-9]{6,8})\b',operand):
                    value=int(match[1],16)
                    if 0x400000 <= value < 0x1000000:
                        refs.append((site,'operand',value))
            if op == 'call':
                target = re.match(r'0x([a-fA-F0-9]+)\b', operand)
                calls.append((site, int(target[1],16) if target else None))
                if not target:
                    ptr = re.search(r'(?:ds:|\[)0x([0-9a-fA-F]{6,8})',operand)
                    disp = re.search(r'\[e\w{2}(?:\+0x([a-fA-F0-9]+))?\]',operand)
                    if ptr:
                        refs.append((site,'pointer',int(ptr[1],16)))
                    elif disp:
                        refs.append((site,'dispatch displacement',int(disp[1] or '0',16)))
    if proc.returncode or not starts:
        raise ValueError('objdump failed or no instructions found')
    return starts, sorted(calls),sorted(set(refs))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('catalog', type=Path)
    parser.add_argument('exe', type=Path)
    parser.add_argument('output', type=Path)
    args = parser.parse_args()
    if digest(args.exe) != RETAIL:
        raise ValueError('unexpected retail hash')
    starts, calls, refs = decode(args.exe)
    references = []
    results = {}
    repairs = 0
    for row in csv.DictReader(args.catalog.read_text(encoding='utf-8-sig').splitlines()):
        start = int(row['address'],16)
        end = start + int(row['size'])
        if start not in starts:
            repairs += 1
            _, edges, targets = decode(args.exe, (start,end))
        else:
            edges = calls[bisect_left(calls,(start,)):bisect_left(calls,(end,))]
            targets = refs[bisect_left(refs,(start,)):bisect_left(refs,(end,))]
        references.extend((start,*t) for t in targets)
        results[str(start)] = edges
    payload = dict(retail=RETAIL, catalog=digest(args.catalog), calls=results,references=references,
                   decoder=subprocess.check_output(['objdump','--version'], text=True).splitlines()[0])
    with args.output.open('x', encoding='utf-8') as out:
        json.dump(payload, out, separators=(',',':'))
    print(len(results), 'entries,', sum(map(len,results.values())), 'calls,', repairs, 'realigned')


if __name__ == '__main__':
    main()
