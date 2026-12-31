"""Every piece of x86 assembly in op/ is marked, described and listed in op/X86_ASSEMBLY.tsv.

A port to another processor has to replace all of it, and finds it by the marker comment or by the
list. These tests fail when the code, the markers and the list disagree. They only read text.
The list also names the routines that op/ has no code for yet, with `not written yet` for the file.
"""
import pathlib
import re

REPO = pathlib.Path(__file__).resolve().parent.parent
OP = REPO / 'op'
LIST = OP / 'X86_ASSEMBLY.tsv'

MARKER = re.compile(r'// X86-ASSEMBLY: a port to any other processor must replace this (function|helper)\.$')
ASM = re.compile(r'\b(?:__asm|_asm|__emit|_emit|naked)\b')
ADDRESS = re.compile(r'// (?:FUNCTION: STARFLEETOP |Unclaimed \(STARFLEETOP )0x([0-9a-f]{8})\b')
LABELS = ('Does', 'In', 'Out', 'Changes', 'Uses', 'Replace with')
COLUMNS = ['address', 'name', 'file', 'group', 'instruction set', 'does', 'replace with']
GROUPS = ('game', 'compiler library', 'inline helper')
SETS = ('x86', 'x87', 'MMX', '3DNow!')
NOT_WRITTEN = 'not written yet'
SUFFIXES = ('.cpp', '.h', '.c', '.inl', '.hpp')


def code_only(text):
    """`text` with comments and strings blanked, line for line: a comment is no assembly."""
    def blank(match):
        return re.sub(r'[^\n]', ' ', match.group(0))
    return re.sub(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'', blank, text, flags=re.S)


def scan(text):
    """(routines, problems) of a source file. A marker opens a routine, which ends with the next
    line that starts with `}`, or, for macros, with the first line that is not part of one."""
    lines, code = text.split('\n'), code_only(text).split('\n')
    routines, problems = [], []
    current = None
    macro = False       # inside a #define, its continuation lines included

    def close():
        nonlocal current
        if current and not current['asm']:
            problems.append(f'line {current["line"]}: a marker without assembly below it')
        current = None

    for number, (line, plain) in enumerate(zip(lines, code), 1):
        directive = macro or plain.lstrip().startswith('#')
        macro = directive and plain.rstrip().endswith('\\')
        if 'X86-ASSEMBLY' in line:
            close()
            match = MARKER.match(line)
            if not match:
                problems.append(f'line {number}: a marker with other words than the fixed ones')
                continue
            current = {'line': number, 'kind': match.group(1), 'address': 'helper', 'labels': {}, 'code': [],
                       'asm': False, 'macros': False}
            label = None
            continue
        address = ADDRESS.match(line)
        if current and address:
            current['address'], label = '0x' + address.group(1), None
        elif current and not current['code'] and line.startswith('// '):
            field = re.match(r'// ([A-Z][a-z]+(?: with)?): (.+)', line)
            if field:
                label = field.group(1)
                current['labels'][label] = field.group(2)
            elif label and line.startswith('//   '):
                current['labels'][label] += ' ' + line[2:].strip()
        if current and current['macros'] and plain.strip() and not directive:
            close()
        if current and plain.strip():
            current['code'].append(plain)
            current['macros'] = current['macros'] or (directive and '#define' in plain)
        if ASM.search(plain):
            if current:
                current['asm'] = True
                if not current.get('listed'):
                    current['listed'] = True
                    routines.append(current)
            else:
                problems.append(f'line {number}: x86 assembly without a marker above the function')
        if current and plain.startswith('}'):
            close()
    close()
    return routines, problems


def check(files, rows):
    """The problems of source files ({path under op/: text}) against the list's rows."""
    problems, unused = [], [r for r in rows if r['file'] != NOT_WRITTEN]
    waiting = {r['address'] for r in rows if r['file'] == NOT_WRITTEN}
    for path, text in sorted(files.items()):
        for number, line in enumerate(text.split('\n'), 1):
            match = ADDRESS.match(line)
            if match and '0x' + match.group(1) in waiting:
                problems.append(f'{path}: line {number}: the list says 0x{match.group(1)} is not written yet')
        routines, found = scan(text)
        problems += [f'{path}: {p}' for p in found]
        for routine in routines:
            where = f'{path}: line {routine["line"]}'
            for label in LABELS:
                if not routine['labels'].get(label):
                    problems.append(f'{where}: no "{label}:" line')
            if (routine['address'] == 'helper') != (routine['kind'] == 'helper'):
                problems.append(f'{where}: a function has an address line and a helper has none')
            body = '\n'.join(routine['code'])
            mine = [r for r in unused if r['file'] == path and r['address'] == routine['address']
                    and re.search(r'\b' + re.escape(r['name']) + r'\s*\(', body)]
            if not mine:
                problems.append(f'{where}: no row of the list has this address, name and file ({routine["address"]})')
                continue
            unused.remove(mine[0])
            uses = routine['labels'].get('Uses', '').rstrip('.')
            if uses != mine[0]['instruction set']:
                problems.append(f'{where}: "Uses: {uses}", but the list says {mine[0]["instruction set"]}')
    problems += [f'list: {r["address"]} {r["name"]}: no such assembly in {r["file"]}' for r in unused]
    return problems


def read_list(text):
    lines = [line for line in text.splitlines() if line and not line.startswith('#')]
    assert lines[0].split('\t') == COLUMNS
    rows = []
    for line in lines[1:]:
        cells = line.split('\t')
        assert len(cells) == len(COLUMNS) and all(cells), line
        rows.append(dict(zip(COLUMNS, cells)))
    return rows


def sources():
    return {p.relative_to(OP).as_posix(): p.read_text(encoding='utf-8', errors='replace')
            for p in OP.rglob('*') if p.suffix in SUFFIXES}


def test_every_routine_is_marked_and_listed():
    assert check(sources(), read_list(LIST.read_text(encoding='utf-8'))) == []


def test_the_list_is_in_order_and_uses_its_own_words():
    rows = read_list(LIST.read_text(encoding='utf-8'))
    addresses = [r['address'] for r in rows]
    functions = [a for a in addresses if a != 'helper']
    assert functions == sorted(set(functions))
    assert addresses == functions + ['helper'] * (len(rows) - len(functions))
    for row in rows:
        assert row['group'] in GROUPS, row
        assert (row['group'] == 'inline helper') == (row['address'] == 'helper'), row
        assert all(word in SETS for word in row['instruction set'].split(', ')), row


# The checks themselves, on invented code.

GOOD = '''int plain() { return 1; }

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Adds one to a number.
// In: value.
// Out: the sum.
// Changes: eax.
// Uses: x86.
// Replace with: an addition,
//   nothing more.
__declspec(naked)
// FUNCTION: STARFLEETOP 0x00000010
int addOne(int value)
{
	__asm
	{
		mov eax, value
		inc eax
		ret
	}
}

// Mentions __asm and _emit in a comment only.
const char *text = "naked __asm";
'''
ROW = {'address': '0x00000010', 'name': 'addOne', 'file': 'a.cpp', 'group': 'game', 'instruction set': 'x86',
       'does': 'Adds one', 'replace with': 'an addition'}


def problems(text=GOOD, **changes):
    return check({'a.cpp': text}, [dict(ROW, **changes)])


def test_marked_and_listed_assembly_passes():
    assert problems() == []


def test_unmarked_assembly_fails():
    text = GOOD + '\nvoid stop()\n{\n	__asm int 3\n}\n'
    assert problems(text) == ['a.cpp: line 28: x86 assembly without a marker above the function']
    macro = GOOD + '\n#define STOP \\\n	__asm int 3\n'
    assert any('without a marker' in p for p in problems(macro))


def test_marker_without_assembly_fails():
    text = GOOD.replace('int plain()', '// X86-ASSEMBLY: a port to any other processor must replace this function.\nint plain()')
    assert any('a marker without assembly' in p for p in problems(text))


def test_changed_marker_fails():
    assert any('other words' in p for p in problems(GOOD.replace('must replace', 'may replace')))


def test_missing_row_and_stray_row_fail():
    assert any('no row of the list' in p for p in check({'a.cpp': GOOD}, []))
    assert check({'a.cpp': 'int plain();\n'}, [ROW]) == ['list: 0x00000010 addOne: no such assembly in a.cpp']


def test_row_without_code_yet():
    row = dict(ROW, file=NOT_WRITTEN)
    assert check({'a.cpp': 'int plain();\n'}, [row]) == []
    assert 'a.cpp: line 12: the list says 0x00000010 is not written yet' in check({'a.cpp': GOOD}, [row])


def test_wrong_name_file_address_or_instruction_set_fails():
    assert any('no row of the list' in p for p in problems(name='addTwo'))
    assert any('no row of the list' in p for p in problems(file='b.cpp'))
    assert any('no row of the list' in p for p in problems(address='0x00000020'))
    assert any('but the list says' in p for p in problems(**{'instruction set': 'x86, MMX'}))


def test_missing_line_of_the_description_fails():
    assert any('no "Replace with:" line' in p for p in problems(GOOD.replace('// Replace with: an addition,\n//   nothing more.\n', '')))


def test_unclaimed_function_and_helper():
    unclaimed = GOOD.replace('// FUNCTION: STARFLEETOP 0x00000010', '// Unclaimed (STARFLEETOP 0x00000010): not whole.')
    unclaimed = unclaimed.replace('__declspec(naked)\n// Unclaimed (STARFLEETOP 0x00000010): not whole.',
                                  '// Unclaimed (STARFLEETOP 0x00000010): not whole.\n__declspec(naked)')
    assert problems(unclaimed) == []
    helper = GOOD.replace('// FUNCTION: STARFLEETOP 0x00000010\n', '').replace('replace this function.', 'replace this helper.')
    assert problems(helper, address='helper') == []
    assert any('has an address line' in p for p in problems(GOOD.replace('this function.', 'this helper.')))
