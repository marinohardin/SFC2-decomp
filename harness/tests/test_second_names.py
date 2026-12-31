"""A second name of a shared body counts only with a written proof whose evidence holds."""
import os
import struct

import pytest
from conftest import make_pe
from harness.lib import coff, funcs, paths, secondnames, symtab, target, verify

from test_claimed_addresses import CALLEE, FN, OTHER, RELOCS, SYM, first_status, index
from test_target import BASE_CODE, exe_code

HEAD = 'address\tsymbol\tevidence\twhere\tproof\n'
PROOF = 'Slot 1 of the class vftable at 0x00401020 holds it, and the caller passes an object of the class.'
VIRTUAL = '?GetIt@tThing@nSpace@@UAEHXZ'
VFTABLE = '??_7tThing@nSpace@@6B@'
KNOWN = {'tThing', 'nSpace'}


def listed(tmp_path, *rows):
    p = tmp_path / 'second_names.tsv'
    p.write_text('# a comment\n' + HEAD + ''.join('\t'.join(r) + '\n' for r in rows))
    return str(p)


def row(symbol=VIRTUAL, address='0x00401200', evidence='vftable', where='0x00401020+1', proof=PROOF):
    return dict(address=address, symbol=symbol, evidence=evidence, where=where, proof=proof)


def exe_with_vftable(*slots):
    """An image whose bytes at 0x00401020 are `slots`."""
    return coff.PeImage(make_pe(b'\xcc' * 32 + struct.pack(f'<{len(slots)}I', *slots) + b'\0' * 32))


# The list

def test_no_file_means_no_rows(tmp_path):
    assert secondnames.load(str(tmp_path / 'none.tsv')) == []


def test_a_row_is_read(tmp_path):
    r = row()
    assert secondnames.load(listed(tmp_path, tuple(r.values()))) == [r]


@pytest.mark.parametrize('change, message', [
    ({'proof': ''}, 'needs a written proof'),
    ({'proof': 'same body'}, 'needs a written proof'),
    ({'proof': ' ' * 80}, 'needs a written proof'),
    ({'proof': 'The body at 0x00401200 is the same as the one of this class, as every caller of it shows.'},
     'cites no address but'),
    ({'proof': 'The body is the same as the one of this class, as every caller of it in the exe shows.'},
     'cites no address but'),
    ({'evidence': 'looks right'}, 'is not one of vftable, sdk-library, compiler-library'),
    ({'address': '401200'}, 'is not an address'),
    ({'symbol': 'fn_00401200'}, 'not a decorated'),
])
def test_a_row_without_proof_or_with_a_bad_cell_is_refused(tmp_path, change, message):
    with pytest.raises(secondnames.SecondNameError, match=message):
        secondnames.load(listed(tmp_path, tuple({**row(), **change}.values())))


def test_a_missing_proof_cell_and_a_repeated_row_are_refused(tmp_path):
    r = tuple(row().values())
    with pytest.raises(secondnames.SecondNameError, match='4 cells'):
        secondnames.load(listed(tmp_path, r[:4]))
    with pytest.raises(secondnames.SecondNameError, match='listed twice'):
        secondnames.load(listed(tmp_path, r, r))


# The evidence

def test_a_vftable_slot_that_holds_the_address_proves_the_name():
    exe = exe_with_vftable(0x401100, 0x401200)
    assert secondnames.check(row(), exe, {0x401020: VFTABLE}, [], KNOWN) is None


@pytest.mark.parametrize('change, vftables, message', [
    ({'where': '0x00401020+0'}, {0x401020: VFTABLE}, 'holds 0x00401100'),
    ({'where': '0x00401020'}, {0x401020: VFTABLE}, 'is not 0x<vftable>'),
    ({}, {0x401020: '??_7tOther@@6B@'}, 'not ' + VFTABLE.replace('?', r'\?')),
    ({}, {}, 'nothing'),
    ({}, {0x401020: VFTABLE, 0x401024: '??_7tOther@@6B@'}, 'past the end'),
    ({'symbol': '?GetIt@tThing@nSpace@@QAEHXZ'}, {0x401020: VFTABLE}, 'not a virtual member'),
    ({'symbol': '?vfunction9@tThing@nSpace@@UAEHXZ'}, {0x401020: VFTABLE}, 'is slot 8'),
])
def test_a_vftable_that_does_not_show_the_name_is_refused(change, vftables, message):
    import re
    why = secondnames.check(row(**change), exe_with_vftable(0x401100, 0x401200), vftables, [], KNOWN)
    assert re.search(message, why)


def library(tmp_path, tier='exact+ctx', address='00401200', symbol=SYM):
    p = tmp_path / 'lib.tsv'
    p.write_text('address\tsize\tmangled_name\tlibrary\ttier\tscore\tnotes\n'
                 f'{address}\t16\t{symbol}\tx.lib\t{tier}\t0.8\t\n')
    return [str(p)]


def test_a_library_match_of_the_symbol_at_the_address_proves_the_name(tmp_path):
    r = row(symbol=SYM, evidence='sdk-library', where='lib.tsv')
    assert secondnames.check(r, None, {}, library(tmp_path), KNOWN) is None


def test_a_library_match_shows_only_that_the_name_is_possible(tmp_path):
    # Two unrelated symbols of one tiny body are both listed at the address, so both pass this
    # check: the written proof is what tells them apart, and load() refuses a row without one.
    other = '?mDone@tOther@@UAEXXZ'
    lib = library(tmp_path)
    with open(lib[0], 'a') as f:
        f.write(f'00401200\t16\t{other}\tx.lib\texact+ctx\t0.8\t\n')
    for symbol in (SYM, other):
        r = row(symbol=symbol, evidence='sdk-library', where='lib.tsv')
        assert secondnames.check(r, None, {}, lib, KNOWN | {'tOther'}) is None


@pytest.mark.parametrize('lib', [{'tier': 'fuzzy'}, {'address': '00401300'}, {'symbol': OTHER}])
def test_another_library_match_proves_nothing(tmp_path, lib):
    r = row(symbol=SYM, evidence='sdk-library', where='lib.tsv')
    assert 'does not match' in secondnames.check(r, None, {}, library(tmp_path, **lib), KNOWN)
    r['where'] = 'my_notes.tsv'
    assert 'not an SDK match table' in secondnames.check(r, None, {}, library(tmp_path, **lib), KNOWN)


CODE = b'\x51\x8b\xc4\xc3'     # an invented four-byte routine
CODE_SHA = '989c0ec3c24a80ccb9a173d84ff1aa5c3f4a9212950370918667803d9a80451a'


def compiler_library(tmp_path, monkeypatch, code=CODE, symbol='__second'):
    """A library folder with one object, dir\\pair.obj, that defines `symbol`."""
    data = coff.write_object(code, symbol, [])
    names = b'dir\\pair.obj\0'

    def member(name, body):
        return name.ljust(16) + b' ' * 32 + str(len(body)).encode().ljust(10) + b'`\n' + body \
            + b'\n' * (len(body) & 1)
    (tmp_path / 'RT.LIB').write_bytes(b'!<arch>\n' + member(b'//', names) + member(b'/0', data))
    monkeypatch.setattr(paths, 'VC6_LIB', str(tmp_path))


def runtime_row(**change):
    return {**row(symbol='__second', address='0x00401020', evidence='compiler-library',
                  where=f'RT.LIB:pair.obj:4:{CODE_SHA}',
                  proof='The library object defines both names at offset 0, and 0x00401300 calls it.'),
            **change}


def exe_with_code(code=CODE):
    return coff.PeImage(make_pe(b'\xcc' * 32 + code + b'\0' * 32))


def test_a_runtime_routine_with_two_names_is_proven_by_its_object(tmp_path, monkeypatch):
    compiler_library(tmp_path, monkeypatch)
    assert secondnames.check(runtime_row(), exe_with_code(), {}, [], KNOWN) is None


def test_without_the_library_the_body_alone_is_checked(tmp_path, monkeypatch):
    monkeypatch.setattr(paths, 'VC6_LIB', str(tmp_path / 'none'))
    assert secondnames.check(runtime_row(), exe_with_code(), {}, [], KNOWN) is None
    why = secondnames.check(runtime_row(), exe_with_code(b'\x51\x8b\xc5\xc3'), {}, [], KNOWN)
    assert why == 'the 4 bytes at the address are not those of pair.obj'


@pytest.mark.parametrize('library, change, message', [
    ({}, {'symbol': '__other'}, 'does not define this symbol'),
    ({'code': b'\x51\x8b\xc5\xc3'}, {}, 'does not define this symbol'),
    ({'code': CODE + b'\x90'}, {}, 'does not define this symbol'),
    ({}, {'where': f'RT.LIB:other.obj:4:{CODE_SHA}'}, 'other.obj of RT.LIB does not define'),
    ({}, {'where': 'RT.LIB:pair.obj'}, 'is not <library>:<object>:<size>:<sha256>'),
])
def test_an_object_that_does_not_show_the_name_is_refused(tmp_path, monkeypatch, library, change,
                                                          message):
    compiler_library(tmp_path, monkeypatch, **library)
    assert message in secondnames.check(runtime_row(**change), exe_with_code(), {}, [], KNOWN)


def test_a_c_name_is_read_only_with_the_compiler_library(tmp_path):
    r = runtime_row()
    assert secondnames.load(listed(tmp_path, tuple(r.values()))) == [r]
    r['evidence'] = 'sdk-library'
    with pytest.raises(secondnames.SecondNameError, match='not a decorated'):
        secondnames.load(listed(tmp_path, tuple(r.values())))


def test_a_placeholder_class_is_refused():
    r = row(symbol='?GetIt@tObject_00401200@@UAEHXZ')
    assert 'placeholder class' in secondnames.check(r, None, {}, [], KNOWN)


# What a credit changes

def credited(tmp_path, idx, symbol=SYM):
    r = row(symbol=symbol, evidence='sdk-library', where='lib.tsv')
    return secondnames.credit(idx, [r], None, {}, library(tmp_path, symbol=symbol), KNOWN)


@pytest.mark.parametrize('names', [
    [(CALLEE, 'first', OTHER)],                             # the symbol is known nowhere
    [(CALLEE, 'first', OTHER), (0x700000, 'copy', SYM)],    # it is known at another address
])
def test_a_proven_name_is_accepted_at_its_address_only(tmp_path, names):
    idx = index(tmp_path, names)
    assert first_status(idx)[0] == 'mismatch'
    assert credited(tmp_path, idx) == []
    assert first_status(idx) == ('ok', 'proven second name')
    assert idx.names_at[CALLEE] == {OTHER}                  # the evidence itself is unchanged
    if len(names) == 2:
        assert first_status(idx, callee=0x401300)[0] == 'mismatch'


def test_an_unproven_row_gives_an_error_and_no_credit(tmp_path):
    idx = index(tmp_path, [(CALLEE, 'first', OTHER)])
    r = row(symbol=SYM, evidence='sdk-library', where='lib.tsv')
    errors = secondnames.credit(idx, [r], None, {}, library(tmp_path, tier='fuzzy'), KNOWN)
    assert len(errors) == 1 and 'is not proven' in errors[0]
    assert idx.proven == {} and first_status(idx)[0] == 'mismatch'


def test_one_symbol_still_stands_for_one_address_in_a_function(tmp_path):
    # the first call reaches an unnamed address, the second the proven one
    idx = index(tmp_path, [(CALLEE, 'first', OTHER)])
    credited(tmp_path, idx)
    assert target._check(SYM, _extern(), _section(), 0, 0x401300, FN, idx, {})[0] == 'unverified'
    assert target._check(SYM, _extern(), _section(), 0, CALLEE, FN, idx, {SYM: 0x401300})[0] == 'mismatch'


def _extern():
    import types
    return types.SimpleNamespace(section=0, value=0)


def _section():
    import types
    return types.SimpleNamespace(number=1)


def test_a_proven_name_classes_a_call_as_folded_and_changes_the_score_key(tmp_path):
    idx = index(tmp_path, [(CALLEE, 'first', OTHER)])
    assert verify.claim_credits(idx) == ''
    credited(tmp_path, idx)
    b = {'symbol': SYM, 'target': f'0x{CALLEE:08x}'}
    assert verify.classify_break(b, 'a.cpp', {SYM: {'b.cpp'}}, idx)[0] == 'folded'
    assert verify.claim_credits(idx) == '{"claimed": [], "proven": [["?callee@@YAXXZ", [4198912]]]}'
    assert verify.claim_credits(idx, {OTHER: 1}) == ''


def test_a_run_stops_on_a_row_whose_proof_is_missing_or_wrong(tmp_path, monkeypatch):
    for cells in (tuple(row(proof='').values()),
                  tuple(row(symbol=SYM, evidence='sdk-library', where='none.tsv').values())):
        monkeypatch.setattr(paths, 'SECOND_NAMES', listed(tmp_path, cells))
        rep = verify.Report()
        assert verify.add_second_names(rep, index(tmp_path, []), None) is False
        assert rep.failed


def test_every_use_is_reported_with_its_proof(tmp_path):
    idx = index(tmp_path, [(CALLEE, 'first', OTHER)])
    credited(tmp_path, idx)
    rep = verify.Report()
    rep.results = [{'relocs': [{'detail': 'proven second name', 'symbol': SYM,
                                'exe_address': f'0x{CALLEE:08x}'}]}]
    verify.report_proven_credits(rep, idx, True)
    assert rep.proven_credits == [(SYM, '0x00401200', 1, PROOF)]
    rep.results = []
    verify.report_proven_credits(rep, idx, True)
    assert rep.proven_credits == [(SYM, '0x00401200', 0, PROOF)]


# The committed list

def test_the_committed_rows_are_proven_as_far_as_this_machine_can_check():
    rows = secondnames.load(os.path.join(paths.HARNESS, 'second_names.tsv'))
    assert rows and [r['address'] for r in rows] == sorted(r['address'] for r in rows)
    vftables = symtab.load_vftables()
    for r in rows:
        if r['evidence'] == 'sdk-library':
            assert secondnames.check(r, None, vftables, paths.SYMBOL_TSVS) is None
        elif r['evidence'] == 'compiler-library':
            if os.path.isfile(paths.EXE):
                with open(paths.EXE, 'rb') as f:
                    assert secondnames.check(r, coff.PeImage(f.read()), vftables, []) is None
        else:
            assert int(r['where'].split('+')[0], 16) in vftables
