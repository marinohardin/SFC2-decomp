"""Optional direct-call review using the trusted checkout's own manifest reader."""
import csv
from pathlib import Path
import subprocess
import sys


def verify_checkout(root, base):
    def git(*args):
        return subprocess.check_output(['git',*args],cwd=root,text=True).strip()
    if git('rev-parse','HEAD') != base or git('status','--porcelain','--','op','analysis','tools'):
        raise ValueError('use a clean checkout at the ledger base')


def members(parser, annotations, classes, manifest_rows):
    """Require the same address, source, signature and declared overload."""
    records = {}
    for row in manifest_rows:
        a = int(row['address'],16)
        if a in records:
            raise ValueError('duplicate manifest address')
        records[a] = row
    verified = {}
    seen = set()
    for f in annotations:
        a = f['address']
        if a in seen:
            raise ValueError('duplicate source annotation')
        seen.add(a)
        if a not in records or '::' not in f['name'] or any(
                k in f for k in ('global','generated','deleting')):
            continue
        r = records[a]
        if r['source'] != f['file'] or r['symbol'] != parser.symbol_of(f):
            continue
        try:
            owner = parser.owner_class(f['name'],classes)
            member = parser.find_member(owner,f)
        except parser.ManifestError:
            continue
        verified[a] = dict(owner=f['name'].rsplit('::',1)[0], definition=owner['file'],
                           line=member['line'], implementation=f['file'])
    return verified


def assess(caller, included, entry, catalogue_class):
    path = entry['definition']
    if not caller:
        status = 'unknown caller'
    elif path == caller:
        status = 'local declaration'
    elif path in included:
        status = 'included declaration'
    elif path.lower().endswith(('.cpp','.cc','.c')):
        status = 'foreign source'
    else:
        status = 'check include'
    return dict(entry, status=status, catalogue_class=catalogue_class,
                conflict=bool(catalogue_class and catalogue_class!=entry['owner']))


def attach(db, result, root):
    if not result['graph']:
        raise ValueError('ownership review requires a call graph')
    verify_checkout(root,result['base'])
    sys.path.insert(0,str(root/'tools'))
    try:
        import manifest
        if Path(manifest.__file__).resolve() != (root/'tools/manifest.py').resolve():
            raise ValueError('unexpected manifest module')
        annotations,classes = manifest.scan(str(root/'op'))
        with (root/'op/manifest.tsv').open(encoding='utf-8-sig',newline='') as f:
            verified = members(manifest,annotations,classes,csv.DictReader(f,delimiter='\t'))
    finally:
        sys.path.pop(0)
    included = {}
    for u,h in db.execute('SELECT unit,file FROM includes'):
        included.setdefault(u,set()).add(h)
    catalog = {a:(cls,source) for a,cls,source in db.execute('SELECT address,class,source FROM catalog')}
    for r in result['rows']:
        caller = catalog[int(r['address'],16)][1] or r['unit']
        evidence = {}
        for target in r['targets']:
            a = int(target,16)
            if a in verified:
                evidence[target] = assess(caller,included.get(caller,set()),verified[a],
                                          catalog.get(a,(None,None))[0])
        r['member_calls'] = evidence
        r['unverified_targets'] = len(r['targets'])-len(evidence)
    verify_checkout(root,result['base'])
    result['ownership_review'] = True
