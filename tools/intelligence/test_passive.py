import json
from pathlib import Path
import sqlite3
import tempfile
import unittest

import passive as p

A = 0x400001
B = 0x400002
REV = 'a'*40


class Observer(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name).resolve()
        self.db = sqlite3.connect(self.root/p.NAME)
        self.addCleanup(self.db.close)
        self.row = dict(key='abc',stamp=10,digest='one',unit='a.cpp',failed=False,
                        score=96,exact=False)
        self.labels = {a:dict(label='reference-only',waits='unnamed: no symbol yet at 0x00401234')
                       for a in (A,B)}

    def update(self, rows=None, fingerprint='original', edited=1, base=REV):
        return p.remember(self.db,'lane',base,{A:self.row} if rows is None else rows,
                          {'a.cpp':(fingerprint,edited)},self.labels)

    def latest(self):
        return p.hints(self.root,REV,[A])[A]['builds'][0]

    def test_reimport_is_not_an_attempt(self):
        self.assertEqual(self.update()[0]['new'],1)
        self.assertEqual(self.update()[0]['seen'],1)
        self.assertFalse(self.latest()['possible_repeat'])
        self.row['stamp'] += 1
        self.assertEqual(self.update()[0]['possible_repeat'],1)
        self.assertTrue(self.latest()['possible_repeat'])
        self.row.update(stamp=15,key='new')
        self.assertFalse(self.update()[0]['possible_repeat'])
        self.assertFalse(self.latest()['possible_repeat'])

    def test_unkeyed_never_claims_repeat(self):
        self.row['key'] = None
        self.assertEqual(self.update()[0]['unkeyed'],1)
        self.row['stamp'] += 1
        self.assertFalse(self.update()[0]['possible_repeat'])

    def test_stale_inputs(self):
        self.update()
        self.assertEqual(self.update(fingerprint='changed')[0]['stale'],1)
        self.assertTrue(self.latest()['stale'])
        self.assertEqual(self.update(edited=11)[0]['stale'],1)
        self.assertTrue(self.latest()['stale'])
        self.assertEqual(self.update(base='b'*40)[0]['stale'],1)
        self.assertTrue(p.hints(self.root,'b'*40,[A])[A]['builds'][0]['stale'])
        self.update({})
        self.assertTrue(self.latest()['stale'])

    def test_include_change(self):
        from types import SimpleNamespace
        tree = SimpleNamespace(files=['a.cpp'],closure=lambda unit:{'a.h'})
        op = self.root/'op'
        op.mkdir()
        (op/'a.cpp').write_text('source')
        header = op/'a.h'
        header.write_text('first')
        before = p.fingerprints(self.root,tree,{A:self.row})
        header.write_text('other')
        after = p.fingerprints(self.root,tree,{A:self.row})
        self.assertNotEqual(before['a.cpp'][0],after['a.cpp'][0])

    def test_group_and_redact(self):
        self.labels[A]['waits'] += ' private-token'
        counts,groups = self.update({A:self.row,B:self.row})
        summary = p.draft(REV,counts,groups,{})
        self.assertIn('0x00401234 appears in 2 diagnostics',summary)
        self.assertNotIn('private-token',summary)
        self.assertNotIn('0x00400001',summary)
        self.assertEqual(p.blockers(dict(waits='speculation 0x00402345')),[])

    def test_planner_scope(self):
        lane = self.root/'files-red.txt'
        lane.write_text('op/a.cpp\n')
        (self.root/'op').mkdir()
        (self.root/'op/a.h').touch()
        (self.root/'functions-red.tsv').write_text(
            'address\tunit\tstatus\tblocking_header\n'
            '0x00400001\ta.cpp\tblocked\ta.h\n'
            '0x00400002\tb.cpp\tblocked\ta.h\n'
            '0x00400003\ta.cpp\tblocked\t../bad.h\n'
            '0x00400004\ta.cpp\tworkable\ta.h\n')
        self.assertEqual(p.header_groups(lane,self.root),{'a.h':{A}})

    def test_wrong_address(self):
        folder = self.root/'build'/'a'/'0x00400001'
        folder.mkdir(parents=True)
        (folder/'result.json').write_text(json.dumps(dict(address='0x00400002')))
        with self.assertRaises(ValueError):
            p.files(self.root/'build')

    def test_ordinary_report_unchanged(self):
        self.assertEqual(p.hints(self.root/'unconfigured',REV,[A]),{})

    def test_failed_is_not_partial(self):
        self.row.update(failed=True,score=None,exact=None)
        counts,_ = self.update()
        self.assertEqual(counts['failed'],1)
        self.assertEqual(counts['partial'],0)
