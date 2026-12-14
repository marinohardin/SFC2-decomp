import json
from pathlib import Path
import sqlite3
import tempfile
import unittest

import lane_records as lr
import paired_trial as pt

A, B = '0x00400001', '0x00400002'
BASE = '1'*40


class Records(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.state = Path(tmp.name).resolve()
        self.db = sqlite3.connect(':memory:')
        self.addCleanup(self.db.close)
        self.scope = dict(run='pilot',base=BASE,actor='codex',claim=1,lane='red',mode='native')

    def put(self,name,data):
        p = self.state/name
        p.parent.mkdir(exist_ok=True,parents=True)
        p.write_text(data,encoding='utf-8')
        return str(p)

    def import_state(self):
        return lr.ingest(self.db,self.scope,lr.native(self.state,'red'))

    def test_native(self):
        self.put('attempts.tsv',
                 'time\taddress\tname\tmodel\toutcome\tscore_before\tscore_after\tinput_tokens\t'
                 'output_tokens\tcache_read_tokens\tcache_write_tokens\tcost_usd\tturns\tseconds\n'
                 't\t0x00400001\tf\tfixture\tpartial\t12\t95.1\t0\t30\t\t\t0.12\t2\t17\n')
        self.put('nearmiss.tsv','address\tlabel\tdiffering\n0x00400001\tstructural\t3\n')
        self.put('queue.json',json.dumps(dict(entries=[dict(address=A,size=20)])))
        self.put('selection.json',json.dumps(dict(entries=[A])))
        self.put('lists/red/difficult_functions.tsv','address\treason\n0x00400001\ttiers\n')
        self.put('lists/red/revisit_functions.tsv','address\tnote\n0x00400002\tprior\n')
        self.put('lists/red/nearmiss_labels.tsv','address\tlabel\n0x00400001\tstack\n')
        self.put('header_requests.txt','sample.h\n')
        self.put('standins.tsv','one\ttwo\tthree\n')
        for suffix in ('prompt.md','claude.json','before.json','after.json'):
            self.put('attempts/0x00400001-20260101T000000.'+suffix,'sensitive sample')
        added = self.import_state()['added']
        self.assertEqual(added['artifact'],4)
        for kind in ('queue','selection','header','standin','near','labels','difficult','revisit'):
            self.assertEqual(added[kind],1)
        self.assertEqual(sum(self.import_state()['added'].values()),0)
        self.assertNotIn('sensitive sample',''.join(self.db.iterdump()))
        self.assertFalse(lr.lookup(self.db,'2'*40,A))
        saved = json.loads(self.db.execute('SELECT payload FROM attempts').fetchone()[0])
        self.assertEqual([saved[k] for k in lr.FIELDS[5:]], [12,95.1,0,30,None,None,.12,2,17])

    def test_shared(self):
        with self.assertRaises(ValueError):
            lr.validate(dict(self.scope,mode='shared'))
        scope = dict(self.scope,mode='shared',actor='unknown',lane='shared',claim=0)
        lr.ingest(self.db,scope,[('shared','0',dict(address=A))])
        self.assertEqual(self.db.execute('SELECT count(*) FROM attempts').fetchone()[0],0)

    def test_history(self):
        data = list(lr.historical([dict(address='00400001',attempts=3,status='hold',reason='missing'),
                                   dict(address=B,status='untried')]))
        self.assertEqual(len(data),2)
        self.assertEqual(data[0][2]['unobserved'],3)
        self.assertEqual(data[0][2]['reason'],'missing')
        self.assertIsNone(data[1][2]['trials'])

    def test_manual(self):
        out = self.put('out.json',json.dumps(dict(exit=1,results=[dict(address=A,score=100,exact=True)])))
        record = dict(id='a',address=A,files=dict(after=out),outcome='hold',integration='failed')
        item = lr.manual(record)
        self.assertTrue(item[2]['exact'])
        self.assertEqual(item[2]['after_exit'],1)
        self.assertIsNone(item[2]['seconds'])
        self.assertNotIn(out,json.dumps(item))
        with self.assertRaises(ValueError):
            lr.manual(dict(record,score_after=97))
        with self.assertRaises(ValueError):
            lr.manual(dict(record,turns=-1))

    def test_conflicts(self):
        scope = dict(self.scope,mode='manual')
        a = dict(id='abc',address=A,outcome='partial',score_after=90)
        lr.ingest(self.db,scope,[lr.manual(a)])
        report = lr.ingest(self.db,scope,[lr.manual(dict(a,score_after=91))])
        self.assertEqual(report['conflicts'],1)
        self.assertEqual(self.db.execute('SELECT count(*) FROM attempts').fetchone()[0],0)
        rows = lr.lookup(self.db,BASE,A)
        self.assertEqual(len(rows),2)
        self.assertTrue(all(row['conflict'] for row in rows))
        with self.assertRaises(ValueError):
            lr.ingest(self.db,dict(scope,claim=2),[lr.manual(a)])

    def test_atomic(self):
        self.put('attempts.tsv','bad\tfields\n')
        with self.assertRaises(ValueError):
            self.import_state()
        self.assertEqual(self.db.execute('SELECT count(*) FROM runs').fetchone()[0],0)
        with self.assertRaises(ValueError):
            lr.normalize(dict(address=A,outcome='partial',seconds='nan'))

    def test_refuse_foreign_db(self):
        self.db.execute('CREATE TABLE private(x)')
        with self.assertRaises(ValueError):
            self.import_state()


class Comparison(unittest.TestCase):
    def setUp(self):
        self.pair = dict(batch='one',stratum='difficult',units=[
            dict(unit='a',targets={A:50}),dict(unit='b',targets={B:30})])
        self.plan = pt.assign([self.pair],4)

    def test_denominators(self):
        m = dict(operator_seconds=600,worker_seconds=1200,logging_seconds=60,
                 compiler_attempts=2,repeats=0,outcomes={A:'exact'})
        results = dict(plan=pt.seal(self.plan),units=dict(a=m))
        report = pt.summarize(self.plan,results)['total']
        a,b = [report[i['arm']] for i in self.plan['assignments']]
        self.assertEqual(a['exact_bytes_per_effort_hour'],100)
        self.assertEqual(b['unknown'],1)
        self.assertIsNone(b['exact_bytes_per_effort_hour'])
        self.assertIsNone(b['compiler_attempts'])
        self.assertEqual(set(report),{'assisted','native'})

    def test_scope(self):
        with self.assertRaises(ValueError):
            pt.assign([self.pair,self.pair],4)
        with self.assertRaises(ValueError):
            pt.summarize(self.plan,dict(plan='wrong',units={}))
        with self.assertRaises(ValueError):
            pt.summarize(self.plan,dict(plan=pt.seal(self.plan),units=dict(a=dict(outcomes={B:'exact'}))))
