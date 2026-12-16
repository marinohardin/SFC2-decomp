"""Whole-tree checks after a function session (harness/README.md, "Whole-tree checks").

The Stop hook (harness/hooks/stop_verify.py) runs them once the function itself is judged
good, and harness/loop.sh runs them again before it commits the round, so the session that
caused a problem is told while it still has the context. Six checks, each the tool's own:

  verify    build-and-verify.sh --all --json: a regression or an ERROR in any unit
  manifest  tools/manifest.py, written to a scratch file so the tree is left alone
  lint      tools/lint_claims.py: a new finding (a stale baseline row is not the session's)
  tests     tests/test_units.py and tests/test_manifest.py, except the one test that compares the
            committed manifest with the matched set: the loop never regenerates the manifest
  symbols   tools/symbols.py claim (all) then check, on a copy of the symbol table
  standins  no new stand-in class in op/ against the base (harness/lib/standins.py): a text scan

A scoped check (harness/README.md, "Scoped round checks") is the same six checks with the verify
step run as `--all --reuse --rescore FILE`: the round's own units and every unit that reads a
header the round changed are scored again, units unchanged since an earlier --all take their
scores from the unit-results cache instead, and every tree-wide check still reads every unit's
results and objects. A full check scores every function, through the score cache.
harness/lib/fullcheck.py says which one a round gets.

HARNESS_WHOLETREE=0 turns all of it off; HARNESS_WHOLETREE=full makes every check full (the
behaviour before scoped checks). HARNESS_WHOLETREE_BUDGET (seconds, default 600) is the time
for the whole step; each command gets what remains. At its start the loop runs them once on the tree as it stands, reusing its own
startup `--all` (`--verify-log FILE --verify-exit N`), and refuses to start on a failing tree.

    python3 -m harness.lib.wholetree [--scope auto|full|scoped] [--verify-log FILE --verify-exit N]

prints the failures and exits 1, or prints nothing and exits 0. `auto` (the default) asks
harness/lib/fullcheck.py.
"""
import json
import os
import re
import subprocess
import sys
import time

from . import fullcheck, paths, standins

MAX_LINES = 15
STALE = re.compile(r'is in the baseline but no longer occurs')
# A partial function's relocation detail is an ERROR line too (verify.py), but not a failure.
RELOC_NOTE = re.compile(r'^ERROR\s+relocation \+0x')
SUMMARY = re.compile(r'^lint_claims: (\d+) new')
ADVICE = ('Fix these in the source of your own function (or undo the edit that caused them) and '
          'stop again; do not edit another function or another lane\'s file.')


def enabled(environ=None):
    return (os.environ if environ is None else environ).get('HARNESS_WHOLETREE', '1') != '0'


BUDGET = 600
TIMEOUT_TEXT = ('%s timed out (the %d s time budget of the whole-tree checks); the build cache '
                'was probably cold (a cold --all took 189 s here). Run it once by hand, then '
                'stop again.')
NOT_RUN_TEXT = '%s not run: the %d s time budget of the whole-tree checks was spent.'


def _now():
    return time.monotonic()


def run_command(argv, env=None, timeout=None):
    """(exit code, stdout, stderr) of argv, run from the repository root. A command that runs
    longer than `timeout` seconds exits 124 with the fixed text on stderr."""
    e = dict(os.environ, PYTHONPATH=paths.REPO, PYTHONDONTWRITEBYTECODE='1')
    e.update(env or {})
    name = ' '.join(os.path.basename(a) for a in argv[:3])
    try:
        p = subprocess.run(argv, capture_output=True, text=True, cwd=paths.REPO, env=e,
                           timeout=timeout)
    except subprocess.TimeoutExpired:
        return 124, '', TIMEOUT_TEXT % (name, timeout)
    return p.returncode, p.stdout, p.stderr


def _trim(lines, keep=None):
    """At most MAX_LINES of lines: those `keep` accepts, else the last ones."""
    lines = [x.rstrip() for x in lines if x.strip()]
    picked = [x for x in lines if keep(x)] if keep else []
    picked = picked or lines
    more = len(picked) - MAX_LINES
    return picked[:MAX_LINES] + ([f'... and {more} more'] if more > 0 else [])


def rescore_file(units):
    """The scoped check's units to score again (`--rescore`), one per line, written to the state
    folder; returns its path."""
    os.makedirs(paths.STATE, exist_ok=True)
    path = os.path.join(paths.STATE, 'wholetree-rescore.txt')
    with open(path, 'w') as f:
        f.writelines(u + '\n' for u in sorted(units))
    return path


def check_verify(run, done=None, reuse=False, rescore=()):
    """done: (exit code, text) of an `--all` run already made, in place of a new one. reuse: the
    scoped check's `--all --reuse`; rescore: the units it scores again whatever the unit-results
    cache holds (the round's own and those that read a header it changed)."""
    if done:
        rc, out, err = done[0], '', done[1]
        lines = err.splitlines()
    else:
        rc, out, err = run([os.path.join(paths.HARNESS, 'build-and-verify.sh'), '--all', '--json']
                           + (['--reuse'] if reuse else [])
                           + (['--rescore', rescore_file(rescore)] if reuse and rescore else []))
        try:
            lines = json.loads(out).get('lines', [])
        except ValueError:
            return None if rc == 0 else _trim((out + err).splitlines()[-MAX_LINES:])
    if rc == 0:
        return None
    if rc == 124:
        return [err.strip()]
    kept = [x for x in lines if x.startswith('ERROR') and not RELOC_NOTE.match(x)]
    return _trim(kept) if kept else [f'verify failed with exit {rc}']


def check_manifest(run):
    rc, out, err = run([sys.executable, os.path.join(paths.REPO, 'tools', 'manifest.py'),
                        '--manifest', os.path.join(paths.STATE, 'wholetree-manifest.tsv')])
    return None if rc == 0 else _trim((out + err).splitlines())


def lint_matched_set(scores):
    """A copy of the matched set the lint reads, with each address of `scores` ({address:
    (score, exact)}, what the caller's own verify run measured) recorded at that score, written
    to the state folder; returns its path. The Stop hook runs before the loop records the
    session's result (harness/update-matched-set.sh), and the lint's empty-body rule reads the
    recorded scores: it accepts `{}` for a claim recorded exact, and a destructor under an exact
    deleting destructor from 50% (tools/lint_claims.py). Without this copy the hook refuses an
    empty body its own verify run has just scored. The copy holds the measured score, never a
    higher one. The loop's own check comes after the recording and reads the matched set as it
    is."""
    with open(paths.MATCHED_SET) as f:
        data = json.load(f)
    functions = data.setdefault('functions', {})
    for address, (score, exact) in scores.items():
        entry = dict(functions.get(address) or {})
        entry.update(score=float(score), exact=bool(exact))
        functions[address] = entry
    os.makedirs(paths.STATE, exist_ok=True)
    path = os.path.join(paths.STATE, 'wholetree-lint-matched.json')
    with open(path, 'w') as f:
        json.dump(data, f)
    return path


def check_lint(run, scores=None):
    """scores: {address: (score, exact)} the caller's own verify run measured, which the
    matched set may not record yet (the Stop hook's units): the lint sees those scores."""
    argv = [sys.executable, os.path.join(paths.REPO, 'tools', 'lint_claims.py')]
    if scores:
        rc, out, err = run(argv, {'HARNESS_MATCHED_SET': lint_matched_set(scores)})
    else:
        rc, out, err = run(argv)
    lines = out.splitlines()
    found = [x for x in lines if x.strip() and not STALE.search(x) and not SUMMARY.match(x)]
    new = next((int(m.group(1)) for m in map(SUMMARY.match, lines) if m), None)
    if rc == 124 or rc == 2 or new is None and rc != 0:
        return _trim((out + err).splitlines())
    return _trim(found) if new else None


def check_symbols(run):
    """The symbol table, synced to the claims the verify step just rebuilt and then checked, on
    a copy in the state folder so the tree is left alone (harness/lib/symsync.py --scratch; the
    loop commits the table through symsync and the landing step syncs all of it)."""
    rc, out, err = run([sys.executable, '-m', 'harness.lib.symsync', '--scratch'])
    return None if rc == 0 else _trim((out + err).splitlines(),
                                      lambda x: x.startswith(('ERROR', 'WARN')))


def check_tests(run):
    rc, out, err = run([sys.executable, '-m', 'pytest', 'tests/test_units.py',
                        'tests/test_manifest.py', '-q', '-p', 'no:cacheprovider', '-rfE',
                        '--deselect', 'tests/test_manifest.py::test_committed_manifest_matches_the_tree'])
    return None if rc == 0 else _trim((out + err).splitlines(),
                                      lambda x: x.startswith(('FAILED', 'ERROR')))


STANDINS_SHOWN = []   # the names the last check() put in its message (the Stop hook marks them told)
LAST_SCOPE = []       # the scope the last check() ran ('full' or 'scoped') and why, when it ran


def check_standins(run, told=()):
    """No class or struct in op/ that is a placeholder or an invented t-class and is not in the
    base (harness/lib/standins.py). `told`: names a refusal already named once."""
    lines, names = standins.check_report(told=told)
    STANDINS_SHOWN.extend(names)
    return lines


CHECKS = (('verify (harness/build-and-verify.sh --all)', check_verify),
          ('manifest (tools/manifest.py)', check_manifest),
          ('lint (tools/lint_claims.py)', check_lint),
          ('tests (tests/test_units.py, tests/test_manifest.py)', check_tests),
          ('symbols (tools/symbols.py claim, check)', check_symbols),
          ('standins (harness/lib/standins.py)', check_standins))


def check(run=None, environ=None, verify_done=None, told=(), scope='auto', scores=None):
    """(ok, message): message is empty when everything passes or the checks are off. `run` is
    called as run(argv, env=None, timeout=seconds_left); once HARNESS_WHOLETREE_BUDGET seconds
    are spent, the checks still to run are reported as not run. `told`: stand-in names an earlier
    refusal already named (the Stop hook passes them, so the same finding is refused once).
    scope: 'full', 'scoped', or 'auto' to ask harness/lib/fullcheck.py; HARNESS_WHOLETREE=full
    makes any scope full. scores: {address: (score, exact)} the caller's own verify run
    measured, which the lint step reads as recorded (`lint_matched_set`); only the Stop hook
    passes them."""
    del STANDINS_SHOWN[:]
    del LAST_SCOPE[:]
    if not enabled(environ):
        return True, ''
    why, rescore = '', set()
    if fullcheck.mode(environ) == 'full':
        scope, why = 'full', 'HARNESS_WHOLETREE=full'
    elif verify_done:
        scope, why = 'full', "the loop's own --all, made before this call"
    elif scope in ('auto', 'scoped'):
        # An explicit `scoped` (the loop, after `fullcheck scope`) asks again for the units to
        # score; should the answer now be full, the check is full.
        decided, why, rescore = fullcheck.decide(environ)
        if decided == 'off':
            return True, ''
        scope = decided
    LAST_SCOPE.extend([scope, why])
    run = run or run_command
    budget = int((os.environ if environ is None else environ).get('HARNESS_WHOLETREE_BUDGET',
                                                                  BUDGET))
    start = _now()
    inner = run

    def run(argv, env=None):
        left = budget - (_now() - start)
        if left <= 0:
            return 124, '', NOT_RUN_TEXT % (' '.join(os.path.basename(a) for a in argv[:3]),
                                            budget)
        return inner(argv, env, timeout=left)
    parts = []
    for name, fn in CHECKS:
        lines = (fn(run, verify_done, reuse=scope == 'scoped', rescore=rescore)
                 if fn is check_verify else
                 fn(run, told) if fn is check_standins else
                 fn(run, scores) if fn is check_lint else fn(run))
        if lines:
            parts.append(f'{name} failed:\n' + '\n'.join('  ' + x for x in lines))
    if not parts:
        return True, ''
    return False, 'The whole-tree checks failed.\n' + '\n'.join(parts) + '\n' + ADVICE


def main(argv=None):
    a = list(sys.argv[1:] if argv is None else argv)
    scope = 'auto'
    if a[:1] == ['--scope']:
        if len(a) < 2 or a[1] not in ('auto', 'full', 'scoped'):
            print('usage: python3 -m harness.lib.wholetree [--scope auto|full|scoped] '
                  '[--verify-log FILE --verify-exit N]')
            return 2
        scope, a = a[1], a[2:]
    done = None
    if a[:1] == ['--verify-log'] and a[2:3] == ['--verify-exit']:
        try:
            with open(a[1], errors='replace') as f:
                done = (int(a[3]), f.read())
        except (OSError, ValueError, IndexError):
            done = None
    ok, message = check(verify_done=done, scope=scope)
    if message:
        print(message)
    return 0 if ok else 1


if __name__ == '__main__':
    sys.exit(main())
