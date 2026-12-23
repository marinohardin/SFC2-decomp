"""A session that ends by asking for a file outside its lane ends its function's run."""
import types

import pytest

from harness.lib import loopio, multi, paths, workqueue

A, B = '0x00401020', '0x00401040'
HEADER = f'HEADER REQUEST: Lib/tTestZip.h add an inline `~tTestZip()`, with fn_1.cpp (for {A})'
UNIT = f'UNIT REQUEST: op/unsorted/tTestFmt.cpp add it to this lane (for {A})'


@pytest.fixture
def lane(tmp_path, monkeypatch):
    f = tmp_path / 'lane.txt'
    f.write_text('op/Lib/tMine*.h\nop/unsorted/fn_1.cpp\n')
    monkeypatch.setenv('HARNESS_LANE_FILES', str(f))
    src = tmp_path / 'op'
    (src / 'Lib').mkdir(parents=True)
    (src / 'Lib' / 'tMine.h').write_text('')
    monkeypatch.setattr(paths, 'REPO', str(tmp_path))
    monkeypatch.setattr(paths, 'SRC_ROOT', str(src))
    return f


@pytest.mark.parametrize('line', [HEADER, UNIT, 'HEADER REQUEST: tTestZip its size is wrong',
                                  'HEADER REQUEST: tTestZip.h add a member'])
def test_a_request_for_a_file_outside_the_lane_blocks(lane, line):
    assert loopio.blocked_by(f'I stop here.\n\n{line}\n\nHANDOFF:\n- x\n', [A]) == line


@pytest.mark.parametrize('line', [
    f'HEADER REQUEST: Lib/tMine.h add a member (for {A})',
    f'HEADER REQUEST: `op/Lib/tMine.h` add a member (for {A})',
    'HEADER REQUEST: tMine.h add a member',
    f'UNIT REQUEST: unsorted/fn_2.cpp add it (for {B})',
    'The guard asks for a HEADER REQUEST: line; none is needed.',
])
def test_a_request_within_the_lane_or_for_another_function_does_not_block(lane, line):
    assert loopio.blocked_by(line, [A]) == ''


def test_without_a_lane_file_list_nothing_blocks(lane, monkeypatch):
    monkeypatch.delenv('HARNESS_LANE_FILES')
    assert loopio.blocked_by(HEADER, [A]) == ''


def row(outcome, result=HEADER, after='0.00'):
    entry = dict(address=A, name='tTestZip::f', model='opus')
    return loopio.row(entry, outcome, '0.00', after, dict(result=result), 5, '2026-12-01T00:00:00Z')


def test_only_a_round_that_kept_nothing_is_blocked(lane):
    assert row('failed')['blocked'] == HEADER
    assert row('no-change')['blocked'] == HEADER
    assert 'blocked' not in row('improved', after='50.00')
    assert 'blocked' not in row('exact', after='100.00')
    assert 'blocked' not in row('failed', result='No request.')


def test_a_group_blocks_only_the_targets_the_request_names(lane):
    entry = dict(address=A, model='sonnet', targets=[dict(address=A, name='f', model='sonnet'),
                                                     dict(address=B, name='g', model='sonnet')])
    out = dict(total_cost_usd=0.2, num_turns=4, usage={}, result=HEADER)
    got = multi.rows(entry, 'failed', out, 10, '2026-12-01T00:00:00Z')
    assert [r.get('blocked') for r in got] == [HEADER, None]
    out['result'] = 'HEADER REQUEST: tTestZip its size is wrong'
    got = multi.rows(entry, 'failed', out, 10, '2026-12-01T00:00:00Z')
    assert [r.get('blocked') for r in got] == [None, None]


def lists(tmp_path):
    return types.SimpleNamespace(ATTEMPTS=str(tmp_path / 'a.tsv'), DIFFICULT=str(tmp_path / 'd.tsv'),
                                 REVISIT=str(tmp_path / 'r.tsv'))


def next_address(p, take_revisit=False):
    queue = [dict(address=A, name='f', size=200), dict(address=B, name='g', size=200)]
    e = workqueue.next_entry(queue, workqueue.read_tsv(p.ATTEMPTS, workqueue.ATTEMPT_FIELDS),
                             workqueue.read_lists(p, 'difficult'), workqueue.Tiers(),
                             revisit=workqueue.read_lists(p, 'revisit'), take_revisit=take_revisit)
    return e['address']


def test_a_blocked_function_is_listed_after_one_session_and_the_queue_moves_on(lane, tmp_path):
    p, entry = lists(tmp_path), dict(address=A, name='tTestZip::f', size=200)
    assert workqueue.record(p, entry, row('failed', result=''), workqueue.Tiers()) is None
    assert next_address(p) == A
    p = lists(lane.parent / 'op')
    assert workqueue.record(p, entry, row('failed'), workqueue.Tiers()) == 'revisit'
    (r,) = workqueue.read_tsv(p.REVISIT, workqueue.REVISIT_FIELDS)
    assert (r['address'], r['attempts'], r['listed']) == (A, '1', '2026-12-01T00:00:00Z')
    assert r['note'] == f'blocked by a file outside the lane: {HEADER}; best 0.00%'
    assert next_address(p) == B
    assert next_address(p, take_revisit=True) == A    # once the change has landed


def test_a_revisit_loop_does_not_get_a_blocked_function_back(lane, tmp_path):
    p, entry = lists(tmp_path), dict(address=A, name='tTestZip::f', size=200)
    assert workqueue.record(p, entry, row('failed'), workqueue.Tiers(), True) == 'difficult'
    (d,) = workqueue.read_tsv(p.DIFFICULT, workqueue.DIFFICULT_FIELDS)
    assert d['reason'] == ('not exact after 1 attempts: blocked by a file outside the lane: '
                           f'{HEADER}; best 0.00%')
    assert next_address(p, take_revisit=True) == B
