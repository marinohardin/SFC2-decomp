"""The second names of a shared body (harness/second_names.tsv): an address the original's linker
gives several identical functions, called under a name the evidence index does not have there.

A row is credited only with a written proof, and only when its evidence holds in the original:

- `vftable`: the slot of the class's own vftable that `where` names (`0x<vftable>+<slot>`) holds
  the address, and the exe's run-time type information names that vftable as the class of the
  symbol (analysis/symbols/STARFLEETOP.data.tsv).
- `sdk-library`: the SDK library match (`where` names the table) lists exactly this symbol at the
  address in a label tier: the library's body is the body at the address. This is the weaker of
  the two. A tiny body matches many library functions, so the table can list unrelated symbols
  at the same address: it shows that the name is possible, and the proof says why it is right.

A row that does not hold is an error of the run, never a silent skip."""
import csv
import os
import re
import struct

from harness.lib import coff, funcs, twoclasses

COLUMNS = ('address', 'symbol', 'evidence', 'where', 'proof')
KINDS = ('vftable', 'sdk-library')
PROOF_MIN = 60      # characters: a proof says what was compared, not "same body"
_ADDRESS = re.compile(r'0x[0-9a-f]{8}\Z')
_CITED = re.compile(r'0x[0-9a-f]{8}\b')
_SLOT = re.compile(r'(0x[0-9a-f]{8})\+(\d+)\Z')
_VIRTUAL = re.compile(r'\?(\w+)@((?:\w+@)+)@[UME][AB]E')
_PLACEHOLDER_SLOT = re.compile(r'vfunction(\d+)\Z')


class SecondNameError(Exception):
    """A row of the list that cannot be credited."""


def load(path):
    """The rows of `path` as dicts, [] without the file. Raises SecondNameError, naming the line,
    on a row that is malformed, repeated or without a written proof."""
    try:
        with open(path, encoding='utf-8', newline='') as f:
            lines = f.read().split('\n')
    except FileNotFoundError:
        return []
    name = os.path.basename(path)
    rows, seen, head = [], set(), None
    for n, line in enumerate(lines, 1):
        if not line or line.startswith('#'):
            continue
        cells = line.split('\t')
        if head is None:
            head = tuple(cells)
            if head != COLUMNS:
                raise SecondNameError(f'{name}:{n}: the header is not {" ".join(COLUMNS)}')
            continue
        if len(cells) != len(COLUMNS):
            raise SecondNameError(f'{name}:{n}: {len(cells)} cells, the header has {len(COLUMNS)}')
        row = dict(zip(COLUMNS, cells))
        where = f'{name}:{n}: {row["address"]} {row["symbol"]}'
        if not _ADDRESS.match(row['address']):
            raise SecondNameError(f'{name}:{n}: {row["address"]!r} is not an address (0x and 8 hex digits)')
        if not row['symbol'].startswith('?'):
            raise SecondNameError(f'{where}: not a decorated C++ symbol')
        if row['evidence'] not in KINDS:
            raise SecondNameError(f'{where}: evidence {row["evidence"]!r} is not one of {", ".join(KINDS)}')
        if len(row['proof'].strip()) < PROOF_MIN:
            raise SecondNameError(f'{where}: a second name needs a written proof of at least '
                                  f'{PROOF_MIN} characters: how the exe shows this is the name called')
        if not set(_CITED.findall(row['proof'])) - {row['address']}:
            raise SecondNameError(f'{where}: the proof cites no address but the row\'s own: name the '
                                  'call or the table of the exe it was read from')
        if (row['address'], row['symbol']) in seen:
            raise SecondNameError(f'{where}: listed twice')
        seen.add((row['address'], row['symbol']))
        rows.append(row)
    if head is None:
        raise SecondNameError(f'{name}: no header line')
    return rows


def _check_vftable(row, exe, vftables):
    m = _SLOT.match(row['where'])
    if not m:
        return f'`where` {row["where"]!r} is not 0x<vftable>+<slot>'
    table, slot = int(m.group(1), 16), int(m.group(2))
    v = _VIRTUAL.match(row['symbol'])
    if not v:
        return 'the symbol is not a virtual member function, so no vftable proves it'
    want = f'??_7{v.group(2)}@6B@'
    if vftables.get(table) != want:
        return f'the exe names the vftable at 0x{table:08x} {vftables.get(table) or "nothing"}, not {want}'
    p = _PLACEHOLDER_SLOT.match(v.group(1))
    if p and int(p.group(1)) != slot + 1:
        return f'{v.group(1)} is slot {int(p.group(1)) - 1}, the row says slot {slot}'
    if any(table < t <= table + 4 * slot for t in vftables):
        return f'slot {slot} lies past the end of the vftable at 0x{table:08x}'
    try:
        got = struct.unpack('<I', exe.read(table + 4 * slot, 4))[0]
    except coff.CoffError as e:
        return f'the vftable slot cannot be read: {e}'
    if got != int(row['address'], 16):
        return f'slot {slot} of the vftable at 0x{table:08x} holds 0x{got:08x}'
    return None


def _check_library(row, tables):
    path = next((p for p in tables if os.path.basename(p) == row['where']), None)
    if path is None:
        return f'`where` {row["where"]!r} is not an SDK match table the harness reads'
    with open(path, newline='') as f:
        for r in csv.DictReader(f, delimiter='\t'):
            if r.get('mangled_name') == row['symbol'] and int(r['address'], 16) == int(row['address'], 16) \
                    and r.get('tier') in funcs.LABEL_TIERS:
                return None
    return f'{row["where"]} does not match this symbol at the address'


def check(row, exe, vftables, tables, known_names=None):
    """None when the row's evidence holds in the original, else what is wrong."""
    scope = twoclasses.scope(row['symbol'])
    if scope and not twoclasses.is_real(scope, twoclasses.known_names() if known_names is None
                                        else known_names):
        return f'{scope} is a placeholder class: a second name is a real one'
    if row['evidence'] == 'vftable':
        return _check_vftable(row, exe, vftables)
    return _check_library(row, tables)


def credit(index, rows, exe, vftables, tables, known_names=None):
    """Put every row that holds in `index.proven` ({symbol: {address: proof}}) and return the
    errors of the others, one line each."""
    errors = []
    for row in rows:
        why = check(row, exe, vftables, tables, known_names)
        if why:
            errors.append(f'second name {row["symbol"]} at {row["address"]} is not proven: {why}')
        else:
            funcs.add_proven(index, row['symbol'], int(row['address'], 16), row['proof'])
    return errors
