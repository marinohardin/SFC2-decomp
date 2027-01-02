"""Synthetic tests. No repository, binaries, accounts or network required."""
import json
from pathlib import Path
import sqlite3
import tempfile
import unittest

from ledger import SCHEMA, history
from report import impact, shortlist, address, dashboard, repairs
from screen import screen
from snapshot import normalize


class Ledger(unittest.TestCase):
    def setUp(self):
        self.db = sqlite3.connect(':memory:')
        self.addCleanup(self.db.close)
        self.db.row_factory = sqlite3.Row
        self.db.executescript(SCHEMA.read_text())
        self.db.executemany('INSERT INTO meta VALUES(?,?)',
            [('base','base1'),('issues','hash'),('issues_saved_utc','fixture'),
             ('decoder','test'),('audit','{}')])
        for a,u in [(16,'a.cpp'),(48,'b.cpp'),(80,'c.cpp')]:
            self.db.execute("INSERT INTO units VALUES(?,?,?,'class',0)",(u,a,a+15))
            self.db.execute("""INSERT INTO catalog(address,size,kind,library,unit,exact,
                 boundary,owner_rule,class) VALUES(?,16,'function',0,?,0,0,'class',?)""",
                 (a,u,'Z' if a==80 else None))
        self.db.execute("INSERT INTO types VALUES('Z','Z','c.cpp','[]')")
        self.db.executemany('INSERT INTO calls VALUES(?,?,?)',
                          [(16,16,48),(16,17,80),(16,18,80),(16,20,None),(48,50,80)])
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.path = Path(tmp.name)/'sample.json'
        self.fact = dict(id='example',cycle=1,base='base1',symbol='Z',status='waiting',
                         finding='test',source='test',trigger='change',next='review',
                         addresses=['10'],targets=['30'])
        self.claim = dict(number=1,rows=[dict(address='10',status='held',trial_count=2)])

    def add(self, **data):
        self.path.write_text(json.dumps(data),encoding='utf-8')
        history(self.db,self.path)

    def test_graph_deduplication(self):
        hits = impact(self.db,[48,80])
        self.assertEqual(len(hits),2)
        self.assertEqual(sum(i['size'] for i in hits),32)
        self.assertEqual(address(self.db,16)['indirect'],1)
        self.assertEqual(len(address(self.db,16)['risks']),1)

    def test_repair_impact(self):
        self.add(facts=[self.fact])
        by_reason = {r['reason']: r for r in repairs(self.db,10)}
        self.assertEqual(by_reason['c.cpp']['distinct_callers'],2)
        self.assertEqual(by_reason['example']['exposed_bytes'],16)
        self.db.execute("INSERT INTO includes VALUES('a.cpp','c.cpp')")
        self.assertEqual(len(address(self.db,16)['risks']),1)

    def test_failed_input_rolls_back(self):
        self.db.commit()
        with self.assertRaises(ValueError):
            with self.db:
                self.add(facts=[self.fact,dict(self.fact,finding='conflicting')])
        self.assertEqual(self.db.execute('SELECT count(*) FROM facts').fetchone()[0],0)

    def test_no_manual_approval_by_attempt(self):
        self.add(claims=[self.claim])
        row = address(self.db,16)['screening'][0]
        self.assertEqual(row['next_step'],'check prior stop')
        self.assertEqual(row['risk_targets'],1)

    def test_exclusions(self):
        for clause in ['library=1','exact=1','boundary=1']:
            with self.subTest(clause=clause):
                self.db.execute('SAVEPOINT test')
                self.db.execute('UPDATE catalog SET '+clause)
                self.assertEqual(impact(self.db,[48,80]),[])
                self.db.execute('ROLLBACK TO test')
                self.db.execute('RELEASE test')

    def test_reservation_on_part_of_unit(self):
        self.db.execute("INSERT INTO issues(number,state) VALUES(1,'open')")
        self.db.execute('INSERT INTO ranges VALUES(1,22,23)')
        self.assertEqual(len(shortlist(self.db,10)),2)
        self.db.execute("UPDATE issues SET state='closed'")
        self.assertEqual(len(shortlist(self.db,10)),3)

    def test_fact_revision_and_stale_base(self):
        self.add(facts=[self.fact])
        self.assertEqual(len(address(self.db,16)['risks']),2)
        self.db.execute("UPDATE meta SET value='base2' WHERE name='base'")
        self.assertEqual(address(self.db,16)['findings'][0]['decision'],'revalidate')
        self.assertEqual(len(address(self.db,16)['risks']),1)
        self.add(facts=[dict(self.fact,cycle=2,base='base2',status='resolved')])
        self.assertEqual(address(self.db,16)['screening'][0]['review_needed'],0)
        self.assertEqual(self.db.execute('SELECT count(*) FROM facts').fetchone()[0],2)

    def test_history_immutable(self):
        self.add(facts=[self.fact],claims=[self.claim])
        self.add(facts=[self.fact],claims=[self.claim])
        with self.assertRaises(ValueError):
            self.add(facts=[dict(self.fact,finding='rewritten')])
        self.claim['rows'][0]['trial_count']=0
        with self.assertRaises(ValueError):
            self.add(claims=[self.claim])

    def test_receipts(self):
        self.claim['rows'][0]['attempts']=[dict(receipt='one',score=5)]
        self.add(claims=[self.claim])
        self.claim['rows'][0]['attempts'][0]['score']=6
        with self.assertRaises(ValueError):
            self.add(claims=[self.claim])

    def test_screen(self):
        data = dict(base='base1',batches=[dict(name='test',items=[
            dict(unit='a.cpp',size=16,address='10',decision='unknown')])])
        self.assertEqual(screen(self.db,data,'test')['risk_bytes'],16)
        data['base']='other'
        with self.assertRaises(ValueError):
            screen(self.db,data,'test')

    def test_note_no_private_text(self):
        self.add(facts=[dict(self.fact,finding='private detail')])
        self.assertNotIn('private detail',dashboard(self.db))
        self.db.execute("DELETE FROM meta WHERE name='issues_saved_utc' OR name='issues'")
        self.assertIn('Unavailable',dashboard(self.db))

    def test_snapshot(self):
        item = dict(number=1,state='open',updated_at='today',closed_at=None,title='test',
                    labels=[],body='not retained',user={'login':'sample'})
        self.assertEqual(normalize(item)['body'],'')
        item['labels']=[dict(name='claim')]
        self.assertEqual(normalize(item)['body'],item['body'])


if __name__=='__main__':
    unittest.main()
