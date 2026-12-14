"""SFC2 offline intelligence ledger. Run from a trusted checkout, never a PR sandbox."""
import argparse
import bisect
import csv
from datetime import datetime, timezone
import hashlib
import json
from pathlib import Path
import re
import sqlite3
import subprocess
import sys

from calls import RETAIL, digest
import evidence

SCHEMA = Path(__file__).with_name('schema.sql')
CAT = Path('ghidra/exports/functions.csv')


def check(ok, why):
    if not ok:
        raise ValueError(why)


def read(path):
    return json.loads(path.read_bytes())


def rows(path, sep='\t'):
    with open(path, encoding='utf-8-sig', newline='') as stream:
        yield from csv.DictReader(stream, delimiter=sep)


def addr(a):
    return int(a,16)


def git(*args):
    return subprocess.check_output(['git',*args], text=True).strip()


def insert(db, name, records):
    width = len(db.execute('PRAGMA table_info('+name+')').fetchall())
    db.executemany('INSERT INTO '+name+' VALUES ('+','.join('?'*width)+')', records)


def clear(db, names):
    for name in names.split():
        db.execute('DELETE FROM '+name)


def source(db, old, base):
    import lane_plan
    import manifest
    db.execute('CREATE TEMP TABLE prior AS SELECT address,score,exact FROM catalog')
    clear(db,'catalog units symbols types members rtti slots includes sdk')
    units = list(rows('op/UNITS.tsv'))
    holds = Path('analysis/results/object_marker_holds.tsv').read_text(encoding='utf-8')
    limits = [(u['unit'],addr(u['first']),addr(u['last']),u['evidence'],u['unit'] in holds)
              for u in units]
    starts = [r[1] for r in limits]
    check(all(a[2]<b[1] for a,b in zip(limits,limits[1:])), 'unit overlap or unsorted map')
    insert(db,'units',limits)
    syms = list(rows('analysis/symbols/STARFLEETOP.tsv'))
    insert(db,'symbols',((addr(x['address']),x['kind'],x['name'],x['class'],x['symbol'],
                          x['symbol_evidence'] or x['evidence']) for x in syms))
    symbols = {addr(x['address']):x for x in syms if x['kind']!='folded'}
    matched = {addr(k):v for k,v in read(Path('analysis/results/matched_set.json'))['functions'].items()}
    sources = {addr(r['address']):r['source'] for r in rows('op/manifest.tsv')}
    errors = {addr(x['address']) for x in rows('analysis/results/boundary_errors.tsv')}

    def entries():
        for r in rows(CAT,','):
            a = addr(r['address'])
            pos = bisect.bisect_right(starts,a)-1
            unit, rule = None,'no unit'
            if pos>=0 and limits[pos][2]>=a:
                unit,_,_,rule,held = limits[pos]
                if held:
                    rule = 'marker hold'
            s,m = symbols.get(a,{}),matched.get(a,{})
            yield (a,int(r['size'] or 0),r['kind'],int(r['is_library']),unit,r['name'],
                   r['demangled'],r['name_source'],s.get('class'),s.get('symbol'),
                   s.get('symbol_evidence') or s.get('evidence'),sources.get(a),
                   bool(m.get('exact')),m.get('score'),a in errors,rule)
    insert(db,'catalog',entries())
    if old:
        db.execute("""INSERT INTO changes SELECT ?,?,c.address,p.score,c.score,p.exact,c.exact
          FROM catalog c LEFT JOIN prior p USING(address)
          WHERE p.address IS NULL OR p.score IS NOT c.score OR p.exact!=c.exact
          UNION ALL SELECT ?,?,p.address,p.score,NULL,p.exact,NULL FROM prior p
          WHERE NOT EXISTS(SELECT 1 FROM catalog c WHERE c.address=p.address)""",(old,base,old,base))
    db.execute('DROP TABLE prior')
    tree = lane_plan.Tree(str(Path.cwd()))
    _,types = manifest.scan(str(Path.cwd()/'op'))
    insert(db,'types',((k,k.split('::')[-1],v['file'],json.dumps(v['bases'])) for k,v in types.items()))
    insert(db,'members',((k,m['name'],m['line'],json.dumps(m)) for k,v in types.items()
                         for m in v['members']))
    insert(db,'includes',((u,h) for u in tree.sources() for h in tree.closure(u)))
    insert(db,'rtti',((r['class'],r['parents'],r['size'],r['size_source'])
                      for r in rows('ghidra/exports/classes.csv',',')))
    insert(db,'slots',((addr(r['function_address']),r['class'],r['slot'],r['vtable_address'])
                       for r in rows('ghidra/exports/vtables.csv',',') if r['function_address']))
    lib = 'analysis/results/StarFleetOP_2552_sdklib_'
    insert(db,'sdk',((None if r['address']=='-' else addr(r['address']),r['mangled_name'],
                      r['tier'],None if r['score'] in ('','-') else float(r['score']))
                     for r in rows(lib+'fuzzy.tsv')))
    with open(lib+'matches.tsv',encoding='utf-8') as fp:
        insert(db,'sdk',((addr(r[0]),r[2],'matches',None) for r in csv.reader(fp,delimiter='\t') if r))
    return dict(scores_off_catalog=len(set(matched)-{r[0] for r in db.execute('SELECT address FROM catalog')}))


def graph(db, path):
    data = read(path)
    check(data['retail']==RETAIL and data['catalog']==digest(CAT),'call index identity mismatch')
    known = dict(db.execute('SELECT address,size FROM catalog'))
    check(set(data['calls'])==set(map(str,known)), 'incomplete call index')
    clear(db,'calls')
    def edges():
        for key, pairs in data['calls'].items():
            a = int(key)
            for site,target in pairs:
                check(a<=site<a+known[a] and (target is None or type(target) is int),'bad call site')
                yield a,site,target
    insert(db,'calls',edges())
    clear(db,'references_v2')
    def refs():
        for caller,site,kind,value in data['references']:
            check(caller<=site<caller+known[caller] and kind in
                  ('operand','pointer','dispatch displacement'),'invalid reference')
            yield caller,site,kind,value
    insert(db,'references_v2',refs())
    return data['decoder']


def reservations(db, path):
    import contrib_guard
    data = read(path)
    check(isinstance(data,list) and data,'empty issue snapshot')
    clear(db,'issues ranges')
    for x in data:
        labels = set(x['labels'])
        kind = 'pr' if x['pr'] else ('reserved' if 'reserved' in labels else
                                    ('claim' if 'claim' in labels else 'issue'))
        insert(db,'issues',[(x['number'],x['title'],x['state'],x['author'],x['updated_at'],
                             x['merged_at'],kind)])
        if kind in ('claim','reserved'):
            spans = contrib_guard.parse_ranges(x['body'] or '')
            check(spans or x['state']!='open','open claim without ranges')
            insert(db,'ranges',((x['number'],a,b) for a,b in spans))



def history(db, path):
    data = read(path)
    for event in data.get('facts',[]):
        key = (event['id'],event['cycle'])
        fields = ('base','symbol','status','finding','source','trigger','next')
        fact = key + tuple(event[k] for k in fields)
        addresses = {addr(a) for a in event['addresses']}
        targets = {addr(a) for a in event.get('targets',[])}
        check(addresses and event['status'] in ('investigate','waiting','resolved'),
              'invalid research snapshot')
        prior = db.execute('SELECT * FROM facts WHERE id=? AND cycle=?',key).fetchone()
        if prior:
            saved = {x[0] for x in db.execute('SELECT address FROM links WHERE id=? AND cycle=?',key)}
            prior_targets = {x[0] for x in db.execute('SELECT target FROM dependencies WHERE id=? AND cycle=?',key)}
            check(tuple(prior)==fact and addresses==saved and prior_targets==targets,
                  'cannot overwrite historical fact')
        else:
            insert(db,'facts',[fact])
            insert(db,'links',(key+(a,) for a in addresses))
            insert(db,'dependencies',(key+(a,) for a in targets))
    for claim in data.get('claims',[]):
        n = claim['number']
        seen = set()
        for r in claim['rows']:
            a = addr(r['address'])
            check(a not in seen,'duplicate history address')
            seen.add(a)
            attempts = r.get('attempts',[])
            total = r.get('trial_count',len(attempts))
            check(type(total) is int and total>=len(attempts),'invalid attempt count')
            previous = db.execute('SELECT trials FROM outcomes WHERE claim=? AND address=?',(n,a)).fetchone()
            check(not previous or previous[0]<=total,'cannot lose trials')
            saved = db.execute('SELECT * FROM attempts WHERE claim=? AND address=? ORDER BY seq',
                               (n,a)).fetchall()
            incoming = [(n,a,i,t.get('score'),t.get('exact'),t.get('model'),t.get('cost'),
                         t.get('receipt') or t.get('tag')) for i,t in enumerate(attempts,1)]
            check([tuple(row) for row in saved]==incoming[:len(saved)],'attempt history changed')
            insert(db,'attempts',incoming[len(saved):])
            db.execute('INSERT OR REPLACE INTO outcomes VALUES(?,?,?,?)',(n,a,r['status'],total))
        if 'metrics' in claim:
            db.execute('INSERT OR REPLACE INTO performance VALUES(?,?)',(n,json.dumps(claim['metrics'])))


def migrate(db):
    version = db.execute('PRAGMA user_version').fetchone()[0]
    check(version in (0,2),'unsupported schema version')
    views = ['recommendations','risk_rollup','risk_edges','direct_risks','research_queue',
             'exposure','pending','reservations','latest']
    drops = ''.join('DROP VIEW IF EXISTS '+name+';' for name in views)
    db.executescript('BEGIN IMMEDIATE;'+drops+SCHEMA.read_text()+';PRAGMA user_version=2;')
    return version


def refresh(db, args):
    base = git('rev-parse','HEAD')
    check(not git('status','--porcelain','--untracked-files=all'),'use clean research checkout')
    check(Path('op/UNITS.tsv').is_file() and CAT.is_file(),'run from SFC2 repository root')
    check(db.execute('PRAGMA application_id').fetchone()[0] in (0, 1397113650),'wrong database')
    if db.execute('PRAGMA application_id').fetchone()[0]==0:
        check(not db.execute('SELECT 1 FROM sqlite_master').fetchone(),'not a ledger')
        db.execute('PRAGMA application_id=1397113650')
    version = migrate(db)
    meta = dict(db.execute('SELECT name,value FROM meta'))
    updated = []
    stamp = datetime.now(timezone.utc).isoformat()
    if version==0 and meta.get('graph') and not args.calls:
        raise ValueError('upgrade requires v2 call graph on a private copy')
    if version==0 or base!=meta.get('base') or args.reindex:
        if meta.get('graph') and meta.get('catalog')!=digest(CAT) and not args.calls:
            raise ValueError('changed catalogue, regenerate and supply the call index')
        audit = source(db,meta.get('base'),base)
        evidence.index(db,base)
        meta.update(base=base,audit=json.dumps(audit))
        updated.append('source')
        if meta.get('catalog') != digest(CAT):
            clear(db,'calls')
            meta.pop('graph',None)
            meta.pop('decoder',None)
            meta['catalog'] = digest(CAT)
    import published
    summary = published.refresh(db,base)
    if summary != meta.get('published_near'):
        updated.append('published_near')
        if summary:
            meta['published_near'] = summary
        else:
            meta.pop('published_near',None)
            db.execute("DELETE FROM meta WHERE name='published_near'")
    for key,loader,path in [('graph',graph,args.calls),('issues',reservations,args.issues),
                            ('history',history,args.history)]:
        if path:
            sha = digest(path)
            if key=='issues':
                saved = datetime.fromtimestamp(path.stat().st_mtime,timezone.utc).isoformat()
                check(saved>=meta.get('issues_saved_utc',''),'older issue snapshot')
                meta['issues_saved_utc']=saved
            if sha!=meta.get(key) or args.reindex:
                result = loader(db,path)
                if key=='graph':
                    meta['decoder']=result
                check(digest(path)==sha,'input changed during refresh')
                meta[key]=sha
                updated.append(key)
    for key in ('sdk','builds','discussions','decisions'):
        path = getattr(args,key)
        if path and (args.reindex or digest(path)!=meta.get(key)):
            sha=digest(path)
            evidence.optional(db,path,key)
            check(sha==digest(path),'optional input changed')
            meta[key]=sha
            updated.append(key)
    db.executemany('INSERT OR REPLACE INTO meta VALUES(?,?)',meta.items())
    check(git('rev-parse','HEAD')==base and not git('status','--porcelain','--untracked-files=all'),
          'checkout changed during refresh')
    if updated:
        insert(db,'refreshes',[(stamp,base,','.join(updated))])
    check(db.execute('PRAGMA quick_check').fetchone()[0]=='ok','database check failed')
    db.commit()
    print(base,updated or 'unchanged',meta['audit'])


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('db',type=Path)
    for name in ('issues','calls','history','sdk','builds','discussions','decisions'):
        parser.add_argument('--'+name,type=Path)
    parser.add_argument('--reindex',action='store_true')
    args = parser.parse_args()
    check(Path.cwd().resolve() not in args.db.resolve().parents,'store ledger outside checkout')
    sys.path.insert(0,str(Path.cwd()/'tools'))
    db = sqlite3.connect(args.db)
    try:
        refresh(db,args)
    finally:
        db.close()


if __name__=='__main__':
    main()
