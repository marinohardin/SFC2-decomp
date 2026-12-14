"""Observe existing harness outputs. Never launch a build or change a queue."""
import argparse
from collections import Counter, defaultdict
import hashlib
import json
import os
from pathlib import Path
import re
import sqlite3
import subprocess
import sys
import tempfile

import lane_records as lr

NAME = 'observations.sqlite'
SCHEMA = """
CREATE TABLE IF NOT EXISTS builds(
 id INTEGER PRIMARY KEY, stream TEXT, address INTEGER, stamp INTEGER, digest TEXT,
 base TEXT, inputs TEXT, build_key TEXT, score REAL, exact INTEGER, failed INTEGER,
 label TEXT, dependencies TEXT, UNIQUE(stream,address,stamp,digest));
CREATE INDEX IF NOT EXISTS builds_address ON builds(address);
CREATE TABLE IF NOT EXISTS current_inputs(
 stream TEXT, address INTEGER, base TEXT, inputs TEXT, build_key TEXT, present INTEGER,
 PRIMARY KEY(stream,address));
"""


def sha(value):
    return hashlib.sha256(value).hexdigest()


def revision():
    return subprocess.check_output(['git','rev-parse','HEAD'],text=True).strip()


def blockers(label):
    # Only consume explicit addresses from the native diagnostic.
    waits = label.get('waits') or ''
    if not waits.startswith(('unnamed:', 'evidence:')):
        return []
    return sorted(set(re.findall(r'\b0x[0-9a-fA-F]{8}\b', waits.lower())))


def files(build):
    """Read the same result paths as the harness. Reject ambiguous or changing input."""
    seen = {}
    for path in build.glob('*/0x*/result.json'):
        stamp = path.stat().st_mtime_ns
        raw = lr.load(path)
        row = json.loads(raw)
        addr = lr.address(row['address'])
        lr.check(addr == lr.address(path.parent.name) and addr not in seen,
                 'ambiguous build result, inspect lane state')
        key = path.parent.parent/'build.key'
        token = lr.load(key).decode().strip() if key.exists() else None
        if token:
            lr.check(re.fullmatch('[a-f0-9]{64}',token), 'unexpected build key')
        score = row.get('score')
        if not row.get('error'):
            lr.check(type(score) in (float,int) and 0 <= score <= 100 and
                     type(row.get('exact')) is bool, 'invalid score')
        seen[addr] = dict(path=path, stamp=stamp, digest=sha(raw), unit=row['unit'],
                          key=token, score=score, exact=row.get('exact'), failed=bool(row.get('error')),
                          differing=row.get('diff_count'),
                          wrong_refs=sum(r.get('status')=='mismatch' for r in row.get('relocs') or []))
    return seen


def fingerprints(root, tree, rows):
    """Advisory source and include hashes. The compiler key remains separate."""
    hashes = {}
    dates = {}
    values = {}
    context = []
    for name in ('analysis/symbols/STARFLEETOP.tsv','analysis/results/matched_set.json',
                 'op/UNITS.tsv','harness/units.json'):
        path = root/name
        context.append(sha(lr.load(path)) if path.is_file() else None)
    for unit in {row['unit'] for row in rows.values()}:
        lr.check(unit in tree.files and not Path(unit).is_absolute()
                 and '..' not in Path(unit).parts, 'unknown build source')
        paths = sorted({unit} | tree.closure(unit))
        for name in paths:
            if name not in hashes:
                path = root/'op'/name
                lr.check((root/'op') in path.resolve().parents, 'outside source tree')
                hashes[name] = sha(lr.load(path))
                dates[name] = path.stat().st_mtime_ns
        values[unit] = (sha(lr.encode([context,[(n,hashes[n]) for n in paths]]).encode()),
                        max(dates[n] for n in paths))
    return values


def remember(db, stream, base, rows, hashes, labels):
    """First sight binds a result to its observed inputs, never to later edits."""
    app = db.execute('PRAGMA application_id').fetchone()[0]
    if not app:
        lr.check(not db.execute('SELECT 1 FROM sqlite_master').fetchone(),'expected empty database')
        db.execute('PRAGMA application_id=1397113652')
    lr.check(app in (0,1397113652),'wrong observation database')
    db.executescript(SCHEMA)
    db.execute("""CREATE TABLE IF NOT EXISTS borrowed_labels(
                  build INTEGER PRIMARY KEY, publication TEXT)""")
    counts = Counter()
    groups = defaultdict(set)
    with db:
        db.execute('BEGIN IMMEDIATE')
        db.execute('UPDATE current_inputs SET present=0 WHERE stream=?',(stream,))
        for addr,row in rows.items():
            key = row['key']
            inputs, edited = hashes[row['unit']]
            stamp, digest = row['stamp'], row['digest']
            db.execute('INSERT OR REPLACE INTO current_inputs VALUES (?,?,?,?,?,1)',
                       (stream,addr,base,inputs,key))
            if edited > stamp:
                counts['stale'] += 1
                db.execute('UPDATE current_inputs SET present=0 WHERE stream=? AND address=?',
                           (stream,addr))
                continue
            label = labels.get(addr,{})
            deps = blockers(label)
            found = db.execute("""SELECT base,inputs,build_key,label,dependencies FROM builds
                                  WHERE stream=? AND address=? AND stamp=? AND digest=?""",
                               (stream,addr,stamp,digest)).fetchone()
            if found:
                counts['seen'] += 1
                if tuple(found[:3]) != (base,inputs,key):
                    counts['stale'] += 1
                    continue
                deps = json.loads(found[4])
            else:
                if key and db.execute("""SELECT 1 FROM builds WHERE stream=? AND address=?
                        AND base=? AND inputs=? AND build_key=? LIMIT 1""",
                        (stream,addr,base,inputs,key)).fetchone():
                    counts['possible_repeat'] += 1
                db.execute("""INSERT INTO builds VALUES
                    (NULL,?,?,?,?,?,?,?,?,?,?,?,?)""",
                    (stream,addr,stamp,digest,base,inputs,key,row['score'],row['exact'],
                     row['failed'],label.get('label'),lr.encode(deps)))
                if label.get('publication'):
                    db.execute('INSERT INTO borrowed_labels VALUES(last_insert_rowid(),?)',
                               (label['publication'],))
                counts['new'] += 1
            if not key:
                counts['unkeyed'] += 1
            if row['failed']:
                counts['failed'] += 1
            elif row['exact']:
                counts['exact'] += 1
            else:
                counts['partial'] += 1
                for target in deps:
                    groups[target].add(addr)
    return counts, groups


def header_groups(lane_file, root):
    """Use explicit planner holds only. No guesses from prose or class names."""
    groups = defaultdict(set)
    if not lane_file:
        return groups
    path = Path(lane_file)
    match = re.fullmatch(r'files-([\w.-]+)\.txt',path.name)
    if not match or not path.is_file():
        return groups
    table = path.with_name('functions-'+match[1]+'.tsv')
    if not table.is_file():
        return groups
    allowed = set(lr.load(path).decode().splitlines())
    for row in lr.parse_tsv(lr.load(table)):
        if row['status']!='blocked':
            continue
        header = row['blocking_header'].removeprefix('op/')
        unit = row['unit'].removeprefix('op/')
        if (not re.fullmatch(r'[\w./+-]+\.(h|hpp|inl)',header) or '..' in header
                or header.startswith('/') or 'op/'+unit not in allowed):
            continue
        source = root/'op'/header
        if source.is_file() and source.resolve()==source:
            groups[header].add(lr.address(row['address']))
    return groups


def draft(base, counts, groups, headers):
    lines = ['## Local harness observations', '',
             f"Revision {base[:12]}. Observed build files only. No integration or claim credit.",
             f"Exact {counts['exact']}, partial {counts['partial']}, errors {counts['failed']}.",
             f"Stale results excluded {counts['stale']}. Missing build keys {counts['unkeyed']}.",
             '', 'Shared dependency leads from partial results']
    leads = sorted(((a,len(s)) for a,s in groups.items() if len(s)>1),key=lambda r:(-r[1],r[0]))
    lines.extend(f'- {a} appears in {n} diagnostics' for a,n in leads[:10])
    if not leads:
        lines.append('- None observed')
    if headers:
        lines.append('Shared planner leads (verify against the current lane)')
        for header,addresses in sorted(headers.items(),key=lambda x:(-len(x[1]),x[0]))[:10]:
            lines.append(f'- {header} appears in {len(addresses)} blocked planner rows')
    lines.append('Review the scope and official evidence before sharing.')
    return '\n'.join(lines)+'\n'


def hints(folder, base, addresses):
    """Bounded, non-sensitive prior evidence for existing reports."""
    path = folder/NAME
    if not path.is_file():
        return {}
    db = sqlite3.connect(path.resolve().as_uri()+'?mode=ro',uri=True)
    result = {}
    try:
        db.execute('BEGIN')
        borrowed = dict(db.execute('SELECT build,publication FROM borrowed_labels')) if db.execute(
            "SELECT 1 FROM sqlite_master WHERE name='borrowed_labels'").fetchone() else {}
        for addr in addresses:
            prior = db.execute("""SELECT b.base,b.score,b.exact,b.failed,b.label,
                b.build_key,b.inputs,c.base,c.inputs,c.build_key,c.present,b.id,
                (SELECT count(*) FROM builds x WHERE x.address=b.address AND x.stream=b.stream
                  AND x.base=b.base AND x.inputs=b.inputs AND x.build_key=b.build_key)
                FROM builds b LEFT JOIN current_inputs c USING(stream,address)
                WHERE b.address=? ORDER BY b.id DESC LIMIT 3""",(addr,)).fetchall()
            items = []
            for rev,score,exact,failed,label,key,inputs,current,source,stamp,present,identity,n in prior:
                stale = not present or rev!=base or (rev,inputs,key)!=(current,source,stamp)
                items.append(dict(base=rev,score=score,exact=exact,failed=failed,label=label,
                                  stale=stale,possible_repeat=bool(key and n>1),
                                  label_publication=borrowed.get(identity)))
            if items:
                result[addr] = dict(builds=items)
    finally:
        db.close()
    lane = folder/'lanes.sqlite'
    if lane.is_file():
        db = sqlite3.connect(lane.resolve().as_uri()+'?mode=ro',uri=True)
        try:
            db.execute('BEGIN')
            for addr in addresses:
                rows = db.execute("""SELECT base,count(*) FROM attempts JOIN runs USING(run)
                                     WHERE address=? GROUP BY base""",(addr,)).fetchall()
                if rows:
                    result.setdefault(addr,{}).update(attempts=sum(n for rev,n in rows if rev==base),
                        other_revision_attempts=sum(n for rev,n in rows if rev not in (base,'0'*40)),
                        undated_attempts=sum(n for rev,n in rows if rev=='0'*40))
        finally:
            db.close()
    return result


def ingest_lane(folder, paths, state, stream):
    lane = paths.LANE
    lr.check(re.fullmatch(lr.ID,lane),'unsupported lane name')
    scope = dict(run='auto-'+stream, actor='unknown', base='0'*40,
                 lane=lane,claim=0,mode='native')
    db = sqlite3.connect(folder/'lanes.sqlite')
    try:
        overrides = dict(difficult=Path(paths.DIFFICULT),revisit=Path(paths.REVISIT),
                         labels=Path(paths.NEARMISS),selection=Path(paths.SELECTION))
        shared = Path(paths.ATTEMPTS)
        if shared != state/'attempts.tsv':
            overrides['attempt'] = None
        local = lr.ingest(db,scope,lr.native(state,lane,paths.LISTS,overrides))
        if shared.is_file() and shared != state/'attempts.tsv':
            # A global stream can span many lanes and revisions. Keep it unattributed.
            scope.update(run='shared-'+sha(str(shared).encode()),lane='shared',mode='shared',
                         base='0'*40)
            records = [('shared',str(i),lr.normalize(row))
                       for i,row in enumerate(lr.parse_tsv(lr.load(shared),lr.FIELDS))]
            if records:
                local['shared'] = lr.ingest(db,scope,records)
        return local
    finally:
        db.close()


def observe(folder):
    root = Path.cwd().resolve()
    sys.path[:0] = [str(root),str(root/'tools')]
    from harness.lib import paths, nearmiss
    from lane_plan import Tree
    state = Path(paths.STATE)
    lr.check(Path(paths.REPO).resolve()==root and state.resolve()==state, 'wrong checkout or state')
    lr.check(lr.load(state/'worktree.txt').decode().strip()==str(root),'state belongs to another checkout')
    folder = folder.resolve()
    lr.check(not any((p/'.git').exists() for p in (folder,*folder.parents)), 'use private storage')
    folder.mkdir(parents=True,exist_ok=True)
    for name in (NAME,'lanes.sqlite','Lane-summary.md'):
        path = folder/name
        lr.check(not path.is_symlink() and (not path.exists() or path.stat().st_nlink==1),
                 'unsafe private output')
    summary = folder/'Lane-summary.md'
    if summary.exists():
        lr.check(lr.load(summary).startswith(b'## Local harness observations\n'),
                 'refusing to replace unrelated summary')
    headers = header_groups(os.environ.get('HARNESS_LANE_FILES'),root)
    base = revision()
    stream = sha(str(state).encode())[:24]
    build = Path(paths.BUILD)
    rows = files(build)
    hashes = fingerprints(root,Tree(str(root)),rows)
    wanted = [f'0x{a:08x}' for a,r in rows.items() if not r['exact'] and not r['failed']]
    import published
    public = published.available(folder,base)
    labels = {a:public[a] for a,r in rows.items()
              if published.reusable(public.get(a),r,hashes[r['unit']][1])}
    reused = len(labels)
    pending = [a for a in wanted if lr.address(a) not in labels]
    if pending:
        labels.update({lr.address(x['address']):x for x in nearmiss.label_addresses(pending)})
    lr.check(set(labels)==set(map(lr.address,wanted)), 'incomplete diagnostic coverage')
    lr.check(base==revision() and rows==files(build) and
             hashes==fingerprints(root,Tree(str(root)),rows),'inputs changed during refresh')
    local = ingest_lane(folder,paths,state,stream)
    db = sqlite3.connect(folder/NAME)
    try:
        counts,groups = remember(db,stream,base,rows,hashes,labels)
    finally:
        db.close()
    with tempfile.NamedTemporaryFile('w',encoding='utf8',dir=folder,delete=False) as f:
        f.write(draft(base,counts,groups,headers))
    os.replace(f.name,folder/'Lane-summary.md')
    print(lr.encode(dict(observations=counts,records=local,advisory_only=True,
                         published_labels=reused,local_labels=len(pending))))


if __name__=='__main__':
    os.umask(0o077)
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('private',type=Path)
    observe(parser.parse_args().private)
