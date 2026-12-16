"""The scoped round check's verify step, `--all --reuse` (harness/README.md, "Scoped round
checks"): a unit unchanged since an earlier --all takes that run's results from the unit-results
cache, a changed one is scored, and every tree-wide check reads all of them. Nothing is compiled
or scored for real: the compile and the scorer are stand-ins, and the two poisonings an earlier
wave let through are rebuilt here with invented units. Expected values are written out by hand."""
import json
import types

import pytest

from conftest import FakeIndex
from test_objclash import CODE, make_obj
from harness.lib import cache, funcs, matched, paths, source, symtab, twoclasses, verify

ADD_CLAIMS = funcs.FunctionIndex.add_claims     # the real rule, before a fixture replaces the class
TABLE_HEAD = 'address\tkind\tname\tclass\tsymbol\tsymbol_evidence\tdeclaration\tevidence\n'

# The first poisoning: an exact caller in a unit the round does not touch names the callee
# 0x0045f4c2 on one real class; the round's function declares it on another, and the symbol-table
# sync writes that one as the callee's row.
CALLER, NEWS, CALLEE = 0x004d375b, 0x004bd2f0, 0x0045f4c2
CALLER_NAMES = '?vfunction42_for_tVisGroup@tVarButtonGroup@@QAEXXZ'
ROW_SYMBOL = '?fn_0045f4c2@tVisObject@@QAEXXZ'
# The second: the round's unit defines a destructor under the original's symbol, which the
# table places at an address no claim in the unit covers.
DELETING, DTOR = 0x00592297, 0x005922b3
DTOR_SYMBOL = '??1tCreateAICharacter@nAsyncCharacterProcedures@@UAE@XZ'


class Index(FakeIndex):
    def __init__(self, functions):
        super().__init__()
        self.by_address = {a: types.SimpleNamespace(address=a, name=n, size=16, mangled=None)
                           for a, n in functions.items()}

    def resolve(self, i):
        return self.by_address[int(i, 16) if isinstance(i, str) else i]


def reloc(symbol, target):
    return dict(offset=0x13, type='REL32', symbol=symbol, exe_address=f'0x{target:08x}',
                status='ok', detail='', file_local=False)


def result(address, unit, symbol, relocs=(), **kw):
    r = dict(address=f'0x{address:08x}', name=f'fn_{address:08x}', unit=unit, score=100.0,
             exact=True, symbol=symbol, size=16, rebuilt_size=16, error=None, found_by='symbol',
             relocs=list(relocs), strict=True, first_diff=None, objdiff_rewrites=0,
             diff_rows=[], diff_count=0, side_by_side='diff.txt')
    r.update(kw)
    return r


@pytest.fixture
def tree(tmp_path, monkeypatch):
    """Two units, each with one recorded exact claim; the compile writes each unit's object and
    the build key `keys` names, and the scorer returns `results` and counts its calls."""
    monkeypatch.setenv('HARNESS_NO_CACHE', '0')
    twoclasses.tool()               # the table's rules, loaded from the real tools/ first
    game = tmp_path / 'op'
    game.mkdir()
    units = {'caller.cpp': CALLER, 'news.cpp': NEWS}
    entries = {}
    for name, a in units.items():
        (game / name).write_text(f'// FUNCTION: STARFLEETOP 0x{a:08x}\nvoid f()\n{{\n}}\n')
        entries[f'0x{a:08x}'] = dict(name=f'fn_{a:08x}', symbol=f'?fn_{a:08x}@@YAXXZ', unit=name,
                                     size=16, score=100.0, exact=True, recorded='2026-11-01')
    (game / 'UNITS.tsv').write_text('unit\tfirst\tlast\n')
    for name, value in (('SRC_ROOT', game), ('UNITS_TSV', game / 'UNITS.tsv'),
                        ('MATCHED_SET', tmp_path / 'matched_set.json'),
                        ('BOUNDARIES', tmp_path / 'boundary_errors.tsv'),
                        ('RELEASED', tmp_path / 'released.tsv'), ('BUILD', tmp_path / 'build'),
                        ('SYMBOL_TABLE', tmp_path / 'table.tsv'), ('REPO', tmp_path)):
        monkeypatch.setattr(paths, name, str(value))
    for name in ('RELOC_BASELINE', 'OBJECT_BASELINE', 'EXE_COPY_BASELINE'):
        monkeypatch.setattr(verify, name, str(tmp_path / f'{name}.tsv'))
    matched.save(paths.MATCHED_SET, {'version': 1, 'functions': entries})
    (tmp_path / 'table.tsv').write_text(TABLE_HEAD)
    monkeypatch.setattr(twoclasses, 'known_names',
                        lambda: {'tVisObject', 'tVarButtonGroup', 'tCreateAICharacter'})
    monkeypatch.setattr(funcs, 'FunctionIndex', lambda *a: Index(
        {CALLER: 'tVarButtonGroup::fn', NEWS: 'tListBox::vfunction66', DELETING: 'dtor',
         DTOR: 'tCreateAICharacter::~tCreateAICharacter'}))
    monkeypatch.setattr(verify, 'check_exe', lambda rep: types.SimpleNamespace(sha256='e' * 64))
    monkeypatch.setattr(verify, 'report_exe_copies', lambda rep, exe, index: None)
    monkeypatch.setattr(verify, 'report_renamed_exact', lambda rep: None)
    monkeypatch.setattr(source, 'unit_profile',
                        lambda cfg, root, path: (path.rsplit('/', 1)[-1], {'name': 'test'}))
    state = dict(keys={'caller.cpp': 'k1', 'news.cpp': 'k1'}, calls=[],
                 sections={'caller.cpp': [], 'news.cpp': []},
                 results={'caller.cpp': [result(CALLER, 'caller.cpp', '?fn_004d375b@@YAXXZ',
                                                [reloc(CALLER_NAMES, CALLEE)])],
                          'news.cpp': [result(NEWS, 'news.cpp', '?fn_004bd2f0@@YAXXZ')]})

    def compile_unit(path, profile, src_root, build_root=None, cl=None):
        name = path.rsplit('/', 1)[-1]
        out = tmp_path / 'build' / name
        out.mkdir(parents=True, exist_ok=True)
        (out / 'build.key').write_text(state['keys'][name] + '\n')
        obj = out / 'u.obj'
        obj.write_bytes(make_obj(state['sections'][name] or
                                 [(f'?pad_{name[0]}@@YAXXZ', b'\xc3', CODE, 2, [])]))
        return dict(ok=True, rc=0, obj=str(obj), listing=None, log='', secs=0.0,
                    out_dir=str(out), cached=True)

    def score_function(fn, unit, build, exe, index, symbol_hint=None, recorded=None,
                       table_symbol=None):
        state['calls'].append(unit['rel'])
        found = [r for r in state['results'][unit['rel']] if r['address'] == f'0x{fn.address:08x}']
        return json.loads(json.dumps(found[0]))

    monkeypatch.setattr(source, 'compile_unit', compile_unit)
    monkeypatch.setattr(verify, 'score_function', score_function)
    return state


def add_row(address, symbol, evidence):
    with open(paths.SYMBOL_TABLE, 'a') as f:
        f.write(f'0x{address:08x}\tfunction\tfn_{address:08x}\t\t{symbol}\t{evidence}\t\tnone\n')


def errors(rep):
    return [x for x in rep.lines if x.startswith('ERROR')]


def test_a_reuse_run_scores_only_the_units_whose_key_changed(tree):
    first = verify.run([], check_all=True, jobs=1)
    assert not first.failed and tree['calls'] == ['caller.cpp', 'news.cpp']
    del tree['calls'][:]
    tree['keys']['news.cpp'] = 'k2'                       # the round edited news.cpp
    again = verify.run([], check_all=True, jobs=1, reuse=True)
    assert tree['calls'] == ['news.cpp']
    assert not again.failed
    assert sorted(r['address'] for r in again.results) == ['0x004bd2f0', '0x004d375b']
    assert 'OK    build caller.cpp (unchanged, not rebuilt, scores reused, profile test)' in again.lines
    assert 'INFO  1 of 2 units unchanged since a full or scoped --all: their scores were reused, ' \
           'not scored again (--reuse)' in again.lines


def test_a_run_without_reuse_scores_every_unit_as_before(tree):
    verify.run([], check_all=True, jobs=1)
    del tree['calls'][:]
    rep = verify.run([], check_all=True, jobs=1)
    assert tree['calls'] == ['caller.cpp', 'news.cpp']
    assert not any('scores reused' in x or 'reused, not scored' in x for x in rep.lines)


def test_with_the_caches_off_reuse_scores_everything(tree, monkeypatch):
    verify.run([], check_all=True, jobs=1)
    monkeypatch.setenv('HARNESS_NO_CACHE', '1')
    del tree['calls'][:]
    verify.run([], check_all=True, jobs=1, reuse=True)
    assert tree['calls'] == ['caller.cpp', 'news.cpp']


def test_a_changed_claim_row_or_matched_entry_scores_the_unit_again(tree):
    verify.run([], check_all=True, jobs=1)
    del tree['calls'][:]
    add_row(CALLER, '?fn_004d375b@@YAXXZ', 'claim')
    verify.run([], check_all=True, jobs=1, reuse=True)
    assert tree['calls'] == ['caller.cpp']


def test_the_callee_row_poisoning_is_caught_in_the_round_that_writes_the_row(tree):
    verify.run([], check_all=True, jobs=1)                # the green check before the round
    del tree['calls'][:]
    # The round: the session's unit changes and declares the callee on tVisObject; the sync
    # writes that row. The caller's unit is not touched, so its results are reused.
    tree['keys']['news.cpp'] = 'k2'
    tree['results']['news.cpp'] = [result(NEWS, 'news.cpp', '?fn_004bd2f0@@YAXXZ',
                                          [reloc(ROW_SYMBOL, CALLEE)])]
    add_row(CALLEE, ROW_SYMBOL, 'add')
    rep = verify.run([], check_all=True, jobs=1, reuse=True)
    assert tree['calls'] == ['news.cpp']
    assert rep.failed
    found = [x for x in errors(rep) if '(two-classes)' in x]
    assert len(found) == 1
    assert found[0].startswith(
        'ERROR 0x004d375b relocation +0x13 names '
        '?vfunction42_for_tVisGroup@tVarButtonGroup@@QAEXXZ on tVarButtonGroup, but 0x0045f4c2 '
        'is ?fn_0045f4c2@tVisObject@@QAEXXZ on tVisObject (the symbol table): one function on '
        'two real classes (two-classes)')
    # a full run of the same tree says the same
    full = verify.run([], check_all=True, jobs=1)
    assert errors(full) == errors(rep)


def test_the_unclaimed_destructor_poisoning_is_caught_in_the_round_that_adds_the_body(tree):
    add_row(DTOR, DTOR_SYMBOL, 'mangled')
    verify.run([], check_all=True, jobs=1)
    del tree['calls'][:]
    # The round: news.cpp now claims the deleting destructor and defines the destructor's body
    # under the original's symbol, which nothing in the unit claims.
    entries = matched.load(paths.MATCHED_SET)
    del entries['functions']['0x004bd2f0']
    entries['functions']['0x00592297'] = dict(name='dtor', symbol='??_GtCreateAICharacter@@UAEPAXI@Z',
                                              unit='news.cpp', size=16, score=100.0, exact=True,
                                              recorded='2026-11-02')
    matched.save(paths.MATCHED_SET, entries)
    with open(f'{paths.SRC_ROOT}/news.cpp', 'w') as f:
        f.write('// FUNCTION: STARFLEETOP 0x00592297\nvoid g()\n{\n}\n')
    tree['keys']['news.cpp'] = 'k2'
    tree['sections']['news.cpp'] = [('??_GtCreateAICharacter@@UAEPAXI@Z', b'\xc3', CODE, 1, []),
                                     (DTOR_SYMBOL, b'\xc3', CODE, 1, [])]
    tree['results']['news.cpp'] = [result(DELETING, 'news.cpp', '??_GtCreateAICharacter@@UAEPAXI@Z')]
    rep = verify.run([], check_all=True, jobs=1, reuse=True)
    assert tree['calls'] == ['news.cpp']
    assert rep.failed
    assert [x for x in errors(rep) if 'is defined here' in x] == [
        f'ERROR news.cpp: {DTOR_SYMBOL} is defined here, and the symbol table places it at '
        '0x005922b3, but no // FUNCTION: claim in this unit covers that address, so the body is '
        "not held to the original's bytes while it carries the original's symbol: claim the "
        "function as a real attempt at the original's code, remove the body, or give it a "
        "placeholder name (not the original's symbol)"]


def test_a_callee_row_changed_by_another_unit_rescores_a_reused_caller(tree, monkeypatch):
    # The caller's relocation names KNOWN_AT's SDK symbol at NEWS: target._check accepts it only
    # while news.cpp's claim of NEWS, with that symbol in its claim row, is credited
    # (funcs.add_claims). The scorer stand-in decides the status the way target._check does.
    known_sym, known_at = '?callee@tPanel@@QAEXXZ', 0x00401000

    class Credited(Index):
        def __init__(self, functions):
            super().__init__(functions)
            self.known = {known_sym: {known_at}}
            self.names_at = {known_at: {known_sym}}
        add_claims = ADD_CLAIMS

    monkeypatch.setattr(funcs, 'FunctionIndex', lambda *a: Credited(
        {CALLER: 'tVarButtonGroup::fn', NEWS: 'tListBox::vfunction66'}))

    def score_function(fn, unit, build, exe, index, symbol_hint=None, recorded=None,
                       table_symbol=None):
        tree['calls'].append(unit['rel'])
        res = json.loads(json.dumps([r for r in tree['results'][unit['rel']]
                                     if r['address'] == f'0x{fn.address:08x}'][0]))
        for r in res['relocs']:
            if NEWS in index.claimed.get(r['symbol'], ()):
                r.update(status='ok', detail='claimed address')
            else:
                r.update(status='mismatch', detail=f'known at 0x{known_at:08x}')
                res.update(exact=False, strict=False)
        return res

    monkeypatch.setattr(verify, 'score_function', score_function)
    tree['results']['caller.cpp'] = [result(CALLER, 'caller.cpp', '?fn_004d375b@@YAXXZ',
                                            [reloc(known_sym, NEWS)])]
    tree['results']['news.cpp'] = [result(NEWS, 'news.cpp', known_sym)]
    entries = matched.load(paths.MATCHED_SET)
    entries['functions']['0x004bd2f0']['symbol'] = known_sym
    matched.save(paths.MATCHED_SET, entries)
    add_row(NEWS, known_sym, 'claim')
    first = verify.run([], check_all=True, jobs=1)
    assert [r['exact'] for r in first.results] == [True, True] and not first.failed, first.lines
    del tree['calls'][:]
    # The round edits news.cpp and its claim row names another symbol: the claim no longer
    # credits NEWS to the caller's relocation. caller.cpp is not touched.
    tree['keys']['news.cpp'] = 'k2'
    tree['results']['news.cpp'] = [result(NEWS, 'news.cpp', '?fn_004bd2f0@@YAXXZ')]
    with open(paths.SYMBOL_TABLE, 'w') as f:
        f.write(TABLE_HEAD)
    add_row(NEWS, '?fn_004bd2f0@@YAXXZ', 'claim')
    scoped = verify.run([], check_all=True, jobs=1, reuse=True)
    assert tree['calls'] == ['caller.cpp', 'news.cpp']   # the caller is scored, not reused
    caller = [r for r in scoped.results if r['address'] == '0x004d375b'][0]
    assert caller['relocs'][0]['status'] == 'mismatch' and not caller['exact']
    assert scoped.regressions == [CALLER]
    monkeypatch.setenv('HARNESS_NO_CACHE', '1')
    full = verify.run([], check_all=True, jobs=1)
    assert errors(full) == errors(scoped) and full.regressions == scoped.regressions


def test_claim_credits_names_only_the_symbols_asked_for():
    index = types.SimpleNamespace(claimed={'?b@@YAXXZ': {0x20, 0x10}, '?a@@YAXXZ': {0x30},
                                           '?gone@@YAXXZ': set()})
    assert verify.claim_credits(index) == '[["?a@@YAXXZ", [48]], ["?b@@YAXXZ", [16, 32]]]'
    assert verify.claim_credits(index, {'?b@@YAXXZ': 1}) == '[["?b@@YAXXZ", [16, 32]]]'
    assert verify.claim_credits(index, {'?c@@YAXXZ': 1}) == ''
    assert verify.claim_credits(types.SimpleNamespace()) == ''


def test_a_unit_with_an_error_is_not_kept_but_a_released_function_that_never_finishes_is(tree):
    tree['results']['news.cpp'] = [dict(address='0x004bd2f0', name='x', unit='news.cpp',
                                        score=0.0, exact=False, symbol='?x@@YAXXZ', size=16,
                                        error='objdiff failed: disk full')]
    verify.run([], check_all=True, jobs=1)
    del tree['calls'][:]
    verify.run([], check_all=True, jobs=1, reuse=True)
    assert tree['calls'] == ['news.cpp']                  # scored again: the error may pass
    with open(paths.RELEASED, 'w') as f:
        f.write('address\tdate\treason\n0x004bd2f0\t2026-11-26\tobjdiff does not finish\n')
    tree['results']['news.cpp'][0].update(error='objdiff failed: objdiff did not finish in 300 s',
                                          not_scored=True)
    verify.run([], check_all=True, jobs=1)
    del tree['calls'][:]
    verify.run([], check_all=True, jobs=1, reuse=True)
    assert tree['calls'] == []


def test_keepable_reads_the_released_list():
    timeout = dict(address='0x00401000', error='objdiff did not finish', not_scored=True)
    assert verify.keepable([dict(address='0x00401000', error=None)])
    assert not verify.keepable([timeout])
    assert verify.keepable([timeout], {'0x00401000': ('2026-11-26', 'never finishes')})
    assert not verify.keepable([dict(timeout, relocs=[])], {'0x00401000': ('d', 'r')})


def test_reuse_is_refused_outside_a_checking_all_run():
    for argv in (['0x00401000', '--reuse'], ['--all', '--reuse', '--record'],
                 ['--all', '--rescore', 'units.txt']):
        with pytest.raises(SystemExit):
            verify.main(argv)


def test_rescore_scores_the_units_it_names_again_whatever_the_cache_holds(tree):
    verify.run([], check_all=True, jobs=1)
    del tree['calls'][:]
    rep = verify.run([], check_all=True, jobs=1, reuse=True, rescore={'caller.cpp'})
    assert tree['calls'] == ['caller.cpp']
    assert not rep.failed
    assert 'INFO  1 units scored again whatever the cache holds: the round\'s own and those that ' \
           'read a header it changed (--rescore)' in rep.lines
    del tree['calls'][:]
    verify.run([], check_all=True, jobs=1, reuse=True, rescore=set())
    assert tree['calls'] == []


def test_reuse_with_a_base_reuses_for_the_same_bar_and_scores_again_for_a_higher_one(tree):
    data = matched.load(paths.MATCHED_SET)
    data['functions']['0x004bd2f0'].update(score=90.0, exact=False)
    matched.save(paths.MATCHED_SET, data)
    tree['results']['news.cpp'][0].update(score=90.0, exact=False)
    verify.run([], check_all=True, jobs=1)
    del tree['calls'][:]
    same = json.loads(json.dumps(data))
    rep = verify.run([], check_all=True, jobs=1, reuse=True, base=(same, 'base'))
    assert tree['calls'] == [] and rep.regressions == [] and not rep.failed
    higher = json.loads(json.dumps(data))
    higher['functions']['0x004bd2f0'].update(score=95.0)
    rep = verify.run([], check_all=True, jobs=1, reuse=True, base=(higher, 'base'))
    assert tree['calls'] == ['news.cpp']
    plain = verify.run([], check_all=True, jobs=1, base=(higher, 'base'))
    assert set(rep.regressions) == {NEWS} and rep.regressions == plain.regressions
    assert errors(rep) == errors(plain)


def test_the_unit_key_needs_a_build_key_and_the_exe(tmp_path, monkeypatch):
    monkeypatch.setenv('HARNESS_NO_CACHE', '0')
    assert cache.unit_key(str(tmp_path), 'e' * 64, 'sig') is None     # no build.key
    (tmp_path / 'build.key').write_text('abc\n')
    assert cache.unit_key(str(tmp_path), None, 'sig') is None
    a = cache.unit_key(str(tmp_path), 'e' * 64, 'sig')
    assert a and a != cache.unit_key(str(tmp_path), 'e' * 64, 'other')
    (tmp_path / 'build.key').write_text('abd\n')
    assert a != cache.unit_key(str(tmp_path), 'e' * 64, 'sig')
    monkeypatch.setenv('HARNESS_NO_CACHE', '1')
    assert cache.unit_key(str(tmp_path), 'e' * 64, 'sig') is None
