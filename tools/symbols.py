#!/usr/bin/env python3
"""The symbol table (analysis/symbols/STARFLEETOP.tsv): check it, fill a symbol in, show rows.

One row per function of the original; analysis/symbols/README.md describes the columns. The
table is edited through this tool only (`add`), and written first by
analysis/scripts/seed_symbols.py.

    python3 tools/symbols.py [--table T] check [--functions F] [--build B] [--src-root R]
    python3 tools/symbols.py [--table T] add <address> <symbol> [--declaration TEXT]
    python3 tools/symbols.py [--table T] claim [<address>...] [--build B] [--src-root R]
                                                 [--replace-evidence]
    python3 tools/symbols.py [--table T] reclass <address> <class> --evidence TEXT [--force]
    python3 tools/symbols.py [--table T] replace <address> <symbol> --reason TEXT
                                                 [--build B] [--src-root R]
    python3 tools/symbols.py [--table T] fold <address> <symbol> --reason TEXT
                                                 [--confirm-identical] [--build B] [--src-root R]
    python3 tools/symbols.py [--table T] show <address>...

`check` compares the table with <build>/symbols.tsv only when the build was made from the tree
under --src-root (harness/lib/symtab.py, build_is_current); otherwise it prints an INFO line.

`check` exits 1 with one line per finding that starts ERROR; a line that starts WARN is
informational.
"""
import argparse
import csv
import json
import os
import re
import sys

REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, REPO)

COLUMNS = ('address', 'kind', 'name', 'class', 'symbol', 'symbol_evidence', 'declaration',
           'evidence')
KINDS = ('function', 'thunk', 'folded')
# Where a row's name came from: claim (the claiming unit's compiled symbol), mangled
# (functions.csv), sdk (an SDK library match), rtti (class recovery), fid (Ghidra's function id);
# vtable and none mean the name is the placeholder fn_<address> (vtable: the class is known
# from a vtable slot).
EVIDENCE = ('claim', 'mangled', 'sdk', 'rtti', 'fid', 'vtable', 'none')
PLACEHOLDER_EVIDENCE = ('vtable', 'none')
# Where a symbol came from: claim (what the claiming unit compiled; it tracks the build),
# mangled (functions.csv), callers (every exact caller's relocation names it), add (this tool).
SYMBOL_EVIDENCE = ('claim', 'mangled', 'callers', 'add')
# Evidence `claim` does not overwrite unless told to (--replace-evidence): the original's own
# mangled name (functions.csv) and a name `add` wrote are first-writer-wins. `callers` is
# provisional and `claim`/none are the claim's own.
HELD_EVIDENCE = ('mangled', 'add')
PER_UNIT_PREFIXES = ('$', '_$', '__real@', '??_C@')   # as harness/lib/verify.py: never seeded
ADDRESS = re.compile(r'^0x[0-9a-f]{8}$')
# ?name@scope@@... (a C++ symbol), _name or _name@N (cdecl, stdcall), @name@N (fastcall).
MANGLED = re.compile(r'^(\?[^\s@][^\s]*@[^\s]*|_[A-Za-z0-9_$?@]+|@[A-Za-z0-9_]+@\d+)$')
# A name that stands in for evidence: Ghidra's and this project's placeholders, the stand-in
# classes sessions invented, an analyzer's vfunctionN, and this project's own names (`dc_<Name>`,
# docs/CONVENTIONS.md §3.1): readable, but no evidence of what the original was called.
OWN_NAME = re.compile(r'^dc_\w+$')
PLACEHOLDER = re.compile(r'^(?:dc_\w+|(?:fn|FUN|thunk_FUN)_[0-9a-fA-F]{8}(?:_\w+)?|tObject_[0-9a-fA-F]{8}\w*'
                         r'|[cC]_[0-9a-fA-F]{8}\w*|c_\w+_Field\d+|vfunction\d+)$')
VTBL_CLASS = re.compile(r'^tVtbl_[0-9a-f]{8}$')
OPERATORS = {'2': 'new', '3': 'delete', '4': '=', '5': '>>', '6': '<<', '7': '!', '8': '==',
             '9': '!=', 'A': '[]', 'C': '->', 'D': '*', 'E': '++', 'F': '--', 'G': '-', 'H': '+',
             'I': '&', 'J': '->*', 'K': '/', 'L': '%', 'M': '<', 'N': '<=', 'O': '>', 'P': '>=',
             'Q': ',', 'R': '()', 'S': '~', 'T': '^', 'U': '|', 'V': '&&', 'W': '||', 'X': '*=',
             'Y': '+=', 'Z': '-='}


def shown(path):
    rel = os.path.relpath(path, REPO)
    return path if rel.startswith('..') else rel


def default_table():
    return os.path.join(REPO, 'analysis', 'symbols', 'STARFLEETOP.tsv')


def plausible_symbol(symbol):
    """True when `symbol` can be an MSVC symbol: no blanks, no C++ scope or parentheses."""
    return bool(MANGLED.match(symbol)) and '::' not in symbol and '(' not in symbol


def is_placeholder(component):
    """True for one name component (`fn_00401000`, `tObject_00401000`, `vfunction3`, ...)."""
    return bool(PLACEHOLDER.match(component.lstrip('~')))


def components(name):
    """The parts of 'Outer::Inner::method' split at '::' outside <...>."""
    out, depth, start = [], 0, 0
    for i, ch in enumerate(name):
        if ch == '<':
            depth += 1
        elif ch == '>':
            depth -= 1
        elif ch == ':' and depth == 0 and name[i:i + 2] == '::':
            out.append(name[start:i])
            start = i + 2
    out.append(name[start:])
    return out


def has_placeholder(name):
    """True when any component of a qualified name is a placeholder."""
    return any(is_placeholder(c) for c in components(name))


def split_qualified(name):
    """('Outer::Inner', 'method') for 'Outer::Inner::method', ignoring a '::' inside <...>."""
    parts = components(name)
    return '::'.join(parts[:-1]), parts[-1]


def head_scopes(symbol):
    """(special code or '', scopes, what follows '@@') of a plain MSVC symbol, or None when it
    does not read with certainty (a template, another special name, a C symbol, a scope that is
    not an identifier or is only digits)."""
    if not symbol.startswith('?'):
        return None
    body, special = symbol[1:], ''
    if body.startswith('?'):
        code, body = body[1:2], body[2:]
        if code and code in '01':
            special = code
        elif code in OPERATORS:
            special = 'op' + code
        else:
            return None
    if '@@' not in body:
        return None
    head, rest = body.split('@@', 1)
    if '?' in head:
        return None
    scopes = head.split('@')
    if not all(s and s.replace('_', 'a').isalnum() and not s.isdigit() for s in scopes):
        return None
    return special, scopes, rest


def callee_verdict(symbol, address):
    """(True, '') when a symbol named by a caller's relocation may be written for the function at
    the int `address` (the seed's rule for `callers`, and the loop's for `add`), else (False,
    reason). No placeholder component is allowed except the function's own name fn_<address>,
    free or member of a class with a real name."""
    h = head_scopes(symbol)
    if h is None:
        return True, ''
    special, scopes, _ = h
    bad = [i for i, s in enumerate(scopes) if is_placeholder(s)]
    if not bad:
        return True, ''
    if not special and bad == [0] and scopes[0].lower() == f'fn_{address:08x}':
        return True, ''
    if bad == [0] and not special and OWN_NAME.match(scopes[0]):
        return False, 'own-name-on-an-unclaimed-function'
    if bad == [0] and not special:
        return False, 'fn-name-of-another-address'
    return False, 'placeholder-class'


def decode_symbol(symbol):
    """(qualified name, class) from a plain MSVC symbol, or None for anything it does not read
    with certainty. `?m@A@B@@Q...` is B::A::m of class B::A; a non-member (`@@Y...`) has no
    class, its qualifier is a namespace; a constructor `??0A@B@@...` is B::A::A, a destructor
    B::A::~A."""
    h = head_scopes(symbol)
    if h is None:
        return None
    special, scopes, rest = h
    nonmember = rest[:1] == 'Y'
    if special:
        qual = '::'.join(reversed(scopes))
        last = scopes[0] if special in ('0', '1') else f'operator{OPERATORS[special[2:]]}'
        name = f'{qual}::{"~" if special == "1" else ""}{last}'
    else:
        qual = '::'.join(reversed(scopes[1:]))
        name = f'{qual}::{scopes[0]}' if qual else scopes[0]
    return name, '' if nonmember else qual


def symbol_placeholders(symbol):
    """The placeholder name components of a symbol's name and scopes (not its argument types)."""
    h = head_scopes(symbol)
    if h is None:
        return []
    return [s for s in h[1] if is_placeholder(s)]


def address_text(text):
    """'0x006fc690', '006FC690' or 'fn_006fc690' as '0x006fc690'; ValueError otherwise."""
    s = text.strip().lower()
    for prefix in ('fn_', '0x'):
        if s.startswith(prefix):
            s = s[len(prefix):]
    if not re.fullmatch(r'[0-9a-f]{1,8}', s):
        raise ValueError(f'{text!r} is not an address')
    return f'0x{int(s, 16):08x}'


def sort_key(row):
    """Address, the primary row before its folded rows, then the folded rows by symbol."""
    return (int(row['address'], 16), row['kind'] == 'folded', row['symbol'], row['name'])


def format_rows(rows):
    """The file text: the header and one line per row, sorted, LF, no quoting."""
    lines = ['\t'.join(COLUMNS)]
    lines += ['\t'.join(r[c] for c in COLUMNS) for r in sorted(rows, key=sort_key)]
    return '\n'.join(lines) + '\n'


def write_atomic(path, text):
    """Write `text` to a temporary file beside `path` and rename it over `path`."""
    tmp = path + '.tmp'
    try:
        with open(tmp, 'w', encoding='utf-8', newline='') as f:
            f.write(text)
        os.replace(tmp, path)
    except BaseException:
        try:
            os.remove(tmp)
        except OSError:
            pass
        raise


def read_rows(path):
    """The rows of a table as dicts; a line with another column count is skipped (`check`
    reports it)."""
    rows = []
    with open(path, encoding='utf-8', newline='') as f:
        for n, line in enumerate(f.read().split('\n')[:-1], 1):
            cells = line.split('\t')
            if n == 1 or len(cells) != len(COLUMNS):
                continue
            rows.append(dict(zip(COLUMNS, cells)))
    return rows


def known_functions(functions_csv):
    """{address text: 'function' or 'thunk'} for the functions of functions.csv (the exception
    funclets are not functions)."""
    out = {}
    with open(functions_csv, newline='') as f:
        for r in csv.DictReader(f):
            kind = r.get('kind') or 'function'
            if kind in ('function', 'thunk'):
                out[f'0x{int(r["address"], 16):08x}'] = kind
    return out


def check_text(text, known, build_symbols=None, build_level='WARN', claimed=None):
    """The findings for the table text: ['ERROR ...' or 'WARN ...', ...], in file order.
    `known` is known_functions(); `build_symbols` {address: compiled symbol of a current claim}
    or None; a difference from the table is a finding of level `build_level`. `claimed` is the
    set of current claims' addresses when known: a row with symbol_evidence claim at another
    address is an error."""
    out = []
    err = out.append
    if '\r' in text:
        err('ERROR the file has CR characters; lines end in LF only')
    if text and not text.endswith('\n'):
        err('ERROR the file does not end in a newline')
    lines = text.split('\n')
    if lines and lines[-1] == '':
        lines.pop()
    if not lines or lines[0] != '\t'.join(COLUMNS):
        err('ERROR line 1: the header is not ' + '\t'.join(COLUMNS))
    rows, last = [], None
    for n, line in enumerate(lines[1:], 2):
        cells = line.split('\t')
        if len(cells) != len(COLUMNS):
            err(f'ERROR line {n}: {len(cells)} columns, expected {len(COLUMNS)}')
            continue
        row = dict(zip(COLUMNS, cells))
        if not ADDRESS.match(row['address']):
            err(f'ERROR line {n}: address {row["address"]!r} is not 0x followed by 8 lowercase hex digits')
            continue
        if row['kind'] not in KINDS:
            err(f'ERROR line {n}: kind {row["kind"]!r} is not one of {", ".join(KINDS)}')
        if row['evidence'] not in EVIDENCE:
            err(f'ERROR line {n}: evidence {row["evidence"]!r} is not one of {", ".join(EVIDENCE)}')
        if not row['name']:
            err(f'ERROR line {n}: empty name')
        elif (row['evidence'] in PLACEHOLDER_EVIDENCE) != (row['name'] == 'fn_' + row['address'][2:]):
            err(f'ERROR line {n}: name {row["name"]!r} and evidence {row["evidence"]!r} disagree: '
                'a placeholder name is fn_<address> with evidence vtable or none, and only that')
        elif row['evidence'] not in PLACEHOLDER_EVIDENCE and has_placeholder(row['name']):
            err(f'ERROR line {n}: name {row["name"]!r} has a placeholder component and is not evidence')
        if any(is_placeholder(c) for c in components(row['class'])) and not VTBL_CLASS.match(row['class']):
            err(f'ERROR line {n}: class {row["class"]!r} has a placeholder component')
        if row['symbol']:
            if row['symbol'].startswith(PER_UNIT_PREFIXES):
                err(f'ERROR line {n}: symbol {row["symbol"]!r} is per unit and is never recorded')
            elif not plausible_symbol(row['symbol']):
                err(f'ERROR line {n}: symbol {row["symbol"]!r} is not a plausible MSVC symbol')
            h = head_scopes(row['symbol'])
            if (h and not h[0] and OWN_NAME.match(h[1][0]) and row['kind'] != 'folded'
                    and row['evidence'] not in PLACEHOLDER_EVIDENCE):
                err(f'ERROR line {n}: {row["symbol"]} is this project\'s own name, but the original '
                    f'name {row["name"]} is known (evidence {row["evidence"]}): use that')
        if row['symbol_evidence'] not in SYMBOL_EVIDENCE + ('',):
            err(f'ERROR line {n}: symbol_evidence {row["symbol_evidence"]!r} is not one of '
                f'{", ".join(SYMBOL_EVIDENCE)} or empty')
        elif bool(row['symbol']) != bool(row['symbol_evidence']):
            err(f'ERROR line {n}: symbol and symbol_evidence must both be set or both empty')
        if last is not None:
            la = int(last['address'], 16)
            a = int(row['address'], 16)
            if (a, row['kind'] == 'folded') < (la, last['kind'] == 'folded'):
                err(f'ERROR line {n}: {row["address"]} is out of order after {last["address"]}')
            elif a == la and row['kind'] != 'folded':
                err(f'ERROR line {n}: address {row["address"]} appears twice; only a folded '
                    'row may repeat the address of the row above')
        if row['kind'] == 'folded' and (last is None or last['address'] != row['address']):
            err(f'ERROR line {n}: a folded row must directly follow a row at {row["address"]}')
        if row['kind'] == 'folded' and not row['symbol']:
            err(f'ERROR line {n}: a folded row needs its own symbol')
        if row['kind'] != 'folded':
            if row['address'] not in known:
                err(f'ERROR line {n}: {row["address"]} is not a function or thunk of functions.csv')
            elif row['kind'] in KINDS and known[row['address']] != row['kind']:
                err(f'ERROR line {n}: {row["address"]} is a {known[row["address"]]} in functions.csv, '
                    f'the row says {row["kind"]}')
        rows.append(row)
        last = row
    have = {r['address'] for r in rows}
    missing = sorted(a for a in known if a not in have)
    if missing:
        err(f'ERROR {len(missing)} functions of functions.csv have no row, first {missing[0]}')
    at = {}
    for r in rows:
        if r['symbol']:
            at.setdefault(r['symbol'], []).append(r)
    for sym, rs in sorted(at.items()):
        if len(rs) > 1:
            err(f'ERROR symbol {sym} appears {len(rs)} times: '
                f'{", ".join(r["address"] + " " + r["kind"] for r in rs)}')
    for r in rows:
        if build_symbols and r['kind'] != 'folded' and r['address'] in build_symbols \
                and build_symbols[r['address']] != r['symbol']:
            tail = ('run `python3 tools/symbols.py claim`' if r['symbol_evidence'] not in HELD_EVIDENCE
                    else f'its symbol_evidence is {r["symbol_evidence"]}, which `claim` does not '
                    "replace: make the claim compile the table's symbol, or `claim --replace-evidence`")
            err(f'{build_level} {r["address"]}: the last build compiled '
                f'{build_symbols[r["address"]]}, the table has {r["symbol"] or "no symbol"}; {tail}')
        if claimed is not None and r['symbol_evidence'] == 'claim' and r['address'] not in claimed:
            err(f'ERROR {r["address"]}: symbol_evidence is claim but the address is no longer '
                'claimed; run `python3 tools/symbols.py claim` to reset the row')
    return out


def current_claims(src_root):
    """The addresses (text) a FUNCTION annotation under `src_root` claims."""
    from harness.lib import source
    return {f'0x{a:08x}' for a, anns in source.scan_annotations(src_root, 'STARFLEETOP').items()
            if any(x.kind == 'FUNCTION' for x in anns)}


def read_build_symbols(build):
    """{address: symbol} of the build's symbols.tsv, or None without the file."""
    try:
        with open(os.path.join(build, 'symbols.tsv'), newline='') as f:
            return {r['address']: r['symbol'] for r in csv.DictReader(f, delimiter='\t')
                    if r.get('symbol')}
    except OSError:
        return None


def claim_lines(lines, build_symbols, claimed, only=None, replace_evidence=False):
    """(new lines, messages, refusals) after making each claimed row's symbol the build's, with
    symbol_evidence claim, and resetting a claim row whose address is no longer claimed (only
    when `only` is None). `lines` are the file's lines, header first; other lines stay as they
    are. A row whose symbol_evidence is in HELD_EVIDENCE and whose symbol differs from the
    build's is left alone and gives a refusal line (an ERROR) unless `replace_evidence`."""
    out, messages, refusals = list(lines), [], []
    for i, line in enumerate(lines[1:], 1):
        cells = line.split('\t')
        if len(cells) != len(COLUMNS) or cells[1] == 'folded':
            continue
        a = cells[0]
        if only is not None and a not in only:
            continue
        if a in claimed and a in build_symbols:
            new = build_symbols[a]
            if cells[4] != new and cells[5] in HELD_EVIDENCE and not replace_evidence:
                refusals.append(f'ERROR {a}: the build compiled {new}, but the table has {cells[4]} '
                                f'with symbol_evidence {cells[5]}; not replaced (the claim must '
                                "compile the original's symbol; --replace-evidence overrides)")
                continue
            if cells[4] != new or cells[5] != 'claim':
                messages.append(f'{a}: {cells[4] or "no symbol"} ({cells[5] or "none"}) -> {new} (claim)')
                cells[4], cells[5] = new, 'claim'
        elif only is None and a not in claimed and cells[5] == 'claim':
            messages.append(f'{a}: {cells[4]} (claim) -> no symbol (no longer claimed)')
            cells[4] = cells[5] = ''
        else:
            continue
        out[i] = '\t'.join(cells)
    return out, messages, refusals


# A claimed function's compiled symbol that differs from the table's: the seed writes the
# build's symbols, so a difference means the table is stale against the claims.
BUILD_LEVEL = 'ERROR'


def cmd_check(a):
    table = a.table or default_table()
    functions, build, src_root = a.functions, a.build, a.src_root
    if not (functions and build and src_root):
        from harness.lib import paths
        functions = functions or paths.FUNCTIONS_CSV
        build = build or paths.BUILD
        src_root = src_root or paths.SRC_ROOT
    try:
        with open(table, encoding='utf-8', newline='') as f:
            text = f.read()
    except OSError as e:
        print(f'ERROR cannot read {table}: {e.strerror}')
        return 1
    built = read_build_symbols(build)
    if built is not None:
        from harness.lib import symtab
        if not symtab.build_is_current(build, src_root):
            print('INFO the last build was not made from the current source tree: its symbols '
                  'are not compared (run harness/build-and-verify.sh --all, then check again)')
            built = None
    claimed = current_claims(src_root) if built is not None else None
    if built is not None:
        built = {k: v for k, v in built.items() if k in claimed}
    findings = check_text(text, known_functions(functions), built, BUILD_LEVEL, claimed)
    for line in findings:
        print(line)
    errors = [x for x in findings if x.startswith('ERROR')]
    if not errors:
        print(f'ok: {len(text.splitlines()) - 1} rows in {shown(table)}')
    return 1 if errors else 0


def cmd_add(a):
    table = a.table or default_table()
    try:
        address = address_text(a.address)
    except ValueError as e:
        print(f'ERROR {e}')
        return 1
    symbol, decl = a.symbol, a.declaration
    if not plausible_symbol(symbol) or symbol.startswith(PER_UNIT_PREFIXES + ('__imp_', '_imp_')):
        print(f'ERROR {symbol!r} is not a plausible MSVC symbol for a function (a per-unit or '
              'import symbol is never recorded)')
        return 1
    if a.callee:
        ok, why = callee_verdict(symbol, int(address, 16))
        if not ok:
            print(f'ERROR {symbol} is not accepted for {address} ({why})')
            return 1
    elif symbol_placeholders(symbol):
        print(f'ERROR {symbol} names a placeholder ({", ".join(symbol_placeholders(symbol))}): '
              'a placeholder is not evidence')
        return 1
    if decl is not None and ('\t' in decl or '\n' in decl):
        print('ERROR the declaration holds a tab or a newline')
        return 1
    with open(table, encoding='utf-8', newline='') as f:
        lines = f.read().split('\n')
    idx, hit = None, []
    for i, line in enumerate(lines[1:], 1):
        cells = line.split('\t')
        if len(cells) != len(COLUMNS):
            continue
        if cells[0] == address and cells[1] != 'folded':
            idx = i
        if cells[4] == symbol:
            hit.append(cells[0])
    if idx is None:
        print(f'ERROR {address} has no row in {shown(table)}')
        return 1
    row = lines[idx].split('\t')
    if row[5] == 'claim':
        print(f'ERROR {address} is claimed: its claim defines {row[4]}, and the next seed replaces '
              'whatever is written here')
        return 1
    if row[4] and row[4] != symbol and row[5] != 'callers':
        print(f'ERROR {address} already has symbol {row[4]}; first writer wins, not {symbol}')
        return 1
    d = decode_symbol(symbol)
    if row[7] not in PLACEHOLDER_EVIDENCE and d and d[0] != row[2]:
        print(f'ERROR {address} is named {row[2]}, the symbol {symbol} decodes to {d[0]}')
        return 1
    elsewhere = sorted(set(hit) - {address})
    if elsewhere:
        print(f'ERROR symbol {symbol} is already at {", ".join(elsewhere)}')
        return 1
    if decl is not None and row[6] and row[6] != decl:
        print(f'ERROR {address} already has declaration {row[6]!r}, not {decl!r}')
        return 1
    new = list(row)
    if row[4] != symbol:
        if row[4]:
            print(f'{address}: replacing the callers symbol {row[4]} with {symbol}')
        new[4], new[5] = symbol, 'add'
    if decl is not None:
        new[6] = decl
    if new == row:
        print(f'{address}: unchanged')
        return 0
    lines[idx] = '\t'.join(new)
    write_atomic(table, '\n'.join(lines))
    print(f'{address}: {symbol}')
    return 0


def reclassed(row, new_class):
    """A copy of the row's cells with class `new_class` and, where the name starts with the old
    class, the class part of the name changed; a constructor or destructor of the old class
    becomes the placeholder fn_<address> with evidence vtable (it names nothing in the new
    class). Address, kind and symbol are kept."""
    old, address = row[3], row[0]
    new = list(row)
    new[3] = new_class
    prefix = old + '::' if old else None
    if prefix and row[2].startswith(prefix):
        rest = row[2][len(prefix):]
        base = components(old)[-1]
        if rest in (base, '~' + base):
            new[2], new[7] = 'fn_' + address[2:], 'vtable'
        else:
            new[2] = new_class + '::' + rest
    return new


def cmd_reclass(a):
    """Correct the class of a row (and the class part of its name). The note is printed, not
    stored: the table has no column for it."""
    table = a.table or default_table()
    try:
        address = address_text(a.address)
    except ValueError as e:
        print(f'ERROR {e}')
        return 1
    new_class, note = a.new_class, a.evidence.strip()
    if not note or '\t' in note or '\n' in note:
        print('ERROR --evidence must be a one-line note that says how the class is known')
        return 1
    if not re.fullmatch(r'[A-Za-z_][A-Za-z0-9_]*(::[A-Za-z_][A-Za-z0-9_]*)*', new_class) \
            or has_placeholder(new_class):
        print(f'ERROR {new_class!r} is not a class name (a placeholder is not evidence)')
        return 1
    with open(table, encoding='utf-8', newline='') as f:
        lines = f.read().split('\n')
    idx = None
    for i, line in enumerate(lines[1:], 1):
        cells = line.split('\t')
        if len(cells) == len(COLUMNS) and cells[0] == address and cells[1] != 'folded':
            idx = i
    if idx is None:
        print(f'ERROR {address} has no row in {shown(table)}')
        return 1
    row = lines[idx].split('\t')
    old = row[3]
    if row[5] == 'mangled' or row[7] == 'mangled':
        print(f'ERROR {address} has a decorated name from the original ({row[4] or row[2]}): '
              'it is stronger than a correction')
        return 1
    new = reclassed(row, new_class)
    if new == row:
        print(f'{address}: unchanged')
        return 0
    if row[5] == 'claim' or row[7] == 'claim':
        if not a.force:
            print(f'ERROR {address} is claimed under {old or "no class"}: the next seed follows '
                  'the claim; use --force only if the claim is what is wrong')
            return 1
    if row[4] and not a.force:
        print(f'ERROR {address} has symbol {row[4]}, which still encodes the class {old or "(none)"} '
              'until the row is rebuilt and claimed: the symbol is stronger than a correction; '
              'use --force to change the class anyway')
        return 1
    lines[idx] = '\t'.join(new)
    write_atomic(table, '\n'.join(lines))
    print(f'{address}: class {old or "(none)"} -> {new_class}, name {new[2]} ({note})')
    return 0


# The relocation records an --all run writes to its build folder (harness/lib/verify.py): every
# relocation of an exact function that names another symbol at its target than the claim
# (reloc_breaks.tsv) or than this table (table_breaks.tsv) has.
BREAK_FILES = ('reloc_breaks.tsv', 'table_breaks.tsv')


def build_names(build, address):
    """The symbols the build's exact functions' relocations name at `address` (text) where the
    table or the claim has another one, from BREAK_FILES; None when the build has neither file."""
    out, seen = set(), False
    for name in BREAK_FILES:
        try:
            with open(os.path.join(build, name), newline='') as f:
                seen = True
                out.update(r['symbol'] for r in csv.DictReader(f, delimiter='\t')
                           if r.get('target') == address and r.get('symbol'))
        except OSError:
            continue
    return out if seen else None


def cmd_replace(a):
    """Correct a held symbol (evidence add or callers) with one the tree's build names at the
    address. The reason is printed, not stored: the table has no column for it."""
    table = a.table or default_table()
    build, src_root = a.build, a.src_root
    if not (build and src_root):
        from harness.lib import paths
        build = build or paths.BUILD
        src_root = src_root or paths.SRC_ROOT
    try:
        address = address_text(a.address)
    except ValueError as e:
        print(f'ERROR {e}')
        return 1
    symbol, reason = a.symbol, a.reason.strip()
    if not reason or '\t' in reason or '\n' in reason:
        print('ERROR --reason must be a one-line note that says why the held symbol is wrong')
        return 1
    if not plausible_symbol(symbol) or symbol.startswith(PER_UNIT_PREFIXES + ('__imp_', '_imp_')):
        print(f'ERROR {symbol!r} is not a plausible MSVC symbol for a function (a per-unit or '
              'import symbol is never recorded)')
        return 1
    ok, why = callee_verdict(symbol, int(address, 16))
    if not ok:
        print(f'ERROR {symbol} is not accepted for {address} ({why})')
        return 1
    with open(table, encoding='utf-8', newline='') as f:
        lines = f.read().split('\n')
    idx, hit = None, []
    for i, line in enumerate(lines[1:], 1):
        cells = line.split('\t')
        if len(cells) != len(COLUMNS):
            continue
        if cells[0] == address and cells[1] != 'folded':
            idx = i
        if cells[4] == symbol:
            hit.append(cells[0])
    if idx is None:
        print(f'ERROR {address} has no row in {shown(table)}')
        return 1
    row = lines[idx].split('\t')
    if row[5] == 'claim':
        print(f'ERROR {address} is claimed: its claim defines {row[4]}, and `claim` (the landing) '
              'owns the row; change the claim instead')
        return 1
    if not row[4]:
        print(f'ERROR {address} has no symbol: use `add`')
        return 1
    if row[5] not in ('add', 'callers'):
        print(f'ERROR {address} has {row[4]} with symbol_evidence {row[5]}: `replace` corrects an '
              'add or callers symbol only')
        return 1
    if row[4] == symbol:
        print(f'{address}: unchanged')
        return 0
    elsewhere = sorted(set(hit) - {address})
    if elsewhere:
        print(f'ERROR symbol {symbol} is already at {", ".join(elsewhere)}')
        return 1
    d = decode_symbol(symbol)
    if row[7] not in PLACEHOLDER_EVIDENCE and d and d[0] != row[2]:
        print(f'ERROR {address} is named {row[2]}, the symbol {symbol} decodes to {d[0]}')
        return 1
    from harness.lib import symtab
    if not symtab.build_is_current(build, src_root, symtab.BREAKS_IDENTITY_FILE):
        print('ERROR the relocation records in the build folder are not of the current source '
              'tree: run harness/build-and-verify.sh --all first, so they say what the tree names')
        return 1
    named = build_names(build, address)
    if named is None:
        print(f'ERROR {shown(build)} has no relocation records ({", ".join(BREAK_FILES)}): run '
              'harness/build-and-verify.sh --all first')
        return 1
    if symbol not in named:
        print(f'ERROR no exact function of the last build names {symbol} at {address}'
              + (f' (they name {", ".join(sorted(named))})' if named else '')
              + ': make the callers use the declaration first, rebuild, then replace')
        return 1
    new = list(row)
    new[4], new[5] = symbol, 'add'
    old_d = decode_symbol(row[4]) if row[4] else None
    if d and d[1] and (old_d is None or d[1] != old_d[1]) \
            and row[3] in ('', old_d[1] if old_d else '') and not has_placeholder(d[1]):
        new = reclassed(new, d[1])
    lines[idx] = '\t'.join(new)
    write_atomic(table, '\n'.join(lines))
    cls = f', class {row[3] or "(none)"} -> {new[3]}' if new[3] != row[3] else ''
    print(f'{address}: {row[4]} ({row[5]}) -> {symbol} (add){cls} ({reason})')
    return 0


# A body larger than this is not taken as shared by several names without a person's word that
# the bodies were compared (`fold --confirm-identical`).
FOLD_SIZE_UNCONFIRMED = 16


def function_size(functions_csv, address):
    """The size functions.csv gives the function at `address` (text), or None."""
    with open(functions_csv, newline='') as f:
        for r in csv.DictReader(f):
            if f'0x{int(r["address"], 16):08x}' == address:
                return int(r.get('size') or 0)
    return None


def cmd_fold(a):
    """Record a second real symbol for a body the original shares under several names: a
    `folded` row after the address's primary row. The reason is printed, not stored."""
    table = a.table or default_table()
    from harness.lib import paths
    build = a.build or paths.BUILD
    src_root = a.src_root or paths.SRC_ROOT
    functions = a.functions or paths.FUNCTIONS_CSV
    try:
        address = address_text(a.address)
    except ValueError as e:
        print(f'ERROR {e}')
        return 1
    symbol, reason = a.symbol, a.reason.strip()
    if not reason or '\t' in reason or '\n' in reason:
        print('ERROR --reason must be a one-line note that says how the bodies are known to be one')
        return 1
    if not plausible_symbol(symbol) or symbol.startswith(PER_UNIT_PREFIXES + ('__imp_', '_imp_')):
        print(f'ERROR {symbol!r} is not a plausible MSVC symbol for a function')
        return 1
    ok, why = callee_verdict(symbol, int(address, 16))
    d = decode_symbol(symbol)
    if ok and d:
        from harness.lib import twoclasses
        scope = split_qualified(d[0])[0]
        if scope and not twoclasses.is_real(scope, twoclasses.known_names()):
            ok, why = False, 'stand-in-class'
    if not ok:
        print(f'ERROR {symbol} is not accepted for {address} ({why}): a folded row names a real '
              'class or none')
        return 1
    with open(table, encoding='utf-8', newline='') as f:
        lines = f.read().split('\n')
    primary, held = None, []
    for line in lines[1:]:
        cells = line.split('\t')
        if len(cells) != len(COLUMNS):
            continue
        if cells[0] == address and cells[1] != 'folded':
            primary = cells
        if cells[4] == symbol:
            held.append(f'{cells[0]} {cells[1]}')
    if primary is None:
        print(f'ERROR {address} has no row in {shown(table)}')
        return 1
    if held:
        print(f'ERROR symbol {symbol} is already in the table ({", ".join(held)})')
        return 1
    if not primary[4] or not callee_verdict(primary[4], int(address, 16))[0]:
        print(f'ERROR {address} has {"no symbol" if not primary[4] else "the placeholder symbol " + primary[4]}: '
              'a body is folded under a real primary symbol only (replace or claim it first)')
        return 1
    size = function_size(functions, address)
    print(f'{address}: {size if size is not None else "unknown"} bytes in {shown(functions)}')
    if (size is None or size > FOLD_SIZE_UNCONFIRMED) and not a.confirm_identical:
        print(f'ERROR {address} is over {FOLD_SIZE_UNCONFIRMED} bytes: compare the bodies the '
              'names stand for, then pass --confirm-identical')
        return 1
    from harness.lib import symtab
    if not symtab.build_is_current(build, src_root, symtab.BREAKS_IDENTITY_FILE):
        print('ERROR the relocation records in the build folder are not of the current source '
              'tree: run harness/build-and-verify.sh --all first, so they say what the tree names')
        return 1
    named = build_names(build, address)
    if not named or symbol not in named:
        print(f'ERROR no exact function of the last build names {symbol} at {address}'
              + (f' (they name {", ".join(sorted(named))})' if named else '')
              + ': a folded row records a name exact callers use')
        return 1
    cls = d[1] if d else ''
    row = [address, 'folded', 'fn_' + address[2:], cls, symbol, 'add', '', 'none']
    rows = read_rows(table) + [dict(zip(COLUMNS, row))]
    write_atomic(table, format_rows(rows))
    print(f'{address}: folded {symbol} under {primary[4]} ({reason})')
    return 0


def read_result_symbols(path):
    """{address: symbol} of the claims a `build-and-verify.sh <function> --json` output rebuilt
    (every function of the units it built), as harness/lib/verify.symbol_table_rows names them;
    None when the file holds no such output."""
    from harness.lib import verify
    try:
        with open(path, encoding='utf-8', errors='replace') as f:
            text = f.read()
        results = json.loads(text[text.index('{'):])['results']
    except (OSError, ValueError, KeyError):
        return None
    return {a: sym for a, sym, _ in verify.symbol_table_rows(results)}


# `claim` exit codes beyond 0 and 1 (harness/landing.sh tells its failures apart by them).
EXIT_REFUSED = 3
EXIT_STALE = 4
STALE_BUILD = ('ERROR the last build was not made from the current source tree: its symbols are not '
               'claimed (run harness/build-and-verify.sh --all first)')


def cmd_claim(a):
    table = a.table or default_table()
    build, src_root = a.build, a.src_root
    if not (build and src_root):
        from harness.lib import paths
        build = build or paths.BUILD
        src_root = src_root or paths.SRC_ROOT
    if a.results:
        built = read_result_symbols(a.results)
        if built is None:
            print(f'ERROR {a.results} holds no build-and-verify --json output')
            return 1
        a.address = a.address or sorted(built)
        if not a.address:
            print('0 rows changed')
            return 0
    else:
        built = read_build_symbols(build)
        if built is not None:
            from harness.lib import symtab
            if not symtab.build_is_current(build, src_root):
                print(STALE_BUILD)
                return EXIT_STALE
    if built is None:
        print(f'ERROR no symbols.tsv in {build}: run harness/build-and-verify.sh --all first')
        return 1
    only = None
    if a.address:
        try:
            only = {address_text(x) for x in a.address}
        except ValueError as e:
            print(f'ERROR {e}')
            return 1
        missing = sorted(only - set(built))
        if missing:
            print(f'ERROR the build has no symbol for {", ".join(missing)}')
            return 1
    with open(table, encoding='utf-8', newline='') as f:
        lines = f.read().split('\n')
    new, messages, refusals = claim_lines(lines, built, current_claims(src_root), only,
                                          a.replace_evidence)
    for m in messages + refusals:
        print(m)
    if new != lines:
        write_atomic(table, '\n'.join(new))
    print(f'{len(messages)} rows changed' + (f', {len(refusals)} refused' if refusals else ''))
    return EXIT_REFUSED if refusals else 0


def cmd_show(a):
    table = a.table or default_table()
    rows = read_rows(table)
    status = 0
    print('\t'.join(COLUMNS))
    for text in a.address:
        try:
            address = address_text(text)
        except ValueError as e:
            print(f'ERROR {e}', file=sys.stderr)
            status = 1
            continue
        hits = [r for r in rows if r['address'] == address]
        if not hits:
            print(f'ERROR {address} has no row', file=sys.stderr)
            status = 1
        for r in hits:
            print('\t'.join(r[c] for c in COLUMNS))
    return status


def main(argv=None):
    p = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    p.add_argument('--table', help='the table (default analysis/symbols/STARFLEETOP.tsv)')
    sub = p.add_subparsers(dest='cmd', required=True)
    c = sub.add_parser('check', help='check the table')
    c.add_argument('--functions', help='functions.csv (default ghidra/exports/functions.csv)')
    c.add_argument('--build', help='the harness build folder whose symbols.tsv is compared')
    c.add_argument('--src-root', help='the source tree whose claims count (default op/)')
    c.set_defaults(fn=cmd_check)
    s = sub.add_parser('add', help="fill a row's symbol (and declaration) when it has none")
    s.add_argument('address')
    s.add_argument('symbol')
    s.add_argument('--declaration')
    s.add_argument('--callee', action='store_true',
                   help="the symbol is one a caller's relocation names: also accept the "
                   "function's own fn_<address> name, as the seed does for callers")
    s.set_defaults(fn=cmd_add)
    c = sub.add_parser('claim', help="make claimed rows carry the build's symbols")
    c.add_argument('address', nargs='*', help='default: every current claim')
    c.add_argument('--build')
    c.add_argument('--src-root')
    c.add_argument('--results', help='take the symbols from this build-and-verify --json output '
                   '(a single-function run), for the claims it rebuilt, instead of the build')
    c.add_argument('--replace-evidence', action='store_true',
                   help='also replace a symbol whose symbol_evidence is mangled or add')
    c.set_defaults(fn=cmd_claim)
    r = sub.add_parser('reclass', help="correct a row's class (and the class in its name)")
    r.add_argument('address')
    r.add_argument('new_class')
    r.add_argument('--evidence', required=True,
                   help='how the class is known (printed; the table has no column for it)')
    r.add_argument('--force', action='store_true',
                   help='also change a claimed row, or rename a row that has a symbol')
    r.set_defaults(fn=cmd_reclass)
    r = sub.add_parser('replace', help="correct an add or callers symbol with one the tree's "
                       'last --all build names at the address')
    r.add_argument('address')
    r.add_argument('symbol')
    r.add_argument('--reason', required=True,
                   help='why the held symbol is wrong (printed; the table has no column for it)')
    r.add_argument('--build')
    r.add_argument('--src-root')
    r.set_defaults(fn=cmd_replace)
    r = sub.add_parser('fold', help='record a second real symbol of a body the original shares '
                       'under several names (a folded row)')
    r.add_argument('address')
    r.add_argument('symbol')
    r.add_argument('--reason', required=True,
                   help='how the bodies are known to be one (printed; no column holds it)')
    r.add_argument('--confirm-identical', action='store_true',
                   help=f'the bodies were compared: required over {FOLD_SIZE_UNCONFIRMED} bytes')
    r.add_argument('--build')
    r.add_argument('--src-root')
    r.add_argument('--functions', help='functions.csv (default ghidra/exports/functions.csv)')
    r.set_defaults(fn=cmd_fold)
    h = sub.add_parser('show', help='print rows')
    h.add_argument('address', nargs='+')
    h.set_defaults(fn=cmd_show)
    a = p.parse_args(argv)
    return a.fn(a)


if __name__ == '__main__':
    sys.exit(main())
