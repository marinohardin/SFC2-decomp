import sqlite3
import unittest
from unittest.mock import patch

import published as p

A = 0x00400011
HEAD = 'a'*40
SOURCE = 'b'*40
HEADER = b'address\tname\tunit\tlabel\tscore\tdiffering\twrong_refs\twaits\n'
ROW = b'0x00400011\texample\ta.cpp\tstack\t97.500\t4\t0\t\n'


class Published(unittest.TestCase):
    def setUp(self):
        self.db = sqlite3.connect(':memory:')
        self.addCleanup(self.db.close)
        self.db.executescript("""
            CREATE TABLE catalog(address INTEGER,score REAL,exact INTEGER);
            CREATE TABLE includes(unit TEXT,file TEXT);
            INSERT INTO includes VALUES('a.cpp','a.h');""")
        self.db.execute('INSERT INTO catalog VALUES(?,97.5,0)',(A,))

    def refresh(self, changed=()):
        info = SOURCE,'d'*64,set(changed),p.parse(HEADER+ROW)
        with patch.object(p,'snapshot',return_value=info):
            p.refresh(self.db,HEAD)
        return p.read(self.db,HEAD)

    def test_ordinary_refresh(self):
        first = self.refresh()
        self.assertEqual(self.refresh(),first)
        self.assertEqual(first[A]['publication'],SOURCE)
        self.assertEqual(first[A]['base'],HEAD)
        self.assertEqual(first[A]['review'],[])
        self.assertEqual(p.read(self.db,SOURCE),{})
        hints = p.combine({},first,[A])
        self.assertTrue(hints[A]['published_preferred'])
        self.assertNotIn('builds',hints[A])

    def test_absent_or_removed(self):
        self.assertEqual(p.read(self.db,HEAD),{})
        self.refresh()
        with patch.object(p,'snapshot',return_value=None):
            p.refresh(self.db,HEAD)
        self.assertFalse(p.read(self.db,HEAD))

    def test_review_flags(self):
        self.assertTrue(self.refresh(['op/a.h'])[A]['review'])
        self.assertTrue(self.refresh(['op/a.cpp'])[A]['review'])
        self.assertTrue(self.refresh(['harness/lib/nearmiss.py'])[A]['review'])
        self.assertFalse(self.refresh(['op/b.cpp'])[A]['review'])
        self.db.execute('UPDATE catalog SET exact=1')
        self.assertTrue(self.refresh()[A]['review'])
        self.db.execute('DELETE FROM catalog')
        self.assertTrue(self.refresh()[A]['review'])

    def test_unit_change(self):
        old = b'unit\tlast\na.cpp\t1\nb.cpp\t2\n'
        new = b'unit\tlast\na.cpp\t1\nc.cpp\t2\n'
        self.assertEqual(p.unit_changes(old,new),{'op/b.cpp','op/c.cpp'})

    def test_malformed(self):
        for bad in (HEADER+ROW+ROW,HEADER+ROW.replace(b'97.500',b'nan'),
                    HEADER+ROW.replace(b'\t4\t',b'\t-1\t'),b'address\n'):
            with self.assertRaises(ValueError):
                p.parse(bad)

    def test_disagreement(self):
        build = dict(score=95,exact=False,failed=False,stale=False,label='stack')
        hints = p.combine({A:dict(builds=[build])},self.refresh(),[A])
        self.assertTrue(hints[A]['local_disagreement'])
        self.assertFalse(hints[A]['published_preferred'])
        self.assertEqual(hints[A]['builds'][0]['score'],95)
        self.assertEqual(hints[A]['published']['score'],97.5)
        build['stale'] = True
        self.assertTrue(p.combine(hints,self.refresh(),[A])[A]['published_preferred'])

    def test_fallback(self):
        item = self.refresh()[A]
        row = dict(key='key',stamp=10,exact=False,failed=False,unit='a.cpp',
                   differing=4,wrong_refs=0,score=97.5)
        self.assertTrue(p.reusable(item,row,9))
        self.assertFalse(p.reusable(item,row,11))
        self.assertFalse(p.reusable(dict(item,review=['changed']),row,9))
        for k,v in [('key',None),('failed',True),('unit','b.cpp'),('score',92),
                    ('differing',6),('wrong_refs',1),('exact',True)]:
            self.assertFalse(p.reusable(item,dict(row,**{k:v}),9))
