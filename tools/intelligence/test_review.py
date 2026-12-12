"""Synthetic review, coverage and planning regression cases."""
import hashlib
import sqlite3
import unittest

from ledger import migrate
from review import bands, owner_event, profile, save, snapshots, unit_coverage
from screen import screen


class Review(unittest.TestCase):
    def setUp(self):
        d=self.d=sqlite3.connect(':memory:')
        self.addCleanup(d.close)
        migrate(d)
        self.base='a'*40
        self.head='b'*40
        d.executemany('INSERT INTO meta VALUES(?,?)',
                      [('base',self.base),('graph','g'),('decoder','tool'),('issues','snapshot'),
                       ('issues_saved_utc','old')])
        d.execute("""INSERT INTO catalog(address,size,unit,class,kind,library,exact,boundary)
                     VALUES(16,300,'a.cpp','Allocation','function',0,0,0)""")
        d.execute("INSERT INTO outcomes VALUES(1,16,'exact',1)")
        d.execute("INSERT INTO attempts VALUES(1,16,1,100,1,NULL,NULL,'first')")
        d.executemany('INSERT INTO calls VALUES(16,?,?)',[(17,40),(18,40),(19,None),(20,None),(21,None)])
        d.executemany('INSERT INTO references_v2 VALUES(16,?,?,?)',
                      [(19,'dispatch displacement',8),(20,'dispatch displacement',8)])
        d.commit()
        self.dep=dict(receiver='global1',slot=2,declaration='panel.h',arguments='one',
                      result='unknown',confidence='conflict',reference='decl line 6')
        self.row=dict(address='0x00000010',unit='a.cpp',size=300,status='exact',trials=1,
                      receiver='State',evidence='caller passes state',category='examined',
                      gates=dict(strict=True,process=True,integration=True,submitted=True),
                      dependencies=[dict(self.dep,site='0x00000013'),dict(self.dep,site='0x00000014')])
        self.data=dict(claim=1,base=self.base,head=self.head,graph='g',rows=[self.row],reference='PR 4')

    def test_graph_missing_is_not_zero(self):
        self.d.execute("DELETE FROM meta WHERE name='decoder'")
        self.assertIsNone(profile(self.d,16))

    def test_calls_do_not_collapse_by_target_or_hint(self):
        p=profile(self.d,16)
        self.assertEqual((p['direct_sites'],p['direct_pairs'],p['indirect_sites']),(2,1,3))
        self.assertEqual([r['possible_slot'] for r in p['indirect']],[2,2,None])

    def test_pointer_and_ambiguous_are_not_slots(self):
        self.d.execute("INSERT INTO references_v2 VALUES(16,19,'pointer',4096)")
        self.d.execute("INSERT INTO references_v2 VALUES(16,21,'pointer',8192)")
        self.assertEqual([r['kind'] for r in profile(self.d,16)['indirect']],
                         ['ambiguous','dispatch displacement','pointer'])

    def test_snapshot_preserves_conflicting_identities_and_unique_bytes(self):
        self.assertTrue(save(self.d,self.data))
        self.assertFalse(save(self.d,self.data))
        r=snapshots(self.d)[0]
        self.assertEqual((r['rows'][0]['catalogue_class'],r['rows'][0]['receiver']),('Allocation','State'))
        self.assertEqual(r['dependencies'][0]['exposed_bytes'],300)
        self.assertEqual(r['bands'][0]['submitted_exact_bytes'],300)
        self.row['receiver']='Other'
        with self.assertRaises(ValueError):
            save(self.d,self.data)

    def test_atomic_rejection(self):
        self.row['dependencies'][1]['slot']=4
        with self.assertRaises(ValueError):
            save(self.d,self.data)
        self.assertEqual(self.d.execute('SELECT count(*) FROM reviews23').fetchone()[0],0)
        self.assertEqual(self.d.execute('SELECT count(*) FROM dependencies23').fetchone()[0],0)

    def test_no_overclaim(self):
        for field in ('owner_build','landed'):
            self.row['gates'][field]=True
            with self.assertRaises(ValueError):
                save(self.d,self.data)
            del self.row['gates'][field]
        self.d.execute("UPDATE attempts SET exact=0,score=99")
        self.d.commit()
        with self.assertRaises(ValueError):
            save(self.d,self.data)

    def test_history_must_match(self):
        self.row['trials']=0
        with self.assertRaises(ValueError):
            save(self.d,self.data)

    def test_stale_does_not_suppress_hard_work(self):
        save(self.d,self.data)
        self.d.execute("UPDATE meta SET value='new' WHERE name='graph'")
        batch=dict(name='one',items=[dict(address='0x10',size=300,unit='a.cpp',decision='research')])
        r=screen(self.d,dict(base=self.base,batches=[batch]),'one')
        self.assertTrue(r['items'][0]['past_reviews'][0]['stale'])
        self.assertEqual(r['items'][0]['planning'],'research')
        self.assertEqual(r['bands'][0]['original_bytes'],300)
        self.assertEqual(r['large_indirect_research'],['0x10'])
        self.assertNotIn('attempted',r['bands'][0])

    def test_owner_events_are_head_bound(self):
        save(self.d,self.data)
        data=dict(claim=1,head=self.head,event='landed',reference='observation')
        with self.assertRaises(ValueError):
            owner_event(self.d,data)
        with self.assertRaises(ValueError):
            owner_event(self.d,dict(data,head='c'*40,event='build_pass'))
        self.assertTrue(owner_event(self.d,dict(data,event='build_pass')))
        with self.assertRaises(ValueError):
            owner_event(self.d,data)
        self.assertTrue(owner_event(self.d,dict(data,event='merged')))
        self.assertTrue(owner_event(self.d,data))
        self.assertFalse(owner_event(self.d,data))
        self.assertEqual(len(snapshots(self.d)[0]['owner_events']),3)

    def test_size_boundaries(self):
        rows=[dict(unit='a',size=s,indirect=0) for s in (64,65,255,256,1023,1024)]
        self.assertEqual([r['functions'] for r in bands(rows)],[1,2,2,1])

    def test_explicit_annotation_coverage(self):
        src='// FUNCTION: STARFLEETOP 0x00000010\n// STUB:STARFLEETOP 0x20\n'
        receipt=dict(unit='a.cpp',sources={'op/a.cpp':hashlib.sha256(src.encode()).hexdigest()},
                     command=['sh','harness/build-and-verify.sh','0x10','0x20','--json'],exit=0,acceptance=0)
        rows=[dict(address=a,score=100,unit='a.cpp') for a in ('0x00000010','0x00000020')]
        result=dict(exit=0,results=rows)
        self.assertTrue(unit_coverage(src,receipt,result))
        self.assertFalse(unit_coverage(src,receipt,result,[48]))
        self.assertFalse(unit_coverage(src,dict(receipt,command=['0x10','0x20']),result))
        self.assertFalse(unit_coverage(src,receipt,dict(result,results=rows[:1])))
        self.assertFalse(unit_coverage(src,receipt,dict(result,results=rows+[dict(rows[1],error='fail')])))
        rows[0]['score']='100'
        self.assertFalse(unit_coverage(src,receipt,result))
