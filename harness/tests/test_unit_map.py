"""The unit map is read once per run, and again when the file changes."""
import builtins
import os

import pytest

from harness.lib import claims

HEAD = 'first\tlast\tunit\n'


def _write(path, text, mtime_ns):
    path.write_text(HEAD + text)
    os.utime(path, ns=(mtime_ns, mtime_ns))


def test_the_map_is_read_once_while_the_file_is_unchanged(tmp_path, monkeypatch):
    tsv = tmp_path / 'UNITS.tsv'
    _write(tsv, '0x00401000\t0x00401010\ta.cpp\n0x00401020\t0x00401030\tb.cpp\n', 1_000)
    opened = []
    real = builtins.open

    def counting(path, *args, **kwargs):
        opened.append(str(path))
        return real(path, *args, **kwargs)

    monkeypatch.setattr(builtins, 'open', counting)
    want = ((0x401000, 0x401010, 'a.cpp'), (0x401020, 0x401030, 'b.cpp'))
    assert claims.read_unit_map(str(tsv)) == want
    assert claims.read_unit_map(str(tsv)) == want
    assert opened.count(str(tsv)) == 1


def test_a_changed_file_is_read_again(tmp_path):
    tsv = tmp_path / 'UNITS.tsv'
    _write(tsv, '0x00401000\t0x00401010\ta.cpp\n', 1_000)
    assert claims.read_unit_map(str(tsv)) == ((0x401000, 0x401010, 'a.cpp'),)
    # The same size: only the time tells the two apart.
    _write(tsv, '0x00401000\t0x00401010\tb.cpp\n', 2_000)
    assert claims.read_unit_map(str(tsv)) == ((0x401000, 0x401010, 'b.cpp'),)


def test_two_maps_are_kept_apart_and_a_missing_one_is_an_error(tmp_path):
    one, two = tmp_path / 'one.tsv', tmp_path / 'two.tsv'
    _write(one, '0x00401000\t0x00401010\ta.cpp\n', 1_000)
    _write(two, '0x00401000\t0x00401010\tb.cpp\n', 1_000)
    assert claims.read_unit_map(str(one))[0][2] == 'a.cpp'
    assert claims.read_unit_map(str(two))[0][2] == 'b.cpp'
    one.unlink()
    with pytest.raises(OSError):
        claims.read_unit_map(str(one))
