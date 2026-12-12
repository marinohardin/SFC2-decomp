import sqlite3
import unittest
import research
import inspect_links


class Queue(unittest.TestCase):
    def setUp(self):
        self.db = sqlite3.connect(':memory:')
        self.addCleanup(self.db.close)
        self.db.executescript("""PRAGMA user_version=2; CREATE TABLE meta(name,value);
            INSERT INTO meta VALUES('base','one');""")
        research.init(self.db)
        self.do('queue',question='Which file?')
        self.do('take',seconds=10)

    def do(self,action,actor='writer',now=5,**kw):
        return research.act(self.db,'one','file',actor,action,now=now,**kw)

    def observe(self,value='a',kind='source',ref='file:1'):
        self.do('observe',field='path',value=value,kind=kind,ref=ref)

    def submit(self):
        self.do('submit',result='located',next='check')

    def accept(self,actor='reader'):
        self.do('accept',actor,reason='checked',next='monitor')

    def test_idempotent(self):
        research.init(self.db)
        self.do('queue',question='Which file?')
        self.assertEqual(len(research.status(self.db)['history']),2)
        with self.assertRaises(ValueError):
            self.do('queue',question='Other')

    def test_lease(self):
        with self.assertRaises(ValueError):
            self.do('take','second',14)
        self.do('take','second',15)
        with self.assertRaises(ValueError):
            self.do('release',now=16,reason='late')

    def test_stale(self):
        with self.db:
            self.db.execute("UPDATE meta SET value='two'")
        with self.assertRaises(ValueError):
            self.observe()
        self.assertEqual(research.status(self.db)['queue'][0]['stale'],1)

    def test_hypotheses(self):
        self.observe(kind='hypothesis')
        self.observe(kind='hypothesis',ref='file:2')
        with self.assertRaises(ValueError):
            self.submit()

    def test_independent(self):
        self.observe()
        self.submit()
        with self.assertRaises(ValueError):
            self.accept('WRITER')
        self.accept()
        self.do('reopen',reason='new data')
        self.assertEqual(len(research.status(self.db)['evidence']),1)

    def test_record_hold(self):
        self.observe(kind='record')
        self.submit()
        with self.assertRaises(ValueError):
            self.accept()
        self.do('hold','reader',reason='no direct evidence',next='check header')

    def test_disagreement(self):
        self.observe()
        self.observe('b')
        self.submit()
        with self.assertRaises(ValueError):
            self.accept()
        self.do('resolve','reader',a=1,b=2,chosen=2,reason='current file')
        self.accept()

    def test_cycle(self):
        for name in 'abc':
            self.observe(name)
        self.submit()
        for a,b,pick in [(1,2,1),(1,3,3),(2,3,2)]:
            self.do('resolve','reader',a=a,b=b,chosen=pick,reason='check')
        with self.assertRaises(ValueError):
            self.accept()

    def test_evidence_required(self):
        with self.assertRaises(ValueError):
            self.observe(ref=' ')
        self.assertEqual(research.status(self.db)['evidence'],[])

    def test_missing_edge(self):
        self.db.executescript("""CREATE TABLE catalog(address,unit,class,name,source,exact);
          CREATE TABLE types(name,file); CREATE TABLE calls(caller,target,site);
          INSERT INTO catalog VALUES(1,'a','x','a','x',0),(2,'b','y','b','y',0);""")
        with self.assertRaisesRegex(ValueError,'missing direct edge'):
            inspect_links.inspect(self.db,'.',[(1,2)])
