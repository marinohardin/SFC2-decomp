"""The original functions (ghidra/exports/functions.csv) and the name -> address evidence used to
check relocation targets."""
import bisect
import csv
import os

# Tiers of the SDK matcher that are good enough to be labels (analysis/README.md, P0-7).
LABEL_TIERS = {'exact', 'exact+ctx', 'masked', 'masked+ctx', 'ref'}
LABEL_MIN_SCORE = 0.85


def add_folded(index, folded):
    """FunctionIndex.add_folded for any index object (a test's stand-in index too); nothing is
    touched when `folded` is empty."""
    n = 0
    for a, names in (folded or {}).items():
        if not hasattr(index, 'folded'):
            index.folded = {}
        have = index.folded.setdefault(a, set())
        n += len(set(names) - have)
        have.update(names)
    return n


def add_proven(index, symbol, address, proof):
    """Record a second name of a shared body whose written proof the harness checked
    (harness/lib/secondnames.py): `index.proven` {symbol: {address: proof}}, consulted by
    target._check to accept a relocation, and a folded name of the address, so classify_break
    classes the call `folded`. It never adds to `known` or `names_at`: it refuses nothing."""
    if not hasattr(index, 'proven'):
        index.proven = {}
    index.proven.setdefault(symbol, {})[address] = proof
    add_folded(index, {address: {symbol}})


class Function:
    __slots__ = ('address', 'size', 'name', 'mangled', 'demangled', 'name_source',
                 'translation_unit', 'is_library', 'library', 'kind', 'tags')

    def __init__(self, row):
        self.address = int(row['address'], 16)
        self.size = int(row['size'] or 0)
        self.name = row['name']
        self.mangled = row.get('mangled') or ''
        self.demangled = row.get('demangled') or ''
        self.name_source = row.get('name_source') or ''
        self.translation_unit = row.get('translation_unit') or ''
        self.is_library = (row.get('is_library') or '0').strip() == '1'
        self.library = row.get('library') or ''
        self.kind = row.get('kind') or 'function'
        self.tags = tuple(t for t in (row.get('tags') or '').split(';') if t)

    @property
    def id(self):
        return f'0x{self.address:08x}'

    @property
    def has_name(self):
        """Named from evidence, not a placeholder (Ghidra's FUN_, or an analyzer's guess)."""
        return not (self.name.startswith(('FUN_', 'fn_', 'thunk_FUN_', 'LAB_'))
                    or '::vfunction' in self.name or self.name_source in ('default', ''))

    @property
    def has_prototype(self):
        return '(' in self.demangled and 'undefined' not in self.demangled


def load_funclet_parents(path):
    """{funclet address: parent function address} from eh_funclet_parents.tsv, which
    scripts/progress.py --build-funclet-map writes from the original's own EH tables."""
    out = {}
    with open(path) as f:
        for line in f:
            parts = line.split()
            if len(parts) < 2 or parts[0].startswith('#') or parts[0] == 'funclet':
                continue
            out[int(parts[0], 16)] = int(parts[1], 16)
    return out


class FunctionIndex:
    def __init__(self, functions_csv, symbol_tsvs=(), funclet_parents=None):
        """`funclet_parents`: the path of the funclet-to-parent table, for callers that compare
        bytes (`extent`); without it no row counts as a function's own funclet."""
        with open(functions_csv, newline='') as f:
            self.functions = [Function(r) for r in csv.DictReader(f)]
        self.by_address = {fn.address: fn for fn in self.functions}
        self.starts = sorted(self.by_address)
        self.funclet_parents = load_funclet_parents(funclet_parents) if funclet_parents else {}
        # symbol name -> set of addresses; fs:[0], the SEH chain head, is absolute zero
        self.known = {'__except_list': {0}}
        for fn in self.functions:
            if fn.mangled:
                self.known.setdefault(fn.mangled, set()).add(fn.address)
        for path in symbol_tsvs:
            if os.path.exists(path):
                self._load_tsv(path)
        self.names_at = {}   # address -> set of symbol names
        for name, addrs in self.known.items():
            for a in addrs:
                self.names_at.setdefault(a, set()).add(name)
        self.claimed = {}    # symbol name -> addresses a source claim gives it (add_claims)
        self.folded = {}     # address -> the symbol table's names of a folded body (add_folded)
        self.proven = {}     # symbol name -> {address: proof} of a shared body (add_proven)

    def add_claims(self, addresses, table):
        """Let an address claimed in the source tree count as the address of the symbol its
        symbol-table row carries. `addresses` are the ints a `// FUNCTION:` annotation claims;
        `table` is symtab.load_table's {address: (symbol, evidence)}. It is a separate record
        (`claimed`), consulted by target._check only to accept a relocation: it never adds to
        `known` or `names_at`, so it can refuse nothing that passed before. A claim is not
        credited when its row is not a `claim` row (`mangled`, `add` and `callers` rows are
        evidence of their own or provisional), or when the evidence already names the address
        with another mangled name (the claim contradicts it). Only a symbol known at other
        addresses is credited (one known nowhere needs none: target._check does not mismatch
        it), and not at an address where it is already known. Returns how many were credited."""
        n = 0
        for a in addresses:
            row = table.get(f'0x{a:08x}')
            if not row or row[1] != 'claim' or not row[0].startswith('?'):
                continue
            sym = row[0]
            if any(x.startswith('?') and x != sym for x in self.names_at.get(a, ())):
                continue
            if self.known.get(sym) and a not in self.known[sym]:
                self.claimed.setdefault(sym, set()).add(a)
                n += 1
        return n

    def add_folded(self, folded):
        """Record the symbol table's folded rows: `folded` is symtab.load_folded's {address:
        symbols}, one body the original shares under several names. It is a separate record
        (`folded`), consulted by verify.classify_break only, which classes a relocation naming
        one of an address's names `folded`. Like add_claims it never adds to `known` or
        `names_at`: those make target._check mismatch any other name at the address, and would
        turn a caller's stand-in name there into a scored mismatch and a `wrong-function` break.
        Returns how many names were added."""
        return add_folded(self, folded)

    def _load_tsv(self, path):
        with open(path, newline='') as f:
            for row in csv.DictReader(f, delimiter='\t'):
                name = row.get('mangled_name') or row.get('name') or ''
                tier = row.get('tier', '')
                try:
                    score = float(row.get('score') or 0)
                except ValueError:
                    continue
                if tier == 'import' or (tier in LABEL_TIERS | {'data'} and score >= LABEL_MIN_SCORE):
                    if name and not name.startswith('.'):
                        self.known.setdefault(name, set()).add(int(row['address'], 16))

    def next_start(self, address):
        """The first function start after `address`, or None."""
        i = bisect.bisect_right(self.starts, address)
        return self.starts[i] if i < len(self.starts) else None

    def extent(self, address):
        """(end of the function's own funclets, first start after them), each None when there is
        none. VC6 emits a `catch` handler inside its function, but functions.csv gives it a row of
        its own (`Catch@...`), and the code after it (the return path) no row at all. The rows
        right after the function whose parent it is are therefore its own bytes, and the function
        ends before the first row that is not one of them."""
        end, nxt = None, self.next_start(address)
        while nxt is not None and self.by_address[nxt].kind == 'eh-funclet' \
                and self.funclet_parents.get(nxt) == address:
            end = nxt + self.by_address[nxt].size
            nxt = self.next_start(nxt)
        return end, nxt

    def resolve(self, ident):
        """A function by id: 0x006fc690, 006fc690, fn_006fc690, FUN_006fc690, a name or a
        mangled name. Raises KeyError with a reason."""
        s = ident.strip()
        low = s.lower()
        for prefix in ('fn_', 'fun_', '0x'):
            if low.startswith(prefix):
                low = low[len(prefix):]
        try:
            addr = int(low, 16)
        except ValueError:
            addr = None
        if addr is not None and addr in self.by_address:
            return self.by_address[addr]
        hits = [fn for fn in self.functions if s in (fn.name, fn.mangled)]
        if len(hits) == 1:
            return hits[0]
        if len(hits) > 1:
            raise KeyError(f'{ident} names {len(hits)} functions; use the address')
        raise KeyError(f'no function {ident} in functions.csv')
