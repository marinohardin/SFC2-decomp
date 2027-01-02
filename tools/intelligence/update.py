"""Refresh from the current trusted checkout. Offline unless --github is set."""
import argparse
from datetime import datetime, timezone
import json
from pathlib import Path
import subprocess
import sys

from calls import digest


def run(script,*args):
    subprocess.run([sys.executable,'-B',str(Path(__file__).with_name(script)),*map(str,args)],check=True)


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('private',type=Path,help='private output folder outside checkout and package')
    p.add_argument('--exe',type=Path,help='optional installed game executable for GNU objdump')
    for key in ('history','sdk','builds','discussions','decisions'):
        p.add_argument('--'+key,type=Path)
    p.add_argument('--github',action='store_true',help='explicit authenticated issue reads')
    p.add_argument('--comments',action='store_true',help='explicit authenticated comment metadata reads')
    p.add_argument('--reindex',action='store_true')
    p.add_argument('--review',action='append',type=Path,default=[],
                   help='record a private review snapshot or owner event after refresh, in order')
    p.add_argument('--observe',action='store_true',help='collect existing trusted local lane outputs')
    a = p.parse_args()
    folder = a.private.resolve()
    for root in (Path.cwd().resolve(),Path(__file__).resolve().parent):
        if root==folder or root in folder.parents:
            p.error('private folder must be outside checkout and package')
    folder.mkdir(parents=True,exist_ok=True)
    db = folder/'intelligence.sqlite'
    stamp = datetime.now(timezone.utc).strftime('%Y%m%dT%H%M%S%fZ')
    catalog = Path('ghidra/exports/functions.csv')
    if not catalog.is_file():
        p.error('run from trusted SFC2 checkout root')
    options = []
    if a.comments:
        if a.discussions:
            p.error('choose --comments or --discussions, not both')
        a.discussions=folder/('discussions-'+stamp+'.json')
        run('discussion.py',a.discussions)
    if a.exe:
        graph = folder/('calls-v2-'+digest(catalog)+'-'+digest(a.exe)+'.json')
        if not graph.exists():
            run('calls.py',catalog,a.exe,graph)
        options.extend(['--calls',graph])
    if a.github:
        issues = folder/('issues-'+stamp+'.json')
        run('snapshot.py',issues)
        options.extend(['--issues',issues])
    for key in ('history','sdk','builds','discussions','decisions'):
        if getattr(a,key):
            options.extend(['--'+key,getattr(a,key)])
    if a.reindex:
        options.append('--reindex')
    run('ledger.py',db,*options)
    for path in a.review:
        run('review.py',db,path)
    if a.observe:
        run('passive.py',folder)
    run('report.py',db,'--dashboard',folder/'Dashboard.md')
    run('report.py',db)


if __name__=='__main__':
    main()
