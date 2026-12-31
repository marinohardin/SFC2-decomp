#!/usr/bin/env python3
"""Apply the corrections of analysis/results/function_corrections.tsv to the exports (step 5e).

Some rows of functions.csv are not what the executable says: the return path after a catch
handler or a switch case stands as a function of its own, a function's row ends too early, two
functions share one row, a row covers alignment padding, or class recovery labelled a function
with an object it only uses. The earlier steps mend what a general rule can decide; the rest is
listed by address, each with its reason, read from the executable's own instructions.

Columns of the table (tab-separated; `#` starts a comment line):

- `address`: the function's start, 8 hex digits;
- `size`: its size as functions.csv counts it: every byte from the start to the end, switch
  tables included, without the exception funclets inside it, which have rows of their own. 0
  takes the row out of the list (padding);
- `replaces`: the rows that are part of this function and go, space-separated. A row that covers
  the end of one function and the start of the next is replaced by the second and resized by its
  own line;
- `name`: the function's name when the row's own is wrong or the start is new; else empty. A name
  without evidence is `FUN_<address>`;
- `why`: the reason.

A function at an address without a row takes the source file of the first row it replaces. A
corrected row gains the tag `corrected`. The script stops, writing nothing, when a replaced row
lies outside its function, when another function's row starts inside a corrected one, or when
vtables.csv names a removed row. strings_to_functions.csv, vtables.csv and unnamed_regions.csv
follow the changes.

Usage: correct_functions.py <exports dir> <function_corrections.tsv>. Rewrites the CSVs in place
and prints what it changed; running it again changes nothing.
"""
import bisect
import csv
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from join_eh_prologs import _rewrite, unnamed_regions  # noqa: E402

csv.field_size_limit(1 << 24)

TAG = 'corrected'
COLUMNS = ['address', 'size', 'replaces', 'name', 'why']


def load(path):
    """[(address, size, [replaced addresses], name, why)], in file order."""
    with open(path, newline='') as f:
        lines = [x.rstrip('\n').split('\t') for x in f if x.strip() and not x.startswith('#')]
    if not lines or lines[0] != COLUMNS:
        raise ValueError(f'{path}: the first line is not ' + ' '.join(COLUMNS))
    out, seen = [], set()
    for x in lines[1:]:
        if len(x) != len(COLUMNS) or not x[4]:
            raise ValueError(f'{path}: a row needs {len(COLUMNS)} columns and a reason: {x}')
        a = int(x[0], 16)
        if a in seen:
            raise ValueError(f'{path}: {a:08x} stands twice')
        seen.add(a)
        out.append((a, int(x[1]), [int(r, 16) for r in x[2].split()], x[3], x[4]))
    return out


def _tagged(row):
    tags = [t for t in (row.get('tags') or '').split(';') if t]
    return dict(row, tags=';'.join(tags + ([] if TAG in tags else [TAG])))


def _named(row, name):
    default = name == f'FUN_{row["address"]}'
    return dict(row, name=name, mangled='', demangled='',
                name_source='default' if default else 'rtti-class-recovery')


def end_of(address, size, by, starts):
    """Where a function's bytes end: `size` bytes from `address`, passing over the exception
    funclets whose rows start among them."""
    end = address + size
    for a in starts:
        if a >= end:
            break
        if a > address and by[a]['kind'] == 'eh-funclet':
            end += int(by[a]['size'])
    return end


def correct(rows, corrections):
    """(the rows corrected, {old start: the start of the row that holds it now, or None}).
    Raises ValueError when a correction does not fit the rows."""
    by = {int(r['address'], 16): dict(r) for r in rows}
    old = dict(by)
    moved = {}
    for a, size, replaces, name, _ in corrections:
        gone = [r for r in replaces if r in by]
        if not size:
            if by.pop(a, None) is not None:
                moved[a] = None
            continue
        head = by.get(a)
        if head is None:
            source = next((old[r] for r in replaces if r in old), None)
            head = dict.fromkeys(rows[0], '')
            head.update(is_library='0', kind='function', address=f'{a:08x}')
            if source is not None:
                head.update({k: source[k] for k in ('translation_unit', 'tu_evidence', 'headers',
                                                    'is_library', 'library')})
            head = _named(head, f'FUN_{a:08x}')
        elif head['kind'] == 'eh-funclet' and head['size'] == str(size) and not gone:
            continue        # an exception handler, corrected and then marked (mark_eh_handlers.py)
        elif head['kind'] == 'eh-funclet':
            raise ValueError(f'{a:08x} is an exception funclet')
        row = dict(head, size=str(size))
        if name and row['name'] != name:
            row = _named(row, name)
        for r in gone:
            o = by.pop(r)
            moved[r] = a
            if o['translation_unit'] and row['tu_evidence'] in ('', 'neighbour'):
                row.update({k: o[k] for k in ('translation_unit', 'tu_evidence', 'headers')})
        by[a] = _tagged(row) if a not in old or dict(row, tags='') != dict(old[a], tags='') \
            else row
    starts = sorted(by)
    for a, size, replaces, _, _ in corrections:
        if not size:
            continue
        end = end_of(a, size, by, starts[bisect.bisect_left(starts, a):])
        for r in replaces:
            if r in old and (r + int(old[r]['size'] or 0) <= a or r >= end):
                raise ValueError(f'{r:08x} is no part of {a:08x}..{end:08x}')
        inside = [s for s in starts if a < s < end and by[s]['kind'] != 'eh-funclet']
        if inside:
            raise ValueError(f'{inside[0]:08x} starts inside {a:08x}..{end:08x}')
    return [by[a] for a in starts], moved


def main(argv):
    exports, table = argv[1], argv[2]
    corrections = load(table)
    with open(f'{exports}/functions.csv', newline='') as f:
        old = list(csv.DictReader(f))
    try:
        new, moved = correct(old, corrections)
    except ValueError as e:
        sys.exit(f'{table}: {e}')
    names = {int(r['address'], 16): r['name'] for r in new}
    with open(f'{exports}/vtables.csv', newline='') as f:
        for r in csv.DictReader(f):
            if int(r['function_address'] or '0', 16) in moved:
                sys.exit(f'vtables.csv names {r["function_address"]}, which is no start')
    if new != old:
        _rewrite(f'{exports}/functions.csv', lambda _: new)
        _rewrite(f'{exports}/unnamed_regions.csv',
                 lambda regions: unnamed_regions(old, new, regions))
        before = {int(r['address'], 16): r['name'] for r in old}

        def follow(rows):
            for r in rows:
                a = int(r['function_address'] or '0', 16)
                a = moved.get(a) or a
                if a in names and (names[a] != before.get(a)
                                   or a != int(r['function_address'], 16)):
                    r['function_address'], r['function'] = f'{a:08x}', names[a]
            return rows
        _rewrite(f'{exports}/strings_to_functions.csv', follow)
        _rewrite(f'{exports}/vtables.csv', follow)
    changed = sum(1 for r in new if r not in old)
    print(f'{len(corrections)} corrections: {changed} rows changed or added, {len(moved)} rows '
          f'gone; {len(old)} rows before, {len(new)} after')


if __name__ == '__main__':
    main(sys.argv)
