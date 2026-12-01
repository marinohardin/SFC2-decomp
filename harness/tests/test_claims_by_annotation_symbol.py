"""The symbol form of a claim: a function the compiler generates with no source line (a default
constructor closure) is claimed by the decorated symbol written after the address. Invented
listings, sources and symbols; expected values written out by hand."""
from types import SimpleNamespace

import pytest

from harness.lib import guard, source, verify

CLOSURE = '??_F?$tBox@H@@QAEXXZ'
CTOR = '??0?$tBox@H@@QAE@ABH@Z'
OWNER = '??0tOwner@@QAE@XZ'

# A unit whose class tOwner holds an array of tBox<int>: VC6 compiled tOwner's constructor
# (with line records), and the closure and tBox's constructor with none.
LISTING = """\
; File u.cpp
??0tOwner@@QAE@XZ PROC NEAR\t; tOwner::tOwner, COMDAT

; 12   : {

\tpush\tOFFSET FLAT:??_F?$tBox@H@@QAEXXZ
\tret\t0
??0tOwner@@QAE@XZ ENDP
??_F?$tBox@H@@QAEXXZ PROC NEAR\t; tBox<int>::`default constructor closure', COMDAT
\tpush\tebp
\tcall\t??0?$tBox@H@@QAE@ABH@Z
\tret\t0
??_F?$tBox@H@@QAEXXZ ENDP
"""

SOURCE = """\
class tOwner;

// FUNCTION: STARFLEETOP 0x00401000
tOwner::tOwner()
{
}

// a comment may sit above it
// FUNCTION: STARFLEETOP 0x00401020 ??_F?$tBox@H@@QAEXXZ

int after;
"""


def obj(*names):
    return SimpleNamespace(by_name={n: SimpleNamespace(section=1) for n in names})


def fn():
    return SimpleNamespace(mangled='', name='FUN_00401020')


def unit(path, line, others, symbol):
    return dict(path=str(path), file=str(path), line=line, other_lines=others, symbol=symbol)


def test_the_annotation_pattern_reads_an_optional_decorated_symbol():
    m = source.ANNOTATION.match('// FUNCTION: STARFLEETOP 0x00401020 ' + CLOSURE)
    assert (m.group(1), m.group(2), m.group(3), m.group(4)) == (
        'FUNCTION', 'STARFLEETOP', '00401020', CLOSURE)
    m = source.ANNOTATION.match('// FUNCTION: STARFLEETOP 0x00401000')
    assert m.group(3) == '00401000' and m.group(4) is None
    # Text that is not a decorated symbol is not a claim at all, as before.
    assert source.ANNOTATION.match('// FUNCTION: STARFLEETOP 0x00401000 see above') is None


def test_scan_gives_the_symbol_form_its_symbol_and_the_plain_form_none(tmp_path):
    (tmp_path / 'u.cpp').write_text(SOURCE)
    found = source.scan_annotations(str(tmp_path), 'STARFLEETOP')
    assert sorted(found) == [0x00401000, 0x00401020]
    assert found[0x00401000][0].symbol is None
    assert (found[0x00401020][0].kind, found[0x00401020][0].line,
            found[0x00401020][0].symbol) == ('FUNCTION', 9, CLOSURE)


def test_the_symbol_form_claims_the_generated_function_it_names(tmp_path):
    p = tmp_path / 'u.cpp'
    p.write_text(SOURCE)
    assert verify.claim_symbol(fn(), unit(p, 9, [3], CLOSURE), obj(OWNER, CLOSURE, CTOR),
                               LISTING) == (CLOSURE, 'annotation')
    # The symbol table's row before landing (a stand-in's symbol) does not override it.
    assert verify.claim_symbol(fn(), unit(p, 9, [3], CLOSURE), obj(OWNER, CLOSURE, CTOR),
                               LISTING, table_symbol='?fn_00401020@@YAXXZ') == (CLOSURE, 'annotation')
    # The listing rule, which the object lift uses, reads the symbol from the line too.
    assert source.symbol_for_claim(LISTING, str(p), 9, [3]) == CLOSURE


def test_the_symbol_form_on_a_function_with_source_lines_is_refused(tmp_path):
    p = tmp_path / 'u.cpp'
    p.write_text(SOURCE.replace(CLOSURE, OWNER))
    with pytest.raises(source.SourceError) as e:
        verify.claim_symbol(fn(), unit(p, 9, [3], OWNER), obj(OWNER, CLOSURE), LISTING)
    assert str(e.value) == (
        f'the annotation at line 9 names {OWNER}, which has source lines (line 12 of u.cpp): the '
        'symbol form is for functions the compiler generates with no source line; claim this one '
        'on the line before its definition')


def test_the_symbol_form_naming_what_the_object_does_not_define_is_refused(tmp_path):
    p = tmp_path / 'u.cpp'
    p.write_text(SOURCE)
    with pytest.raises(source.SourceError) as e:
        verify.claim_symbol(fn(), unit(p, 9, [3], CLOSURE), obj(OWNER, CTOR), LISTING)
    assert str(e.value) == f"the annotation names {CLOSURE}, which the unit's object does not define"
    undefined = SimpleNamespace(by_name={CLOSURE: SimpleNamespace(section=0)})
    with pytest.raises(source.SourceError):
        verify.claim_symbol(fn(), unit(p, 9, [3], CLOSURE), undefined, LISTING)


def test_the_symbol_form_naming_what_the_listing_lacks_is_refused(tmp_path):
    p = tmp_path / 'u.cpp'
    p.write_text(SOURCE)
    with pytest.raises(source.SourceError) as e:
        source.symbol_for_claim(LISTING.replace(CLOSURE, '??_F?$tBox@D@@QAEXXZ'), str(p), 9, [3])
    assert str(e.value) == (f'the annotation at line 9 names {CLOSURE}, but the unit compiles no '
                            'function of that name')


@pytest.mark.parametrize('text,line,other', [
    # Directly above the next definition's annotation.
    (SOURCE.replace('\nint after;', '// FUNCTION: STARFLEETOP 0x00401040\nint after;'), 9, 10),
    # Below another annotation, with only a comment between.
    (SOURCE.replace('// a comment may sit above it',
                    '// FUNCTION: STARFLEETOP 0x00401010\n// a comment'), 10, 8),
])
def test_the_symbol_form_stands_alone(tmp_path, text, line, other):
    p = tmp_path / 'u.cpp'
    p.write_text(text)
    with pytest.raises(source.SourceError) as e:
        source.symbol_for_claim(LISTING, str(p), line, [3, other])
    assert str(e.value) == (f'the annotation at line {line} names a symbol, so it stands alone; '
                            f'line {other} stacks another annotation on it')


def test_a_deleting_destructor_keeps_its_stacked_form(tmp_path):
    p = tmp_path / 'u.cpp'
    p.write_text(SOURCE)
    with pytest.raises(source.SourceError, match='is a deleting destructor'):
        source.symbol_for_claim(LISTING, str(p), 9, [3], name='tBox::scalar_deleting_destructor')



def test_the_guard_reads_a_claim_by_symbol_as_a_claim_on_its_address():
    text = f'// FUNCTION: STARFLEETOP 0x00401000\n// FUNCTION: STARFLEETOP 0x00401020 {CLOSURE}\n'
    assert guard.other_claims(text, 0x00401000) == {('FUNCTION', 'STARFLEETOP', 0x00401020): 1}


def test_a_symbol_form_whose_line_claims_another_function_is_refused(tmp_path, monkeypatch):
    p = tmp_path / 'u.cpp'
    p.write_text(SOURCE)
    monkeypatch.setattr(source, 'symbol_for_claim', lambda *a, **k: OWNER)
    with pytest.raises(source.SourceError, match=r'names \?\?_F\?\$tBox@H@@QAEXXZ, but its line '
                                                 r'claims \?\?0tOwner@@QAE@XZ'):
        verify.claim_symbol(fn(), unit(p, 9, [3], CLOSURE), obj(OWNER, CLOSURE, CTOR), LISTING)
