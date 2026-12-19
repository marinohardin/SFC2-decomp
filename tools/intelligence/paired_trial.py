"""Preassign matched units and summarize an offline, two-arm ledger pilot."""
import argparse
import hashlib
import json
import math
from pathlib import Path
import random
from lane_records import address, check, encode

ARMS = ('native','assisted')
EFFORT = ('operator_seconds','worker_seconds','logging_seconds','compiler_attempts','repeats')
OUTCOMES = ('exact','improved_partial','unchanged','integration_failed','deferred','unknown')


def assign(pairs, seed):
    check(type(seed) is int and pairs, 'require pairs and integer seed')
    rng = random.Random(seed)
    units, targets, assignments = set(), set(), []
    for index, pair in enumerate(pairs):
        check(set(pair)=={'batch','stratum','units'} and len(pair['units'])==2,
              'expected a matched pair')
        check(pair['batch'] and pair['stratum'], 'specify batch and difficulty')
        order = list(ARMS)
        rng.shuffle(order)
        for arm, unit in zip(order,pair['units']):
            check(set(unit)=={'unit','targets'} and unit['targets'], 'missing unit scope')
            name = unit['unit']
            check(name and name not in units, 'duplicate unit')
            units.add(name)
            for a,size in unit['targets'].items():
                value = address(a)
                check(value not in targets and type(size) is int and size>0, 'duplicate or invalid target')
                targets.add(value)
            assignments.append(dict(pair=index,arm=arm,batch=pair['batch'],
                                    stratum=pair['stratum'],**unit))
    return dict(seed=seed, assignments=assignments)


def seal(plan):
    return hashlib.sha256(encode(plan).encode()).hexdigest()


def summarize(plan, results):
    check(results['plan']==seal(plan), 'changed plan')
    rows = results['units']
    totals = {}
    batches = {}
    for item in plan['assignments']:
        name, arm, batch = item['unit'], item['arm'], item['batch']
        row = rows.get(name,{})
        check(set(row)<=set(EFFORT+('outcomes',)), 'unknown measurement')
        outcomes = row.get('outcomes',{})
        check(outcomes.keys()<=item['targets'].keys(), 'outside scope')
        for field in EFFORT:
            v = row.get(field)
            if v is not None:
                check(type(v) in (int,float) and math.isfinite(v) and v>=0,
                      'invalid effort')
                if field in ('compiler_attempts','repeats'):
                    check(type(v) is int, 'expected whole attempts')
        if row.get('repeats') is not None and row.get('compiler_attempts') is not None:
            check(row['repeats']<=row['compiler_attempts'], 'more repeats than attempts')
        for group in (totals,batches.setdefault(batch,{})):
            acc = group.setdefault(arm,dict.fromkeys(EFFORT+OUTCOMES+('exact_bytes','assigned'),0))
            for field in EFFORT:
                if row.get(field) is None or acc[field] is None:
                    acc[field] = None
                else:
                    acc[field] += row[field]
            for a,size in item['targets'].items():
                verdict = outcomes.get(a,'unknown')
                check(verdict in OUTCOMES, 'invalid disposition')
                acc[verdict] += 1
                acc['assigned'] += 1
                if verdict=='exact':
                    acc['exact_bytes'] += size
    check(set(rows)<={i['unit'] for i in plan['assignments']}, 'unknown unit')
    for group in [totals,*batches.values()]:
        for acc in group.values():
            op,worker = acc['operator_seconds'],acc['worker_seconds']
            complete = op is not None and worker is not None and op+worker and not acc['unknown']
            acc['exact_bytes_per_effort_hour'] = (3600*acc['exact_bytes']/(op+worker)
                                                  if complete else None)
    return dict(total=totals,batches=batches)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('input',type=Path)
    group = parser.add_mutually_exclusive_group(required=True)
    group.add_argument('--seed',type=int)
    group.add_argument('--results',type=Path)
    args = parser.parse_args()
    data = json.loads(args.input.read_bytes())
    if args.seed is not None:
        plan = assign(data,args.seed)
        print(json.dumps(dict(plan=plan,sha256=seal(plan)),indent=2))
    else:
        check(seal(data['plan'])==data['sha256'], 'bad plan hash')
        print(json.dumps(summarize(data['plan'],json.loads(args.results.read_bytes())),indent=2))


if __name__=='__main__':
    main()
