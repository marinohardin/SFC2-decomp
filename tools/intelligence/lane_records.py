"""Private companion to the intelligence database. No network or harness writes."""
import argparse
from collections import Counter
import csv
from hashlib import sha256
import io
import json
import math
import os
from pathlib import Path
import re
import sqlite3

FIELDS = ('time address name model outcome score_before score_after input_tokens output_tokens '
          'cache_read_tokens cache_write_tokens cost_usd turns seconds').split()
COUNTERS = FIELDS[7:11] + ['turns']
ARTIFACTS = ('prompt.md', 'claude.json', 'before.json', 'after.json', 'nearmiss.tsv')
ID = r'[A-Za-z0-9][A-Za-z0-9_.-]{0,95}'
SCHEMA = """
CREATE TABLE IF NOT EXISTS runs(
 run TEXT PRIMARY KEY, base TEXT, lane TEXT, actor TEXT, claim INTEGER, scope TEXT);
CREATE TABLE IF NOT EXISTS records(
 run TEXT, kind TEXT, identity TEXT, address INTEGER, digest TEXT, payload TEXT,
 PRIMARY KEY(run,kind,identity,digest));
CREATE INDEX IF NOT EXISTS by_function ON records(address,kind);
CREATE VIEW IF NOT EXISTS conflicts AS
 SELECT run,kind,identity,count(*) versions FROM records
 WHERE kind IN ('attempt','shared','artifact','manual','history')
 GROUP BY run,kind,identity HAVING count(*)>1;
CREATE VIEW IF NOT EXISTS attempts AS
 SELECT r.run,r.kind,r.identity,r.address,r.digest,r.payload FROM records r
 WHERE kind IN ('attempt','manual','history') AND NOT EXISTS
 (SELECT 1 FROM conflicts c WHERE (c.run,c.kind,c.identity)=(r.run,r.kind,r.identity));
"""


def check(condition, message):
    if not condition:
        raise ValueError(message)


def address(value):
    check(isinstance(value, str) and re.fullmatch('0x[0-9a-fA-F]{8}', value), 'invalid address')
    return int(value, 16)


def encode(value):
    return json.dumps(value, sort_keys=True, allow_nan=False, separators=(',', ':'))


def load(path):
    path = Path(path).absolute()
    check(path.resolve() == path and path.is_file() and path.stat().st_nlink == 1,
          'expected regular input without links')
    stamp = path.stat()
    raw = path.read_bytes()
    end = path.stat()
    check((stamp.st_ino, stamp.st_mtime_ns, stamp.st_size) ==
          (end.st_ino, end.st_mtime_ns, len(raw)), 'file changed during capture')
    return raw


def parse_tsv(raw, fields=None):
    lines = csv.DictReader(io.StringIO(raw.decode('utf-8-sig')), delimiter='\t', strict=True)
    check(lines.fieldnames and len(set(lines.fieldnames)) == len(lines.fieldnames)
          and (not fields or lines.fieldnames == fields), 'unexpected TSV layout')
    for row in lines:
        check(None not in row and None not in row.values(), 'truncated or extra TSV field')
        yield row


def normalize(row):
    check(set(row) <= set(FIELDS + ['reason', 'exact', 'receipt', 'integration', 'action',
                                    'compiler_attempts', 'artifacts']), 'unknown attempt field')
    address(row['address'])
    data = dict.fromkeys(FIELDS)
    data.update(row)
    for field, value in data.items():
        if value in (None, ''):
            data[field] = None
        elif field in COUNTERS + ['compiler_attempts']:
            check(type(value) in (str, int) and str(value).isdigit(), 'invalid count')
            data[field] = int(value)
        elif field in ('score_after', 'score_before', 'seconds', 'cost_usd'):
            check(type(value) in (str, int, float), 'invalid number')
            number = float(value)
            check(math.isfinite(number) and number >= 0 and
                  (not field.startswith('score') or number <= 100), 'number out of range')
            data[field] = number
        elif field == 'exact':
            check(type(value) is bool, 'invalid exact flag')
        elif field == 'artifacts':
            check(isinstance(value, dict) and all(k in ('prompt','output','before','after')
                  and re.fullmatch('[a-f0-9]{64}', v) for k,v in value.items()), 'invalid hashes')
        else:
            check(isinstance(value, str), 'expected text')
    check(data['outcome'], 'missing outcome')
    if data.get('exact'):
        check(data['score_after'] == 100, 'exact requires a score of 100')
    return data


def validate(scope):
    check(set(scope) == {'run','base','actor','lane','claim','mode'}, 'unexpected scope')
    for k in ('run','actor','lane'):
        check(re.fullmatch(ID, scope[k]), 'invalid identifier')
    check(re.fullmatch('[0-9a-f]{40}', scope['base']), 'require full revision')
    check(type(scope['claim']) is int and scope['claim'] >= 0, 'invalid claim')
    if scope['mode']=='shared':
        check(scope['claim']==0 and scope['lane']=='shared' and scope['actor']=='unknown',
              'shared events cannot be attributed')
    check(scope['mode'] in ('native','shared','manual','history'), 'unknown mode')


def manual(record):
    row = dict(record)
    key = row.pop('id')
    check(re.fullmatch(ID, key), 'invalid attempt id')
    files = row.pop('files', {})
    check(set(files) <= {'prompt','output','before','after'} and 'artifacts' not in row,
          'invalid attachments')
    hashes = {}
    exits = {}
    for kind, path in files.items():
        raw = load(path)
        hashes[kind] = sha256(raw).hexdigest()
        if kind in ('before','after'):
            doc = json.loads(raw)
            results = [r for r in doc['results'] if address(r['address']) == address(row['address'])]
            check(len(results) <= 1, 'duplicate result')
            if results and not results[0].get('error'):
                fields = {'score_'+kind: results[0]['score']}
                if kind == 'after':
                    fields['exact'] = results[0]['exact']
                for field, value in fields.items():
                    check(row.get(field, value) == value, 'contradictory build result')
                    row[field] = value
            else:
                check(row.get('score_'+kind) is None, 'missing result for reported score')
            # A build exit is independent of the target's score.
            check(type(doc.get('exit')) is int, 'missing harness exit')
            exits[kind+'_exit'] = doc['exit']
    data = normalize(row)
    data.update(exits)
    data['artifacts'] = hashes
    return 'manual', key, data


def historical(rows):
    seen = set()
    for row in rows:
        if re.fullmatch('[0-9a-fA-F]{8}',row['address']):
            row = dict(row,address='0x'+row['address'])
        a = address(row['address'])
        check(a not in seen, 'duplicate historical address')
        seen.add(a)
        attempts = row.get('attempts')
        known = attempts is not None or 'trial_count' in row
        if attempts is None:
            attempts = []
        count = attempts if type(attempts) is int else row.get('trial_count',len(attempts))
        if type(attempts) is int:
            attempts = []
        check(isinstance(attempts,list) and type(count) is int and count >= len(attempts),
              'inconsistent historical count')
        yield 'disposition', str(a), dict(address=row['address'], outcome=row['status'],
                                          reason=row.get('reason'), trials=count if known else None,
                                          unobserved=count-len(attempts) if known else None, unit=row.get('unit'),
                                          best_score=row.get('best_score'), model=row.get('model'))
        for i, item in enumerate(attempts):
            values = {k:item[k] for k in FIELDS if k in item}
            values.update(address=row['address'], time=item.get('utc',values.get('time')),
                          outcome=item.get('outcome') or 'unknown',
                          score_after=item.get('score',values.get('score_after')),
                          exact=item.get('exact'), receipt=item.get('receipt') or item.get('tag'),
                          reason=item.get('reason'), cost_usd=item.get('cost',values.get('cost_usd')))
            data = normalize(values)
            data.update(acceptance_exit=item.get('acceptance'), withdrawn=item.get('withdrawn'))
            yield 'history', f'{a}/{i}', data


def native(state, lane, lists=None, overrides=None):
    state = Path(state).absolute()
    check(state.resolve() == state and state.is_dir(), 'invalid state folder')
    lists = Path(lists or state/'lists') / lane
    sources = {'attempt':state/'attempts.tsv', 'near':state/'nearmiss.tsv',
               'header':state/'header_requests.txt', 'standin':state/'standins.tsv',
               'queue':state/'queue.json', 'selection':state/'selection.json',
               'difficult':lists/'difficult_functions.tsv', 'revisit':lists/'revisit_functions.tsv',
               'labels':lists/'nearmiss_labels.tsv'}
    if overrides:
        sources.update(overrides)
    manifest = {}
    for kind, path in sources.items():
        if path is None:
            continue
        check(not path.is_symlink(), 'linked state file')
        if not path.exists():
            continue
        raw = load(path)
        manifest[kind] = sha256(raw).hexdigest()
        if kind in ('queue','selection'):
            obj = json.loads(raw)
            entries = obj['entries']
            check(isinstance(entries, list), 'invalid queue')
            yield kind+'-metadata', kind, {k:v for k,v in obj.items() if k!='entries'}
            for item in entries:
                if isinstance(item,str):
                    item = {'address':item}
                yield kind, str(address(item['address'])), item
        elif kind in ('header','standin'):
            for line in raw.decode().splitlines():
                if line.strip():
                    yield kind, sha256(line.encode()).hexdigest(), {'text':line}
        else:
            for i, row in enumerate(parse_tsv(raw, FIELDS if kind=='attempt' else None)):
                if kind == 'attempt':
                    yield kind, str(i), normalize(row)
                else:
                    yield kind, str(address(row['address'])), row
    folder = state/'attempts'
    check(not folder.is_symlink(), 'linked artifacts')
    if folder.is_dir():
        for path in sorted(folder.iterdir()):
            match = re.fullmatch(r'(0x[\da-fA-F]{8})-\d{8}T\d{6}\.(.+)', path.name)
            if match and match[2] in ARTIFACTS:
                raw = load(path)
                yield 'artifact', path.name, dict(address=match[1], sha256=sha256(raw).hexdigest(),
                                                  size=len(raw), role=match[2])
    check(overrides or manifest or folder.is_dir(), 'no recognized lane state')
    yield 'inventory', 'sources', {'files':manifest, 'absent':sorted(set(sources)-set(manifest))}


def ingest(db, scope, records):
    validate(scope)
    check(db.execute('PRAGMA application_id').fetchone()[0] in (0,1397113651), 'foreign database')
    if not db.execute('PRAGMA application_id').fetchone()[0]:
        check(not db.execute('SELECT 1 FROM sqlite_master').fetchone(), 'expected empty database')
        db.execute('PRAGMA application_id=1397113651')
    db.executescript(SCHEMA)
    run = scope['run']
    counts = Counter()
    with db:
        db.execute('BEGIN IMMEDIATE')
        db.execute('INSERT OR IGNORE INTO runs VALUES (?,?,?,?,?,?)',
                   (run,scope['base'],scope['lane'],scope['actor'],scope['claim'],encode(scope)))
        check(db.execute('SELECT scope FROM runs WHERE run=?',(run,)).fetchone()[0]==encode(scope),
              'run identity reused with different scope')
        for kind, identity, row in records:
            value = encode(row)
            a = address(row['address']) if 'address' in row else None
            digest = sha256(value.encode()).hexdigest()
            inserted = db.execute('INSERT OR IGNORE INTO records VALUES (?,?,?,?,?,?)',
                                  (run,kind,identity,a,digest,value)).rowcount
            counts[kind] += inserted
        check(counts, 'no records supplied')
        conflicts = db.execute('SELECT count(*) FROM conflicts WHERE run=?',(run,)).fetchone()[0]
    return dict(added=dict(counts), conflicts=conflicts)


def lookup_file(path, base, target):
    db = sqlite3.connect(Path(path).resolve().as_uri()+'?mode=ro', uri=True)
    try:
        check(db.execute('PRAGMA application_id').fetchone()[0]==1397113651, 'wrong database')
        return lookup(db, base, target)
    finally:
        db.close()


def lookup(db, base, target):
    # Restrict to the requested revision. No inference from queues or exactness.
    rows = db.execute("""SELECT run,kind,identity,digest,payload,actor,lane,claim,versions
                         FROM records JOIN runs USING(run) LEFT JOIN conflicts USING(run,kind,identity)
                         WHERE base=? AND address=? ORDER BY run,kind,identity,digest""",
                      (base,address(target)))
    return [dict(run=r,kind=k,id=i,sha256=d,data=json.loads(p),actor=actor,lane=lane,
                 claim=claim,conflict=bool(v)) for r,k,i,d,p,actor,lane,claim,v in rows]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('database', type=Path)
    sub = parser.add_subparsers(dest='action', required=True)
    for name in ('native','shared','manual','history'):
        cmd = sub.add_parser(name)
        cmd.add_argument('scope',type=Path)
        cmd.add_argument('source',type=Path)
        if name == 'native':
            cmd.add_argument('--lists',type=Path)
    cmd = sub.add_parser('lookup')
    cmd.add_argument('base')
    cmd.add_argument('address')
    args = parser.parse_args()
    path = args.database.absolute()
    check(path == path.resolve() and not path.is_symlink() and
          (not path.exists() or path.stat().st_nlink == 1), 'unsafe database path')
    for folder in path.parents:
        check(not (folder/'.git').exists(), 'keep private records outside checkouts')
    if args.action == 'lookup':
        print(encode(lookup_file(path,args.base,args.address)))
        return
    scope = json.loads(load(args.scope))
    validate(scope)
    check(args.action == scope['mode'], 'wrong mode')
    if args.action == 'native':
        records = native(args.source, scope['lane'], args.lists)
    elif args.action == 'shared':
        records = (('shared',str(i),normalize(row))
                   for i,row in enumerate(parse_tsv(load(args.source),FIELDS)))
    else:
        items = json.loads(load(args.source))
        records = historical(items) if args.action=='history' else map(manual,items)
    db = sqlite3.connect(path)
    try:
        report = ingest(db,scope,records)
        print(encode(report))
        if report['conflicts']:
            raise SystemExit(2)
    finally:
        db.close()


if __name__=='__main__':
    os.umask(0o077)
    main()
