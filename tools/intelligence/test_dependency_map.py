"""Synthetic coverage for the large-function study."""
import sqlite3
import unittest

from calls import RETAIL
from dependency_map import mapping, validate
from dispatch import expected_sites, index_key, scan
from header_study import compare, cautions
from ledger import migrate


class Dependencies(unittest.TestCase):
    def setUp(self):
        self.db=d=sqlite3.connect(':memory:')
        self.addCleanup(d.close)
        migrate(d)
        d.executemany('INSERT INTO meta VALUES(?,?)',
                      [('base','a'*40),('graph','g'),('decoder','tool'),('catalog','c')])
        d.executemany("""INSERT INTO catalog(address,size,unit,class,kind,library,exact,boundary)
                      VALUES(?,?,?,'Panel','function',0,0,0)""",
                      [(16,256,'a.cpp'),(512,300,'b.cpp'),(900,255,'c.cpp'),(1200,4,'else.cpp')])
        d.execute("UPDATE catalog SET symbol='?fn_000004b0@Other@@QAEJXZ' WHERE address=1200")
        d.execute("INSERT INTO types VALUES('Panel','Panel','else.cpp','')")
        d.executemany('INSERT INTO calls VALUES(?,?,?)',
                      [(16,17,1200),(16,18,1200),(512,513,1200),(16,20,None),(512,515,None)])
        d.execute("INSERT INTO references_v2 VALUES(16,20,'dispatch displacement',8)")
        d.execute("INSERT INTO references_v2 VALUES(512,515,'pointer',8)")
        self.scan=dict(key=index_key(d),retail=RETAIL,decoder='tool',sites=2,missing=[],hits=[[16,20,80,2,1]])

    def test_population_overlap_and_repeated_sites(self):
        m=mapping(self.db,self.scan)
        self.assertEqual(m['scope']['functions'],2)
        self.assertEqual(m['top20_union']['original_bytes'],556)
        self.assertEqual([(r['key'],r['additional_bytes']) for r in m['ranked']],
                         [('identity conflict 0x000004b0',556),('type else.cpp Panel',0)])
        self.assertEqual(m['functions'][0]['direct_sites'],2)
        self.assertEqual(m['functions'][0]['direct_targets'],[1200])
        self.assertEqual(m['functions'][1]['unresolved_sites'],[515])

    def test_no_scan_is_distinct_from_no_hits(self):
        m=mapping(self.db)
        self.assertFalse(m['scan']['loaded'])
        self.assertEqual(m['scan']['indirect_sites'],2)
        self.assertEqual(m['functions'][0]['unresolved_sites'],[20])

    def test_reject_invalid_receipts(self):
        for changes in [dict(key={}),dict(retail='wrong'),dict(decoder=''),dict(sites=1),
                        dict(hits=self.scan['hits']*2),dict(missing=[[16,20]]),
                        dict(hits=[[512,515,80,2,0]]),dict(hits=[[16,20,80,3,0]])]:
            with self.subTest(changes=changes),self.assertRaises(ValueError):
                validate(self.db,dict(self.scan,**changes))

    def test_ambiguous_reference(self):
        self.db.execute("INSERT INTO references_v2 VALUES(16,20,'pointer',8)")
        self.assertIsNone(expected_sites(self.db)[16,256][20])

    def test_requires_complete_metadata(self):
        self.db.execute("DELETE FROM meta WHERE name='graph'")
        with self.assertRaises(ValueError):
            mapping(self.db)

    def test_supporting_units_are_screened_too(self):
        data=dict(units={'a':dict(held=0,reserved=None,evidence='class')})
        self.assertEqual(cautions(data,{'a','b'},{}),
                         {'reservation or unknown':['a'],'unknown unit':['b']})

    def test_register_tracking(self):
        prefix=['1: mov ecx,DWORD PTR ds:0x50','2: mov eax,DWORD PTR [ecx]']
        final=['4: call DWORD PTR [eax+0x8]']
        self.assertEqual(scan(prefix+['3: push edi']+final,{4:8,6:8}),([(4,80,2,1)],[6]))
        for op in ['jne 4','mov ecx,edi','xor eax,eax','call edi','mov al,bl']:
            self.assertEqual(scan(prefix+['3: '+op]+final,{4:8}),([],[]))

    def test_planner_comparison_requires_same_unit_and_header(self):
        row=(16,256,'Panel','a.cpp','blocked','p.h',1,False)
        before=[('0x10',*row[1:])]
        target={16:dict(size=256,unit='a.cpp')}
        for unit,h,n in [('a.cpp','p.h',1),('b.cpp','p.h',0),('a.cpp','other.h',0)]:
            after=[('0x10',256,'Panel',unit,'workable',h,0,False)]
            self.assertEqual(len(compare('p.h',target,before,after)['gains']),n)
            self.assertFalse(compare('p.h',target,before,after*2)['gains'])
