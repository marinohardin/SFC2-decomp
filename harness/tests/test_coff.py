"""COFF writer and reader agree; the PE reader maps addresses to file bytes."""
from conftest import make_pe
from harness.lib import coff

LONG = '?mAddToAllocList@tDynamicAllocator@@QAEXABVtype_info@@PAVtAllocator@@@Z'


def test_written_object_reads_back_with_function_relocations_and_long_names():
    code = bytes.fromhex('e800000000c3')
    raw = coff.write_object(code, LONG, [(1, '??2@YAPAXI@Z', coff.REL_REL32)])
    obj = coff.CoffObject(raw)
    sec, off, size = obj.function(LONG)
    assert (sec.number, off, size) == (1, 0, 6)
    assert sec.data == code
    assert sec.characteristics == 0x60500020
    (r_off, idx, typ), = sec.relocs
    assert (r_off, obj.symbols[idx].name, typ) == (1, '??2@YAPAXI@Z', 0x14)
    assert obj.function_names() == [LONG]


def test_local_symbols_are_defined_in_the_function_section():
    raw = coff.write_object(b'\x90' * 8, '_f', [(4, '$L1', coff.REL_DIR32)], [('$L1', 6)])
    obj = coff.CoffObject(raw)
    sym = obj.by_name['$L1']
    assert (sym.section, sym.value) == (1, 6)


def test_local_symbols_have_the_compilers_label_class():
    # VC6 writes a jump target or switch table inside a function as storage class 6 (label). With
    # class 3 (static) objdiff takes it for a named symbol, and an equal function scores low.
    raw = coff.write_object(b'\x90' * 8, '_f', [(4, '$L1', coff.REL_DIR32)], [('$L1', 6)])
    obj = coff.CoffObject(raw)
    assert obj.by_name['$L1'].storage == 6
    assert obj.by_name['.text'].storage == 3


def test_a_relocation_to_the_function_itself_names_the_function_symbol():
    # Slot 1 of the symbol table is the `.text` auxiliary record, so the function is slot 2: a
    # self-call must point there, or a reader (objdiff) finds no relocation at all.
    raw = coff.write_object(b'\xe8\x00\x00\x00\x00\xc3', '?f@@YAXXZ',
                           [(1, '?f@@YAXXZ', coff.REL_REL32)])
    obj = coff.CoffObject(raw)
    (r_off, idx, typ), = obj.sections[1].relocs
    assert (r_off, obj.symbols[idx].name, typ) == (1, '?f@@YAXXZ', coff.REL_REL32)
    assert obj.symbols[idx].value == 0 and obj.symbols[idx].section == 1


def test_function_ends_at_the_next_function_symbol_in_its_section():
    raw = coff.write_object(b'\xc3' * 4, '_f', [], [])
    obj = coff.CoffObject(raw)
    assert obj.function('_f')[2] == 4


def test_pe_reader_reads_by_virtual_address():
    pe = coff.PeImage(make_pe(bytes(range(16))))
    assert pe.image_base == 0x400000
    assert pe.read(0x401004, 4) == bytes([4, 5, 6, 7])


def test_non_i386_object_is_rejected():
    raw = bytearray(coff.write_object(b'\xc3', '_f', []))
    raw[0:2] = b'\x64\x86'
    try:
        coff.CoffObject(bytes(raw))
    except coff.CoffError as e:
        assert 'not an i386' in str(e)
    else:
        raise AssertionError('accepted an x64 object')
