"""Several small functions of one unit in one loop session (harness/lib/multi.py)."""
import json
import os
import subprocess
import sys

from harness.lib import loopio, multi, notes, stophook, workqueue

UNIT_MAP = [(0x401000, 0x4010ff, 'unsorted/fn_00401000.cpp'),
            (0x402000, 0x4020ff, 'unsorted/fn_00402000.cpp')]


def _queue():
    # Queue order (what the queue would hand out first), not address order.
    return [dict(address='0x00401000', name='L', size=16),
            dict(address='0x00402000', name='C', size=8),     # another unit
            dict(address='0x00401040', name='A', size=64),    # exactly at the size limit
            dict(address='0x00401080', name='B', size=65),    # one byte over it
            dict(address='0x00401020', name='E', size=24),
            dict(address='0x00401010', name='D', size=20)]


def _gather(queue, attempts=(), count=4, limit=64, held=None):
    """The group the queue's first entry leads, with next_entry choosing the others as
    queue.py does; `held` collects the addresses still claimed and the ones released."""
    tiers = workqueue.Tiers.from_env({})
    held = held if held is not None else {}
    lead = workqueue.next_entry(queue, list(attempts), [], tiers)
    held[lead['address']] = 'lead'
    sizes = {e['address']: e['size'] for e in queue}

    def claim(accept):
        def grant(a):
            if accept(a) and held.get(a) is None:
                held[a] = 'held'
                return True
            return False
        return grant

    def pick(accept):
        return workqueue.next_entry(queue, list(attempts), [], tiers, claim(accept))

    def release(e):
        held[e['address']] = 'released'
    return multi.gather(lead, pick, UNIT_MAP, count, limit, sizes, release)


def test_a_group_takes_small_functions_of_the_lead_s_unit_in_address_order():
    g = _gather(_queue())
    assert [t['address'] for t in g['targets']] == \
        ['0x00401000', '0x00401010', '0x00401020', '0x00401040']
    assert g['address'] == '0x00401000' and g['group_unit'] == 'unsorted/fn_00401000.cpp'
    assert [t['model'] for t in g['targets']] == ['sonnet'] * 4


def test_a_group_stops_at_its_size_and_never_takes_a_larger_function():
    # Three at most: the first two others in queue order (A, then E), shown in address order.
    g = _gather(_queue(), count=3)
    assert [t['name'] for t in g['targets']] == ['L', 'E', 'A']
    # A limit of 20 bytes leaves A (64) and E (24) out, and D (20) in.
    g = _gather(_queue(), limit=20)
    assert [t['name'] for t in g['targets']] == ['L', 'D']


def test_a_lead_over_the_limit_or_alone_in_its_unit_runs_alone_as_today():
    queue = _queue()
    big = [dict(address='0x00401080', name='B', size=65)] + queue
    lead = _gather(big)
    assert 'targets' not in lead and lead['address'] == '0x00401080'
    alone = [dict(address='0x00402000', name='C', size=8)] + queue
    assert 'targets' not in _gather(alone)
    assert 'targets' not in _gather(queue, count=1)


def test_a_function_on_another_model_is_released_and_passed_over():
    # E's first attempt is done, so its next one is Opus in a fix round: not the lead's session.
    first = dict(time='2026-12-01T00:00:00Z', address='0x00401020', name='E', model='sonnet',
                 outcome='improved', score_before='0.00', score_after='40.00')
    held = {}
    g = _gather(_queue(), [first], held=held)
    assert [t['name'] for t in g['targets']] == ['L', 'D', 'A']
    assert held == {'0x00401000': 'lead', '0x00401040': 'held', '0x00401020': 'released',
                    '0x00401010': 'held'}


def test_a_group_of_one_keeps_today_s_label_ids_message_and_judgement():
    entry = dict(address='0x00401000', name='tFoo::Get', size=12, model='sonnet')
    assert multi.label(entry, 'sonnet', '12.50') == '0x00401000 sonnet (baseline 12.50%)'
    assert multi.addresses(entry) == ['0x00401000'] and multi.kept(entry) == ['0x00401000']
    verify = dict(exit=0, results=[dict(address='0x00401000', score=100.0, exact=True)])
    assert multi.message(entry, verify, '12.50', '100.00', 'exact', 'sonnet') == (
        'feat(op): match tFoo::Get (0x00401000)\n\n'
        'build-and-verify: 12.50% -> 100.00% (exact) with sonnet.\n\n'
        'Harness-Score: STARFLEETOP 0x00401000 exact\n')
    assert loopio.judge(entry, verify, '12.50') == (100.0, 'exact', 0, 1)
    row = loopio.row(entry, 'exact', '12.50', '100.00', None, 30, 'T')
    assert (row['address'], row['outcome'], row['cost_usd']) == ('0x00401000', 'exact', '')


# --- after the session -------------------------------------------------------------------------

BEFORE = '''#include "a.h"

// FUNCTION: STARFLEETOP 0x00401010
int B::g()
{
    return 1;
}
'''

AFTER = '''#include "a.h"

// FUNCTION: STARFLEETOP 0x00401000
int B::f()
{
    return 0;
}

// FUNCTION: STARFLEETOP 0x00401010
int B::g()
{
    return 2;
}
'''

PUT_BACK = '''#include "a.h"

// FUNCTION: STARFLEETOP 0x00401000
int B::f()
{
    return 0;
}

// FUNCTION: STARFLEETOP 0x00401010
int B::g()
{
    return 1;
}
'''


def _group():
    return dict(address='0x00401000', name='B::f', size=12, model='sonnet', role='build',
                group_unit='unsorted/fn_00401000.cpp',
                targets=[dict(address='0x00401000', name='B::f', size=12, model='sonnet'),
                         dict(address='0x00401010', name='B::g', size=12, model='sonnet'),
                         dict(address='0x00401020', name='B::h', size=8, model='sonnet')],
                baselines={'0x00401000': dict(score=0.0, exact=False),
                           '0x00401010': dict(score=50.0, exact=False),
                           '0x00401020': dict(score=0.0, exact=False)})


def _mixed(tmp_path):
    """One exact (0x00401000, new), one failed (0x00401010, below its starting 50%) and one
    unchanged (0x00401020, never claimed) target, judged and isolated."""
    src = tmp_path / 'op'
    (src / 'unsorted').mkdir(parents=True)
    unit = src / 'unsorted' / 'fn_00401000.cpp'
    unit.write_text(AFTER)
    first = dict(exit=1, results=[dict(address='0x00401000', score=100.0, exact=True),
                                  dict(address='0x00401010', score=40.0, exact=False)])
    second = dict(exit=0, results=[dict(address='0x00401000', score=100.0, exact=True),
                                   dict(address='0x00401010', score=50.0, exact=False)])
    asked = []

    def rerun(ids):
        asked.append(list(ids))
        return second
    entry = _group()
    v, verify, lines = multi.isolate(
        entry, first, entry['baselines'], str(src),
        lambda p: BEFORE if p == str(unit) else None, rerun, {'0x00401000', '0x00401010'})
    entry['verdicts'] = v
    return entry, v, verify, lines, unit, asked, second


def test_each_target_is_judged_on_its_own_and_only_the_failed_one_is_put_back(tmp_path):
    entry, v, verify, lines, unit, asked, second = _mixed(tmp_path)
    assert {a: x['verdict'] for a, x in v.items()} == {
        '0x00401000': 'exact', '0x00401010': 'failed', '0x00401020': 'no-change'}
    assert v['0x00401010']['reason'] == 'below its starting 50.00%; its definition put back'
    assert v['0x00401020']['reason'] == 'not claimed'
    assert unit.read_text() == PUT_BACK
    assert asked == [['0x00401000', '0x00401010']]
    assert verify is second
    assert lines == ['INFO  group: put back 0x00401010; the kept targets score as before']
    assert multi.kept(entry) == ['0x00401000']
    assert multi.judge(entry) == (1, 'partial')


def test_a_mixed_group_commits_the_kept_target_with_its_own_trailer(tmp_path):
    entry, v, verify, *_ = _mixed(tmp_path)
    assert multi.message(entry, verify, '0.00', '100.00', 'partial', 'sonnet') == (
        'feat(op): match 1 small functions in unsorted/fn_00401000.cpp\n\n'
        'build-and-verify, one sonnet session for 3 functions:\n'
        '- B::f (0x00401000): 0.00% -> 100.00% (exact)\n'
        '- B::g (0x00401010): not kept, failed\n'
        '- B::h (0x00401020): not kept, no-change\n\n'
        'Harness-Score: STARFLEETOP 0x00401000 exact\n')


def test_a_mixed_group_logs_one_row_per_target_with_the_cost_split(tmp_path):
    entry, *_ = _mixed(tmp_path)
    entry['outcomes'] = multi.target_outcomes(entry, 'improved', True)
    out = dict(total_cost_usd=1.0, num_turns=8,
               usage=dict(input_tokens=10, output_tokens=7, cache_read_input_tokens=100,
                          cache_creation_input_tokens=5))
    got = multi.rows(entry, 'improved', out, '100', 'T')
    assert [(r['address'], r['outcome'], r['score_before'], r['score_after']) for r in got] == [
        ('0x00401000', 'exact', '0.00', '100.00'),
        ('0x00401010', 'failed', '50.00', '40.00'),
        ('0x00401020', 'no-change', '0.00', '0.00')]
    assert [r['cost_usd'] for r in got] == [0.333334, 0.333333, 0.333333]
    assert [r['input_tokens'] for r in got] == [4, 3, 3]
    assert [r['output_tokens'] for r in got] == [3, 2, 2]
    assert [r['cache_read_tokens'] for r in got] == [34, 33, 33]
    assert [r['cache_write_tokens'] for r in got] == [2, 2, 1]
    assert [r['turns'] for r in got] == [3, 3, 2]
    assert [r['seconds'] for r in got] == [34, 33, 33]


def test_a_reset_group_logs_its_kept_target_as_failed_and_the_rest_as_judged(tmp_path):
    entry, *_ = _mixed(tmp_path)
    assert multi.target_outcomes(entry, 'failed', False) == {
        '0x00401000': 'failed', '0x00401010': 'failed', '0x00401020': 'no-change'}
    assert multi.target_outcomes(entry, 'timeout', True) == {
        '0x00401000': 'exact', '0x00401010': 'timeout', '0x00401020': 'timeout'}
    assert multi.target_outcomes(entry, 'limit', False) == {
        '0x00401000': 'limit', '0x00401010': 'limit', '0x00401020': 'limit'}
    assert multi.target_outcomes(entry, 'tampered', False) == {
        '0x00401000': 'tampered', '0x00401010': 'tampered', '0x00401020': 'tampered'}


def test_a_failed_target_goes_back_to_the_queue_under_the_single_function_rules(tmp_path,
                                                                                  monkeypatch):
    entry, *_ = _mixed(tmp_path)
    entry['outcomes'] = multi.target_outcomes(entry, 'improved', True)
    rows = multi.rows(entry, 'improved', None, '60', '2026-12-15T00:00:00Z')
    attempts = rows
    tiers = workqueue.Tiers.from_env({})
    queue = [dict(address=t['address'], name=t['name'], size=t['size']) for t in entry['targets']]
    nxt = workqueue.next_entry(queue, attempts, [], tiers)
    # The exact one is done; the failed one comes next for its second attempt, Opus fixing.
    assert (nxt['address'], nxt['attempts'], nxt['model'], nxt['role']) == \
        ('0x00401010', 1, 'opus', 'fix')


def test_notes_are_written_for_each_target_that_did_not_end_exact(tmp_path):
    entry, v, verify, *_ = _mixed(tmp_path)
    entry['outcomes'] = multi.target_outcomes(entry, 'improved', True)
    out = dict(result='HANDOFF:\n0x00401010: the return value is off by one')
    got = notes.write_group(entry, 'improved', out, verify, 'T', str(tmp_path / 'notes'))
    assert [os.path.basename(p) for p in got] == ['0x00401010.md', '0x00401020.md']
    text = (tmp_path / 'notes' / '0x00401010.md').read_text()
    assert text.startswith('### Attempt 1 (sonnet, T): failed, 50.00% -> 40.00%')
    assert 'the return value is off by one' in text


def test_nothing_is_kept_when_a_definition_cannot_be_put_back_alone(tmp_path):
    src = tmp_path / 'op'
    src.mkdir()
    header = src / 'b.h'
    header.write_text('// FUNCTION: STARFLEETOP 0x00401010\ninline int g() { return 2; }\n')
    (src / 'b.cpp').write_text(AFTER.replace(
        '// FUNCTION: STARFLEETOP 0x00401010\nint B::g()\n{\n    return 2;\n}\n', ''))
    first = dict(exit=1, results=[dict(address='0x00401000', score=100.0, exact=True),
                                  dict(address='0x00401010', score=40.0, exact=False)])
    entry = _group()
    v, verify, lines = multi.isolate(entry, first, entry['baselines'], str(src),
                                     lambda p: None, lambda ids: None,
                                     {'0x00401000', '0x00401010'})
    assert {a: x['verdict'] for a, x in v.items()} == {
        '0x00401000': 'failed', '0x00401010': 'failed', '0x00401020': 'no-change'}
    assert lines == ['INFO  group: nothing kept: 0x00401010 is claimed in a header, so its '
                     'change cannot be undone alone']
    assert verify is first


def test_a_new_definition_not_kept_is_removed_with_its_blank_line():
    text = AFTER + '\n// FUNCTION: STARFLEETOP 0x00401020\nint B::h()\n{\n    return 3;\n}\n'
    assert multi.put_back(text, BEFORE, 0x401020) == AFTER
    # Unchanged since the start: nothing to do.
    assert multi.put_back(BEFORE, BEFORE, 0x401010) is None


def test_a_stacked_claim_cannot_be_put_back_alone():
    text = ('// FUNCTION: STARFLEETOP 0x00401030\n// FUNCTION: STARFLEETOP 0x00401020\n'
            'B::~B()\n{\n}\n')
    try:
        multi.put_back(text, None, 0x401020)
    except multi.Infeasible as e:
        assert 'shares its definition' in str(e)
    else:
        raise AssertionError('a stacked claim was put back')


def test_the_stop_hook_lets_a_group_finish_when_one_target_is_up_and_none_down():
    claim = dict(address='0x00401000', targets=['0x00401000', '0x00401010'], max_blocks=3,
                 target_baselines={'0x00401000': dict(score=0.0, exact=False),
                                   '0x00401010': dict(score=50.0, exact=False)})
    up = dict(exit=0, results=[dict(address='0x00401000', score=100.0, exact=True),
                               dict(address='0x00401010', score=50.0, exact=False)])
    allow, message = stophook.decide(claim, up, 0)
    assert allow and message.startswith('1 of 2 functions improved')
    down = dict(exit=0, results=[dict(address='0x00401000', score=100.0, exact=True),
                                 dict(address='0x00401010', score=40.0, exact=False)])
    allow, message = stophook.decide(claim, down, 0)
    assert not allow and message.startswith('Below the starting score: 0x00401010.')
    flat = dict(exit=0, results=[dict(address='0x00401010', score=50.0, exact=False)])
    allow, message = stophook.decide(claim, flat, 0)
    assert not allow and message.startswith('No function scores above its starting score.')


# --- queue.py ------------------------------------------------------------------------------------

def _queue_cli(tmp_path, *args, group=None):
    env = dict(os.environ, HARNESS_STATE=str(tmp_path / 'state'),
               HARNESS_UNITS_TSV=str(tmp_path / 'UNITS.tsv'),
               HARNESS_DIFFICULT=str(tmp_path / 'difficult.tsv'), HARNESS_PAIRS='0')
    env.pop('HARNESS_SELECTION', None)
    env.pop('HARNESS_GROUP_SMALL', None)
    if group:
        env['HARNESS_GROUP_SMALL'] = group
    script = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), 'queue.py')
    return subprocess.run([sys.executable, script, *args], env=env, capture_output=True,
                          text=True)


def _write_inputs(tmp_path):
    (tmp_path / 'UNITS.tsv').write_text(
        'unit\tfirst\tlast\tfunctions\tevidence\tprofile\theader\n'
        'Tiger/tsay.cpp\t0x00401000\t0x0040101f\t2\tassert-path\tsdk-release\t\n'
        'unsorted/fn_00401020.cpp\t0x00401020\t0x0040103f\t1\tpage\tsdk-release\t\n')
    entries = [dict(address=a, name=n, size=4, named=True, similarity=0.0)
               for a, n in (('0x00401018', 'B'), ('0x00401030', 'C'), ('0x00401004', 'A'))]
    workqueue.save_queue(str(tmp_path / 'state' / 'queue.json'), entries, 'test')


def test_queue_next_groups_only_when_asked_and_release_frees_every_target(tmp_path):
    _write_inputs(tmp_path)
    r = _queue_cli(tmp_path, 'next')
    assert 'targets' not in json.loads(r.stdout)
    _queue_cli(tmp_path, 'release', '0x00401018')
    r = _queue_cli(tmp_path, 'next', group='4')
    e = json.loads(r.stdout)
    assert e['address'] == '0x00401018'
    assert [t['address'] for t in e['targets']] == ['0x00401004', '0x00401018']
    claims = tmp_path / 'state' / 'claims'
    assert sorted(os.listdir(claims)) == ['0x00401004.lock', '0x00401018.lock']
    _queue_cli(tmp_path, 'release', '0x00401018')
    assert os.listdir(claims) == []


def test_queue_record_takes_one_row_per_target(tmp_path):
    _write_inputs(tmp_path)
    rows = [dict(time='T', address=a, name=n, model='sonnet', outcome='no-change',
                 score_before='0.00', score_after='0.00', cost_usd=0.5)
            for a, n in (('0x00401004', 'A'), ('0x00401018', 'B'))]
    assert _queue_cli(tmp_path, 'record', json.dumps(rows)).returncode == 0
    got = workqueue.read_tsv(str(tmp_path / 'state' / 'attempts.tsv'), workqueue.ATTEMPT_FIELDS)
    assert [(r['address'], r['outcome'], r['cost_usd']) for r in got] == [
        ('0x00401004', 'no-change', '0.5'), ('0x00401018', 'no-change', '0.5')]


# --- prompt and pack -----------------------------------------------------------------------------

def test_the_group_pack_lists_each_target_s_original_instructions_in_address_order(
        tmp_path, monkeypatch):
    import pytest
    pytest.importorskip('capstone')
    from harness.lib import pack
    from harness.tests.test_stop_rule_and_context import _pack_inputs
    index, exe, ms, src, decomp = _pack_inputs(tmp_path)
    monkeypatch.setattr(pack.paths, 'REPO', str(tmp_path))
    entry = dict(address='0x00401010', name='B::g', targets=[
        dict(address='0x00401000', name='B::f'), dict(address='0x00401010', name='B::g')])
    text = pack.build_group(entry, index, exe, ms, src_root=src, decomp=decomp)
    f, g = text.index('### `0x00401000` B::f'), text.index('### `0x00401010` B::g')
    assert f < g < text.index('### Class declarations in the headers')
    assert ('#### Original instructions\n\n```\n'
            '00401000  e8 0b 00 00 00           call 0x401010\n'
            '00401005  e8 16 00 00 00           call 0x401020\n'
            '0040100a  c3                       ret\n```') in text
    assert '#### Original instructions\n\n```\n00401010  c3                       ret\n```' in text
    # The class section comes once for the group.
    assert text.count('### Class declarations in the headers') == 1
    assert text.count('`unsorted/B.h`:') == 1


def test_the_group_prompt_names_every_target_and_keeps_the_shared_rules(tmp_path, monkeypatch):
    claim = tmp_path / 'claim.json'
    claim.write_text(json.dumps(dict(target_baselines={
        '0x00401000': dict(score=0.0, exact=False), '0x00401010': dict(score=12.5, exact=False)})))
    monkeypatch.setattr(loopio.paths, 'CLAIM', str(claim))
    monkeypatch.delenv('HARNESS_BRIEF', raising=False)
    entry = dict(address='0x00401010', name='B::g', model='sonnet', role='build',
                 group_unit='unsorted/B.cpp', targets=[
                     dict(address='0x00401000', name='B::f', size=11, attempts=0),
                     dict(address='0x00401010', name='B::g', size=1, attempts=1)])
    text = loopio.prompt(entry, pack_text='## Context pack\n\nPACK\n')
    assert text.startswith('You are rebuilding 2 small functions of Star Trek')
    assert ('- `0x00401000` B::f: 11 bytes; mangled `(none known)`; prototype `(none known)`; '
            'score at the start 0.00%; attempt 1\n'
            '- `0x00401010` B::g: 1 bytes; mangled `(none known)`; prototype `(none known)`; '
            'score at the start 12.50%; attempt 2\n') in text
    assert 'harness/build-and-verify.sh 0x00401000 0x00401010\n' in text
    assert '`unsorted/B.cpp` in `op/UNITS.tsv`' in text
    assert '## Deleting destructors' in text and '## Rules' in text
    assert '{{' not in text
    assert text.endswith('---\n\n## Context pack\n\nPACK\n')


def test_the_loop_s_outcome_and_row_steps_log_each_target(tmp_path, capsys):
    entry, *_ = _mixed(tmp_path)
    path = tmp_path / 'entry.json'
    path.write_text(json.dumps(entry))
    assert loopio.main(['outcome', 'improved', '124', str(path)]) == 0
    assert capsys.readouterr().out == 'timeout\n'
    assert json.loads(path.read_text())['outcomes'] == {
        '0x00401000': 'exact', '0x00401010': 'timeout', '0x00401020': 'timeout'}
    out = tmp_path / 'claude.json'
    out.write_text('{}')
    assert loopio.main(['row', str(path), 'timeout', '0.00', '100.00', str(out), '90', 'T']) == 0
    got = json.loads(capsys.readouterr().out)
    assert [(r['address'], r['outcome'], r['seconds'], r['cost_usd']) for r in got] == [
        ('0x00401000', 'exact', 30, ''), ('0x00401010', 'timeout', 30, ''),
        ('0x00401020', 'timeout', 30, '')]


def test_a_target_whose_claim_was_removed_keeps_nothing(tmp_path):
    src = tmp_path / 'op'
    src.mkdir()
    (src / 'b.cpp').write_text(AFTER.replace('// FUNCTION: STARFLEETOP 0x00401010\n', ''))
    first = dict(exit=0, results=[dict(address='0x00401000', score=100.0, exact=True)])
    entry = _group()
    v, verify, lines = multi.isolate(entry, first, entry['baselines'], str(src),
                                     lambda p: None, lambda ids: None, {'0x00401000'})
    assert {a: x['verdict'] for a, x in v.items()} == {
        '0x00401000': 'failed', '0x00401010': 'no-change', '0x00401020': 'no-change'}
    assert lines == ['INFO  group: nothing kept: 0x00401010 lost its claim, so its change '
                     'cannot be undone alone']
