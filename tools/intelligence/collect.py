"""Optional private metadata collection. Use only dedicated SDK or harness roots."""
import argparse
import hashlib
import json
import os
from pathlib import Path
import re


def collect(root, kind):
    root = root.resolve(strict=True)
    if not root.is_dir() or root == root.parent:
        raise ValueError('specify a dedicated directory')
    rows = []
    skipped = 0
    for base, dirs, names in os.walk(root):
        dirs[:] = sorted(d for d in dirs if not d.startswith(('.', 'pytest-', 'test_'))
                         and d not in ('tests','fixtures','node_modules'))
        for name in sorted(names):
            path = Path(base)/name
            if path.is_symlink() or root not in path.resolve().parents:
                continue
            rel = path.relative_to(root).as_posix()
            if kind == 'sdk':
                if path.suffix.lower() not in ('.h','.hpp','.cpp','.lib','.dsp'):
                    continue
                raw = path.read_bytes()
                symbols = []
                if path.suffix.lower() in ('.h','.hpp','.cpp'):
                    for n,line in enumerate(raw.decode('latin1').splitlines(),1):
                        match = re.match(r'^\s*(class|struct|enum|namespace)\s+([A-Za-z_]\w*)\b',line)
                        if match:
                            symbols.append([n,*match.groups()])
                rows.append([rel,hashlib.sha256(raw).hexdigest(),symbols])
            elif name=='result.json' and re.search(r'(^|/)build/[^/]+/0x[\da-fA-F]{8}/result.json$',rel):
                try:
                    raw = path.read_bytes()
                    r = json.loads(raw)
                    address = int(r['address'],16)
                    if address!=int(path.parent.name,16):
                        raise ValueError('wrong folder')
                    errors = sum(t.get('status')=='mismatch' for t in r.get('relocs',[]))
                    rows.append([rel,hashlib.sha256(raw).hexdigest(),address,r.get('score'),
                                 r.get('exact'),r.get('strict'),r.get('rebuilt_size'),
                                 r.get('diff_count'),errors,bool(r.get('error'))])
                except (KeyError,ValueError,TypeError,AttributeError):
                    skipped += 1
    return dict(kind=kind,rows=rows,skipped=skipped)


if __name__=='__main__':
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('kind',choices=['sdk','builds'])
    p.add_argument('root',type=Path)
    p.add_argument('output',type=Path)
    a=p.parse_args()
    result=collect(a.root,a.kind)
    with a.output.open('x',encoding='utf-8') as stream:
        json.dump(result,stream)
    print(a.kind,len(result['rows']),'records,',result['skipped'],'skipped')
