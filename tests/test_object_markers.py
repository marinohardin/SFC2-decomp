"""Tests for tools/object_markers.py on a hand-built image (no retail bytes).

The image is one .text section at 0x401000, 0x100 bytes, filled with `int3` (0xCC). The guarded
initializers below are written into it by hand; every expected address is worked out from those
offsets.
"""
import hashlib
import importlib.util
import os
import pathlib
import struct
import sys

import pytest

ROOT = pathlib.Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
spec = importlib.util.spec_from_file_location('marker_tool', ROOT / 'tools/object_markers.py')
tool = importlib.util.module_from_spec(spec)
spec.loader.exec_module(tool)

BASE = 0x400000
GUARD = 0x00c90010                          # invented; the guard most initializers test
OTHER = 0x00c90020                          # another guard, tested once


def initializer(test, setter):
    """test byte ptr [test], 1 / jne +7 / or byte ptr [setter], 1"""
    return (b'\xf6\x05' + struct.pack('<I', test) + b'\x01\x75\x07\x80\x0d'
            + struct.pack('<I', setter) + b'\x01')


def build_image():
    d = bytearray(b'\xcc' * 0x100)
    d[0x10:0x20] = initializer(GUARD, GUARD)        # marker at 0x401010
    d[0x40:0x50] = initializer(GUARD, GUARD)        # 0x401040
    d[0x58:0x68] = initializer(GUARD, GUARD)        # 0x401058, the second of a pair
    d[0x90:0xa0] = initializer(OTHER, OTHER)        # another guard: left out
    d[0xb0:0xc0] = initializer(GUARD, OTHER)        # two different guards: not the shape
    d[0xd0:0xe0] = initializer(GUARD, GUARD)        # 0x4010d0, after the last function
    raw = bytearray(0x200)
    raw[0:2] = b'MZ'
    struct.pack_into('<I', raw, 0x3C, 0x40)
    raw[0x40:0x44] = b'PE\0\0'
    struct.pack_into('<HHIIIHH', raw, 0x44, 0x14C, 1, 0, 0, 0, 0xE0, 0x102)
    struct.pack_into('<H', raw, 0x58, 0x10B)
    struct.pack_into('<I', raw, 0x58 + 28, BASE)
    struct.pack_into('<8sIIII', raw, 0x58 + 0xE0, b'.text', len(d), 0x1000, len(d), 0x200)
    return bytes(raw) + bytes(d)


FUNCTIONS = ('address,size,name,kind\n'
             '00401000,16,FUN_00401000,function\n'
             '00401030,8,Unwind@00401030,eh-funclet\n'      # before the first marker's pair ends
             '00401038,8,FUN_00401038,function\n'           # the first object's first function
             '00401070,8,Unwind@00401070,eh-funclet\n'      # a funclet after the second pair:
             '00401078,8,FUN_00401078,function\n'           # skipped for the next function
             '004010a0,8,FUN_004010a0,function\n')
EXPECTED = [(0x401010, 0x401038), (0x401040, 0x401078), (0x401058, 0x401078)]


def _functions(tmp_path):
    p = tmp_path / 'functions.csv'
    p.write_text(FUNCTIONS)
    return p


def test_scan_keeps_the_shape_with_one_guard_tested_by_most():
    guard, markers = tool.scan(build_image())
    assert guard == GUARD
    assert markers == [0x401010, 0x401040, 0x401058, 0x4010d0]


def test_each_marker_gets_the_first_function_after_it_that_is_no_funclet(tmp_path):
    fns = tool.read_functions(str(_functions(tmp_path)))
    assert tool.first_functions([0x401010, 0x401040, 0x401058, 0x4010d0], fns) == EXPECTED


def test_text_has_two_comment_lines_the_header_and_one_row_per_marker():
    out = tool.text(EXPECTED).split('\n')
    assert out[0].startswith('# ') and out[1].startswith('# ')
    assert out[2:] == ['marker\tfirst_function', '0x00401010\t0x00401038',
                       '0x00401040\t0x00401078', '0x00401058\t0x00401078', '']


def test_read_gives_each_first_function_once(tmp_path):
    p = tmp_path / 'markers.tsv'
    p.write_text(tool.text(EXPECTED))
    assert tool.read(str(p)) == {0x401038: 0x401010, 0x401078: 0x401058}
    assert tool.read(str(tmp_path / 'absent.tsv')) == {}


def committed(tmp_path, rows=EXPECTED):
    exe = tmp_path / 'game.exe'
    exe.write_bytes(build_image())
    file = tmp_path / 'markers.tsv'
    file.write_text(tool.text(rows), encoding='utf-8', newline='')
    return exe, file


def test_generate_writes_the_file_check_accepts(tmp_path, capsys):
    exe, file = committed(tmp_path, [])
    fns = str(_functions(tmp_path))
    assert tool.main(['generate', '--exe', str(exe), '--out', str(file), '--functions', fns,
                      '--no-hash']) == 0
    assert file.read_text(encoding='utf-8') == tool.text(EXPECTED)
    assert tool.main(['check', '--exe', str(exe), '--file', str(file), '--functions', fns,
                      '--no-hash']) == 0
    assert capsys.readouterr().out.endswith(f'ok: 3 markers (guard 0x00c90010) in {file}\n')


def test_check_fails_when_the_file_differs(tmp_path, capsys):
    exe, file = committed(tmp_path, EXPECTED[:-1])
    rc = tool.main(['check', '--exe', str(exe), '--file', str(file),
                    '--functions', str(_functions(tmp_path)), '--no-hash'])
    assert rc == 1 and ('differs from the executable at line 6: run python3 '
                        'tools/object_markers.py generate') in capsys.readouterr().out


def test_check_skips_with_an_info_line_when_there_is_no_executable(tmp_path, capsys):
    rc = tool.main(['check', '--exe', str(tmp_path / 'none.exe'), '--file', str(tmp_path / 'f.tsv')])
    assert rc == 0 and capsys.readouterr().out.startswith('INFO no executable at ')


def test_the_executable_is_held_to_the_retail_hash(tmp_path, capsys):
    exe, _ = committed(tmp_path)
    hashes = tmp_path / 'hashes.sha256'
    hashes.write_text('0' * 64 + '  game/StarFleetOP.exe\n')
    assert tool.exe_hash_problem(str(exe), str(hashes), 'game/StarFleetOP.exe') \
        .endswith('is not the retail file (sha256 ' + hashlib.sha256(exe.read_bytes()).hexdigest() + ')')
    good = tmp_path / 'good.sha256'
    good.write_text(hashlib.sha256(exe.read_bytes()).hexdigest() + '  game/StarFleetOP.exe\n')
    assert tool.exe_hash_problem(str(exe), str(good), 'game/StarFleetOP.exe') is None


@pytest.mark.retail
@pytest.mark.skipif(not os.path.isfile(tool.paths.EXE), reason='needs the exe from the install')
def test_committed_markers_are_what_the_executable_gives(capsys):
    assert tool.main(['check']) == 0
