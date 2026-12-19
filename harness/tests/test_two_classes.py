"""Under --all, an exact function's relocation that places its target on another real class than
the symbol table (or the claim) does is an error; a stand-in on either side, a folded target and
a baselined break are not. Classes, symbols and headers are invented."""
import struct

import pytest

from conftest import FakeIndex, make_pe
from harness.lib import coff, funcs, paths, symtab, target, twoclasses, verify

FN, CALLEE = 0x401000, 0x401200
TABLE_SYM = '?fn_00401200@tTestPanel@@QAEXXZ'      # what the table has at CALLEE
OTHER_REAL = '?fn_00401200@tTestShip@@QAEXXZ'      # a caller's declaration on another real class
STANDIN = '?fn_00401200@tObject_00401100@@QAEXXZ'  # a caller's invented class
HEADER = 'op/unsorted/tTestPanel.h'


@pytest.fixture(autouse=True)
def _tree(monkeypatch, tmp_path):
    """A build folder, a source tree with one header, and the evidence's class names."""
    twoclasses.tool()               # the table's rules, loaded from the real tools/ first
    monkeypatch.setattr(paths, 'BUILD', str(tmp_path / 'build'))
    monkeypatch.setattr(paths, 'REPO', str(tmp_path))
    (tmp_path / 'op' / 'unsorted').mkdir(parents=True)
    (tmp_path / HEADER).write_text('class tTestPanel\n{\npublic:\n\tvoid fn_00401200();\n};\n')
    monkeypatch.setattr(twoclasses, 'known_names', lambda: {'tTestPanel', 'tTestShip'})


def caller_naming(symbol):
    """An exact function whose one call names `symbol` and reaches CALLEE in the exe."""
    obj = coff.CoffObject(coff.write_object(bytes.fromhex('e800000000c3'), '?f@@YAXXZ',
                                            [(1, symbol, coff.REL_REL32)]))
    code = b'\xe8' + struct.pack('<I', CALLEE - (FN + 5)) + b'\xc3'
    exe = coff.PeImage(make_pe(code + b'\xcc' * 32))
    t = target.build(FN, 6, obj, '?f@@YAXXZ', exe, FakeIndex())
    assert t['strict']
    return dict(address='0x00401000', unit='a.cpp', exact=True, symbol='?f@@YAXXZ',
                relocs=[r.as_dict() for r in t['relocs']])


def run(symbol, table_symbol=TABLE_SYM, evidence=None, baseline=(), check_all=True):
    rep = verify.Report()
    rep.results = [caller_naming(symbol)]
    rep.objects = {}
    verify.report_table_breaks(rep, {}, {'0x00401200': (table_symbol, 'add')}, check_all,
                               {'0x00401000'}, evidence or FakeIndex(), list(baseline))
    return rep


def errors(rep):
    return [line for line in rep.lines if line.startswith('ERROR')]


def test_a_function_on_two_different_real_classes_fails_under_all():
    rep = run(OTHER_REAL)
    assert rep.failed
    assert errors(rep) == [
        'ERROR 0x00401000 relocation +0x1 names ?fn_00401200@tTestShip@@QAEXXZ on tTestShip, '
        'but 0x00401200 is ?fn_00401200@tTestPanel@@QAEXXZ on tTestPanel (the symbol table): one '
        'function on two real classes (two-classes); fix it in this pull request: if tTestPanel '
        'is right, call it through the declaration in op/unsorted/tTestPanel.h (include it, cast '
        'if needed) instead of a local one; if tTestShip is right, correct the table: python3 '
        "tools/symbols.py replace 0x00401200 '?fn_00401200@tTestShip@@QAEXXZ' --reason \"<why>\""]


def test_without_a_declaring_header_the_message_says_so(tmp_path):
    (tmp_path / HEADER).write_text('class tTestPanel\n{\n};\n')    # declares the class only
    line = errors(run(OTHER_REAL))[0]
    assert ('if tTestPanel is right, declare the callee on tTestPanel (no header under op/ '
            'declares it yet)') in line


def test_a_single_function_run_keeps_its_old_rules():
    rep = run(OTHER_REAL, check_all=False)
    assert errors(rep) == [] and not rep.failed


def test_a_real_class_against_a_stand_in_is_not_an_error():
    assert not run(STANDIN).failed                                    # the caller's is invented
    assert not run(OTHER_REAL, table_symbol=STANDIN).failed           # the table's is invented
    assert not run('?fn_00401200@tUnknownGuess@@QAEXXZ').failed       # a t-class nothing knows
    assert not run('?fn_00401200@fn_00401100_Owner@@QAEXXZ').failed   # fn_<address>_<Word>


def test_two_stand_ins_are_not_an_error():
    rep = run(STANDIN, table_symbol='?fn_00401200@c_00401100@@QAEXXZ')
    assert not rep.failed and errors(rep) == []


def test_a_free_function_and_a_signature_difference_are_not_an_error():
    assert not run('?fn_00401200@@YAXXZ').failed                      # no class on one side
    assert not run('?fn_00401200@tTestPanel@@QAEXH@Z').failed         # same class, other arguments


def test_a_folded_target_is_not_an_error():
    evidence = FakeIndex(known={OTHER_REAL: [CALLEE], TABLE_SYM: [CALLEE]})
    rep = run(OTHER_REAL, evidence=evidence)
    assert [b['class'] for b in rep.table_breaks] == ['folded']
    assert not rep.failed and errors(rep) == []


def test_a_baselined_break_is_tolerated_and_a_stale_row_is_reported():
    row = dict(function='0x00401000', offset=0x40, symbol=OTHER_REAL, target='0x00401200',
               claimed=TABLE_SYM)
    rep = run(OTHER_REAL, baseline=[row])
    assert not rep.failed and errors(rep) == []
    assert rep.lines[-1] == ('INFO  1 relocations place an unclaimed function on another real '
                             f'class than the symbol table, as {verify._shown(verify.RELOC_BASELINE)} '
                             'lists')
    rep = run(STANDIN, baseline=[dict(row, symbol=STANDIN)])         # no longer two real classes
    assert rep.lines[-1].endswith('which no longer places an unclaimed function on two real '
                                  'classes: remove the row')


def test_a_stale_row_is_reported_when_the_table_has_no_unclaimed_target():
    row = dict(function='0x00401000', offset=0x40, symbol=OTHER_REAL, target='0x00401200',
               claimed=TABLE_SYM)
    rep = verify.Report()
    rep.results = [caller_naming(OTHER_REAL)]
    rep.objects = {}
    verify.report_table_breaks(rep, {}, {}, True, {'0x00401000'}, FakeIndex(), [row])
    assert rep.table_breaks == [] and not rep.failed
    assert rep.lines == [
        f'WARN  {verify._shown(verify.RELOC_BASELINE)} lists 0x00401000 +0x40 {OTHER_REAL} -> '
        '0x00401200, which no longer places an unclaimed function on two real classes: remove '
        'the row']
    rep.lines = []
    verify.report_table_breaks(rep, {'0x00401200': 'b.cpp'}, {}, True, {'0x00401000'},
                               FakeIndex(), [row])
    assert rep.lines == []                                             # a claimed target: not this check's


def test_a_claimed_target_on_two_real_classes_fails_too():
    rep = verify.Report()
    rep.results = [caller_naming(OTHER_REAL),
                   dict(address='0x00401200', unit='b.cpp', exact=True, symbol=TABLE_SYM, relocs=[])]
    rep.objects = {}
    verify.report_claim_symbols(rep, {'version': 1, 'functions': {}}, [], True, None, FakeIndex())
    assert rep.failed
    assert errors(rep)[0].endswith('if tTestShip is right, the claim at 0x00401200 is on the '
                                   'wrong class: move it there')
    rep.lines, rep.failed = [], False
    verify.report_claim_symbols(rep, {'version': 1, 'functions': {}}, [], False, None, FakeIndex())
    assert not rep.failed                                              # --all only


def test_the_real_test_reuses_the_harness_stand_in_patterns():
    known = {'tTestPanel'}
    assert twoclasses.is_real('tTestPanel', known)
    assert twoclasses.is_real('nOuter::tTestPanel', known)
    for name in ('tObject_0042496f', 'tObject_00421939_ship', 'fn_00616700_Provider',
                 'c_tButton_Field74', 'c_00546027', 'vfunction33', 'tNotKnown', 'x_deadbeef',
                 'tTestPanel::tObject_00401000'):
        assert not twoclasses.is_real(name, known), name
    assert not twoclasses.is_real('', known)
    assert twoclasses.is_standin('tPanel12345678', {'tPanel12345678'})   # documented false negative


def folded_index(tmp_path, *folded_symbols):
    """The evidence after the symbol table's folded rows are read (symtab.load_folded and
    FunctionIndex.add_folded, as verify.run does)."""
    rows = ['address\tkind\tname\tclass\tsymbol\tsymbol_evidence\tdeclaration\tevidence',
            f'0x00401200\tfunction\tfn_00401200\ttTestPanel\t{TABLE_SYM}\tadd\t\tnone']
    rows += [f'0x00401200\tfolded\tfn_00401200\t\t{s}\tadd\t\tnone' for s in folded_symbols]
    path = tmp_path / 'T.tsv'
    path.write_text('\n'.join(rows) + '\n')
    folded = symtab.load_folded(str(path))
    assert folded == ({0x401200: {TABLE_SYM, *folded_symbols}} if folded_symbols else {})
    index = FakeIndex()
    funcs.FunctionIndex.add_folded(index, folded)
    return index


def test_a_folded_row_naming_the_relocations_symbol_makes_the_break_folded(tmp_path):
    rep = run(OTHER_REAL, evidence=folded_index(tmp_path, OTHER_REAL))
    assert [b['class'] for b in rep.table_breaks] == ['folded']
    assert not rep.failed and errors(rep) == []


def test_a_folded_row_wins_over_a_copy_in_another_object(tmp_path, monkeypatch):
    # an implicit destructor is emitted in every object that uses it, so another unit has a copy
    monkeypatch.setattr(verify, 'defined_symbols', lambda objects: {OTHER_REAL: {'b.cpp'}})
    rep = run(OTHER_REAL, evidence=folded_index(tmp_path, OTHER_REAL))
    assert [b['class'] for b in rep.table_breaks] == ['folded']
    assert not rep.failed and errors(rep) == []
    rep = run(OTHER_REAL, evidence=folded_index(tmp_path))
    assert [b['class'] for b in rep.table_breaks] == ['other-object'] and rep.failed


def test_a_folded_row_naming_another_symbol_changes_nothing(tmp_path):
    for evidence in (folded_index(tmp_path, '?fn_00401200@tTestBig@@QAEXXZ'), folded_index(tmp_path)):
        rep = run(OTHER_REAL, evidence=evidence)
        assert [b['class'] for b in rep.table_breaks] == ['stand-in']
        assert rep.failed and 'two-classes' in errors(rep)[0]


def test_folded_names_are_not_evidence_for_scoring(tmp_path):
    # a caller's stand-in name at a folded address stays a stand-in, not a wrong function
    index = folded_index(tmp_path, OTHER_REAL)
    assert not getattr(index, 'known', {}) and not getattr(index, 'names_at', {})
    rep = run('?fn_00401200@tObject_00401200@@QAEXXZ', evidence=index)
    assert [b['class'] for b in rep.table_breaks] == ['stand-in'] and not rep.failed
