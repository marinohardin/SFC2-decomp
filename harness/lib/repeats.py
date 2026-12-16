"""Stop an address whose sessions fail the whole-tree checks the same way twice in one run.

A round that improves its function but fails the whole-tree checks is reset and counted as a
failed attempt, so the stop rule hands the address out again, at the next tier. When the failure
is a rule the session cannot satisfy (a claim the lint refuses and the symbol check requires,
say), every later session meets the same error and is reset too: one address in one lane was
retried 13 times this way. So each such failure is noted for the run (harness/README.md,
"Repeated whole-tree failures"):

- `note` keeps the round's errors, normalised (`normalise`: addresses, line numbers, scores and
  other numbers blanked, lines sorted and deduplicated), in the run's file in the lane state
  (paths.WHOLETREE_FAILURES). When the address has failed before in this run with the same
  normalised errors, it is stopped: listed in the lane's wholetree_repeats.tsv beside
  difficult_functions.tsv (paths.REPEATS), with the first error, for a person to look at, and
  `note` prints `stopped`. Otherwise it prints `noted`. A group of small functions (one session,
  several targets: harness/lib/multi.py) is noted for each target, and a stopped target's saved
  outcome becomes `repeated`.
- `stopped` lists the addresses stopped in this run; `queue.py next` skips them, and loop.sh logs
  the stopping round as `repeated`, which is not a counted attempt, so the address is neither
  sent to the revisit list nor given a costlier model.
- `reset` empties the run's file; loop.sh calls it when it starts, so a later run (after the
  rule or the source is fixed) may hand the address out again.

    python3 -m harness.lib.repeats reset
    python3 -m harness.lib.repeats note <entry.json> <wholetree.txt> [model]
    python3 -m harness.lib.repeats stopped
"""
import csv
import hashlib
import json
import os
import re
import sys
import time

from harness.lib import multi, paths, workqueue

FAILURE_FIELDS = ['address', 'signature', 'report']
REPEAT_FIELDS = ['address', 'name', 'failures', 'last_model', 'listed', 'signature', 'error']

_HEX = re.compile(r'\b0x[0-9A-Fa-f]+\b')
_NUMBER = re.compile(r'(?<![\w.])\d+(?:\.\d+)?')
_SPACE = re.compile(r'\s+')


def normalise(text):
    """The failure report's lines with what varies between two tries of the same error blanked:
    hexadecimal addresses become `<addr>`, every other number (a line number, a score, a time)
    `<n>`; digits inside a name (`tAIUnitData0208`) stay.
    Blank lines are dropped; the rest are stripped, deduplicated and sorted, so the order the
    checks printed them in does not matter."""
    out = set()
    for ln in text.splitlines():
        ln = _SPACE.sub(' ', ln).strip()
        if ln:
            out.add(_NUMBER.sub('<n>', _HEX.sub('<addr>', ln)))
    return tuple(sorted(out))


def signature(text):
    """A short digest of `normalise(text)`: two reports with the same signature failed the same
    way."""
    return hashlib.sha1('\n'.join(normalise(text)).encode()).hexdigest()[:16]


def first_error(text):
    """The report's first `ERROR` line, as printed (stripped), or its first line that names a
    failed check, or ''."""
    lines = [ln.strip() for ln in text.splitlines() if ln.strip()]
    for ln in lines:
        if ln.startswith('ERROR'):
            return ln
    return next((ln for ln in lines if ln.endswith('failed:')), '')


def _read(path, fields):
    if not os.path.isfile(path):
        return []
    with open(path, newline='') as f:
        return [{k: r.get(k) or '' for k in fields} for r in csv.DictReader(f, delimiter='\t')]


def note(failures, repeats, entry, text, report_name='', model='', now=None):
    """Note in the run's file `failures` one whole-tree failure of `entry` (a queue entry:
    address, name; for a group of small functions, each of its targets) whose report, the file
    `report_name`, reads `text`. Returns the addresses that failed the same way before in this
    run, each listed in `repeats` once: stopped. An empty list: only noted."""
    sig = signature(text)
    seen = _read(failures, FAILURE_FIELDS)
    names = {t['address']: t.get('name', '') for t in entry.get('targets') or []
             if isinstance(t, dict)}
    names.setdefault(entry['address'], entry.get('name', ''))
    out = []
    for a in multi.addresses(entry):
        twice = sum(1 for r in seen if r['address'] == a and r['signature'] == sig)
        workqueue.append_tsv(failures, FAILURE_FIELDS,
                             dict(address=a, signature=sig, report=os.path.basename(report_name)))
        if not twice:
            continue
        workqueue.append_tsv_once(repeats, REPEAT_FIELDS, 'address', dict(
            address=a, name=names.get(a, ''), failures=1 + twice, last_model=model,
            listed=now or time.strftime('%Y-%m-%dT%H:%M:%SZ', time.gmtime()), signature=sig,
            error=first_error(text).replace('\t', ' ')))
        out.append(a)
    return out


def stopped(failures):
    """The addresses that failed the same way twice in this run (from the run's file)."""
    seen, out = set(), set()
    for r in _read(failures, FAILURE_FIELDS):
        key = (r['address'], r['signature'])
        if key in seen:
            out.add(r['address'])
        seen.add(key)
    return out


def main(argv):
    if not argv or argv[0] not in ('reset', 'note', 'stopped'):
        print(__doc__)
        return 2
    cmd, args = argv[0], argv[1:]
    if cmd == 'reset':
        if os.path.exists(paths.WHOLETREE_FAILURES):
            os.remove(paths.WHOLETREE_FAILURES)
        return 0
    if cmd == 'stopped':
        for a in sorted(stopped(paths.WHOLETREE_FAILURES)):
            print(a)
        return 0
    if len(args) < 2:
        print(__doc__)
        return 2
    try:
        with open(args[0]) as f:
            entry = json.load(f)
        with open(args[1], errors='replace') as f:
            text = f.read()
    except (OSError, ValueError) as e:
        print(f'ERROR {e}', file=sys.stderr)
        return 2
    got = note(paths.WHOLETREE_FAILURES, paths.REPEATS, entry, text, args[1],
               args[2] if len(args) > 2 else entry.get('model', ''))
    if got and multi.is_group(entry):
        # A group's rows are logged from the outcomes saved in its entry (loopio outcome).
        entry['outcomes'] = dict(entry.get('outcomes') or {}, **{a: 'repeated' for a in got})
        multi.save(args[0], entry)
    print('stopped' if got else 'noted')
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
