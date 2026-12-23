"""ghidra/scripts/drop_jump_tables.py: dropping functions that start inside switch tables.

The code and tables are made up here. No retail file is read.
"""
import csv
import importlib.util
import pathlib
import struct

import pytest

ROOT = pathlib.Path(__file__).resolve().parents[1]
spec = importlib.util.spec_from_file_location('drop_jump_tables',
                                              ROOT / 'ghidra/scripts/drop_jump_tables.py')
djt = importlib.util.module_from_spec(spec)
spec.loader.exec_module(djt)

FIELDS = ['address', 'size', 'name', 'mangled', 'demangled', 'name_source', 'translation_unit',
          'tu_evidence', 'headers', 'is_library', 'library', 'kind', 'tags']
START = 0x00401000
SIZE = 30                      # 16 bytes of lookup and jump, 14 of cases
CODE_END = 0x0040101e          # 0x00401000 + 30
TABLE = 0x00401020             # after a 2-byte mov edi, edi
INDEX = 0x0040102c             # after three dwords


def row(address, size, name=None, source='default', kind='function'):
    r = dict.fromkeys(FIELDS, '')
    r.update(address=f'{address:08x}', size=str(size), name=name or f'FUN_{address:08x}',
             name_source=source, is_library='0', kind=kind)
    return r


def switch(table=TABLE, index=INDEX):
    """mov al, [eax+index]; jmp [eax*4+table]; then the cases, as nops."""
    code = b'\x33\xd2\x8a\x90' + struct.pack('<I', index) + b'\xff\x24\x95' + struct.pack('<I', table)
    return code.ljust(SIZE, b'\x40')


def reader(blob, base=START):
    return lambda a, n: blob[a - base:a - base + n] if base <= a else b''


def image(filler=b'\x8b\xff'):
    cases = struct.pack('<3I', 0x00401010, 0x00401014, 0x00401018)
    return switch() + filler + cases + bytes([0, 2, 2, 1, 2]) + b'\x90' * 15 + b'\xc3' * 16


def test_the_tables_end_after_the_last_index_byte():
    assert djt.tables_end(reader(image()), START, SIZE) == 0x00401031


def test_rows_inside_the_tables_are_dropped_and_no_other_row_changes():
    rows = [row(START, SIZE), row(CODE_END, 2), row(0x0040102d, 3), row(0x00401040, 16)]
    out, dropped = djt.drop(rows, reader(image()))
    assert dropped == {CODE_END: START, 0x0040102d: START}
    assert out == [rows[0], rows[3]]
    assert djt.drop(out, reader(image())) == (out, {})


def test_a_named_row_a_funclet_and_the_next_function_stay():
    rows = [row(START, SIZE), row(CODE_END, 2, 'tFoo::mBar', 'sdklib-exact'),
            row(0x0040102d, 3, kind='eh-funclet'), row(0x00401031, 4)]
    assert djt.drop(rows, reader(image())) == (rows, {})


def test_code_between_the_function_and_the_table_keeps_the_row():
    rows = [row(START, SIZE), row(CODE_END, 2)]
    assert djt.drop(rows, reader(image(filler=b'\x33\xc0'))) == (rows, {})


def test_a_table_the_function_does_not_jump_through_keeps_the_row():
    blob = b'\x40' * SIZE + image()[SIZE:]
    rows = [row(START, SIZE), row(CODE_END, 2)]
    assert djt.drop(rows, reader(blob)) == (rows, {})


def test_a_table_that_points_elsewhere_keeps_the_row():
    blob = switch() + b'\x8b\xff' + struct.pack('<3I', 0x00500000, 0x00500004, 0x00500008) + bytes(40)
    rows = [row(START, SIZE), row(CODE_END, 2)]
    assert djt.drop(rows, reader(blob)) == (rows, {})


def write(path, fields, rows):
    with open(path, 'w', newline='') as f:
        w = csv.DictWriter(f, fieldnames=fields, lineterminator='\n')
        w.writeheader()
        w.writerows(rows)


def test_main_stops_when_another_export_names_a_dropped_row(tmp_path, monkeypatch):
    rows = [row(START, SIZE), row(CODE_END, 2)]
    write(tmp_path / 'functions.csv', FIELDS, rows)
    write(tmp_path / 'strings_to_functions.csv', ['function_address'],
          [{'function_address': f'{CODE_END:08x}'}])
    write(tmp_path / 'vtables.csv', ['function_address'], [])
    (tmp_path / 'exe').write_bytes(b'')
    monkeypatch.setattr(djt, 'pe_reader', lambda image_: reader(image()))
    before = (tmp_path / 'functions.csv').read_bytes()
    with pytest.raises(SystemExit):
        djt.main(['', str(tmp_path), str(tmp_path / 'exe')])
    assert (tmp_path / 'functions.csv').read_bytes() == before
