"""ghidra/scripts/join_split_functions.py: joining functions split after a call or a prolog.

The code is made up here. No retail file is read.
"""
import importlib.util
import pathlib
import struct

ROOT = pathlib.Path(__file__).resolve().parents[1]
spec = importlib.util.spec_from_file_location('join_split_functions',
                                              ROOT / 'ghidra/scripts/join_split_functions.py')
jsf = importlib.util.module_from_spec(spec)
spec.loader.exec_module(jsf)

FIELDS = ['address', 'size', 'name', 'mangled', 'demangled', 'name_source', 'translation_unit',
          'tu_evidence', 'headers', 'is_library', 'library', 'kind', 'tags']
BASE = 0x00401000
HELPER = 0x00401100            # holds __EH_prolog's bytes
HELPER_SIZE = 31


def row(address, size, name=None, source='default', kind='function', tags=''):
    r = dict.fromkeys(FIELDS, '')
    r.update(address=f'{address:08x}', size=str(size), name=name or f'FUN_{address:08x}',
             name_source=source, is_library='0', kind=kind, tags=tags)
    return r


def call(at, target):
    return b'\xe8' + struct.pack('<i', target - at - 5)


def prolog(at):
    return b'\xb8\x00\x00\x76\x00' + call(at + 5, HELPER)


def code(**at):
    """An image of nops at BASE with the helper and the given bytes: code(x20=b'...')."""
    blob = bytearray(b'\x90' * 0x200)
    blob[0x100:0x100 + HELPER_SIZE] = jsf.EH_PROLOG
    for k, b in at.items():
        o = int(k[1:], 16)
        blob[o:o + len(b)] = b
    return bytes(blob)


def mend(rows, blob, added=None, data=b''):
    def read(a, n):
        return blob[a - BASE:a - BASE + n] if a >= BASE else b''
    rows = rows + [row(HELPER, HELPER_SIZE)]
    out, moved = jsf.mend(rows, read, lambda w: jsf.references(blob + data, BASE, blob, w),
                          added or {})
    assert jsf.mend(out, read, lambda w: jsf.references(blob + data, BASE, blob, w),
                    added or {}) == (out, {})
    return [r for r in out if r['address'] != f'{HELPER:08x}'], moved


CALL_END = {'x0b': call(0x0040100b, HELPER)}      # the row at BASE, 16 bytes, ends with a call


def test_a_row_after_a_call_is_joined_and_keeps_the_first_name():
    out, moved = mend([row(BASE, 16), row(0x00401010, 8, 'tFoo::~tFoo', 'rtti-class-recovery')],
                      code(**CALL_END))
    assert out == [row(BASE, 24, tags='split-joined')]
    assert moved == {0x00401010: BASE}


def test_a_chain_of_pieces_becomes_one_row():
    out, moved = mend([row(BASE, 16), row(0x00401010, 16), row(0x00401020, 4)],
                      code(**CALL_END, x1b=call(0x0040101b, HELPER)))
    assert out == [row(BASE, 36, tags='split-joined')]
    assert moved == {0x00401010: BASE, 0x00401020: BASE}


def test_a_row_something_else_refers_to_stays():
    rows = [row(BASE, 16), row(0x00401010, 8), row(0x00401040, 5)]
    for other in (call(0x00401040, 0x00401010), b'\xe9' + struct.pack('<i', -0x35),
                  b'\x0f\x84' + struct.pack('<i', -0x36), b'\xeb\xce'):
        assert mend(rows, code(**CALL_END, x40=other)) == (rows, {})
    held = struct.pack('<I', 0x00401010)
    assert mend(rows, code(**CALL_END), data=held) == (rows, {})


def test_a_jump_inside_the_two_halves_does_not_keep_them_apart():
    out, _ = mend([row(BASE, 16), row(0x00401010, 8)], code(**CALL_END, x02=b'\x74\x0c'))
    assert out == [row(BASE, 24, tags='split-joined')]


def test_a_call_from_the_row_above_keeps_a_function():
    # the row above ends with a call that never returns; it also calls the row below it
    rows = [row(BASE, 16), row(0x00401010, 8)]
    assert mend(rows, code(**CALL_END, x02=call(0x00401002, 0x00401010))) == (rows, {})


def test_a_row_after_anything_but_a_call_to_a_function_stays():
    rows = [row(BASE, 16), row(0x00401010, 8)]
    assert mend(rows, code(x0f=b'\xc3')) == (rows, {})
    assert mend(rows, code(x0b=call(0x0040100b, 0x00401055))) == (rows, {})


def test_a_gap_or_a_funclet_between_the_rows_keeps_them():
    rows = [row(BASE, 16), row(0x00401011, 8)]
    assert mend(rows, code(**CALL_END)) == (rows, {})
    rows = [row(BASE, 16), row(0x00401010, 8, kind='eh-funclet')]
    assert mend(rows, code(**CALL_END)) == (rows, {})


def test_a_pop_before_another_functions_guard_test_stays():
    rows = [row(BASE, 16), row(0x00401010, 12)]
    assert mend(rows, code(**CALL_END, x10=b'\x5e\xf6\x05\x00\x10\x40\x00\x01')) == (rows, {})


def test_a_prolog_and_pushes_are_joined_to_the_body():
    out, _ = mend([row(BASE, 12), row(0x0040100c, 20)], code(x00=prolog(BASE) + b'\x51\x53'))
    assert out == [row(BASE, 32, tags='split-joined')]


def test_a_prolog_and_pushes_take_the_name_of_the_body():
    out, _ = mend([row(BASE, 12), row(0x0040100c, 20, 'tFoo::tFoo', 'rtti-class-recovery')],
                  code(x00=prolog(BASE) + b'\x51\x53'))
    assert out == [row(BASE, 32, 'tFoo::tFoo', 'rtti-class-recovery', tags='split-joined')]


def test_a_prolog_no_row_covers_is_added_to_its_function():
    out, moved = mend([row(0x0040103a, 20), row(0x0040106a, 20, 'tFoo::tFoo', 'rtti-class-recovery')],
                      code(x30=prolog(0x00401030), x60=prolog(0x00401060)))
    assert out == [row(0x00401030, 30, tags='split-joined'),
                   row(0x00401060, 30, 'tFoo::tFoo', 'rtti-class-recovery', tags='split-joined')]
    assert moved == {0x0040103a: 0x00401030, 0x0040106a: 0x00401060}


def test_an_initializer_is_split_from_the_constructor_after_it():
    stub = b'\xb9\x00\x5b\x90\x00\xe9\x00\x00\x00\x00'
    out, moved = mend([row(BASE, 20, tags='eh-prolog-joined'),
                       row(0x00401014, 45, 'tFoo::tFoo', 'rtti-class-recovery')],
                      code(x00=stub + prolog(0x0040100a)))
    assert out == [row(BASE, 10),
                   row(0x0040100a, 55, 'tFoo::tFoo', 'rtti-class-recovery', tags='split-joined')]
    assert moved == {0x00401014: 0x0040100a}


def test_a_missed_function_is_added_once():
    out, _ = mend([row(BASE, 16)], code(), added={0x00401080: (20, 'why')})
    assert out == [row(BASE, 16), row(0x00401080, 20, tags='added')]


def test_a_joined_row_takes_the_source_file_only_its_second_half_shows():
    first, second = row(BASE, 16), row(0x00401010, 8)
    second.update(translation_unit='C:\\a\\Panel.cpp', tu_evidence='assert-path', headers='P.h')
    out, _ = mend([first, second], code(**CALL_END))
    assert (out[0]['translation_unit'], out[0]['tu_evidence'], out[0]['headers']) == \
        ('C:\\a\\Panel.cpp', 'assert-path', 'P.h')
    first.update(translation_unit='C:\\a\\Other.cpp', tu_evidence='assert-path')
    out, _ = mend([first, second], code(**CALL_END))
    assert out[0]['translation_unit'] == 'C:\\a\\Other.cpp'
