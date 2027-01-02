"""Private research queue layered on a v2 ledger. Identities are trusted local labels."""
import argparse
import json
import sqlite3
import time
from pathlib import Path

SCHEMA = """
CREATE TABLE IF NOT EXISTS studies(
 id INTEGER PRIMARY KEY, base TEXT NOT NULL, topic TEXT NOT NULL, question TEXT NOT NULL,
 state TEXT DEFAULT 'queued', worker TEXT, expires INTEGER, UNIQUE(base,topic));
CREATE TABLE IF NOT EXISTS journal(
 seq INTEGER PRIMARY KEY, study INTEGER REFERENCES studies, stamp INTEGER, actor TEXT,
 action TEXT, detail TEXT);
CREATE TABLE IF NOT EXISTS findings(
 id INTEGER PRIMARY KEY, study INTEGER REFERENCES studies, field TEXT, value TEXT,
 kind TEXT, ref TEXT, author TEXT, UNIQUE(study,field,value,kind,ref));
CREATE TABLE IF NOT EXISTS disputes(
 study INTEGER REFERENCES studies, a INTEGER REFERENCES findings,b INTEGER REFERENCES findings,
 chosen INTEGER, reason TEXT, reviewer TEXT, PRIMARY KEY(a,b));
CREATE TABLE IF NOT EXISTS archive_evidence(
 claim INTEGER,address INTEGER, disposition TEXT, artifact TEXT, digest TEXT,
 PRIMARY KEY(claim,address,artifact,digest));
CREATE VIEW IF NOT EXISTS confidence AS
 SELECT study,field,value,max(CASE kind WHEN 'probe' THEN 3 WHEN 'source' THEN 2
 WHEN 'record' THEN 1 ELSE 0 END) strength FROM findings GROUP BY study,field,value;
"""
GRADES = ('hypothesis','record','source','probe')


def require(ok, why):
    if not ok:
        raise ValueError(why)


def init(db):
    require(db.execute('pragma user_version').fetchone()[0] == 2, 'need v2')
    db.executescript('BEGIN IMMEDIATE;'+SCHEMA+'COMMIT;')


def act(db, base, topic, actor, action, now=None, **data):
    now = int(time.time()) if now is None else now
    require(all(x and x == x.strip() for x in (actor, topic, base)), 'missing or padded identity')
    actor = actor.casefold()
    def arg(key):
        s = data.get(key)
        require(isinstance(s,str) and s.strip(), 'missing '+key)
        return s.strip()
    q = db.execute
    with db:
        q('BEGIN IMMEDIATE')
        require(q("SELECT value FROM meta WHERE name='base'").fetchone() == (base,), 'stale base')
        if action == 'queue':
            q('INSERT OR IGNORE INTO studies(base,topic,question) VALUES(?,?,?)',
              (base,topic,arg('question')))
        row = q('SELECT id,state,worker,expires,question FROM studies WHERE base=? AND topic=?',
                (base,topic)).fetchone()
        require(row, 'unknown topic')
        i,state,owner,end,question = row
        if action == 'queue':
            require(question == arg('question'), 'different question')
            if q('SELECT 1 FROM journal WHERE study=?',(i,)).fetchone():
                return i
        elif action == 'take':
            require(state == 'queued' or (state == 'active' and end <= now), 'unavailable')
            ttl = int(data.get('seconds',3600))
            require(0 < ttl <= 86400, 'invalid lease')
            q("UPDATE studies SET state='active',worker=?,expires=? WHERE id=?",(actor,now+ttl,i))
        elif action in ('observe','submit','release'):
            require(state == 'active' and owner == actor and now < end, 'need active lease')
            if action == 'observe':
                field,value,kind,ref = map(arg,('field','value','kind','ref'))
                require(kind in GRADES, 'unknown evidence kind')
                new = q('INSERT INTO findings(study,field,value,kind,ref,author) VALUES(?,?,?,?,?,?)',
                        (i,field,value,kind,ref,actor)).lastrowid
                q("""INSERT INTO disputes(study,a,b) SELECT study,id,? FROM findings
                     WHERE study=? AND field=? AND value<>?""",(new,i,field,value))
            elif action == 'release':
                arg('reason')
                q("UPDATE studies SET state='queued',worker=NULL,expires=NULL WHERE id=?",(i,))
            else:
                arg('result')
                arg('next')
                require(q('SELECT 1 FROM confidence WHERE study=? AND strength>0',(i,)).fetchone(),
                        'need cited evidence')
                q("UPDATE studies SET state='review',expires=NULL WHERE id=?",(i,))
        elif action in ('accept','hold','resolve','return'):
            require(state == 'review' and actor != owner and not q(
                "SELECT 1 FROM journal WHERE study=? AND actor=? AND action='take'",(i,actor)
            ).fetchone(), 'independent review required')
            reason = arg('reason')
            if action == 'resolve':
                a,b,pick = (int(data[k]) for k in ('a','b','chosen'))
                require(pick in (a,b) and q("""UPDATE disputes SET chosen=?,reason=?,reviewer=?
                    WHERE study=? AND a=? AND b=? AND chosen IS NULL""",
                    (pick,reason,actor,i,a,b)).rowcount, 'invalid conflict')
            elif action == 'return':
                q("UPDATE studies SET state='queued',worker=NULL WHERE id=?",(i,))
            else:
                arg('next')
                if action == 'accept':
                    require(not q('SELECT 1 FROM disputes WHERE study=? AND chosen IS NULL',(i,)).fetchone(),
                            'open dispute')
                    for field, in q('SELECT DISTINCT field FROM findings WHERE study=?',(i,)):
                        winners = q("""SELECT DISTINCT f.value FROM findings f WHERE study=? AND field=?
                            AND kind IN ('source','probe') AND NOT EXISTS(
                            SELECT 1 FROM disputes d JOIN findings x ON x.id IN (d.a,d.b)
                            WHERE d.study=f.study AND x.field=f.field AND x.value=f.value
                            AND x.id<>d.chosen)""",
                            (i,field)).fetchall()
                        require(len(winners)==1, 'need consistent direct evidence per field')
                q('UPDATE studies SET state=? WHERE id=?',('accepted' if action=='accept' else 'held',i))
        elif action == 'reopen':
            require(state in ('accepted','held'), 'not closed')
            arg('reason')
            q("UPDATE studies SET state='queued',worker=NULL WHERE id=?",(i,))
        else:
            raise ValueError('unknown action')
        q('INSERT INTO journal(study,stamp,actor,action,detail) VALUES(?,?,?,?,?)',
          (i,now,actor,action,json.dumps(data,sort_keys=True)))
        return i


def status(db):
    db.row_factory = sqlite3.Row
    try:
        return {name:[dict(row) for row in db.execute(sql)] for name,sql in {
            'queue':"""SELECT *,base<>(SELECT value FROM meta WHERE name='base') stale
                       FROM studies ORDER BY id""",
            'confidence':'SELECT * FROM confidence',
            'evidence':'SELECT * FROM findings',
            'conflicts':'SELECT * FROM disputes',
            'archive':'SELECT * FROM archive_evidence ORDER BY claim,address,artifact',
            'history':'SELECT * FROM journal ORDER BY seq'}.items()}
    finally:
        db.row_factory = None


if __name__ == '__main__':
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('db',type=Path)
    p.add_argument('action')
    p.add_argument('request',nargs='?',type=Path)
    args = p.parse_args()
    conn = sqlite3.connect(args.db.resolve().as_uri()+'?mode=rw',uri=True)
    conn.execute('PRAGMA foreign_keys=ON')
    if args.action == 'init':
        init(conn)
    elif args.action == 'status':
        conn.execute('BEGIN')
        print(json.dumps(status(conn),indent=2))
    else:
        req = json.loads(args.request.read_bytes())
        require('now' not in req,'clock override')
        print(act(conn,action=args.action,**req))
