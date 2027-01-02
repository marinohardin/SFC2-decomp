"""Regression tests for data quality and migration. All records are synthetic."""
import json
import sqlite3
import tempfile
from pathlib import Path
import unittest

from evidence import layout_hints, number, optional, policy
from discussion import reference
from ledger import migrate, history
from report import address, impact, quality
from screen import screen


class V2(unittest.TestCase):
    def setUp(self):
        db = self.db = sqlite3.connect(':memory:')
        self.addCleanup(db.close)
        db.row_factory = sqlite3.Row
        migrate(db)
        db.executemany('INSERT INTO meta VALUES(?,?)',[('base','b'),('decoder','sample')])
        for a in (16,32,48):
            db.execute("""INSERT INTO catalog(address,size,kind,library,unit,owner_rule,exact,boundary)
                         VALUES(?,16,'function',0,'a.cpp','class',0,0)""",(a,))
        db.executemany('INSERT INTO calls VALUES(?,?,?)',[(16,17,32),(16,18,48)])
        tmp=tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.path=Path(tmp.name)/'data.json'
        db.commit()

    def set_issues(self):
        self.db.executemany('INSERT INTO meta VALUES(?,?)',[('issues','1'),('issues_saved_utc','x')])

    def step(self):
        return self.db.execute('SELECT next_step FROM recommendations WHERE address=16').fetchone()[0]

    def test_missing_snapshot_is_unknown(self):
        self.assertIsNone(impact(self.db,[32])[0]['reserved'])
        self.assertIsNone(address(self.db,16)['reservations'])
        self.assertEqual(self.step(),'check reservations')

    def test_prior_hold_release_and_ownership(self):
        self.set_issues()
        self.db.execute("INSERT INTO outcomes VALUES(1,16,'not a function',0)")
        self.assertEqual(self.step(),'revalidate prior disposition')
        self.db.execute("UPDATE catalog SET source='b.cpp' WHERE address=16")
        self.assertEqual(self.step(),'check implementation ownership')
        self.db.execute("INSERT INTO observations VALUES('analysis/results/released.tsv',1,16,NULL,'{}')")
        self.assertEqual(self.step(),'review release')

    def test_mixed_edges(self):
        self.set_issues()
        self.db.execute("INSERT INTO types VALUES('X','X','b.cpp','[]')")
        self.db.execute("UPDATE catalog SET class='X' WHERE address=48")
        fact=dict(id='case',base='b',cycle=1,symbol='s',status='waiting',addresses=['10'],
                  targets=['20'],finding='x',source='f',trigger='y',next='z')
        self.path.write_text(json.dumps(dict(facts=[fact])))
        history(self.db,self.path)
        batch=dict(name='a',items=[dict(address='10',unit='a.cpp',size=16,decision='research')])
        result=screen(self.db,dict(base='b',batches=[batch]),'a')
        self.assertEqual((result['risk_pairs'],result['unreviewed_links']),(2,1))
        self.db.execute("UPDATE meta SET value='c' WHERE name='base'")
        self.assertEqual(self.db.execute('SELECT sum(linked) FROM risk_edges').fetchone()[0],0)

    def test_site_overlap(self):
        self.db.execute('INSERT INTO calls VALUES(32,17,48)')
        data=quality(self.db)
        self.assertEqual(data['Unique call sites'],2)
        self.assertEqual(data['Sites assigned to multiple entries'],1)

    def test_old_view_upgrade_and_rollback(self):
        self.db.executescript('DROP VIEW recommendations; CREATE VIEW recommendations AS SELECT 7 obsolete; PRAGMA user_version=0;')
        self.assertEqual(migrate(self.db),0)
        self.assertEqual(self.step(),'check reservations')
        self.db.rollback()
        self.assertEqual(self.db.execute('SELECT obsolete FROM recommendations').fetchone()[0],7)
        migrate(self.db)
        self.db.commit()
        self.assertEqual(self.db.execute('PRAGMA user_version').fetchone()[0],2)
        self.assertEqual(self.step(),'check reservations')

    def test_foreign_binary_and_blank_keys(self):
        for k in ('analysis/results/ServerPlatform.tsv','analysis/results/StarFleetOP_2500_sdklib_matches.tsv'):
            self.assertEqual(policy(k),'other binary, no address join')
        self.assertIsNone(number('-'))
        self.assertEqual(number('0x0000ff12'),65298)

    def test_layout_hints(self):
        rows=list(layout_hints('x.h','struct X {\nint field_0C;\n};\nstatic_assert(sizeof(X)==16);'))
        self.assertEqual([r[5] for r in rows],[12,16])
        self.assertIn('only',rows[0][-1])

    def test_builds_never_increment_trials(self):
        self.path.write_text(json.dumps(dict(kind='builds',rows=[['x','h',16,92,0,0,11,3,1,0]])))
        for _ in range(2):
            optional(self.db,self.path,'builds')
        self.assertEqual(self.db.execute('SELECT count(*) FROM builds').fetchone()[0],1)
        self.assertEqual(self.db.execute('SELECT count(*) FROM attempts').fetchone()[0],0)

    def test_sdk_conflict(self):
        self.db.executemany('INSERT INTO sdk VALUES(?,?,?,?)',[(16,'a','weak',.1),(16,'b','weak',.2)])
        self.assertIn('multiple SDK identities',address(self.db,16)['cautions'][0])

    def test_comment_body_does_not_leave_collector(self):
        data=dict(html_url='https://example.invalid/a/b/issues/73#issuecomment-1',
                  id=1,user=None,body='sensitive fixture')
        row=reference('comments',data)
        self.assertEqual(row[0],73)
        self.assertNotIn('sensitive fixture',str(row))

    def test_review_reasons(self):
        self.set_issues()
        self.db.execute("INSERT INTO outcomes VALUES(2,16,'held',0)")
        self.assertEqual(quality(self.db)['Available by range with prior zero-trial disposition'],1)

    def test_wrong_version(self):
        self.db.execute('PRAGMA user_version=999')
        with self.assertRaises(ValueError):
            migrate(self.db)


if __name__=='__main__':
    unittest.main()
