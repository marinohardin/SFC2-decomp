"""Tests for tools/lint_claims.py.

Each test builds an invented op/ tree and its evidence (matched set, boundary list, functions.csv,
baseline) under pytest's tmp_path; the expected breaks are written out by hand.
"""
import importlib.util
import json
import pathlib
import struct

ROOT = pathlib.Path(__file__).resolve().parents[1]


def _load():
    spec = importlib.util.spec_from_file_location('lint_claims', ROOT / 'tools/lint_claims.py')
    mod = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(mod)
    return mod


lint_claims = _load()

CSV_HEADER = ('address,size,name,mangled,demangled,name_source,translation_unit,tu_evidence,'
              'headers,is_library,library,kind,tags\n')


def make_repo(tmp_path, files, matched=None, functions=(), boundaries=(), baseline=None):
    """An invented repository: `files` maps paths under op/ to their text; `matched` maps
    addresses to (size, exact) or (size, exact, score), the score 100 or 50 when not given;
    `functions` is [(address, size, name, tags)]; `boundaries` is [(address, kind)]; `baseline` is [(check, path, address, reason)] or None for no file."""
    for rel, text in files.items():
        p = tmp_path / 'op' / rel
        p.parent.mkdir(parents=True, exist_ok=True)
        p.write_text(text)
    res = tmp_path / 'analysis' / 'results'
    res.mkdir(parents=True)
    res.joinpath('matched_set.json').write_text(json.dumps({'version': 1, 'functions': {
        a: {'name': 'TestFn', 'size': v[0], 'exact': v[1],
            'score': v[2] if len(v) > 2 else (100.0 if v[1] else 50.0)}
        for a, v in (matched or {}).items()}}))
    res.joinpath('boundary_errors.tsv').write_text(
        'address\tname\tpart_of\tkind\tnote\n'
        + ''.join(f'{a}\tFUN_x\t0x00400000\t{k}\tinvented\n' for a, k in boundaries))
    exports = tmp_path / 'ghidra' / 'exports'
    exports.mkdir(parents=True)
    exports.joinpath('functions.csv').write_text(
        CSV_HEADER + ''.join(f'{a},{size},{name},,,default,,,,0,,function,{tags}\n'
                             for a, size, name, tags in functions))
    if baseline is not None:
        res.joinpath('lint_baseline.tsv').write_text(
            'check\tpath\taddress\treason\n' + ''.join('\t'.join(r) + '\n' for r in baseline))
    return tmp_path


def run(repo, capsys, *extra):
    # No executable unless a test names one: the falls-through rule must not read the real install.
    rc = lint_claims.main(['--repo', str(repo), '--exe', str(repo / 'no-such.exe'), *extra])
    out = capsys.readouterr().out.splitlines()
    return rc, [ln for ln in out if not ln.startswith('lint_claims:')]


EMPTY_FN = """// FUNCTION: STARFLEETOP 0x00401000
void tTestCaptain::Idle()
{
	// nothing to do
}
"""


# --- empty-body ------------------------------------------------------------------------------

def test_an_empty_body_that_is_not_exact_is_a_break(tmp_path, capsys):
    repo = make_repo(tmp_path, {'unsorted/tTestCaptain.cpp': EMPTY_FN},
                     matched={'0x00401000': (14, False)})
    rc, out = run(repo, capsys)
    assert rc == 1
    assert out == ["op/unsorted/tTestCaptain.cpp:1: empty-body: FUNCTION 0x00401000 claims an "
                   "empty body and is not exact: an empty body is allowed only where it compiles "
                   "to the original's bytes"]


def test_an_exact_empty_body_and_an_initializer_list_pass(tmp_path, capsys):
    src = EMPTY_FN + """
// FUNCTION: STARFLEETOP 0x00401010
tTestCaptain::tTestCaptain() : fRank( 0 )
{
}
"""
    repo = make_repo(tmp_path, {'unsorted/tTestCaptain.cpp': src},
                     matched={'0x00401000': (1, True), '0x00401010': (12, False)})
    assert run(repo, capsys) == (0, [])


def test_an_unclaimed_destructor_holding_only_a_deleting_destructor_is_a_break(tmp_path, capsys):
    src = """// FUNCTION: STARFLEETOP 0x00401020
tTestCaptain::~tTestCaptain()
{
}
"""
    repo = make_repo(tmp_path, {'unsorted/tTestCaptain.cpp': src},
                     matched={'0x00401020': (28, True)},
                     functions=[('00401020', 28, 'tTestCaptain::scalar_deleting_destructor', '')])
    rc, out = run(repo, capsys)
    assert rc == 1
    assert [ln.split(' (')[0] for ln in out] == [
        'op/unsorted/tTestCaptain.cpp:1: empty-body: FUNCTION 0x00401020']


def test_a_deleting_destructor_on_its_real_empty_destructor_passes(tmp_path, capsys):
    claimed = """// FUNCTION: STARFLEETOP 0x00401020
// FUNCTION: STARFLEETOP 0x00401040
tTestCaptain::~tTestCaptain()
{
}
"""
    explained = """// MATCH-ONLY: tTestShip's destructor is implicit; written out so the compiler emits
// the scalar deleting destructor from it.
// FUNCTION: STARFLEETOP 0x00402020
tTestShip::~tTestShip()
{
}
"""
    repo = make_repo(tmp_path, {'unsorted/tTestCaptain.cpp': claimed,
                                'unsorted/tTestShip.cpp': explained},
                     matched={'0x00401020': (28, True), '0x00401040': (7, True),
                              '0x00402020': (28, True)},
                     functions=[('00401020', 28, 'tTestCaptain::scalar_deleting_destructor', ''),
                                ('00401040', 7, 'tTestCaptain::~tTestCaptain', ''),
                                ('00402020', 28, 'tTestShip::scalar_deleting_destructor', '')])
    assert run(repo, capsys) == (0, [])


DTOR_STACK = """// FUNCTION: STARFLEETOP 0x00401020
// FUNCTION: STARFLEETOP 0x00401040
tTestCaptain::~tTestCaptain()
{
}
"""
DTOR_HYPOTHESIS = ('// HYPOTHESIS: the original has no vftable store before the member '
                   'destructors.\n')
DTOR_FUNCTIONS = [('00401020', 28, 'tTestCaptain::scalar_deleting_destructor', ''),
                  ('00401040', 70, 'tTestCaptain::~tTestCaptain', '')]
DEL_BREAK = ("op/unsorted/tTestCaptain.cpp:1: empty-body: FUNCTION 0x00401020 (scalar deleting "
             "destructor) sits on an empty destructor the stack does not claim exact, and is not "
             "itself exact under a MATCH-ONLY comment: the body may stand in for the class's real "
             "destructor")
DTOR_BREAK = ("op/unsorted/tTestCaptain.cpp:2: empty-body: FUNCTION 0x00401040 claims an empty "
              "body and is not exact: an empty body is allowed only where it compiles to the "
              "original's bytes; under an exact deleting destructor a destructor stands from 50% "
              "with a // HYPOTHESIS: line directly above the stack saying what differs")


def test_a_near_destructor_under_an_exact_deleting_destructor_with_a_hypothesis_passes(
        tmp_path, capsys):
    repo = make_repo(tmp_path, {'unsorted/tTestCaptain.cpp': DTOR_HYPOTHESIS + DTOR_STACK},
                     matched={'0x00401020': (28, True), '0x00401040': (70, False, 65.16)},
                     functions=DTOR_FUNCTIONS)
    assert run(repo, capsys) == (0, [])


def test_a_near_destructor_without_a_hypothesis_line_is_a_break(tmp_path, capsys):
    repo = make_repo(tmp_path, {'unsorted/tTestCaptain.cpp': DTOR_STACK},
                     matched={'0x00401020': (28, True), '0x00401040': (70, False, 65.16)},
                     functions=DTOR_FUNCTIONS)
    assert run(repo, capsys) == (1, [DEL_BREAK, DTOR_BREAK])


def test_a_destructor_under_half_is_a_break_even_with_a_hypothesis(tmp_path, capsys):
    repo = make_repo(tmp_path, {'unsorted/tTestCaptain.cpp': DTOR_HYPOTHESIS + DTOR_STACK},
                     matched={'0x00401020': (28, True), '0x00401040': (70, False, 30.0)},
                     functions=DTOR_FUNCTIONS)
    assert run(repo, capsys) == (1, [DEL_BREAK.replace(':1:', ':2:'),
                                     DTOR_BREAK.replace(':2:', ':3:')])


def test_a_near_destructor_under_a_deleting_destructor_not_exact_is_a_break(tmp_path, capsys):
    repo = make_repo(tmp_path, {'unsorted/tTestCaptain.cpp': DTOR_HYPOTHESIS + DTOR_STACK},
                     matched={'0x00401020': (28, False, 92.86), '0x00401040': (70, False, 65.16)},
                     functions=DTOR_FUNCTIONS)
    rc, out = run(repo, capsys)
    assert rc == 1
    assert out == [
        DEL_BREAK.replace(':1:', ':2:'),
        "op/unsorted/tTestCaptain.cpp:3: empty-body: FUNCTION 0x00401040 claims an empty body "
        "and is not exact: an empty body is allowed only where it compiles to the original's "
        "bytes"]


def test_a_placeholder_deleting_destructor_alone_is_still_a_break_with_a_hypothesis(
        tmp_path, capsys):
    src = DTOR_HYPOTHESIS + """// FUNCTION: STARFLEETOP 0x00401020
tTestCaptain::~tTestCaptain()
{
}
"""
    repo = make_repo(tmp_path, {'unsorted/tTestCaptain.cpp': src},
                     matched={'0x00401020': (28, False, 65.0)},
                     functions=DTOR_FUNCTIONS[:1])
    assert run(repo, capsys) == (1, [
        "op/unsorted/tTestCaptain.cpp:2: empty-body: FUNCTION 0x00401020 (scalar deleting "
        "destructor) sits on an empty destructor the stack does not claim exact, and is not "
        "itself exact under a MATCH-ONLY comment: the body may stand in for the class's real "
        "destructor"])


# --- fragment-claim --------------------------------------------------------------------------

def test_a_claim_on_a_listed_fragment_or_inside_a_joined_function_is_a_break(tmp_path, capsys):
    src = """// FUNCTION: STARFLEETOP 0x00401000
void fn_00401000()
{
	g_count++;
}

// FUNCTION: STARFLEETOP 0x0040105a
void fn_0040105a()
{
	g_count--;
}
"""
    repo = make_repo(tmp_path, {'unsorted/fn_00401000.cpp': src},
                     matched={'0x00401000': (20, True), '0x0040105a': (30, False)},
                     functions=[('00401000', 20, 'fn_00401000', ''),
                                ('00401050', 60, 'tTestCaptain::Fire', 'eh-prolog-joined')],
                     boundaries=[('0x00401000', 'body-fragment')])
    rc, out = run(repo, capsys)
    assert rc == 1
    assert out == [
        'op/unsorted/fn_00401000.cpp:1: fragment-claim: FUNCTION 0x00401000 is listed as '
        'body-fragment in boundary_errors.tsv: not a function of its own',
        'op/unsorted/fn_00401000.cpp:7: fragment-claim: FUNCTION 0x0040105a lies inside '
        '0x00401050 (eh-prolog-joined: its exception prolog and body joined) in functions.csv: '
        'the tail of its neighbour',
    ]


def test_a_claim_on_a_function_start_or_another_boundary_kind_passes(tmp_path, capsys):
    src = """// FUNCTION: STARFLEETOP 0x00401050
void tTestCaptain::Fire()
{
	g_count++;
}
"""
    repo = make_repo(tmp_path, {'unsorted/tTestCaptain.cpp': src},
                     matched={'0x00401050': (60, True)},
                     functions=[('00401050', 60, 'tTestCaptain::Fire', 'eh-prolog-joined')],
                     boundaries=[('0x00401050', 'thunk')])
    assert run(repo, capsys) == (0, [])


# --- address-order ---------------------------------------------------------------------------

def fn(address, name):
    return f'// FUNCTION: STARFLEETOP 0x{address}\nvoid {name}()\n{{\n\tg_count++;\n}}\n\n'


def test_a_function_out_of_address_order_is_a_break(tmp_path, capsys):
    src = (fn('00401000', 'fn_a') + fn('00401300', 'fn_misplaced') + fn('00401100', 'fn_b')
           + fn('00401200', 'fn_c'))
    repo = make_repo(tmp_path, {'unsorted/fn_00401000.cpp': src})
    rc, out = run(repo, capsys)
    assert rc == 1
    assert out == ['op/unsorted/fn_00401000.cpp:7: address-order: 0x00401300 is out of address '
                   'order: it sits after 0x00401000 (line 1) and before 0x00401100 (line 13)']


def test_stacks_and_a_match_only_function_do_not_break_the_order(tmp_path, capsys):
    src = (fn('00401000', 'fn_a')
           # a global's stack: the initializer directly above the definition, its atexit
           # registration and destructor above that, at higher addresses
           + '// FUNCTION: STARFLEETOP 0x00401900\n// FUNCTION: STARFLEETOP 0x00401800\n'
           '// FUNCTION: STARFLEETOP 0x00401100\ntTestCaptain g_tTestCaptain;\n\n'
           + '// MATCH-ONLY: defined first so the compiler inlines it into fn_c.\n'
           + fn('00401500', 'fn_helper') + fn('00401200', 'fn_c'))
    repo = make_repo(tmp_path, {'unsorted/fn_00401000.cpp': src})
    assert run(repo, capsys) == (0, [])


# --- non-source ------------------------------------------------------------------------------

def test_a_stray_file_under_op_is_a_break(tmp_path, capsys):
    repo = make_repo(tmp_path, {'unsorted/tTestCaptain.cpp.part': ''})
    rc, out = run(repo, capsys)
    assert rc == 1
    assert out == ["op/unsorted/tTestCaptain.cpp.part:1: non-source: not a source, header, "
                   "README.md or one of op/'s tables"]


def test_sources_headers_readmes_and_the_root_tables_pass(tmp_path, capsys):
    repo = make_repo(tmp_path, {'README.md': '# op\n', 'UNITS.tsv': 'unit\n',
                                'manifest.tsv': 'address\n', 'Tiger/README.md': '# Tiger\n',
                                'Tiger/tTest.h': '', 'Tiger/tTest.inl': '', 'Tiger/tTest.cpp': '',
                                '.DS_Store': ''})
    assert run(repo, capsys) == (0, [])


def test_the_named_library_header_passes_at_the_root_only(tmp_path, capsys):
    repo = make_repo(tmp_path, {'xtree': '', 'xstring': '', 'Tiger/xtree': '',
                                'Tiger/xstring': '', 'map': ''})
    rc, out = run(repo, capsys)
    assert rc == 1
    assert out == ["op/Tiger/xstring:1: non-source: not a source, header, README.md or one of "
                   "op/'s tables",
                   "op/Tiger/xtree:1: non-source: not a source, header, README.md or one of "
                   "op/'s tables",
                   "op/map:1: non-source: not a source, header, README.md or one of op/'s tables"]


# --- own-name --------------------------------------------------------------------------------

OWN = """extern tTestShip *dc_g_ship;	// 0x00917cdc
// FUNCTION: STARFLEETOP 0x00401000
tTestShip *dc_GetShip()
{
	return dc_g_ship;
}
"""


def own_breaks(tmp_path, capsys, files):
    rc, out = run(make_repo(tmp_path, files), capsys)
    assert rc == (1 if out else 0)
    return out


def test_own_names_that_keep_their_addresses_pass(tmp_path, capsys):
    assert own_breaks(tmp_path, capsys, {
        'a.cpp': OWN,
        'b.cpp': 'tTestShip *dc_g_ship = 0;	// 0x00917cdc\n'
                 'tTestShip *dc_GetShip();\n'
                 'void dc_Later();	// 0x00402000\n'
                 'void f()\n{\n\tdc_GetShip();\n\tdc_Later();\n}\n'}) == []


def test_an_own_global_without_its_address_is_a_break(tmp_path, capsys):
    assert own_breaks(tmp_path, capsys, {'a.cpp': 'extern int dc_g_count;\n'}) == [
        'op/a.cpp:1: own-name: dc_g_count is declared without its address: end the line with '
        '`// 0x<address>`']


def test_every_own_variable_with_an_address_keeps_it(tmp_path, capsys):
    out = own_breaks(tmp_path, capsys, {'a.cpp':
        'class dc_tShipList;\n'
        'static int dc_shipCount;\n'
        'int dc_table[4] = { 0 };	// 0x00917ce0\n'
        'std::string dc_g_title( "a" );\n'
        'void f()\n{\n\tstatic bool dc_once = false;\n\tint count = dc_shipCount;\n}\n'})
    assert [x.split(' is ')[0] for x in out] == [
        'op/a.cpp:2: own-name: dc_shipCount', 'op/a.cpp:4: own-name: dc_g_title',
        'op/a.cpp:7: own-name: dc_once']


def test_an_own_name_stands_for_one_address(tmp_path, capsys):
    assert own_breaks(tmp_path, capsys, {
        'a.cpp': OWN,
        'b.cpp': 'extern tTestShip *dc_g_ship;	// 0x00917ce0\n'
                 'extern tTestShip *dc_g_vessel;	// 0x00917cdc\n'
                 '// FUNCTION: STARFLEETOP 0x00402000\n'
                 'int dc_GetShip( int which )\n{\n\treturn which;\n}\n'}) == [
        'op/b.cpp:1: own-name: dc_g_ship is 0x00917cdc elsewhere: one name, one address',
        'op/b.cpp:2: own-name: 0x00917cdc is already named dc_g_ship',
        'op/b.cpp:4: own-name: dc_GetShip is already the name of 0x00401000: one name, one address']


def test_overloads_and_file_local_functions_need_names_of_their_own(tmp_path, capsys):
    one = '// FUNCTION: STARFLEETOP 0x0040%d000\n%s\n{\n\treturn a;\n}\n'
    assert own_breaks(tmp_path, capsys, {
        'a.cpp': one % (1, 'int tTestShip::dc_Turn( int a )')
                 + one % (2, 'float tTestShip::dc_Turn( float a )')
                 + one % (3, 'int tTestHull::dc_Turn( int a )')
                 + one % (4, 'static int dc_Clamp( int a )'),
        'b.cpp': one % (5, 'static int dc_Clamp( int a )')}) == [
        'op/a.cpp:7: own-name: tTestShip::dc_Turn is already the name of 0x00401000: one name, '
        'one address',
        'op/b.cpp:2: own-name: dc_Clamp is already the name of 0x00404000: one name, one address']


def test_an_address_beside_a_call_is_not_the_functions_own(tmp_path, capsys):
    out = own_breaks(tmp_path, capsys, {
        'a.cpp': 'int f()\n{\n\tdc_Later();	// as 0x00403000 does\n'
                 '\treturn dc_Last();	// 0x00404000\n}\n',
        'a.h': 'class tTest\n{\n\tvirtual int dc_Turn( int a ) const = 0;	// slot 12\n'
               '\tint g() { return dc_Turn( 1 ); }\n};\n'})
    assert [x.split(' has ')[0] for x in out] == ['op/a.cpp:3: own-name: dc_Later',
                                                  'op/a.cpp:4: own-name: dc_Last']


def test_every_address_of_a_stack_takes_the_name(tmp_path, capsys):
    stack = ('// FUNCTION: STARFLEETOP 0x00401000\n// FUNCTION: STARFLEETOP 0x00402000\n'
             'int dc_One()\n{\n\treturn 1;\n}\n')
    again = '// FUNCTION: STARFLEETOP 0x00402000\nint dc_One()\n{\n\treturn 1;\n}\n'
    assert own_breaks(tmp_path, capsys, {
        'a.cpp': stack, 'b.cpp': 'int fn_00401000();\nint fn_00402000();\n' + again}) == [
        'op/b.cpp:1: own-name: fn_00401000 is named dc_One now: rename every use',
        'op/b.cpp:2: own-name: fn_00402000 is named dc_One now: rename every use',
        'op/b.cpp:4: own-name: dc_One is already the name of 0x00402000: one name, one address']


def test_methods_defined_inside_two_classes_may_share_a_name(tmp_path, capsys):
    header = ('class tTest%s\n{\n\t// FUNCTION: STARFLEETOP 0x0040%d000\n'
              '\tint dc_Turn()\n\t{\n\t\treturn 1;\n\t}\n};\n')
    assert own_breaks(tmp_path, capsys, {'tTestShip.h': header % ('Ship', 1),
                                         'tTestHull.h': header % ('Hull', 2)}) == []


def test_an_own_function_nobody_claims_is_a_break(tmp_path, capsys):
    assert own_breaks(tmp_path, capsys, {'a.cpp': 'void f()\n{\n\tdc_Later();\n}\n'}) == [
        'op/a.cpp:3: own-name: dc_Later has no claimed definition and no address on any line that '
        'declares it: its address is lost']


def test_inline_methods_are_told_apart_by_their_class_not_their_file(tmp_path, capsys):
    one = '\t// FUNCTION: STARFLEETOP 0x0040%d000\n\tint dc_Turn()\n\t{\n\t\treturn 1;\n\t}\n'
    ship = 'class tShip : public tBase\n{\npublic:\n' + one + '};\n'
    assert own_breaks(tmp_path, capsys, {
        'a.h': ship % 1 + 'struct tHull\n{\n' + one % 2 + '};\n',
        'b.h': 'namespace nTest\n{\n' + ship % 3 + '}\n',
        'c.h': ship % 4}) == [
        'op/c.h:5: own-name: tShip::dc_Turn is already the name of 0x00401000: one name, one address']


def test_a_constructor_of_an_own_class_is_not_an_own_function(tmp_path, capsys):
    one = '// FUNCTION: STARFLEETOP 0x0040%d000\ndc_tList::dc_tList(%s)\n{\n\tfield_4 = 1;\n}\n'
    out = own_breaks(tmp_path, capsys, {'a.cpp': one % (1, '') + one % (2, ' int a ')})
    assert out == []


def test_an_indented_global_in_a_namespace_needs_its_address(tmp_path, capsys):
    out = own_breaks(tmp_path, capsys, {'a.cpp':
        'namespace nTest\n{\n'
        '\tint dc_g_count;\n'
        '\tint dc_g_total = 0;	// 0x00917ce0\n'
        '\tvoid f( int a,\n\t\tint dc_b = 0 );\n'
        '\tvoid g()\n\t{\n\t\tint dc_local = 0;\n\t}\n'
        '}\n'})
    assert [x.split(' is ')[0] for x in out] == ['op/a.cpp:3: own-name: dc_g_count']


def test_an_own_member_keeps_its_offset_and_an_own_virtual_its_slot(tmp_path, capsys):
    out = own_breaks(tmp_path, capsys, {'a.h':
        'class dc_tList;\n'
        'class tShip\n{\npublic:\n'
        '\tint dc_crew;	// +0x510\n'
        '\tint dc_marines;	// counts the marines\n'
        '\tint dc_racks[4];\n'
        '\tvoid (*dc_callback)( int );\n'
        '\tdc_tList *field_520;\n'
        '\tvirtual void dc_Turn( int a );	// slot 12\n'
        '\tvirtual void dc_Stop();	// 0x00401000\n'
        '\tenum tState { dc_eIdle,\n\t\tdc_eBusy };\n'
        '\tint f()\n\t{\n\t\tint dc_sum;\n\t\treturn dc_sum;\n\t}\n'
        '};\n'})
    assert [x.split(': end ')[0] for x in out] == [
        'op/a.h:6: own-name: dc_marines is declared without its offset',
        'op/a.h:7: own-name: dc_racks is declared without its offset',
        'op/a.h:8: own-name: dc_callback is declared without its offset',
        'op/a.h:11: own-name: dc_Stop is declared without its slot']


def test_the_branches_of_a_conditional_open_a_class_once(tmp_path, capsys):
    assert own_breaks(tmp_path, capsys, {'a.h':
        '#ifdef TEST\nclass tShip : public tHull\n{\n#else\nclass tShip\n{\n#endif\n'
        '\tint dc_crew;	// +0x510\n};\n'
        'int dc_g_count;	// 0x00917cdc\n'
        'namespace nTest\n{\n\tint dc_g_total;	// 0x00917ce0\n}\n'}) == []


def test_an_old_name_left_beside_the_own_name_is_a_break(tmp_path, capsys):
    assert own_breaks(tmp_path, capsys, {
        'a.cpp': OWN,
        'b.cpp': '// was fn_00401000\nextern tTestShip *g_00917cdc;\ntTestShip *fn_00401000();\n'}) == [
        'op/b.cpp:2: own-name: g_00917cdc is named dc_g_ship now: rename every use',
        'op/b.cpp:3: own-name: fn_00401000 is named dc_GetShip now: rename every use']


# --- the baseline ----------------------------------------------------------------------------

def test_a_break_in_the_baseline_passes_and_a_new_one_still_fails(tmp_path, capsys):
    src = (fn('00401000', 'fn_a') + fn('00401300', 'fn_old') + fn('00401100', 'fn_b')
           + fn('00401200', 'fn_c'))
    path = 'op/unsorted/fn_00401000.cpp'
    repo = make_repo(tmp_path, {'unsorted/fn_00401000.cpp': src, 'unsorted/x.bak': ''},
                     baseline=[('address-order', path, '0x00401300', 'before the check')])
    rc, out = run(repo, capsys)
    assert rc == 1
    assert out == ["op/unsorted/x.bak:1: non-source: not a source, header, README.md or one of "
                   "op/'s tables"]
    (repo / 'op' / 'unsorted' / 'x.bak').unlink()
    assert run(repo, capsys) == (0, [])


def test_a_new_function_cannot_move_the_blame_off_a_baseline_entry(tmp_path, capsys):
    # The baseline holds 0x00401300. A new 0x00401350 written after it, ahead of 0x00401100, is
    # reported itself; it does not make 0x00401300 look in order and 0x00401100 out of it.
    src = (fn('00401000', 'fn_a') + fn('00401300', 'fn_old') + fn('00401350', 'fn_new')
           + fn('00401100', 'fn_b') + fn('00401400', 'fn_c'))
    path = 'op/unsorted/fn_00401000.cpp'
    repo = make_repo(tmp_path, {'unsorted/fn_00401000.cpp': src},
                     baseline=[('address-order', path, '0x00401300', 'before the check')])
    rc, out = run(repo, capsys)
    assert rc == 1
    assert out == ['op/unsorted/fn_00401000.cpp:13: address-order: 0x00401350 is out of address '
                   'order: it sits after 0x00401000 (line 1) and before 0x00401100 (line 19)']


def test_a_baseline_row_that_no_longer_occurs_fails_as_stale(tmp_path, capsys):
    src = fn('00401000', 'fn_a') + fn('00401100', 'fn_b') + fn('00401300', 'fn_moved')
    path = 'op/unsorted/fn_00401000.cpp'
    repo = make_repo(tmp_path, {'unsorted/fn_00401000.cpp': src},
                     baseline=[('address-order', path, '0x00401300', 'before the check'),
                               ('non-source', 'op/unsorted/gone.part', '-', 'removed since')])
    rc, out = run(repo, capsys)
    assert rc == 1
    assert out == [
        'op/unsorted/fn_00401000.cpp: address-order: 0x00401300 is in the baseline but no longer '
        'occurs; delete its row from the baseline',
        'op/unsorted/gone.part: non-source: - is in the baseline but no longer occurs; delete '
        'its row from the baseline',
    ]


def test_a_global_with_a_brace_initializer_has_no_body(tmp_path, capsys):
    src = """// FUNCTION: STARFLEETOP 0x00401000
tTestTable g_testTable = {};
"""
    repo = make_repo(tmp_path, {'unsorted/tTestTable.cpp': src},
                     matched={'0x00401000': (8, False)})
    assert run(repo, capsys) == (0, [])


def test_an_empty_assignment_operator_is_still_a_body(tmp_path, capsys):
    src = """// FUNCTION: STARFLEETOP 0x00401000
tTestCaptain &tTestCaptain::operator=(const tTestCaptain &other)
{
}
"""
    repo = make_repo(tmp_path, {'unsorted/tTestCaptain.cpp': src},
                     matched={'0x00401000': (14, False)})
    rc, out = run(repo, capsys)
    assert rc == 1
    assert out == ["op/unsorted/tTestCaptain.cpp:1: empty-body: FUNCTION 0x00401000 claims an "
                   "empty body and is not exact: an empty body is allowed only where it compiles "
                   "to the original's bytes"]


def test_a_written_baseline_keeps_its_reasons_and_checks_clean(tmp_path, capsys):
    other = EMPTY_FN.replace('0x00401000', '0x00402000').replace('tTestCaptain', 'tTestPilot')
    repo = make_repo(tmp_path, {'unsorted/tTestCaptain.cpp': EMPTY_FN,
                                'unsorted/tTestPilot.cpp': other},
                     matched={'0x00401000': (14, False), '0x00402000': (14, False)},
                     baseline=[('empty-body', 'op/unsorted/tTestCaptain.cpp', '0x00401000',
                                'kept by hand')])
    rc, _ = run(repo, capsys, '--write-baseline')
    assert rc == 0
    rows = (repo / 'analysis' / 'results' / 'lint_baseline.tsv').read_text().splitlines()
    assert rows == [
        'check\tpath\taddress\treason',
        'empty-body\top/unsorted/tTestCaptain.cpp\t0x00401000\tkept by hand',
        'empty-body\top/unsorted/tTestPilot.cpp\t0x00402000\tFUNCTION 0x00402000 claims an '
        "empty body and is not exact: an empty body is allowed only where it compiles to the "
        "original's bytes",
    ]
    assert run(repo, capsys) == (0, [])


def line_fn(address, body, pre=''):
    return f"// FUNCTION: STARFLEETOP 0x{address:08x}\n{pre}void tTestShip::Check()\n{{\n{body}}}\n"


def warnings_of(repo, capsys):
    rc = lint_claims.main(['--repo', str(repo)])
    out = capsys.readouterr().out.splitlines()
    return rc, [ln for ln in out if 'line-macro' in ln], out[-2]


def test_a_claimed_function_using_a_line_macro_without_a_directive_is_flagged(tmp_path, capsys):
    repo = make_repo(tmp_path, {'a.cpp': line_fn(0x401000, '\tfn_x(__FILE__, __LINE__);\n')})
    rc, warns, summary = warnings_of(repo, capsys)
    assert rc == 0
    assert len(warns) == 1 and warns[0].startswith('op/a.cpp:4: line-macro: warning')
    assert '0x00401000' in warns[0]
    assert '1 claimed functions use one, 0 governed by #line, 1 flagged' in summary


def test_a_line_directive_before_the_use_governs_it(tmp_path, capsys):
    body = '#line 3504\n\tfn_x(__FILE__, __LINE__);\n#line 7\n'
    text = line_fn(0x401000, body) + line_fn(0x401100, '\tfn_y();\n', '#line 900\n') \
        + line_fn(0x401200, '\tassert(1);\n', '#line 12\n')
    repo = make_repo(tmp_path, {'a.cpp': text})
    rc, warns, summary = warnings_of(repo, capsys)
    assert rc == 0 and warns == []
    assert '2 claimed functions use one, 2 governed by #line, 0 flagged' in summary


def test_a_directive_in_an_earlier_function_does_not_govern_a_later_one(tmp_path, capsys):
    text = line_fn(0x401000, '#line 5\n\tassert(1);\n') + line_fn(0x401100, '\tassert(2);\n')
    repo = make_repo(tmp_path, {'a.cpp': text})
    rc, warns, summary = warnings_of(repo, capsys)
    assert len(warns) == 1 and '0x00401100' in warns[0]
    assert '2 claimed functions use one, 1 governed by #line, 1 flagged' in summary


def test_a_project_macro_is_recognised_through_other_macros(tmp_path, capsys):
    header = ('#define WHERE_ __LINE__\n'
              '#define SAY(a) \\\n   fn_say(a, WHERE_)\n'
              '#define SAYMORE(a) { SAY(a); }\n')
    repo = make_repo(tmp_path, {'h.h': header,
                                'a.cpp': line_fn(0x401000, '\tSAYMORE("x");\n')})
    rc, warns, summary = warnings_of(repo, capsys)
    assert rc == 0 and len(warns) == 1
    assert '1 claimed functions use one' in summary


def test_uses_in_comments_and_strings_are_ignored(tmp_path, capsys):
    body = '\t// assert(x) and __LINE__\n\tfn_x("assert __FILE__");\n\t/* assert(y) */\n'
    repo = make_repo(tmp_path, {'a.cpp': line_fn(0x401000, body)})
    rc, warns, summary = warnings_of(repo, capsys)
    assert warns == []
    assert '0 claimed functions use one' in summary


def test_an_unclaimed_function_is_not_reported(tmp_path, capsys):
    text = 'void tTestShip::Check()\n{\n\tassert(1);\n}\n'
    repo = make_repo(tmp_path, {'a.cpp': text})
    rc, warns, summary = warnings_of(repo, capsys)
    assert rc == 0 and warns == []
    assert '0 claimed functions use one' in summary


def test_warnings_do_not_reach_the_baseline_or_the_exit_status(tmp_path, capsys):
    repo = make_repo(tmp_path, {'a.cpp': line_fn(0x401000, '\tassert(1);\n')}, baseline=[])
    assert lint_claims.main(['--repo', str(repo), '--write-baseline']) == 0
    capsys.readouterr()
    assert (tmp_path / 'analysis/results/lint_baseline.tsv').read_text() == \
        'check\tpath\taddress\treason\n'
    assert lint_claims.main(['--repo', str(repo)]) == 0


def test_a_project_assert_without_a_line_is_not_flagged(tmp_path, capsys):
    repo = make_repo(tmp_path, {'t.h': '#define assert(x) { if (!(x)) throw 1; }\n',
                                'a.cpp': '#include "t.h"\n' + line_fn(0x401000, '\tassert(1);\n')})
    rc, warns, summary = warnings_of(repo, capsys)
    assert warns == [] and '0 claimed functions use one' in summary


def test_a_project_assert_with_a_line_is_flagged(tmp_path, capsys):
    repo = make_repo(tmp_path, {'t.h': '#define assert(x) fn_fail(__LINE__)\n',
                                'a.cpp': '#include "t.h"\n' + line_fn(0x401000, '\tassert(1);\n')})
    rc, warns, summary = warnings_of(repo, capsys)
    assert len(warns) == 1 and '1 claimed functions use one' in summary


def test_assert_with_no_project_definition_is_the_built_in(tmp_path, capsys):
    repo = make_repo(tmp_path, {'a.cpp': line_fn(0x401000, '\tassert(1);\n')})
    rc, warns, summary = warnings_of(repo, capsys)
    assert len(warns) == 1


def test_assert_defined_two_ways_follows_the_included_header(tmp_path, capsys):
    repo = make_repo(tmp_path, {'t.h': '#define assert(x) fn_fail(__LINE__)\n',
                                'u.h': '#define assert(x) { }\n',
                                'a.cpp': '#include "u.h"\n' + line_fn(0x401000, '\tassert(1);\n'),
                                'b.cpp': '#include "t.h"\n' + line_fn(0x401100, '\tassert(1);\n'),
                                'c.cpp': line_fn(0x401200, '\tassert(1);\n')})
    rc, warns, summary = warnings_of(repo, capsys)
    assert len(warns) == 1 and 'op/b.cpp' in warns[0]


# --- falls-through -----------------------------------------------------------------------------
# A hand-built PE image: one .text section at 0x401000 (image base 0x400000, section at 0x1000,
# raw data at file offset 0x200, 0x90 bytes). Offsets below are from 0x401000; every byte is
# written out. Gaps are 0xCC.
#
#   0x00  33 C0 C3                  f1, 3 bytes, ends in ret
#   0x10  6A 00 E8 E9 FF FF FF      f2, 7 bytes, ends in call (to f1); 0x17 is called by f4: ok
#   0x17  C3                        f3, reached by f4's call
#   0x20  E8 F2 FF FF FF C3         f4, 6 bytes, ends in ret; its call goes to 0x17
#   0x30  6A 00 E8 E0 FF FF FF      f5, 7 bytes, ends in call (to 0x17); 0x37 refers to nothing
#   0x37  C3                        f5's unreferenced continuation
#   0x40  6A 00 E8 B9 FF FF FF 90 90 90   f6, 10 bytes with three nops of padding, ends in call
#   0x4A  C3                        f6's unreferenced continuation
#   0x50  6A 00 E8 A9 FF FF FF      f7, 7 bytes, ends in call; CC CC CC, then 0x5A is referenced
#   0x5A  C3                        f8, referenced by the dword at 0x60
#   0x60  5A 10 40 00               a pointer to f8
#   0x70  6A 00 E8 89 FF FF FF      f9, 7 bytes, ends in call; 0x77 is referenced by the dword
#   0x77  C3                        at 0x80
#   0x80  77 10 40 00               a pointer to 0x77
IMAGE_PIECES = {
    0x00: '33C0C3',
    0x10: '6A00E8E9FFFFFF',
    0x17: 'C3',
    0x20: 'E8F2FFFFFFC3',
    0x30: '6A00E8E0FFFFFF',
    0x37: 'C3',
    0x40: '6A00E8B9FFFFFF909090',
    0x4A: 'C3',
    0x50: '6A00E8A9FFFFFF',
    0x5A: 'C3',
    0x60: '5A104000',
    0x70: '6A00E889FFFFFF',
    0x77: 'C3',
    0x80: '77104000',
}
# (address, size) of the claims, as functions.csv would give them
FALL_CLAIMS = {'f1': (0x401000, 3), 'f2': (0x401010, 7), 'f4': (0x401020, 6),
               'f5': (0x401030, 7), 'f6': (0x401040, 10), 'f7': (0x401050, 7),
               'f9': (0x401070, 7)}


def build_pe(path):
    text = bytearray(b'\xcc' * 0x90)
    for off, hexbytes in IMAGE_PIECES.items():
        b = bytes.fromhex(hexbytes)
        text[off:off + len(b)] = b
    head = bytearray(0x200)
    head[0:2] = b'MZ'
    struct.pack_into('<I', head, 0x3C, 0x40)
    head[0x40:0x44] = b'PE\0\0'
    struct.pack_into('<HHIIIHH', head, 0x44, 0x14C, 1, 0, 0, 0, 0xE0, 0x102)
    struct.pack_into('<I', head, 0x58 + 28, 0x400000)             # ImageBase
    struct.pack_into('<8sIIII', head, 0x58 + 0xE0, b'.text', 0x90, 0x1000, 0x90, 0x200)
    path.write_bytes(bytes(head) + bytes(text))
    return path


def fall_repo(tmp_path, names=tuple(FALL_CLAIMS), matched=None, baseline=None):
    files = {'fall.c': ''.join(
        f'// FUNCTION: STARFLEETOP 0x{FALL_CLAIMS[n][0]:08x}\nvoid {n}() {{ x(); }}\n\n'
        for n in sorted(names, key=lambda n: FALL_CLAIMS[n]))}
    return make_repo(tmp_path, files, matched=matched, baseline=baseline,
                     functions=[(f'{FALL_CLAIMS[n][0]:08x}', FALL_CLAIMS[n][1], n, '')
                                for n in names])


def fall_run(tmp_path, capsys, *extra):
    exe = build_pe(tmp_path / 'image.exe')
    return run(tmp_path, capsys, '--exe', str(exe), '--no-hash', *extra)


def fall_addresses(out):
    return sorted(ln.split('FUNCTION ')[1].split(' ')[0] for ln in out if 'falls-through:' in ln)


def test_a_claim_ending_in_a_call_with_nothing_after_it_is_a_break(tmp_path, capsys):
    fall_repo(tmp_path)
    rc, out = fall_run(tmp_path, capsys)
    # f5: 0x401037 is referenced by nothing; f6: padding stripped, ends in a call, 0x40104a the same
    assert fall_addresses(out) == ['0x00401030', '0x00401040']
    assert rc == 1
    assert out[0].startswith('op/fall.c:') and 'ends in a call and nothing refers to 0x00401037' in out[0]
    assert 'nothing refers to 0x0040104a' in out[1]


def test_ret_a_referenced_next_and_padding_before_a_referenced_next_pass(tmp_path, capsys):
    # f1 ends in ret; f2 in a call with its next (0x401017) the target of f4's call; f7 ends in a
    # call, three CC follow and the function after them is a pointer's target; f9's next is a
    # pointer's target directly
    fall_repo(tmp_path, ('f1', 'f2', 'f4', 'f7', 'f9'))
    rc, out = fall_run(tmp_path, capsys)
    assert out == [] and rc == 0


def test_an_exact_claim_that_falls_through_is_not_excused_by_the_baseline(tmp_path, capsys):
    fall_repo(tmp_path, ('f5', 'f6'), matched={'0x00401030': (7, True), '0x00401040': (10, False)},
              baseline=[('falls-through', 'op/fall.c', '0x00401030', 'wrongly baselined'),
                        ('falls-through', 'op/fall.c', '0x00401040', 'known')])
    rc, out = fall_run(tmp_path, capsys)
    assert fall_addresses(out) == ['0x00401030']    # f6 is known, f5 is exact and still fails
    assert 'it is exact, so the baseline cannot excuse it' in out[0]
    assert rc == 1


def test_a_written_baseline_leaves_out_an_exact_fall_through(tmp_path, capsys):
    fall_repo(tmp_path, ('f5', 'f6'), matched={'0x00401030': (7, True), '0x00401040': (10, False)},
              baseline=[])
    rc, _ = fall_run(tmp_path, capsys, '--write-baseline')
    rows = (tmp_path / 'analysis/results/lint_baseline.tsv').read_text().splitlines()
    assert rc == 0 and len(rows) == 2 and rows[1].split('\t')[:3] == [
        'falls-through', 'op/fall.c', '0x00401040']


def test_without_an_executable_the_rule_is_skipped_with_an_info_line(tmp_path, capsys):
    fall_repo(tmp_path, ('f5',), baseline=[('falls-through', 'op/fall.c', '0x00401030', 'known')])
    rc = lint_claims.main(['--repo', str(tmp_path), '--exe', str(tmp_path / 'absent.exe')])
    out = capsys.readouterr().out.splitlines()
    assert out[0].startswith('lint_claims: INFO no executable at ') and 'skipped' in out[0]
    assert not any('falls-through:' in ln for ln in out)    # no break, and the row is not stale
    assert rc == 0


def test_without_an_executable_a_baseline_with_fall_through_rows_is_not_rewritten(tmp_path, capsys):
    fall_repo(tmp_path, ('f5',), baseline=[('falls-through', 'op/fall.c', '0x00401030', 'known')])
    before = (tmp_path / 'analysis/results/lint_baseline.tsv').read_text()
    rc = lint_claims.main(['--repo', str(tmp_path), '--exe', str(tmp_path / 'absent.exe'),
                           '--write-baseline'])
    err = capsys.readouterr().err
    assert rc == 2 and '--write-baseline needs the executable' in err
    assert (tmp_path / 'analysis/results/lint_baseline.tsv').read_text() == before


def test_an_executable_that_is_not_the_retail_file_is_refused(tmp_path, capsys):
    fall_repo(tmp_path, ('f5',))
    exe = build_pe(tmp_path / 'image.exe')
    rc = lint_claims.main(['--repo', str(tmp_path), '--exe', str(exe)])
    assert rc == 2 and 'is not the retail file' in capsys.readouterr().err


# --- the symbol form ---------------------------------------------------------------------------

def test_a_claim_by_symbol_is_a_claim_on_its_address_with_no_body(tmp_path, capsys):
    src = (fn('00401000', 'fn_a')
           + '// FUNCTION: STARFLEETOP 0x00401100 ??_FtTestCaptain@@QAEXXZ\n\n'
           + fn('00401200', 'fn_c'))
    stacks = lint_claims.read_stacks(src)
    assert [(s.anns, s.def_line, s.body is None) for s in stacks] == [
        ([('FUNCTION', 0x00401000, 1)], 2, False),
        ([('FUNCTION', 0x00401100, 7)], 7, True),
        ([('FUNCTION', 0x00401200, 9)], 10, False)]
    # In address order it passes; its claim is checked like any other (here, a listed fragment).
    repo = make_repo(tmp_path, {'unsorted/fn_00401000.cpp': src})
    assert run(repo, capsys) == (0, [])


def test_a_claim_by_symbol_out_of_address_order_is_a_break(tmp_path, capsys):
    src = (fn('00401000', 'fn_a') + fn('00401100', 'fn_b')
           + '// FUNCTION: STARFLEETOP 0x00401500 ??_FtTestCaptain@@QAEXXZ\n\n'
           + fn('00401200', 'fn_c') + fn('00401300', 'fn_d'))
    repo = make_repo(tmp_path, {'unsorted/fn_00401000.cpp': src})
    rc, out = run(repo, capsys)
    assert rc == 1
    assert out == ['op/unsorted/fn_00401000.cpp:13: address-order: 0x00401500 is out of address '
                   'order: it sits after 0x00401100 (line 7) and before 0x00401200 (line 15)']
