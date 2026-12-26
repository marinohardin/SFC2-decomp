"""Synthetic tests for advisory history and boundary checks."""
import json
from pathlib import Path
import sqlite3
import tempfile
import unittest

from ledger import migrate
from research import init
from history_index import REPO, index, mentions
from triage import report, read_scope


class ReviewTests(unittest.TestCase):
    def setUp(self):
        self.db = db = sqlite3.connect(':memory:')
        self.addCleanup(db.close)
        migrate(db)
        self.base = 'a'*40
        db.execute("INSERT INTO meta VALUES('base',?)",(self.base,))
        db.executemany("""INSERT INTO catalog(address,size,kind,library,exact,boundary,unit)
                        VALUES(?,?,?,?,0,?,'test.cpp')""",
                       [(16,8,'function',0,0),(24,4,'eh-funclet',0,0),
                        (28,3,'function',0,0),(31,2,'function',1,0),(33,1,'function',0,1)])
        self.run = dict(exit=0,status='OK',results=[
            dict(address='0x00000010',unit='test.cpp',size=8,exact=False,error=None,
                 first_diff=8,rebuilt_size=20)])
        self.time = '2026-01-01T00:00:00Z'
        self.row = dict(html_url='https://github.com/'+REPO+'/issues/1',
                        body='padding 0x0000001c and 0x0000001f',updated_at=self.time)
        self.history = index([('issue',self.row)],self.time)

    def test_range_is_not_a_report(self):
        self.assertEqual(mentions('range: 0x00000010-0x0000001c\n- range: 0x00000020-0x00000030'),{})

    def test_case_and_repeated_address(self):
        self.assertEqual(mentions('FUN_0000001C fragment\n0X0000001c fn_00001C'),{'0x0000001c':True})
        self.assertEqual(mentions('fn_0000001cf'),{})

    def test_history_no_body_or_title(self):
        self.assertNotIn('padding',json.dumps(self.history))
        with self.assertRaises(ValueError):
            index([('issue',self.row)]*2,self.time)

    def test_untrusted_metadata(self):
        ref = self.history['references']['0x0000001c'][0]
        for field,value in [('boundary_word','false'),('url','https://invalid.example'),
                            ('sha256','invalid'),('body','unexpected'),('updated','today')]:
            with self.subTest(field=field), self.assertRaises(ValueError):
                report(self.db,[28],dict(self.history,references={'0x0000001c':[dict(ref,**{field:value})]}))

    def test_catalogue_exclusion_has_priority(self):
        r = report(self.db,[24,28,31,33],self.history)
        self.assertEqual((r['scope'],r['pending'],r['pending_with_leads']),(4,1,1))
        self.assertEqual([i['exclusions'] for i in r['rows']],
                         [['non-function'],[],['library'],['recorded boundary']])
        self.assertTrue(r['rows'][1]['boundary_word'])

    def test_no_history_and_graph_is_unknown(self):
        r = report(self.db,[16])['rows'][0]
        for key in ('mentions','boundary_word','callers','targets','adjacent_partials','archive'):
            self.assertIsNone(r[key])

    def test_unique_callers_and_archive_without_history(self):
        init(self.db)
        self.db.executemany('INSERT INTO meta VALUES(?,?)',[('graph','g'),('decoder','tool')])
        self.db.executemany('INSERT INTO calls VALUES(16,?,28)',[(17,),(19,)])
        self.db.execute("INSERT INTO archive_evidence VALUES(1,28,'hold','test','digest')")
        r = report(self.db,[28])
        self.assertEqual(r['pending_with_leads'],1)
        self.assertEqual(r['rows'][0]['callers'],['0x00000010'])

    def test_contiguous_handlers(self):
        r = report(self.db,[28,31],runs=[self.run],revision=self.base)['rows']
        self.assertEqual(r[0]['adjacent_partials'][0]['intervening'],['0x00000018'])
        self.assertIsNone(r[1]['adjacent_partials'])

    def test_gap_short_overflow_or_earlier_difference(self):
        for changes in [dict(first_diff=7),dict(rebuilt_size=12),dict(error='error')]:
            run = dict(self.run,results=[dict(self.run['results'][0],**changes)])
            self.assertIsNone(report(self.db,[28],runs=[run],revision=self.base)['rows'][0]['adjacent_partials'])
        self.db.execute('DELETE FROM catalog WHERE address=24')
        self.assertIsNone(report(self.db,[28],runs=[self.run],revision=self.base)['rows'][0]['adjacent_partials'])

    def test_reject_wrong_scope_or_build(self):
        for scope in ([],[28,28],[36]):
            with self.assertRaises(ValueError):
                report(self.db,scope)
        for run,rev in [(self.run,'b'*40),(dict(self.run,exit=1),self.base),
                        (dict(self.run,results=self.run['results']*2),self.base)]:
            with self.assertRaises(ValueError):
                report(self.db,[28],runs=[run],revision=rev)

    def test_scope_format(self):
        with tempfile.TemporaryDirectory() as folder:
            path = Path(folder)/'scope.tsv'
            path.write_text('address\n0x0000001c\n',encoding='utf8')
            self.assertEqual(read_scope(path),[28])
            path.write_text('address\n28\n',encoding='utf8')
            with self.assertRaises(ValueError):
                read_scope(path)
