import sqlite3
import unittest
import tempfile
from pathlib import Path
from unittest.mock import patch
import exchange as x
import research


def ledger():
    db=sqlite3.connect(':memory:')
    db.executescript("""PRAGMA application_id=1397113650; PRAGMA user_version=2;
        CREATE TABLE meta(name,value);""")
    db.execute('INSERT INTO meta VALUES(?,?)',('base','a'*40))
    db.commit()
    x.init(db)
    return db


def example(value='one',**kw):
    r=dict(schema=x.VERSION,base='a'*40,topic='example',field='location',
           value=value,kind='source',ref='sample.h line 8',author='analyst',replaces=[],reason='')
    return dict(r,**kw)


class Exchange(unittest.TestCase):
    def setUp(self):
        self.db=ledger()
        self.addCleanup(self.db.close)
        self.a=x.encode(example())
        self.b=x.encode(example('two',author='peer'))

    def test_idempotent(self):
        x.ingest(self.db,'one',dict([self.a]))
        x.init(self.db)
        self.assertEqual(x.ingest(self.db,'two',dict([self.a])),0)
        self.assertEqual(x.report(self.db)['total'],1)

    def test_correction_order(self):
        c=x.encode(example('three',replaces=sorted([self.a[0],self.b[0]]),reason='checked'))
        x.ingest(self.db,'tip',dict([c,self.b,self.a]))
        result=x.report(self.db)
        self.assertEqual(len(result['heads']),1)
        self.assertEqual(result['total'],3)
        self.assertEqual(result['conflicts'],[])

    def test_parallel_corrections(self):
        records=[self.a]+[x.encode(example(v,replaces=[self.a[0]],reason='checked')) for v in 'xy']
        x.ingest(self.db,'tip',dict(records))
        self.assertEqual(x.report(self.db)['conflicts'][0]['heads'],2)

    def test_same_value(self):
        x.ingest(self.db,'tip',dict([self.a,x.encode(example(author='peer'))]))
        self.assertFalse(x.report(self.db)['conflicts'])

    def test_stale(self):
        x.ingest(self.db,'tip',dict([self.a]))
        self.db.execute("UPDATE meta SET value='new'")
        self.assertTrue(x.report(self.db)['heads'][0]['stale'])

    def test_invalid_parent_rollback(self):
        for r in (example(base='b'*40),example(field='different'),example(topic='elsewhere')):
            r.update(replaces=[self.a[0]],reason='checked')
            with self.assertRaises(ValueError):
                x.ingest(self.db,'tip',dict([self.a,x.encode(r)]))
        with self.assertRaises(ValueError):
            x.ingest(self.db,'tip',dict([x.encode(example(replaces=['f'*64],reason='checked'))]))
        self.assertEqual(x.report(self.db)['total'],0)

    def test_no_rewrite(self):
        x.ingest(self.db,'one',dict([self.a]))
        for bad in ({},{self.a[0]:self.b[1]}):
            with self.assertRaises(ValueError):
                x.ingest(self.db,'two',bad)
        self.assertEqual(x.report(self.db)['tip'],'one')

    def test_invalid(self):
        for r in (example(ref='/home'+'/example/path'),example(extra='bad'),example(base='BAD'),
                  example(reason='no parent'),example(kind='accepted'),example('secret'),
                  example('x'*513),example(author='a\nb')):
            with self.assertRaises(ValueError):
                x.encode(r)
        with self.assertRaises(ValueError):
            x.parse(b'{"a":1,"a":2}')
        with self.assertRaises(ValueError):
            x.ingest(self.db,'tip',{self.a[0]:self.a[1]+b' '})

    def test_export(self):
        with tempfile.TemporaryDirectory() as tmp,patch.object(x,'store_path',return_value=Path(tmp).resolve()):
            with self.assertRaises(ValueError):
                x.export(Path(tmp),example('changed'),self.a[0])
            x.export(Path(tmp),example(),self.a[0])
            with self.assertRaises(FileExistsError):
                x.export(Path(tmp),example(),self.a[0])

    def test_draft(self):
        research.init(self.db)
        def do(action,actor='writer',**kw):
            research.act(self.db,'a'*40,'internal',actor,action,now=1,**kw)
        do('queue',question='where')
        do('take')
        do('observe',field='path',value='one',kind='source',ref='private notes')
        do('submit',result='found',next='review')
        args=(self.db,1,'analyst','example','location','sample.h line 8')
        with self.assertRaises(ValueError):
            x.draft(*args)
        do('accept','peer',reason='verified',next='watch')
        self.assertEqual(x.draft(*args),example())

    def test_git_entry(self):
        for line in (b'120000 blob abc 9\tsfc2-records-v1/link.json\0',
                     b'100644 blob abc 99999\tsfc2-records-v1/'+b'a'*64+b'.json\0'):
            with patch.object(x,'store_path'),patch.object(x,'git',side_effect=[b'tip',line]):
                with self.assertRaises(ValueError):
                    x.sync(self.db,Path('.'))
