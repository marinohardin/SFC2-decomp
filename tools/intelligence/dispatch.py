"""Optional offline receiver hints. The output never contains instruction text."""
import argparse
import json
from pathlib import Path
import re
import sqlite3
import subprocess

from calls import RETAIL, digest


def index_key(db):
    meta=dict(db.execute("SELECT name,value FROM meta"))
    if not all(meta.get(k) for k in ('base','graph','catalog','decoder')):
        raise ValueError('refresh a complete call graph first')
    return {k:meta[k] for k in ('base','graph','catalog','decoder')}


def scan(lines, expected):
    """Narrow straight-line pattern only. A skipped site is not a negative finding."""
    seen=set()
    hits=[]
    receiver=None
    register=None
    pushes=0
    for line in lines:
        m=re.match(r'^\s*([0-9a-fA-F]+):\s+(\S+)\s*(.*)',line)
        if not m:
            continue
        addr,op,args=int(m[1],16),m[2],m[3].strip()
        if addr in expected and op=='call':
            seen.add(addr)
            ptr=re.fullmatch(r'DWORD PTR \[(e(?:ax|bx|dx|si|di|bp))(?:\+0x([0-9a-f]+))?\]',args)
            if receiver and ptr and register==ptr[1]:
                offset=int(ptr[2] or '0',16)
                if offset%4==0 and expected[addr]==offset:
                    hits.append((addr,receiver,offset//4,pushes))
        load=re.fullmatch(r'ecx,DWORD PTR ds:0x([0-9a-f]+)',args)
        table=re.fullmatch(r'(e(?:ax|bx|dx|si|di|bp)),DWORD PTR \[ecx\]',args)
        if op=='mov' and load:
            receiver=int(load[1],16)
            register=None
            pushes=0
        elif op=='mov' and table:
            register=table[1]
        elif op=='push':
            pushes+=1
        elif op in ('cmp','test','nop'):
            continue
        elif op in ('mov','lea','xor','and','or','add','sub','inc','dec','movzx','movsx'):
            dest=args.split(',')[0]
            if not re.fullmatch('e(ax|bx|cx|dx|si|di|bp)',dest) or dest in ('ecx',register):
                receiver=register=None
        else:
            receiver=register=None
    return hits,sorted(set(expected)-seen)


def expected_sites(db):
    sites={}
    for a,size,site,offset,n in db.execute("""SELECT p.address,p.size,c.site,
        min(CASE WHEN r.kind='dispatch displacement' THEN r.value END),count(r.kind)
        FROM pending p JOIN calls c ON c.caller=p.address LEFT JOIN references_v2 r
        ON r.caller=c.caller AND r.site=c.site AND r.kind IN ('dispatch displacement','pointer')
        WHERE p.size>=256 AND c.target IS NULL GROUP BY p.address,c.site ORDER BY p.address,c.site"""):
        sites.setdefault((a,size),{})[site]=offset if n==1 else None
    return sites


def extract(db,exe):
    key=index_key(db)
    if digest(exe)!=RETAIL:
        raise ValueError('unexpected executable hash')
    sites=expected_sites(db)
    hits=[]
    missing=[]
    for (a,size),expected in sites.items():
        lines=subprocess.check_output(['objdump','-d','-Mintel','--no-show-raw-insn',
            '--start-address='+hex(a),'--stop-address='+hex(a+size),str(exe)],text=True)
        found,gaps=scan(lines.splitlines(),expected)
        hits.extend([a,*h] for h in found)
        missing.extend([a,site] for site in gaps)
    if digest(exe)!=RETAIL:
        raise ValueError('input changed')
    return dict(key=key,retail=RETAIL,decoder=subprocess.check_output(
        ['objdump','--version'],text=True).splitlines()[0],sites=sum(map(len,sites.values())),
        missing=missing,hits=hits)


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    for arg in ('database','exe','output'):
        parser.add_argument(arg,type=Path)
    args=parser.parse_args()
    db=sqlite3.connect(args.database.resolve().as_uri()+'?mode=ro',uri=True)
    db.execute('BEGIN')
    data=extract(db,args.exe)
    with args.output.open('x',encoding='utf8') as f:
        json.dump(data,f)
    print(data['sites'],'attributions,',len(data['hits']),'hints,',len(data['missing']),'unconfirmed')
