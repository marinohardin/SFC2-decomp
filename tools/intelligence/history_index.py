"""Build an optional private index of address mentions without saving GitHub prose."""
import argparse
from datetime import datetime, timezone
import hashlib
import json
from pathlib import Path
import re
import subprocess

REPO = 'marinohardin/SFC2-decomp'
ADDRESS = re.compile(r'(?i)(?<!\w)(?:0x|fn_|fun_)([0-9a-f]{6,8})(?!\w)')
RANGE = re.compile(r'(?i)^\s*(?:[-*]\s*)?`?range:')
BOUNDARY = re.compile(r'(?i)\b(boundar(?:y|ies)|fragment|epilogue|padding|alignment|funclet|jump table|'
                      r'false function|nop after ret\d*|shared exit|fall-through)\b')


def validate(data):
    if (data.get('repo') != REPO or data.get('version') != 1
            or type(data.get('records')) is not int or data['records'] < 0
            or not isinstance(data.get('references'), dict)):
        raise ValueError('invalid history receipt')
    def timestamp(s):
        if not isinstance(s, str) or not re.fullmatch(r'\d{4}-\d\d-\d\dT\d\d:\d\d:\d\d(?:\.\d+)?(?:Z|\+00:00)', s):
            raise ValueError('invalid history timestamp')
        datetime.fromisoformat(s.replace('Z','+00:00'))
    timestamp(data.get('captured'))
    for key, rows in data['references'].items():
        if not re.fullmatch('0x[0-9a-f]{8}', key) or not isinstance(rows, list):
            raise ValueError('invalid address index')
        urls = set()
        for r in rows:
            if (not isinstance(r, dict) or set(r) != {'url','kind','updated','sha256','boundary_word'}
                    or r['kind'] not in ('issue','pr','comment') or type(r['boundary_word']) is not bool
                    or not re.fullmatch('[0-9a-f]{64}', r['sha256'])
                    or not URL.fullmatch(r['url']) or r['url'] in urls):
                raise ValueError('invalid or duplicate history reference')
            urls.add(r['url'])
            timestamp(r['updated'])
    return data


URL = re.compile(r'https://github\.com/' + re.escape(REPO)
                 + r'/(?:pull|issues)/\d+(?:#(?:issuecomment-|discussion_r)\d+)?')


def mentions(text):
    found = {}
    for line in text.splitlines():
        if RANGE.search(line):
            continue
        for match in ADDRESS.finditer(line):
            key = '0x%08x' % int(match[1], 16)
            found[key] = bool(BOUNDARY.search(line)) or found.get(key, False)
    return found


def index(records, captured):
    seen = set()
    refs = {}
    for kind, row in records:
        url = row['html_url']
        if not URL.fullmatch(url):
            raise ValueError('unexpected report URL')
        if url in seen:
            raise ValueError('duplicate page entry, retry collection')
        seen.add(url)
        body = row.get('body') or ''
        text = (row.get('title') or '') + '\n' + body
        digest = hashlib.sha256(text.encode()).hexdigest()
        for address, cue in mentions(text).items():
            refs.setdefault(address, []).append(dict(url=url, kind=kind, updated=row.get('updated_at'),
                                                       sha256=digest, boundary_word=cue))
    return validate(dict(version=1, repo=REPO, captured=captured, records=len(seen), references=refs))


def collect():
    for route in ('issues?state=all', 'issues/comments?', 'pulls/comments?'):
        endpoint = 'repos/' + REPO + '/' + route + ('&' if '=' in route else '') + 'per_page=100'
        raw = subprocess.check_output(['gh','api','--paginate','--slurp',endpoint])
        for page in json.loads(raw):
            for row in page:
                kind = ('comment' if 'comments' in route else
                        'pr' if 'pull_request' in row else 'issue')
                yield kind, row


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('output', type=Path)
    args = parser.parse_args()
    result = index(collect(), datetime.now(timezone.utc).isoformat())
    with args.output.open('x', encoding='utf8') as out:
        json.dump(result, out, sort_keys=True)
    print(result['records'], 'records,', len(result['references']), 'distinct address mentions')
