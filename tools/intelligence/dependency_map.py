"""Read-only planning evidence for large pending functions. No eligibility decisions."""
import argparse
from collections import defaultdict
import re
import csv
import json
from pathlib import Path
import sqlite3

from calls import RETAIL
from dispatch import expected_sites, index_key
from review import snapshots


def addr(a):
    return '0x%08x' % a


def validate(db, data):
    if data is None:
        return {}, set()
    if data['key']!=index_key(db) or data['retail']!=RETAIL:
        raise ValueError('receiver scan from a different graph or checkout')
    if not isinstance(data.get('decoder'),str) or not data['decoder'].strip():
        raise ValueError('missing decoder provenance')
    sites={(a,site):value for (a,_),group in expected_sites(db).items() for site,value in group.items()}
    if type(data['sites'])!=int or any(len(r)!=2 or any(type(x)!=int for x in r) for r in data['missing']):
        raise ValueError('invalid receiver coverage')
    gaps={tuple(r) for r in data['missing']}
    if data['sites']!=len(sites) or not gaps<=sites.keys() or len(gaps)!=len(data['missing']):
        raise ValueError('unexpected receiver coverage')
    hits={}
    for a,site,g,slot,pushes in data['hits']:
        k=(a,site)
        if (any(type(x)!=int for x in (a,site,g,slot,pushes)) or not 0<g<=0xffffffff
                or k in hits or k in gaps or min(slot,pushes)<0 or sites.get(k)!=4*slot):
            raise ValueError('invalid or duplicate receiver site')
        hits[k]=(g,slot,pushes)
    return hits,gaps


def summarize(rows, keys):
    selected=[rows[a] for a in set(keys)]
    return dict(functions=len(selected),original_bytes=sum(r['size'] for r in selected),
                units=len({r['unit'] for r in selected if r['unit']}),
                prior_attempts=sum(bool(r['attempted']) for r in selected),
                class_or_assert_path=sum(r['owner_rule'] in ('class','assert-path') for r in selected))


def rank(rows, groups):
    """Treat each family as one independent question. Do not sum overlapping sizes."""
    items=[]
    for key,callers in groups.items():
        callers=set(callers)
        if len(callers)<2:
            continue
        items.append(dict(key=key,callers=sorted(callers),**summarize(rows,callers)))
    items.sort(key=lambda r:(-r['original_bytes'],-r['functions'],r['key']))
    seen=set()
    for item in items:
        extra=set(item['callers'])-seen
        item['additional_bytes']=sum(rows[a]['size'] for a in extra)
        seen.update(extra)
    return items


def mapping(db, data=None):
    db.row_factory=sqlite3.Row
    key=index_key(db)
    hits,gaps=validate(db,data)
    classes=dict(db.execute('SELECT name,file FROM types'))
    users=defaultdict(set)
    for u,h in db.execute('SELECT unit,file FROM includes'):
        users[h].add(u)
    known=defaultdict(list)
    for a,name,slot in db.execute('SELECT address,class,slot FROM slots ORDER BY address,class,slot'):
        known[a].append([name,slot])
    history=defaultdict(list)
    for c,a,status,trials in db.execute('SELECT * FROM outcomes ORDER BY claim,address'):
        history[a].append([c,status,trials])
    reviews=defaultdict(list)
    for snap in snapshots(db):
        for r in snap['rows']:
            reviews[r['address']].append(dict(head=snap['head'],stale=snap['stale'],
                receiver=r['receiver'],gates=r['gates'],category=r['category']))
    rows={}
    groups=defaultdict(set)
    for item in db.execute("""SELECT address,size,name,unit,owner_rule,class,source,score,reserved,
            released,cross_unit,attempted,review_needed FROM research_queue WHERE size>=256 ORDER BY address"""):
        r=dict(item)
        a=r['address']
        path=classes.get(r['class'])
        unit=r['source'] or r['unit']
        r.update(declaration=path,slots=known[a],history=history[a],reviews=reviews[a],
                 direct_sites=0,indirect_sites=0,direct_targets=[],unresolved_sites=[],
                 observations=[],dependencies=[],other_consumers=None)
        if not path:
            state='identity unresolved' if not r['class'] else 'class lookup unresolved'
        elif path==unit:
            state='local definition'
        elif path.lower().endswith(('.h','.hpp','.inl','.hh','.hxx')):
            r['other_consumers']=len(users[path]-{unit})
            state='header with other consumers' if r['other_consumers'] else 'header, check ownership'
            if r['other_consumers']:
                groups['header '+path].add(a)
        else:
            state='other source definition'
            groups['type '+path+' '+r['class']].add(a)
        r['identity']=state
        rows[a]=r
    risks=defaultdict(set)
    for a,target,category,reason in db.execute('SELECT address,target,category,reason FROM direct_risks'):
        if a in rows:
            risks[a,target].add((category,reason))
    declarations=defaultdict(list)
    for owner,member,line in db.execute("SELECT class,name,line FROM members WHERE lower(name) LIKE 'fn_%' ORDER BY class,line"):
        if re.fullmatch('fn_[0-9a-f]{8}',member.lower()):
            declarations[int(member[3:],16)].append([owner,classes.get(owner),line])
    targets={}
    for e in db.execute("""SELECT c.caller,c.site,c.target,t.name,t.class,t.symbol,t.unit,t.library,t.exact
              FROM calls c JOIN pending p ON p.address=c.caller LEFT JOIN catalog t ON t.address=c.target
              WHERE p.size>=256 ORDER BY c.caller,c.site"""):
        a,site,t,name,cls,symbol,unit,lib,exact=e
        r=rows[a]
        if t is None:
            r['indirect_sites']+=1
            if (a,site) in hits:
                g,slot,pushes=hits[a,site]
                groups['dispatch '+addr(g)+' slot '+str(slot)].add(a)
                r['observations'].append([site,g,slot,pushes])
            else:
                r['unresolved_sites'].append(site)
            continue
        r['direct_sites']+=1
        if t in r['direct_targets']:
            continue
        r['direct_targets'].append(t)
        member=re.fullmatch(r'\?fn_([0-9a-fA-F]{8})@([a-zA-Z_]\w*)@@.+',symbol or '')
        conflict=bool(member and int(member[1],16)==t and cls and cls.split('::')[-1]!=member[2])
        targets[t]=dict(name=name,unit=unit,catalogue_class=cls,symbol=symbol,exact=exact,library=lib,
                        identity_conflict=conflict,member_leads=declarations[t])
        if a==t:
            continue
        if exact==0 and lib==0 and not symbol:
            groups['no recorded symbol '+addr(t)].add(a)
        if conflict:
            groups['identity conflict '+addr(t)].add(a)
        for kind,reason in risks[a,t]:
            if kind=='foreign source':
                # Generic allocation and deallocation operators are frequently folded.
                if conflict or (symbol or '').startswith(('??2@','??3@','??_U@','??_V@')):
                    continue
                groups['foreign '+reason+' '+(cls or addr(t))].add(a)
            else:
                groups['review '+str(reason)].add(a)
    for k,callers in sorted(groups.items()):
        for a in callers:
            rows[a]['dependencies'].append(k)
    family=rank(rows,groups)
    top=family[:20]
    cover={a for f in top for a in f['callers']}
    buckets=defaultdict(list)
    for a,r in rows.items():
        buckets[r['identity']].append(a)
    saved=dict(db.execute('SELECT name,value FROM meta')).get('issues_saved_utc')
    units={u:dict(evidence=e,held=held,reserved=reserved if saved else None)
           for u,e,held,reserved in db.execute("""SELECT unit,evidence,held,
              EXISTS(SELECT 1 FROM reservations r WHERE r.unit=u.unit) FROM units u ORDER BY unit""")}
    return dict(key=key,reservations_utc=saved,units=units,scope=summarize(rows,rows),by_identity={k:summarize(rows,v) for k,v in buckets.items()},
                indirect=summarize(rows,[a for a,r in rows.items() if r['indirect_sites']]),
                scan=dict(loaded=data is not None,decoder=data['decoder'] if data else None,
                          indirect_sites=sum(r['indirect_sites'] for r in rows.values()),
                          hints=len(hits),missing=sorted(gaps)),top20_union=summarize(rows,cover),
                without_top20=summarize(rows,rows.keys()-cover),ranked=family,
                targets={addr(k):v for k,v in sorted(targets.items())},functions=list(rows.values()))


def export(data,folder):
    folder.mkdir(parents=True,exist_ok=False)
    (folder/'map.json').write_text(json.dumps(data,indent=1),encoding='utf8')
    for name,records in [('functions',data['functions']),('top20',data['ranked'][:20]),
                         ('families',data['ranked'])]:
        with (folder/(name+'.tsv')).open('w',encoding='utf8',newline='') as out:
            if not records:
                continue
            w=csv.DictWriter(out,fieldnames=records[0],delimiter='\t')
            w.writeheader()
            for r in records:
                vals={}
                for k,v in r.items():
                    if k=='address':
                        v=addr(v)
                    elif isinstance(v,(list,dict)):
                        v=json.dumps(v,separators=(',',':'))
                    if isinstance(v,str) and v.lstrip().startswith(('=','+','-','@')):
                        v="'"+v
                    vals[k]=v
                w.writerow(vals)


if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('database',type=Path)
    p.add_argument('destination',type=Path)
    p.add_argument('--receivers',type=Path)
    args=p.parse_args()
    db=sqlite3.connect(args.database.resolve().as_uri()+'?mode=ro',uri=True)
    db.execute('BEGIN')
    result=mapping(db,json.loads(args.receivers.read_bytes()) if args.receivers else None)
    export(result,args.destination)
    print(result['scope'],result['top20_union'],len(result['ranked']),'families')
