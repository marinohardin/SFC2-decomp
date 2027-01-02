"""Offline, revision-scoped review snapshots and advisory call-site analysis."""
import argparse
import hashlib
import json
from pathlib import Path
import re
import sqlite3


def sites(db, address):
    """One result per attributed indirect site. An offset alone never names a method."""
    if not db.execute("SELECT 1 FROM meta WHERE name='decoder' AND value!=''").fetchone():
        return None
    result = []
    for site, in db.execute('SELECT site FROM calls WHERE caller=? AND target IS NULL ORDER BY site',
                            (address,)):
        hints = list(db.execute("""SELECT kind,value FROM references_v2 WHERE caller=? AND site=?
            AND kind IN ('pointer','dispatch displacement') ORDER BY kind,value""", (address,site)))
        kind, value = hints[0] if len(hints)==1 else ('ambiguous' if hints else 'unknown', None)
        slot = value//4 if kind=='dispatch displacement' and type(value)==int and value>=0 and value%4==0 else None
        result.append(dict(site=site, kind=kind, value=value, possible_slot=slot))
    return result


def profile(db, address):
    hints = sites(db,address)
    if hints is None:
        return None
    direct,pairs = db.execute('SELECT count(target),count(distinct target) FROM calls WHERE caller=?',
                              (address,)).fetchone()
    return dict(direct_sites=direct, direct_pairs=pairs, indirect_sites=len(hints), indirect=hints)


def bands(rows):
    """Same denominator for planning and retrospective views. No difficulty exclusions."""
    result=[]
    for low,high in ((1,64),(65,255),(256,1023),(1024,None)):
        for indirect in (False,True):
            group=[r for r in rows if low<=r['size'] and (high is None or r['size']<=high)
                   and bool(r['indirect'])==indirect]
            if not group:
                continue
            metrics=dict(min_size=low,max_size=high,has_indirect=indirect,functions=len(group),
                         units=len({r['unit'] for r in group}),original_bytes=sum(r['size'] for r in group),
                         indirect_attributions=sum(r['indirect'] for r in group))
            if 'trials' in group[0]:
                exact=[r for r in group if r['gates'].get('strict') and r['gates'].get('submitted')]
                metrics.update(attempted=sum(r['trials']>0 for r in group),
                               trials=sum(r['trials'] for r in group),submitted_exact=len(exact),
                               submitted_exact_bytes=sum(r['size'] for r in exact))
            result.append(metrics)
    return result


def require(value, message):
    if not value:
        raise ValueError(message)


def number(s):
    require(isinstance(s,str) and re.fullmatch(r'0x[0-9a-fA-F]{8}',s),'expected address')
    return int(s,16)


def unit_coverage(source, receipt, result, header_addresses=()):
    """Explicit annotation coverage only. Supply header owners from the stock unit map."""
    annotations = {int(x,16) for x in re.findall(
        r'(?m)^\s*//\s*(?:FUNCTION|STUB):\s*STARFLEETOP\s+0x([0-9a-fA-F]+)\b',source)}
    annotations.update(header_addresses)
    command = receipt['command']
    if command[:2]==['nice','-n'] and len(command)>2 and command[2].isdigit():
        command=command[3:]
    if command[:2]!=['sh','harness/build-and-verify.sh'] or command[-1]!='--json':
        return False
    if not all(re.fullmatch('0x[0-9a-fA-F]{1,8}',s) for s in command[2:-1]):
        return False
    requested = {int(s,16) for s in command[2:-1]}
    unit = receipt.get('unit')
    if not unit or hashlib.sha256(source.encode()).hexdigest()!=receipt['sources'].get('op/'+unit):
        return False
    scored=set()
    for r in result['results']:
        a=number(r['address'])
        if a not in annotations:
            continue
        if (a in scored or r.get('unit')!=unit or type(r.get('score')) not in (int,float)
                or not 0<=r['score']<=100 or r.get('error')):
            return False
        scored.add(a)
    return bool(annotations and annotations <= requested & scored and
                all(type(v) is int and v==0 for v in (receipt['exit'],result['exit'],receipt['acceptance'])))


def owner_event(db, data):
    """Append an explicit owner decision, never infer it from local scores or a merge."""
    require(not db.in_transaction,'finish previous transaction first')
    with db:
        db.execute('BEGIN IMMEDIATE')
        n,h,kind,ref=(data[k] for k in ('claim','head','event','reference'))
        require(kind in ('build_pass','build_fail','merged','landed') and ref.strip(),'bad event')
        require(db.execute('SELECT 1 FROM reviews23 WHERE claim=? AND head=?',(n,h)).fetchone(),
                'unknown review head')
        require(any(json.loads(g).get('submitted') for g, in db.execute(
            'SELECT gates FROM observations23 WHERE claim=? AND head=?',(n,h))),'no submitted rows')
        if kind=='landed':
            require(db.execute("SELECT 1 FROM events23 WHERE claim=? AND head=? AND event='merged'",
                               (n,h)).fetchone(),'need recorded merge')
            last=db.execute("""SELECT event FROM events23 WHERE claim=? AND head=?
                AND event IN ('build_pass','build_fail') ORDER BY seq DESC LIMIT 1""",(n,h)).fetchone()
            require(last and last[0]=='build_pass','need passing owner review')
        return bool(db.execute('INSERT OR IGNORE INTO events23(claim,head,event,reference) VALUES(?,?,?,?)',
                               (n,h,kind,ref)).rowcount)


def save(db, data):
    """Validate against local history and catalogue under a single write lock."""
    require(not db.in_transaction,'finish previous transaction first')
    with db:
        db.execute('BEGIN IMMEDIATE')
        claim,base,head = (data[k] for k in ('claim','base','head'))
        require(type(claim) is int and claim>0 and all(re.fullmatch('[0-9a-f]{40}',s)
                for s in (base,head)), 'bad claim or revision')
        meta = dict(db.execute('SELECT name,value FROM meta'))
        require(isinstance(data['reference'],str) and data['reference'].strip(),'missing review reference')
        require(meta['base']==base and meta.get('graph') and meta['graph']==data['graph'] and meta.get('decoder'),
                'refresh source and graph before recording evidence')
        digest = hashlib.sha256(json.dumps(data,sort_keys=True,allow_nan=False).encode()).hexdigest()
        prior = db.execute('SELECT digest FROM reviews23 WHERE claim=? AND head=?',(claim,head)).fetchone()
        if prior:
            require(prior[0]==digest,'immutable snapshot differs')
            return False
        rows = data['rows']
        addresses = {number(r['address']) for r in rows}
        scope = {a for a, in db.execute('SELECT address FROM outcomes WHERE claim=?',(claim,))}
        require(rows and len(addresses)==len(rows) and addresses==scope,'incomplete or duplicate scope')
        db.execute('INSERT INTO reviews23 VALUES(?,?,?,?,?,?)',
                   (claim,head,base,data['graph'],digest,data['reference']))
        for row in rows:
            a = number(row['address'])
            item = db.execute("""SELECT c.size,c.unit,c.class,o.disposition,o.trials FROM catalog c
                JOIN outcomes o USING(address) WHERE c.address=? AND o.claim=?""",(a,claim)).fetchone()
            require(item and item[0]>0 and (row['size'],row['unit'])==tuple(item[:2]),'catalogue mismatch')
            require((row['status'],row['trials'])==tuple(item[3:]),'history mismatch')
            p = profile(db,a)
            gates = row.get('gates',{})
            allowed = {'explicit_annotations','integration','submitted','strict','process'}
            require(set(gates)<=allowed and all(type(v) is bool for v in gates.values()),'bad gate')
            require(not gates or item[4]>0,'checks on unattempted row')
            require(not gates.get('explicit_annotations') or gates.get('process'),'missing process check')
            require(not gates.get('submitted') or item[4]>0,'unattempted submission')
            require(not gates.get('submitted') or item[3] in ('exact','partial'),'unretained submission')
            require(not gates.get('strict') or gates.get('process'),'missing successful compiler run')
            require(not gates.get('submitted') or (gates.get('process') and gates.get('integration')),
                    'missing publication checks')
            require(not gates.get('submitted') or (item[3]=='exact')==bool(gates.get('strict')),
                    'inconsistent submitted score')
            if gates.get('strict'):
                require(db.execute("""SELECT 1 FROM attempts WHERE claim=? AND address=? AND seq=?
                    AND score=100 AND exact=1""",(claim,a,item[4])).fetchone(),'no final exact trial')
            proof = row.get('evidence','')
            if gates or row.get('receiver') or row.get('dependencies'):
                require(isinstance(proof,str) and proof.strip(),'missing evidence')
            db.execute('INSERT INTO observations23 VALUES(?,?,?,?,?,?,?,?,?,?,?,?,?,?)',
                       (claim,head,a,*item,p['direct_sites'],p['indirect_sites'],row.get('receiver'),
                        row.get('category'),proof,json.dumps(gates,sort_keys=True)))
            indexed = {s['site']:s for s in p['indirect']}
            for dep in row.get('dependencies',[]):
                site = number(dep['site'])
                require(site in indexed and indexed[site]['possible_slot'] is not None and
                        indexed[site]['possible_slot']==dep['slot'],'unsubstantiated dispatch site')
                require(dep['confidence'] in ('lead','conflict') and all(
                    isinstance(dep[k],str) and dep[k].strip() for k in
                    ('receiver','declaration','arguments','result','reference')),'incomplete site evidence')
                db.execute('INSERT INTO dependencies23 VALUES(?,?,?,?,?,?,?,?,?,?,?)',
                           (claim,head,a,site,dep['receiver'],dep['slot'],dep['declaration'],
                            dep['arguments'],dep['result'],dep['confidence'],dep['reference']))
    return True


def snapshots(db, claim=None, address=None):
    if not db.execute("SELECT 1 FROM sqlite_master WHERE type='table' AND name='reviews23'").fetchone():
        return []
    meta = dict(db.execute('SELECT name,value FROM meta'))
    output = []
    for n,head,base,graph,digest,ref in db.execute(
            'SELECT * FROM reviews23 WHERE (? IS NULL OR claim=?) ORDER BY claim,head',(claim,claim)):
        rows=[]
        for row in db.execute('SELECT * FROM observations23 WHERE claim=? AND head=? ORDER BY address',(n,head)):
            _,_,a,size,unit,label,status,trials,direct,indirect,receiver,category,proof,gates=row
            if address is not None and address!=a:
                continue
            rows.append(dict(address=a,size=size,unit=unit,catalogue_class=label,status=status,trials=trials,
                             direct=direct,indirect=indirect,receiver=receiver,category=category,
                             evidence=proof,gates=json.loads(gates)))
        if not rows:
            continue
        groups = {}
        for a,site,owner,slot,path,args,result,confidence,evidence in db.execute(
                """SELECT address,site,receiver,slot,declaration,arguments,result,confidence,reference
                   FROM dependencies23 WHERE claim=? AND head=? ORDER BY receiver,slot,address,site""",(n,head)):
            if address is not None and address!=a:
                continue
            group=groups.setdefault((owner,slot,path,confidence),dict(receiver=owner,slot=slot,
                                    declaration=path,confidence=confidence,sites=[]))
            group['sites'].append(dict(address=a,site=site,arguments=args,result=result,reference=evidence))
        for group in groups.values():
            callers={s['address'] for s in group['sites']}
            group.update(callers=len(callers),exposed_bytes=sum(r['size'] for r in rows if r['address'] in callers))
        events=[dict(event=k,reference=r) for k,r in db.execute(
            'SELECT event,reference FROM events23 WHERE claim=? AND head=? ORDER BY seq',(n,head))]
        output.append(dict(claim=n,base=base,head=head,digest=digest,reference=ref,owner_events=events,
                           stale=meta.get('base')!=base or meta.get('graph')!=graph,
                           rows=rows,bands=bands(rows),dependencies=list(groups.values())))
    return output


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('database',type=Path)
    parser.add_argument('snapshot',type=Path)
    args=parser.parse_args()
    conn=sqlite3.connect(args.database.resolve().as_uri()+'?mode=rw',uri=True)
    if not conn.execute("SELECT 1 FROM sqlite_master WHERE name='events23'").fetchone():
        parser.error('run update.py on a private copy before recording v2.3 reviews')
    data=json.loads(args.snapshot.read_bytes())
    print('recorded' if (owner_event if 'event' in data else save)(conn,data) else 'unchanged')
