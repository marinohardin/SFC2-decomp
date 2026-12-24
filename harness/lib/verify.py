"""The build-and-verify oracle. Entry points: harness/build-and-verify.sh (read-only) and
harness/update-matched-set.sh (the only writer of matched_set.json).

    verify.py <function-id> [--json] [--behavioural] [--base <file or git ref>]
    verify.py --all [--base <file or git ref>] [--reuse [--rescore FILE]]
    verify.py --record <function-id>
    verify.py --land --base <git ref>      (harness/landing.sh)

Output is a few lines, each starting with OK, ERROR, WARN or INFO, and a RESULT line. Exit
status: 0 nothing regressed; 1 a function scored below matched_set.json (or lost its source);
2 the claimed function could not be built or scored, or the inputs could not be trusted.

--base compares against another copy of the matched set as well, by original address: a file,
or a git ref whose analysis/results/matched_set.json is read with `git show` (for example
origin/develop). Every entry of the base must still be in matched_set.json at the same score or
higher, and every function is held to the higher of the two. This is how a pull request is
stopped from lowering or deleting an entry along with the source that earned it.
"""
import argparse
import csv
import hashlib
import io
import json
import os
import struct
import subprocess
import threading
import sys
import time

from . import (cache, clean, coff, deleting, funcs, matched, objclash, paths, secondnames,
               source, symtab, target, twoclasses)

EXIT_OK, EXIT_REGRESSION, EXIT_FAILED = 0, 1, 2
DIFF_ROWS = 12
# Relocations of exact functions that name another symbol than the claim at their target, known
# on develop when the check came in; only breaks not listed here fail (report_claim_symbols).
RELOC_BASELINE = paths.env_path('HARNESS_RELOC_BASELINE', os.path.join(
    paths.REPO, 'analysis', 'results', 'reloc_baseline.tsv'))
OBJECT_BASELINE = paths.env_path('HARNESS_OBJECT_BASELINE', os.path.join(
    paths.REPO, 'analysis', 'results', 'object_baseline.tsv'))
# Copies of exact claims, in other objects, that differ from the original, known when the check
# came in (report_exe_copies); a copy not listed here fails an --all run.
EXE_COPY_BASELINE = paths.env_path('HARNESS_EXE_COPY_BASELINE', os.path.join(
    paths.REPO, 'analysis', 'results', 'exe_copy_baseline.tsv'))
EXE_COPIES_FILE = 'exe_copies.tsv'
RELOC_BASELINE_FIELDS = ('function', 'offset', 'symbol', 'target', 'claimed')
# A relocation that names another symbol than the claim at its target is of one class
# (classify_break): the first three fail the run, the last two are listed only.
CLASS_ERRORS = ('other-object', 'other-address', 'wrong-function')
CLASS_WARNS = ('own-object', 'folded', 'stand-in')


class Untrusted(Exception):
    """An input the verdict depends on could not be checked; nothing is scored."""


class Report:
    def __init__(self):
        self.lines, self.results, self.regressions, self.failed = [], [], [], False
        self.claim_breaks = []
        self.standins = []
        self.table_breaks = []   # report_table_breaks
        self.claimed_credits = []   # claimed_credits
        self.proven_credits = []    # proven_credits
        self.exe_copies = None   # report_exe_copies: (unit, symbol) of every copy unlike the original
        self.objects = {}      # unit (as in a result's `unit`) -> its object file, for step 8
        self.reused = 0        # units whose scores a --reuse run took from the unit-results cache

    def add(self, tag, text):
        self.lines.append(f'{tag:<5} {text}')


def check_exe(rep):
    """The original exe, after checking it against retail_hashes.sha256. A missing hash line or
    a different exe stops the run, also when HARNESS_EXE points somewhere else; only
    HARNESS_EXE_UNVERIFIED=1 lets a different exe through, with a WARN line on every run."""
    want = None
    with open(paths.HASHES) as f:
        for line in f:
            h, p = line.rstrip('\n').split('  ', 1)
            if p == paths.EXE_REL:
                want = h
    if want is None:
        raise Untrusted(f'no hash for {paths.EXE_REL} in {_shown(paths.HASHES)}')
    raw = open(paths.EXE, 'rb').read()
    got = hashlib.sha256(raw).hexdigest()
    if got != want:
        if os.environ.get('HARNESS_EXE_UNVERIFIED') != '1':
            raise Untrusted(f'{paths.EXE} has sha256 {got}, not the original exe\'s {want}')
        rep.add('WARN', f'HARNESS_EXE_UNVERIFIED=1: scoring against {paths.EXE}, which is NOT '
                'the original exe; these scores mean nothing for the matched set')
    img = coff.PeImage(raw)
    img.sha256 = got        # the score cache keys a score to the exe it was scored against
    return img


def load_base(spec):
    """The matched set to hold this run to as well: a file, or analysis/results/matched_set.json
    at a git ref. A ref without the file gives an empty set."""
    if os.path.isfile(spec):
        return matched.load(spec), _shown(spec)
    # develop's committed copy, whatever file this run is scored against (a lane's own set lives
    # outside the repository).
    rel = 'analysis/results/matched_set.json'
    git = ['git', '-C', paths.REPO]
    if subprocess.run(git + ['rev-parse', '--verify', '--quiet', f'{spec}^{{commit}}'],
                      capture_output=True).returncode != 0:
        raise Untrusted(f'--base {spec}: neither a file nor a git commit')
    p = subprocess.run(git + ['show', f'{spec}:{rel}'], capture_output=True, text=True)
    if p.returncode != 0:
        return matched.empty(), f'{spec} (no {rel} there)'
    try:
        return matched.parse(p.stdout, f'{spec}:{rel}'), f'{spec}:{rel}'
    except ValueError as e:
        raise Untrusted(str(e)) from None


def function_sizes(index):
    """Matched-set key -> size for every function in a FunctionIndex."""
    return {matched.key(a): f.size for a, f in index.by_address.items()}


def joined_keys(index):
    """Matched-set keys of the functions ghidra/scripts/join_eh_prologs.py joined."""
    return {matched.key(a) for a, f in index.by_address.items()
            if 'eh-prolog-joined' in getattr(f, 'tags', ())}


def load_base_sizes(spec):
    """The sizes in functions.csv at the git ref spec (matched-set key -> size), or None when spec
    is a file or the ref has no functions.csv: then no entry is released as reshaped."""
    if os.path.isfile(spec):
        return None
    rel = os.path.relpath(paths.FUNCTIONS_CSV, paths.REPO)
    if rel.startswith('..'):
        return None
    p = subprocess.run(['git', '-C', paths.REPO, 'show', f'{spec}:{rel}'], capture_output=True,
                       text=True)
    if p.returncode != 0:
        return None
    rows = csv.DictReader(io.StringIO(p.stdout))
    return {matched.key(int(r['address'], 16)): int(r['size'] or 0) for r in rows}


# Units built at once. Each build is a single-threaded compiler in a container capped at one CPU
# (toolchain/bin/msvc-run), then one objdiff per function, so this is about the cores a run uses.
DEFAULT_JOBS = 4


def default_jobs():
    """HARNESS_JOBS if set to a positive number, else DEFAULT_JOBS."""
    try:
        n = int(os.environ.get('HARNESS_JOBS', ''))
    except ValueError:
        return DEFAULT_JOBS
    return n if n > 0 else DEFAULT_JOBS


OBJDIFF_TIMEOUT = 300   # seconds; objdiff has been seen to spin for hours on some objects
OBJDIFF_UNFINISHED = 'objdiff did not finish'   # the start of objdiff()'s message for a timeout


def objdiff(target_obj, base_obj, symbol, out_dir, timeout=OBJDIFF_TIMEOUT):
    out = os.path.join(out_dir, 'objdiff.json')
    try:
        p = subprocess.run([paths.OBJDIFF, 'diff', '-1', target_obj, '-2', base_obj, '-o', out,
                            '--format', 'json', symbol], capture_output=True, text=True,
                           timeout=timeout)
    except subprocess.TimeoutExpired:
        return None, None, f'{OBJDIFF_UNFINISHED} in {timeout} s'
    if p.returncode != 0 or not os.path.exists(out):
        return None, None, p.stderr.strip()[-500:]
    with open(out) as f:
        d = json.load(f)
    # Nothing reads the report again: the score, the diff rows and diff.txt are made from it
    # here, and it is about 1 MB a function.
    os.remove(out)
    left = next((s for s in d['left']['symbols'] if s['name'] == symbol), None)
    if left is None:
        return None, None, 'symbol missing from objdiff output'
    right = None
    if left.get('target_symbol') is not None:
        right = d['right']['symbols'][int(left['target_symbol'])]
    return left, right, ''


def _fmt(row):
    ins = (row or {}).get('instruction')
    if not ins:
        return '', ''
    return f"+0x{int(ins.get('address', 0)):x}", ins.get('formatted', '')


def diff_rows(left, right, limit=DIFF_ROWS):
    """Side-by-side rows of differing instructions: (offset, original, rebuilt, kind)."""
    rows = []
    li, ri = left.get('instructions', []), (right or {}).get('instructions', [])
    for i in range(max(len(li), len(ri))):
        lr = li[i] if i < len(li) else {}
        rr = ri[i] if i < len(ri) else {}
        kind = lr.get('diff_kind') or rr.get('diff_kind')
        if kind and kind != 'DIFF_NONE':
            off, a = _fmt(lr)
            off2, b = _fmt(rr)
            rows.append((off or off2, a, b, kind.replace('DIFF_', '').lower()))
    return rows[:limit], len(rows)


def write_side_by_side(left, right, path):
    li, ri = left.get('instructions', []), (right or {}).get('instructions', [])
    with open(path, 'w') as f:
        f.write(f"{'original (exe)':<52}| rebuilt\n")
        for i in range(max(len(li), len(ri))):
            lr = li[i] if i < len(li) else {}
            rr = ri[i] if i < len(ri) else {}
            o, a = _fmt(lr)
            _, b = _fmt(rr)
            kind = lr.get('diff_kind') or rr.get('diff_kind') or ''
            mark = ' ' if kind in ('', 'DIFF_NONE') else '*'
            f.write(f'{mark}{o:>7} {a:<43}| {b}\n')


# A score cache entry leaves these to the function being scored (cache.py).
CACHE_OWN_FIELDS = ('address', 'name', 'unit', 'side_by_side', 'found_by', 'line_note')


def claim_symbol(fn, unit, obj, listing, table_symbol=None, symbol_hint=None, recorded=None):
    """(symbol, how) of the function an annotation claims in a compiled unit. `how` is 'hint',
    'annotation' (the symbol form, `unit['symbol']`), 'symbol' or 'line'. The symbol table's
    `claim` symbol (`table_symbol`) is used when the unit's object defines it: every compiled
    function has its own symbol, so no line record is read and moved lines, several functions on
    one line or an inline function opening on a bare `{` cannot attach the claim to a neighbour. A new claim, a row without a claim symbol, or a symbol the
    unit no longer produces (the function was renamed or re-signed) is found by its line
    (source.symbol_for_claim)."""
    if symbol_hint:
        return symbol_hint, 'hint'
    if unit.get('symbol'):
        # The symbol form (harness/SRC_LAYOUT.md): a compiler-generated function, named by the
        # annotation, that the object must define and the listing must show without lines.
        sym = unit['symbol']
        defined = obj.by_name.get(sym)
        if defined is None or defined.section <= 0:
            raise source.SourceError(f'the annotation names {sym}, which the unit\'s object does '
                                     'not define')
        # Called for its checks (the annotation stands alone, the listing shows the function
        # without lines; source.generated_symbol raises otherwise). For the symbol form it
        # returns the annotation's own symbol, so it equals `sym`.
        found = source.symbol_for_claim(
            listing, unit.get('file', unit['path']), unit['line'], unit['other_lines'],
            recorded=recorded, mangled=fn.mangled, name=fn.name, unit=unit['path'])
        if found != sym:
            raise source.SourceError(f'the annotation names {sym}, but its line claims '
                                     f'{found or "no function"}')
        return sym, 'annotation'
    if table_symbol:
        defined = obj.by_name.get(table_symbol)
        if defined is not None and defined.section > 0:
            return table_symbol, 'symbol'
    sym = source.symbol_for_claim(
        listing, unit.get('file', unit['path']), unit['line'], unit['other_lines'],
        recorded=recorded, mangled=fn.mangled, name=fn.name, unit=unit['path'])
    return sym, 'line'


def line_disagreement(fn, unit, listing, symbol, recorded=None):
    """The function the annotation's line points at when it is another than `symbol` (a claim
    found by the table's symbol), else None: the annotation was moved off the function whose
    symbol the table has. The line rule's answer comes from the listing already parsed for the
    unit; an ambiguous or missing answer says nothing."""
    try:
        line = source.symbol_for_claim(
            listing, unit.get('file', unit['path']), unit['line'], unit['other_lines'],
            recorded=recorded, mangled=fn.mangled, name=fn.name, unit=unit['path'])
    except source.SourceError:
        return None
    return line if isinstance(line, str) and line != symbol else None


_unit_objects = {}
_unit_lock = threading.Lock()


def unit_object(path):
    """(parsed object, bytes for objdiff or None) of a compiled unit, read once per object file:
    the bytes are None unless the object holds a relocation objdiff cannot load (SECREL), else
    the object with those records rewritten (coff.rewrite_reloc_types)."""
    st = os.stat(path)
    key = (path, st.st_size, st.st_mtime_ns)
    with _unit_lock:
        hit = _unit_objects.get(key)
    if hit is None:
        raw = open(path, 'rb').read()
        obj = coff.CoffObject(raw)
        fixed, n = coff.rewrite_reloc_types(raw)
        hit = (obj, fixed if n else None)
        with _unit_lock:
            _unit_objects[key] = hit
    return hit


def function_secrel(obj, symbol):
    """How many SECREL relocation records belong to the function `symbol` of `obj`."""
    sec, off, size = obj.function(symbol)
    return sum(1 for r_off, _, typ in sec.relocs
               if typ == coff.REL_SECREL and off <= r_off < off + size)


def claim_credits(index, names=None):
    """Text of the source claims that count as a symbol's address (funcs.add_claims,
    `index.claimed`), for the symbols in `names` (all when None): '' when there are none. The
    only thing score_function reads that other units decide: target._check accepts a
    relocation to a claimed address ('claimed address') or to a proven second name
    (`index.proven`, secondnames.py) and refuses it otherwise ('known at'),
    and a claim is credited from another unit's annotation and its symbol-table row. So it is
    part of the score key and of the unit-results key."""
    claimed = getattr(index, 'claimed', None) or {}
    picked = sorted((n, sorted(a)) for n, a in claimed.items()
                    if a and (names is None or n in names))
    proven = sorted((n, sorted(a)) for n, a in (getattr(index, 'proven', None) or {}).items()
                    if a and (names is None or n in names))
    if proven:
        return json.dumps({'claimed': picked, 'proven': proven})
    return json.dumps(picked) if picked else ''


def vftable_slots(exe, address, stop, code):
    """The function addresses in the vftable at `address`: its dwords up to `stop` (the next
    vftable the data symbols name, or None) or the first that is not in the section `code`, a
    (first, end) address range."""
    out = []
    while stop is None or address < stop:
        try:
            slot = struct.unpack('<I', exe.read(address, 4))[0]
        except coff.CoffError:
            break
        if not code[0] <= slot < code[1]:
            break
        out.append(slot)
        address += 4
    return out


def deleting_class_error(symbol, address, exe, vftables):
    """Why `symbol`, a deleting destructor an annotation names, is not shown to be the one at
    `address`, or None when it is (or is no deleting destructor). The bytes cannot tell: those of
    two classes differ only in the vftable stored, and a relocation to a vftable the index has no
    address for is `unverified`, so any class would score exact. The original's own vftable of the
    class (`vftables`, symtab.load_vftables) does: one of its slots holds the address."""
    named = deleting.of_symbol(symbol)
    if named is None:
        return None
    prefix = f'??_7{named[1]}@@6B'
    tables = sorted(vftables)
    own = [a for a in tables if vftables[a].startswith(prefix)]
    if not own:
        return (f'the annotation names {symbol}, but {_shown(paths.DATA_SYMBOLS)} has no vftable '
                'of that class to check it by')
    code = next(((exe.image_base + va, exe.image_base + va + vsize)
                 for _, va, vsize, _, _ in exe.sections
                 if va <= address - exe.image_base < va + vsize), (0, 0))
    for a in own:
        if address in vftable_slots(exe, a, next((t for t in tables if t > a), None), code):
            return None
    return (f'the annotation names {symbol}, but no slot of that class\'s vftable '
            f'(0x{own[0]:08x}) holds 0x{address:08x}: it is another class\'s')


def score_function(fn, unit, build, exe, index, symbol_hint=None, recorded=None,
                   table_symbol=None):
    """Score one annotated function against an already compiled unit; `recorded` is its
    matched-set entry, part of the evidence for what its annotation claims, `table_symbol` the
    symbol the committed table records for a claim (claim_symbol). Returns a result dict."""
    res = dict(address=f'0x{fn.address:08x}', name=fn.name, unit=unit['rel'], score=0.0,
               exact=False, symbol=None, size=fn.size, error=None)
    obj, fixed = unit_object(build['obj'])
    listing = open(build['listing'], encoding='latin1').read() if build['listing'] else ''
    try:
        sym, how = claim_symbol(fn, unit, obj, listing, table_symbol, symbol_hint, recorded)
    except source.SourceError as e:
        res['error'] = str(e)
        return res
    res['found_by'] = how
    if how == 'symbol':
        other = line_disagreement(fn, unit, listing, sym, recorded)
        if other:
            res['line_note'] = other
    if isinstance(sym, list):
        sym = fn.mangled if fn.mangled in sym else None
        if sym is None:
            res['error'] = 'the annotation is followed by several functions on one line'
            return res
    if sym is None and fn.mangled and fn.mangled in obj.by_name:
        sym = fn.mangled
    if sym is None or sym not in obj.by_name or obj.by_name[sym].section <= 0:
        res['error'] = ('no compiled function follows the annotation (a function that is never '
                        'emitted, e.g. an unused inline, cannot be scored)')
        return res
    if how == 'annotation':
        res['error'] = deleting_class_error(sym, fn.address, exe, symtab.load_vftables())
        if res['error']:
            return res
    res['symbol'] = sym
    fdir = os.path.join(build['out_dir'], res['address'])
    os.makedirs(fdir, exist_ok=True)
    # The score cache (harness/lib/cache.py): an unchanged object is not compared again.
    # The claims credited to the symbols this object names are part of the key: they decide
    # its relocations' statuses, and they change when another unit's claim or row does.
    skey = cache.score_key(build['obj'], sym, fn.address, fn.size, exe,
                           extra=claim_credits(index, obj.by_name))
    hit = cache.load_score(skey)
    if hit is not None:
        res.update({k: v for k, v in hit['result'].items() if k not in CACHE_OWN_FIELDS})
        res['diff_rows'] = [tuple(r) for r in res.get('diff_rows') or []]
        res['side_by_side'] = os.path.join(fdir, 'diff.txt')
        with open(res['side_by_side'], 'w') as f:
            f.write(hit['side_by_side'])
        with open(os.path.join(fdir, 'result.json'), 'w') as f:
            json.dump(res, f, indent=1)
        return res
    t = target.build(fn.address, fn.size, obj, sym, exe, index)
    tpath = os.path.join(fdir, 'target.obj')
    open(tpath, 'wb').write(t['object'])
    # objdiff cannot load a SECREL relocation: it is given copies of both objects in which those
    # records read as DIR32 (coff.rewrite_reloc_types); the strict check above still judges them.
    bpath = build['obj']
    if fixed is not None:
        bpath = os.path.join(fdir, 'base.obj')
        open(bpath, 'wb').write(fixed)
    left, right, err = objdiff(tpath, bpath, sym, fdir)
    if left is None:
        res['error'] = f'objdiff failed: {err}'
        # No score at all, which _report_function treats apart from a failed build or diff.
        res['not_scored'] = err.startswith(OBJDIFF_UNFINISHED)
        return res
    pct = float(left.get('match_percent') or 0.0)
    res.update(score=round(pct, 3), exact=bool(pct >= 100.0 and t['strict']),
               size=len(t['target']), rebuilt_size=len(t['base']),
               relocs=[r.as_dict() for r in t['relocs']], strict=t['strict'],
               first_diff=t['first_diff'], objdiff_rewrites=t['rewritten'] + function_secrel(obj, sym),
               side_by_side=os.path.join(fdir, 'diff.txt'))
    write_side_by_side(left, right, res['side_by_side'])
    res['diff_rows'], res['diff_count'] = diff_rows(left, right)
    if pct >= 100.0 and not t['strict']:
        res['error'] = 'objdiff reports 100% but the strict byte/relocation check does not'
    with open(os.path.join(fdir, 'result.json'), 'w') as f:
        json.dump(res, f, indent=1)
    with open(res['side_by_side']) as f:
        side = f.read()
    # What the comparison found, without what names the function here: a hit may come from
    # another unit or name with the same object, symbol, address and size.
    cache.store_score(skey, {'result': {k: v for k, v in json.loads(json.dumps(res)).items()
                                        if k not in CACHE_OWN_FIELDS},
                             'side_by_side': side})
    return res


def _shown(path):
    rel = os.path.relpath(path, paths.REPO)
    return path if rel.startswith('..') else rel


def _units_for(addresses, annotations, src_root, units_tsv=None):
    """Group addresses by the unit that compiles their claim (source.claim_unit: the
    annotation's own file, or for one in a header the unit op/UNITS.tsv assigns):
    ({unit path: [(address, Annotation)]}, [(address, number of annotations)] for an address
    claimed by none or several, [(address, error)] for a header claim with no unit)."""
    out, missing, unplaced = {}, [], []
    for a in addresses:
        anns = [x for x in annotations.get(a, []) if x.kind == 'FUNCTION']
        if len(anns) != 1:
            missing.append((a, len(anns)))
            continue
        try:
            unit = source.claim_unit(anns[0], src_root, units_tsv)
        except source.SourceError as e:
            unplaced.append((a, str(e)))
            continue
        out.setdefault(unit, []).append((a, anns[0]))
    return out, missing, unplaced


def source_unit_claims(annotations, src_root, units_tsv=None):
    """{unit: {int address}} of every FUNCTION claim in the source, scored in this run or not, by
    the unit that compiles it: --all scores only recorded functions, so a new claim has no result."""
    out = {}
    for a, anns in annotations.items():
        for ann in anns:
            if ann.kind != 'FUNCTION':
                continue
            try:
                unit = source.claim_unit(ann, src_root, units_tsv)
            except source.SourceError:
                continue        # a header claim no unit compiles: _units_for reports it
            out.setdefault(os.path.relpath(unit, src_root).replace(os.sep, '/'), set()).add(a)
    return out


def annotations_claimed(annotations):
    """The addresses a FUNCTION annotation claims, from source.scan_annotations."""
    return {a for a, anns in annotations.items() if any(x.kind == 'FUNCTION' for x in anns)}


def claimed_keys(cfg=None):
    """The matched-set keys of every address a FUNCTION annotation in op/ claims."""
    cfg = cfg or source.load_units()
    return {matched.key(a) for a, anns in source.scan_annotations(paths.SRC_ROOT, cfg['module']).items()
            if any(x.kind == 'FUNCTION' for x in anns)}



def _in_threads(fn, items, jobs):
    """fn applied to every item, at most `jobs` at once, results in the items' order. An exception
    in any call is raised once all calls have ended. Plain threads, not concurrent.futures, whose
    `import queue` can pick up harness/queue.py when harness/ is on sys.path."""
    items = list(items)
    # A run interrupted earlier in this process may have left compiles stopped (a worker of it
    # outlived the wait); this run starts them again.
    source.allow_compiles()
    results = [None] * len(items)
    errors = [None] * len(items)
    pending = iter(range(len(items)))
    lock = threading.Lock()
    stop = threading.Event()

    def worker():
        while not stop.is_set():
            with lock:
                i = next(pending, None)
            if i is None:
                return
            try:
                results[i] = fn(items[i])
            except BaseException as e:  # re-raised below, in the caller's thread
                errors[i] = e

    threads = [threading.Thread(target=worker, daemon=True)
               for _ in range(max(1, min(jobs, len(items))))]
    for t in threads:
        t.start()
    try:
        for t in threads:
            t.join()
    except BaseException:
        # Ctrl-C reaches only this thread; the compiles run in their own process groups.
        stop.set()
        source.stop_all()
        # Wait for the workers (their compiles are stopped, and none starts another) before
        # compiles are allowed again; polled, since join is where the interrupt arrives.
        deadline = time.time() + 60
        while any(t.is_alive() for t in threads) and time.time() < deadline:
            time.sleep(0.05)
        if not any(t.is_alive() for t in threads):
            source.allow_compiles()
        raise
    for e in errors:
        if e is not None:
            raise e
    return results


def unit_signature(items, table, data, index=None):
    """What scoring a unit's functions reads besides its object and the inputs cache.unit_key
    names: each function's address, annotation (file, line, named symbol), claim row in the
    symbol table and matched-set entry, and every claim credited to a symbol (claim_credits),
    the one input other units decide. Text, for the unit-results key."""
    rows = []
    for a, ann in sorted(items, key=lambda x: x[0]):
        row = table.get(f'0x{a:08x}')
        rows.append([f'0x{a:08x}', ann.path, ann.line, getattr(ann, 'symbol', None),
                     row[0] if row and row[1] == 'claim' else None,
                     data['functions'].get(matched.key(a))])
    return json.dumps({'functions': rows, 'credits': claim_credits(index)}, sort_keys=True)


def keepable(results, released=None):
    """True when a unit's results may be kept for --reuse: none has an error, except an address
    on the released list that objdiff could not finish (it never does; analysis/results/
    released.tsv says so), whose result is the same on every run. Any other error may be passing
    (a full disk, a slow machine), so that unit is scored again next time."""
    return all(not r.get('error') or (r.get('not_scored') and 'relocs' not in r
                                      and matched.key(int(r['address'], 16)) in (released or {}))
               for r in results)


def run(ids, check_all=False, behavioural=False, record=False, now=None, base=None,
        base_sizes=None, jobs=None, land=False, reuse=False, rescore=None):
    """base: (matched set, label) to hold the run to as well, from load_base; base_sizes: the
    base's functions.csv sizes, from load_base_sizes, or None to release nothing for them.
    jobs: how many units build at once (default HARNESS_JOBS, else DEFAULT_JOBS).
    reuse (with check_all only): a unit whose unit-results key (cache.unit_key) is unchanged
    since an earlier --all takes that run's results instead of being scored again; it is still
    compiled when its build key changed, and every tree-wide check below runs on all results.
    With base too: the unit-results key holds each function's matched-set entry as merged with
    the base, so a result is reused only for the same bar, and every reused result is held to it
    again. rescore (with reuse): units, relative to the source root, that are scored again
    whatever the cache holds."""
    reuse = bool(reuse and check_all and cache.enabled())
    jobs = jobs or default_jobs()
    rep = Report()
    index = funcs.FunctionIndex(paths.FUNCTIONS_CSV, paths.SYMBOL_TSVS, paths.FUNCLET_PARENTS)
    cfg = source.load_units()
    data = matched.load(paths.MATCHED_SET)
    released_list = matched.load_released(paths.RELEASED)
    if base is not None:
        base_data, label = base
        base_data, released = matched.release_listed(
            base_data, data, matched.boundary_listed(paths.BOUNDARIES), claimed_keys(cfg))
        for k in released:
            rep.add('INFO', f'{k} dropped from matched_set.json: on the boundary-error list and '
                    f'never exact in {label}')
        base_data, used, stale = matched.release_released(base_data, data, released_list)
        for k, date, reason in used:
            rep.add('INFO', f'{k} released from {label} ({date}): {reason}')
        for k in stale:
            rep.add('WARN', f'{k} is on analysis/results/released.tsv but is still exact: remove '
                    'the row')
        base_data, misscored = matched.release_misscored(base_data, data, claimed_keys(cfg))
        for k in misscored:
            rep.add('INFO', f'{k} dropped from matched_set.json: its entry in {label} was scored '
                    f'against the plain destructor, not the deleting destructor it names')
        if base_sizes is not None:
            base_data, reshaped = matched.release_reshaped(base_data, base_sizes, function_sizes(
                index), joined_keys(index))
            for k in reshaped:
                rep.add('INFO', f'{k} not held to {label}: the analysis joined its exception '
                        f'prolog and body (its size differs from the base\'s) and it was never exact there')
        for k, old in sorted(base_data['functions'].items()):
            new = data['functions'].get(k)
            if matched.worse(new, old):
                what = 'drops' if new is None else f'lowers to {new["score"]:.2f}%'
                rep.add('ERROR', f'{k} {old["name"]} REGRESSION: matched_set.json {what} the '
                        f'entry in {label} ({old["score"]:.2f}%{" exact" if old.get("exact") else ""})')
                rep.regressions.append(int(k, 16))
        rep.add('INFO', f'held to {label} as well ({len(base_data["functions"])} entries)')
        data = matched.merged(data, base_data)
    exe = None
    src_root = paths.SRC_ROOT
    annotations = source.scan_annotations(src_root, cfg['module'])

    claimed = []
    for i in ids:
        try:
            claimed.append(index.resolve(i))
        except KeyError as e:
            rep.add('ERROR', str(e.args[0]))
            rep.failed = True
    if rep.failed:
        return rep
    claimed_addrs = {fn.address for fn in claimed}

    # Units to build: those of the claimed functions, plus every unit holding a matched function
    # that shares a unit with them (or all matched functions with --all).
    recorded_addrs = {int(k, 16) for k in data['functions']}
    units_tsv = paths.UNITS_TSV
    by_unit, missing, unplaced = _units_for(claimed_addrs, annotations, src_root, units_tsv)
    for a, err in unplaced:
        rep.add('ERROR', f'0x{a:08x} {index.by_address[a].name}: {err}')
        rep.failed = True
    for a, n in missing:
        fn = index.by_address[a]
        if n == 0:
            stub = any(x.kind == 'STUB' for x in annotations.get(a, []))
            what = 'is only a STUB' if stub else 'is claimed by no source file'
            rep.add('ERROR', f'0x{a:08x} {fn.name} {what} (add // FUNCTION: {cfg["module"]} '
                    f'0x{a:08x} on the line before it, under {_shown(src_root)}/)')
        else:
            rep.add('ERROR', f'0x{a:08x} {fn.name} is claimed by {n} annotations; keep one')
        rep.failed = True
    others, lost, unplaced = _units_for(recorded_addrs - claimed_addrs, annotations, src_root,
                                        units_tsv)
    for a, err in unplaced:
        if check_all:
            old = data['functions'][matched.key(a)]
            rep.add('ERROR', f'0x{a:08x} {old["name"]} REGRESSION: {err}')
            rep.regressions.append(a)
    for a, _ in lost:
        if check_all:
            old = data['functions'][matched.key(a)]
            rep.add('ERROR', f'0x{a:08x} {old["name"]} REGRESSION: no source claims it any more '
                    f'(matched_set.json has {old["score"]:.2f}%)')
            rep.regressions.append(a)
    for path, items in others.items():
        if check_all or path in by_unit:
            by_unit.setdefault(path, []).extend(items)
    if not check_all and by_unit:
        # A header (or any file) changed since HEAD can break units that are not the claimed
        # function's: rebuild every unit with a recorded function that reads a changed file, so
        # a regression there counts as one here.
        listed = source.changed_files(src_root)
        if listed is None:
            rep.add('WARN', 'git could not list the files changed since HEAD, so units other than '
                    'the claimed one are not rebuilt: a header edit that breaks them goes unseen')
            listed = set()
        changed = {f for f in listed
                   if f not in {os.path.normpath(os.path.realpath(p)) for p in by_unit}}
        readers = []
        if changed:
            for path, items in sorted(others.items()):
                if path in by_unit:
                    continue
                try:
                    hit = source.reads_any(cfg, src_root, path, changed)
                except source.SourceError:
                    hit = True
                if hit:
                    by_unit[path] = list(items)
                    readers.append(os.path.relpath(path, src_root).replace(os.sep, '/'))
        if readers:
            shown = ', '.join(readers[:8]) + (f' and {len(readers) - 8} more' if len(readers) > 8 else '')
            rep.add('INFO', f'{len(readers)} other units read a file changed since HEAD and are '
                    f'rebuilt to check their recorded functions: {shown}')

    lines_in = {}
    for lst in annotations.values():
        for x in lst:
            lines_in.setdefault(x.path, []).append(x.line)
    try:
        table = symtab.load_table()
    except symtab.TableError as e:
        rep.add('ERROR', f'the symbol table cannot be read: {e}')
        rep.failed = True
        return rep
    index.add_claims(annotations_claimed(annotations), table)
    funcs.add_folded(index, symtab.load_folded())
    if by_unit:
        exe = check_exe(rep)
        if not add_second_names(rep, index, exe):
            return rep

    def build_and_score(job):
        # One unit: compile it and score its functions, into a report of its own so units can
        # run side by side; the reports are joined in unit order, so the output does not depend
        # on how many run at once.
        path, items = job
        sub = Report()
        try:
            rel, profile = source.unit_profile(cfg, src_root, path)
        except source.SourceError as e:
            sub.add('ERROR', str(e))
            sub.failed = True
            return sub
        build = source.compile_unit(path, profile, src_root, cl=paths.HARNESS_CL)
        if not build['ok']:
            errs = [ln for ln in build['log'].splitlines() if ' error ' in ln or 'fatal error' in ln]
            sub.add('ERROR', f'build {rel}: BUILD HAS FAILED. Treat this as a build failure, '
                    f'not a score. ({build["secs"]} s)')
            for ln in (errs or build['log'].splitlines())[:10]:
                sub.add('ERROR', '  ' + ln.strip())
            for a, _ in items:
                if a in recorded_addrs:
                    sub.regressions.append(a)
                    sub.add('ERROR', f'0x{a:08x} REGRESSION: unit no longer builds')
            sub.failed = any(a in claimed_addrs for a, _ in items)
            return sub
        # The unit-results cache (cache.unit_key): every --all keeps what it scored for the unit;
        # only a --reuse run takes it back, in place of scoring the unit's functions again.
        ukey = (cache.unit_key(build.get('out_dir'), getattr(exe, 'sha256', None),
                               unit_signature(items, table, data, index)) if check_all else None)
        kept = cache.load_unit(ukey) if reuse and rel not in (rescore or ()) else None
        if kept is not None and (sorted(r.get('address') for r in kept) != sorted(
                f'0x{a:08x}' for a, _ in items) or any(
                int(r['address'], 16) not in index.by_address for r in kept)):
            kept = None
        how = 'unchanged, not rebuilt' if build.get('cached') else f'{build["secs"]} s'
        if kept is not None:
            how += ', scores reused'
        sub.add('OK', f'build {rel} ({how}, profile {profile["name"]})')
        sub.objects[rel] = build['obj']
        if kept is not None:
            for res in kept:
                res['diff_rows'] = [tuple(r) for r in res.get('diff_rows') or []]
                res['claimed'] = int(res['address'], 16) in claimed_addrs
                sub.results.append(res)
                _report_function(sub, data, index.by_address[int(res['address'], 16)], res,
                                 released_list)
            sub.reused = 1
            return sub
        scored = []
        for a, ann in sorted(items, key=lambda x: x[0]):
            fn = index.by_address[a]
            # The other annotations in the annotation's own file: the unit, or the header it is in.
            unit = dict(rel=rel, path=path, file=ann.path, line=ann.line,
                        other_lines=[n for n in lines_in[ann.path] if n != ann.line],
                        symbol=ann.symbol)
            row = table.get(f'0x{a:08x}')
            res = score_function(fn, unit, build, exe, index,
                                 recorded=data['functions'].get(matched.key(a)),
                                 table_symbol=row[0] if row and row[1] == 'claim' else None)
            res['claimed'] = a in claimed_addrs
            sub.results.append(res)
            scored.append(res)
            _report_function(sub, data, fn, res, released_list)
        if ukey is not None and keepable(scored, released_list):
            cache.store_unit(ukey, [{k: v for k, v in r.items() if k != 'claimed'}
                                    for r in scored])
        return sub

    with cache.paths_kept():
        scored = _in_threads(build_and_score, sorted(by_unit.items()), jobs)
    for sub in scored:
        rep.lines.extend(sub.lines)
        rep.results.extend(sub.results)
        rep.regressions.extend(sub.regressions)
        rep.objects.update(sub.objects)
        rep.failed = rep.failed or sub.failed
        rep.reused += sub.reused
    if reuse:
        rep.add('INFO', f'{rep.reused} of {len(by_unit)} units unchanged since a full or scoped '
                '--all: their scores were reused, not scored again (--reuse)')
        if rescore:
            asked = sum(1 for p in by_unit
                        if os.path.relpath(p, src_root).replace(os.sep, '/') in rescore)
            rep.add('INFO', f'{asked} units scored again whatever the cache holds: the round\'s '
                    'own and those that read a header it changed (--rescore)')

    by_how = {h: sum(1 for r in rep.results if r.get('found_by') == h)
              for h in ('symbol', 'line', 'annotation')}
    if by_how['symbol'] or by_how['line'] or by_how['annotation']:
        named = (f', {by_how["annotation"]} by the symbol its annotation names'
                 if by_how['annotation'] else '')
        rep.add('INFO', f'{by_how["symbol"]} claims found by symbol, {by_how["line"]} by line '
                f'(no current symbol in the symbol table){named}')
    report_line_notes(rep, check_all, {f'0x{a:08x}' for a in claimed_addrs})
    report_shared_symbols(rep)
    if check_all:
        report_comdat_kinds(rep)
        report_object_clashes(rep, table=table, unit_claims=source_unit_claims(
            annotations, src_root, units_tsv))
        if exe is not None:
            report_exe_copies(rep, exe, index)
        else:
            rep.add('INFO', 'copies of exact claims in other objects not compared with the '
                    'original: the exe was not read (no unit was built)')
    report_claim_symbols(rep, data, load_reloc_baseline(RELOC_BASELINE), check_all,
                         symtab.load_claims(), index)
    report_table_breaks(rep, claimed_symbols(rep.results, data, symtab.load_claims()), table,
                        check_all, {f'0x{a:08x}' for a in claimed_addrs}, index,
                        load_reloc_baseline(RELOC_BASELINE))
    report_proven_credits(rep, index, check_all)
    if check_all:
        report_claimed_credits(rep, index)
        report_renamed_exact(rep)

    if behavioural:
        _behavioural(rep, claimed)
    if record and not rep.regressions and not rep.failed:
        now = now or time.strftime('%Y-%m-%d')
        changed = False
        for res in rep.results:
            if res['claimed'] and not res['error']:
                entry = {k: res[k] for k in ('name', 'symbol', 'unit', 'size', 'score', 'exact')}
                if matched.record(data, int(res['address'], 16), entry, now):
                    changed = True
                    rep.add('OK', f'{res["address"]} recorded in matched_set.json at '
                            f'{res["score"]:.2f}%')
                elif land and matched.record_released(data, int(res['address'], 16), entry, now,
                                                      released_list):
                    changed = True
                    rep.add('INFO', f'{res["address"]} recorded in matched_set.json at its '
                            f'released score, {res["score"]:.2f}% (analysis/results/released.tsv)')
                elif land and matched.refresh(data, int(res['address'], 16), entry):
                    changed = True
                    rep.add('INFO', f'{res["address"]} name, symbol, unit or size refreshed from '
                            f'the tree (score unchanged at {res["score"]:.2f}%)')
                else:
                    rep.add('INFO', f'{res["address"]} not recorded: no improvement')
        if changed:
            matched.save(paths.MATCHED_SET, data)
    elif record:
        rep.add('INFO', 'matched_set.json not written: fix the errors above first')
    return rep


PER_UNIT_PREFIXES = ('$', '_$', '__real@', '??_C@')


def exact_reloc_uses(results):
    """(symbol, exe address text, per-unit?, unit, caller address, relocation) for each resolved
    relocation of an exact function: one whose target address is known and whose bytes match.
    A per-unit symbol is a label, compiler static, literal constant or one the object marks
    static, which two units may define under one name."""
    for res in results:
        if not res.get('exact'):
            continue
        for r in res.get('relocs') or []:
            name, addr = r['symbol'], r['exe_address']
            if addr is None or r['status'] == 'mismatch':
                continue
            per_unit = name.startswith(PER_UNIT_PREFIXES) or bool(r.get('file_local'))
            yield name, addr, per_unit, res['unit'], res['address'], r


def shared_symbol_conflicts(results):
    """Error lines for a symbol that exact functions use at two exe addresses. The native build
    links one definition per name, so the object lift refuses such a pair; it means one of the
    functions names the wrong callee, global or method, which the byte match cannot see. Labels,
    compiler statics, literal constants and any symbol the object marks static (a `static`
    function or variable, which two units may define under one name) are resolved per unit, so
    they are compared only within one."""
    seen = {}
    for name, addr, per_unit, unit, caller, _ in exact_reloc_uses(results):
        key = (unit, name) if per_unit else ('', name)
        seen.setdefault(key, {}).setdefault(addr, set()).add(caller)
    out = []
    for (_, name), uses in sorted(seen.items()):
        if len(uses) > 1:
            where = '; '.join(f'{a} by {", ".join(sorted(fns))}' for a, fns in sorted(uses.items()))
            out.append(f'{name} is used at more than one exe address by exact functions: {where} '
                       '(one of them names the wrong symbol)')
    return out


def report_shared_symbols(rep):
    """An ERROR line, and a failed run, for each symbol shared_symbol_conflicts finds."""
    for line in shared_symbol_conflicts(rep.results):
        rep.add('ERROR', line)
        rep.failed = True


def comdat_kind_conflicts(objects):
    """Error lines for an external symbol that built objects define in a way the linker refuses
    to merge: COMDAT copies whose selection kinds differ (an out-of-line definition is "no
    duplicates", an inline copy "any"), a "no duplicates" COMDAT defined in more than one object,
    and a symbol defined outside COMDATs in two objects.
    `objects` maps a unit to its object file."""
    kinds, plain = {}, {}   # symbol: {kind: [unit]}, symbol: [unit]
    for unit, path in sorted(objects.items()):
        try:
            with open(path, 'rb') as f:
                obj = coff.CoffObject(f.read())
        except (OSError, coff.CoffError):
            continue
        for s in obj.symbols.values():
            if s.section <= 0 or s.storage != coff.SYM_CLASS_EXTERNAL:
                continue
            kind = obj.sections[s.section].selection
            if kind is None:
                plain.setdefault(s.name, []).append(unit)
            else:
                units = kinds.setdefault(s.name, {}).setdefault(kind, [])
                if unit not in units:
                    units.append(unit)
    out = []
    for name, by_kind in sorted(kinds.items()):
        if len(by_kind) > 1:
            where = '; '.join(f'{coff.COMDAT_SELECT_NAMES.get(k, k)} ({k}) in {", ".join(u)}'
                              for k, u in sorted(by_kind.items()))
            out.append(f'{name} is defined with different COMDAT selection kinds: {where} '
                       '(no linker accepts the pair; give it one definition, the same in every '
                       'unit)')
        elif 1 in by_kind and len(by_kind[1]) > 1:
            out.append(f'{name} is defined with COMDAT selection "no duplicates" in more than one '
                       f'object: {", ".join(by_kind[1])} (a linker accepts one definition of a '
                       'name; two different functions cannot share it)')
    for name, units in sorted(plain.items()):
        if len(units) > 1:
            out.append(f'{name} is defined outside a COMDAT in more than one object: '
                       f'{", ".join(units)}')
    return out


def report_comdat_kinds(rep):
    """An ERROR line, and a failed run, for each symbol comdat_kind_conflicts finds."""
    for line in comdat_kind_conflicts(rep.objects):
        rep.add('ERROR', line)
        rep.failed = True


def unclaimed_inputs(results, table):
    """(symbol_addresses, unit_claims) for objclash.check: {symbol: {int address}} from the
    committed symbol table's rows of evidence claim, mangled or add (a `callers` row is a guess,
    and a claim row whose address no result claims is stale), plus this run's claims; and
    {unit: {int address}} of every claim a result names, built or not."""
    claimed_at = {r['address'] for r in results}
    addrs = {}
    for a, (sym, ev) in (table or {}).items():
        if ev in ('mangled', 'add') or (ev == 'claim' and a in claimed_at):
            addrs.setdefault(sym, set()).add(int(a, 16))
    units = {}
    for r in results:
        units.setdefault(r['unit'], set()).add(int(r['address'], 16))
        if r.get('symbol'):
            addrs.setdefault(r['symbol'], set()).add(int(r['address'], 16))
    return addrs, units


def report_object_clashes(rep, baseline_path=None, table=None, unit_claims=None):
    """An ERROR line, and a failed run, for each build path an object holds, each claimed
    function that two objects define differently, and each original's symbol that an object
    defines in a unit that does not claim its address (harness/lib/objclash.py), unless the
    object baseline lists it; a WARN line for each baseline row that no longer occurs. `table` is
    symtab.load_table's result (read when not given); `unit_claims` ({unit: {int address}}) is
    every claim in the source (source_unit_claims), which counts beside the claims scored here."""
    keys = claimed_keys()
    claimed = {r['symbol'] for r in rep.results if r.get('symbol') and r['address'] in keys}
    baseline = objclash.load_baseline(baseline_path or OBJECT_BASELINE)
    if table is None:
        try:
            table = symtab.load_table()
        except symtab.TableError as e:
            rep.add('ERROR', f'unclaimed originals not checked: {e}')
            rep.failed = True
            table = {}
    addrs, units = unclaimed_inputs(rep.results, table)
    for unit, claims_ in (unit_claims or {}).items():
        units.setdefault(unit, set()).update(claims_)
    errors, stale = objclash.check(rep.objects, claimed, (paths.REPO,), baseline,
                                   symbol_addresses=addrs, unit_claims=units)
    for line in errors:
        rep.add('ERROR', line)
        rep.failed = True
    for row in stale:
        rep.add('WARN', f'{_shown(baseline_path or OBJECT_BASELINE)}: the row "{row}" no longer '
                'occurs: remove it')


def exact_claims(results, keys):
    """{symbol: (int address, unit)} of the exact claims among `results` whose address is still
    claimed (`keys`). A compiler static (resolved per unit) and a symbol that two claims compile
    to name no one address, so they are left out."""
    out, twice = {}, set()
    for r in results:
        sym = r.get('symbol')
        if not (r.get('exact') and sym and r['address'] in keys) or sym.startswith(PER_UNIT_PREFIXES):
            continue
        if sym in out:
            twice.add(sym)
        out[sym] = (int(r['address'], 16), r['unit'])
    return {s: v for s, v in out.items() if s not in twice}


def exe_copy_compare(exe, index):
    """compare(obj, symbol, address) for objclash.exe_copy_findings: target.build's strict check
    of the copy of `symbol` in `obj` against the exe at `address`, the same relocation rules as a
    claim's own score (functions.csv size, extended up to the next function for a longer copy).
    The original's size reported is the functions.csv size. A copy that cannot be compared (an
    error reading it) is reported as differing, with the reason."""
    def compare(obj, symbol, address):
        fn = index.by_address.get(address)
        try:
            t = target.build(address, fn.size if fn else 0, obj, symbol, exe, index)
        except (coff.CoffError, KeyError, IndexError, ValueError, struct.error) as e:
            # a copy that cannot be compared is not taken as equal: it is a finding
            sym = obj.by_name.get(symbol)
            size = len(obj.sections[sym.section].data) if sym and sym.section > 0 else 0
            return False, size, fn.size if fn else 0, f', it could not be compared ({e})'
        exe_size = (fn.size if fn else 0) or len(t['target'])
        if t['strict']:
            return True, len(t['base']), exe_size, ''
        bad = [r for r in t['relocs'] if r.status == 'mismatch']
        detail = []
        if t['first_diff'] is not None:
            detail.append(f'first differing byte +0x{t["first_diff"]:x}')
        if bad:
            r = bad[0]
            detail.append(f'mismatched relocations: {len(bad)}, the first +0x{r.offset:x} '
                          f'{r.symbol}: {r.detail}')
        return False, len(t['base']), exe_size, ''.join(f', {d}' for d in detail)
    return compare


def report_exe_copies(rep, exe, index, baseline_path=None):
    """An ERROR line, and a failed run, for each copy of an exact claim that another object
    defines and that differs from the original (objclash.exe_copy_findings), unless the
    baseline lists it; a WARN line for each baseline row that no longer occurs; an INFO line
    with the count and the time taken. Every finding is kept in rep.exe_copies for the build
    folder's exe_copies.tsv."""
    started = time.monotonic()
    path = baseline_path or EXE_COPY_BASELINE
    claims = exact_claims(rep.results, claimed_keys())
    objs = {}
    for unit, obj_path in rep.objects.items():
        try:
            objs[unit] = unit_object(obj_path)[0]
        except (OSError, coff.CoffError) as e:
            rep.add('WARN', f'{unit}: its object cannot be read ({e}), so its copies are not '
                    'compared with the original and its baseline rows read as gone')
    errors, stale, found = objclash.exe_copy_check(objs, claims, exe_copy_compare(exe, index),
                                                   objclash.load_exe_copy_baseline(path))
    rep.exe_copies = found
    for line in errors:
        rep.add('ERROR', line)
        rep.failed = True
    for row in stale:
        rep.add('WARN', f'{_shown(path)}: the row "{row}" no longer occurs: remove it')
    rep.add('INFO', f'{len(found)} copies of exact claims in other objects differ from the '
            f'original ({len(found) - len(errors)} on the baseline); copies of {len(claims)} exact '
            f'claims compared in {time.monotonic() - started:.1f} s')


CLAIM_RELOC_TYPES = ('REL32', 'DIR32')


def write_symbol_table(rep, out=None, src_root=None, tree=None):
    """The claims' rows from an --all run. A claim that could not be built or scored (an error
    and no symbol) keeps its row from the table the run replaces; any other claim without a
    symbol, and any address no longer claimed, loses it."""
    out = out or symtab.path()
    rows = symbol_table_rows(rep.results)
    unbuilt = {r['address'] for r in rep.results if r.get('error') and not r.get('symbol')}
    seen = {r['address'] for r in rep.results}
    # A failed run may also have left claims without any result (a unit that aborted); their
    # rows stay too. A row whose claim is gone is ignored when read (claimed_symbols).
    rows += [(a, sym, where) for a, (sym, where) in symtab.load_claims(out).items()
             if a in unbuilt or (rep.failed and a not in seen)]
    symtab.write_claims(out, rows)
    # Which tree the rows belong to: tools/symbols.py check compares only a build of its own tree.
    if rep.failed:
        symtab.remove_identity(os.path.dirname(out))
    else:
        symtab.write_identity(os.path.dirname(out), src_root or paths.SRC_ROOT, tree)


def symbol_table_rows(results):
    """(address, symbol, unit) of each claim this run rebuilt, for harness/lib/symtab.py. A
    compiler static (resolved per unit) or a symbol two claims compile to names no one target,
    so neither is a row."""
    rows = [(r['address'], r['symbol'], r['unit']) for r in results
            if r.get('symbol') and not r['symbol'].startswith(PER_UNIT_PREFIXES)]
    count = {}
    for _, sym, _ in rows:
        count[sym] = count.get(sym, 0) + 1
    return [r for r in rows if count[r[1]] == 1]


def claimed_symbols(results, data, table=None):
    """Matched-set key -> (symbol, source) for every claimed function: the symbol this run's
    rebuild of the claiming unit defines for it ('rebuilt'), else the one the last --all in this
    checkout rebuilt (`table`, harness/lib/symtab.py: 'table'), else the `symbol` field of its
    matched-set entry ('recorded'). A rebuild wins because a recorded field can be stale: it is
    written only when a score improves, so a later rename leaves the old name there."""
    out = {k: (e['symbol'], 'recorded') for k, e in data['functions'].items() if e.get('symbol')}
    for k, (sym, _) in (table or {}).items():
        if k in data['functions']:      # a row whose claim is gone since the table was written
            out[k] = (sym, 'table')
    for res in results:
        if res.get('symbol'):
            out[res['address']] = (res['symbol'], 'rebuilt')
    return out


def claim_symbol_breaks(results, claims, exact_only=True):
    """Each REL32/DIR32 relocation of an exact function that reaches a claimed function's
    address but names another symbol than the claim defines there. The byte match masks the
    field, so the function scores exact, but a consumer that links the exact objects (manifest
    mode vc6) is left with an unresolved external. Targets nothing claims (library and CRT code
    the decomposition does not rebuild) are not checked."""
    out = []
    for res in results:
        if exact_only and not res.get('exact'):
            continue
        for r in res.get('relocs') or []:
            if (r.get('type') not in CLAIM_RELOC_TYPES or r['exe_address'] is None
                    or r['status'] == 'mismatch'):
                continue
            claim = claims.get(r['exe_address'])
            if claim is None or claim[0] == r['symbol']:
                continue
            out.append(dict(function=res['address'], offset=r['offset'], symbol=r['symbol'],
                            target=r['exe_address'], claimed=claim[0], source=claim[1]))
    return out


def _break_key(b):
    """A break is known by function, symbol and target: the offset moves with any edit above."""
    return (b['function'], b['symbol'], b['target'])


def load_reloc_baseline(path):
    """The rows of the relocation baseline (RELOC_BASELINE_FIELDS), or none without the file. A
    malformed row stops the run with the file and line."""
    if not os.path.exists(path):
        return []
    out = []
    with open(path, newline='') as f:
        rows = csv.reader(f, delimiter='\t')
        for n, row in enumerate(rows, 1):
            if not row or row[0].startswith('#') or (n == 1 and row[0] == 'function'):
                continue
            # (a sixth column is the class a reloc_breaks.tsv row carries; it is not read)
            if len(row) not in (len(RELOC_BASELINE_FIELDS), len(RELOC_BASELINE_FIELDS) + 1):
                raise Untrusted(f'{_shown(path)}:{n}: expected {len(RELOC_BASELINE_FIELDS)} '
                                f'tab-separated fields ({", ".join(RELOC_BASELINE_FIELDS)})')
            b = dict(zip(RELOC_BASELINE_FIELDS, row[:len(RELOC_BASELINE_FIELDS)]))
            try:
                b['offset'] = int(b['offset'], 16)
            except ValueError:
                raise Untrusted(f'{_shown(path)}:{n}: offset {b["offset"]!r} is not hexadecimal') from None
            out.append(b)
    return out


def reloc_baseline_text(breaks, classes=False):
    """breaks in the baseline's format, sorted, one row per break; `classes` adds the column
    naming each break's class (the reloc_breaks.tsv an --all run writes)."""
    rows = sorted({(b['function'], f'0x{b["offset"]:x}', b['symbol'], b['target'], b['claimed'])
                   + ((b['class'],) if classes else ()) for b in breaks})
    head = RELOC_BASELINE_FIELDS + (('class',) if classes else ())
    return ''.join('\t'.join(r) + '\n' for r in [head] + rows)


def defined_symbols(objects):
    """{symbol: set of units} for every external symbol the unit objects define (a function,
    or an inline or template instance a unit emitted). `objects` maps a unit to its object file."""
    out = {}
    for unit, path in objects.items():
        try:
            with open(path, 'rb') as f:
                obj = coff.CoffObject(f.read())
        except (OSError, coff.CoffError):
            continue
        for s in obj.symbols.values():
            if s.section > 0 and s.storage == coff.SYM_CLASS_EXTERNAL:
                out.setdefault(s.name, set()).add(unit)
    return out


def startup_breaks():
    """The keys (_break_key) of the breaks the last `--all` in this checkout wrote to
    reloc_breaks.tsv (the loop runs one at its start), or None without that file."""
    try:
        with open(os.path.join(paths.BUILD, 'reloc_breaks.tsv'), newline='') as f:
            return {(r['function'], r['symbol'], r['target'])
                    for r in csv.DictReader(f, delimiter='\t')}
    except (OSError, KeyError):
        return None


def classify_break(b, unit, defined, evidence):
    """(class, detail) of a claim_symbol_breaks row: how the consumer that links the exact
    objects resolves the call, which names the symbol S, to the target T (harness/README.md,
    step 8). A folded row of the symbol table naming S at T wins: the bodies are one, so whose
    copy a consumer binds does not matter (VC6 emits an implicit destructor in every object that
    uses it). Then an object defining S (the consumer binds by name), then the exe's evidence
    names (functions.csv and the SDK tables), then the address in the caller's original bytes.
    `unit` is the caller's; `defined` is defined_symbols; `evidence` has `known` (name ->
    addresses), `names_at` (address -> names) and `folded` (address -> the symbol table's
    folded names), like funcs.FunctionIndex."""
    sym, target = b['symbol'], int(b['target'], 16)
    known, names_at = getattr(evidence, 'known', {}), getattr(evidence, 'names_at', {})
    folded = getattr(evidence, 'folded', {}).get(target, set())
    if sym in folded:
        return 'folded', ', '.join(sorted(names_at.get(target, set()) | folded))
    other = sorted(defined.get(sym, set()) - {unit})
    if other:
        return 'other-object', other[0]
    elsewhere = sorted(a for a in known.get(sym, ()) if a != target)
    if elsewhere:
        return 'other-address', f'0x{elsewhere[0]:08x}'
    names = names_at.get(target, set())
    if names - {sym}:
        if sym in names:
            return 'folded', ', '.join(sorted(names))
        return 'wrong-function', sorted(names)[0]
    if unit in defined.get(sym, ()):
        return 'own-object', ''
    return 'stand-in', ''


CLASS_TEXT = {
    'other-object': 'it is defined in another object ({d}): a consumer would bind the call to '
                    'that body',
    'other-address': 'the evidence has it at another address ({d}): a consumer would bind the '
                     'call there',
    'wrong-function': 'it names another function than the one at this address ({d})',
}


TWO_CLASSES = 'two-classes'


def two_class_breaks(breaks, skip=()):
    """{_break_key: (break, table scope, relocation scope)} of the breaks that place one function
    on two different real classes or namespaces (harness/lib/twoclasses.py), leaving out a
    `folded` break and a break whose class is in `skip`. The evidence's class names are read
    only when a break has two different scopes."""
    out, known = {}, None
    for b in breaks:
        if b['class'] == 'folded' or b['class'] in skip or _break_key(b) in out:
            continue
        ts, rs = twoclasses.scope(b['claimed']), twoclasses.scope(b['symbol'])
        if not ts or not rs or ts == rs:
            continue
        if known is None:
            known = twoclasses.known_names()
        v = twoclasses.verdict(b['claimed'], b['symbol'], known)
        if v:
            out[_break_key(b)] = (b, v[0], v[1])
    return out


def report_two_classes(rep, found, listed, claimed_target):
    """An ERROR for each break of two_class_breaks (`found`) the baseline does not list, with
    what to do in the same pull request; returns how many the baseline listed."""
    tolerated, decls = 0, None
    for key, (b, ts, rs) in sorted(found.items()):
        if key in listed:
            tolerated += 1
            continue
        if decls is None:
            from . import standins
            decls = standins.tree_declarations(paths.REPO)
        header = twoclasses.declaring_header(ts, twoclasses.member(b['claimed']), decls)
        rep.add('ERROR', f'{b["function"]} relocation +0x{b["offset"]:x} names {b["symbol"]} on '
                f'{rs}, but {b["target"]} is {b["claimed"]} on {ts} '
                f'({"the claim" if claimed_target else "the symbol table"}): one function on two '
                f'real classes ({TWO_CLASSES}); fix it in this pull request: '
                + twoclasses.advice(b, ts, rs, header, claimed_target))
        rep.failed = True
    return tolerated


def report_claim_symbols(rep, data, baseline, check_all, table=None, evidence=None):
    """Lines for claim_symbol_breaks, each sorted into a class by classify_break, from the unit
    objects the run built (rep.objects) and `evidence` (the funcs.FunctionIndex). A break of an
    error class (CLASS_ERRORS) fails the run when the claim's symbol comes from this run's
    rebuild, unless the baseline lists it (one INFO line for all of them); when the claim's
    symbol comes only from the matched set (a single-function run that did not build the
    target's unit), it is a WARN line, since the recorded field may be stale and --all rebuilds
    every claim. A break of a warning class (CLASS_WARNS) only adds to one summary WARN line per
    class. A baseline row whose break is gone, or under --all no longer an error, is reported as
    stale, so the list only shrinks: under --all every row, otherwise only rows of the exact
    functions scored. A single-function run knows only the objects it built, so it can miss a
    definition in another unit; --all decides."""
    claims = claimed_symbols(rep.results, data, table)
    rep.claim_breaks = claim_symbol_breaks(rep.results, claims)
    listed = {_break_key(b) for b in baseline}
    units = {res['address']: res['unit'] for res in rep.results}
    exact = {res['address'] for res in rep.results if res.get('exact')}
    scored = claim_symbol_breaks(rep.results, claims, exact_only=False)
    defined = defined_symbols(rep.objects) if scored else {}
    for b in scored + rep.claim_breaks:
        b['class'], b['detail'] = classify_break(b, units.get(b['function']), defined, evidence)
    # Stand-ins: any scored function, exact or not, that reaches a claimed function through
    # another symbol than the claim's, judged only against rebuilt symbols (this run's or the
    # table's), never a recorded field that may be stale. The Stop hook refuses these. An exact
    # function's warning-class break is not one, and is only counted below, unless it is a
    # `stand-in` the startup --all (reloc_breaks.tsv) did not have: the session made it.
    startup = startup_breaks()

    def tolerated_warning(b):
        if b['function'] not in exact or b['class'] not in CLASS_WARNS:
            return False
        return startup is None or b['class'] != 'stand-in' or _break_key(b) in startup
    rep.standins = [b for b in scored
                    if b['source'] in ('rebuilt', 'table') and _break_key(b) not in listed
                    and not tolerated_warning(b)]
    errors = [b for b in rep.claim_breaks if b['class'] in CLASS_ERRORS]
    reported = {_break_key(b) for b in errors}
    if not check_all:
        for b in rep.standins:
            if _break_key(b) in reported:
                continue
            rep.add('WARN', f'stand-in: {b["function"]} reaches {b["target"]} as {b["symbol"]}, '
                    f'but {b["target"]} is claimed as {b["claimed"]}; declare it as its claim '
                    'does (the class and header that define it), not again under another name')
    tolerated = 0
    # Under --all, a break that places the claim on two real classes fails too (two_class_breaks).
    two = two_class_breaks(rep.claim_breaks, skip=CLASS_ERRORS) if check_all else {}
    tolerated += report_two_classes(rep, two, listed, claimed_target=True)
    for b in errors:
        if _break_key(b) in listed:
            tolerated += 1
            continue
        text = (f'{b["function"]} relocation +0x{b["offset"]:x} names {b["symbol"]}, which '
                f'reaches {b["target"]}, claimed as {b["claimed"]}: '
                + CLASS_TEXT[b['class']].format(d=b['detail']))
        if b['source'] == 'rebuilt':
            rep.add('ERROR', text)
            rep.failed = True
        elif b['source'] == 'table':
            rep.add('WARN', text + ' (the claim is from the symbol table, not rebuilt in this '
                    'run; the table is the last --all\'s; --all decides)')
        else:
            rep.add('WARN', text + ' (the claim is from matched_set.json, not rebuilt in this '
                    'run; the recorded symbol may be stale; --all decides)')
    if tolerated:
        rep.add('INFO', f'{tolerated} relocations name another symbol than the claim at their '
                f'target, as {_shown(RELOC_BASELINE)} lists')
    for cls, what in (
            ('stand-in', 'a stand-in no other object defines and no evidence places elsewhere: '
                         'resolved by name or by address'),
            ('folded', 'a symbol the evidence gives the target together with other names (bodies '
                       'the original folded into one address): resolved by name'),
            ('own-object', 'a symbol their own object defines (an inline or template instance): '
                           'unresolved, whether a consumer binds it to that body is open')):
        n = sum(1 for b in rep.claim_breaks if b['class'] == cls)
        if n:
            rep.add('WARN', f'{n} relocations of exact functions name {what} (class {cls}); '
                    '--all lists them in reloc_breaks.tsv')
    now = {_break_key(b): b['class'] for b in rep.claim_breaks}
    scored_fns = {res['address'] for res in rep.results if res.get('exact')}
    for b in baseline:
        if not (check_all or b['function'] in scored_fns):
            continue
        if b['target'] not in claims:
            continue        # a row for an unclaimed target: report_table_breaks judges it
        if _break_key(b) in two:
            continue
        cls = now.get(_break_key(b))
        if cls is None:
            rep.add('WARN', f'{_shown(RELOC_BASELINE)} lists {b["function"]} +0x{b["offset"]:x} '
                    f'{b["symbol"]} -> {b["target"]}, which no longer breaks: remove the row')
        elif check_all and cls not in CLASS_ERRORS:
            rep.add('WARN', f'{_shown(RELOC_BASELINE)} lists {b["function"]} +0x{b["offset"]:x} '
                    f'{b["symbol"]} -> {b["target"]}, which is now only a warning ({cls}): '
                    'remove the row')


def report_line_notes(rep, check_all, own):
    """A claim found by its table symbol whose annotation's line points at another function: the
    annotation was moved. The table wins. Full detail (WARN) for the session's own function;
    under --all, and for other functions, one INFO count line."""
    notes = [r for r in rep.results if r.get('line_note')]
    shown = [r for r in notes if not check_all and r['address'] in own]
    for r in shown:
        rep.add('WARN', f'{r["address"]} found by symbol {r["symbol"]}, but its annotation\'s line '
                f'points at {r["line_note"]}: if the annotation was moved, run '
                'tools/symbols.py claim')
    rest = len(notes) - len(shown)
    if rest:
        rep.add('INFO', f'{rest} claims found by symbol whose annotation\'s line points at '
                'another function (the table wins)')


TABLE_EVIDENCE = ('mangled', 'add', 'callers')
TABLE_BREAKS_FILE = 'table_breaks.tsv'
CLAIMED_CREDITS_FILE = 'claimed_credits.tsv'
PROVEN_CREDITS_FILE = 'second_name_credits.tsv'


def claimed_credits(results, index):
    """[(symbol, claimed address, known addresses, relocations that used the credit)] for every
    address the source claims that the evidence index credits to a symbol it knows elsewhere
    (funcs.FunctionIndex.add_claims) and that a relocation used, sorted. Nothing proves such an address holds a copy of the
    symbol's function (the known copy may be folded with another function), so a reviewer reads
    this list."""
    used = {}
    for res in results:
        for r in res.get('relocs') or []:
            if r['detail'] == 'claimed address':
                key = (r['symbol'], int(r['exe_address'], 16))
                used[key] = used.get(key, 0) + 1
    out = []
    for sym, addrs in index.claimed.items():
        known = ' '.join(f'0x{a:08x}' for a in sorted(index.known.get(sym, ())))
        for a in sorted(addrs):
            if used.get((sym, a)):      # a credit no relocation uses changes nothing
                out.append((sym, f'0x{a:08x}', known, used[(sym, a)]))
    return sorted(out, key=lambda t: (t[1], t[0]))


def report_claimed_credits(rep, index):
    """One INFO line per credited pair, and the rows for claimed_credits.tsv in rep."""
    rep.claimed_credits = claimed_credits(rep.results, index)
    for sym, addr, known, n in rep.claimed_credits:
        rep.add('INFO', f'claimed address credited: {sym} at {addr} (known at {known or "nowhere"}); '
                f'{n} relocations use it')


def add_second_names(rep, index, exe):
    """Credit the second names of shared bodies whose proof holds in the original
    (harness/second_names.tsv, secondnames.py). A row without a written proof, or whose evidence
    does not hold, fails the run before anything is scored: False."""
    try:
        rows = secondnames.load(paths.SECOND_NAMES)
        errors = secondnames.credit(index, rows, exe, symtab.load_vftables(),
                                    paths.SYMBOL_TSVS) if rows else []
    except secondnames.SecondNameError as e:
        errors = [str(e)]
    for e in errors:
        rep.add('ERROR', e)
    rep.failed = rep.failed or bool(errors)
    return not errors


def proven_credits(results, index):
    """[(symbol, address, relocations that use it, proof)] of every credited second name, sorted
    by address; the count is 0 for a name no call uses."""
    used = {}
    for res in results:
        for r in res.get('relocs') or []:
            if r['detail'] == target.PROVEN:
                key = (r['symbol'], int(r['exe_address'], 16))
                used[key] = used.get(key, 0) + 1
    return sorted(((sym, f'0x{a:08x}', used.get((sym, a), 0), proof)
                   for sym, addrs in (getattr(index, 'proven', None) or {}).items()
                   for a, proof in addrs.items()), key=lambda t: (t[1], t[0]))


def report_proven_credits(rep, index, whole_tree):
    """One INFO line, with its proof, per second name a call used; in a whole-tree run a WARN for
    a listed name that no call uses."""
    rep.proven_credits = proven_credits(rep.results, index)
    for sym, addr, n, proof in rep.proven_credits:
        if n:
            rep.add('INFO', f'second name credited: {sym} at {addr}; {n} relocations use it; '
                    f'proof: {proof}')
        elif whole_tree:
            rep.add('WARN', f'second name {sym} at {addr} is used by no call; remove its row from '
                    f'{os.path.basename(paths.SECOND_NAMES)}')


def table_targets(rows, claims):
    """{address: (symbol, 'table-<evidence>')} for the unclaimed addresses whose table row has a
    symbol of evidence mangled, add (required) or callers (provisional)."""
    return {a: (sym, f'table-{ev}') for a, (sym, ev) in (rows or {}).items()
            if ev in TABLE_EVIDENCE and a not in claims}


def startup_table_breaks():
    """The keys of the table breaks the last `--all` in this checkout wrote, or None."""
    try:
        with open(os.path.join(paths.BUILD, TABLE_BREAKS_FILE), newline='') as f:
            return {(r['function'], r['symbol'], r['target'])
                    for r in csv.DictReader(f, delimiter='\t')}
    except (OSError, KeyError):
        return None


def report_renamed_exact(rep, base=None):
    """An ERROR for each function exact at the branch's base whose symbol in this run's build
    differs from the base's symbol table (harness/lib/renames.py); no compile of its own."""
    from . import renames, standins
    base = base or standins.base_ref()
    if base is None:
        rep.add('WARN', 'no base commit found (HARNESS_STANDIN_BASE, origin/develop): the rename '
                'guard for exact functions did not run')
        return
    built = {a: sym for a, sym, _ in symbol_table_rows(rep.results)}
    warn = []
    found = renames.findings(built, base, warn=warn)
    for w in warn:
        rep.add('WARN', w)
    for f in found:
        rep.add('ERROR', renames.line(f, base))
        rep.failed = True


def report_table_breaks(rep, claims, rows, check_all, own, evidence, baseline=()):
    """Relocations that reach an unclaimed function by another symbol than its table row's
    (claim_symbol_breaks against table_targets), sorted into the break classes of
    classify_break. Only the session's own function (`own`, the addresses of the functions the
    run was asked about) is held to them, and not under --all: exact functions already in the
    tree are not judged retroactively, they are only counted (and written to table_breaks.tsv,
    which says which breaks were there when the session started).

    For the own function, a break of an error class against a `mangled` or `add` symbol fails
    the run, naming the table's symbol; a `stand-in` against one goes to rep.standins (the Stop
    hook refuses it, unless the function is exact and the break was already there at the start);
    a `folded` or `own-object` one, and any break against a provisional `callers` symbol, is a
    WARN line. Sets rep.table_breaks.

    Under --all one case fails for every exact function: a break that places the function on two
    different real classes or namespaces (two_class_breaks), unless `baseline` (the relocation
    baseline's rows) lists it; a baseline row for an unclaimed target that is no longer such a
    break is a WARN line asking for its removal."""
    targets = table_targets(rows, claims)
    rep.table_breaks = []
    if check_all:
        results = [r for r in rep.results if r.get('exact')]
    else:
        results = [r for r in rep.results if r['address'] in (own or ())]
    breaks = claim_symbol_breaks(results, targets, exact_only=False) if targets else []
    units = {res['address']: res['unit'] for res in rep.results}
    defined = defined_symbols(rep.objects) if breaks else {}
    for b in breaks:
        b['class'], b['detail'] = classify_break(b, units.get(b['function']), defined, evidence)
    rep.table_breaks = breaks
    if check_all:
        if breaks:
            by_class = {}
            for b in breaks:
                by_class[b['class']] = by_class.get(b['class'], 0) + 1
            rep.add('WARN', f'{len(breaks)} relocations of exact functions name another symbol than '
                    f'the symbol table has at an unclaimed target ({", ".join(f"{n} {c}" for c, n in sorted(by_class.items()))}); '
                    f'written to {TABLE_BREAKS_FILE}; only the function a session works on is held '
                    f'to it, except one on two real classes ({TWO_CLASSES})')
        listed = {_break_key(b) for b in baseline}
        two = two_class_breaks(breaks)
        tolerated = report_two_classes(rep, two, listed, claimed_target=False)
        if tolerated:
            rep.add('INFO', f'{tolerated} relocations place an unclaimed function on another real '
                    f'class than the symbol table, as {_shown(RELOC_BASELINE)} lists')
        for b in baseline:
            if b['target'] in claims or _break_key(b) in two:
                continue
            rep.add('WARN', f'{_shown(RELOC_BASELINE)} lists {b["function"]} +0x{b["offset"]:x} '
                    f'{b["symbol"]} -> {b["target"]}, which no longer places an unclaimed '
                    f'function on two real classes: remove the row')
        return
    if not breaks:
        return
    exact = {r['address'] for r in results if r.get('exact')}
    startup = startup_table_breaks()
    seen = set()
    for b in breaks:
        key = _break_key(b)
        if key in seen:
            continue
        seen.add(key)
        evidence_kind = b['source'][len('table-'):]
        text = (f'{b["function"]} relocation +0x{b["offset"]:x} names {b["symbol"]}, but the '
                f'symbol table has {b["claimed"]} at {b["target"]} ({evidence_kind})')
        if evidence_kind == 'callers':
            rep.add('WARN', text + ': provisional (every exact caller names it); declare the '
                    'callee so it mangles to that unless you know better')
        elif b['class'] in CLASS_ERRORS:
            rep.add('ERROR', text + f'; declare the callee so it mangles to {b["claimed"]} (the '
                    'context pack lists it): ' + CLASS_TEXT[b['class']].format(d=b['detail']))
            rep.failed = True
        elif b['class'] == 'stand-in':
            if b['function'] in exact and startup is not None and key in startup:
                rep.add('WARN', text + ' (already so when the session started)')
            else:
                rep.standins.append(b)
                rep.add('WARN', text + f'; declare the callee so it mangles to {b["claimed"]}')
        else:
            rep.add('WARN', text + f' (class {b["class"]})')


def _report_function(rep, data, fn, res, released=None):
    """released: the released-function list (matched.load_released). A listed address that
    scores lower than its recorded entry, or is no longer exact, is not a regression here: one
    INFO line gives the list's date and reason, as the base gate does. So is a listed address
    that objdiff could not finish on (not_scored), when it is recorded and not exact: without a
    score an exact status cannot be shown, and an address with no entry has nothing to keep. Its
    entry is left as recorded, since no result means none is written. Any other error stays
    one, listed or not."""
    a = fn.address
    head = f'{res["address"]} {fn.name}'
    if res.get('found_by') == 'line':
        rep.add('INFO', f'{head}: found by line (table has no current symbol)')
    if res['error'] and 'relocs' not in res:
        if res.get('not_scored'):
            old = matched.recorded(data, a)
            listed = (released or {}).get(matched.key(a))
            if listed and old and not old.get('exact'):
                rep.add('INFO', f'{head} released ({listed[0]}): {listed[1]}; not scored: '
                        f'{res["error"].removeprefix("objdiff failed: ")}; matched_set.json '
                        f'left at {old["score"]:.2f}%')
                return
            why = ''
            if listed:
                why = (' (on analysis/results/released.tsv, but recorded exact, which a function '
                       'that is not scored cannot show)' if old else
                       ' (on analysis/results/released.tsv, but not in matched_set.json: there '
                       'is no recorded entry to keep)')
            rep.add('ERROR', f'{head}: could not be scored: {res["error"]}{why}; see '
                    'harness/README.md, "Released functions"')
        else:
            rep.add('ERROR', f'{head}: {res["error"]}')
        if res['claimed']:
            rep.failed = True
        if matched.recorded(data, a):
            rep.regressions.append(a)
        return
    old = matched.recorded(data, a)
    bad_relocs = [r for r in res.get('relocs', []) if r['status'] == 'mismatch']
    unverified = sum(1 for r in res.get('relocs', []) if r['status'] == 'unverified')
    state = 'exact' if res['exact'] else 'partial'
    detail = (f'{res["score"]:.2f}% {state} ({res["size"]} bytes original, '
              f'{res["rebuilt_size"]} rebuilt; {len(res["relocs"])} relocations, '
              f'{unverified} unverified)')
    lowered = matched.is_regression(data, a, res['score']) or bool(
        old and old.get('exact') and not res['exact'])
    listed = (released or {}).get(matched.key(a)) if lowered else None
    if lowered and not listed:
        rep.regressions.append(a)
        rep.add('ERROR', f'{head} {detail} REGRESSION: matched_set.json has {old["score"]:.2f}%')
    elif res['error']:
        rep.add('ERROR', f'{head} {detail}: {res["error"]}')
        rep.failed = rep.failed or res['claimed']
    elif listed:
        rep.add('INFO', f'{head} {detail} released ({listed[0]}): {listed[1]}; matched_set.json '
                f'has {old["score"]:.2f}%')
    else:
        was = f'; matched_set.json has {old["score"]:.2f}%' if old else '; not in matched_set.json'
        rep.add('OK', f'{head} {detail}{was}')
    secrel = [r for r in res.get('relocs', []) if r['type'] == 'SECREL']
    if secrel:
        rep.add('INFO', f'  {len(secrel)} thread-local (SECREL) relocations: checked by the '
                'harness against the exe TLS directory; objdiff saw them as DIR32')
    for r in bad_relocs[:6]:
        addr = r['exe_address'] or '?'
        rep.add('ERROR', f'  relocation +0x{r["offset"]:x} {r["symbol"]}: exe uses {addr}, '
                f'{r["detail"]}')
    if not res['exact'] and res['claimed']:
        for off, a_, b_, kind in res['diff_rows']:
            rep.add('INFO', f'  {off:>7} {kind:<8} original: {a_:<36} rebuilt: {b_}')
        if res['diff_count'] > len(res['diff_rows']):
            rep.add('INFO', f'  ... {res["diff_count"] - len(res["diff_rows"])} more differing '
                    f'instructions')
        rep.add('INFO', f'  side by side: {res["side_by_side"]}')


def _behavioural(rep, claimed):
    """Hook for the replay oracle (oracle/). Switched off until it records traces: a later task
    sets HARNESS_ORACLE to a command taking the function address and exiting 0 on a matching
    trace."""
    cmd = os.environ.get('HARNESS_ORACLE')
    if not cmd:
        rep.add('INFO', 'behavioural: oracle not available (the replay oracle does not record '
                'traces yet; set HARNESS_ORACLE once it does)')
        return
    for fn in claimed:
        p = subprocess.run([cmd, f'0x{fn.address:08x}'], capture_output=True, text=True)
        if p.returncode == 0:
            rep.add('OK', f'behavioural 0x{fn.address:08x}: replay matches')
        else:
            rep.add('ERROR', f'behavioural 0x{fn.address:08x}: replay differs '
                    f'({(p.stdout + p.stderr).strip()[-200:]})')
            rep.regressions.append(fn.address)


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split('\n\n')[0])
    ap.add_argument('ids', nargs='*', help='function address (0x006fc690), fn_/FUN_ id or name')
    ap.add_argument('--all', action='store_true', help='re-verify every function in matched_set.json')
    ap.add_argument('--behavioural', action='store_true', help='also run the replay oracle')
    ap.add_argument('--base', metavar='FILE_OR_REF',
                    help='also hold every function to this matched set (a file or a git ref)')
    ap.add_argument('--record', action='store_true', help=argparse.SUPPRESS)
    ap.add_argument('--land', action='store_true', help=argparse.SUPPRESS)
    ap.add_argument('--json', action='store_true', help='print the result as JSON')
    ap.add_argument('--reuse', action='store_true',
                    help='with --all: take the scores of units unchanged since an earlier --all '
                    'from the unit-results cache (the loop\'s scoped round check)')
    ap.add_argument('--rescore', metavar='FILE',
                    help='with --reuse: units (paths under the source root, one per line) that '
                    'are scored again whatever the unit-results cache holds')
    ap.add_argument('--jobs', '-j', type=int, metavar='N',
                    help=f'units to build at once (default HARNESS_JOBS, else {DEFAULT_JOBS})')
    a = ap.parse_args(argv)
    if a.land:
        # The landing step (harness/landing.sh): every claimed function, recorded, held to --base.
        if a.ids or not a.base:
            ap.error('--land takes no function and needs --base')
        a.all = a.record = True
        a.ids = sorted(claimed_keys())
    if not a.ids and not a.all:
        ap.error('give a function id, or --all')
    if a.jobs is not None and a.jobs < 1:
        ap.error('--jobs must be 1 or more')
    if a.reuse and (not a.all or a.record):
        ap.error('--reuse is for a checking --all run (no --record or --land)')
    rescore = None
    if a.rescore is not None:
        if not a.reuse:
            ap.error('--rescore is for a --reuse run')
        try:
            with open(a.rescore, encoding='utf-8') as f:
                rescore = {x.strip() for x in f if x.strip()}
        except OSError as e:
            ap.error(f'--rescore {a.rescore}: {e.strerror}')
    if a.record and a.base and not a.land:
        ap.error('--base is for checking; it cannot be combined with recording')
    os.makedirs(paths.BUILD, exist_ok=True)
    clean.record_worktree()
    # The tree the symbol table will be stamped with: taken before the build, not after it.
    built_tree = symtab.tree_id(paths.SRC_ROOT) if a.all else None
    try:
        base = load_base(a.base) if a.base else None
        sizes = load_base_sizes(a.base) if a.base else None
        rep = run(a.ids, check_all=a.all, behavioural=a.behavioural, record=a.record, base=base,
                  base_sizes=sizes, jobs=a.jobs, land=a.land, reuse=a.reuse, rescore=rescore)
    except Untrusted as e:
        rep = Report()
        rep.add('ERROR', str(e))
        rep.failed = True
    if a.all and rep.results:
        # Every claim was rebuilt: the symbol table of the claims (harness/lib/symtab.py).
        write_symbol_table(rep, tree=built_tree)
    if not (a.all and rep.results):
        # No full run: a list left by an earlier --all would be stale.
        try:
            os.remove(os.path.join(paths.BUILD, CLAIMED_CREDITS_FILE))
        except OSError:
            pass
    if a.all and rep.results:
        # Every claim was rebuilt: what the relocation baseline would hold today.
        out = os.path.join(paths.BUILD, 'reloc_breaks.tsv')
        with open(out, 'w') as f:
            f.write(reloc_baseline_text(rep.claim_breaks, classes=True))
        with open(os.path.join(paths.BUILD, CLAIMED_CREDITS_FILE), 'w') as f:
            f.write('symbol\taddress\tknown\trelocations\n')
            f.writelines('\t'.join(map(str, row)) + '\n' for row in rep.claimed_credits)
        with open(os.path.join(paths.BUILD, PROVEN_CREDITS_FILE), 'w') as f:
            f.write('symbol\taddress\trelocations\tproof\n')
            f.writelines('\t'.join(map(str, row)) + '\n' for row in rep.proven_credits)
        with open(os.path.join(paths.BUILD, TABLE_BREAKS_FILE), 'w') as f:
            f.write(reloc_baseline_text(rep.table_breaks, classes=True))
        symtab.write_identity(paths.BUILD, paths.SRC_ROOT, tree=built_tree,
                              name=symtab.BREAKS_IDENTITY_FILE)
        if rep.exe_copies is not None:
            # What exe_copy_baseline.tsv would hold today (report_exe_copies).
            with open(os.path.join(paths.BUILD, EXE_COPIES_FILE), 'w') as f:
                f.write('unit\tsymbol\n')
                f.writelines(f'{u}\t{s}\n' for u, s in rep.exe_copies)
        by_class = {c: sum(1 for b in rep.claim_breaks if b['class'] == c)
                    for c in CLASS_ERRORS + CLASS_WARNS}
        rep.add('INFO', f'{len(rep.claim_breaks)} relocations name another symbol than the '
                f'claim at their target ({", ".join(f"{n} {c}" for c, n in by_class.items())}); '
                f'all written to {out}')
    if rep.regressions:
        status, code = 'ERROR regression', EXIT_REGRESSION
    elif rep.failed:
        status, code = 'ERROR not scored', EXIT_FAILED
    else:
        status, code = 'OK', EXIT_OK
    if a.json:
        print(json.dumps(dict(status=status, exit=code, lines=rep.lines, standins=rep.standins,
                              results=[
            {k: v for k, v in r.items() if k not in ('diff_rows',)} for r in rep.results]),
            indent=1))
    else:
        print('\n'.join(rep.lines))
        print(f'RESULT {status}')
    return code


if __name__ == '__main__':
    sys.exit(main())
