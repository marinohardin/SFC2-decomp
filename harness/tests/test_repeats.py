"""The repeated whole-tree failure stop (harness/lib/repeats.py) and the queue skipping it."""
import json
import os
import subprocess
import sys

from harness.lib import repeats, workqueue

HARNESS = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

REPORT_A = """The whole-tree checks failed.
verify (harness/build-and-verify.sh --all) failed:
  ERROR unsorted/tTestShip.cpp: ??1tTestShip@@UAE@XZ is defined here, and the symbol table places it at 0x00401040, but no // FUNCTION: claim in this unit covers that address
lint (tools/lint_claims.py) failed:
  op/unsorted/tTestShip.cpp:12: empty-body: FUNCTION 0x00401040 claims an empty body and is not exact (65.16%)
"""
# The same failure in a later try: other line number, score and address, lines in another order.
REPORT_A_AGAIN = """The whole-tree checks failed.
lint (tools/lint_claims.py) failed:
  op/unsorted/tTestShip.cpp:14: empty-body: FUNCTION 0x00401044 claims an empty body and is not exact (61.0%)
verify (harness/build-and-verify.sh --all) failed:
  ERROR unsorted/tTestShip.cpp: ??1tTestShip@@UAE@XZ is defined here, and the symbol table places it at 0x00401044, but no // FUNCTION: claim in this unit covers that address
"""
REPORT_B = """The whole-tree checks failed.
symbols (tools/symbols.py claim, check) failed:
  ERROR the last build was not made from the current source tree
"""
ENTRY = {'address': '0x00401020', 'name': 'tTestShip::scalar_deleting_destructor'}


def test_normalise_blanks_addresses_and_numbers_and_ignores_order():
    assert repeats.normalise(REPORT_A) == repeats.normalise(REPORT_A_AGAIN)
    assert repeats.normalise('  ERROR tAIUnitData0208 at 0x0055F61E, line 12, 65.16%\n\n') == (
        'ERROR tAIUnitData0208 at <addr>, line <n>, <n>%',)
    assert repeats.signature(REPORT_A) == repeats.signature(REPORT_A_AGAIN)
    assert repeats.signature(REPORT_A) != repeats.signature(REPORT_B)


def test_the_first_error_line_is_kept_for_the_follow_up_file():
    assert repeats.first_error(REPORT_B) == \
        'ERROR the last build was not made from the current source tree'
    assert repeats.first_error('x\nlint (tools/lint_claims.py) failed:\n  a.cpp:1: b\n') == \
        'lint (tools/lint_claims.py) failed:'
    assert repeats.first_error('') == ''


def test_the_same_failure_twice_stops_the_address_and_lists_it_once(tmp_path):
    failures, listed = str(tmp_path / 'state' / 'f.tsv'), str(tmp_path / 'lists' / 'r.tsv')
    assert repeats.note(failures, listed, ENTRY, REPORT_A, 'a.wholetree.txt', 'sonnet') == []
    assert repeats.stopped(failures) == set()
    assert not os.path.exists(listed)
    # A different failure of the same address is not a repeat.
    assert repeats.note(failures, listed, ENTRY, REPORT_B, 'b.wholetree.txt', 'opus') == []
    assert repeats.stopped(failures) == set()
    assert repeats.note(failures, listed, ENTRY, REPORT_A_AGAIN, 'c.wholetree.txt', 'opus',
                        now='2026-12-15T10:00:00Z') == ['0x00401020']
    assert repeats.stopped(failures) == {'0x00401020'}
    sig = repeats.signature(REPORT_A)
    assert open(listed).read() == (
        'address\tname\tfailures\tlast_model\tlisted\tsignature\terror\n'
        f'0x00401020\ttTestShip::scalar_deleting_destructor\t2\topus\t2026-12-15T10:00:00Z\t{sig}\t'
        'ERROR unsorted/tTestShip.cpp: ??1tTestShip@@UAE@XZ is defined here, and the symbol '
        'table places it at 0x00401044, but no // FUNCTION: claim in this unit covers that '
        'address\n')
    # A third time: still stopped, still one row.
    assert repeats.note(failures, listed, ENTRY, REPORT_A, 'd.wholetree.txt') == ['0x00401020']
    assert len(open(listed).read().splitlines()) == 2
    # Another address with the same errors once is not stopped.
    other = {'address': '0x00402000', 'name': 'B'}
    assert repeats.note(failures, listed, other, REPORT_A, 'e.wholetree.txt') == []
    assert repeats.stopped(failures) == {'0x00401020'}


def test_a_group_is_noted_per_target_and_its_stopped_targets_are_logged_repeated(tmp_path):
    state = tmp_path / 'state'
    state.mkdir()
    group = dict(address='0x00401000', name='A', model='sonnet',
                 targets=[dict(address='0x00401000', name='A'),
                          dict(address='0x00401010', name='B')],
                 outcomes={'0x00401000': 'failed', '0x00401010': 'failed'})
    lone = dict(address='0x00401010', name='B', model='opus')
    entry, report = tmp_path / 'entry.json', tmp_path / 'x.wholetree.txt'
    report.write_text(REPORT_B)
    entry.write_text(json.dumps(lone))
    assert _repeats(tmp_path, 'note', str(entry), str(report)).stdout == 'noted\n'
    entry.write_text(json.dumps(group))
    assert _repeats(tmp_path, 'note', str(entry), str(report)).stdout == 'stopped\n'
    # B failed this way before on its own; A only now.
    assert json.loads(entry.read_text())['outcomes'] == {'0x00401000': 'failed',
                                                         '0x00401010': 'repeated'}
    assert _repeats(tmp_path, 'stopped').stdout == '0x00401010\n'
    rows = (tmp_path / 'lists' / 'lane-a' / 'wholetree_repeats.tsv').read_text().splitlines()
    assert [r.split('\t')[:4] for r in rows[1:]] == [['0x00401010', 'B', '2', 'sonnet']]


def _env(tmp_path):
    env = {k: v for k, v in os.environ.items() if not k.startswith('HARNESS_')}
    env.update(HARNESS_STATE=str(tmp_path / 'state'), HARNESS_LISTS=str(tmp_path / 'lists'),
               HARNESS_LANE='lane-a', PYTHONPATH=os.path.dirname(HARNESS))
    return env


def _repeats(tmp_path, *args):
    return subprocess.run([sys.executable, '-m', 'harness.lib.repeats', *args],
                          capture_output=True, text=True, env=_env(tmp_path),
                          cwd=os.path.dirname(HARNESS))


def _queue(tmp_path, *args):
    return subprocess.run([sys.executable, os.path.join(HARNESS, 'queue.py'), *args],
                          capture_output=True, text=True, env=_env(tmp_path))


def test_the_queue_skips_a_stopped_address_until_the_next_run(tmp_path):
    state = tmp_path / 'state'
    workqueue.save_queue(str(state / 'queue.json'),
                         [dict(address=a, name=n, size=4, named=True, similarity=0.0)
                          for a, n in (('0x00401020', 'A'), ('0x00403000', 'C'))], 't')
    entry, report = tmp_path / 'entry.json', tmp_path / 'x.wholetree.txt'
    entry.write_text(json.dumps(dict(ENTRY, model='sonnet')))
    report.write_text(REPORT_A)
    assert _repeats(tmp_path, 'note', str(entry), str(report)).stdout == 'noted\n'
    r = _queue(tmp_path, 'next')
    assert json.loads(r.stdout)['address'] == '0x00401020'
    _queue(tmp_path, 'release', '0x00401020')
    assert _repeats(tmp_path, 'note', str(entry), str(report), 'opus').stdout == 'stopped\n'
    assert _repeats(tmp_path, 'stopped').stdout == '0x00401020\n'
    r = _queue(tmp_path, 'next')
    assert json.loads(r.stdout)['address'] == '0x00403000'
    _queue(tmp_path, 'release', '0x00403000')
    # The stop is for this run: not on the difficult list; the follow-up file is the lane's.
    assert not (tmp_path / 'lists' / 'lane-a' / 'difficult_functions.tsv').exists()
    assert (tmp_path / 'lists' / 'lane-a' / 'wholetree_repeats.tsv').read_text().startswith(
        'address\tname\tfailures\tlast_model\tlisted\tsignature\terror\n0x00401020\t')
    # A new run (loop.sh resets at its start) hands it out again.
    assert _repeats(tmp_path, 'reset').returncode == 0
    assert _repeats(tmp_path, 'stopped').stdout == ''
    assert json.loads(_queue(tmp_path, 'next').stdout)['address'] == '0x00401020'


def test_a_repeated_round_is_logged_but_not_counted_so_it_is_neither_revisited_nor_escalated(
        tmp_path):
    state = tmp_path / 'state'
    workqueue.save_queue(str(state / 'queue.json'),
                         [dict(address='0x00401020', name='A', size=4, named=True,
                               similarity=0.0)], 't')
    row = dict(time='2026-12-15T10:00:00Z', address='0x00401020', name='A', model='sonnet',
               outcome='repeated', score_before='0.00', score_after='0.00', seconds=1)
    r = _queue(tmp_path, 'record', json.dumps(row))
    assert (r.returncode, r.stdout) == (0, '')
    assert 'repeated' not in workqueue.COUNTED
    assert (state / 'attempts.tsv').read_text().splitlines()[1].split('\t')[4] == 'repeated'
    lane = tmp_path / 'lists' / 'lane-a'
    assert not (lane / 'revisit_functions.tsv').exists()
    assert not (lane / 'difficult_functions.tsv').exists()


def test_the_loop_notes_a_whole_tree_failure_and_resets_the_run_at_its_start():
    text = open(os.path.join(HARNESS, 'loop.sh')).read()
    assert 'python3 -m harness.lib.repeats reset' in text
    assert ('python3 -m harness.lib.repeats note "$entry" "$tag.wholetree.txt" "$model")" '
            '= stopped ]; then\n        outcome=repeated') in text


def test_a_stopped_address_does_not_join_a_small_function_group(tmp_path):
    (tmp_path / 'UNITS.tsv').write_text(
        'unit\tfirst\tlast\tfunctions\tevidence\tprofile\theader\n'
        'Tiger/tsay.cpp\t0x00401000\t0x0040101f\t2\tassert-path\tsdk-release\t\n')
    workqueue.save_queue(str(tmp_path / 'state' / 'queue.json'),
                         [dict(address=a, name=n, size=4, named=True, similarity=0.0)
                          for a, n in (('0x00401018', 'B'), ('0x00401004', 'A'))], 't')

    def nxt():
        env = dict(_env(tmp_path), HARNESS_UNITS_TSV=str(tmp_path / 'UNITS.tsv'),
                   HARNESS_PAIRS='0', HARNESS_GROUP_SMALL='4')
        r = subprocess.run([sys.executable, os.path.join(HARNESS, 'queue.py'), 'next'],
                           capture_output=True, text=True, env=env)
        e = json.loads(r.stdout)
        _queue(tmp_path, 'release', e['address'])
        return e
    e = nxt()
    assert [t['address'] for t in e['targets']] == ['0x00401004', '0x00401018']
    # 0x00401004 fails the whole-tree checks twice the same way in this run: stopped.
    (state := tmp_path / 'state').joinpath('wholetree_failures.tsv').write_text(
        'address\tsignature\treport\n'
        '0x00401004\tabc\ta.wholetree.txt\n0x00401004\tabc\tb.wholetree.txt\n')
    e = nxt()
    assert e['address'] == '0x00401018'
    assert [t['address'] for t in e.get('targets') or [e]] == ['0x00401018']
    assert not os.listdir(state / 'claims')
