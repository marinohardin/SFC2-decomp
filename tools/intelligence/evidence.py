"""Evidence index. Keep each source separate, including disagreement and missing identity."""
import csv
import hashlib
import json
from pathlib import Path
import re
import subprocess

def number(raw):
    s = (raw or '').strip()
    return int(s,16) if re.fullmatch(r'(?:0x)?[\da-fA-F]{6,8}',s) else None


def policy(path):
    if 'ServerPlatform' in path or '2500' in path:
        return 'other binary, no address join'
    if path.endswith(('install_manifest.tsv','_strings.txt','retail_hashes.sha256')):
        return 'inventory only'
    if path.endswith(('_matches.tsv',)) and 'sdklib_' in path:
        return 'sdk table'
    if path.endswith(('timings.tsv','sdk_libs_prepared.tsv')):
        return 'inventory only'
    if path.endswith(('.csv','.tsv')):
        return 'rows'
    if path.startswith('toolchain/calibration/') or path=='harness/units.json':
        return 'configuration'
    return 'inventory only'


def records(path,mode):
    if mode=='configuration':
        data=json.loads(Path(path).read_bytes())
        if path=='harness/units.json':
            for i,(unit,config) in enumerate(data['units'].items(),1):
                yield i,None,unit,dict(config,profile_settings=data['profiles'].get(config.get('profile')))
        else:
            yield 1,None,data.get('variant'),data
    if mode not in ('rows','sdk table'):
        return
    with open(path,encoding='utf-8-sig',newline='') as stream:
        reader=csv.reader(stream,delimiter=',' if path.endswith('.csv') else '\t')
        fields = ['address','size','mangled_name'] if mode=='sdk table' else None
        for values in reader:
            if not values or values[0].startswith('#'):
                continue
            if fields is None:
                fields=values
                continue
            if path.endswith('_sdklib_withheld.tsv') and len(values)==len(fields)-1 and fields[-1]=='claimed_functions':
                values.append(None)
            if len(fields)!=len(values):
                raise ValueError(f'{path} row {reader.line_num} field mismatch')
            data=dict(zip(fields,values))
            key=next((k for k in ('address','function_address','funclet','first_function','first','start','vftable','function')
                      if k in data),None)
            address=number(data.get(key))
            subject=data.get('class') or data.get('unit') or data.get('symbol') or data.get('name')
            if 'string' in data:
                data['string_sha256']=hashlib.sha256(data.pop('string').encode()).hexdigest()
            yield reader.line_num,address,subject,data


def layout_hints(path,text):
    owner=None
    depth=0
    for line,s in enumerate(text.splitlines(),1):
        code=s.split('//',1)[0].strip()
        match=re.search(r'\b(?:class|struct)\s+(\w+)\s*(?:[:{]|$)',code)
        if match and not owner:
            owner=match[1]
            depth=0
        if owner:
            depth+=code.count('{')-code.count('}')
            field=re.search(r'\b((?:field_|m_?)(?:0x)?([a-fA-F0-9]{2,8}))\s*(?:\[[^]]+\])?;',code)
            if field and depth==1 and '(' not in code:
                yield (path,line,owner,'offset',field[1],int(field[2],16),'hex naming convention only')
            if depth<=0 and '}' in code:
                owner=None
        size=re.search(r'sizeof\s*\(\s*([\w:]+)\s*\)\s*==\s*(0x[\da-fA-F]+|\d+)\b',code)
        if size:
            yield (path,line,size[1],'size',size[1],int(size[2],0),'source assertion, not evaluated')
        offset=re.search(r'offsetof\s*\(\s*([\w:]+)\s*,\s*(\w+)\s*\)\s*==\s*(0x[\da-fA-F]+|\d+)',code)
        if offset:
            yield (path,line,offset[1],'offsetof',offset[2],int(offset[3],0),'source assertion, not evaluated')


def index(db,base):
    paths=subprocess.check_output(['git','ls-files','-z','analysis','ghidra','op','toolchain/calibration/results',
                  'harness/units.json','harness/lib','tools','scripts','docs','CONTRIBUTING.md','AGENTS.md']).decode().split('\0')
    previous=dict(db.execute('SELECT path,sha FROM source_files'))
    db.execute('DELETE FROM observations')
    db.execute('DELETE FROM inputs')
    db.execute('DELETE FROM layout')
    db.execute('DELETE FROM source_files')
    for path in paths:
        if not path:
            continue
        source=path.startswith('op/') and path.lower().endswith(('.h','.cpp','.inl','.hpp','.cc','.c'))
        raw=Path(path).read_bytes()
        sha=hashlib.sha256(raw).hexdigest()
        prior=previous.pop(path,None)
        if prior and prior!=sha:
            db.execute('INSERT INTO refresh_delta VALUES(?,?,?,?)',(base,path,prior,sha))
        db.execute('INSERT INTO source_files VALUES(?,?)',(path,sha))
        if source:
            if not path.startswith('op/port/'):
                db.executemany('INSERT INTO layout VALUES(?,?,?,?,?,?,?)',layout_hints(path,raw.decode('latin1')))
            continue
        mode=policy(path)
        start=db.total_changes
        db.executemany('INSERT INTO observations VALUES(?,?,?,?,?)',
            ((path,i,a,k,json.dumps(v,ensure_ascii=True)) for i,a,k,v in records(path,mode)))
        db.execute('INSERT INTO inputs VALUES(?,?,?,?)',(path,sha,mode,db.total_changes-start))
    for path,prior in previous.items():
        db.execute('INSERT INTO refresh_delta VALUES(?,?,?,NULL)',(base,path,prior))


def optional(db,path,kind):
    data=json.loads(path.read_bytes())
    if data['kind']!=kind or data.get('skipped'):
        raise ValueError('invalid or incomplete optional input '+kind)
    if kind=='sdk':
        db.execute('DELETE FROM sdk_files')
        db.execute('DELETE FROM sdk_names')
        for f,sha,items in data['rows']:
            db.execute('INSERT INTO sdk_files VALUES(?,?)',(f,sha))
            db.executemany('INSERT INTO sdk_names VALUES(?,?,?,?)',((f,*item) for item in items))
    elif kind=='builds':
        db.executemany('INSERT OR IGNORE INTO builds VALUES(?,?,?,?,?,?,?,?,?,?)',data['rows'])
    elif kind=='discussions':
        db.executemany('INSERT OR REPLACE INTO discussions VALUES(?,?,?,?,?,?,?)',data['rows'])
    elif kind=='decisions':
        for item in data['rows']:
            prior=db.execute('SELECT * FROM decisions WHERE id=? AND version=?',item[:2]).fetchone()
            if prior and list(prior)!=item:
                raise ValueError('decision revision must be immutable')
            db.execute('INSERT OR IGNORE INTO decisions VALUES(?,?,?,?,?,?,?)',item)
