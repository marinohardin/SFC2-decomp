"""Offline tests of the optional ownership evidence layer."""
import unittest
from types import SimpleNamespace

from ownership import assess, members


class Ownership(unittest.TestCase):
    def setUp(self):
        self.f = dict(address=16, name='ns::Item::read', file='item.cpp')
        self.row = dict(address='0x00000010', source='item.cpp', symbol='ns::Item::read(int)')
        self.parser = SimpleNamespace(ManifestError=ValueError,
                                      symbol_of=lambda f: 'ns::Item::read(int)',
                                      owner_class=lambda name,classes: classes['ns::Item'],
                                      find_member=lambda record,f: dict(line=8))
        self.classes = {'ns::Item':dict(file='item.h')}

    def match(self, **row):
        return members(self.parser,[self.f],self.classes,[dict(self.row,**row)])

    def test_out_of_line_body_is_not_a_foreign_declaration(self):
        entry = self.match()[16]
        self.assertEqual(entry['owner'],'ns::Item')
        self.assertEqual(entry['line'],8)
        self.assertEqual(assess('use.cpp',{'item.h'},entry,None)['status'],'included declaration')
        self.assertEqual(assess('use.cpp',set(),entry,None)['status'],'check include')

    def test_definition_and_implementation_are_distinct(self):
        self.classes['ns::Item']['file'] = 'local.cpp'
        entry = self.match()[16]
        self.assertEqual(entry['implementation'],'item.cpp')
        self.assertEqual(assess('local.cpp',set(),entry,None)['status'],'local declaration')
        self.assertEqual(assess('use.cpp',set(),entry,None)['status'],'foreign source')
        self.assertEqual(assess(None,set(),entry,None)['status'],'unknown caller')

    def test_conflict_retained(self):
        entry = self.match()[16]
        r = assess('use.cpp',set(),entry,'other::Item')
        self.assertTrue(r['conflict'])
        self.assertEqual(r['catalogue_class'],'other::Item')
        self.assertFalse(assess('use.cpp',set(),entry,'')['conflict'])

    def test_disagreeing_manifest(self):
        self.assertEqual(self.match(source='other.cpp'),{})
        self.assertEqual(self.match(symbol='ns::Item::read(float)'),{})
        self.assertEqual(self.match(address='0x00000011'),{})

    def test_generated_entries_and_free_functions(self):
        for changes in [dict(generated=True),dict(deleting=True),dict(name='read'),dict({'global':True})]:
            self.assertEqual(members(self.parser,[dict(self.f,**changes)],self.classes,[self.row]),{})

    def test_failed_overload_lookup_is_unknown(self):
        def fail(*args):
            raise ValueError('no matching overload')
        self.parser.find_member = fail
        self.assertEqual(self.match(),{})

    def test_no_duplicate_addresses(self):
        with self.assertRaises(ValueError):
            members(self.parser,[self.f]*2,self.classes,[self.row])
        with self.assertRaises(ValueError):
            members(self.parser,[self.f],self.classes,[self.row]*2)
