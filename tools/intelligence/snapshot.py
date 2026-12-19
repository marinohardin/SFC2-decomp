"""Explicit read-only refresh of upstream issue metadata with authenticated gh."""
import argparse
import json
from pathlib import Path
import subprocess


def normalize(item):
    labels = [l['name'] for l in item['labels']]
    return dict(number=item['number'], title=item['title'], state=item['state'],
                updated_at=item['updated_at'], closed_at=item['closed_at'],
                author=item['user']['login'], labels=labels, pr='pull_request' in item,
                merged_at=item.get('pull_request',{}).get('merged_at'),
                body=(item['body'] or '') if {'claim','reserved'}.intersection(labels) else '')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('output',type=Path)
    args = parser.parse_args()
    pages = json.loads(subprocess.check_output(['gh','api','--paginate','--slurp',
        'repos/marinohardin/SFC2-decomp/issues?state=all&per_page=100']))
    items = [normalize(item) for page in pages for item in page]
    if not items or len({i['number'] for i in items}) != len(items):
        raise ValueError('missing or overlapping pages, repeat the read')
    with args.output.open('x',encoding='utf-8') as fp:
        json.dump(items,fp)
    print(len(items),'issues and pull requests')


if __name__ == '__main__':
    main()
