"""The symbol form on a deleting destructor: one whose class's destructor is expanded in it has no
source line that leads to it, so its annotation names it. The class is checked against the
original's vftables, since the bytes cannot tell two classes apart. Invented classes, addresses and
bytes; expected values written out by hand."""
import struct
from types import SimpleNamespace

import pytest

from conftest import FakeIndex, make_pe
from harness.lib import coff, deleting, paths, source, symtab, verify

NAME = 'tBox<int>::scalar_deleting_destructor'
BOX = '??_G?$tBox@H@@UAEPAXI@Z'
CRATE = '??_G?$tBox@D@@UAEPAXI@Z'
BOX_VECTOR = '??_E?$tBox@H@@UAEPAXI@Z'
SOURCE = '// FUNCTION: STARFLEETOP 0x00401000 {}\n\nint after;\n'

FN = 0x401000
BOX_VFTABLE = 0x401100      # one slot after the destructor's, then a zero
CRATE_VFTABLE = 0x401110


def listing(symbol, body=''):
    return (f'; File u.cpp\n{symbol} PROC NEAR\t; COMDAT\n\tpush\tesi\n{body}'
            f'\tret\t4\n{symbol} ENDP\n')


def write(tmp_path, symbol):
    p = tmp_path / 'u.cpp'
    p.write_text(SOURCE.format(symbol))
    return str(p)


def code(vftable, epilogue='5ec20400'):
    """mov [ecx], vftable; test the flag; call operator delete (0x00401060); return this."""
    head = bytes.fromhex('f644240401568bf1c706') + struct.pack('<I', vftable)
    head += bytes.fromhex('74075690e8')
    call = 0x401060 - (FN + len(head) + 4)
    return head + struct.pack('<i', call) + bytes.fromhex('598bc6' + epilogue)


def exe(vftable=BOX_VFTABLE):
    text = bytearray(b'\xcc' * 0x140)
    text[0:len(code(vftable))] = code(vftable)
    text[0x100:0x110] = struct.pack('<4I', FN, 0x401050, 0, 0)
    text[0x110:0x120] = struct.pack('<4I', 0x401040, 0x401050, 0, 0)
    return coff.PeImage(make_pe(bytes(text)))


@pytest.fixture
def data_symbols(tmp_path, monkeypatch):
    p = tmp_path / 'data.tsv'
    p.write_text('# invented\naddress\tkind\tsymbol\tevidence\n'
                 '0x00401100\tvftable\t??_7?$tBox@H@@6B@\trtti\n'
                 '0x00401110\tvftable\t??_7?$tBox@D@@6B@\trtti\n'
                 '0x00401130\ttype_descriptor\t??_R0?AV?$tBox@H@@@8\trtti\n')
    monkeypatch.setattr(paths, 'DATA_SYMBOLS', str(p))
    return p


def score(tmp_path, monkeypatch, symbol, base, image=None, recorded=None):
    """score_function for `symbol` claimed at FN, whose rebuilt bytes are `base`, with the vftable
    and operator delete as relocations; objdiff is faked to say 100%, so only the harness's own
    checks refuse."""
    ins = [{'diff_kind': 'DIFF_NONE', 'instruction': {'address': 0, 'formatted': 'ret'}}]
    monkeypatch.setattr(verify, 'objdiff', lambda *a: (
        {'match_percent': 100.0, 'instructions': ins}, {'instructions': ins}, ''))
    raw = bytearray(base)
    raw[10:14] = raw[19:23] = b'\0\0\0\0'
    vftable = symbol.replace('??_G', '??_7').replace('@@UAEPAXI@Z', '@@6B@')
    (tmp_path / 'u.obj').write_bytes(coff.write_object(bytes(raw), symbol, [
        (10, vftable, coff.REL_DIR32), (19, '??3@YAXPAX@Z', coff.REL_REL32)]))
    (tmp_path / 'u.asm').write_text(listing(symbol))
    path = write(tmp_path, symbol)
    unit = dict(rel='u.cpp', path=path, file=path, line=1, other_lines=[], symbol=symbol)
    build = dict(obj=str(tmp_path / 'u.obj'), listing=str(tmp_path / 'u.asm'),
                 out_dir=str(tmp_path))
    fn = SimpleNamespace(address=FN, name=NAME, size=len(base), mangled='')
    return verify.score_function(fn, unit, build, image or exe(), FakeIndex(), recorded=recorded)


def test_a_deleting_destructor_symbol_gives_its_kind_and_class():
    assert deleting.of_symbol(BOX) == ('scalar', '?$tBox@H')
    assert deleting.of_symbol(BOX_VECTOR) == ('vector', '?$tBox@H')
    assert deleting.of_symbol('??_GtShip@nFleet@@UAEPAXI@Z') == ('scalar', 'tShip@nFleet')
    assert deleting.of_symbol('??_F?$tBox@H@@QAEXXZ') is None
    assert deleting.of_symbol('??1?$tBox@H@@UAE@XZ') is None


def test_an_expanded_deleting_destructor_is_claimed_by_its_symbol(tmp_path):
    path = write(tmp_path, BOX)
    assert source.symbol_for_claim(listing(BOX), path, 1, [], name=NAME) == BOX
    # The same once landing has recorded the symbol: it is then the evidence.
    assert source.symbol_for_claim(listing(BOX), path, 1, [], recorded={'symbol': BOX}) == BOX


def test_a_deleting_destructor_that_calls_its_destructor_keeps_the_stacked_form(tmp_path):
    text = listing(BOX, '\tcall\t??1?$tBox@H@@UAE@XZ\n')
    with pytest.raises(source.SourceError, match='which calls .*stacked on its class'):
        source.symbol_for_claim(text, write(tmp_path, BOX), 1, [], name=NAME)
    # A base's destructor is another class's: the class's own is still expanded.
    text = listing(BOX, '\tcall\t??1tBase@@UAE@XZ\n')
    assert source.symbol_for_claim(text, write(tmp_path, BOX), 1, [], name=NAME) == BOX


def destructor(name, body=''):
    return f'{name} PROC NEAR\t; COMDAT\n{body}\tret\t0\n{name} ENDP\n'


def test_one_that_calls_a_destructor_with_no_source_line_is_claimed_by_its_symbol(tmp_path):
    # The compiler wrote both, so no destructor definition leads to it.
    text = (listing(BOX, '\tcall\t??1?$tBox@H@@UAE@XZ\n')
            + destructor('??1?$tBox@H@@UAE@XZ', '\tjmp\t??1tBase@@UAE@XZ\n'))
    assert source.symbol_for_claim(text, write(tmp_path, BOX), 1, [], name=NAME) == BOX


def test_one_that_calls_a_written_destructor_keeps_the_stacked_form(tmp_path):
    text = (listing(BOX, '\tcall\t??1?$tBox@H@@UAE@XZ\n')
            + destructor('??1?$tBox@H@@UAE@XZ', '\n; 3    : int after;\n\n'))
    assert dict(source.listing_line_records(text))['??1?$tBox@H@@UAE@XZ'] == [('u.cpp', 3)]
    with pytest.raises(source.SourceError, match='which calls .*stacked on its class'):
        source.symbol_for_claim(text, write(tmp_path, BOX), 1, [], name=NAME)


def test_the_other_kind_of_deleting_destructor_is_refused(tmp_path):
    with pytest.raises(source.SourceError, match='is a deleting destructor'):
        source.symbol_for_claim(listing(BOX_VECTOR), write(tmp_path, BOX_VECTOR), 1, [], name=NAME)


def test_the_right_class_with_the_originals_bytes_is_exact(tmp_path, monkeypatch, data_symbols):
    res = score(tmp_path, monkeypatch, BOX, code(BOX_VFTABLE))
    assert (res['error'], res['exact'], res['score'], res['symbol']) == (None, True, 100.0, BOX)


def test_another_class_is_refused_though_its_bytes_agree(tmp_path, monkeypatch, data_symbols):
    res = score(tmp_path, monkeypatch, CRATE, code(BOX_VFTABLE))
    assert (res['exact'], res['score']) == (False, 0.0)
    assert res['error'] == (
        f"the annotation names {CRATE}, but no slot of that class's vftable (0x00401110) holds "
        "0x00401000: it is another class's")


def test_a_class_without_a_named_vftable_is_refused(tmp_path, monkeypatch, data_symbols):
    res = score(tmp_path, monkeypatch, '??_GtCrate@@UAEPAXI@Z', code(BOX_VFTABLE))
    assert res['exact'] is False and 'has no vftable of that class' in res['error']


def test_the_right_class_with_other_bytes_is_not_exact(tmp_path, monkeypatch, data_symbols):
    res = score(tmp_path, monkeypatch, BOX, code(BOX_VFTABLE, epilogue='5fc20400'))
    assert res['exact'] is False
    assert res['error'] == 'objdiff reports 100% but the strict byte/relocation check does not'


def test_slots_end_at_the_next_vftable_and_at_a_value_outside_the_code():
    image, text = exe(), (0x401000, 0x401140)
    assert verify.vftable_slots(image, BOX_VFTABLE, CRATE_VFTABLE, text) == [0x401000, 0x401050]
    assert verify.vftable_slots(image, BOX_VFTABLE, 0x401104, text) == [0x401000]


def test_only_vftable_rows_are_read_and_a_missing_file_gives_none(data_symbols, tmp_path):
    assert symtab.load_vftables() == {0x401100: '??_7?$tBox@H@@6B@', 0x401110: '??_7?$tBox@D@@6B@'}
    assert symtab.load_vftables(str(tmp_path / 'absent.tsv')) == {}
