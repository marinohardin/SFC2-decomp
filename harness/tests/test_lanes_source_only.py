"""A grind lane commits source only (harness/README.md, "Lanes commit source only").

The loop runs in a scratch git repository holding a copy of the harness, with stand-ins for the
verifier, the recorder and the agent (no compiler, no network, no real clock). Expected values are
written out by hand.
"""
import json
import os
import shutil
import subprocess
import sys

import pytest

from harness.lib import loopio, matched, paths, workqueue

HARNESS = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ADDR = '0x00401000'

VERIFY_STUB = '''#!/bin/sh
case "$1" in --all) echo "RESULT OK"; exit 0 ;; esac
printf '{"status":"OK","exit":0,"lines":[],"results":[{"address":"%s","score":0.0,"exact":false}]}\\n' "$1"
'''

# Records the function in the lane's matched set (whatever HARNESS_MATCHED_SET names, as the real
# recorder does through harness/lib/paths.py), then reports exact, or a failure in 'fail' mode.
RECORD_STUB = '''#!/bin/sh
here=$(cd "$(dirname "$0")" && pwd)
PYTHONPATH="$(dirname "$here")" python3 - "$1" <<'EOF'
import json, os, sys
from harness.lib import matched, paths
a = sys.argv[1]
d = matched.load(paths.MATCHED_SET)
matched.record(d, int(a, 16), dict(name='f', symbol='?f@@YAXXZ', unit='a.cpp', size=4,
                                   score=100.0, exact=True), '2026-01-01')
matched.save(paths.MATCHED_SET, d)
code = 1 if os.environ.get('STUB_MODE') == 'fail' else 0
print(json.dumps(dict(status='OK', exit=code, lines=[], standins=[], results=[
    dict(address=a, score=100.0, exact=True, unit='a.cpp', symbol='?f@@YAXXZ', relocs=[
        dict(type='REL32', symbol='?fn_00401200@@YAXXZ', exe_address='0x00401200',
             status='ok', offset=1)])])))
EOF
'''

AGENT_STUB = '''#!/usr/bin/env python3
import json
with open('op/a.cpp', 'a') as f:
    f.write('int edited;\\n')
print(json.dumps({"type": "result", "subtype": "success", "is_error": False, "result": "done",
                  "num_turns": 1, "total_cost_usd": 0, "usage": {"input_tokens": 0,
                  "output_tokens": 0, "cache_read_input_tokens": 0,
                  "cache_creation_input_tokens": 0}}))
'''


def _git(repo, *args):
    return subprocess.run(['git', *args], cwd=repo, check=True, capture_output=True,
                          text=True).stdout


TABLE_HEAD = 'address\tkind\tname\tclass\tsymbol\tsymbol_evidence\tdeclaration\tevidence\n'
TABLE = (TABLE_HEAD
         + '0x00401000\tfunction\tf\t\t?old@@YAXXZ\tclaim\t\tclaim\n'
         + '0x00401200\tfunction\tfn_00401200\t\t\t\t\tnone\n')


def _lane_repo(tmp_path, with_table=False, table=None):
    repo = tmp_path / 'repo'
    shutil.copytree(HARNESS, repo / 'harness',
                    ignore=shutil.ignore_patterns('__pycache__', 'tests', 'proof'))
    for name, text in (('build-and-verify.sh', VERIFY_STUB), ('update-matched-set.sh', RECORD_STUB)):
        (repo / 'harness' / name).write_text(text)
    (repo / 'op').mkdir()
    (repo / 'op' / 'a.cpp').write_text('int a;\n')
    (repo / 'analysis' / 'results').mkdir(parents=True)
    (repo / 'analysis' / 'results' / 'matched_set.json').write_text(
        '{"version": 1, "functions": {}}\n')
    (repo / '.gitignore').write_text('__pycache__/\n')
    if with_table:
        (repo / 'op' / 'a.cpp').write_text('// FUNCTION: STARFLEETOP 0x00401000\nint a;\n')
        (repo / 'analysis' / 'symbols').mkdir()
        (repo / 'analysis' / 'symbols' / 'STARFLEETOP.tsv').write_text(table or TABLE)
        (repo / 'tools').mkdir()
        shutil.copy(os.path.join(os.path.dirname(HARNESS), 'tools', 'symbols.py'),
                    repo / 'tools' / 'symbols.py')
    agent = tmp_path / 'agent.py'
    agent.write_text(AGENT_STUB)
    agent.chmod(0o755)
    csv = tmp_path / 'functions.csv'
    csv.write_text('address,size,name,mangled,demangled,name_source,translation_unit,tu_evidence,'
                   'headers,is_library,library,kind,tags\n'
                   '00401000,4,f,,void f(void),rtti-class-recovery,,,,0,,function,\n'
                   + ('00401200,4,fn_00401200,,,,,,,0,,function,\n' if with_table else ''))
    _git(repo, 'init', '-q', '-b', 'grind/lane-x')
    _git(repo, 'add', '-A')
    _git(repo, '-c', 'user.name=T', '-c', 'user.email=t@example.invalid', 'commit', '-q', '-m', 'base')
    state = tmp_path / 'state'
    workqueue.save_queue(str(state / 'queue.json'), [
        dict(address=ADDR, name='f', size=4, named=True, similarity=0.0)], 't')
    env = {k: v for k, v in os.environ.items() if not k.startswith(('HARNESS_', 'ANTHROPIC'))}
    env.update(HARNESS_STATE=str(state), HARNESS_CLAUDE=str(agent), HARNESS_NO_LEAN='1',
               HARNESS_PACK='0', HARNESS_WHOLETREE='0', HARNESS_FAIL_SLEEP='0',
               HARNESS_FUNCTIONS=str(csv), SFCOP_ROOT=str(tmp_path / 'root'),
               PYTHONDONTWRITEBYTECODE='1', GIT_AUTHOR_NAME='T', GIT_AUTHOR_EMAIL='t@example.invalid',
               GIT_COMMITTER_NAME='T', GIT_COMMITTER_EMAIL='t@example.invalid')
    return repo, state, env


def _run_loop(repo, env, **extra):
    return subprocess.run(['sh', str(repo / 'harness' / 'loop.sh'), '--once'], cwd=repo,
                          capture_output=True, text=True, env=dict(env, **extra))


def test_a_lane_commits_source_only_with_a_trailer_and_keeps_its_scores_outside(tmp_path):
    repo, state, env = _lane_repo(tmp_path)
    r = _run_loop(repo, env)
    assert r.returncode == 0, r.stdout + r.stderr
    assert _git(repo, 'rev-list', '--count', 'HEAD').strip() == '2'
    assert _git(repo, 'show', '--format=', '--name-only', 'HEAD').split() == ['op/a.cpp']
    body = _git(repo, 'log', '-1', '--format=%B').rstrip()
    assert body.splitlines()[0] == 'feat(op): match f (0x00401000)'
    assert body.splitlines()[-1] == 'Harness-Score: STARFLEETOP 0x00401000 exact'
    # A real git trailer: the last paragraph, found by git itself.
    assert _git(repo, 'log', '-1', '--format=%(trailers:key=Harness-Score,valueonly)').strip() == \
        'STARFLEETOP 0x00401000 exact'
    parsed = subprocess.run(['git', 'interpret-trailers', '--parse'], cwd=repo, input=body,
                            capture_output=True, text=True).stdout
    assert parsed.strip() == 'Harness-Score: STARFLEETOP 0x00401000 exact'
    assert 'Co-Authored-By' not in body
    # The committed matched set and the lists are untouched; the lane's own set has the score.
    assert (repo / 'analysis/results/matched_set.json').read_text() == \
        '{"version": 1, "functions": {}}\n'
    assert _git(repo, 'status', '--porcelain') == ''
    lane = json.loads((state / 'matched_set.json').read_text())
    assert [(k, v['exact'], v['score']) for k, v in lane['functions'].items()] == \
        [(ADDR, True, 100.0)]


def test_a_lane_commits_the_symbol_table_with_the_source_and_the_trailer_stays_last(tmp_path):
    repo, state, env = _lane_repo(tmp_path, with_table=True)
    r = _run_loop(repo, env)
    assert r.returncode == 0, r.stdout + r.stderr
    assert sorted(_git(repo, 'show', '--format=', '--name-only', 'HEAD').split()) == \
        ['analysis/symbols/STARFLEETOP.tsv', 'op/a.cpp']
    text = (repo / 'analysis/symbols/STARFLEETOP.tsv').read_text()
    rows = {c[0]: c for c in (x.split('\t') for x in text.split('\n')[1:] if x)}
    # the claim row follows the rebuild; the unclaimed callee got the symbol its relocation names
    assert rows['0x00401000'][4:6] == ['?f@@YAXXZ', 'claim']
    assert rows['0x00401200'][4:6] == ['?fn_00401200@@YAXXZ', 'add']
    assert _git(repo, 'status', '--porcelain') == ''
    body = _git(repo, 'log', '-1', '--format=%B').rstrip()
    assert body.splitlines()[-1] == 'Harness-Score: STARFLEETOP 0x00401000 exact'
    assert _git(repo, 'log', '-1', '--format=%(trailers:key=Harness-Score,valueonly)').strip() == \
        'STARFLEETOP 0x00401000 exact'


def test_a_symbol_sync_that_fails_check_undoes_the_round_and_restores_the_table(tmp_path):
    bad = TABLE + '0x00409999\tfunction\tfn_00409999\t\t\t\t\tnone\n'    # no such function
    repo, state, env = _lane_repo(tmp_path, with_table=True, table=bad)
    r = _run_loop(repo, env)
    assert 'the symbol table sync failed' in r.stdout
    assert (repo / 'analysis/symbols/STARFLEETOP.tsv').read_text() == bad
    assert _git(repo, 'rev-list', '--count', 'HEAD').strip() == '1'
    assert _git(repo, 'status', '--porcelain') == ''


def test_a_round_that_is_undone_leaves_the_symbol_table_as_committed(tmp_path):
    repo, state, env = _lane_repo(tmp_path, with_table=True)
    r = _run_loop(repo, env, STUB_MODE='fail')
    assert r.returncode == 0, r.stdout + r.stderr
    assert (repo / 'analysis/symbols/STARFLEETOP.tsv').read_text() == TABLE
    assert _git(repo, 'rev-list', '--count', 'HEAD').strip() == '1'


def test_a_round_that_is_undone_restores_the_lanes_matched_set(tmp_path):
    repo, state, env = _lane_repo(tmp_path)
    r = _run_loop(repo, env, STUB_MODE='fail')
    assert r.returncode == 0, r.stdout + r.stderr
    assert _git(repo, 'rev-list', '--count', 'HEAD').strip() == '1'
    assert _git(repo, 'status', '--porcelain') == ''
    assert json.loads((state / 'matched_set.json').read_text())['functions'] == {}


def test_the_loop_seeds_the_lane_set_from_the_committed_one_and_tops_it_up(tmp_path):
    committed = tmp_path / 'committed.json'
    lane = tmp_path / 'lane.json'
    entry = dict(name='f', symbol='s', unit='a.cpp', size=4, exact=True, recorded='d')
    committed.write_text(json.dumps({'version': 1, 'functions': {
        '0x00401000': dict(entry, score=100.0), '0x00402000': dict(entry, score=90.0, exact=False)}}))
    loopio.seed_matched(str(lane), str(committed))
    assert sorted(json.loads(lane.read_text())['functions']) == ['0x00401000', '0x00402000']
    # The lane raised one and lost track of the other: its higher score stays, the missing one
    # comes back from the committed set.
    data = json.loads(lane.read_text())
    data['functions']['0x00402000'].update(score=95.0)
    del data['functions']['0x00401000']
    lane.write_text(json.dumps(data))
    loopio.seed_matched(str(lane), str(committed))
    got = json.loads(lane.read_text())['functions']
    assert (got['0x00401000']['score'], got['0x00402000']['score']) == (100.0, 95.0)


# --- the whole-tree checks see the round's symbol-table rows ----------------------------------

# Stands in for harness/lib/wholetree.py. Mode `table`: fails when the symbol table holds the
# callee row the sync adds (the row that broke another function's claim in a real lane). Mode
# `red`: passes the start check, then fails every run (the tree is red without the session).
# Mode `once`: fails only the run after the session (the session's own fault).
WHOLETREE_STUB = '''import os, sys
count = os.environ['WT_COUNT']
n = (int(open(count).read()) if os.path.exists(count) else 0) + 1
open(count, 'w').write(str(n))
mode = os.environ['WT_MODE']
if mode == 'table':
    bad = '?fn_00401200@@YAXXZ\\tadd' in open('analysis/symbols/STARFLEETOP.tsv').read()
else:
    bad = n > 1 if mode in ('red', 'slow') else n == 2
if bad:
    print('The whole-tree checks failed.')
    if mode == 'slow':
        print('verify timed out (the 600 s time budget of the whole-tree checks)')
sys.exit(1 if bad else 0)
'''


def _stub_wholetree(repo, tmp_path, mode):
    (repo / 'harness' / 'lib' / 'wholetree.py').write_text(WHOLETREE_STUB)
    _git(repo, 'add', '-A')
    _git(repo, '-c', 'user.name=T', '-c', 'user.email=t@example.invalid', 'commit', '-q',
         '-m', 'stub the whole-tree checks')
    return dict(WT_MODE=mode, WT_COUNT=str(tmp_path / 'wt-count'), HARNESS_WHOLETREE='1')


def _attempts(state):
    return workqueue.read_tsv(str(state / 'attempts.tsv'), workqueue.ATTEMPT_FIELDS)


def test_a_callee_row_that_fails_the_whole_tree_checks_undoes_the_round_with_it(tmp_path):
    # The sync adds 0x00401200's row; the checks must judge the tree with it, so the round is
    # refused and neither the source nor the row is committed.
    repo, state, env = _lane_repo(tmp_path, with_table=True)
    r = _run_loop(repo, env, **_stub_wholetree(repo, tmp_path, 'table'))
    assert r.returncode == 0, r.stdout + r.stderr
    assert 'ERROR 0x00401000: the whole-tree checks failed' in r.stdout
    assert 'the checks ran with the symbol-table rows this round writes' in r.stdout
    assert _git(repo, 'rev-list', '--count', 'HEAD').strip() == '2'     # base and the stub only
    assert (repo / 'analysis/symbols/STARFLEETOP.tsv').read_text() == TABLE
    assert _git(repo, 'status', '--porcelain') == ''
    assert [x['outcome'] for x in _attempts(state)] == ['failed']
    assert json.loads((state / 'matched_set.json').read_text())['functions'] == {}
    # The reset tree, without the row, passes: the lane goes on (start, the round, the reset tree).
    assert 'red before the session' not in r.stderr
    assert (tmp_path / 'wt-count').read_text() == '3'


def test_a_tree_red_without_the_session_stops_the_lane_and_does_not_count_the_try(tmp_path):
    repo, state, env = _lane_repo(tmp_path, with_table=True)
    r = _run_loop(repo, env, **_stub_wholetree(repo, tmp_path, 'red'))
    assert r.returncode == 2, r.stdout + r.stderr
    assert 'the tree was red before the session' in r.stderr
    assert 'stub the whole-tree checks (no commit in this run' in r.stderr
    assert 'stopping the lane' in r.stderr
    assert 'may only be slow' not in r.stderr
    assert _git(repo, 'rev-list', '--count', 'HEAD').strip() == '2'
    assert [x['outcome'] for x in _attempts(state)] == ['error']
    assert not [p for p in (state / 'lists').rglob('*.tsv')
                if p.name in ('revisit_functions.tsv', 'difficult_functions.tsv')]
    assert not (state / 'claims' / '0x00401000').exists()


def test_a_reset_tree_check_that_ran_out_of_time_says_the_tree_may_only_be_slow(tmp_path):
    repo, state, env = _lane_repo(tmp_path, with_table=True)
    r = _run_loop(repo, env, **_stub_wholetree(repo, tmp_path, 'slow'))
    assert r.returncode == 2, r.stdout + r.stderr
    assert 'the tree may only be slow' in r.stderr
    assert [x['outcome'] for x in _attempts(state)] == ['error']


def test_a_whole_tree_failure_of_the_session_alone_counts_and_the_lane_goes_on(tmp_path):
    repo, state, env = _lane_repo(tmp_path, with_table=True)
    r = _run_loop(repo, env, **_stub_wholetree(repo, tmp_path, 'once'))
    assert r.returncode == 0, r.stdout + r.stderr
    assert 'red before the session' not in r.stderr
    assert [x['outcome'] for x in _attempts(state)] == ['failed']
    assert (tmp_path / 'wt-count').read_text() == '3'   # start, after the session, the reset tree


# --- a reverted function leaves the lane's matched set ----------------------------------------

def _entry(score=100.0):
    return dict(name='g', symbol='?g@@YAXXZ', unit='a.cpp', size=4, score=score, exact=True,
                recorded='d')


LOG = ('aaaa1111aaaa1111aaaa1111aaaa1111aaaa1111\nRevert "feat(op): match g (0x00402000)"\n\n'
       'This reverts commit bbbb2222bbbb2222bbbb2222bbbb2222bbbb2222.\n\0'
       'bbbb2222bbbb2222bbbb2222bbbb2222bbbb2222\nfeat(op): match g (0x00402000)\n\n'
       'build-and-verify: 0.00% -> 100.00% (exact) with sonnet.\n\n'
       'Harness-Score: STARFLEETOP 0x00402000 exact\n\0'
       'cccc3333cccc3333cccc3333cccc3333cccc3333\nfeat(op): match h (0x00403000)\n\n'
       'Harness-Score: STARFLEETOP 0x00403000 exact\n\0')


def test_reverted_scores_reads_the_trailer_and_the_revert_line():
    assert loopio.reverted_scores(LOG, 'STARFLEETOP') == {'0x00402000'}
    assert loopio.reverted_scores(LOG, 'OTHER') == set()
    # Scored again after the revert: the latest trailer commit stands, so nothing is dropped.
    again = ('dddd4444dddd4444dddd4444dddd4444dddd4444\nfeat(op): match g (0x00402000)\n\n'
             'Harness-Score: STARFLEETOP 0x00402000 exact\n\0')
    assert loopio.reverted_scores(again + LOG, 'STARFLEETOP') == set()


def test_drop_reverted_drops_only_an_unclaimed_reverted_entry_develop_never_had(tmp_path):
    lane, committed = tmp_path / 'lane.json', tmp_path / 'committed.json'
    committed.write_text(json.dumps({'version': 1, 'functions': {'0x00404000': _entry()}}))
    lane.write_text(json.dumps({'version': 1, 'functions': {
        '0x00402000': _entry(), '0x00403000': _entry(), '0x00404000': _entry()}}))
    lines = loopio.drop_reverted(str(lane), set(), LOG, 'STARFLEETOP', str(committed))
    assert lines == ['INFO  lane matched set: dropped 0x00402000 g (100.00%): its commit on this '
                     'branch was reverted and no source claims it; the committed matched set '
                     'never had it']
    # 0x00403000 was never reverted and 0x00404000 is develop's: both stay, for the start check.
    assert sorted(json.loads(lane.read_text())['functions']) == ['0x00403000', '0x00404000']


def test_drop_reverted_keeps_a_reverted_entry_that_develop_has_or_a_source_claims(tmp_path):
    lane, committed = tmp_path / 'lane.json', tmp_path / 'committed.json'
    committed.write_text(json.dumps({'version': 1, 'functions': {'0x00402000': _entry(90.0)}}))
    lane.write_text(json.dumps({'version': 1, 'functions': {'0x00402000': _entry()}}))
    assert loopio.drop_reverted(str(lane), set(), LOG, 'STARFLEETOP', str(committed)) == []
    committed.write_text(json.dumps({'version': 1, 'functions': {}}))
    assert loopio.drop_reverted(str(lane), {'0x00402000'}, LOG, 'STARFLEETOP',
                                str(committed)) == []
    assert sorted(json.loads(lane.read_text())['functions']) == ['0x00402000']


def test_the_loop_drops_a_reverted_lane_entry_at_start(tmp_path):
    repo, state, env = _lane_repo(tmp_path)
    (repo / 'op' / 'b.cpp').write_text('// FUNCTION: STARFLEETOP 0x00402000\nvoid g() {}\n')
    _git(repo, 'add', '-A')
    _git(repo, '-c', 'user.name=T', '-c', 'user.email=t@example.invalid', 'commit', '-q', '-m',
         'feat(op): match g (0x00402000)', '-m',
         'Harness-Score: STARFLEETOP 0x00402000 exact')
    _git(repo, '-c', 'user.name=T', '-c', 'user.email=t@example.invalid', 'revert', '--no-edit',
         'HEAD')
    state.mkdir(exist_ok=True)
    (state / 'matched_set.json').write_text(json.dumps(
        {'version': 1, 'functions': {'0x00402000': _entry(), '0x00405000': _entry()}}))
    r = _run_loop(repo, env)
    assert r.returncode == 0, r.stdout + r.stderr
    assert 'INFO  lane matched set: dropped 0x00402000 g (100.00%)' in r.stdout
    # 0x00405000 has no reverted commit: it stays (the real start check would report it).
    got = json.loads((state / 'matched_set.json').read_text())['functions']
    assert sorted(got) == ['0x00401000', '0x00405000']


def test_the_trailer_names_the_module_address_and_result():
    assert loopio.score_trailer('STARFLEETOP', '0x00401234', 100.0, True) == \
        'Harness-Score: STARFLEETOP 0x00401234 exact'
    assert loopio.score_trailer('STARFLEETOP', '0x401234', 97.926, False) == \
        'Harness-Score: STARFLEETOP 0x00401234 97.93'


# --- the lists --------------------------------------------------------------------------------

DIFFICULT_HEAD = '\t'.join(workqueue.DIFFICULT_FIELDS) + '\n'
REVISIT_HEAD = '\t'.join(workqueue.REVISIT_FIELDS) + '\n'


def _queue_env(tmp_path, lane, **extra):
    env = {k: v for k, v in os.environ.items() if not k.startswith('HARNESS_')}
    env.update(HARNESS_STATE=str(tmp_path / 'state'), HARNESS_LISTS=str(tmp_path / 'lists'),
               HARNESS_LANE=lane, **extra)
    return env


def _queue(tmp_path, lane, *args, **extra):
    return subprocess.run([sys.executable, os.path.join(HARNESS, 'queue.py'), *args],
                          capture_output=True, text=True, env=_queue_env(tmp_path, lane, **extra))


def _lane_file(tmp_path, lane, name, text):
    (tmp_path / 'lists' / lane).mkdir(parents=True, exist_ok=True)
    (tmp_path / 'lists' / lane / name).write_text(text)


def test_the_queue_skips_what_any_lane_listed_and_reads_the_union(tmp_path):
    entries = [dict(address=a, name=n, size=4, named=True, similarity=0.0)
               for a, n in (('0x00401000', 'A'), ('0x00402000', 'B'), ('0x00403000', 'C'))]
    workqueue.save_queue(str(tmp_path / 'state' / 'queue.json'), entries, 't')
    _lane_file(tmp_path, 'lane-a', 'difficult_functions.tsv',
               DIFFICULT_HEAD + '0x00401000\tA\t3\topus\t80.00\tt\tr\n')
    _lane_file(tmp_path, 'lane-b', 'revisit_functions.tsv',
               REVISIT_HEAD + '0x00402000\tB\t40.00\t2\tsonnet\t2026-11-10T00:02:00Z\tstopped\n')
    r = _queue(tmp_path, 'lane-c', 'next')
    assert (r.returncode, json.loads(r.stdout)['address']) == (0, '0x00403000')
    # The lane that asks for a revisit takes the other lane's revisit row, never the difficult one.
    _queue(tmp_path, 'lane-c', 'release', '0x00403000')
    r = _queue(tmp_path, 'lane-c', 'next', HARNESS_TAKE_REVISIT='1')
    assert json.loads(r.stdout)['address'] == '0x00402000'


def test_a_lane_writes_only_its_own_list_files(tmp_path):
    attempts = tmp_path / 'state' / 'attempts.tsv'
    attempts.parent.mkdir(parents=True)
    workqueue.save_queue(str(tmp_path / 'state' / 'queue.json'),
                         [dict(address='0x00401000', name='A', size=4, named=True,
                               similarity=0.0)], 't')
    _lane_file(tmp_path, 'lane-a', 'difficult_functions.tsv', DIFFICULT_HEAD)
    other = (tmp_path / 'lists' / 'lane-a' / 'difficult_functions.tsv').read_text()
    rows = [('sonnet', '0', '10'), ('opus', '10', '10')]
    for t, (model, before, after) in enumerate(rows):
        row = dict(time=f'2026-11-10T00:0{t}:00Z', address='0x00401000', name='A', model=model,
                   outcome='failed', score_before=before, score_after=after)
        r = _queue(tmp_path, 'lane-b', 'record', json.dumps(row))
        assert r.returncode == 0, r.stderr
    written = sorted(str(p.relative_to(tmp_path / 'lists')) for p in (tmp_path / 'lists').rglob('*.tsv'))
    assert written == ['lane-a/difficult_functions.tsv', 'lane-b/revisit_functions.tsv']
    assert (tmp_path / 'lists' / 'lane-a' / 'difficult_functions.tsv').read_text() == other


def test_seed_lists_copies_the_committed_lists_once(tmp_path, monkeypatch, capsys):
    repo = tmp_path / 'repo'
    (repo / 'analysis' / 'results').mkdir(parents=True)
    (repo / 'analysis' / 'results' / 'difficult_functions.tsv').write_text(
        DIFFICULT_HEAD + '0x00401000\tA\t3\topus\t80.00\tt\tr\n')
    (repo / 'analysis' / 'results' / 'revisit_functions.tsv').write_text(REVISIT_HEAD)
    _git(repo, 'init', '-q', '-b', 'develop')
    _git(repo, 'add', '-A')
    _git(repo, '-c', 'user.name=T', '-c', 'user.email=t@example.invalid', 'commit', '-q', '-m', 'x')
    import importlib.util
    spec = importlib.util.spec_from_file_location('harness_queue', os.path.join(HARNESS, 'queue.py'))
    hq = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(hq)
    monkeypatch.setattr(hq.paths, 'REPO', str(repo))
    monkeypatch.setattr(hq.paths, 'LISTS', str(tmp_path / 'lists'))
    assert hq.seed_lists('develop') == 0
    seeded = tmp_path / 'lists' / 'seed' / 'difficult_functions.tsv'
    assert seeded.read_text().splitlines()[1] == '0x00401000\tA\t3\topus\t80.00\tt\tr'
    seeded.write_text('kept')
    assert hq.seed_lists('develop') == 0
    assert seeded.read_text() == 'kept'


def test_the_default_lists_are_one_folder_per_lane_outside_the_repository():
    assert os.path.dirname(paths.DIFFICULT) == os.path.join(paths.LISTS, paths.LANE)
    assert os.path.relpath(paths.LISTS, paths.REPO).startswith('..')


# --- matched-set record and the landing step --------------------------------------------------

def test_refresh_updates_descriptive_fields_at_an_equal_score_and_never_lowers():
    data = {'version': 1, 'functions': {ADDR: dict(name='old', symbol='s', unit='u', size=4,
                                                    score=100.0, exact=True, recorded='d')}}
    new = dict(name='new', symbol='s2', unit='u', size=4, score=100.0, exact=True)
    assert matched.refresh(data, 0x401000, new) is True
    assert (data['functions'][ADDR]['name'], data['functions'][ADDR]['symbol'],
            data['functions'][ADDR]['score']) == ('new', 's2', 100.0)
    assert matched.refresh(data, 0x401000, new) is False
    lower = dict(new, name='lower', score=90.0, exact=False)
    assert matched.refresh(data, 0x401000, lower) is False
    assert data['functions'][ADDR]['name'] == 'new'
    assert matched.refresh(data, 0x402000, new) is False


def test_land_is_refused_to_agents_and_to_the_read_only_verifier():
    from harness.lib import guard
    assert guard.check_bash('harness/build-and-verify.sh --land --base develop') is not None
    r = subprocess.run(['sh', os.path.join(HARNESS, 'build-and-verify.sh'), '--land'],
                       capture_output=True, text=True)
    assert r.returncode == 2 and 'harness/landing.sh' in r.stderr
