"""ghidra/scripts/mark_eh_handlers.py: the exception handlers take the kind eh-funclet.

The code and the rows are made up here. No retail file is read.
"""
import importlib.util
import pathlib
import struct

import pytest

ROOT = pathlib.Path(__file__).resolve().parents[1]
spec = importlib.util.spec_from_file_location('mark_eh_handlers',
                                              ROOT / 'ghidra/scripts/mark_eh_handlers.py')
meh = importlib.util.module_from_spec(spec)
spec.loader.exec_module(meh)

FRAME_HANDLER = 0x402000
INFO = 0x403000
MAGIC = struct.pack('<I', 0x19930520)


def handler(at, info=INFO, target=FRAME_HANDLER):
    return b'\xb8' + struct.pack('<I', info) + b'\xe9' + struct.pack('<i', target - (at + 10))


def row(address, size=10, kind='function'):
    return dict(address=f'{address:08x}', size=str(size), name=f'FUN_{address:08x}', kind=kind)


def kinds(rows, code, info=MAGIC):
    memory = {INFO: info, **code}

    def read(a, n):
        return next((b[a - at:a - at + n] for at, b in memory.items() if at <= a < at + len(b)), b'')
    new, count = meh.mark(rows, read, FRAME_HANDLER)
    assert [r['address'] for r in new] == [r['address'] for r in rows]
    return [r['kind'] for r in new], count


@pytest.mark.parametrize('kind', ['function', 'thunk'])
def test_a_handler_is_marked(kind):
    assert kinds([row(0x401000, kind=kind)], {0x401000: handler(0x401000)}) == (['eh-funclet'], 1)


def test_a_marked_handler_is_not_counted_again():
    assert kinds([row(0x401000, kind='eh-funclet')], {0x401000: handler(0x401000)}) == (['eh-funclet'], 0)


@pytest.mark.parametrize('size, code, info', [
    (15, handler(0x401000) + bytes(5), MAGIC),                      # a longer function
    (10, handler(0x401000, target=0x402010), MAGIC),                # a jump to something else
    (10, handler(0x401000), struct.pack('<I', 0x19930521)),         # no FuncInfo record
    (10, handler(0x401000, info=0x500000), MAGIC),                  # an address outside the image
    (10, b'\xb9' + handler(0x401000)[1:], MAGIC),                   # another register
    (10, handler(0x401000)[:5] + b'\xe8' + handler(0x401000)[6:], MAGIC),   # a call
])
def test_anything_else_stays_a_function(size, code, info):
    assert kinds([row(0x401000, size)], {0x401000: code}, info) == (['function'], 0)
