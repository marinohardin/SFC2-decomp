"""The loop's scoped round checks (harness/README.md, "Scoped round checks"): which whole-tree
check each round gets, the periodic and end-of-run full checks, and the lane stop with the
suspect commits when one is red. The loop runs in a scratch git repository with stand-ins for the
verifier, the recorder, the agent and the whole-tree step (test_lanes_source_only.py); no
compiler, no network, no real clock."""
import os

from test_lanes_source_only import _attempts, _git, _lane_repo, _run_loop

# Stands in for harness/lib/wholetree.py: logs its arguments, one line a run, and fails when they
# are exactly WT_FAIL.
WHOLETREE_STUB = '''import os, sys
args = ' '.join(sys.argv[1:])
with open(os.environ['WT_LOG'], 'a') as f:
    f.write((args or '-') + '\\n')
if args == os.environ.get('WT_FAIL'):
    print('The whole-tree checks failed.')
    sys.exit(1)
'''

HEADER_AGENT = '''#!/usr/bin/env python3
import json
with open('op/a.cpp', 'a') as f:
    f.write('int edited;\\n')
with open('op/a.h', 'w') as f:
    f.write('int declared;\\n')
print(json.dumps({"type": "result", "subtype": "success", "is_error": False, "result": "done",
                  "num_turns": 1, "total_cost_usd": 0, "usage": {"input_tokens": 0,
                  "output_tokens": 0, "cache_read_input_tokens": 0,
                  "cache_creation_input_tokens": 0}}))
'''


def _scoped_lane(tmp_path, fail=None, **extra):
    """A lane whose op/UNITS.tsv lists a.cpp, with the whole-tree step stubbed."""
    repo, state, env = _lane_repo(tmp_path, with_table=True)
    (repo / 'harness' / 'lib' / 'wholetree.py').write_text(WHOLETREE_STUB)
    (repo / 'op' / 'UNITS.tsv').write_text('unit\tfirst\tlast\na.cpp\t0x00401000\t0x00401000\n')
    _git(repo, 'add', '-A')
    _git(repo, '-c', 'user.name=T', '-c', 'user.email=t@example.invalid', 'commit', '-q',
         '-m', 'stub the whole-tree checks')
    log = tmp_path / 'wt-log'
    env = dict(env, HARNESS_WHOLETREE='1', WT_LOG=str(log))
    env.update(extra)
    if fail:
        env['WT_FAIL'] = fail
    return repo, state, env, log


def _runs(log):
    return log.read_text().splitlines() if log.exists() else []


def test_a_round_that_changed_only_its_unit_gets_the_scoped_check_and_the_run_ends_with_a_full_one(
        tmp_path):
    repo, state, env, log = _scoped_lane(tmp_path)
    r = _run_loop(repo, env)
    assert r.returncode == 0, r.stdout + r.stderr
    start = _runs(log)[0]
    assert start.startswith('--verify-log ')
    assert _runs(log)[1:] == ['--scope scoped', '--scope full']
    assert 'OK    the full whole-tree check at the end of the run passed' in r.stdout
    assert [x['outcome'] for x in _attempts(state)] == ['exact']


def test_a_header_change_the_scan_cannot_follow_gets_the_full_check_and_no_second_one(tmp_path):
    # The image's compiler: its own headers are not on this machine, so the scan is not trusted.
    repo, state, env, log = _scoped_lane(tmp_path, HARNESS_COMPILER='docker')
    (tmp_path / 'agent.py').write_text(HEADER_AGENT)
    r = _run_loop(repo, env)
    assert r.returncode == 0, r.stdout + r.stderr
    assert _runs(log)[1:] == ['--scope full']
    assert ("INFO  0x00401000: a full whole-tree check: the include scan cannot be trusted: the "
            "compiler's own include folder is not on this machine, so a header reached through "
            "it cannot be followed") in r.stdout
    assert sorted(_git(repo, 'show', '--format=', '--name-only', 'HEAD').split()) == \
        ['analysis/symbols/STARFLEETOP.tsv', 'op/a.cpp', 'op/a.h']


def test_a_header_change_gets_a_check_scoped_to_the_units_that_read_it(tmp_path):
    tools = tmp_path / 'tools'
    (tools / 'msvc6' / 'msvc6.4' / 'Include').mkdir(parents=True)
    repo, state, env, log = _scoped_lane(tmp_path, HARNESS_COMPILER='native',
                                         SFCOP_TOOLS=str(tools))
    (repo / 'op' / 'b.cpp').write_text('#include "a.h"\n')
    (repo / 'op' / 'c.cpp').write_text('int c;\n')
    (repo / 'op' / 'a.h').write_text('int declared_before;\n')
    (repo / 'harness' / 'units.json').write_text(
        '{"module": "STARFLEETOP", "default_profile": "p", "profiles": {"p": {"compiler": "6.4", '
        '"include_first": ["."], "flags": "/c"}}, "units": {"a.cpp": {}, "b.cpp": {}, '
        '"c.cpp": {}}}\n')
    (repo / 'op' / 'UNITS.tsv').write_text('unit\tfirst\tlast\na.cpp\t0x00401000\t0x00401000\n'
                                           'b.cpp\t0x00401100\t0x00401100\n'
                                           'c.cpp\t0x00401200\t0x00401200\n')
    _git(repo, 'add', '-A')
    _git(repo, '-c', 'user.name=T', '-c', 'user.email=t@example.invalid', 'commit', '-q',
         '-m', 'b.cpp reads a.h')
    (tmp_path / 'agent.py').write_text(HEADER_AGENT)
    r = _run_loop(repo, env)
    assert r.returncode == 0, r.stdout + r.stderr
    assert _runs(log)[1:] == ['--scope scoped', '--scope full']
    assert 'INFO  0x00401000: a scoped whole-tree check (1 unit include a.h)' in r.stdout
    assert 'OK    the full whole-tree check at the end of the run passed' in r.stdout


def test_forced_full_mode_checks_every_round_in_full_as_before(tmp_path):
    repo, state, env, log = _scoped_lane(tmp_path, HARNESS_WHOLETREE='full',
                                         HARNESS_WHOLETREE_EVERY='1')
    r = _run_loop(repo, env)
    assert r.returncode == 0, r.stdout + r.stderr
    assert _runs(log)[1:] == ['--scope full']        # no periodic and no end-of-run check
    assert 'a full whole-tree check:' not in r.stdout


def test_a_red_periodic_full_check_stops_the_lane_and_names_the_suspect_commits(tmp_path):
    repo, state, env, log = _scoped_lane(tmp_path, fail='--scope full',
                                         HARNESS_WHOLETREE_EVERY='1')
    r = _run_loop(repo, env)
    assert r.returncode == 2, r.stdout + r.stderr
    assert _runs(log)[1:] == ['--scope scoped', '--scope full']
    assert 'INFO  the periodic full whole-tree check (every 1 committed rounds): a full ' \
           'whole-tree check' in r.stdout
    assert 'ERROR the periodic full whole-tree check (every 1 committed rounds) failed' in r.stderr
    suspects = [x for x in r.stderr.splitlines() if x.endswith('(since the last green full check)')]
    assert [x.split(' ', 3)[3] for x in suspects] == \
        ['feat(op): match f (0x00401000) (since the last green full check)']
    assert 'stopping the lane' in r.stderr
    # Nothing is reverted: the round's commit stays, and its attempt is logged as exact.
    assert _git(repo, 'log', '-1', '--format=%s').strip() == 'feat(op): match f (0x00401000)'
    assert [x['outcome'] for x in _attempts(state)] == ['exact']
    assert not (state / 'claims' / '0x00401000').exists()


def test_a_red_full_check_at_the_end_of_the_run_stops_with_the_suspects_too(tmp_path):
    repo, state, env, log = _scoped_lane(tmp_path, fail='--scope full')
    r = _run_loop(repo, env)
    assert r.returncode == 2, r.stdout + r.stderr
    assert 'ERROR the full whole-tree check at the end of the run failed' in r.stderr
    assert 'feat(op): match f (0x00401000) (since the last green full check)' in r.stderr


def test_a_red_scoped_round_is_undone_and_the_reset_tree_gets_the_same_scope(tmp_path):
    repo, state, env, log = _scoped_lane(tmp_path, fail='--scope scoped')
    r = _run_loop(repo, env)
    # The reset tree's own scoped check fails too, so the tree was red before the session.
    assert r.returncode == 2, r.stdout + r.stderr
    assert _runs(log)[1:] == ['--scope scoped', '--scope scoped']
    assert 'the tree was red before the session' in r.stderr
    assert _git(repo, 'log', '-1', '--format=%s').strip() == 'stub the whole-tree checks'


def test_the_off_switch_runs_no_full_check(tmp_path):
    repo, state, env, log = _scoped_lane(tmp_path, HARNESS_WHOLETREE='0')
    r = _run_loop(repo, env)
    assert r.returncode == 0, r.stdout + r.stderr
    assert _runs(log)[1:] == ['--scope auto']         # the step itself turns itself off
    assert not os.path.exists(state / 'wholetree-green.json')


def test_an_improved_round_counts_towards_the_periodic_full_check(tmp_path):
    repo, state, env, log = _scoped_lane(tmp_path, HARNESS_WHOLETREE_EVERY='1')
    stub = repo / 'harness' / 'update-matched-set.sh'
    text = stub.read_text().replace('dict(address=a, score=100.0, exact=True,',
                                    'dict(address=a, score=60.0, exact=False,')
    assert 'score=60.0' in text
    stub.write_text(text)
    _git(repo, 'add', '-A')
    _git(repo, '-c', 'user.name=T', '-c', 'user.email=t@example.invalid', 'commit', '-q',
         '-m', 'report an improvement')
    r = _run_loop(repo, env)
    assert r.returncode == 0, r.stdout + r.stderr
    assert [x['outcome'] for x in _attempts(state)] == ['improved']
    assert _runs(log)[1:] == ['--scope scoped', '--scope full']
    assert 'OK    the periodic full whole-tree check (every 1 committed rounds) passed' in r.stdout


def test_a_lane_whose_green_record_cannot_be_written_does_not_start(tmp_path):
    repo, state, env, log = _scoped_lane(tmp_path)
    (state / 'wholetree-green.json').mkdir(parents=True)   # a folder where the record goes
    r = _run_loop(repo, env)
    assert r.returncode == 2, r.stdout + r.stderr
    assert 'ERROR could not record the green full check in ' in r.stderr
    assert len(_runs(log)) == 1                            # the start's check only
    assert _attempts(state) == []
