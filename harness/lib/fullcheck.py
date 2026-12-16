"""Which whole-tree check a loop round gets, and when a full one is due (harness/README.md,
"Scoped round checks").

HARNESS_WHOLETREE picks the mode: 0 runs no whole-tree check; full runs the full one every round,
in the Stop hook and in the loop (the behaviour before scoped checks); anything else (the default,
1) runs the scoped one each round and a full one every HARNESS_WHOLETREE_EVERY committed rounds,
exact or improved (default 10; 0: only at the lane's end), at the lane's end, and in any round that changed a file
under the source root that is neither a unit's own source nor a header, or whose headers the
include scan cannot follow (harness/lib/includers.py). A round that changed headers is scoped to
the units that read them, directly or not, and its own units.

    python3 -m harness.lib.fullcheck mode       prints `off`, `full` or `scoped`
    python3 -m harness.lib.fullcheck scope      prints `scoped`, `scoped (<n> units include <header>)`
                                                or `full <why>`; `off` when off
    python3 -m harness.lib.fullcheck green      HEAD passed a full check: record it, count from 0
    python3 -m harness.lib.fullcheck count      one more committed round; prints `due` when a full
                                                check is due
    python3 -m harness.lib.fullcheck pending    exit 0 when commits since the last green full
                                                check are unchecked by one (a full check is due at
                                                the lane's end), else 1
    python3 -m harness.lib.fullcheck suspects   the commits since the last green full check

The record is $HARNESS_STATE/wholetree-green.json: {"commit": <sha>, "rounds_since": <n>}.
"""
import json
import os
import subprocess
import sys

from . import includers, paths

EVERY = 10
RECORD = 'wholetree-green.json'
UNIT_SOURCES = ('.cpp', '.c')


def mode(environ=None):
    """'off', 'full' or 'scoped' from HARNESS_WHOLETREE."""
    v = (os.environ if environ is None else environ).get('HARNESS_WHOLETREE', '1').strip()
    if v == '0':
        return 'off'
    return 'full' if v.lower() == 'full' else 'scoped'


def every(environ=None):
    """HARNESS_WHOLETREE_EVERY: committed rounds between full checks; 0 means only at the lane's
    end. A value that is not a whole number gives the default."""
    v = (os.environ if environ is None else environ).get('HARNESS_WHOLETREE_EVERY', '')
    try:
        n = int(v)
    except ValueError:
        return EVERY
    return n if n >= 0 else EVERY


def _git(args, cwd=None):
    try:
        p = subprocess.run(['git'] + args, cwd=cwd or paths.REPO, capture_output=True, text=True,
                           timeout=60)
    except (OSError, subprocess.TimeoutExpired):
        return None
    return p.stdout if p.returncode == 0 else None


def unit_sources(units_tsv=None):
    """The unit paths op/UNITS.tsv lists, relative to the source root, or None when it cannot be
    read."""
    try:
        with open(units_tsv or paths.UNITS_TSV, encoding='utf-8') as f:
            lines = f.read().splitlines()
    except OSError:
        return None
    out = set()
    for line in lines[1:]:
        cell = line.split('\t', 1)[0].strip()
        if cell and not cell.startswith('#'):
            out.add(cell)
    return out


def changed(src_root=None):
    """{path: status} of the files under the source root that differ from HEAD (the round's
    edits), paths relative to the source root: 'D' for a deleted file, '?' for an untracked one,
    git's letter (M, A, T) otherwise. None when git cannot list them."""
    root = src_root or paths.SRC_ROOT
    text = _git(['diff', '--name-status', '--no-renames', '--relative', 'HEAD', '--', '.'],
                cwd=root)
    others = _git(['ls-files', '--others', '--exclude-standard', '--', '.'], cwd=root)
    if text is None or others is None:
        return None
    out = {}
    for line in text.splitlines():
        status, _, path = line.partition('\t')
        if path:
            out[path] = status[:1]
    out.update((p, '?') for p in others.splitlines() if p)
    return out


def scope(environ=None, files=None, units=None, readers=None):
    """('off' | 'full' | 'scoped', why): decide() without the units."""
    return decide(environ, files, units, readers)[:2]


def decide(environ=None, files=None, units=None, readers=None):
    """('off' | 'full' | 'scoped', why, rescore). A round may be checked scoped when every file
    it changed under the source root is a unit's own source, as op/UNITS.tsv lists it, or a
    header (harness/lib/includers.py `is_header`), and none was deleted; rescore is then the
    round's own units and every unit that reads one of its headers (includers.readers), which
    the verify step scores again whatever the unit-results cache holds, and why says how many
    units read which headers. Any other file, a new or unlisted source, a deleted file, an
    extensionless file no unit reads and an include scan that cannot be trusted get the full
    check (a deleted unit leaves no object for the reused results to stand for). So does a
    change to harness/units.json, which says how every unit is compiled. `files` ({path: status}
    or a set of modified paths), `units` and `readers` (headers -> {header: units}) stand in for
    changed(), unit_sources() and includers.readers in tests."""
    m = mode(environ)
    if m == 'off':
        return 'off', 'HARNESS_WHOLETREE=0', set()
    if m == 'full':
        return 'full', 'HARNESS_WHOLETREE=full', set()
    if files is None:
        files = changed()
        if files is not None and registry_changed():
            return 'full', 'the round changed harness/units.json', set()
    if files is None:
        return 'full', 'git could not list the files the round changed', set()
    if not isinstance(files, dict):
        files = dict.fromkeys(files, 'M')
    units = unit_sources() if units is None else units
    if units is None:
        return 'full', 'op/UNITS.tsv could not be read', set()
    gone = sorted(f for f, st in files.items() if st == 'D')
    if gone:
        return 'full', f'the round deleted a file: {_shown(gone)}', set()
    own = {f.replace(os.sep, '/') for f in files}
    own = {f for f in own if f.endswith(UNIT_SOURCES) and f in units}
    rest = sorted(f.replace(os.sep, '/') for f in files if f.replace(os.sep, '/') not in own)
    other = [f for f in rest if f.endswith(UNIT_SOURCES) or not includers.is_header(f)]
    if other:
        return ('full', 'the round changed a file that is neither a header nor a unit\'s own '
                f'source: {_shown(other)}', set())
    if not rest:
        return 'scoped', '', own
    try:
        found = (readers(rest) if readers else
                 includers.readers(rest, changed=sorted(files)))
    except includers.Untrusted as e:
        return 'full', f'the include scan cannot be trusted: {e}', set()
    unread = [h for h in rest if not found.get(h) and not os.path.splitext(h)[1]]
    if unread:
        return ('full', f'the round changed a file that no unit reads and that is not named as a '
                f'header: {_shown(unread)}', set())
    rescore = set(own)
    for h in rest:
        rescore.update(found.get(h) or ())
    n = len(rescore - own)
    return ('scoped', f'({n} unit{"" if n == 1 else "s"} include {_shown(rest)})', rescore)


def registry_changed():
    """True when harness/units.json differs from HEAD, or git cannot tell (it is outside the
    repository, or git fails)."""
    rel = os.path.relpath(paths.UNITS, paths.REPO)
    if rel.startswith('..'):
        return True
    text = _git(['status', '--porcelain', '--', rel])
    return text is None or bool(text.strip())


def _shown(paths_):
    return ', '.join(paths_[:3]) + (f' and {len(paths_) - 3} more' if len(paths_) > 3 else '')


def _record_path():
    return os.path.join(paths.STATE, RECORD)


def load():
    try:
        with open(_record_path()) as f:
            r = json.load(f)
    except (OSError, ValueError):
        return None
    if not isinstance(r, dict) or not isinstance(r.get('commit'), str):
        return None
    r['rounds_since'] = r.get('rounds_since') if isinstance(r.get('rounds_since'), int) else 0
    return r


def save(record):
    os.makedirs(paths.STATE, exist_ok=True)
    tmp = _record_path() + '.part'
    with open(tmp, 'w') as f:
        json.dump(record, f)
    os.replace(tmp, _record_path())


def head():
    text = _git(['rev-parse', 'HEAD'])
    return text.strip() if text else None


def green():
    """HEAD passed a full whole-tree check."""
    h = head()
    if h is None:
        return 1
    save({'commit': h, 'rounds_since': 0})
    return 0


def count(environ=None):
    """One more round committed (exact or improved) since the last green full check: True when a full check
    is due. Without a record (no green full check in this state folder) it is due at once."""
    r = load()
    if r is None:
        return True
    r['rounds_since'] += 1
    save(r)
    n = every(environ)
    return n > 0 and r['rounds_since'] >= n


def pending():
    """True when HEAD is not the last commit a full check passed (or none is recorded)."""
    r = load()
    return r is None or r['commit'] != head()


def suspects():
    """Lines naming the commits since the last green full check, newest first; the branch's
    last five when no green check is recorded or its commit is not an ancestor of HEAD."""
    r = load()
    if r is not None and _git(['merge-base', '--is-ancestor', r['commit'], 'HEAD']) is not None:
        text = _git(['log', '--format=  %h %s (since the last green full check)',
                     f'{r["commit"]}..HEAD']) or ''
        if text.strip():
            return text.splitlines()
    text = _git(['log', '-5', '--format=  %h %s (no green full check recorded; the last five on '
                 'the branch)', 'HEAD']) or ''
    return text.splitlines()


def main(argv=None):
    a = list(sys.argv[1:] if argv is None else argv)
    cmd = a[0] if a else ''
    if cmd == 'mode':
        print(mode())
        return 0
    if cmd == 'scope':
        s, why = scope()
        print(s + (' ' + why if why and s in ('full', 'scoped') else ''))
        return 0
    if cmd == 'green':
        return green()
    if cmd == 'count':
        if count():
            print('due')
        return 0
    if cmd == 'pending':
        return 0 if pending() else 1
    if cmd == 'suspects':
        for line in suspects():
            print(line)
        return 0
    print(__doc__)
    return 2


if __name__ == '__main__':
    sys.exit(main())
