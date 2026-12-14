"""Read the checkout's published near misses. Advisory evidence only."""
import hashlib
import json
from pathlib import Path
import re
import sqlite3
import subprocess

from lane_records import address, check, encode, load, parse_tsv

SUMMARY = Path('analysis/results/nearmiss.tsv')
FIELDS = 'address name unit label score differing wrong_refs waits'.split()


def parse(raw):
    rows = {}
    for row in parse_tsv(raw,FIELDS):
        a = address(row.pop('address'))
        check(a not in rows,'duplicate published address')
        check(row['unit'] and row['label'] and len(row['label'])<=64,'invalid published row')
        row['score'] = float(row['score'])
        check(0 <= row['score'] <= 100,'invalid published score')
        for field in ('wrong_refs','differing'):
            check(row[field].isascii() and row[field].isdigit(),'invalid published count')
            row[field] = int(row[field])
        rows[a] = row
    return rows


def git(*args):
    return subprocess.check_output(['git',*args]).decode().strip()


def snapshot(base):
    path = SUMMARY.as_posix()
    if not git('ls-tree',base,'--',path):
        return None
    # Use the tracked blob, even in a checkout with automatic newline conversion.
    check(not SUMMARY.is_symlink() and SUMMARY.is_file(),'invalid published file')
    raw = subprocess.check_output(['git','show',base+':'+path])
    check(raw.replace(b'\r\n',b'\n')==load(SUMMARY).replace(b'\r\n',b'\n'),
          'published summary differs from checkout')
    commit = git('log','-1','--format=%H',base,'--',path)
    check(re.fullmatch('[a-f0-9]{40}',commit),'unknown publication')
    changed = set(git('diff','--name-only','--no-renames',commit,base).splitlines())
    if 'op/UNITS.tsv' in changed:
        # Renames and range changes affect the old and new units, not every lane.
        old = subprocess.check_output(['git','show',commit+':op/UNITS.tsv'])
        changed.update(unit_changes(old,load(Path('op/UNITS.tsv'))))
    if git('rev-parse','--is-shallow-repository')=='true':
        changed.add('history-incomplete')
    return commit,hashlib.sha256(raw).hexdigest(),changed,parse(raw)


def unit_changes(old, new):
    def mapping(raw):
        return {r['unit']:r for r in parse_tsv(raw)}
    left, right = mapping(old),mapping(new)
    return {'op/'+name for name in left.keys() | right.keys() if left.get(name)!=right.get(name)}


def review(db, a, row, changed):
    catalog = db.execute('SELECT score,exact FROM catalog WHERE address=?',(a,)).fetchone()
    reasons = []
    if not catalog or catalog[0] is None:
        reasons.append('no matched-set score')
    elif catalog[1] or abs(catalog[0]-row['score']) > .000501:
        reasons.append('matched-set change')
    if 'history-incomplete' in changed:
        reasons.append('shallow checkout')
    if any(f.startswith(('harness/','toolchain/')) for f in changed):
        reasons.append('tool change')
    files = {row['unit']}
    files.update(r[0] for r in db.execute('SELECT file FROM includes WHERE unit=?',(row['unit'],)))
    if any('op/'+f in changed for f in files):
        reasons.append('source or include change')
    if row['label']=='reference-only' and any(f.startswith('analysis/symbols/') for f in changed):
        reasons.append('symbol context changed')
    return reasons


def refresh(db, base):
    db.execute("""CREATE TABLE IF NOT EXISTS published_near(
        base TEXT, address INTEGER, payload TEXT, PRIMARY KEY(base,address))""")
    data = snapshot(base)
    if data is None:
        db.execute('DELETE FROM published_near WHERE base=?',(base,))
        return None
    commit,digest,changed,rows = data
    records = []
    for a,row in rows.items():
        payload = dict(row,base=base,publication=commit,sha256=digest,
                       review=review(db,a,row,changed))
        records.append((base,a,encode(payload)))
    db.execute('DELETE FROM published_near WHERE base=?',(base,))
    db.executemany('INSERT INTO published_near VALUES(?,?,?)',records)
    return digest


def read(db, base):
    if not db.execute("SELECT 1 FROM sqlite_master WHERE type='table' AND name='published_near'").fetchone():
        return {}
    return {a:json.loads(payload) for a,payload in db.execute(
        'SELECT address,payload FROM published_near WHERE base=?',(base,))}


def combine(local, published, addresses):
    for a in addresses:
        if a not in published:
            continue
        row = published[a]
        hints = local.setdefault(a,{})
        hints['published'] = row
        hints['local_disagreement'] = any(
            not b['stale'] and (b['failed'] or b['exact'] or b['score'] is None or
            abs(b['score']-row['score']) > .000501 or b['label']!=row['label'])
            for b in hints.get('builds',[]))
        hints['published_preferred'] = not row['review'] and not hints['local_disagreement']
    return local


def reusable(item, row, edited):
    return bool(item and not item['review'] and row['key'] and not row['failed']
                and not row['exact'] and edited<=row['stamp'] and item['unit']==row['unit']
                and abs(item['score']-row['score'])<=.000501
                and item['differing']==row.get('differing')
                and item['wrong_refs']==row.get('wrong_refs'))


def available(folder,base):
    path = folder/'intelligence.sqlite'
    if not path.is_file() or not SUMMARY.is_file() or SUMMARY.is_symlink():
        return {}
    if git('status','--porcelain','--untracked-files=all'):
        return {}
    db = sqlite3.connect(path.resolve().as_uri()+'?mode=ro',uri=True)
    try:
        rows = read(db,base)
    finally:
        db.close()
    digest = hashlib.sha256(load(SUMMARY).replace(b'\r\n',b'\n')).hexdigest()
    return {a:r for a,r in rows.items() if r['sha256']==digest}
