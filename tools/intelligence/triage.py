"""Read-only address review for a planner list. Never grants scope or changes scores."""
import argparse
import csv
import json
from pathlib import Path
import re
import sqlite3
from collections import defaultdict
from history_index import validate


def addr(a):
    return '0x%08x' % a


def read_scope(path):
    with path.open(encoding='utf-8-sig', newline='') as f:
        items = []
        for row in csv.DictReader(f, delimiter='\t'):
            value = row['address']
            if not re.fullmatch('0[xX][0-9a-fA-F]{8}', value):
                raise ValueError('expected a module address in hex')
            items.append(int(value, 16))
    if not items or len(set(items)) != len(items):
        raise ValueError('expected unique, nonempty scope')
    return items


def boundary_leads(db, runs, wanted, revision):
    """Flag adjacent entries only. No score, extent or ownership is inferred."""
    leads = defaultdict(list)
    if runs and revision != db.execute("SELECT value FROM meta WHERE name='base'").fetchone()[0]:
        raise ValueError('specify the matching source revision for the supplied runs')
    for run in runs:
        if run.get('status') != 'OK' or run.get('exit') != 0 or not run.get('results'):
            raise ValueError('expected a successful stock verifier report')
        seen = set()
        for r in run['results']:
            parent = int(r['address'],16)
            if parent in seen:
                raise ValueError('duplicate result')
            seen.add(parent)
            if (r['exact'] is not False or r['error'] or r['first_diff'] != r['size']
                    or not r['size'] or r['rebuilt_size'] <= r['size']):
                continue
            original = db.execute('SELECT size,coalesce(source,unit) FROM catalog WHERE address=?',
                                  (parent,)).fetchone()
            if not original or tuple(original) != (r['size'],r['unit']):
                raise ValueError('verifier unit or size differs from ledger')
            pos = parent + r['size']
            handlers = []
            while pos < parent + r['rebuilt_size']:
                entry = db.execute('SELECT size,kind FROM catalog WHERE address=?',(pos,)).fetchone()
                if not entry or not entry[0] or entry[0] < 0:
                    break
                if entry[1] != 'eh-funclet':
                    if entry[1] == 'function' and pos in wanted:
                        leads[pos].append(dict(parent=addr(parent),intervening=handlers,
                            rebuild_overflow=r['rebuilt_size']-r['size'],
                            standins=sum(x.get('function')==r['address'] for x in run.get('standins',[])),
                            mismatches=sum(x.get('status')=='mismatch' for x in r.get('relocs',[]))))
                    break
                handlers.append(addr(pos))
                pos += entry[0]
    return leads


def report(db, items, history=None, runs=(), revision=None):
    meta = dict(db.execute('SELECT name,value FROM meta'))
    if not meta.get('base'):
        raise ValueError('missing ledger revision')
    if history is not None:
        validate(history)
    if not items or len(items) != len(set(items)):
        raise ValueError('expected unique, nonempty scope')
    wanted = set(items)
    leads = boundary_leads(db,runs,wanted,revision)
    catalog = {}
    for a,size,kind,lib,exact,boundary,cls,unit in db.execute(
            'SELECT address,size,kind,library,exact,boundary,class,unit FROM catalog ORDER BY address'):
        if a in wanted:
            catalog[a] = (size,kind,lib,exact,boundary,cls,unit)
    if wanted != catalog.keys():
        raise ValueError('scope contains addresses absent from this ledger')
    callers, targets = defaultdict(set), defaultdict(set)
    graph = bool(meta.get('graph') and meta.get('decoder'))
    if graph:
        for source,target in db.execute('SELECT caller,target FROM calls WHERE target IS NOT NULL'):
            if target in wanted:
                callers[target].add(source)
            if source in wanted:
                targets[source].add(target)
    archive = defaultdict(set)
    has_archive = bool(db.execute("SELECT 1 FROM sqlite_master WHERE type='table' AND name='archive_evidence'").fetchone())
    if has_archive:
        for claim,a,disposition in db.execute('SELECT claim,address,disposition FROM archive_evidence'):
            if a in wanted:
                archive[a].add((claim,disposition))
    rows = []
    for a,(size,kind,lib,exact,boundary,cls,unit) in catalog.items():
        reasons = []
        if kind != 'function':
            reasons.append('non-function')
        if lib:
            reasons.append('library')
        if exact:
            reasons.append('exact')
        if boundary:
            reasons.append('recorded boundary')
        if None in (kind,lib,exact,boundary):
            reasons.append('unknown eligibility')
        mentions = history['references'].get(addr(a), []) if history is not None else None
        rows.append(dict(address=addr(a),size=size,unit=unit,catalogue_class=cls,
                         exclusions=reasons,archive=sorted(archive[a]) if has_archive else None,mentions=mentions,
                         adjacent_partials=leads.get(a),
                         boundary_word=any(m['boundary_word'] for m in mentions) if mentions is not None else None,
                         callers=list(map(addr,sorted(callers[a]))) if graph else None,
                         targets=list(map(addr,sorted(targets[a]))) if graph else None))
    return dict(base=meta['base'],graph=meta.get('graph') if graph else None,
                history_captured=history['captured'] if history else None,
                scope=len(rows),pending=sum(not r['exclusions'] for r in rows),
                pending_with_leads=sum(bool(r['archive'] or r['mentions']) for r in rows if not r['exclusions']),
                supplied_runs=len(runs),
                advisory_only=True,rows=rows)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('database',type=Path)
    parser.add_argument('scope',type=Path)
    parser.add_argument('output',type=Path)
    parser.add_argument('--history',type=Path)
    parser.add_argument('--ownership',action='store_true',help='use the current trusted checkout and its manifest parser')
    parser.add_argument('--run',type=Path,action='append',default=[])
    parser.add_argument('--revision',help='full SHA used to produce the verifier reports')
    args = parser.parse_args()
    db = sqlite3.connect(args.database.resolve().as_uri()+'?mode=ro',uri=True)
    db.execute('BEGIN')
    result = report(db,read_scope(args.scope),json.loads(args.history.read_bytes()) if args.history else None,
                    [json.loads(path.read_bytes()) for path in args.run],args.revision)
    from passive import hints
    import published
    targets = [int(r['address'],16) for r in result['rows']]
    prior = published.combine(hints(args.database.parent,result['base'],targets),
                              published.read(db,result['base']),targets)
    for row in result['rows']:
        a = int(row['address'],16)
        if a in prior:
            row['prior_observations'] = prior[a]
    if args.ownership:
        from ownership import attach
        attach(db,result,Path.cwd())
    with args.output.open('x',encoding='utf8') as f:
        json.dump(result,f,indent=1)
    print(result['scope'],'addresses,',result['pending'],'pending,',result['pending_with_leads'],'pending with prior leads')
