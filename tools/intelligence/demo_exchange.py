"""Offline integration demonstration. Only temporary synthetic repositories are written."""
import os
from pathlib import Path
import subprocess
import tempfile
import exchange as x
from test_exchange import ledger, example


def run(root):
    env={k:v for k,v in os.environ.items() if not k.upper().startswith('GIT_')}
    env.update(GIT_CONFIG_NOSYSTEM='1',GIT_CONFIG_GLOBAL=os.devnull,
               GIT_ALLOW_PROTOCOL='file',GIT_TERMINAL_PROMPT='0')
    def git(repo,*args):
        subprocess.run(['git','-C',str(repo),'-c','user.name=Example',
                        '-c','user.email=example.invalid','-c','core.autocrlf=false',
                        '-c','core.hooksPath='+str(root/'no-hooks'),*args],
                       check=True,env=env,stdout=subprocess.PIPE)

    def commit(repo,r):
        key=x.encode(r)[0]
        x.export(repo,r,key)
        git(repo,'add','--','sfc2-records-v1/'+key+'.json')
        git(repo,'commit','-qm','Synthetic observation')
        return key

    a,b=root/'first',root/'second'
    git(root,'init','-q','-b','trial',str(a))
    git(a,'commit','-qm','Empty start','--allow-empty')
    git(root,'clone','-q','--no-local',str(a),str(b))
    first,second=ledger(),ledger()
    try:
        one=commit(a,example())
        two=commit(b,example('two',author='peer'))
        x.check(x.sync(first,a)==1 and x.sync(second,b)==1,'initial import')
        git(b,'fetch','-q','origin')
        git(b,'merge','-q','--no-edit','origin/trial')
        x.check(x.sync(second,b)==1 and len(x.report(second)['conflicts'])==1,'conflict')
        print('Two independent submissions. One disagreement after merge.')
        commit(b,example('two',author='reviewer',replaces=sorted([one,two]),
                         reason='Synthetic source checked again'))
        git(a,'fetch','-q',str(b),'trial')
        git(a,'merge','-q','--ff-only','FETCH_HEAD')
        x.check(x.sync(first,a)==2 and x.sync(second,b)==1,'incremental import')
        result=x.report(first)
        x.check(result==x.report(second) and result['total']==3 and not result['conflicts']
                and len(result['heads'])==1 and result['heads'][0]['record']['value']=='two',
                'different results')
        x.check(x.sync(second,b)==0,'repeat import')
        print('Both ledgers agree. Three records retained, one active, zero repeat imports.')
        (a/'sfc2-records-v1'/(one+'.json')).write_bytes(b'{}')
        x.check(x.sync(first,a)==0,'uncommitted change imported')
        git(a,'commit','-qam','Synthetic invalid edit')
        try:
            x.sync(first,a)
        except ValueError as exc:
            x.check(str(exc)=='changed record' and x.report(first)==result,'rollback failed')
        else:
            raise ValueError('edit was accepted')
        print('Uncommitted edit ignored. Committed rewrite rejected. Prior state intact.')
    finally:
        first.close()
        second.close()


if __name__=='__main__':
    with tempfile.TemporaryDirectory() as tmp:
        run(Path(tmp))
