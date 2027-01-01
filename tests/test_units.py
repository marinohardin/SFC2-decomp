"""Tests for tools/units.py and the committed unit map (op/UNITS.tsv, op/, harness/units.json).

The fixture tests use invented functions; their expected rows are worked out by hand in the
comments. The committed-map tests read only committed files. One test regenerates the map from the
real evidence and is skipped where the SDK is absent.
"""
import bisect
import csv
import importlib.util
import json
import os
import pathlib
import re
import struct

import pytest

ROOT = pathlib.Path(__file__).resolve().parents[1]


def _load():
    spec = importlib.util.spec_from_file_location('units', ROOT / 'tools/units.py')
    mod = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(mod)
    return mod


units = _load()

HEADER = ('address,size,name,mangled,demangled,name_source,translation_unit,tu_evidence,headers,'
          'is_library,library,kind,tags\n')
SHIP = r'F:\Projects\Taldren\Projects\SFC2_5\Source\ship\TestShip.cpp'
SHIP_CASE = r'F:\Projects\Taldren\Projects\SFC2_5\Source\Ship\TestShip.cpp'
FIXTURE = HEADER + '\n'.join([
    # 0-3: two assert-path anchors with an unnamed function between them, then an EH funclet
    # directly after: Source/ship/TestShip.cpp, 4 functions ("ship" outvotes "Ship" 2 to 1).
    f'00401000,16,tTestShip::mFire,,,rtti-class-recovery,{SHIP},assert-path,,0,,function,',
    '00401100,16,FUN_00401100,,,default,,,,0,,function,',
    f'00401200,16,tTestShip::mStop,,,rtti-class-recovery,{SHIP},assert-path,,0,,function,',
    '00401300,16,Unwind@00401300,,,eh-analyzer,,,,0,,eh-funclet,',
    # 4-6: a class run; the relative assertion path in the middle is inlined code, not a unit:
    # unsorted/tTestHull.cpp, 3 functions.
    '00401400,16,tTestHull::mRepair,,,rtti-class-recovery,,,,0,,function,',
    r'00401500,16,FUN_00401500,,,default,..\Common\DataStore\DataStoreBuffer.cpp,assert-path,,0,,function,',
    '00401600,16,tTestHull::mPatch,,,rtti-class-recovery,,,,0,,function,',
    # 7: nothing known: unsorted/fn_00401000.cpp.
    '00401700,16,FUN_00401700,,,default,,,,0,,function,',
    # 8-10: two sdk-member anchors; the stray TestShip anchor between them is TestShip's smaller
    # run (1 against 2), so it is dropped and the function filled: Common/TestTimer.cpp, 3
    # functions, with its header from the headers column.
    r'00402010,16,FUN_00402010,,,sdklib-exact,,,..\..\Common\TestTimer.h,0,,function,',
    f'00402020,16,tTestShip::mStray,,,rtti-class-recovery,{SHIP_CASE},assert-path,,0,,function,',
    '00402030,16,FUN_00402030,,,sdklib-exact,,,,0,,function,',
    # 11: a library function: no class, so the page: unsorted/fn_00402000.cpp.
    '00402040,16,_teststrlen,,,ghidra-fid-vs,,,,1,crt,function,',
    # 12-14: a new page; tTestHull's second run (1 against 3) is dropped and a thunk has no
    # class: unsorted/fn_00403000.cpp, 3 functions.
    '00403000,16,FUN_00403000,,,default,,,,0,,function,',
    '00403100,16,tTestHull::mLate,,,rtti-class-recovery,,,,0,,function,',
    '00403200,5,tTestHull::~tTestHull,,,default,,,,0,,thunk,',
    # 15-17: a class run splits a page: fn_00404000.cpp, unsorted/tTestDock.cpp, then the
    # page's second run is named by its first address: fn_00404200.cpp.
    '00404000,16,FUN_00404000,,,default,,,,0,,function,',
    '00404100,16,tTestDock::mOpen,,,rtti-class-recovery,,,,0,,function,',
    '00404200,16,FUN_00404200,,,default,,,,0,,function,',
]) + '\n'
SDK_UNITS = {0x00402010: {'Common/TestTimer.cpp'}, 0x00402030: {'Common/TestTimer.cpp'},
             # two units for one address is no evidence
             0x00401700: {'Common/TestA.cpp', 'Tiger/TestB.cpp'}}

EXPECTED = [
    ('Source/ship/TestShip.cpp', '0x00401000', '0x00401300', 4, 'assert-path', ''),
    ('unsorted/tTestHull.cpp', '0x00401400', '0x00401600', 3, 'class', ''),
    ('unsorted/fn_00401000.cpp', '0x00401700', '0x00401700', 1, 'page', ''),
    ('Common/TestTimer.cpp', '0x00402010', '0x00402030', 3, 'sdk-member', 'Common/TestTimer.h'),
    ('unsorted/fn_00402000.cpp', '0x00402040', '0x00402040', 1, 'page', ''),
    ('unsorted/fn_00403000.cpp', '0x00403000', '0x00403200', 3, 'page', ''),
    ('unsorted/fn_00404000.cpp', '0x00404000', '0x00404000', 1, 'page', ''),
    ('unsorted/tTestDock.cpp', '0x00404100', '0x00404100', 1, 'class', ''),
    ('unsorted/fn_00404200.cpp', '0x00404200', '0x00404200', 1, 'page', ''),
]


def _fixture_fns(tmp_path):
    p = tmp_path / 'functions.csv'
    p.write_text(FIXTURE)
    return units.read_functions(str(p))


def _rows(tmp_path):
    return units.build(_fixture_fns(tmp_path), SDK_UNITS)


# --- the rules, on the fixture ----------------------------------------------------------------

def test_fixture_map_follows_the_evidence_rules(tmp_path):
    got = [(r['unit'], r['first'], r['last'], r['functions'], r['evidence'], r['header'])
           for r in _rows(tmp_path)]
    assert got == EXPECTED
    assert {r['profile'] for r in _rows(tmp_path)} == {'game-release'}   # all below 0x0060f600


def test_a_game_copy_of_a_library_class_is_no_class_evidence(tmp_path):
    p = tmp_path / 'functions.csv'
    p.write_text(HEADER + '\n'.join([
        '00405000,16,FUN_00405000,,,default,,,,0,,function,',
        '00405100,16,tTestLock::Enter,,,game-copy,,,,0,,function,',
        '00405200,16,tTestLock::Leave,,,game-copy,,,,0,,function,',
        '00406000,16,tTestLock::Enter,,,sdk-fid,,,,0,,function,',
    ]) + '\n')
    got = [(r['unit'], r['first'], r['last'], r['functions'], r['evidence'])
           for r in units.build(units.read_functions(str(p)))]
    assert got == [
        ('unsorted/fn_00405000.cpp', '0x00405000', '0x00405200', 3, 'page'),
        ('unsorted/tTestLock.cpp', '0x00406000', '0x00406000', 1, 'class'),
    ]


DOCK = r'F:\Projects\Taldren\Projects\SFC2_5\Meta\Servers\TestDock.cpp'
RECORDED_FIXTURE = HEADER + '\n'.join([
    # a class run, then two assert-path anchors of TestDock.cpp, then a function of its own
    '00407000,16,tTestDock::tTestDock,,,rtti-class-recovery,,,,0,,function,',
    '00407100,16,tTestDock::~tTestDock,,,rtti-class-recovery,,,,0,,function,',
    f'00407200,16,FUN_00407200,,,default,{DOCK},assert-path,,0,,function,',
    f'00407300,16,FUN_00407300,,,default,{DOCK},assert-path,,0,,function,',
    '00407400,16,FUN_00407400,,,default,,,,0,,function,',
    '00407500,16,FUN_00407500,,,default,,,,0,,function,',
]) + '\n'


def test_recorded_evidence_joins_functions_to_a_unit_the_exe_names(tmp_path):
    p = tmp_path / 'functions.csv'
    p.write_text(RECORDED_FIXTURE)
    fns = units.read_functions(str(p))
    without = [(r['unit'], r['first'], r['last'], r['functions'], r['evidence'])
               for r in units.build(fns)]
    assert without == [
        ('unsorted/tTestDock.cpp', '0x00407000', '0x00407100', 2, 'class'),
        ('Meta/Servers/TestDock.cpp', '0x00407200', '0x00407300', 2, 'assert-path'),
        ('unsorted/fn_00407000.cpp', '0x00407400', '0x00407500', 2, 'page'),
    ]
    # One recorded anchor at each end is enough: the functions between anchors join the unit,
    # which keeps its assert-path label; the function after the last anchor stays a page.
    recorded = {0x00407000: 'Meta/Servers/TestDock.cpp', 0x00407400: 'Meta/Servers/TestDock.cpp'}
    got = [(r['unit'], r['first'], r['last'], r['functions'], r['evidence'])
           for r in units.build(fns, recorded=recorded)]
    assert got == [
        ('Meta/Servers/TestDock.cpp', '0x00407000', '0x00407400', 5, 'assert-path'),
        ('unsorted/fn_00407000.cpp', '0x00407500', '0x00407500', 1, 'page'),
    ]


def test_recorded_evidence_never_makes_a_unit_of_its_own(tmp_path):
    p = tmp_path / 'functions.csv'
    p.write_text(RECORDED_FIXTURE)
    fns = units.read_functions(str(p))
    with pytest.raises(ValueError, match='Meta/Servers/Other.cpp, which no other evidence'):
        units.build(fns, recorded={0x00407400: 'Meta/Servers/Other.cpp'})
    with pytest.raises(ValueError, match='0x00407050, which is no function'):
        units.build(fns, recorded={0x00407050: 'Meta/Servers/TestDock.cpp'})


def test_recorded_evidence_joins_functions_to_a_class_unit(tmp_path):
    # A class with a function of another class between two of its own. The class evidence alone
    # keeps the larger run (0x00409200, 0x00409300) and leaves 0x00409000 to a page.
    p = tmp_path / 'functions.csv'
    p.write_text(HEADER + '\n'.join([
        '00409000,16,tTestShadow::tTestShadow,,,rtti-class-recovery,,,,0,,function,',
        '00409100,16,tTestOther::Run,,,rtti-class-recovery,,,,0,,function,',
        '00409200,16,tTestShadow::Update,,,rtti-class-recovery,,,,0,,function,',
        '00409300,16,tTestShadow::Draw,,,rtti-class-recovery,,,,0,,function,',
    ]) + '\n')
    fns = units.read_functions(str(p))
    without = [(r['unit'], r['first'], r['last'], r['functions'], r['evidence'])
               for r in units.build(fns)]
    assert without == [
        ('unsorted/fn_00409000.cpp', '0x00409000', '0x00409000', 1, 'page'),
        ('unsorted/tTestOther.cpp', '0x00409100', '0x00409100', 1, 'class'),
        ('unsorted/tTestShadow.cpp', '0x00409200', '0x00409300', 2, 'class'),
    ]
    # Two recorded anchors name the class's unit: the function between them joins it, and the
    # unit keeps its class label.
    recorded = {0x00409000: 'unsorted/tTestShadow.cpp', 0x00409200: 'unsorted/tTestShadow.cpp'}
    got = [(r['unit'], r['first'], r['last'], r['functions'], r['evidence'])
           for r in units.build(fns, recorded=recorded)]
    assert got == [('unsorted/tTestShadow.cpp', '0x00409000', '0x00409300', 4, 'class')]
    with pytest.raises(ValueError, match='unsorted/tNoClass.cpp, which no other evidence'):
        units.build(fns, recorded={0x00409000: 'unsorted/tNoClass.cpp'})


def test_the_recorded_table_is_read_with_its_comments_and_checked(tmp_path):
    p = tmp_path / 'unit_evidence.tsv'
    p.write_text('# a note\naddress\tunit\treason\n'
                 '0x00407000\tMeta/Servers/TestDock.cpp\tcompiled with 0x00407200\n')
    assert units.read_recorded(str(p)) == {0x00407000: 'Meta/Servers/TestDock.cpp'}
    assert units.read_recorded(str(tmp_path / 'absent.tsv')) == {}
    p.write_text('address\tunit\treason\n'
                 '0x00407000\tMeta/Servers/TestDock.cpp\tone\n'
                 '0x00407000\tMeta/Servers/TestDock.cpp\ttwo\n')
    with pytest.raises(ValueError, match='listed twice'):
        units.read_recorded(str(p))
    p.write_text('address\tunit\treason\n0x00407000\tMeta/Servers/TestDock.cpp\t \n')
    with pytest.raises(ValueError, match='gives no reason'):
        units.read_recorded(str(p))


MARKED = HEADER + '\n'.join([
    # one page of unnamed functions with an object start at 0x0040a200; an EH funclet after it,
    # then the next page
    '0040a000,16,FUN_0040a000,,,default,,,,0,,function,',
    '0040a100,16,FUN_0040a100,,,default,,,,0,,function,',
    '0040a200,16,FUN_0040a200,,,default,,,,0,,function,',
    '0040a300,16,Unwind@0040a300,,,eh-analyzer,,,,0,,eh-funclet,',
    '0040a400,16,FUN_0040a400,,,default,,,,0,,function,',
    '0040b000,16,FUN_0040b000,,,default,,,,0,,function,',
]) + '\n'


def test_an_object_start_splits_a_page_and_labels_the_run_it_starts(tmp_path):
    p = tmp_path / 'functions.csv'
    p.write_text(MARKED)
    fns = units.read_functions(str(p))
    got = [(r['unit'], r['first'], r['last'], r['functions'], r['evidence'])
           for r in units.build(fns)]
    assert got == [
        ('unsorted/fn_0040A000.cpp', '0x0040a000', '0x0040a400', 5, 'page'),
        ('unsorted/fn_0040B000.cpp', '0x0040b000', '0x0040b000', 1, 'page'),
    ]
    # The first run keeps the page's name; the run the start opens is named by its first address,
    # the page rule for a page's later runs, and is labelled marker. A start at the first function
    # of a page labels that run and keeps its name.
    got = [(r['unit'], r['first'], r['last'], r['functions'], r['evidence'])
           for r in units.build(fns, starts={0x0040a200, 0x0040b000})]
    assert got == [
        ('unsorted/fn_0040A000.cpp', '0x0040a000', '0x0040a100', 2, 'page'),
        ('unsorted/fn_0040A200.cpp', '0x0040a200', '0x0040a400', 3, 'marker'),
        ('unsorted/fn_0040B000.cpp', '0x0040b000', '0x0040b000', 1, 'marker'),
    ]


def test_a_readable_name_replaces_the_address_and_nothing_else(tmp_path):
    p = tmp_path / 'functions.csv'
    p.write_text(MARKED)
    fns = units.read_functions(str(p))
    plain = units.build(fns, starts={0x0040a200})
    named = units.build(fns, starts={0x0040a200}, names={0x0040a200: 'unsorted/tTestDock.cpp'})
    assert [r['unit'] for r in named] == [
        'unsorted/fn_0040A000.cpp', 'unsorted/tTestDock.cpp', 'unsorted/fn_0040B000.cpp']
    assert [dict(r, unit='') for r in named] == [dict(r, unit='') for r in plain]


@pytest.mark.parametrize('names, message', [
    ({0x0040a100: 'unsorted/tTestDock.cpp'}, 'starts no marker or page unit'),
    ({0x0040a200: 'unsorted/fn_0040b000.cpp'}, 'names two units'),
    ({0x0040a200: 'Common/tTestDock.cpp'}, 'unsorted/<Class>.cpp'),
])
def test_a_wrong_readable_name_is_an_error(tmp_path, names, message):
    p = tmp_path / 'functions.csv'
    p.write_text(MARKED)
    with pytest.raises(ValueError, match=message):
        units.build(units.read_functions(str(p)), starts={0x0040a200}, names=names)


def test_one_readable_name_for_two_units_is_an_error(tmp_path):
    p = tmp_path / 'functions.csv'
    p.write_text(MARKED)
    with pytest.raises(ValueError, match='names two units'):
        units.build(units.read_functions(str(p)), starts={0x0040a200},
                    names={0x0040a200: 'unsorted/tTestDock.cpp', 0x0040b000: 'unsorted/ttestdock.cpp'})


def test_a_readable_name_of_a_unit_that_gains_evidence_is_an_error(tmp_path):
    p = tmp_path / 'functions.csv'
    p.write_text(MARKED.replace('0040a200,16,FUN_0040a200', '0040a200,16,tTestDock::mOpen'))
    with pytest.raises(ValueError, match='starts no marker or page unit'):
        units.build(units.read_functions(str(p)), starts={0x0040a200},
                    names={0x0040a200: 'unsorted/tTestDock.cpp'})


def test_every_readable_name_is_a_class_that_holds_half_of_its_unit():
    """Read from the committed tables, so a name that the symbols no longer support fails here."""
    def table(*path):
        with open(os.path.join(units.REPO, *path), encoding='latin1', newline='') as f:
            return [r.rstrip('\r\n').split('\t') for r in f if not r.startswith('#')]
    symbols = {r[0]: r for r in table('analysis', 'symbols', 'STARFLEETOP.tsv')}
    column = symbols['address'].index('symbol')
    ranges = {r['unit']: (int(r['first'], 16), int(r['last'], 16))
              for r in _laid_out(*_committed())}
    added = units.read_added()
    with open(units.FUNCTIONS_CSV, encoding='latin1', newline='') as f:
        functions = [(int(r['address'], 16), int(r['size'])) for r in csv.DictReader(f)
                     if r['kind'] != 'eh-funclet']
    wrong = []
    for _, unit, reason in table('analysis', 'results', 'unit_names.tsv')[1:]:
        cls = reason.split(' has ')[0]
        name = 'unsorted/' + cls.replace('::', '__')
        # `?name@Class@@` or `??0Class@@`, then a member's access letter: Y is a free function.
        scope = re.escape('@'.join(reversed(cls.split('::'))))
        member = re.compile(r'\?(?:\?(?:_[A-Z]|[0-9A-Z])|[A-Za-z_]\w*@)' + scope + '@@[A-XZ]')
        first, last = ranges[unit]
        held = [(a, size) for a, size in functions if first <= a <= last and a not in added]
        own = [(a, size) for a, size in held
               if member.match(symbols.get(f'0x{a:08x}', [''] * (column + 1))[column])]
        if (unit not in (name + '.cpp', f'{name}_{first:08X}.cpp') or 2 * len(own) < len(held)
                or 2 * sum(s for _, s in own) < sum(s for _, s in held)):
            wrong.append(unit)
    assert wrong == []


def test_a_class_never_runs_across_an_object_start_and_keeps_its_largest_run(tmp_path):
    p = tmp_path / 'functions.csv'
    p.write_text(HEADER + '\n'.join([
        '0040c000,16,tTestBay::tTestBay,,,rtti-class-recovery,,,,0,,function,',
        '0040c100,16,tTestBay::Open,,,rtti-class-recovery,,,,0,,function,',
        '0040c200,16,tTestBay::Close,,,rtti-class-recovery,,,,0,,function,',
        '0040c300,16,FUN_0040c300,,,default,,,,0,,function,',
        '0040c400,16,tTestBay::Lock,,,rtti-class-recovery,,,,0,,function,',
    ]) + '\n')
    fns = units.read_functions(str(p))
    assert [(r['unit'], r['first'], r['last']) for r in units.build(fns)] == [
        ('unsorted/tTestBay.cpp', '0x0040c000', '0x0040c400')]
    # A start at 0x0040c200: two class functions before it, two after (with one unnamed between);
    # a tie keeps the first run, and the rest is a run of its own from the start, the page's
    # first unnamed run, so named by the page.
    got = [(r['unit'], r['first'], r['last'], r['functions'], r['evidence'])
           for r in units.build(fns, starts={0x0040c200})]
    assert got == [
        ('unsorted/tTestBay.cpp', '0x0040c000', '0x0040c100', 2, 'class'),
        ('unsorted/fn_0040C000.cpp', '0x0040c200', '0x0040c400', 3, 'marker'),
    ]
    # A start at 0x0040c100: the larger run after it (three class functions) is the class's.
    got = [(r['unit'], r['first'], r['last'], r['functions'], r['evidence'])
           for r in units.build(fns, starts={0x0040c100})]
    assert got == [
        ('unsorted/fn_0040C000.cpp', '0x0040c000', '0x0040c000', 1, 'page'),
        ('unsorted/tTestBay.cpp', '0x0040c100', '0x0040c400', 4, 'class'),
    ]


def test_assert_path_and_recorded_units_are_not_split_and_a_crossing_is_reported(tmp_path):
    p = tmp_path / 'functions.csv'
    p.write_text(RECORDED_FIXTURE)
    fns = units.read_functions(str(p))
    rows = units.build(fns, starts={0x00407200, 0x00407300})
    got = [(r['unit'], r['first'], r['last'], r['evidence']) for r in rows]
    assert got == [
        ('unsorted/tTestDock.cpp', '0x00407000', '0x00407100', 'class'),
        ('Meta/Servers/TestDock.cpp', '0x00407200', '0x00407300', 'assert-path'),
        ('unsorted/fn_00407000.cpp', '0x00407400', '0x00407500', 'page'),
    ]
    # a start at a unit's first function is where it should be; one inside it is reported
    assert units.crossings(rows, {0x00407200, 0x00407300}) == [
        ('Meta/Servers/TestDock.cpp', 0x00407300)]
    assert units.crossings(rows, {0x00407200, 0x00407400}) == []
    # recorded evidence outranks a start: the class unit two recorded anchors name stays whole
    p.write_text(HEADER + '\n'.join([
        '00409000,16,tTestShadow::tTestShadow,,,rtti-class-recovery,,,,0,,function,',
        '00409100,16,tTestOther::Run,,,rtti-class-recovery,,,,0,,function,',
        '00409200,16,tTestShadow::Update,,,rtti-class-recovery,,,,0,,function,',
        '00409300,16,tTestShadow::Draw,,,rtti-class-recovery,,,,0,,function,',
    ]) + '\n')
    recorded = {0x00409000: 'unsorted/tTestShadow.cpp', 0x00409200: 'unsorted/tTestShadow.cpp'}
    got = [(r['unit'], r['first'], r['last'], r['functions'], r['evidence'])
           for r in units.build(units.read_functions(str(p)), recorded=recorded, starts={0x00409100})]
    assert got == [('unsorted/tTestShadow.cpp', '0x00409000', '0x00409300', 4, 'class')]


def test_object_starts_are_read_less_the_held_ones(tmp_path):
    markers = tmp_path / 'object_markers.tsv'
    markers.write_text('# a note\nmarker\tfirst_function\n'
                       '0x0040a1c8\t0x0040a200\n0x0040a1e0\t0x0040a200\n0x0040afc8\t0x0040b000\n')
    holds = tmp_path / 'holds.tsv'
    assert units.read_starts(str(markers), str(holds)) == {0x0040a200, 0x0040b000}
    holds.write_text('# a note\nfirst_function\treason\n0x0040b000\tan open claim covers the unit\n')
    assert units.read_starts(str(markers), str(holds)) == {0x0040a200}
    assert units.read_starts(str(tmp_path / 'absent.tsv'), str(holds)) == set()
    holds.write_text('first_function\treason\n0x0040b000\tone\n0x0040b000\ttwo\n')
    with pytest.raises(ValueError, match='0x0040b000 is listed twice'):
        units.read_starts(str(markers), str(holds))
    holds.write_text('first_function\treason\n0x0040b000\t \n')
    with pytest.raises(ValueError, match='0x0040b000 gives no reason'):
        units.read_starts(str(markers), str(holds))
    holds.write_text('first_function\treason\n0x0040a1c8\tthe marker, not its first function\n')
    with pytest.raises(ValueError, match='0x0040a1c8 is no object start'):
        units.read_starts(str(markers), str(holds))


BOUNDARY = HEADER + '\n'.join([
    # one unsorted page, 0x0060f000, with the end of the game's own code inside it at 0x0060f600
    '0060f500,16,FUN_0060f500,,,default,,,,0,,function,',
    '0060f5e0,16,FUN_0060f5e0,,,default,,,,0,,function,',
    '0060f600,16,FUN_0060f600,,,default,,,,0,,function,',
    '0060f700,16,FUN_0060f700,,,default,,,,0,,function,',
]) + '\n'


def test_an_added_function_joins_the_unit_beside_it_and_renames_nothing():
    def row(unit, first, last, n, profile):
        return dict(unit=unit, first=first, last=last, functions=n, evidence='page', profile=profile,
                    header='')
    rows = [row('unsorted/fn_00401000.cpp', '0x00401010', '0x00401100', 3, 'game-release'),
            row('unsorted/fn_00401200.cpp', '0x00401200', '0x00401300', 2, 'game-release'),
            row('unsorted/fn_00733100.cpp', '0x00736100', '0x00736200', 1, 'game-release')]
    # inside a unit; after one; behind the marker (0x00401150) of the object that starts the next
    out = units.join_added(rows, {0x00401050, 0x00401110, 0x00401160}, {0x00401200: 0x00401150})
    assert [(r['unit'], r['first'], r['last'], r['functions']) for r in out] == [
        ('unsorted/fn_00401000.cpp', '0x00401010', '0x00401110', 5),
        ('unsorted/fn_00401200.cpp', '0x00401160', '0x00401300', 3),
        ('unsorted/fn_00733100.cpp', '0x00736100', '0x00736200', 1)]


def test_an_added_function_with_no_unit_of_its_profile_beside_it_is_an_error():
    row = dict(unit='unsorted/fn_00401000.cpp', first='0x00401010', last='0x00401100', functions=3,
               evidence='page', profile='game-release', header='')
    with pytest.raises(ValueError, match='no unit beside 0x00650000 .* sdk-release'):
        units.join_added([dict(row)], {0x00650000}, {})
    # before the first unit, of its profile: it joins that one
    assert units.join_added([dict(row)], {0x00401000}, {})[0]['first'] == '0x00401000'


def test_an_object_start_that_was_added_later_counts_as_the_next_laid_out_function(tmp_path):
    markers, holds = tmp_path / 'markers.tsv', tmp_path / 'holds.tsv'
    markers.write_text('marker\tfirst_function\n0x00401100\t0x00401115\n'
                       '0x00401200\t0x00401215\n0x00401300\t0x00401315\n')
    holds.write_text('first_function\treason\n0x00401230\theld for the test\n')
    core = [0x00401000, 0x00401120, 0x00401230, 0x00401315]
    starts = units.read_starts(str(markers), str(holds), core)
    assert starts == {0x00401120, 0x00401315}
    assert units.read_markers(str(markers), starts, core) == {0x00401120: 0x00401100,
                                                              0x00401315: 0x00401300}


def test_the_added_functions_are_listed_once(tmp_path):
    table = tmp_path / 'added.tsv'
    table.write_text('# why\naddress\n0x00401050\n0x00401110\n')
    assert units.read_added(str(table)) == {0x00401050, 0x00401110}
    assert units.read_added(str(tmp_path / 'none.tsv')) == set()
    table.write_text('address\n0x00401050\n0x00401050\n')
    with pytest.raises(ValueError, match='0x00401050 is listed twice'):
        units.read_added(str(table))


def test_a_page_splits_where_the_game_code_ends_and_each_side_has_its_profile(tmp_path):
    p = tmp_path / 'functions.csv'
    p.write_text(BOUNDARY)
    got = [(r['unit'], r['first'], r['last'], r['functions'], r['profile'])
           for r in units.build(units.read_functions(str(p)))]
    assert got == [
        ('unsorted/fn_0060F000.cpp', '0x0060f500', '0x0060f5e0', 2, 'game-release'),
        ('unsorted/fn_0060F600.cpp', '0x0060f600', '0x0060f700', 2, 'sdk-release'),
    ]


def test_profile_of_follows_the_address_range():
    assert units.profile_of(0x00401000, 0x00401010) == 'game-release'
    assert units.profile_of(0x0060f5e0, 0x0060f5ff) == 'game-release'
    assert units.profile_of(0x0060f600, 0x0060f700) == 'sdk-release'
    assert units.profile_of(0x0062a9e0, 0x0062a9f0) == 'sdk-release'
    assert units.profile_of(0x0062aa30, 0x0062affd) == 'plain-release'
    assert units.profile_of(0x0062b07f, 0x0062b390) == 'plain-release'
    assert units.profile_of(0x0062b550, 0x0062c670) == 'sdk-release'
    with pytest.raises(ValueError, match='start of the vector routines'):
        units.profile_of(0x0062aa10, 0x0062aa30)
    with pytest.raises(ValueError, match='end of the vector routines'):
        units.profile_of(0x0062b390, 0x0062b550)
    assert units.profile_of(0x006cd070, 0x006cdaa0) == 'sdk-release'
    assert units.profile_of(0x006cdb50, 0x006cdfe0) == 'network-release'
    assert units.profile_of(0x006f20b0, 0x006f2860) == 'network-release'
    assert units.profile_of(0x006f3860, 0x006f3960) == 'sdk-release'
    with pytest.raises(ValueError, match='Source/test/Across.cpp'):
        units.profile_of(0x0060f500, 0x0060f600, 'Source/test/Across.cpp')
    with pytest.raises(ValueError, match='start of the network library'):
        units.profile_of(0x006cdaa0, 0x006cdb50)
    with pytest.raises(ValueError, match='end of the network library'):
        units.profile_of(0x006f2860, 0x006f3860)
    assert units.profile_of(0x00735170, 0x00735c10) == 'sdk-release'
    assert units.profile_of(0x00735c90, 0x00735cb9) == 'game-release'
    assert units.profile_of(0x00756e17, 0x00756fce) == 'game-release'
    assert units.profile_of(0x00757030, 0x00757240) == 'sdk-release'
    assert units.profile_of(0x0075a5e0, 0x0075a5e0) == 'sdk-release'
    assert units.profile_of(0x0075a650, 0x0075affc) == 'game-release'
    assert units.profile_of(0x0075b004, 0x0075bff8) == 'sdk-release'
    with pytest.raises(ValueError, match='start of a run of the runtime library'):
        units.profile_of(0x00735c10, 0x00735c90)
    with pytest.raises(ValueError, match='end of a run of the runtime library'):
        units.profile_of(0x00756fce, 0x00757030)


def test_a_page_splits_where_the_network_library_starts(tmp_path):
    p = tmp_path / 'functions.csv'
    p.write_text(HEADER + '\n'.join([
        '006cdaa0,16,FUN_006cdaa0,,,default,,,,0,,function,',
        '006cdb50,16,FUN_006cdb50,,,default,,,,0,,function,',
        '006ce030,16,FUN_006ce030,,,default,,,,0,,function,']) + '\n')
    got = [(r['unit'], r['first'], r['last'], r['functions'], r['profile'])
           for r in units.build(units.read_functions(str(p)))]
    assert got == [
        ('unsorted/fn_006CD000.cpp', '0x006cdaa0', '0x006cdaa0', 1, 'sdk-release'),
        ('unsorted/fn_006CDB50.cpp', '0x006cdb50', '0x006cdb50', 1, 'network-release'),
        ('unsorted/fn_006CE000.cpp', '0x006ce030', '0x006ce030', 1, 'network-release'),
    ]


def test_a_page_splits_where_the_runtime_library_starts(tmp_path):
    p = tmp_path / 'functions.csv'
    p.write_text(HEADER + '\n'.join([
        '00735c10,16,FUN_00735c10,,,default,,,,0,,function,',
        '00735c90,16,FUN_00735c90,,,default,,,,0,,function,',
        '00735cd5,16,FUN_00735cd5,,,default,,,,0,,function,']) + '\n')
    got = [(r['unit'], r['first'], r['last'], r['functions'], r['profile'])
           for r in units.build(units.read_functions(str(p)))]
    assert got == [
        ('unsorted/fn_00735000.cpp', '0x00735c10', '0x00735c10', 1, 'sdk-release'),
        ('unsorted/fn_00735C90.cpp', '0x00735c90', '0x00735cd5', 2, 'game-release'),
    ]


def test_original_paths_map_to_the_game_tree():
    assert units.game_path(r'F:\Projects\Taldren\Projects\SFC2_5\Source\app\shellApp.cpp') == 'Source/app/shellApp.cpp'
    assert units.game_path(r'F:\Projects\Taldren\Projects\SFC2_5\Meta\Servers\WonLogon.cpp') == 'Meta/Servers/WonLogon.cpp'
    assert units.game_path(r'F:\Projects\Taldren\Projects\Common\Thread\Thread.cpp') == 'Common/Thread/Thread.cpp'
    assert units.game_path(r'F:\Projects\Taldren\Projects\Switch\Switch.cpp') == 'Switch/Switch.cpp'
    assert units.game_path(r'D:\work\QSI\Projects\QSIInc\Tiger\tgSound.cpp') == 'Tiger/tgSound.cpp'
    assert units.game_path(r'D:\work\QSI\Projects\CORE\dmp3d\common\texBmp.cpp') == 'dmp3d/common/texBmp.cpp'
    # the SDK objects' own build paths
    assert units.game_path(r'C:\Projects\Taldren\Projects\SFC2_5\SCRIPTS\Shared\Source\Scripting\MapObject.cpp') == 'Source/Scripting/MapObject.cpp'
    assert units.game_path(r'C:\Projects\Taldren\Projects\SFC2_5\SCRIPTS\Shared\Source\Taldren\Common\Log\Log.cpp') == 'Common/Log/Log.cpp'
    assert units.game_path(r'C:\Gold\Qsi\Projects\Core\dmp3d\dx6\d3dutil.cpp') == 'dmp3d/dx6/d3dutil.cpp'
    # relative paths are inlined code; other roots are not the game's
    assert units.game_path(r'.\DataStore\DataStoreInput.cpp') is None
    assert units.game_path(r'..\Common\Thread\Optex.cpp') is None
    assert units.game_path(r'D:\Work\Sfc\crypto31\secshare.cpp') is None
    assert units.header_path(r'..\..\Common\DataBase\Database.h') == 'Common/DataBase/Database.h'


def test_spelling_prefers_the_exe_over_header_names():
    spell = units._spelling([('Common/Database/Database.cpp', 'assert-path'),
                             ('Common/DataBase/Database.h', 'header'),
                             ('Common/DataBase/DatabaseID.h', 'header')])
    assert spell('common/database/database.h') == 'Common/Database/Database.h'
    assert spell('common/database/databaseid.h') == 'Common/Database/DatabaseID.h'


def test_a_unit_kept_in_two_places_keeps_its_largest_run():
    # A A B A B B B: B's largest run (3) goes first and drops B at 2; A is then one run of 3.
    labels = {0: 'a', 1: 'a', 2: 'b', 3: 'a', 4: 'b', 5: 'b', 6: 'b'}
    assert units._resolve(labels) == {0: 'a', 1: 'a', 3: 'a', 4: 'b', 5: 'b', 6: 'b'}


def _coff(file_name, functions):
    """A minimal i386 COFF object: one .file symbol, then per function a section-definition
    symbol with its COMDAT selection and an external function symbol in that section."""
    syms, strtab = [], b''

    def name8(n):
        nonlocal strtab
        if len(n) <= 8:
            return n.encode().ljust(8, b'\0')
        off = 4 + len(strtab)
        strtab += n.encode() + b'\0'
        return b'\0\0\0\0' + struct.pack('<I', off)

    fname = file_name.encode()
    naux = (len(fname) + 17) // 18
    syms.append(struct.pack('<8sIhHBB', b'.file\0\0\0', 0, -2, 0, 103, naux) + fname.ljust(18 * naux, b'\0'))
    for i, (sym, selection) in enumerate(functions, 1):
        aux = struct.pack('<IHHIHB3s', 16, 0, 0, 0, 0, selection, b'')
        syms.append(struct.pack('<8sIhHBB', b'.text\0\0\0', 0, i, 0, 3, 1) + aux)
        syms.append(struct.pack('<8sIhHBB', name8(sym), 0, i, 0x20, 2, 0))
    table = b''.join(syms)
    nsym = len(table) // 18
    nsec = len(functions)
    head = struct.pack('<HHIIIHH', 0x14c, nsec, 0, 20 + 40 * nsec, nsym, 0, 0)
    sections = b''.join(struct.pack('<8sIIIIIIHHI', b'.text', 0, 0, 0, 0, 0, 0, 0, 0, 0)
                        for _ in range(nsec))
    return head + sections + table + struct.pack('<I', 4 + len(strtab)) + strtab


def _archive(members):
    out = b'!<arch>\n'
    for name, body in members:
        out += name.encode().ljust(16) + b' ' * 32 + str(len(body)).encode().ljust(10) + b'`\n' + body
        if len(body) & 1:
            out += b'\n'
    return out


def test_sdk_objects_give_the_unit_of_their_own_functions_only(tmp_path):
    obj = _coff(r'C:\Projects\Taldren\Projects\Common\TestTimer.cpp',
                [('?mTick@tTestTimer@@QAEXXZ', 1), ('??0tTestVector@@QAE@XZ', 2)])
    main, others, functions = units.object_evidence(obj)
    assert main == r'C:\Projects\Taldren\Projects\Common\TestTimer.cpp'
    assert others == []
    assert functions == {'?mTick@tTestTimer@@QAEXXZ': False, '??0tTestVector@@QAE@XZ': True}

    sdk = tmp_path / 'sdk'
    (sdk / 'Scripts' / 'Libraries').mkdir(parents=True)
    (sdk / 'Scripts' / 'Libraries' / 'TestR.lib').write_bytes(_archive([('TestTimer.obj/', obj)]))
    matches = tmp_path / 'matches.tsv'
    matches.write_text('00402010\t16\t?mTick@tTestTimer@@QAEXXZ\n'
                       '00402050\t16\t??0tTestVector@@QAE@XZ\n')
    by_address, _ = units.sdk_evidence(str(sdk), str(matches))
    # the select-any constructor gives no unit
    assert by_address == {0x00402010: {'Common/TestTimer.cpp'}, 0x00402050: set()}


# --- writing the tree ---------------------------------------------------------------------------

def test_placeholder_text():
    row = dict(unit='Common/TestTimer.cpp', first='0x00402010', last='0x00402030', functions=3,
               evidence='sdk-member', profile='sdk-release', header='Common/TestTimer.h')
    assert units.placeholder(row) == (
        "// Placeholder written by tools/units.py. Delete this block when the unit's first\n"
        "// function lands; the generator never touches a file with content.\n"
        "// Unit:      Common/TestTimer.cpp\n"
        "// Functions: 0x00402010 to 0x00402030, 3 in op/UNITS.tsv\n"
        "// Evidence:  sdk-member (an SDK library object compiled from this file has these functions)\n"
        "// Profile:   sdk-release (harness/units.json)\n")


def test_only_the_exact_generated_text_is_a_placeholder():
    old = ("// Placeholder written by tools/units.py. Delete this block when the unit's first\n"
           "// function lands; the generator never touches a file with content.\n"
           "// Unit:      unsorted/tTestDock.cpp\n"
           "// Functions: 0x00404100 to 0x00404180, 2 in op/UNITS.tsv\n"
           "// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)\n"
           "// Profile:   sdk-release (harness/units.json)\n")
    assert units.is_placeholder(old)                                 # an older range: still ours
    marker = dict(unit='unsorted/fn_0040A200.cpp', first='0x0040a200', last='0x0040a400',
                  functions=3, evidence='marker', profile='game-release', header='')
    assert units.placeholder(marker).split('\n')[4] == (
        '// Evidence:  marker (functions with no unit or class evidence from an object start the '
        'exe shows; original file unknown)')
    assert units.is_placeholder(units.placeholder(marker))
    assert not units.is_placeholder(old + '// tTestDock is the dock screen; see 0x00404100.\n')
    assert not units.is_placeholder(old.replace('// Profile:', '// Profile: ').rstrip('\n'))
    assert not units.is_placeholder(units.MARKER + '\n// a note of an author\n')
    header = ("// Placeholder written by tools/units.py. Delete this block when the header's first\n"
              "// declaration lands; the generator never touches a file with content.\n"
              "// Header of: Common/TestTimer.cpp\n")
    assert units.is_placeholder(header)
    assert not units.is_placeholder(header + '\n')


def test_a_note_under_the_marker_is_content(tmp_path):
    rows = _rows(tmp_path)
    game = tmp_path / 'game'
    units.write_tree(rows, str(game))
    noted = game / 'unsorted' / 'tTestDock.cpp'
    noted.write_text(noted.read_text() + '// tTestDock is the dock screen.\n')
    later = [r for r in rows if r['unit'] != 'unsorted/tTestDock.cpp']
    assert units.write_tree(later, str(game)) == ([], [], [])        # not deleted
    assert units.write_tree(rows, str(game)) == ([], [], ['unsorted/tTestDock.cpp'])  # not rewritten
    assert noted.read_text().endswith('// tTestDock is the dock screen.\n')


def test_regeneration_is_idempotent_and_never_deletes_content(tmp_path):
    rows = _rows(tmp_path)
    game = tmp_path / 'game'
    written, removed, kept = units.write_tree(rows, str(game))
    assert len(written) == 10 and removed == [] and kept == []      # 9 units and one header
    snapshot = {p: p.read_text() for p in game.rglob('*') if p.is_file()}
    assert units.write_tree(rows, str(game)) == ([], [], [])
    assert {p: p.read_text() for p in game.rglob('*') if p.is_file()} == snapshot

    # a unit with code is left alone, even when it leaves the map
    code = game / 'unsorted' / 'tTestHull.cpp'
    code.write_text('// FUNCTION: STARFLEETOP 0x00401400\nvoid tTestHull::mRepair() {}\n')
    later = [r for r in rows if r['unit'] not in ('unsorted/tTestHull.cpp', 'unsorted/tTestDock.cpp')]
    written, removed, kept = units.write_tree(later, str(game))
    assert written == [] and kept == []
    assert removed == ['unsorted/tTestDock.cpp']                    # a placeholder is removed
    assert code.exists()
    # and when it is in the map again its file is not rewritten
    assert units.write_tree(rows, str(game)) == (['unsorted/tTestDock.cpp'], [], ['unsorted/tTestHull.cpp'])


def test_files_owned_by_other_packages_are_never_written(tmp_path):
    row = dict(unit='Common/DynamicAllocator.cpp', first='0x006fc490', last='0x006fcb40',
               functions=16, evidence='sdk-member', profile='sdk-release', header='')
    game = tmp_path / 'game'
    (game / 'port').mkdir(parents=True)
    (game / 'port' / 'types.h').write_text(units.MARKER + '\n')
    assert units.write_tree([row], str(game)) == ([], [], [])
    assert not (game / 'Common' / 'DynamicAllocator.cpp').exists()
    assert (game / 'port' / 'types.h').exists()


def test_units_json_keeps_existing_entries_and_profiles(tmp_path):
    p = tmp_path / 'units.json'
    p.write_text(json.dumps({'module': 'STARFLEETOP', 'default_profile': None,
                             'profiles': {'sdk-release': {'compiler': '6.4'}, 'other': {}},
                             'units': {'Tiger/tTest.cpp': {'profile': 'other'}}}))
    rows = [dict(unit='Tiger/tTest.cpp', profile='sdk-release'),
            dict(unit='Common/TestTimer.cpp', profile='sdk-release')]
    units.update_units_json(rows, str(p))
    assert p.read_text() == (
        '{\n "module": "STARFLEETOP",\n "default_profile": null,\n "profiles": {\n'
        '  "sdk-release": {\n   "compiler": "6.4"\n  },\n  "other": {}\n },\n "units": {\n'
        '  "Common/TestTimer.cpp": {"profile": "sdk-release"},\n'
        '  "Tiger/tTest.cpp": {"profile": "other"}\n }\n}\n')


def test_reprofile_replaces_the_profile_of_every_mapped_unit(tmp_path):
    p = tmp_path / 'units.json'
    p.write_text(json.dumps({'module': 'STARFLEETOP', 'default_profile': None,
                             'profiles': {'sdk-release': {}, 'game-release': {}},
                             'units': {'Source/test/Old.cpp': {'profile': 'sdk-release'},
                                       'Source/test/Own.cpp': {'profile': 'test-own-flags'},
                                       'Tiger/tGone.cpp': {'profile': 'sdk-release'}}}))
    rows = [dict(unit='Source/test/Old.cpp', profile='game-release'),
            dict(unit='Source/test/Own.cpp', profile='game-release')]
    (tmp_path / 'op' / 'Tiger').mkdir(parents=True)
    (tmp_path / 'op' / 'Tiger' / 'tGone.cpp').write_text('// FUNCTION: STARFLEETOP 0x00401000\n')
    units.update_units_json(rows, str(p), reprofile=True, game_dir=str(tmp_path / 'op'))
    got = json.loads(p.read_text())['units']
    assert got == {'Source/test/Old.cpp': {'profile': 'game-release'},
                   'Source/test/Own.cpp': {'profile': 'test-own-flags'},   # its own: kept
                   'Tiger/tGone.cpp': {'profile': 'sdk-release'}}   # unmapped, file there: as it was


def test_an_entry_whose_unit_left_the_map_and_the_tree_is_dropped(tmp_path):
    p = tmp_path / 'units.json'
    game = tmp_path / 'op'
    (game / 'unsorted').mkdir(parents=True)
    (game / 'unsorted' / 'tTestKept.cpp').write_text('int x;\n')
    p.write_text(json.dumps({'module': 'STARFLEETOP', 'default_profile': None,
                             'profiles': {'sdk-release': {}, 'game-release': {}, 'test-own': {}},
                             'units': {'unsorted/tTestHull.cpp': {'profile': 'game-release'},
                                       'unsorted/tTestFolded.cpp': {'profile': 'game-release'},
                                       'unsorted/fn_00401000.cpp': {'profile': 'sdk-release'},
                                       'unsorted/tTestOwn.cpp': {'profile': 'test-own'},
                                       'unsorted/tTestNote.cpp': {'profile': 'game-release',
                                                                  'note': 'TestNote'},
                                       'unsorted/tTestKept.cpp': {'profile': 'game-release'}}}))
    rows = [dict(unit='unsorted/tTestHull.cpp', profile='game-release')]
    dropped, kept = units.update_units_json(rows, str(p), game_dir=str(game))
    # Gone from the map, no file, a derived profile only: nothing is lost by dropping them.
    assert dropped == ['unsorted/fn_00401000.cpp', 'unsorted/tTestFolded.cpp']
    # A profile of its own, another key, or a file still in the tree: kept, and listed.
    assert kept == ['unsorted/tTestKept.cpp', 'unsorted/tTestNote.cpp', 'unsorted/tTestOwn.cpp']
    assert sorted(json.loads(p.read_text())['units']) == [
        'unsorted/tTestHull.cpp', 'unsorted/tTestKept.cpp', 'unsorted/tTestNote.cpp',
        'unsorted/tTestOwn.cpp']


# --- the committed map --------------------------------------------------------------------------

def _committed():
    rows = units.read_tsv(str(ROOT / 'op' / 'UNITS.tsv'))
    with open(ROOT / 'ghidra' / 'exports' / 'functions.csv', newline='') as f:
        addresses = sorted(int(r['address'], 16) for r in csv.DictReader(f))
    return rows, addresses


def _laid_out(rows, addresses):
    """The rows with the ranges their evidence gave them: without the functions that joined later."""
    core = sorted(set(addresses) - units.read_added())
    out = []
    for r in rows:
        held = core[bisect.bisect_left(core, int(r['first'], 16)):
                    bisect.bisect_right(core, int(r['last'], 16))]
        out.append(dict(r, first=f'0x{held[0]:08x}', last=f'0x{held[-1]:08x}'))
    return out


def test_every_function_maps_to_exactly_one_unit():
    rows, addresses = _committed()
    firsts = [int(r['first'], 16) for r in rows]
    lasts = [int(r['last'], 16) for r in rows]
    unmapped = [a for a in addresses
                if (i := bisect.bisect_right(firsts, a) - 1) < 0 or a > lasts[i]]
    assert unmapped == []
    counts = [0] * len(rows)
    for a in addresses:
        counts[bisect.bisect_right(firsts, a) - 1] += 1
    assert counts == [r['functions'] for r in rows]
    assert sum(counts) == len(addresses)


def test_no_two_units_overlap_and_no_unit_repeats():
    rows, _ = _committed()
    spans = [(int(r['first'], 16), int(r['last'], 16)) for r in rows]
    assert all(lo <= hi for lo, hi in spans)
    assert all(a[1] < b[0] for a, b in zip(spans, spans[1:]))
    names = [r['unit'].lower() for r in rows]
    assert len(names) == len(set(names))                              # case-insensitive filesystems
    assert {r['evidence'] for r in rows} <= {'assert-path', 'sdk-member', 'class', 'marker', 'page'}
    assert all(r['unit'].startswith('unsorted/') == (r['evidence'] in ('class', 'marker', 'page'))
               for r in rows)


def test_no_assert_path_or_sdk_member_unit_runs_across_an_object_start():
    rows, addresses = _committed()
    rows = _laid_out(rows, addresses)
    starts = units.read_starts(core=sorted(set(addresses) - units.read_added()))
    assert starts                                                     # the table is committed
    assert units.crossings(rows, starts) == []
    # and every page run that starts at one is labelled so
    assert all((r['evidence'] == 'marker') == (int(r['first'], 16) in starts)
               for r in rows if r['evidence'] in ('marker', 'page'))


def test_a_unit_crosses_an_object_start_only_where_the_object_has_no_unit():
    """Functions added later join the unit beside them. That may carry a unit past an object start
    only when every function of that object was added later, or where the profile changes."""
    rows, addresses = _committed()
    added = units.read_added()
    core = sorted(set(addresses) - added)
    applied = units.read_starts(core=core)
    starts = sorted(int(r['first_function'], 16) for r in units._read_table(units.OBJECT_MARKERS))
    wrong = []
    for r in rows:
        last = int(r['last'], 16)
        for start in starts[bisect.bisect_right(starts, int(r['first'], 16)):
                            bisect.bisect_right(starts, last)]:
            if units._laid_out(start, core) not in applied:
                continue
            end = next((s for s in starts if s > start), 1 << 32)
            after = core[bisect.bisect_left(core, start):bisect.bisect_left(core, end)]
            if after and units.profile_of(after[0], after[0]) == r['profile']:
                wrong.append((r['unit'], f'0x{start:08x}'))
    assert wrong == []


def test_placeholders_match_the_tsv():
    rows, _ = _committed()
    game = ROOT / 'op'
    expected = {}
    for r in rows:
        expected[r['unit']] = units.placeholder(r)
        if r['header']:
            expected[r['header']] = units.header_placeholder(r)
    for rel, text in expected.items():
        if not units._ours(rel):
            continue
        body = (game / rel).read_text(encoding='latin1')
        assert body == text or not units.is_placeholder(body), rel
    # A header the map does not name may hold shared declarations (its unit's header, or one two
    # units include); only a placeholder header, or any unit file, outside the map is stray.
    stray = [p.relative_to(game).as_posix() for p in game.rglob('*')
             if p.suffix in ('.cpp', '.h') and units._ours(p.relative_to(game).as_posix())
             and p.relative_to(game).as_posix() not in expected
             and (p.suffix == '.cpp' or units.is_placeholder(p.read_text(encoding='latin1')))]
    assert stray == []


def test_units_json_profiles_every_unit_with_the_game_include_order():
    rows, _ = _committed()
    cfg = json.loads((ROOT / 'harness' / 'units.json').read_text())
    assert cfg['profiles']['sdk-release']['include_first'] == ['.', 'port']
    missing = [r['unit'] for r in rows if cfg['units'].get(r['unit'], {}).get('profile') not in cfg['profiles']]
    assert missing == []
    assert cfg['profiles']['game-release']['include_first'] == ['.', 'port']


def test_units_json_has_no_entry_of_a_unit_gone_from_the_map_and_the_tree():
    rows, _ = _committed()
    cfg = json.loads((ROOT / 'harness' / 'units.json').read_text())
    mapped = {r['unit'] for r in rows}
    stale = [u for u, e in cfg['units'].items()
             if u not in mapped and units.derived_only(e) and not (ROOT / 'op' / u).exists()]
    assert stale == []


def _profile(row):
    first = int(row['first'], 16)
    if (int(row['last'], 16) < 0x0060f600 or 0x00735c90 <= first < 0x00757000
            or 0x0075a650 <= first < 0x0075b000):
        return 'game-release'
    if 0x0062aa30 <= first < 0x0062b550:
        return 'plain-release'
    return 'network-release' if 0x006cdb50 <= first < 0x006f3000 else 'sdk-release'


def test_committed_profiles_follow_the_address_ranges():
    rows, _ = _committed()
    cfg = json.loads((ROOT / 'harness' / 'units.json').read_text())
    wrong = [r['unit'] for r in rows
             if r['profile'] != _profile(r)
             or cfg['units'][r['unit']]['profile'] != r['profile']]
    assert wrong == []
    assert '/O1 ' in cfg['profiles']['game-release']['flags']
    assert '/O2 ' in cfg['profiles']['sdk-release']['flags']
    assert '/Od /Gy ' in cfg['profiles']['plain-release']['flags']
    assert cfg['profiles']['network-release']['compiler'] == '6.5pp'
    assert cfg['profiles']['network-release']['flags'] == cfg['profiles']['sdk-release']['flags']


def _sdk():
    try:
        return units.sdk_dir()                              # the same resolution as main()
    except Exception:
        return ''


def test_sdk_variable_is_honoured_as_main_honours_it(tmp_path, monkeypatch):
    monkeypatch.setenv('SFCOP_SDK', str(tmp_path))
    assert units.sdk_dir() == str(tmp_path)
    assert units.sdk_dir('/explicit/sdk') == '/explicit/sdk'


@pytest.mark.skipif(not os.path.isdir(os.path.join(_sdk(), 'Scripts', 'Libraries')),
                    reason='needs the SDK from the install')
def test_committed_map_is_what_the_evidence_gives():
    assert units.main(['--check']) == 0


def test_the_calibration_idioms_are_counted_from_instructions():
    spec = importlib.util.spec_from_file_location(
        'game_flags', ROOT / 'toolchain' / 'calibration' / 'game_flags.py')
    gf = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(gf)

    class Ins:
        def __init__(self, mnemonic, op_str='', size=2):
            self.mnemonic, self.op_str, self.size = mnemonic, op_str, size
    ins = [Ins('fldz'), Ins('fstp', 'dword ptr [ecx + 0x1c]'), Ins('push', '1'), Ins('pop', 'eax'),
           Ins('and', 'dword ptr [esi + 4], 0', 4), Ins('or', 'dword ptr [esi + 8], 0xffffffff', 4),
           Ins('mov', 'dword ptr [esi + 0xc], 0', 7), Ins('fldz'), Ins('fstp', 'st(1)')]
    assert gf.idioms(ins) == dict(fldz_store=1, push_pop=1, and_zero=1, or_minus_one=1,
                                  mov_zero=1)


def _runtime_library():
    spec = importlib.util.spec_from_file_location(
        'runtime_library', ROOT / 'toolchain' / 'calibration' / 'runtime_library.py')
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


def test_runtime_library_pattern_ignores_only_the_relocation_fields():
    regex, fixed = _runtime_library().pattern(b'\x56\xe8\0\0\0\0\x5e\xc3', [(2, 20)])
    assert fixed == 4
    assert regex.fullmatch(b'\x56\xe8\x11\x0a\x33\x44\x5e\xc3')
    assert not regex.fullmatch(b'\x57\xe8\x11\x0a\x33\x44\x5e\xc3')


def test_runtime_library_padding_reads_the_gap_to_the_next_start():
    memory = {0x14: b'\x90' * 12, 0x44: b'\xcc' * 12, 0x58: b'\x90\xcc' * 4}
    got = _runtime_library().padding(
        [(0x10, 4), (0x20, 32), (0x40, 4), (0x50, 8), (0x60, 4)], [0x10, 0x20, 0x40, 0x50, 0x60],
        lambda address, size: memory.get(address, b'')[:size])
    assert got == {'nop': 1, 'none': 1, 'int3': 1, 'other': 1}


def test_kept_entries_are_listed_one_by_one_only_when_verbose():
    assert units.kept_lines([], False) == [] and units.kept_lines([], True) == []
    assert units.kept_lines(['unsorted/tTestOld.cpp', 'unsorted/tTestGone.cpp'], False) == [
        '  2 kept: each file is still there or the entry holds more than a derived profile; '
        '--verbose lists them']
    assert units.kept_lines(['unsorted/tTestOld.cpp'], True) == [
        '  kept, its file is still there or the entry holds more than a derived profile (move it '
        'to the unit that now holds its functions, or remove it): unsorted/tTestOld.cpp']
