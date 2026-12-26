"""Cross-check direct call warnings against indexed types and current source text."""
import hashlib
import re
from pathlib import Path


def inspect(db, root, keys):
    root = Path(root).resolve()
    result = {}
    for caller,target in sorted(set(keys)):
        row = db.execute("""SELECT a.unit,b.class,b.name,t.file,b.source,b.exact
            FROM catalog a JOIN catalog b ON b.address=?
            LEFT JOIN types t ON t.name=b.class WHERE a.address=?""",(target,caller)).fetchone()
        if not row:
            raise ValueError('missing catalogue address')
        unit,cls,name,file,body,exact = row
        sites = [hex(r[0]) for r in db.execute(
            'SELECT site FROM calls WHERE caller=? AND target=? ORDER BY site',(caller,target))]
        if not sites:
            raise ValueError('missing direct edge')
        pattern = r'\b(?:class|struct)\s+'+re.escape((cls or '').split('::')[-1])+r'\b'
        def lines(rel):
            if not rel or not cls:
                return None
            path = (root/'op'/rel).resolve()
            path.relative_to(root/'op')
            digest = db.execute('SELECT sha FROM source_files WHERE path=?',('op/'+rel,)).fetchone()
            if not digest:
                return None
            raw = path.read_bytes()
            if hashlib.sha256(raw).hexdigest()!=digest[0]:
                raise ValueError('source changed '+rel)
            return [i for i,s in enumerate(raw.decode('utf-8','replace').splitlines(),1)
                    if re.search(pattern,s)]
        headers = [] if not cls else [r[0] for r in db.execute(
            "SELECT DISTINCT file FROM layout WHERE owner=? AND file LIKE '%.h' ORDER BY file",(cls,))]
        result['%08x/%08x'%(caller,target)] = dict(
            unit=unit,target_class=cls,name=name,definition_index=file,body=body,exact=exact,
            sites=sites,index_lines=lines(file),caller_lines=lines(unit),layout_headers=headers,
            indexed_include=bool(db.execute('SELECT 1 FROM includes WHERE unit=? AND file=?',
                                            (unit,file)).fetchone()))
    return result
