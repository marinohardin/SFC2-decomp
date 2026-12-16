"""Which whole-tree check a round gets and when a full one is due (harness/lib/fullcheck.py), and
the scope the whole-tree step passes to verify (harness/lib/wholetree.py). Git runs in scratch
repositories; no compile, no network. Expected values are written out by hand."""
import json
import subprocess

import pytest

from harness.lib import fullcheck, paths, standins, wholetree

UNITS = {'unsorted/a.cpp', 'unsorted/b.cpp'}


def no_readers(headers):
    return {h: [] for h in headers}


@pytest.mark.parametrize('files, want', [
    (set(), ('scoped', '')),
    ({'unsorted/a.cpp'}, ('scoped', '')),
    ({'unsorted/a.cpp', 'unsorted/b.cpp'}, ('scoped', '')),
    ({'unsorted/a.cpp', 'unsorted/a.h'}, ('scoped', '(0 units include unsorted/a.h)')),
    ({'unsorted/new.cpp'},
     ('full', "the round changed a file that is neither a header nor a unit's own source: "
              "unsorted/new.cpp")),
    ({'UNITS.tsv', 'a.h', 'b.h', 'c.h'},
     ('full', "the round changed a file that is neither a header nor a unit's own source: "
              "UNITS.tsv")),
    ({'UNITS.tsv', 'x.tsv', 'y.md', 'z.txt'},
     ('full', "the round changed a file that is neither a header nor a unit's own source: "
              "UNITS.tsv, x.tsv, y.md and 1 more")),
])
def test_only_a_header_or_a_units_own_source_keeps_the_check_scoped(files, want):
    assert fullcheck.scope({}, files=files, units=UNITS, readers=no_readers) == want


def test_the_mode_comes_from_harness_wholetree():
    assert fullcheck.scope({'HARNESS_WHOLETREE': '0'}, files=set(), units=UNITS) == \
        ('off', 'HARNESS_WHOLETREE=0')
    assert fullcheck.scope({'HARNESS_WHOLETREE': 'full'}, files=set(), units=UNITS) == \
        ('full', 'HARNESS_WHOLETREE=full')
    assert [fullcheck.mode({'HARNESS_WHOLETREE': v}) for v in ('1', '', 'FULL', '0')] == \
        ['scoped', 'scoped', 'full', 'off']


def test_unreadable_inputs_mean_the_full_check(monkeypatch):
    monkeypatch.setattr(fullcheck, 'changed', lambda src_root=None: None)
    assert fullcheck.scope({}, units=UNITS) == \
        ('full', 'git could not list the files the round changed')
    monkeypatch.setattr(fullcheck, 'unit_sources', lambda units_tsv=None: None)
    assert fullcheck.scope({}, files=set()) == ('full', 'op/UNITS.tsv could not be read')


def test_units_tsv_lists_unit_sources(tmp_path):
    f = tmp_path / 'UNITS.tsv'
    f.write_text('unit\tfirst\tlast\nunsorted/a.cpp\t0x1\t0x2\n\nSub/b.cpp\t0x3\t0x4\n')
    assert fullcheck.unit_sources(str(f)) == {'unsorted/a.cpp', 'Sub/b.cpp'}
    assert fullcheck.unit_sources(str(tmp_path / 'none.tsv')) is None


@pytest.mark.parametrize('value, want', [('', 10), ('3', 3), ('0', 0), ('-1', 10), ('x', 10)])
def test_every_comes_from_the_environment(value, want):
    assert fullcheck.every({'HARNESS_WHOLETREE_EVERY': value}) == want


def _git(repo, *args):
    return subprocess.run(['git', *args], cwd=repo, check=True, capture_output=True,
                          text=True).stdout


def _commit(repo, name):
    (repo / name).write_text(name + '\n')
    _git(repo, 'add', '-A')
    _git(repo, '-c', 'user.name=T', '-c', 'user.email=t@example.invalid', 'commit', '-q', '-m',
         f'feat(op): match {name}')


@pytest.fixture
def repo(tmp_path, monkeypatch):
    r = tmp_path / 'repo'
    r.mkdir()
    _git(r, 'init', '-q', '-b', 'grind/lane-x')
    _commit(r, 'base')
    monkeypatch.setattr(paths, 'REPO', str(r))
    monkeypatch.setattr(paths, 'STATE', str(tmp_path / 'state'))
    return r


def test_changed_asks_git_under_a_source_root_below_the_repository(repo):
    src = repo / 'op' / 'unsorted'
    src.mkdir(parents=True)
    for name in ('a.cpp', 'b.cpp', 'c.cpp'):
        (src / name).write_text(f'// {name}\n')
    (repo / 'op' / 'UNITS.tsv').write_text('unit\nunsorted/a.cpp\n')
    _commit(repo, 'notes.txt')
    (src / 'a.cpp').write_text('// a.cpp, edited\n')
    (src / 'b.cpp').unlink()
    (src / 'd.cpp').write_text('// d.cpp, new\n')
    (repo / 'notes.txt').write_text('outside the source root\n')
    root = str(repo / 'op')
    files = fullcheck.changed(root)
    assert files == {'unsorted/a.cpp': 'M', 'unsorted/b.cpp': 'D', 'unsorted/d.cpp': '?'}
    units = {'unsorted/a.cpp', 'unsorted/b.cpp', 'unsorted/c.cpp', 'unsorted/d.cpp'}
    assert fullcheck.scope({}, files=files, units=units) == \
        ('full', 'the round deleted a file: unsorted/b.cpp')
    _git(repo, 'checkout', '--', 'op/unsorted/b.cpp')
    assert fullcheck.scope({}, files=fullcheck.changed(root), units=units) == ('scoped', '')
    assert fullcheck.scope({}, files=fullcheck.changed(root), units=units - {'unsorted/d.cpp'}) \
        == ('full', "the round changed a file that is neither a header nor a unit's own "
                "source: unsorted/d.cpp")
    assert fullcheck.changed(str(repo.parent / 'not-a-repo')) is None


def test_the_counter_is_due_every_n_committed_rounds_and_a_green_check_resets_it(repo):
    env = {'HARNESS_WHOLETREE_EVERY': '3'}
    assert fullcheck.green() == 0
    assert [fullcheck.count(env) for _ in range(3)] == [False, False, True]
    assert fullcheck.count(env) is True                  # still due until a green check
    fullcheck.green()
    assert fullcheck.count(env) is False
    assert fullcheck.load()['rounds_since'] == 1


def test_the_default_is_ten_and_zero_means_only_at_the_end(repo):
    fullcheck.green()
    assert [fullcheck.count({}) for _ in range(10)] == [False] * 9 + [True]
    fullcheck.green()
    assert not any(fullcheck.count({'HARNESS_WHOLETREE_EVERY': '0'}) for _ in range(25))


def test_without_a_green_record_a_full_check_is_due_at_once(repo):
    assert fullcheck.count({}) is True
    assert fullcheck.pending() is True


def test_pending_and_suspects_name_the_commits_since_the_last_green_full_check(repo):
    fullcheck.green()
    assert fullcheck.pending() is False
    _commit(repo, 'one')
    _commit(repo, 'two')
    assert fullcheck.pending() is True
    assert [x.split(' ', 3)[3] for x in fullcheck.suspects()] == [
        'feat(op): match two (since the last green full check)',
        'feat(op): match one (since the last green full check)']
    fullcheck.green()
    assert fullcheck.pending() is False


def test_without_a_record_the_suspects_are_the_last_five(repo):
    for n in range(6):
        _commit(repo, f'f{n}')
    lines = fullcheck.suspects()
    assert len(lines) == 5
    assert lines[0].endswith('feat(op): match f5 (no green full check recorded; the last five on '
                             'the branch)')


def test_the_cli_prints_what_the_loop_reads(repo, capsys, monkeypatch):
    monkeypatch.setattr(fullcheck, 'changed', lambda src_root=None: {'unsorted/a.txt'})
    monkeypatch.setattr(fullcheck, 'unit_sources', lambda units_tsv=None: UNITS)
    monkeypatch.setattr(fullcheck, 'registry_changed', lambda: False)
    monkeypatch.setenv('HARNESS_WHOLETREE', '1')
    monkeypatch.setenv('HARNESS_WHOLETREE_EVERY', '1')
    assert fullcheck.main(['scope']) == 0
    assert capsys.readouterr().out == ("full the round changed a file that is neither a header "
                                       "nor a unit's own source: unsorted/a.txt\n")
    monkeypatch.setattr(fullcheck, 'changed', lambda src_root=None: {'unsorted/a.h'})
    monkeypatch.setattr(fullcheck.includers, 'readers',
                        lambda headers, changed=None: {'unsorted/a.h': ['unsorted/b.cpp']})
    assert fullcheck.main(['scope']) == 0
    assert capsys.readouterr().out == 'scoped (1 unit include unsorted/a.h)\n'
    monkeypatch.setattr(fullcheck, 'registry_changed', lambda: True)
    assert fullcheck.main(['scope']) == 0
    assert capsys.readouterr().out == 'full the round changed harness/units.json\n'
    assert fullcheck.main(['mode']) == 0 and capsys.readouterr().out == 'scoped\n'
    assert fullcheck.main(['green']) == 0
    with open(paths.STATE + '/wholetree-green.json') as f:
        assert json.load(f)['rounds_since'] == 0
    assert fullcheck.main(['count']) == 0 and capsys.readouterr().out == 'due\n'
    assert fullcheck.main(['pending']) == 1
    assert fullcheck.main(['nonsense']) == 2


# --- the scope reaches verify ------------------------------------------------------------------

OK_VERIFY = json.dumps(dict(exit=0, lines=[], results=[]))


@pytest.fixture
def commands(monkeypatch, tmp_path):
    monkeypatch.setattr(standins, 'check_report', lambda told=(), **kw: (None, []))
    monkeypatch.setattr(paths, 'STATE', str(tmp_path / 'state'))
    monkeypatch.setattr(fullcheck, 'changed', lambda src_root=None: {})
    monkeypatch.setattr(fullcheck, 'unit_sources', lambda units_tsv=None: UNITS)
    monkeypatch.setattr(fullcheck, 'registry_changed', lambda: False)
    calls = []

    def run(argv, env=None, timeout=None):
        calls.append(argv)
        return (0, OK_VERIFY if argv[0].endswith('build-and-verify.sh') else
                'lint_claims: 0 new (empty-body 0), 0 in the baseline, 0 stale baseline rows\n', '')
    run.calls = calls
    return run


def verify_argv(run):
    return [a for a in run.calls if a[0].endswith('build-and-verify.sh')][0][1:]


def test_the_scoped_check_runs_verify_with_reuse_and_the_full_one_without(commands):
    assert wholetree.check(commands, {}, scope='scoped') == (True, '')
    assert verify_argv(commands) == ['--all', '--json', '--reuse']
    assert wholetree.LAST_SCOPE == ['scoped', '']
    del commands.calls[:]
    assert wholetree.check(commands, {}, scope='full') == (True, '')
    assert verify_argv(commands) == ['--all', '--json']
    assert len(commands.calls) == 5      # the same five commands either way


def test_auto_asks_fullcheck_and_a_header_is_scoped_to_the_units_that_read_it(commands,
                                                                             monkeypatch):
    monkeypatch.setattr(fullcheck, 'changed', lambda src_root=None: {'unsorted/a.cpp'})
    wholetree.check(commands, {})
    rescore = paths.STATE + '/wholetree-rescore.txt'
    assert verify_argv(commands) == ['--all', '--json', '--reuse', '--rescore', rescore]
    with open(rescore) as f:
        assert f.read() == 'unsorted/a.cpp\n'
    del commands.calls[:]
    monkeypatch.setattr(fullcheck, 'changed', lambda src_root=None: {'unsorted/a.h'})
    monkeypatch.setattr(fullcheck.includers, 'readers',
                        lambda headers, changed=None: {'unsorted/a.h': ['unsorted/b.cpp']})
    for scope in ('auto', 'scoped'):
        del commands.calls[:]
        wholetree.check(commands, {}, scope=scope)
        assert verify_argv(commands) == ['--all', '--json', '--reuse', '--rescore', rescore]
        with open(rescore) as f:
            assert f.read() == 'unsorted/b.cpp\n'
        assert wholetree.LAST_SCOPE == ['scoped', '(1 unit include unsorted/a.h)']


def test_a_file_that_is_not_a_header_gets_the_full_check_even_when_scoped_was_asked(commands,
                                                                                    monkeypatch):
    monkeypatch.setattr(fullcheck, 'changed', lambda src_root=None: {'UNITS.tsv'})
    for scope in ('auto', 'scoped'):
        del commands.calls[:]
        wholetree.check(commands, {}, scope=scope)
        assert verify_argv(commands) == ['--all', '--json']
        assert wholetree.LAST_SCOPE == [
            'full', "the round changed a file that is neither a header nor a unit's own source: "
                    "UNITS.tsv"]


def test_forced_full_mode_is_the_full_check_whatever_the_caller_asks(commands, monkeypatch):
    monkeypatch.setattr(fullcheck, 'changed', lambda src_root=None: {'unsorted/a.cpp'})
    monkeypatch.setattr(fullcheck, 'unit_sources', lambda units_tsv=None: UNITS)
    for scope in ('auto', 'scoped', 'full'):
        del commands.calls[:]
        assert wholetree.check(commands, {'HARNESS_WHOLETREE': 'full'}, scope=scope) == (True, '')
        assert verify_argv(commands) == ['--all', '--json']
        assert len(commands.calls) == 5


def test_the_off_switch_still_runs_nothing_for_any_scope(commands):
    for scope in ('auto', 'scoped', 'full'):
        assert wholetree.check(commands, {'HARNESS_WHOLETREE': '0'}, scope=scope) == (True, '')
    assert commands.calls == []


def test_the_loops_own_all_is_a_full_check(commands):
    assert wholetree.check(commands, {}, verify_done=(0, 'OK x\n'), scope='scoped') == (True, '')
    assert wholetree.LAST_SCOPE[0] == 'full'
    assert not [a for a in commands.calls if a[0].endswith('build-and-verify.sh')]


def test_main_takes_a_scope_and_refuses_an_unknown_one(monkeypatch, capsys):
    seen = []
    monkeypatch.setattr(wholetree, 'check', lambda run=None, environ=None, verify_done=None,
                        scope='auto': seen.append(scope) or (True, ''))
    assert wholetree.main(['--scope', 'scoped']) == 0
    assert wholetree.main([]) == 0
    assert wholetree.main(['--scope', 'some']) == 2
    assert seen == ['scoped', 'auto']
