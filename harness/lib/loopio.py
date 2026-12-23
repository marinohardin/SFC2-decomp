"""JSON plumbing for harness/loop.sh: the claim, the prompt, scores and the attempt row.

    python3 -m harness.lib.loopio claim <entry.json> <verify.json>     # writes claim.json
    python3 -m harness.lib.loopio prompt <entry.json> [pack.md]        # prints the prompt
    python3 -m harness.lib.loopio score <verify.json> <address>        # "score exact exit"
    python3 -m harness.lib.loopio judge <entry.json> <verify.json> <before>  # "score kind exit kept"
    python3 -m harness.lib.loopio group <entry.json>                   # the round's addresses
    python3 -m harness.lib.loopio ids <entry.json>                     # addresses to verify
    python3 -m harness.lib.loopio targets <entry.json>                 # the function or the group's
    python3 -m harness.lib.loopio kept <entry.json>                    # addresses a commit keeps
    python3 -m harness.lib.loopio label <entry.json> <model> <before>  # the round's INFO line
    python3 -m harness.lib.loopio isolate <entry.json> <verify.json> <start commit> <src root>
    python3 -m harness.lib.loopio message <entry.json> <verify.json> <before> <after> <kind> <model>
    python3 -m harness.lib.loopio limited <claude.json>                # exit 0 on a usage limit
    python3 -m harness.lib.loopio autherror <claude.json>              # exit 0 on a login failure
    claude auth status | python3 -m harness.lib.loopio login -        # exit 0 on a Max login
    python3 -m harness.lib.loopio outcome <outcome> <session exit status> [entry.json]
    python3 -m harness.lib.loopio prune <lane matched set> [src root]  # drop reverted lane entries
    python3 -m harness.lib.loopio row <entry.json> <outcome> <before> <after> <claude.json> <secs> <time> [after.json]
"""
import glob
import json
import os
import re
import sys

from . import funcs, guard, matched, multi, paths, source, stophook

LIMIT = re.compile(r'usage limit|limit reached|rate.?limit|resets? at|overloaded|429|'
                   r'credit balance|quota|hit your .{0,40}limit|limit\W+resets?\b', re.I)
AUTH = re.compile(r'authenticat|oauth|not logged in|log ?in again|/login|invalid api key', re.I)
MAX_BLOCKS = int(os.environ.get('HARNESS_MAX_STOP_BLOCKS', 3))


def load(path):
    """A JSON file, or standard input for '-'; None when missing or not JSON."""
    try:
        if path == '-':
            return json.load(sys.stdin)
        with open(path) as f:
            return json.load(f)
    except (OSError, ValueError):
        return None


EXIT_STANDIN = 5


def score(verify, address):
    """(score, exact, exit) of address in a build-and-verify --json result; unscored is 0. A
    function holding a stand-in (stophook.standins) gets exit EXIT_STANDIN, so the loop does not
    commit it."""
    if not verify:
        return 0.0, False, 2
    r = next((x for x in verify.get('results', []) if x.get('address') == address), None)
    if r is None or r.get('error') and 'relocs' not in r:
        return 0.0, False, verify.get('exit', 2)
    code = verify.get('exit', 2)
    if code == 0 and stophook.standins(verify, address):
        code = EXIT_STANDIN
    return float(r.get('score', 0.0)), bool(r.get('exact')), code


def partner_improved(verify, partners, baselines):
    """True when a pair partner the verify result scored beats what it had at the start (a
    higher score, or newly exact)."""
    for p in partners:
        r = next((x for x in (verify or {}).get('results', []) if x.get('address') == p), None)
        if r is None or r.get('error') and 'relocs' not in r:
            continue
        old = (baselines or {}).get(p) or {}
        if r.get('score', 0.0) > old.get('score', 0.0) + 1e-6 or (
                r.get('exact') and not old.get('exact')):
            return True
    return False


def partner_worse(verify, partners, baselines):
    """True when a pair partner the verify result scored is below what it had at the start, or
    lost its exact status."""
    for p in partners:
        r = next((x for x in (verify or {}).get('results', []) if x.get('address') == p), None)
        old = (baselines or {}).get(p)
        if r is None or not old or r.get('error') and 'relocs' not in r:
            continue
        if r.get('score', 0.0) + 1e-6 < old.get('score', 0.0) or (
                old.get('exact') and not r.get('exact')):
            return True
    return False


def judge(entry, verify, before, baselines=None):
    """(score, kind, exit, improved) of a finished round. The round is kept when any member of
    the group improved and the queued function did not get worse: the queued function itself
    higher or newly exact, or (a pair) a partner higher or newly exact; no member, lead or
    partner, may be below its starting score. The queued function's
    score and kind (`exact` / `partial`) are what the commit and the attempt log record; it stays
    in the queue for its next attempt while it is not exact."""
    s, exact, code = score(verify, entry['address'])
    if multi.is_group(entry):
        # Each target was judged on its own (multi.isolate); the build must be clean.
        up, kind = multi.judge(entry)
        return s, kind, (verify or {}).get('exit', 2), up
    lead_up = s > float(before) + 1e-6 or exact
    worse = s + 1e-6 < float(before) or partner_worse(verify, partners_of(entry), baselines)
    up = lead_up or partner_improved(verify, partners_of(entry), baselines)
    return s, 'exact' if exact else 'partial', code, int(up and not worse)


def seed_matched(dest, src=None):
    """Make the lane's matched set at `dest` hold at least everything the committed one does:
    a copy of it when `dest` is absent, else `dest` with every entry the committed set has higher
    (a develop merged into the lane since) put back. Never lowers an entry of the lane's."""
    src = src or paths.COMMITTED_MATCHED_SET
    base = matched.load(src)
    lane = matched.load(dest)
    out = matched.merged(lane, base)
    if not os.path.exists(dest) or out != lane:
        os.makedirs(os.path.dirname(os.path.abspath(dest)), exist_ok=True)
        matched.save(dest, out)
    return out


REVERTS = re.compile(r'^This reverts commit ([0-9a-f]{7,40})', re.M)


def reverted_scores(log_text, module):
    """{matched-set key} of the functions whose latest `Harness-Score:` commit a later commit
    reverted, from `git log -z --format=%H%n%B` text (newest first): a record is the commit's full
    hash, a newline, then its message; `git revert` writes `This reverts commit <hash>.` into the
    message. A function scored again after a revert is not in the result."""
    scored, reverted = {}, set()
    for record in log_text.split('\0'):
        record = record.strip('\n')
        if not record:
            continue
        sha, _, body = record.partition('\n')
        reverted.update(REVERTS.findall(body))
        for line in body.splitlines():
            m = re.fullmatch(rf'Harness-Score: {re.escape(module)} (0x[0-9a-fA-F]{{1,8}}) \S+',
                             line.strip())
            if m:
                scored.setdefault(matched.key(int(m.group(1), 16)), sha)
    return {k for k, sha in scored.items()
            if any(sha.startswith(r) or r.startswith(sha) for r in reverted)}


def drop_reverted(dest, claimed, log_text, module, src=None):
    """Drop from the lane's matched set at `dest` each entry that (1) the committed set does not
    have, so develop never recorded it, (2) no source claims now (`claimed`: matched-set keys),
    and (3) whose `Harness-Score:` commit on this branch was reverted (reverted_scores). Such an
    entry is the lane's record of its own reverted work, which the start check would otherwise
    report as a regression. Any other unclaimed entry stays and is reported. Returns the INFO
    lines, one per dropped entry."""
    lane = matched.load(dest)
    base = matched.load(src or paths.COMMITTED_MATCHED_SET)
    gone = [k for k in sorted(lane['functions']) if k not in base['functions'] and k not in claimed]
    if not gone:
        return []
    reverted = reverted_scores(log_text, module)
    drop = [k for k in gone if k in reverted]
    lines = []
    for k in drop:
        old = lane['functions'].pop(k)
        lines.append(f'INFO  lane matched set: dropped {k} {old.get("name", "")} '
                     f'({old.get("score", 0):.2f}%): its commit on this branch was reverted and no '
                     'source claims it; the committed matched set never had it')
    if drop:
        matched.save(dest, lane)
    return lines


def prune_reverted(dest, src_root=None):
    """drop_reverted on the lane's set at `dest`, reading the claims under the source root and
    the branch's history from git."""
    import subprocess
    module = source.load_units()['module']
    claimed = {matched.key(a) for a, anns in source.scan_annotations(
        src_root or paths.SRC_ROOT, module).items() if any(x.kind == 'FUNCTION' for x in anns)}
    log = subprocess.run(['git', 'log', '-z', '--format=%H%n%B', 'HEAD'], cwd=paths.REPO,
                         capture_output=True, text=True, check=True).stdout
    return drop_reverted(dest, claimed, log, module)


def score_trailers(module, address, score, exact, entry=None, verify=None):
    """The commit's `Harness-Score:` trailers: the function's, then one for each pair partner
    the session scored."""
    lines = [score_trailer(module, address, score, exact)]
    for p in partner_results(entry or {}, verify):
        lines.append(score_trailer(module, p['address'], p['score_after'], p['exact']))
    return '\n'.join(lines)


def score_trailer(module, address, score, exact):
    """The commit trailer that records a function's result where `git log` can read it:
    `Harness-Score: STARFLEETOP 0x00401234 exact`, or the percent for an improvement."""
    return (f'Harness-Score: {module} {matched.key(int(address, 16))} '
            f'{"exact" if exact else f"{float(score):.2f}"}')


def partners_of(entry):
    """The pair partners of a queue entry or claim (addresses, 0x...), or []."""
    pair = entry.get('pair') or {}
    return list(pair.get('partners') or [])


def verify_ids(entry):
    """What to verify and record for an entry: its address, then each pair partner the source
    claims with a FUNCTION annotation (a partner it has not claimed yet cannot be scored, and a
    STUB is no claim)."""
    if multi.is_group(entry):
        # A group (a queue entry, or the claim, which lists the addresses): the targets the
        # source claims; the lead alone when it claims none, so the run reports that.
        found = source.scan_annotations(paths.SRC_ROOT, source.load_units()['module'])
        own = [a for a in multi.addresses(entry)
               if any(x.kind == 'FUNCTION' for x in found.get(int(a, 16), []))]
        return own or [entry['address']]
    out = [entry['address']]
    partners = partners_of(entry)
    if partners:
        found = source.scan_annotations(paths.SRC_ROOT, source.load_units()['module'])
        out += [p for p in partners
                if any(a.kind == 'FUNCTION' for a in found.get(int(p, 16), []))]
    return out


def partner_results(entry, verify):
    """[{address, name, exact, score_before, score_after}] for the entry's pair partners the
    verify result scored, for the attempt log."""
    got = []
    for p in partners_of(entry):
        r = next((x for x in (verify or {}).get('results', []) if x.get('address') == p), None)
        if r is not None and not (r.get('error') and 'relocs' not in r):
            got.append(dict(address=p, name=r.get('name', ''), exact=bool(r.get('exact')),
                            score_before='0.00', score_after=f'{float(r.get("score", 0.0)):.2f}'))
    return got


def claim(entry, verify):
    s, exact, _ = score(verify, entry['address'])
    c = dict(address=entry['address'], name=entry['name'], model=entry.get('model'),
             baseline_score=s, baseline_exact=exact, max_blocks=MAX_BLOCKS, blocks=0)
    if multi.is_group(entry):
        # Every target is the session's: its claim line may change, and the Stop hook judges
        # each against its own starting score (stophook.decide_group).
        data = matched.load(paths.MATCHED_SET)
        c['targets'] = multi.addresses(entry)
        c['target_baselines'] = multi.baselines(
            entry, verify, lambda a: matched.recorded(data, int(a, 16)))
    if entry.get('pair'):
        c['partners'] = partners_of(entry)
        # What each partner had recorded when the session started: the Stop hook and the loop
        # keep a round in which a partner improved too (`judge`).
        data = matched.load(paths.MATCHED_SET)
        c['partner_baselines'] = {
            p: dict(score=(matched.recorded(data, int(p, 16)) or {}).get('score', 0.0),
                    exact=bool((matched.recorded(data, int(p, 16)) or {}).get('exact')))
            for p in c['partners']}
    os.makedirs(os.path.dirname(paths.CLAIM), exist_ok=True)
    with open(paths.CLAIM, 'w') as f:
        json.dump(c, f)
    return c


ROLES = {
    'build': 'Your job is to build this function: write it from the original instructions.',
    'fix': ('Your job is a fix round: an earlier attempt left this function at the baseline '
            'score below. Start from the side-by-side listing and the notes from earlier '
            'attempts at the end of this prompt, and close the remaining differences; rewrite '
            'only what the listing shows is wrong.'),
}


def pair_text(entry):
    """The prompt's paragraph on the entry's pair, or nothing."""
    pair = entry.get('pair')
    if not pair:
        return ''
    from . import pairs
    return '\n' + pairs.describe(pair, pair.get('states') or {}, pair.get('names') or {}) + '\n'


def prompt(entry, template_path=None, index=None, pack_text='', notes_text=''):
    """The session's prompt: the template filled in, then the context pack, the handoff notes
    of earlier attempts on the function, and the batch brief, each after a `---` line."""
    if multi.is_group(entry):
        return group_prompt(entry, None, index, pack_text, notes_text)
    template_path = template_path or os.path.join(paths.HARNESS, 'prompts', 'function.md')
    with open(template_path) as f:
        text = f.read()
    fn = None
    if index is not None:
        fn = index.by_address.get(int(entry['address'], 16))
    c = load(paths.CLAIM) or {}
    values = {
        'ADDRESS': entry['address'],
        'NAME': entry['name'],
        'SIZE': str(entry.get('size', '')),
        'MANGLED': (fn.mangled if fn else '') or '(none known)',
        'PROTOTYPE': (fn.demangled if fn else '') or '(none known)',
        'TRANSLATION_UNIT': (fn.translation_unit if fn else '') or '(not known)',
        'ATTEMPT': str(entry.get('attempts', 0) + 1),
        'MODEL': entry.get('model', ''),
        'ROLE': ROLES[entry.get('role', 'build')],
        'BASELINE': f'{c.get("baseline_score", 0.0):.2f}',
        'SRC_ROOT': os.path.relpath(paths.SRC_ROOT, paths.REPO),
        'PAIR': pair_text(entry),
        'SDK_HEADERS': os.path.join(paths.REFERENCE, 'installed game',
                                    'Starfleet Command Orion Pirates', 'OP API - R2.1'),
    }
    for k, v in values.items():
        text = text.replace('{{' + k + '}}', v)
    return _appended(text, pack_text, notes_text)


GROUP_ROLES = {
    'build': 'Your job is to build these functions: write each from the original instructions.',
    'fix': ('Your job is a fix round: earlier attempts left these functions at the starting '
            'scores listed below. Start from the side-by-side listings and the notes from '
            'earlier attempts at the end of this prompt, and close the remaining differences; '
            'rewrite only what the listings show is wrong.'),
}
SHARED_RULES = '## Deleting destructors'


def group_prompt(entry, template_path=None, index=None, pack_text='', notes_text=''):
    """The prompt of a group (harness/lib/multi.py): harness/prompts/group.md filled in with
    every target, then the rules of harness/prompts/function.md (from its deleting-destructor
    section on), then the pack, the notes and the brief as for one function."""
    template_path = template_path or os.path.join(paths.HARNESS, 'prompts', 'group.md')
    with open(template_path) as f:
        text = f.read()
    with open(os.path.join(paths.HARNESS, 'prompts', 'function.md')) as f:
        rules = f.read()
    text = text.rstrip('\n') + '\n\n' + rules[rules.index(SHARED_RULES):]
    c = load(paths.CLAIM) or {}
    base = c.get('target_baselines') or {}
    lines = []
    for t in entry['targets']:
        fn = index.by_address.get(int(t['address'], 16)) if index is not None else None
        b = base.get(t['address']) or {}
        lines.append(
            f'- `{t["address"]}` {t["name"]}: {t.get("size", "")} bytes; mangled '
            f'`{(fn.mangled if fn else "") or "(none known)"}`; prototype '
            f'`{(fn.demangled if fn else "") or "(none known)"}`; score at the start '
            f'{float(b.get("score", 0.0)):.2f}%; attempt {t.get("attempts", 0) + 1}')
    addrs = multi.addresses(entry)
    values = {
        'COUNT': str(len(addrs)),
        'TARGETS': '\n'.join(lines),
        'FIRST': addrs[0],
        'ADDRESSES': ' '.join(addrs),
        'UNIT': entry.get('group_unit') or '(not known)',
        'MODEL': entry.get('model', ''),
        'ROLE': GROUP_ROLES[entry.get('role', 'build')],
        'SRC_ROOT': os.path.relpath(paths.SRC_ROOT, paths.REPO),
        'SDK_HEADERS': os.path.join(paths.REFERENCE, 'installed game',
                                    'Starfleet Command Orion Pirates', 'OP API - R2.1'),
    }
    for k, v in values.items():
        text = text.replace('{{' + k + '}}', v)
    return _appended(text, pack_text, notes_text, 'these functions')


def _appended(text, pack_text, notes_text, what='this function'):
    """The prompt with the context pack, the handoff notes of earlier attempts and the batch
    brief after it, each after a `---` line."""
    if pack_text.strip():
        text = text.rstrip('\n') + '\n\n---\n\n' + pack_text.strip() + '\n'
    if notes_text.strip():
        text = (text.rstrip('\n') + f'\n\n---\n\n## Notes from earlier attempts on {what}'
                '\n\n' + notes_text.strip() + '\n')
    brief = os.environ.get('HARNESS_BRIEF')
    if brief:
        try:
            with open(brief) as f:
                extra = f.read().strip()
        except OSError as e:
            raise SystemExit(f'ERROR cannot read the batch brief {brief}: {e}')
        if extra:
            text = text.rstrip('\n') + '\n\n---\n\n' + extra + '\n'
    return text


def limited(out):
    """True when a claude -p run stopped on a usage or rate limit rather than on the task."""
    if out is None:
        return False
    if not out.get('is_error') and out.get('subtype', 'success') == 'success':
        return False
    # An HTTP 429 from the API is a rate or usage limit whatever the message says.
    if out.get('api_error_status') == 429:
        return True
    return bool(LIMIT.search(json.dumps(out.get('result', '')) + ' ' + str(out.get('subtype', ''))))


def auth_error(out):
    """True when a claude -p run never started because the login failed."""
    if out is None or not out.get('is_error'):
        return False
    return bool(AUTH.search(json.dumps(out.get('result', ''))))


def subscription_login(status):
    """(ok, why) from `claude auth status`: logged in, and not with an API key, which would
    bill the API instead of the Max plan."""
    if not status or not status.get('loggedIn'):
        return False, 'claude is not logged in: run `claude auth login` with the Max account'
    method = str(status.get('authMethod', '')).lower()
    if 'api' in method or 'key' in method:
        return False, f'claude is logged in with {method}, not the Max subscription'
    return True, f'claude logged in ({method})'


REQUEST = re.compile(r'^[ \t]*((?:HEADER|UNIT) REQUEST:[ \t]*(\S.*?))[ \t]*$', re.M)
REQUEST_FILE = re.compile(r'[\w./+-]+\.(?:h|hpp|inl|c|cpp|cxx)\b')
REQUEST_FOR = re.compile(r'\(for ([^()]*)\)')


def lane_may_edit(name):
    """True when the lane's file list allows the requested file: a path under the source root,
    with or without its `op/`, or a bare file name that any allowed file there has."""
    rel = name[len('op/'):] if name.startswith('op/') else name
    found = [os.path.join(paths.SRC_ROOT, rel)]
    if '/' not in rel:
        found += glob.glob(os.path.join(glob.escape(paths.SRC_ROOT), '**', glob.escape(rel)),
                           recursive=True)
    return any(guard.check_lane(p, name) is None for p in found)


def blocked_by(text, addresses, shared=False):
    """The first `HEADER REQUEST:` or `UNIT REQUEST:` line of a session's final message that asks
    for a file outside the lane's file list, or ''. A line whose `(for 0x...)` names only other
    functions does not count, nor, in a session shared by several functions (`shared`), one that
    names none. Without a lane file list no file is out of reach."""
    if not os.environ.get('HARNESS_LANE_FILES'):
        return ''
    own = {int(a, 16) for a in addresses}
    for m in REQUEST.finditer(text or ''):
        named = {int(x, 16) for part in REQUEST_FOR.findall(m.group(2))
                 for x in re.findall(r'\b0x[0-9A-Fa-f]{1,8}\b', part)}
        if (named or shared) and not named & own:
            continue
        file = REQUEST_FILE.search(m.group(2))
        if file and lane_may_edit(file.group()):
            continue
        return ' '.join(m.group(1).split())
    return ''


def row(entry, outcome, before, after, out, secs, now, verify=None, shared=False):
    """One attempt-log row. Tokens, cost and turns come from the session's JSON result; when
    there is none (a session stopped by its time box leaves an empty or cut-off file) they are
    left empty, meaning unknown, never 0."""
    known = isinstance(out, dict) and 'total_cost_usd' in out
    u = (out.get('usage') or {}) if known else {}

    def value(d, key):
        return d.get(key, 0) if known else ''
    r = dict(time=now, address=entry['address'], name=entry['name'], model=entry.get('model'),
             outcome=outcome, score_before=f'{float(before):.2f}',
             score_after=f'{float(after):.2f}', input_tokens=value(u, 'input_tokens'),
             output_tokens=value(u, 'output_tokens'),
             cache_read_tokens=value(u, 'cache_read_input_tokens'),
             cache_write_tokens=value(u, 'cache_creation_input_tokens'),
             cost_usd=value(out if known else {}, 'total_cost_usd'),
             turns=value(out if known else {}, 'num_turns'), seconds=secs)
    if entry.get('pair'):
        # What the pair's partners scored (queue.py record settles them with the lead's run).
        r['partners'] = partner_results(entry, verify)
    if outcome in ('failed', 'no-change') and isinstance(out, dict):
        # A session that kept nothing and asked for a file it may not edit: another one would
        # only ask again, so queue.py record ends the run (workqueue.settle).
        blocked = blocked_by(out.get('result'), [entry['address']] + partners_of(entry), shared)
        if blocked:
            r['blocked'] = blocked
    return r


def final_outcome(outcome, rc):
    """The outcome to log: `timeout` for a session its time box stopped (exit status 124),
    unless it left an exact match or tampered with the tree; the scores say how far it got."""
    if str(rc) == '124' and outcome not in ('exact', 'tampered', 'dry-run'):
        return 'timeout'
    return outcome


def claim_lines(src_root, claimed):
    """Every claim line in the tree except the claimed function's (or functions': an address or
    a collection of them, the pair of a deleting destructor), sorted, one per line:
    `path<TAB>kind module 0xaddress`. The loop compares it before and after a session."""
    own = {claimed} if isinstance(claimed, int) else set(claimed)
    if not os.path.isdir(src_root):
        raise SystemExit(f'claim snapshot: {src_root} is not a directory')
    out = []
    for d, dirs, files in os.walk(src_root):
        dirs[:] = sorted(x for x in dirs if not x.startswith('.'))
        for name in sorted(files):
            if not name.lower().endswith(guard.ANNOTATED_EXTS):
                continue
            p = os.path.join(d, name)
            with open(p, encoding='latin1') as f:
                for line in f:
                    m = guard.CLAIM_LINE.match(line)
                    if m and int(m.group(3), 16) not in own:
                        out.append(f'{os.path.relpath(p, src_root)}\t{m.group(1)} {m.group(2)} '
                                   f'0x{int(m.group(3), 16):08x}')
    return sorted(out)


def isolate_cli(entry_path, verify_path, head, src_root):
    """`isolate`: judge a group's targets one by one and put back the definitions of the ones
    not kept (multi.isolate); the verdicts go into the entry, the verify result the round is
    judged on into `verify_path` (the first one kept beside it). Nothing for one function."""
    entry = load(entry_path)
    if not multi.is_group(entry):
        return 0
    src_root = os.path.abspath(src_root)
    found = source.scan_annotations(src_root, source.load_units()['module'])
    claimed = {a for a in multi.addresses(entry)
               if any(x.kind == 'FUNCTION' for x in found.get(int(a, 16), []))}
    base = entry.get('baselines') or (load(paths.CLAIM) or {}).get('target_baselines') or {}

    def before_text(path):
        return multi.git_before(head, os.path.relpath(os.path.realpath(path),
                                                      os.path.realpath(paths.REPO)))
    first = load(verify_path)
    v, verify, lines = multi.isolate(entry, first, base, src_root, before_text,
                                     multi.run_record, claimed)
    if first is not None and verify is not first:
        root, ext = os.path.splitext(verify_path)
        os.replace(verify_path, root + '.first' + ext)
        with open(verify_path, 'w') as f:
            json.dump(verify, f)
    entry['verdicts'] = v
    multi.save(entry_path, entry)
    for line in lines + multi.report(v):
        print(line)
    return 0


def main(argv):
    cmd = argv[0]
    if cmd == 'claim':
        entry = load(argv[1])
        c = claim(entry, load(argv[2]))
        if multi.is_group(entry):
            # The round's record of each target's starting score (label, isolate, rows).
            multi.save(argv[1], dict(entry, baselines=c['target_baselines']))
        print(f'{c["baseline_score"]:.2f}')
    elif cmd == 'prompt':
        entry = load(argv[1])
        pack_text = ''
        if os.environ.get('HARNESS_PACK', '1') != '0':
            from . import pack
            try:
                index, exe, ms, unit_map = pack.load_inputs()
                build = pack.build_group if multi.is_group(entry) else pack.build
                pack_text = build(entry, index, exe, ms, unit_map=unit_map)
            except Exception as e:  # a missing input must not stop the round
                pack_text = f'## Context pack\n\n(not built: {type(e).__name__}: {e})\n'
            if len(argv) > 2:
                with open(argv[2], 'w') as f:
                    f.write(pack_text)
        from . import notes
        if multi.is_group(entry):
            notes_text = '\n\n'.join(f'### {a}\n\n{n}' for a, n in (
                (a, notes.latest(a, limit=notes.SHOWN_MAX // len(multi.addresses(entry))))
                for a in multi.addresses(entry)) if n)
        else:
            notes_text = notes.latest(entry['address'])
        print(prompt(entry, index=funcs.FunctionIndex(paths.FUNCTIONS_CSV), pack_text=pack_text,
                     notes_text=notes_text))
    elif cmd == 'score':
        s, exact, code = score(load(argv[1]), argv[2])
        print(f'{s:.2f} {"exact" if exact else "partial"} {code}')
    elif cmd == 'seed':
        seed_matched(argv[1])
    elif cmd == 'prune':
        for line in prune_reverted(argv[1], argv[2] if len(argv) > 2 else None):
            print(line)
    elif cmd == 'trailer':
        entry = load(argv[4]) if len(argv) > 4 else None
        print(score_trailers(source.load_units()['module'], argv[1], argv[2], argv[3] == 'exact',
                             entry, load(argv[5]) if len(argv) > 5 else None))
    elif cmd == 'claims':
        print('\n'.join(claim_lines(argv[1], {int(a, 16) for a in argv[2:]})))
    elif cmd == 'judge':
        s, kind, code, improved = judge(load(argv[1]), load(argv[2]), argv[3],
                                        (load(paths.CLAIM) or {}).get('partner_baselines'))
        print(f'{s:.2f} {kind} {code} {improved}')
    elif cmd == 'group':
        entry = load(argv[1])
        if multi.is_group(entry):
            print(' '.join(multi.addresses(entry)))
        else:
            print(' '.join([entry['address']] + partners_of(entry)))
    elif cmd == 'targets':
        print(' '.join(multi.addresses(load(argv[1]))))
    elif cmd == 'kept':
        print(' '.join(multi.kept(load(argv[1]))))
    elif cmd == 'label':
        print(multi.label(load(argv[1]), argv[2], argv[3]))
    elif cmd == 'isolate':
        return isolate_cli(*argv[1:5])
    elif cmd == 'message':
        entry, verify = load(argv[1]), load(argv[2])
        sys.stdout.write(multi.message(entry, verify, *argv[3:7]))
    elif cmd == 'ids':
        print(' '.join(verify_ids(load(argv[1]))))
    elif cmd == 'limited':
        return 0 if limited(load(argv[1])) else 1
    elif cmd == 'autherror':
        return 0 if auth_error(load(argv[1])) else 1
    elif cmd == 'login':
        ok, why = subscription_login(load(argv[1]))
        print(why)
        return 0 if ok else 1
    elif cmd == 'outcome':
        print(final_outcome(argv[1], argv[2]))
        entry = load(argv[3]) if len(argv) > 3 else None
        if multi.is_group(entry):
            # Each target's outcome, as the round left it: committed or reset (rows, notes).
            got = multi.target_outcomes(entry, argv[1], argv[1] in multi.KEPT)
            entry['outcomes'] = {a: final_outcome(o, argv[2]) for a, o in got.items()}
            multi.save(argv[3], entry)
    elif cmd == 'row':
        entry, outcome, before, after, out, secs, now = argv[1:8]
        verify = load(argv[8]) if len(argv) > 8 else None
        entry = load(entry)
        if multi.is_group(entry):
            # One row per target, the session's usage split between them (multi.rows).
            print(json.dumps(multi.rows(entry, outcome, load(out), secs, now)))
        else:
            print(json.dumps(row(entry, outcome, before, after, load(out), secs, now, verify)))
    else:
        print(__doc__)
        return 2
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
