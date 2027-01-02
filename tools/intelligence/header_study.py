"""Compare two hypothetical file lists using a trusted local checkout's planner."""
import argparse
from collections import defaultdict
import json
from pathlib import Path
import subprocess
import sys


def compare(header, targets, before, after):
    def index(records):
        result=defaultdict(list)
        for a,_,_,unit,status,h,_,_ in records:
            result[int(a,16),unit].append((status,h))
        return result
    left,right=index(before),index(after)
    gains=[]
    blocked=uncertain=0
    for a,r in targets.items():
        k=(a,r['unit'])
        if len(left[k])!=1 or len(right[k])!=1:
            uncertain+=1
            continue
        if left[k]==[('blocked',header)]:
            blocked+=1
            if right[k]==[('workable',header)]:
                gains.append(a)
    return dict(header=header,targets=len(targets),unverified=uncertain,blocked=blocked,
                gains=sorted(gains),catalogue_bytes=sum(targets[a]['size'] for a in gains),
                additional_rows=len(after)-len(before))


def cautions(data,expanded,targets):
    flags=defaultdict(list)
    for u in sorted(expanded):
        meta=data['units'].get(u)
        if not meta:
            flags['unknown unit'].append(u)
            continue
        if meta['held']!=0:
            flags['hold or unknown'].append(u)
        if meta['reserved']!=0:
            flags['reservation or unknown'].append(u)
        if meta['evidence'] not in ('class','assert-path'):
            flags['other unit evidence'].append(u)
    for a,r in targets.items():
        if r['source'] and r['source']!=r['unit']:
            flags['source differs'].append(a)
    return dict(flags)


def study(data,lane):
    tree=lane.Tree('.')
    groups=defaultdict(dict)
    for r in data['functions']:
        if r['identity']=='header with other consumers' and r['unit']:
            groups[r['declaration']][r['address']]=r
    all_units=set()
    cases=[]
    for h,targets in sorted(groups.items()):
        original={r['unit'] for r in targets.values()}
        expanded=original|tree.includers(h)
        all_units.update(expanded)
        cases.append((h,targets,original,expanded))
    funcs=lane.unit_functions('.',all_units)
    def plan(units):
        return lane.plan(tree,{'trial':sorted(units)},funcs)[0]['trial']['rows']
    results=[]
    for h,targets,original,expanded in cases:
        row=compare(h,targets,plan(original),plan(expanded))
        row.update(original=sorted(original),additional=sorted(expanded-original),
                   cautions=cautions(data,expanded,targets))
        results.append(row)
    return sorted(results,key=lambda r:(-r['catalogue_bytes'],r['header']))


if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('mapping',type=Path)
    p.add_argument('output',type=Path)
    args=p.parse_args()
    data=json.loads(args.mapping.read_bytes())
    def check():
        if (subprocess.check_output(['git','rev-parse','HEAD'],text=True).strip()!=data['key']['base']
                or subprocess.check_output(['git','status','--porcelain','--','op','analysis','tools'])):
            raise ValueError('use the clean checkout at the mapped revision')
    check()
    sys.path.insert(0,str(Path.cwd()/'tools'))
    import lane_plan
    results=study(data,lane_plan)
    check()
    with args.output.open('x',encoding='utf8') as f:
        json.dump(dict(key=data['key'],reservations_utc=data['reservations_utc'],scenarios=results),f,indent=1)
    print(len(results),'headers,',sum(len(r['gains']) for r in results),'planner transitions')
