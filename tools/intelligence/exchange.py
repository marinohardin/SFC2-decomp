"""Offline, opt-in exchange of reviewed research metadata. No Git writes or network."""
import argparse
import hashlib
import json
import os
from pathlib import Path
import re
import sqlite3
import subprocess

VERSION = 'sfc2.starfleetop.evidence/1'
KEYS = {'schema','base','topic','field','value','kind','ref','author','replaces','reason'}
ID = re.compile('[0-9a-f]{64}')
SLUG = re.compile('[a-z0-9][a-z0-9._/-]{0,119}')
PRIVATE = re.compile(r'(?i)(?:[a-z]:[\\/]|\\|/(?:users|home|mnt|tmp)/|(?:https?|file)://|'
                     r'@|github[_]pat_|gh[pousr]_|bearer\s|private key|password|secret|token\s*[=:])')
LIMIT = 8192
SCHEMA = """
CREATE TABLE IF NOT EXISTS exchange_records(
 id TEXT PRIMARY KEY, base TEXT, topic TEXT, field TEXT, value TEXT, body TEXT NOT NULL);
CREATE TABLE IF NOT EXISTS exchange_parents(
 child TEXT REFERENCES exchange_records, parent TEXT REFERENCES exchange_records,
 PRIMARY KEY(child,parent));
CREATE TABLE IF NOT EXISTS exchange_state(singleton INTEGER PRIMARY KEY CHECK(singleton=1),tip TEXT);
CREATE VIEW IF NOT EXISTS exchange_heads AS
 SELECT r.*,r.base<>(SELECT value FROM meta WHERE name='base') stale
 FROM exchange_records r WHERE NOT EXISTS
 (SELECT 1 FROM exchange_parents p WHERE p.parent=r.id);
CREATE VIEW IF NOT EXISTS exchange_conflicts AS
 SELECT base,topic,field,stale,count(*) heads FROM exchange_heads
 GROUP BY base,topic,field,stale HAVING count(DISTINCT value)>1;
"""


def check(ok, message):
    if not ok:
        raise ValueError(message)


def unique(items):
    result = dict(items)
    check(len(result)==len(items), 'duplicate JSON key')
    return result


def parse(raw):
    check(len(raw)<=LIMIT,'record too large')
    return json.loads(raw.decode('utf8'),object_pairs_hook=unique)


def encode(r):
    check(type(r) is dict and set(r)==KEYS and r['schema']==VERSION,'unknown schema or fields')
    for k in KEYS-{'replaces'}:
        v = r[k]
        check(type(v) is str and v.isprintable() and v==v.strip() and len(v)<=512
              and (v or k=='reason') and not PRIVATE.search(v),'unsafe or missing '+k)
    check(re.fullmatch('[0-9a-f]{40}',r['base']),'invalid base')
    for k in ('topic','field','author'):
        check(SLUG.fullmatch(r[k]) and '..' not in r[k] and '//' not in r[k], 'invalid '+k)
    check(r['kind'] in ('source','record','probe','hypothesis'),'invalid grade')
    parents = r['replaces']
    check(type(parents) is list and len(parents)<=64 and
          all(type(p) is str and ID.fullmatch(p) for p in parents)
          and parents==sorted(set(parents)), 'invalid parents')
    check(bool(parents)==bool(r['reason']),'correction requires a reason')
    raw=(json.dumps(r,sort_keys=True,separators=(',',':'),ensure_ascii=False)+'\n').encode()
    check(len(raw)<=LIMIT,'record too large')
    return hashlib.sha256(raw).hexdigest(), raw


def init(db):
    check(db.execute('PRAGMA application_id').fetchone()[0]==1397113650 and
          db.execute('PRAGMA user_version').fetchone()[0]==2,'expected v2 ledger')
    check(db.execute("SELECT value FROM meta WHERE name='base'").fetchone(), 'missing base')
    db.executescript('BEGIN IMMEDIATE;'+SCHEMA+'COMMIT;')


def draft(db, finding, author, topic, field, ref):
    row=db.execute("""SELECT s.base,f.value,f.kind FROM findings f
                      JOIN studies s ON s.id=f.study WHERE f.id=? AND s.state='accepted'
                      AND s.base=(SELECT value FROM meta WHERE name='base')
                      AND NOT EXISTS (SELECT 1 FROM disputes d WHERE f.id IN (d.a,d.b)
                      AND (d.chosen IS NULL OR d.chosen<>f.id))""",(finding,)).fetchone()
    check(row,'need a current accepted finding with no adverse decision')
    return dict(schema=VERSION,base=row[0],value=row[1],kind=row[2],author=author,
                topic=topic,field=field,ref=ref,replaces=[],reason='')


def git(root,*args):
    env={k:v for k,v in os.environ.items() if not k.upper().startswith('GIT_')}
    env.update(GIT_NO_LAZY_FETCH='1',GIT_ALLOW_PROTOCOL='',GIT_TERMINAL_PROMPT='0')
    return subprocess.check_output(['git','--no-replace-objects','-C',str(root),*args],env=env)


def store_path(root):
    check(root.is_dir() and not git(root,'rev-parse','--show-prefix').rstrip(b'\r\n')
          and git(root,'rev-parse','--is-inside-work-tree').strip()==b'true',
          'choose the root of a trusted local Git checkout')
    return root.resolve()


def export(root, record, approval):
    key,raw=encode(record)
    check(key==approval,'review digest mismatch')
    folder=store_path(root)/'sfc2-records-v1'
    folder.mkdir(exist_ok=True)
    check(folder.resolve()==folder and not folder.is_symlink(),'unsafe exchange directory')
    path=folder/(key+'.json')
    with path.open('xb') as out:
        out.write(raw)
    return key


def scope(r):
    return (r['base'],r['topic'],r['field'])


def ingest(db, tip, records):
    with db:
        db.execute('BEGIN IMMEDIATE')
        existing={k:body for k,body in db.execute('SELECT id,body FROM exchange_records')}
        check(existing.keys()<=records.keys(),'record deletion or incomplete store')
        added={}
        for key,raw in records.items():
            if key in existing:
                check(raw==existing[key].encode(),'changed record')
                continue
            r=parse(raw)
            check(encode(r)==(key,raw),'digest or canonical format mismatch')
            db.execute('INSERT INTO exchange_records VALUES(?,?,?,?,?,?)',
                       (key,*scope(r),r['value'],raw.decode()))
            added[key]=r
        for key,r in added.items():
            for parent in r['replaces']:
                row=db.execute('SELECT base,topic,field FROM exchange_records WHERE id=?',
                               (parent,)).fetchone()
                check(row==scope(r),'missing or unrelated parent')
                db.execute('INSERT INTO exchange_parents VALUES(?,?)',(key,parent))
        db.execute('INSERT OR REPLACE INTO exchange_state VALUES(1,?)',(tip,))
    return len(added)


def sync(db, root):
    root=store_path(root)
    tip=git(root,'rev-parse','--verify','HEAD^{commit}').decode().strip()
    if db.execute('SELECT tip FROM exchange_state').fetchone()==(tip,):
        return 0
    entries=git(root,'ls-tree','-rz','-l',tip,'--','sfc2-records-v1').split(b'\0')
    rows={}
    hashfn=hashlib.sha256 if len(tip)==64 else hashlib.sha1
    cache={hashfn(b'blob '+str(len(raw)).encode()+b'\0'+raw).hexdigest():raw
           for raw, in db.execute('SELECT CAST(body AS BLOB) FROM exchange_records')}
    for entry in filter(None,entries):
        meta,path=entry.split(b'\t',1)
        mode,kind,oid,size=meta.decode().split()
        match=re.fullmatch(rb'sfc2-records-v1/([a-f0-9]{64})\.json',path)
        check(match and mode=='100644' and kind=='blob' and int(size)<=LIMIT,'invalid store entry')
        raw=cache.get(oid)
        if raw is None:
            raw=git(root,'cat-file','blob',oid)
        rows[match[1].decode()]=raw
    return ingest(db,tip,rows)


def report(db):
    return dict(tip=next((t for t, in db.execute('SELECT tip FROM exchange_state')),None),
                total=db.execute('SELECT count(*) FROM exchange_records').fetchone()[0],
                conflicts=[dict(zip(('base','topic','field','stale','heads'),row))
                           for row in db.execute('SELECT * FROM exchange_conflicts ORDER BY 1,2,3')],
                heads=[dict(id=k,stale=bool(s),record=json.loads(body)) for k,s,body in
                       db.execute('SELECT id,stale,body FROM exchange_heads ORDER BY id')])


def main():
    p=argparse.ArgumentParser(description=__doc__)
    sub=p.add_subparsers(dest='action',required=True)
    for name in ('init','status','sync','draft','review','export'):
        cmd=sub.add_parser(name)
        if name in ('review','export'):
            cmd.add_argument('file',type=Path)
        else:
            cmd.add_argument('db',type=Path)
        if name in ('sync','export'):
            cmd.add_argument('store',type=Path)
        if name=='export':
            cmd.add_argument('digest')
        if name=='draft':
            cmd.add_argument('finding',type=int)
            for key in ('author','topic','field','ref'):
                cmd.add_argument(key)
    a=p.parse_args()
    if a.action in ('review','export'):
        with a.file.open('rb') as f:
            r=parse(f.read(LIMIT+1))
        if a.action=='review':
            print(encode(r)[0])
            print(json.dumps(r,indent=2))
        else:
            print(export(a.store,r,a.digest))
        return
    db=sqlite3.connect(a.db.resolve().as_uri()+'?mode=rw',uri=True)
    db.execute('PRAGMA foreign_keys=ON')
    if a.action=='init':
        init(db)
    elif a.action=='sync':
        print(json.dumps({'added':sync(db,a.store)}))
    elif a.action=='draft':
        r=draft(db,a.finding,a.author,a.topic,a.field,a.ref)
        encode(r)
        print(json.dumps(r,indent=2))
    else:
        db.execute('BEGIN')
        print(json.dumps(report(db),indent=2))


if __name__=='__main__':
    main()
