"""Index GitHub discussion references locally. Do not store body text or infer approval."""
import argparse
import hashlib
import json
from pathlib import Path
import re
import subprocess


def reference(kind,row):
    url=row['html_url']
    match=re.search(r'/(?:issues|pull)/(\d+)(?:/|#|$)',url)
    if not match:
        raise ValueError('missing issue number')
    return [int(match[1]),kind,row['id'],(row.get('user') or {}).get('login'),
            row.get('updated_at') or row.get('submitted_at'),url,
            hashlib.sha256((row.get('body') or '').encode()).hexdigest()]


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('file',type=Path)
    args=parser.parse_args()
    output=[]
    for kind,route in [('comments','issues/comments'),('inline_comments','pulls/comments')]:
        pages=json.loads(subprocess.check_output(['gh','api','--paginate','--slurp',
            'repos/marinohardin/SFC2-decomp/'+route+'?per_page=100']))
        output.extend(reference(kind,r) for page in pages for r in page)
    if len({(r[1],r[2]) for r in output})!=len(output):
        raise ValueError('overlapping pages, retry read')
    with args.file.open('x',encoding='utf-8') as output_file:
        json.dump(dict(kind='discussions',rows=output),output_file)
    print(len(output),'discussion references')


if __name__=='__main__':
    main()
