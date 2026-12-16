"""The include scan of the scoped round check (harness/lib/includers.py) and the scope it gives a
round that changed headers (harness/lib/fullcheck.py `decide`). The units, headers and include
folders are invented, in a scratch folder; nothing is compiled. Expected values are written out by
hand."""
import subprocess

import pytest

from harness.lib import fullcheck, includers, paths

UNITS = {'a/one.cpp', 'a/two.cpp', 'b/three.cpp'}


@pytest.fixture
def tree(tmp_path):
    """Three units under op/: one.cpp includes a/direct.h and <compiler.h>; two.cpp includes
    a/outer.h (inside `#if 0`, still followed), which includes inner.h beside it, which includes
    <common/deep.h> from the port folder; three.cpp includes b/own.h. The compiler's include folder
    holds compiler.h, which includes "port_hook.h", which only the port folder has. Nobody
    includes a/lonely.h."""
    op = tmp_path / 'op'
    for rel, text in {
        'a/one.cpp': '#include "direct.h"\n#include <compiler.h>\n',
        'a/two.cpp': '#if 0\n#include "outer.h"\n#endif\n',
        'b/three.cpp': '#include "own.h"\n',
        'a/direct.h': '',
        'a/outer.h': '#include "inner.h"\n',
        'a/inner.h': '#include <common/deep.h>\n',
        'port/common/deep.h': '',
        'port/port_hook.h': '',
        'a/lonely.h': '',
        'b/own.h': '',
    }.items():
        (op / rel).parent.mkdir(parents=True, exist_ok=True)
        (op / rel).write_text(text)
    fixed = tmp_path / 'msvc' / 'Include'
    fixed.mkdir(parents=True)
    (fixed / 'compiler.h').write_text('#include "port_hook.h"\n')
    cfg = {'profiles': {'p': {'include_first': ['.', 'port'], 'flags': '/c'}},
           'default_profile': None, 'units': {u: {'profile': 'p'} for u in UNITS}}

    def scan(headers):
        return includers.scan(headers, cfg=cfg, src_root=str(op), environ={}, fixed=str(fixed))
    scan.op = op
    scan.cfg = cfg
    return scan


def test_a_header_a_unit_includes_directly_is_read_by_that_unit_only(tree):
    assert tree(['a/direct.h']) == {'a/direct.h': ['a/one.cpp']}


def test_a_header_reached_through_other_headers_is_read_by_the_unit_at_the_top(tree):
    assert tree(['a/inner.h', 'port/common/deep.h']) == {
        'a/inner.h': ['a/two.cpp'], 'port/common/deep.h': ['a/two.cpp']}


def test_a_header_reached_through_a_compiler_header_is_read_too(tree):
    assert tree(['port/port_hook.h']) == {'port/port_hook.h': ['a/one.cpp']}


def test_a_header_nobody_includes_has_no_readers(tree):
    assert tree(['a/lonely.h']) == {'a/lonely.h': []}


def test_a_new_header_that_an_include_search_probes_first_counts_as_read(tree):
    # inner.h's <common/deep.h> is looked for in op/ before op/port/, so a new op/common/deep.h
    # would shadow the port's: two.cpp reads it. Nothing looks for op/own.h.
    assert tree(['common/deep.h', 'own.h']) == {'common/deep.h': ['a/two.cpp'], 'own.h': []}


def test_a_macro_include_cannot_be_trusted(tree):
    (tree.op / 'b' / 'three.cpp').write_text('#include HEADER_NAME\n')
    with pytest.raises(includers.Untrusted, match=r'b/three.cpp has an #include the scan cannot '
                                                  r'follow \(a macro\)'):
        tree(['a/direct.h'])


def test_a_unit_without_a_profile_cannot_be_trusted(tree):
    tree.cfg['units']['b/three.cpp'] = {'profile': 'missing'}
    with pytest.raises(includers.Untrusted, match='b/three.cpp has no compile profile'):
        tree(['a/direct.h'])


def test_without_the_compilers_include_folder_the_scan_cannot_be_trusted(tree, monkeypatch):
    monkeypatch.setattr(includers.cache, 'compiler_include_dir', lambda cl, version: None)
    with pytest.raises(includers.Untrusted, match="compiler's own include folder"):
        includers.scan(['a/direct.h'], cfg=tree.cfg, src_root=str(tree.op), environ={})


@pytest.mark.parametrize('rel, want', [('a/x.h', True), ('a/x.HPP', True), ('a/x.inl', True),
                                       ('xtree', True), ('UNITS.tsv', False), ('a/x.cpp', False),
                                       ('README.md', False)])
def test_what_counts_as_a_header(rel, want):
    assert includers.is_header(rel) is want


# --- the scope a round gets ---------------------------------------------------------------------

def readers_of(table):
    def readers(headers):
        readers.asked = sorted(headers)
        return {h: table.get(h, []) for h in headers}
    return readers


def test_a_round_that_changed_a_header_is_scoped_to_its_readers_and_its_own_units():
    r = readers_of({'a/direct.h': ['a/one.cpp'], 'a/inner.h': ['a/two.cpp', 'b/three.cpp']})
    assert fullcheck.decide({}, files={'a/one.cpp', 'a/direct.h', 'a/inner.h'}, units=UNITS,
                            readers=r) == (
        'scoped', '(2 units include a/direct.h, a/inner.h)',
        {'a/one.cpp', 'a/two.cpp', 'b/three.cpp'})
    assert r.asked == ['a/direct.h', 'a/inner.h']


def test_one_reader_is_said_in_the_singular_and_no_reader_is_still_scoped():
    assert fullcheck.decide({}, files={'a/direct.h'}, units=UNITS,
                            readers=readers_of({'a/direct.h': ['a/one.cpp']})) == (
        'scoped', '(1 unit include a/direct.h)', {'a/one.cpp'})
    assert fullcheck.decide({}, files={'a/lonely.h'}, units=UNITS, readers=readers_of({})) == (
        'scoped', '(0 units include a/lonely.h)', set())


def test_a_round_of_unit_sources_only_is_scoped_to_them_without_a_scan():
    def readers(headers):
        raise AssertionError('no scan for a round without headers')
    assert fullcheck.decide({}, files={'a/one.cpp'}, units=UNITS, readers=readers) == (
        'scoped', '', {'a/one.cpp'})
    # A grouped round (several targets of one unit) changes that one unit and maybe a header.
    assert 'a/one.cpp' in fullcheck.decide({}, files={'a/one.cpp', 'a/lonely.h'}, units=UNITS,
                                           readers=readers_of({}))[2]


@pytest.mark.parametrize('files, why', [
    ({'a/direct.h', 'UNITS.tsv'},
     "the round changed a file that is neither a header nor a unit's own source: UNITS.tsv"),
    ({'a/direct.h', 'a/new.cpp'},
     "the round changed a file that is neither a header nor a unit's own source: a/new.cpp"),
    ({'README.md'},
     "the round changed a file that is neither a header nor a unit's own source: README.md"),
])
def test_a_file_that_is_neither_a_header_nor_a_unit_source_forces_the_full_check(files, why):
    assert fullcheck.decide({}, files=files, units=UNITS, readers=readers_of({})) == (
        'full', why, set())


def test_a_deleted_header_forces_the_full_check():
    assert fullcheck.decide({}, files={'a/direct.h': 'D'}, units=UNITS,
                            readers=readers_of({})) == (
        'full', 'the round deleted a file: a/direct.h', set())


def test_an_extensionless_file_no_unit_reads_forces_the_full_check():
    assert fullcheck.decide({}, files={'NOTES'}, units=UNITS, readers=readers_of({})) == (
        'full', 'the round changed a file that no unit reads and that is not named as a header: '
                'NOTES', set())
    assert fullcheck.decide({}, files={'xtree'}, units=UNITS,
                            readers=readers_of({'xtree': ['a/one.cpp']}))[0] == 'scoped'


def test_an_include_scan_that_cannot_be_trusted_forces_the_full_check():
    def readers(headers):
        raise includers.Untrusted('b/three.cpp has an #include the scan cannot follow (a macro), '
                                  'so it may read any header')
    assert fullcheck.decide({}, files={'a/direct.h'}, units=UNITS, readers=readers) == (
        'full', 'the include scan cannot be trusted: b/three.cpp has an #include the scan cannot '
                'follow (a macro), so it may read any header', set())


def test_the_scan_is_kept_for_the_same_tree_and_done_again_for_another(tmp_path, monkeypatch):
    monkeypatch.setattr(paths, 'STATE', str(tmp_path / 'state'))
    keys = iter(['k1', 'k1', 'k2'])
    monkeypatch.setattr(includers, 'tree_key', lambda changed: next(keys))
    calls = []

    def scanner(headers):
        calls.append(headers)
        return {h: ['a/one.cpp'] for h in headers}
    for _ in range(3):
        assert includers.readers(['a/direct.h'], changed=['a/direct.h'], scanner=scanner) == \
            {'a/direct.h': ['a/one.cpp']}
    assert calls == [['a/direct.h'], ['a/direct.h']]


def test_the_key_follows_head_the_changed_files_and_the_folders_outside(tmp_path, monkeypatch):
    repo, extra = tmp_path / 'repo', tmp_path / 'extra'
    (repo / 'op').mkdir(parents=True)
    extra.mkdir()
    (repo / 'op' / 'a.h').write_text('int a;\n')
    (repo / 'units.json').write_text('{}\n')
    (extra / 'sys.h').write_text('int s;\n')
    monkeypatch.setattr(paths, 'UNITS', str(repo / 'units.json'))
    for args in (['init', '-q'], ['add', '-A'],
                 ['-c', 'user.name=T', '-c', 'user.email=t@example.invalid', 'commit', '-q',
                  '-m', 'base']):
        subprocess.run(['git', *args], cwd=repo, check=True, capture_output=True)

    def key():
        return includers.tree_key(['a.h'], src_root=str(repo / 'op'), environ={},
                                  folders=[str(extra)])
    first = key()
    assert first and key() == first
    (repo / 'op' / 'a.h').write_text('int a; int b;\n')
    second = key()
    assert second != first
    (extra / 'new.h').write_text('')
    third = key()
    assert third != second
    (extra / 'new.h').unlink()
    assert key() == second
    assert includers.tree_key(['a.h'], src_root=str(tmp_path), environ={}, folders=[]) is None
