"""The landing step (harness/landing.sh, `verify.py --land`): records every claim and never
lowers a recorded score silently. Invented matched sets; expected values written by hand."""
import os
import shutil
import subprocess

import pytest

from conftest import FakeIndex
from harness.lib import funcs, matched, paths, verify


def _entry(score, exact=False):
    return dict(name='A::f', symbol='?f@A@@QAEXXZ', unit='A.cpp', size=16, score=score,
                exact=exact, recorded='2026-11-01')


def test_a_landing_that_lowers_a_recorded_score_reports_it_and_writes_nothing(tmp_path,
                                                                             monkeypatch):
    (tmp_path / 'game').mkdir()
    monkeypatch.setattr(paths, 'SRC_ROOT', str(tmp_path / 'game'))
    monkeypatch.setattr(paths, 'MATCHED_SET', str(tmp_path / 'matched_set.json'))
    monkeypatch.setattr(paths, 'BOUNDARIES', str(tmp_path / 'boundary_errors.tsv'))
    monkeypatch.setattr(funcs, 'FunctionIndex', lambda *a: FakeIndex())
    matched.save(paths.MATCHED_SET, {'version': 1, 'functions': {'0x00401000': _entry(95.0)}})
    before = (tmp_path / 'matched_set.json').read_text()
    base = ({'version': 1, 'functions': {'0x00401000': _entry(99.0)}}, 'develop')
    rep = verify.run([], check_all=True, record=True, base=base, land=True)
    assert 0x00401000 in rep.regressions
    assert any('REGRESSION: matched_set.json lowers to 95.00% the entry in develop' in ln
               for ln in rep.lines)
    assert (tmp_path / 'matched_set.json').read_text() == before


def test_land_verifies_every_claim_records_and_holds_the_run_to_the_base(tmp_path, monkeypatch):
    calls = {}

    def fake_run(ids, **kw):
        calls.update(ids=ids, **kw)
        rep = verify.Report()
        rep.regressions.append(0x00401000)
        return rep
    monkeypatch.setattr(verify, 'run', fake_run)
    monkeypatch.setattr(verify, 'claimed_keys', lambda cfg=None: {'0x00402000', '0x00401000'})
    monkeypatch.setattr(verify, 'load_base', lambda spec: ({'version': 1, 'functions': {}}, spec))
    monkeypatch.setattr(verify, 'load_base_sizes', lambda spec: None)
    monkeypatch.setattr(paths, 'BUILD', str(tmp_path / 'build'))
    assert verify.main(['--land', '--base', 'develop']) == verify.EXIT_REGRESSION
    assert calls['ids'] == ['0x00401000', '0x00402000']
    assert (calls['check_all'], calls['record'], calls['land']) == (True, True, True)
    assert calls['base'][1] == 'develop'
    with pytest.raises(SystemExit):
        verify.main(['--land'])


LANDING = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), 'landing.sh')


def _landing(tmp_path, fail=None, said='', rc=1):
    """Runs landing.sh in a scratch checkout whose python3 only logs what it was asked to run."""
    repo = tmp_path / 'repo'
    (repo / 'harness').mkdir(parents=True)
    (repo / 'analysis' / 'results').mkdir(parents=True, exist_ok=True)
    shutil.copy(LANDING, repo / 'harness' / 'landing.sh')
    bin_dir = tmp_path / 'bin'
    bin_dir.mkdir()
    shim = bin_dir / 'python3'
    shim.write_text('#!/bin/sh\necho "$*" >> "%s"\ncase "$*" in *"%s"*) echo "%s"; exit %d ;; esac\n'
                    % (tmp_path / 'log', fail or 'no such command', said, rc))
    shim.chmod(0o755)
    env = {k: v for k, v in os.environ.items() if k not in ('HARNESS_MATCHED_SET', 'SFCOP_LANE')}
    env['PATH'] = f'{bin_dir}:{env["PATH"]}'
    r = subprocess.run(['sh', str(repo / 'harness' / 'landing.sh'), 'refs/base'], cwd=repo,
                       env=env, capture_output=True, text=True)
    (tmp_path / 'err').write_text(r.stderr)
    log = (tmp_path / 'log').read_text().splitlines() if (tmp_path / 'log').exists() else []
    return r.returncode, log


def test_landing_syncs_every_claim_and_checks_the_table_before_the_manifest(tmp_path):
    code, log = _landing(tmp_path)
    assert code == 0
    assert log == ['-m harness.lib.verify --land --base refs/base',
                   'tools/symbols.py claim'] + [log[2]] + [
                   'tools/symbols.py check', '-m harness.lib.standins --report --base refs/base',
                   '-m harness.lib.nearmiss --tsv', 'tools/manifest.py']
    # the seed runs in keep-existing mode: no --reseed, its report in a scratch file
    assert log[2].startswith('analysis/scripts/seed_symbols.py --report ')
    assert '--reseed' not in log[2]


def test_landing_writes_the_near_miss_labels_to_the_published_summary(tmp_path):
    code, log = _landing(tmp_path, fail='harness.lib.nearmiss', said='address\tlabel', rc=0)
    assert code == 0 and log[-1] == 'tools/manifest.py'
    results = tmp_path / 'repo' / 'analysis' / 'results'
    assert (results / 'nearmiss.tsv').read_text() == 'address\tlabel\n'
    assert not (results / 'nearmiss.tsv.part').exists()


def test_landing_stops_before_the_manifest_when_the_labels_cannot_be_written(tmp_path):
    results = tmp_path / 'repo' / 'analysis' / 'results'
    results.mkdir(parents=True)
    (results / 'nearmiss.tsv').write_text('address\tlabel\nold\trow\n')
    code, log = _landing(tmp_path, fail='harness.lib.nearmiss', said='half a table', rc=2)
    assert code == 2 and 'tools/manifest.py' not in log
    assert 'near-miss labels could not be written' in (tmp_path / 'err').read_text()
    # the summary of the last landing is kept whole, and no scratch file is left behind
    assert (results / 'nearmiss.tsv').read_text() == 'address\tlabel\nold\trow\n'
    assert not (results / 'nearmiss.tsv.part').exists()


def test_landing_stops_when_the_table_is_not_in_sync_after_the_claim_sync(tmp_path):
    code, log = _landing(tmp_path, fail='symbols.py check')
    assert code == 2
    assert log[-1] == 'tools/symbols.py check' and 'tools/manifest.py' not in log


def test_landing_says_what_a_refused_claim_means_and_stops_before_the_seed(tmp_path):
    code, log = _landing(tmp_path, fail='symbols.py claim')
    assert code == 2
    assert log == ['-m harness.lib.verify --land --base refs/base', 'tools/symbols.py claim']
    err = (tmp_path / 'err').read_text()
    assert 'other than a refused replacement or a stale build' in err


@pytest.mark.parametrize('said, rc, want, not_want', [
    ('ERROR 0x1: ... not replaced (the claim must compile the original', 3,
     'ERROR a claim tried to replace a symbol the table holds', 'not of this source tree'),
    ('ERROR the last build was not made from the current source tree: x', 4,
     'symbols are not of this source tree', 'a claim tried to replace'),
    ('ERROR something odd', 1, 'other than a refused replacement or a stale build',
     'a claim tried to replace')])
def test_landing_tells_a_refused_replacement_from_a_stale_build_from_anything_else(
        tmp_path, said, rc, want, not_want):
    code, _ = _landing(tmp_path, fail='symbols.py claim', said=said, rc=rc)
    err = (tmp_path / 'err').read_text()
    assert code == 2 and want in err and not_want not in err
    assert said in err                                # what claim printed is passed through


@pytest.mark.parametrize('var', ['HARNESS_MATCHED_SET', 'SFCOP_LANE'])
def test_landing_refuses_a_lanes_environment(var):
    import os
    import subprocess
    script = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), 'landing.sh')
    env = {k: v for k, v in os.environ.items() if k not in ('HARNESS_MATCHED_SET', 'SFCOP_LANE')}
    r = subprocess.run(['sh', script, 'develop'], capture_output=True, text=True,
                       env=dict(env, **{var: '/tmp/x'}))
    assert r.returncode == 2 and f'ERROR {var} is set' in r.stderr


def test_landing_stops_when_the_seed_fails(tmp_path):
    code, log = _landing(tmp_path, fail='seed_symbols')
    assert code == 2 and not any('symbols.py check' in x or 'manifest' in x for x in log)


def test_a_symbol_table_that_cannot_be_read_is_an_error_not_a_silent_fallback(tmp_path,
                                                                             monkeypatch):
    (tmp_path / 'game').mkdir()
    bad = tmp_path / 'table.tsv'
    bad.write_text('address\tkind\n0x00401000\n')
    monkeypatch.setattr(paths, 'SRC_ROOT', str(tmp_path / 'game'))
    monkeypatch.setattr(paths, 'MATCHED_SET', str(tmp_path / 'matched_set.json'))
    monkeypatch.setattr(paths, 'BOUNDARIES', str(tmp_path / 'boundary_errors.tsv'))
    monkeypatch.setattr(paths, 'SYMBOL_TABLE', str(bad))
    monkeypatch.setattr(funcs, 'FunctionIndex', lambda *a: FakeIndex())
    matched.save(paths.MATCHED_SET, {'version': 1, 'functions': {}})
    rep = verify.run([], check_all=True)
    assert rep.failed
    assert any(ln.startswith('ERROR') and 'the symbol table cannot be read' in ln
               for ln in rep.lines)


def test_claim_exit_codes_are_the_ones_landing_sh_matches():
    from tools import symbols
    text = open(LANDING).read()
    assert (symbols.EXIT_REFUSED, symbols.EXIT_STALE) == (3, 4)
    assert '        3) echo' in text and '        4) echo' in text
