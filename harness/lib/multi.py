"""Several small functions of one unit in one loop session (harness/README.md, "Small-function
groups").

`harness/loop.sh --group-small N` (HARNESS_GROUP_SMALL) lets the queue hand one session up to N
open functions at once when each is at most HARNESS_GROUP_BYTES (64) bytes of original code, all
lie in one row of op/UNITS.tsv, and all would get the same model and role on their own. Off
(0 or 1) by default: every session then has one function, as before.

The queue entry of a group is its lead's (the function the queue reached first) with `targets`,
every member's own entry in address order, the lead included. After the session each target is
judged on its own against its own starting score (`verdicts`); `isolate` puts back the
definition of every target that is not kept, so the round commits only the kept ones, and
`rows` logs one attempt per target, the session's cost split evenly between them.
"""
import json
import os
import re
import subprocess

from . import paths

DEFAULT_BYTES = 64
DEFAULT_COUNT = 4
EPSILON = 1e-6
KEPT = ('exact', 'improved')
SOURCE_EXTS = ('.cpp', '.c', '.cxx')
ANNOTATION = re.compile(r'^\s*//\s*(FUNCTION|STUB):\s*(\w+)\s+0x([0-9a-fA-F]+)(?:\s+([?_]\S*))?\s*$')


def max_targets(environ=None):
    """HARNESS_GROUP_SMALL: the most functions one session gets; 0 or 1 is off."""
    env = os.environ if environ is None else environ
    try:
        return max(int(env.get('HARNESS_GROUP_SMALL', 0) or 0), 0)
    except ValueError:
        return 0


def size_limit(environ=None):
    """HARNESS_GROUP_BYTES: the largest function (bytes of original code) a group takes."""
    env = os.environ if environ is None else environ
    try:
        return int(env.get('HARNESS_GROUP_BYTES', DEFAULT_BYTES) or DEFAULT_BYTES)
    except ValueError:
        return DEFAULT_BYTES


def unit_of(address, unit_map):
    """The unit (op/UNITS.tsv row) holding an address (0x... text or int), or None."""
    a = int(address, 16) if isinstance(address, str) else address
    for lo, hi, unit in unit_map:
        if lo <= a <= hi:
            return unit
    return None


def _size(entry):
    try:
        return int(entry.get('size') or 0)
    except (TypeError, ValueError):
        return 0


def groupable(entry, limit):
    """Can this entry share a session: a known size within `limit`, no deleting-destructor pair
    (a pair is one piece of work already) and not a time-boxed Fable try."""
    return (bool(entry) and not entry.get('pair') and entry.get('model') not in (None, 'fable')
            and 0 < _size(entry) <= limit)


def is_group(entry):
    return len((entry or {}).get('targets') or []) > 1


def addresses(entry):
    """The addresses a round works on: the group's targets in address order, or the entry's."""
    if is_group(entry):
        # A queue entry lists the targets' entries; the claim (claim.json) their addresses.
        return [t if isinstance(t, str) else t['address'] for t in entry['targets']]
    return [entry['address']]


def gather(lead, pick, unit_map, count, limit, sizes, release=lambda e: None):
    """The lead entry with `targets` when other open functions can join it, else the lead as it
    is. `pick(accept)` returns the next open queue entry, claimed for this loop, whose address
    `accept` allows (workqueue.next_entry with a restricted claim), or None. A picked entry whose
    model or role differs from the lead's, or that has a pair, is handed to `release` and passed
    over. `sizes` maps addresses to sizes for `accept`."""
    if count < 2 or not groupable(lead, limit):
        return lead
    unit = unit_of(lead['address'], unit_map)
    if unit is None:
        return lead
    members, refused = [lead], set()
    while len(members) < count:
        taken = {m['address'] for m in members}

        def accept(a):
            return (a not in taken and a not in refused and unit_of(a, unit_map) == unit
                    and 0 < (sizes.get(a) or 0) <= limit)
        e = pick(accept)
        if e is None:
            break
        if (not groupable(e, limit) or e.get('model') != lead.get('model')
                or e.get('role') != lead.get('role')):
            refused.add(e['address'])
            release(e)
            continue
        members.append(e)
    if len(members) == 1:
        return lead
    targets = sorted(members, key=lambda m: int(m['address'], 16))
    return dict(lead, targets=targets, group_unit=unit)


def label(entry, model, before):
    """The loop's INFO line for the round: `0x... model (baseline x%)` for one function, `group
    0x...,0x... model (baseline x%,y%)` for a group."""
    if not is_group(entry):
        return f'{entry["address"]} {model} (baseline {before}%)'
    base = entry.get('baselines') or {}
    shown = ','.join(f'{float((base.get(a) or {}).get("score", 0.0)):.2f}%'
                     for a in addresses(entry))
    return f'group {",".join(addresses(entry))} {model} (baseline {shown})'


def baselines(entry, before_verify, recorded):
    """{address: {score, exact}} at the session's start: the lead as build-and-verify scored it
    before the session (as for one function), the others as the lane's matched set records them
    (`recorded(address)` -> entry or None), which is what update-matched-set.sh compares with."""
    from . import loopio
    out = {}
    for a in addresses(entry):
        if a == entry['address']:
            s, exact, _ = loopio.score(before_verify, a)
            out[a] = dict(score=s, exact=exact)
        else:
            r = recorded(a) or {}
            out[a] = dict(score=float(r.get('score', 0.0)), exact=bool(r.get('exact')))
    return out


def _result(verify, address):
    return next((x for x in (verify or {}).get('results', []) if x.get('address') == address),
                None)


def verdicts(entry, verify, base, claimed):
    """{address: {verdict, score, exact, before, reason}} for each target of a finished round.
    `claimed` is the set of target addresses the source claims (a FUNCTION annotation) now.

    exact / improved: above its starting score, or newly exact, with no stand-in;
    no-change: not claimed (the session left it alone), or claimed at its starting score;
    failed: claimed but not scored (a build error), below its starting score, or holding a
    stand-in. A build that failed for none of the targets fails every one."""
    from . import stophook
    out = {}
    for a in addresses(entry):
        b = base.get(a) or {}
        before, was_exact = float(b.get('score', 0.0)), bool(b.get('exact'))
        r = _result(verify, a)
        v = dict(before=before, score=before, exact=was_exact, reason='')
        if a not in claimed:
            v.update(verdict='no-change', reason='not claimed')
        elif r is None or (r.get('error') and 'relocs' not in r):
            v.update(verdict='failed', reason=(r or {}).get('error') or 'not scored')
        else:
            s, exact = float(r.get('score', 0.0)), bool(r.get('exact'))
            v.update(score=s, exact=exact)
            if stophook.standins(verify, a):
                v.update(verdict='failed', reason='a stand-in')
            elif s + EPSILON < before or (was_exact and not exact):
                v.update(verdict='failed', reason=f'below its starting {before:.2f}%')
            elif exact and not was_exact:
                v.update(verdict='exact')
            elif s > before + EPSILON:
                v.update(verdict='improved')
            else:
                v.update(verdict='no-change', reason='at its starting score')
        out[a] = v
    if (verify or {}).get('exit', 2) != 0 and not any(
            v['verdict'] == 'failed' for v in out.values()):
        for v in out.values():
            if v['verdict'] in KEPT:
                v.update(verdict='failed', reason='the build failed outside the group')
    return out


class Infeasible(Exception):
    """A target's definition cannot be put back on its own."""


def definition_span(lines, address):
    """(first, end) line indexes (end exclusive) of the definition the FUNCTION annotation of
    `address` sits on: its annotation lines and the function through its closing brace. None
    when the address has no annotation in `lines`. Raises Infeasible when the annotation is
    stacked with another address's (a deleting destructor's form) or the braces do not close."""
    from . import pack
    at = None
    for i, line in enumerate(lines):
        m = ANNOTATION.match(line)
        if m and int(m.group(3), 16) == address:
            at = i
            break
    if at is None:
        return None
    first = at
    while first > 0 and ANNOTATION.match(lines[first - 1]):
        first -= 1
    last = at
    while last + 1 < len(lines) and ANNOTATION.match(lines[last + 1]):
        last += 1
    for i in range(first, last + 1):
        if int(ANNOTATION.match(lines[i]).group(3), 16) != address:
            raise Infeasible(f'0x{address:08x} shares its definition with another claim')
    text = '\n'.join(lines[last + 1:])
    block = pack.braced_block(text, 0)
    if block is None:
        raise Infeasible(f'the braces of 0x{address:08x}\'s definition do not close')
    return first, last + 1 + block.count('\n') + 1


def put_back(after, before, address):
    """The text `after` with the definition of `address` as it was in `before` (None: the file
    did not exist), or with it removed when `before` had none. None when nothing changes."""
    a_lines = after.split('\n')
    span = definition_span(a_lines, address)
    if span is None:
        if before is not None and definition_span(before.split('\n'), address) is not None:
            raise Infeasible(f'0x{address:08x} lost its claim in this file')
        return None
    first, end = span
    old = []
    if before is not None:
        b_lines = before.split('\n')
        b_span = definition_span(b_lines, address)
        if b_span is not None:
            old = b_lines[b_span[0]:b_span[1]]
    if a_lines[first:end] == old:
        return None
    out = a_lines[:first] + old + a_lines[end:]
    if not old and 0 < first < len(out) and not out[first].strip() and not out[first - 1].strip():
        del out[first]  # the blank line that separated the removed definition
    return '\n'.join(out)


def git_before(head, relpath):
    """The file at `relpath` (from the repository root) in commit `head`, or None."""
    p = subprocess.run(['git', '-C', paths.REPO, 'show', f'{head}:{relpath}'],
                       capture_output=True, text=True, encoding='latin1')
    return p.stdout if p.returncode == 0 else None


def isolate(entry, verify, base, src_root, before_text, rerun, claimed):
    """Judge each target and keep only the good ones. Returns (verdicts, verify, lines): the
    verify result the round is judged on (a new one when definitions were put back) and the
    INFO lines to print.

    When some targets are kept, every other target whose definition the session changed gets
    its definition back as it was (or removed, when it had none); `before_text(path)` reads a
    file as it was at the round's start, and `rerun(ids)` runs update-matched-set.sh again and
    returns its result. If a definition cannot be put back on its own (a header, a stacked
    claim, a claim moved to another file), or the second run is not clean or scores a kept
    target lower than the first, no target is kept and the loop resets the round as for one
    function. Header and other shared edits stay with the kept targets."""
    from . import source
    verify = verify or {}
    v = verdicts(entry, verify, base, claimed)
    lines = []
    kept = [a for a in v if v[a]['verdict'] in KEPT]

    def fail_all(why):
        for a in kept:
            v[a].update(verdict='failed', reason=why)
        lines.append(f'INFO  group: nothing kept: {why}')
        return v, verify, lines
    if not kept:
        return v, verify, lines
    undo = [a for a in v if v[a]['verdict'] not in KEPT]
    found = source.scan_annotations(src_root, source.load_units()['module'])
    edits = {}
    for a in undo:
        anns = [x for x in found.get(int(a, 16), []) if x.kind == 'FUNCTION']
        if not anns:
            if v[a]['before'] > EPSILON or v[a]['exact']:
                # Scored at the start, so claimed then: the session removed its claim.
                return fail_all(f'{a} lost its claim, so its change cannot be undone alone')
            continue
        try:
            path = anns[0].path
            if not path.lower().endswith(SOURCE_EXTS):
                raise Infeasible(f'{a} is claimed in a header')
            if path not in edits:
                with open(path, encoding='latin1', newline='') as f:
                    edits[path] = f.read()
            got = put_back(edits[path], before_text(path), int(a, 16))
            if got is not None:
                edits[path] = got
                v[a]['reason'] = (v[a]['reason'] + '; ' if v[a]['reason'] else '') + \
                    'its definition put back'
        except Infeasible as e:
            if v[a]['verdict'] == 'no-change' and verify.get('exit') == 0:
                lines.append(f'INFO  group: {a} left as the session wrote it ({e}); it scores '
                             'no lower than at the start')
                continue
            return fail_all(f'{e}, so its change cannot be undone alone')
    changed = {}
    for p, text in edits.items():
        with open(p, encoding='latin1', newline='') as f:
            if f.read() != text:
                changed[p] = text
    if not changed:
        if verify.get('exit') != 0:
            return fail_all('the build is not clean')
        return v, verify, lines
    for p, text in changed.items():
        with open(p, 'w', encoding='latin1', newline='') as f:
            f.write(text)
    claimed_now = {a for a in addresses(entry) if any(
        x.kind == 'FUNCTION' for x in source.scan_annotations(
            src_root, source.load_units()['module']).get(int(a, 16), []))}
    second = rerun([a for a in addresses(entry) if a in claimed_now] or kept)
    if not second or second.get('exit') != 0:
        return fail_all('the build after putting back the other definitions is not clean')
    for a in kept:
        r = _result(second, a)
        if r is None or (r.get('error') and 'relocs' not in r) or \
                float(r.get('score', 0.0)) + EPSILON < v[a]['score'] or (
                v[a]['exact'] and not r.get('exact')):
            return fail_all(f'{a} scores lower once the other definitions are put back')
    lines.append('INFO  group: put back ' + ', '.join(
        a for a in undo if 'put back' in v[a]['reason']) + '; the kept targets score as before')
    return v, second, lines


def report(v):
    """One INFO line per target."""
    out = []
    for a, x in v.items():
        why = f': {x["reason"]}' if x['reason'] else ''
        shown = 'exact' if x['exact'] else f'{x["score"]:.2f}%'
        out.append(f'INFO  group {a} {x["verdict"]} ({x["before"]:.2f}% -> {shown}){why}')
    return out


def kept(entry):
    """The addresses a committed round keeps: the lead alone for one function, the targets
    judged exact or improved for a group."""
    if not is_group(entry):
        return [entry['address']]
    v = entry.get('verdicts') or {}
    return [a for a in addresses(entry) if (v.get(a) or {}).get('verdict') in KEPT]


def judge(entry):
    """(improved, kind) of a group: improved when any target is kept; kind `exact` only when
    every target is exact, so the loop's own outcome is `exact` only when no target needs a
    note or another attempt."""
    v = entry.get('verdicts') or {}
    up = any((v.get(a) or {}).get('verdict') in KEPT for a in addresses(entry))
    every = all((v.get(a) or {}).get('exact') for a in addresses(entry))
    return int(up), 'exact' if up and every else 'partial'


def target_outcomes(entry, outcome, committed):
    """{address: outcome to log} for a group's targets. An outcome that is not an attempt
    (limit, error, dry run), or tampered, is every target's. Otherwise a committed round logs
    each target's own verdict, and a reset one logs a kept target as failed (its gain was
    undone) and the others by their verdicts. A time box turns every one that is not exact into
    `timeout`, as for one function."""
    from . import loopio, workqueue
    v = entry.get('verdicts') or {}
    out = {}
    for a in addresses(entry):
        x = (v.get(a) or {}).get('verdict')
        if outcome not in workqueue.COUNTED or outcome == 'tampered' or not x:
            out[a] = outcome
            continue
        o = x if committed or x not in KEPT else 'failed'
        if outcome == 'timeout':
            o = loopio.final_outcome(o, 124)
        out[a] = o
    return out


def split(value, n):
    """`value` (an int, a float or '' for unknown) cut into n shares that add up to it: equal
    shares, the first ones taking the remainder (a cent's fraction for a cost)."""
    if value == '' or value is None:
        return [''] * n
    if isinstance(value, int) and not isinstance(value, bool):
        q, r = divmod(value, n)
        return [q + (1 if i < r else 0) for i in range(n)]
    v = float(value)
    each = round(v / n, 6)
    return [round(v - each * (n - 1), 6)] + [each] * (n - 1)


def rows(entry, outcome, out, secs, now):
    """One attempt row per target (loopio.row), its scores from the verdicts and its share of
    the session's tokens, cost, turns and seconds (`split`)."""
    from . import loopio
    targets = entry['targets']
    n = len(targets)
    known = isinstance(out, dict) and 'total_cost_usd' in out
    u = (out.get('usage') or {}) if known else {}
    keys = ('input_tokens', 'output_tokens', 'cache_read_input_tokens',
            'cache_creation_input_tokens')
    shares = {k: split(u.get(k, 0), n) for k in keys} if known else {}
    costs = split(out.get('total_cost_usd', 0) if known else '', n)
    turns = split(out.get('num_turns', 0) if known else '', n)
    seconds = split(int(secs), n)
    outs = entry.get('outcomes') or target_outcomes(entry, outcome, False)
    v = entry.get('verdicts') or {}
    base = entry.get('baselines') or {}
    got = []
    for i, t in enumerate(targets):
        a = t['address']
        part = None
        if known:
            part = dict(total_cost_usd=costs[i], num_turns=turns[i],
                        usage={k: shares[k][i] for k in keys}, result=out.get('result'))
        x = v.get(a) or {}
        before = x.get('before', (base.get(a) or {}).get('score', 0.0))
        after = x.get('score', before)
        got.append(loopio.row(t, outs.get(a, outcome), before, after, part, seconds[i], now,
                              shared=True))
    return got


def message(entry, verify, before, after, kind, model):
    """The commit message of a kept round. One function: as the loop always wrote it. A group:
    one subject for the kept targets, a body line per target, and one `Harness-Score:` trailer
    per kept target."""
    from . import loopio, source
    module = source.load_units()['module']
    if not is_group(entry):
        verb = 'match' if kind == 'exact' else 'improve'
        return (f'feat(op): {verb} {entry["name"]} ({entry["address"]})\n\n'
                f'build-and-verify: {before}% -> {after}% ({kind}) with {model}.\n\n'
                + loopio.score_trailers(module, entry['address'], after, kind == 'exact', entry,
                                        verify) + '\n')
    v = entry.get('verdicts') or {}
    keep = kept(entry)
    verb = 'match' if all(v[a]['exact'] for a in keep) else 'improve'
    unit = entry.get('group_unit') or ''
    subject = f'feat(op): {verb} {len(keep)} small functions in {unit}'
    if not unit or len(subject) > 72:
        subject = f'feat(op): {verb} {len(keep)} small functions ({entry["address"]})'
    names = {t['address']: t.get('name', '') for t in entry['targets']}
    body = [f'build-and-verify, one {model} session for {len(entry["targets"])} functions:']
    for a in addresses(entry):
        x = v.get(a) or {}
        shown = 'exact' if x.get('exact') else 'partial'
        if a in keep:
            body.append(f'- {names[a]} ({a}): {x["before"]:.2f}% -> {x["score"]:.2f}% ({shown})')
        else:
            body.append(f'- {names[a]} ({a}): not kept, {x.get("verdict", "no-change")}')
    trailers = [loopio.score_trailer(module, a, v[a]['score'], v[a]['exact']) for a in keep]
    return subject + '\n\n' + '\n'.join(body) + '\n\n' + '\n'.join(trailers) + '\n'


def load(path):
    try:
        with open(path) as f:
            return json.load(f)
    except (OSError, ValueError):
        return None


def save(path, entry):
    with open(path, 'w') as f:
        json.dump(entry, f)


def run_record(ids):
    """update-matched-set.sh on `ids`, its --json result, or None."""
    p = subprocess.run([os.path.join(paths.HARNESS, 'update-matched-set.sh'), *ids, '--json'],
                       capture_output=True, text=True, cwd=paths.REPO)
    text = p.stdout
    try:
        return json.loads(text[text.index('{'):])
    except ValueError:
        return None
