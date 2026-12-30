"""ghidra/scripts/correct_functions.py: the corrections of single rows, listed by address.

Rows and corrections are made up here. No retail file is read.
"""
import csv
import importlib.util
import pathlib

import pytest

ROOT = pathlib.Path(__file__).resolve().parents[1]
spec = importlib.util.spec_from_file_location('correct_functions',
                                              ROOT / 'ghidra/scripts/correct_functions.py')
cf = importlib.util.module_from_spec(spec)
spec.loader.exec_module(cf)

FIELDS = ['address', 'size', 'name', 'mangled', 'demangled', 'name_source', 'translation_unit',
          'tu_evidence', 'headers', 'is_library', 'library', 'kind', 'tags']
HEAD = 'address\tsize\treplaces\tname\twhy\n'


def row(address, size, name=None, kind='function', **more):
    r = dict.fromkeys(FIELDS, '')
    r.update(address=f'{address:08x}', size=str(size), name=name or f'FUN_{address:08x}',
             name_source='rtti-class-recovery' if name else 'default', is_library='0', kind=kind)
    r.update(more)
    return r


def brief(rows):
    return [(r['address'], r['size'], r['name'], r['kind'], r['tags']) for r in rows]


def test_a_return_path_after_a_catch_handler_joins_its_function():
    rows = [row(0x401000, 32, tags='eh-prolog-joined'), row(0x401020, 16, 'Catch@00401020', 'eh-funclet'),
            row(0x401030, 8), row(0x401038, 4)]
    new, moved = cf.correct(rows, [(0x401000, 40, [0x401030], '', 'why')])
    # 40 bytes of its own: the 16 of the handler, which keeps its row, are not counted
    assert brief(new) == [
        ('00401000', '40', 'FUN_00401000', 'function', 'eh-prolog-joined;corrected'),
        ('00401020', '16', 'Catch@00401020', 'eh-funclet', ''),
        ('00401038', '4', 'FUN_00401038', 'function', '')]
    assert moved == {0x401030: 0x401000}
    assert cf.correct(new, [(0x401000, 40, [0x401030], '', 'why')]) == (new, {})


def test_a_start_that_moves_back_takes_the_source_file_but_not_the_name():
    rows = [row(0x401010, 8, 'tA::tA', translation_unit='a.cpp', tu_evidence='neighbour')]
    new, moved = cf.correct(rows, [(0x401004, 32, [0x401010], '', 'why')])
    assert brief(new) == [('00401004', '32', 'FUN_00401004', 'function', 'corrected')]
    assert (new[0]['translation_unit'], new[0]['name_source']) == ('a.cpp', 'default')
    assert moved == {0x401010: 0x401004}


def test_a_row_that_covers_two_functions_goes_to_the_second():
    # the row's first byte is the last of the function before
    rows = [row(0x401000, 15), row(0x40100f, 22)]
    table = [(0x401000, 16, [], '', 'why'), (0x401010, 21, [0x40100f], '', 'why')]
    new, moved = cf.correct(rows, table)
    assert [(r['address'], r['size']) for r in new] == [('00401000', '16'), ('00401010', '21')]
    assert moved == {0x40100f: 0x401010}
    assert cf.correct(new, table) == (new, {})


def test_one_row_becomes_two_functions():
    new, _ = cf.correct([row(0x401000, 30)], [(0x401000, 10, [], '', 'why'),
                                              (0x40100a, 20, [], 'tA::tA', 'why')])
    assert brief(new) == [('00401000', '10', 'FUN_00401000', 'function', 'corrected'),
                          ('0040100a', '20', 'tA::tA', 'function', 'corrected')]


def test_padding_goes_and_a_wrong_label_is_replaced():
    rows = [row(0x401000, 9), row(0x401010, 8, 'tMsg::~tMsg', demangled='void ~tMsg(void)')]
    new, moved = cf.correct(rows, [(0x401000, 0, [], '', 'padding'),
                                   (0x401010, 8, [], 'FUN_00401010', 'why')])
    assert brief(new) == [('00401010', '8', 'FUN_00401010', 'function', 'corrected')]
    assert (new[0]['demangled'], new[0]['name_source']) == ('', 'default')
    assert moved == {0x401000: None}


def test_a_corrected_handler_that_is_marked_since_stays_marked():
    table = [(0x401000, 10, [], '', 'why')]
    new, _ = cf.correct([row(0x401000, 5)], table)
    marked = [dict(new[0], kind='eh-funclet')]
    assert cf.correct(marked, table) == (marked, {})


@pytest.mark.parametrize('correction, message', [
    ((0x401000, 24, [], '', 'why'), '00401010 starts inside 00401000..00401018'),
    ((0x401000, 16, [0x401020], '', 'why'), '00401020 is no part of 00401000..00401010'),
    ((0x401030, 20, [], '', 'why'), '00401030 is an exception funclet'),
])
def test_a_correction_that_does_not_fit_stops(correction, message):
    rows = [row(0x401000, 16), row(0x401010, 16), row(0x401020, 16),
            row(0x401030, 16, 'Unwind@00401030', 'eh-funclet')]
    with pytest.raises(ValueError, match=message):
        cf.correct(rows, [correction])


def test_the_table_needs_a_reason_and_one_line_per_address(tmp_path):
    t = tmp_path / 't.tsv'
    t.write_text('# note\n' + HEAD + '00401000\t40\t00401030 00401034\t\tits own jumps\n')
    assert cf.load(t) == [(0x401000, 40, [0x401030, 0x401034], '', 'its own jumps')]
    t.write_text(HEAD + '00401000\t40\t\t\t\n')
    with pytest.raises(ValueError, match='a reason'):
        cf.load(t)
    t.write_text(HEAD + '00401000\t40\t\t\tx\n00401000\t41\t\t\ty\n')
    with pytest.raises(ValueError, match='00401000 stands twice'):
        cf.load(t)


def write(path, fields, rows):
    with open(path, 'w', newline='') as f:
        w = csv.DictWriter(f, fields, lineterminator='\n')
        w.writeheader()
        w.writerows(rows)


def exports(tmp_path, slot):
    write(tmp_path / 'functions.csv', FIELDS, [row(0x401000, 32), row(0x401020, 8)])
    write(tmp_path / 'strings_to_functions.csv', ['function_address', 'function'],
          [dict(function_address='00401020', function='FUN_00401020')])
    write(tmp_path / 'vtables.csv', ['function_address', 'function'],
          [dict(function_address=slot, function='FUN_' + slot)])
    write(tmp_path / 'unnamed_regions.csv',
          ['start', 'end', 'functions', 'bytes', 'named_before', 'named_after'], [])
    (tmp_path / 't.tsv').write_text(HEAD + '00401000\t40\t00401020\ttA::tA\twhy\n')
    return ['correct_functions.py', str(tmp_path), str(tmp_path / 't.tsv')]


def test_the_other_exports_follow(tmp_path):
    argv = exports(tmp_path, '00401000')
    cf.main(argv)
    assert (tmp_path / 'strings_to_functions.csv').read_text() == \
        'function_address,function\n00401000,tA::tA\n'
    assert (tmp_path / 'vtables.csv').read_text() == 'function_address,function\n00401000,tA::tA\n'
    before = (tmp_path / 'functions.csv').read_bytes()
    cf.main(argv)
    assert (tmp_path / 'functions.csv').read_bytes() == before


def test_a_vtable_slot_on_a_removed_row_stops(tmp_path):
    argv = exports(tmp_path, '00401020')
    before = (tmp_path / 'functions.csv').read_bytes()
    with pytest.raises(SystemExit, match='vtables.csv names 00401020'):
        cf.main(argv)
    assert (tmp_path / 'functions.csv').read_bytes() == before


def test_the_committed_list_holds_every_correction():
    with open(ROOT / 'ghidra/exports/functions.csv', newline='') as f:
        rows = list(csv.DictReader(f))
    table = cf.load(ROOT / 'analysis/results/function_corrections.tsv')
    assert cf.correct(rows, table) == (rows, {})
