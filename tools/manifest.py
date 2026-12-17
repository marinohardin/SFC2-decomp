#!/usr/bin/env python3
"""The manifest of decompiled functions and the native build's override table (DESIGN §6.3).

Scans `op/` for the annotations `harness/SRC_LAYOUT.md` defines and writes:

- `op/manifest.tsv`: one row per claimed address: address, size (from
  `ghidra/exports/functions.csv`), symbol, source file, compile modes (DESIGN §7.2), and the
  decorated symbol the claim compiles to (the symbol table's `claim` row; empty when it has none).
  `// FUNCTION:` claims a function for both modes, `vc6 guest`, once
  `analysis/results/matched_set.json` records it exact; until then it is `partial`: kept in op/
  and scored, but its lifted body stays in the native build. A unit may mix the two: /O1 puts each
  function in its own COMDAT section, the object lift places only claimed sections and what they
  reference, and an exact function's call to a partial one resolves to the exe's address its own
  original bytes give (tools/objlift/placement.py). `// STUB:` is `stub`: compiled, not
  scored, and its lifted body stays in the native build.
- with `--override CPP` (the native build's; the port runs it, this repository commits no copy):
  the override table, for every function in guest mode, an entry point named like the
  lifted body it replaces (`sub_006FC5A0`) that takes the guest calling convention and calls the
  function compiled from the source; for every virtual member of a `// VTABLE:` class that has no
  body in op/, a dispatcher that calls through the guest vtable (op/port/guest.h, item 5);
  and the table `src/app/guest/override.h` declares.

An annotation may also sit above a global object's definition (`tINIMgr g_tINIMgr;`: one
declaration, ending in `;`, with no parameter list, outside any class). It then claims a function
VC6 generates from that line and that has no source line of its own. Several annotations may be
stacked above the line, one per generated function; counted upwards from the definition they are:

    1. the dynamic initializer (`_$E1`, the constructor call; its line record is the definition,
       which is why its annotation must be the one directly above the line),
    2. the atexit registration (the function that passes the destructor thunk to atexit),
    3. the atexit destructor (the thunk that destroys the object at exit).

Each gets a row whose symbol is the global's name and its role in parentheses
(`g_tINIMgr (dynamic initializer)`, `g_tINIMgr (atexit registration)`,
`g_tINIMgr (atexit destructor)`). Exact, it is `vc6` only: there is nothing to call from the
guest, so it has no entry point in override.cpp; not exact it is `partial`, a `// STUB:` `stub`.
Only the initializer has a line record in the /FAs listing; the harness and the object lift
find the registration (`_$E3` for a unit's first global) and the destructor (`_$E2`) from it
(`harness/lib/source.symbol_for_annotation`).

A member of a standard-library class that op/ does not declare (`std::string::append`, the
library's own copy that a game unit compiled from the compiler's headers) is read without its
class: exact it is `vc6` only, since the guest build has no declaration to take a member pointer
from; not exact `partial`, a `// STUB:` `stub`. The same holds for a template's definition or an
explicit specialization (`template<> ...`), for any definition with a template header (a member
template of a declared class included), and for a member of a class template's instance
(`nDatabase::tQuery<tShip>::~tQuery`), whose row keeps the class with its template arguments
(spelled `tCallback<tA, tB*>`): the scanner keeps no template declarations.

The scanner reads the original's style of C++ (one declaration per line, braces on their own or
at the end of a line); what it does not understand it reports rather than guesses:

- a virtual member's slot is its place in the class's declaration order after the base class's
  slots, an override taking its base's slot (VC6's rule for single inheritance). Overloaded
  virtuals and multiple bases are refused: VC6 orders them in ways not modelled yet;
- a member function is __thiscall and a free function or static member __cdecl. A definition
  written with another convention (`__stdcall`, `__fastcall`, `__pascal`, a window procedure or a
  thread entry, say) is read, but the guest's entry points use the default conventions only, so
  exact it is `vc6` (lifted, no entry point) and not exact `partial`.

A scalar or vector deleting destructor (`??_G` / `??_E`) is another function VC6 generates with
no source line of its own: it calls the class's destructor and then operator delete. Its one
claiming form is an annotation stacked on the class's out-of-class destructor definition,
directly above the definition or above the destructor's own annotation:

    // FUNCTION: STARFLEETOP 0x00708800
    // FUNCTION: STARFLEETOP 0x00708820
    tFileDatabaseMgr::~tFileDatabaseMgr()
    {

A class whose destructor is written inline in its body gets an out-of-class definition for
this. Which annotation is the deleting destructor is not read from the source but from the
evidence for its address: a `??_G` / `??_E` symbol, or a `scalar_deleting_destructor` /
`vector_deleting_destructor` name, in its `analysis/results/matched_set.json` entry or its
`functions.csv` row. Its row is named for what it is (`tFileDatabaseMgr::`scalar deleting
destructor'`); exact it is `vc6` only (nothing in the guest calls it by a C++ name, so it has no
entry point in override.cpp), not exact `partial`, a `// STUB:` `stub`. The harness finds the
compiled function the same way: the `??_G` / `??_E` that calls the destructor the stack sits on
(`harness/lib/source.symbol_for_claim`). All three read the evidence through
`harness/lib/deleting.kind`.

A function VC6 generates with no source line of its own and none of the forms above (a
default constructor closure, `??_F`, which `eh vector constructor iterator' is given for an array
of objects whose default constructor takes default arguments) is claimed by its decorated symbol
after the address, on an annotation that stands alone (no annotation directly above or below it,
comments aside), in the unit that compiles it:

    // FUNCTION: STARFLEETOP 0x004cf9b3 ??_F?$set@PAVtNotifiee@@...@std@@QAEXXZ

It claims nothing that follows it. Its row's symbol is the decorated symbol; exact it is `vc6`
only, as above, not exact `partial`, a `// STUB:` `stub`. The harness accepts it only when the
unit's object defines the symbol and its /FAs listing shows that function with no line records
(`harness/lib/source.generated_symbol`).

An annotation claims only what follows it, so these are refused rather than attached to
something else: a `FUNCTION:` or `STUB:` annotation above a class or inside a class body (other
than on a part binding, below), and one not followed by a definition, with only further
annotations and comments between (a blank line, a declaration or the end of the file).

An annotation may sit in a header (`.h`, `.inl`) when the original wrote the code there: an
inline destructor's deleting destructor (on its out-of-class `inline` definition, in the form
above), a part binding inside a class body (below). A header is not a unit, so the claim is
compiled in the unit `op/UNITS.tsv` assigns to its address (the row whose range holds it),
which must include the header, directly or through other headers; the row's source is that unit,
and anything else is refused (`harness/lib/claims.py`, which the harness and the object lift use
too). Its symbol is then found by the usual rule for its form, from the header's line records in
that unit's listing; an inline destructor's deleting destructor, which may have none, is the
`??_G` / `??_E` whose mangled class is the class named on the definition.

Usage: python3 tools/manifest.py [--game DIR] [--functions CSV] [--matched JSON] [--units TSV]
                                 [--manifest TSV] [--override CPP] [--only-override] [--check]
"""
import argparse
import csv
import json
import os
import re
import sys

REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, REPO)
from harness.lib import claims, deleting, paths, symtab  # noqa: E402  (the one rule for each claim form)
GAME = os.path.join(REPO, 'op')
FUNCTIONS_CSV = os.path.join(REPO, 'ghidra', 'exports', 'functions.csv')
# HARNESS_MATCHED_SET is a grind lane's own copy (harness/README.md, "Lanes commit source only"):
# the loop's whole-tree check reads the lane's scores, not develop's.
MATCHED = os.environ.get('HARNESS_MATCHED_SET') or os.path.join(REPO, 'analysis', 'results',
                                                               'matched_set.json')
MANIFEST = os.path.join(GAME, 'manifest.tsv')

MODULE = 'STARFLEETOP'
SOURCES = ('.cpp', '.c', '.h', '.inl')
COLUMNS = ('address', 'size', 'symbol', 'source', 'modes', 'decorated')
# Group 4, when present, is the decorated symbol of the symbol form (harness/SRC_LAYOUT.md):
# a compiler-generated function claimed by name. It claims its address like any other.
ANNOTATION = re.compile(r'^\s*//\s*(FUNCTION|STUB|VTABLE):\s*(\w+)\s+0x([0-9A-Fa-f]{1,8})(?:\s+([?_]\S*))?\s*$')
CLASS = re.compile(r'^\s*(?:class|struct)\s+(\w+(?:::\w+)*)\s*(?::(?!:)\s*(.*?))?\s*(\{)?\s*$')
# A class opened on the line that opens its namespace, after the close of the class above:
# `}; namespace nName { class tName`. The namespace qualifies the class.
NAMESPACE_CLASS = re.compile(r'^\s*((?:\}\s*;?\s*)*)namespace\s+(\w+)\s*\{\s*((?:class|struct)\s.*)$')
# A base, `[access] [virtual] Name[< args >]`; a template base is recorded by its template's name.
# a base: `[access] [virtual] Name[<args>][::Nested...]`, read as its name without the arguments
BASE = re.compile(r'^(?:(?:public|protected|private)\s+)?(?:virtual\s+)?([\w:]+)\s*(?:<.*>)?\s*((?:::\w+)*)$')
IDENT = re.compile(r'[A-Za-z_]\w*$')
CONVENTIONS = ('__stdcall', '__fastcall', '__pascal')
# A global object's definition: `[static] Type[<...>][*&] Name[[N]] [= value];`, no parameter list.
GLOBAL = re.compile(r'^(?:static\s+)?(?:const\s+)?([A-Za-z_][\w:]*(?:\s*<[^;()]*>)?(?:\s*[*&]+\s*|\s+))'
                    r'([A-Za-z_]\w*(?:::[A-Za-z_]\w*)*)\s*(?:\[[^\];()]*\]\s*)*(?:=[^;()]*)?;$')
NOT_A_TYPE = ('extern', 'typedef', 'using', 'friend', 'return', 'class', 'struct', 'union', 'enum',
              'namespace', 'template', 'delete', 'goto', 'break', 'continue', 'public', 'private',
              'protected')
# The functions VC6 generates from a global's definition, counted upwards from that line.
GLOBAL_ROLES = ('dynamic initializer', 'atexit registration', 'atexit destructor')


class ManifestError(Exception):
    pass


class NotAFunction(Exception):
    """A declaration with parentheses that is not a function: `ptr32( T ) fMember;`."""


def strip_code(line):
    """The line without string and character literals and without its // comment."""
    line = re.sub(r'"(?:\\.|[^"\\])*"', '""', line)
    line = re.sub(r"'(?:\\.|[^'\\])*'", "''", line)
    cut = line.find('//')
    return line if cut < 0 else line[:cut]


def split_top(text, sep=','):
    """Split at `sep` outside parentheses and angle brackets."""
    parts, depth, cur = [], 0, ''
    for ch in text:
        if ch in '(<[':
            depth += 1
        elif ch in ')>]':
            depth -= 1
        if ch == sep and depth == 0:
            parts.append(cur)
            cur = ''
        else:
            cur += ch
    if cur.strip():
        parts.append(cur)
    return [p.strip() for p in parts]


def param_type_and_name(param, index):
    """('const char*', 'raw_name') from 'const char* raw_name'; a name is made up when missing."""
    param = param.split('=')[0].strip()
    m = IDENT.search(param)
    head = param[:m.start()].strip() if m else param
    if m and head and not head.endswith('::') and head not in ('const', 'unsigned', 'signed'):
        return head, m.group(0)
    return param, 'a%d' % index


def strip_template_header(text):
    """(text without a leading `template <...>`, True if it had one). An explicit specialization
    (`template<>`) and a template's own definition are both read this way."""
    text = text.strip()
    m = re.match(r'template\s*<', text)
    if not m:
        return text, False
    depth = 0
    for k in range(m.end() - 1, len(text)):
        if text[k] == '<':
            depth += 1
        elif text[k] == '>':
            depth -= 1
            if depth == 0:
                return text[k + 1:].strip(), True
    raise ManifestError('unbalanced template header in %r' % text)


def normalize_qualifier(text):
    """One spelling of a scope that may carry template arguments: `tCallback< tA, tB* >` and
    `tCallback<tA,tB *>` are both `tCallback<tA, tB*>`."""
    text = ' '.join(text.split())
    text = re.sub(r'<\s+', '<', text)
    text = re.sub(r'\s+>', '>', text)
    text = re.sub(r'\s*,\s*', ', ', text)
    text = re.sub(r'\s+([*&])', r'\1', text)
    while '>>' in text:
        text = text.replace('>>', '> >')
    return text


def split_name(head):
    """(return type, qualified name) of a definition head up to its parameter list, or (head, None)
    when it ends in no name. A scope may carry template arguments (`tQuery<tShip>::~tQuery`,
    `std::vector< tHexPoint >::reserve`), which may hold `::` of their own."""
    m = re.search(r'(operator\s*(?:\(\)|[^\s\w(]+)|~?[A-Za-z_]\w*)$', head)
    if not m:
        return head, None
    parts, begin = [m.group(1).replace(' ', '')], m.start()
    while True:
        k = len(head[:begin].rstrip())
        if head[k - 2:k] != '::':
            break
        k = len(head[:k - 2].rstrip())
        end = k
        if k and head[k - 1] == '>':
            depth = 0
            for j in range(k - 1, -1, -1):
                if head[j] == '>':
                    depth += 1
                elif head[j] == '<':
                    depth -= 1
                    if depth == 0:
                        break
            else:
                return head, None
            k = len(head[:j].rstrip())
        ident = re.search(r'[A-Za-z_]\w*$', head[:k])
        if not ident:
            break
        parts.insert(0, normalize_qualifier(head[ident.start():end]))
        begin = ident.start()
    return head[:begin].strip(), '::'.join(parts)


def class_short_name(qual):
    """The last component of a scope, without its template arguments (`std::vector<tShip>` ->
    `vector`): the name a constructor or destructor of that class carries."""
    qual = qual.strip()
    if qual.endswith('>'):
        depth = 0
        for j in range(len(qual) - 1, -1, -1):
            if qual[j] == '>':
                depth += 1
            elif qual[j] == '<':
                depth -= 1
                if depth == 0:
                    qual = qual[:j].rstrip()
                    break
    return qual.rpartition('::')[2]


def owner_of(name):
    """The scope a qualified name is a member of (`tA<x::y>::f` -> `tA<x::y>`), or ''."""
    return name.rsplit('::', 1)[0] if '::' in name else ''


def template_instance(name):
    """True for a member of a class template's instance (`tQuery<tShip>::~tQuery`)."""
    return '<' in owner_of(name)


def parse_signature(text):
    """Return type, qualified name, parameter types, parameter names and const-ness of a
    declaration or definition head (`int32 X::Y::operator==( const char* raw_name ) const`)."""
    text = ' '.join(text.split())
    at = text.find('operator()')
    start = text.find('(', at + len('operator()') if at >= 0 else 0)
    if start < 0:
        raise ManifestError('no parameter list in %r' % text)
    depth, end = 0, None
    for i in range(start, len(text)):
        if text[i] == '(':
            depth += 1
        elif text[i] == ')':
            depth -= 1
            if depth == 0:
                end = i
                break
    if end is None:
        raise ManifestError('unbalanced parameter list in %r' % text)
    head, params, tail = text[:start].strip(), text[start + 1:end].strip(), text[end + 1:].strip()
    ret, name = split_name(strip_template_header(head)[0])
    if name is None:
        raise ManifestError('no function name in %r' % text)
    for word in ('virtual', 'static', 'inline', 'explicit'):
        ret = re.sub(r'\b%s\b' % word, '', ret).strip()
    convention = None
    for conv in CONVENTIONS:
        if re.search(r'\b%s\b' % conv, ret):
            convention = conv
            ret = re.sub(r'\s*\b%s\b\s*' % conv, ' ', ret).strip()
    ret = ret.replace('__cdecl', '').replace('__thiscall', '').strip()
    types, names = [], []
    if params and params != 'void':
        for i, p in enumerate(split_top(params)):
            t, n = param_type_and_name(p, i)
            types.append(t)
            names.append(n)
    # An exception specification, `throw()` or `throw( tType, ... )`, is not part of the identity.
    tail = re.sub(r'\s*\bthrow\s*\([^()]*\)$', '', tail)
    if tail not in ('', 'const'):
        raise NotAFunction(text)
    return ret, name, tuple(types), tuple(names), tail == 'const', convention


def read_lines(path):
    with open(path, encoding='utf-8', errors='replace') as f:
        return f.read().splitlines()


# The SDK's part binding macro (Tiger/tpart.h), written inside its class's body, defines two
# static members. An annotation on the macro claims the first, Search_<class>.
BINDING = re.compile(r'^\s*GenAbstractBinding\s*\(\s*([A-Za-z_]\w*)\s*\)\s*;?\s*$')
BINDING_MEMBERS = ('static %s *Search_%s( void )', 'static iTruth Test_%s( void )')


def binding_members(record, cls, rel, lineno):
    """Add the members a GenAbstractBinding(cls) line declares to `record`."""
    if record['name'].rsplit('::', 1)[-1] != cls:
        raise ManifestError('%s:%d: GenAbstractBinding(%s) inside class %s'
                            % (rel, lineno, cls, record['name']))
    add_member(record, BINDING_MEMBERS[0] % (cls, cls) + ';', rel, lineno)
    add_member(record, BINDING_MEMBERS[1] % cls + ';', rel, lineno)


def scan(game):
    """Every annotation and class declaration under `game` (port/ excluded)."""
    functions, classes = [], {}
    for dirpath, dirnames, filenames in os.walk(game):
        dirnames[:] = sorted(d for d in dirnames if os.path.relpath(os.path.join(dirpath, d), game) != 'port')
        for fn in sorted(filenames):
            if fn.endswith(SOURCES):
                path = os.path.join(dirpath, fn)
                scan_file(path, os.path.relpath(path, game).replace(os.sep, '/'), functions, classes)
    return functions, classes


def scan_file(path, rel, functions, classes):
    lines = read_lines(path)
    pending_vtable = None
    stack = []          # open braces: ('class', record), ('namespace', {'name': ...}) or ('other', None)
    i = 0
    while i < len(lines):
        raw = lines[i]
        m = ANNOTATION.match(raw)
        if m:
            kind, module, address = m.group(1), m.group(2), int(m.group(3), 16)
            if module != MODULE:
                raise ManifestError('%s:%d: module %s, not %s' % (rel, i + 1, module, MODULE))
            if m.group(4):
                read_generated(lines, i, rel, kind)
                functions.append({'kind': kind, 'address': address, 'file': rel, 'line': i + 1,
                                  'ret': '', 'name': m.group(4), 'types': (), 'names': (),
                                  'const': False, 'generated': m.group(4)})
                i += 1
                continue
            bm = BINDING.match(strip_code(lines[i + 1])) if i + 1 < len(lines) else None
            if kind == 'VTABLE':
                pending_vtable = (address, i + 1)
            elif bm:
                if not (stack and stack[-1][0] == 'class'):
                    raise ManifestError('%s:%d: GenAbstractBinding outside a class body' % (rel, i + 2))
                record = stack[-1][1]
                ret, name, types, names, is_const, convention = parse_signature(
                    BINDING_MEMBERS[0] % (bm.group(1), bm.group(1)))
                functions.append({'kind': kind, 'address': address, 'file': rel, 'line': i + 1,
                                  'ret': ret, 'name': record['name'] + '::' + name,
                                  'types': types, 'names': names, 'const': is_const})
            else:
                follows_definition(lines, i, rel)
                glob = read_global(lines, i, rel, in_class=any(k == 'class' for k, _ in stack))
                if glob is None and stack and stack[-1][0] == 'class':
                    raise ManifestError('%s:%d: an annotation inside the body of class %s; a '
                                        'function is claimed at its out-of-class definition'
                                        % (rel, i + 1, stack[-1][1]['name']))
                if glob is not None:
                    name, role = glob
                    functions.append({'kind': kind, 'address': address, 'file': rel, 'line': i + 1,
                                      'ret': '', 'name': '%s (%s)' % (name, role), 'types': (),
                                      'names': (), 'const': False, 'global': name})
                else:
                    functions.append(read_definition(lines, i, rel, kind, address))
            i += 1
            continue
        code = strip_code(raw)
        nm = NAMESPACE_CLASS.match(code)
        if nm:
            for _ in range(nm.group(1).count('}')):
                if not stack:
                    raise ManifestError('%s:%d: unbalanced braces' % (rel, i + 1))
                stack.pop()
            stack.append(('namespace', {'name': nm.group(2)}))
            code = nm.group(3)
        cm = CLASS.match(code)
        if cm and (cm.group(3) or (i + 1 < len(lines) and strip_code(lines[i + 1]).strip() == '{')):
            outer = [r for k, r in stack if k in ('class', 'namespace')]
            qual = '::'.join([r['name'] for r in outer] + [cm.group(1)])
            bases = [b for b in split_top(cm.group(2) or '')]
            record = {'name': qual, 'file': rel, 'bases': [], 'members': [], 'vtable': None}
            for b in bases:
                bm = BASE.match(b)
                if not bm:
                    raise ManifestError('%s:%d: cannot read base %r' % (rel, i + 1, b))
                record['bases'].append(bm.group(1) + bm.group(2))
            if pending_vtable:
                record['vtable'] = pending_vtable[0]
                pending_vtable = None
            if qual in classes:
                raise ManifestError('%s:%d: class %s declared twice' % (rel, i + 1, qual))
            classes[qual] = record
            if not cm.group(3):
                i += 1          # the brace on the next line opens the class
            stack.append(('class', record))
            i += 1
            continue
        if pending_vtable and code.strip():
            raise ManifestError('%s:%d: a VTABLE annotation must come right before its class'
                                % (rel, pending_vtable[1]))
        bm = BINDING.match(code)
        if not bm and stack and stack[-1][0] == 'class' and code.count('(') > code.count(')') \
                and '{' not in code:
            # A member declaration whose parameter list runs over several lines is read as one.
            j, joined = i, code
            while joined.count('(') > joined.count(')') and j + 1 < len(lines):
                nxt = strip_code(lines[j + 1])
                if '{' in nxt or '}' in nxt or ANNOTATION.match(lines[j + 1]):
                    break
                j += 1
                joined += ' ' + nxt.strip()
            if joined.count('(') == joined.count(')') and joined.rstrip().endswith(';'):
                add_member(stack[-1][1], joined, rel, i + 1)
                i = j + 1
                continue
        if bm and stack and stack[-1][0] == 'class':
            binding_members(stack[-1][1], bm.group(1), rel, i + 1)
        elif stack and stack[-1][0] == 'class' and '(' in code and code.rstrip().endswith(';') \
                and code.count('{') == 0:
            add_member(stack[-1][1], code, rel, i + 1)
        for ch in code:
            if ch == '{':
                stack.append(('other', None))
            elif ch == '}':
                if not stack:
                    raise ManifestError('%s:%d: unbalanced braces' % (rel, i + 1))
                stack.pop()
        i += 1


def add_member(record, code, rel, lineno):
    decl = code.strip().rstrip(';').strip()
    decl = re.sub(r'^(?:public|protected|private)\s*:\s*', '', decl)
    if decl.startswith(('friend', 'typedef', 'using')):
        return
    pure = bool(re.search(r'(?:=\s*0|\bSFCOP_PURE)\s*$', decl))
    decl = re.sub(r'(?:=\s*0|\bSFCOP_PURE)\s*$', '', decl).strip()
    try:
        ret, name, types, names, is_const, convention = parse_signature(decl)
    except NotAFunction:
        return
    except ManifestError as e:
        raise ManifestError('%s:%d: %s' % (rel, lineno, e))
    record['members'].append({
        'name': name, 'ret': ret, 'types': types, 'names': names, 'const': is_const,
        'virtual': bool(re.search(r'\bvirtual\b', decl)), 'static': bool(re.search(r'\bstatic\b', decl)),
        'pure': pure, 'line': lineno})


def follows_definition(lines, i, rel):
    """Refuse a FUNCTION or STUB annotation at line i that is not followed by what it claims:
    only further annotations and comments may come between it and a definition."""
    j = i + 1
    while j < len(lines) and (ANNOTATION.match(lines[j]) or lines[j].strip().startswith('//')):
        m = ANNOTATION.match(lines[j])
        if m and m.group(4):
            raise ManifestError('%s:%d: the annotation names a symbol, so it stands alone; line %d '
                                'stacks another annotation on it' % (rel, j + 1, i + 1))
        j += 1
    code = strip_code(lines[j]).strip() if j < len(lines) else ''
    if not code or code.startswith(('#', '}')):
        raise ManifestError('%s:%d: the annotation is not followed by a definition (only further '
                            'annotations and comments may come between)' % (rel, i + 1))
    cm = CLASS.match(code)
    if cm and (cm.group(3) or (j + 1 < len(lines) and strip_code(lines[j + 1]).strip() == '{')):
        raise ManifestError('%s:%d: an annotation above class %s claims no function; a '
                            'compiler-generated destructor is claimed on the out-of-class '
                            'destructor definition' % (rel, i + 1, cm.group(1)))


def read_generated(lines, i, rel, kind):
    """Refuse a symbol-form annotation at line i that is a VTABLE or does not stand alone: the
    nearest line above it and below it that is not a comment must not be annotations."""
    if kind == 'VTABLE':
        raise ManifestError('%s:%d: a VTABLE annotation names no symbol' % (rel, i + 1))
    for step in (-1, 1):
        j = i + step
        while 0 <= j < len(lines) and lines[j].strip().startswith('//') \
                and not ANNOTATION.match(lines[j]):
            j += step
        if 0 <= j < len(lines) and ANNOTATION.match(lines[j]):
            raise ManifestError('%s:%d: the annotation names a symbol, so it stands alone; line %d '
                                'stacks another annotation on it' % (rel, i + 1, j + 1))


def read_global(lines, i, rel, in_class):
    """(global name, role) when the annotation at line i sits above a global object's definition
    (further annotations and comments may come between); None when what follows is not a
    one-line declaration without a parameter list (a function, read by read_definition)."""
    above, j = 0, i + 1
    while j < len(lines):
        if ANNOTATION.match(lines[j]):
            above += 1
        elif strip_code(lines[j]).strip():
            break
        j += 1
    if j >= len(lines):
        return None
    code = strip_code(lines[j]).strip()
    if not code.endswith(';') or '(' in code or '{' in code:
        return None
    m = GLOBAL.match(code)
    if in_class or not m or m.group(1).split()[0] in NOT_A_TYPE:
        raise ManifestError('%s:%d: cannot read %r as a global object definition (one '
                            'declaration with no parameter list, outside any class)' % (rel, j + 1, code))
    if above >= len(GLOBAL_ROLES):
        raise ManifestError('%s:%d: more than %d annotations above the global %s; VC6 generates '
                            'at most %d functions from its definition (%s)' % (
                                rel, i + 1, len(GLOBAL_ROLES), m.group(2), len(GLOBAL_ROLES),
                                ', '.join(GLOBAL_ROLES)))
    return m.group(2), GLOBAL_ROLES[above]


def read_definition(lines, i, rel, kind, address):
    """The definition head after an annotation: the text up to its body's brace."""
    head, j = '', i + 1
    while j < len(lines) and '{' not in strip_code(lines[j]):
        head += ' ' + strip_code(lines[j])
        j += 1
    if j < len(lines):
        head += ' ' + strip_code(lines[j]).split('{')[0]
    head = head.strip()
    if j >= len(lines) or ';' in head:
        raise ManifestError('%s:%d: the annotation is not followed by a definition (%r has no '
                            'body)' % (rel, i + 1, head))
    # A constructor's initialiser list is not part of the signature.
    depth, cut = 0, len(head)
    for k, ch in enumerate(head):
        if ch == '(':
            depth += 1
        elif ch == ')':
            depth -= 1
        elif ch == ':' and depth == 0 and k > 0 and head[k - 1] != ':' and \
                (k + 1 >= len(head) or head[k + 1] != ':') and ')' in head[:k]:
            cut = k
            break
    try:
        ret, name, types, names, is_const, convention = parse_signature(head[:cut])
    except NotAFunction:
        raise ManifestError('%s:%d: cannot read the definition %r' % (rel, i + 2, head))
    except ManifestError as e:
        raise ManifestError('%s:%d: %s' % (rel, i + 2, e))
    f = {'kind': kind, 'address': address, 'file': rel, 'line': i + 1, 'ret': ret, 'name': name,
         'types': types, 'names': names, 'const': is_const, 'convention': convention}
    if strip_template_header(head)[1] or template_instance(name):
        f['template'] = True
    return f


def is_constructor_or_destructor(name):
    qual, _, short = name.rpartition('::')
    return short.startswith('~') or short == class_short_name(qual)


def symbol_of(f):
    if 'global' in f or 'deleting' in f or 'generated' in f:
        return f['name']
    return '%s(%s)%s' % (f['name'], ','.join(f['types']), ' const' if f['const'] else '')


def library_member(name, classes):
    """True for a member of a standard-library class op/ does not declare (`std::string::append`)."""
    owner = name.rsplit('::', 1)[0] if '::' in name else ''
    return owner.startswith('std::') and owner not in classes


def owner_class(name, classes):
    """The class a qualified function name belongs to, or None for a free function."""
    if '::' not in name:
        return None
    owner = name.rsplit('::', 1)[0]
    if owner not in classes:
        raise ManifestError('%s: no declaration of class %s in op/' % (name, owner))
    return classes[owner]


def find_member(record, f):
    short = f['name'].rsplit('::', 1)[1]
    for m in record['members']:
        if m['name'] == short and m['types'] == f['types'] and m['const'] == f['const']:
            return m
    raise ManifestError('%s: not declared in class %s (%s)' % (symbol_of(f), record['name'], record['file']))


def vtable_slots(qual, classes, seen=()):
    """[(class, member)] in slot order for a VTABLE class."""
    record = classes[qual]
    if qual in seen:
        raise ManifestError('class %s derives from itself' % qual)
    if len(record['bases']) > 1:
        raise ManifestError('%s: multiple bases are not handled' % qual)
    slots = []
    if record['bases']:
        base = resolve_class(record['bases'][0], qual, classes)
        if base is not None and classes[base]['vtable'] is not None:
            slots = vtable_slots(base, classes, seen + (qual,))
        elif base is not None and any(m['virtual'] for m in classes[base]['members']):
            raise ManifestError('%s: base %s has virtual members but no VTABLE annotation' % (qual, base))
    names = [m['name'] for m in record['members'] if m['virtual'] and not m['name'].startswith('~')]
    for n in set(names):
        if names.count(n) > 1:
            raise ManifestError('%s: overloaded virtual %s: VC6 slot order not modelled' % (qual, n))
    for m in record['members']:
        if not m['virtual']:
            continue
        key = ('~',) if m['name'].startswith('~') else (m['name'], m['types'], m['const'])
        for k, (c, b) in enumerate(slots):
            bkey = ('~',) if b['name'].startswith('~') else (b['name'], b['types'], b['const'])
            if bkey == key:
                slots[k] = (qual, m)
                break
        else:
            slots.append((qual, m))
    return slots


def resolve_class(name, context, classes):
    scope = context.split('::')
    while True:
        cand = '::'.join(scope[:-1] + [name]) if scope[:-1] else name
        if cand in classes:
            return cand
        if not scope[:-1]:
            return None
        scope = scope[:-1]


def recorded_entries(matched_json):
    """{address: entry} the harness has recorded (harness/update-matched-set.sh writes it)."""
    try:
        with open(matched_json, encoding='utf-8') as f:
            recorded = json.load(f)['functions']
        return {int(a, 16): e for a, e in recorded.items() if isinstance(e, dict)}
    except (OSError, ValueError, KeyError, TypeError, AttributeError) as e:
        raise ManifestError('%s cannot be read as a matched set (%s); the harness writes it '
                            '(harness/update-matched-set.sh), or pass --matched' % (matched_json, e)) from None


def claim_deleting_destructor(f, kind):
    """Rename a claim on a destructor definition to the deleting destructor it claims; a claim on
    anything else is warned about and left as it is."""
    qual, _, short = f['name'].rpartition('::')
    if not (qual and short == '~' + class_short_name(qual)):
        # A function written only to make the compiler emit the deleting destructor's body is
        # not this form; it keeps its own row, as the harness scores it, until it is replaced.
        print('manifest: warning: %s:%d: 0x%08x is a %s claimed on %s; claim it on the class\'s '
              'out-of-class destructor definition instead' % (
                  f.get('header', f['file']), f['line'], f['address'], deleting.KINDS[kind][1],
                  symbol_of(f)),
              file=sys.stderr)
        return
    f['name'] = "%s::`%s'" % (qual, deleting.KINDS[kind][1])
    f['deleting'] = kind


def place_header_claims(functions, game, units_tsv):
    """Give each claim made in a header the unit that compiles it (harness/lib/claims.py): its
    row's source is that unit, as the object lift compiles and reads the unit; the header is kept
    as f['header']."""
    for f in functions:
        if not claims.is_header(f['file']):
            continue
        try:
            unit = claims.header_unit(f['address'], os.path.join(game, f['file']), game, units_tsv)
        except claims.ClaimError as e:
            raise ManifestError('%s:%d: %s' % (f['file'], f['line'], e))
        f['header'], f['file'] = f['file'], os.path.relpath(unit, game).replace(os.sep, '/')


def build(game, functions_csv, matched_json=MATCHED, units_tsv=None):
    functions, classes = scan(game)
    place_header_claims(functions, game, units_tsv or os.path.join(game, 'UNITS.tsv'))
    recorded = recorded_entries(matched_json)
    exact = {a for a, e in recorded.items() if e.get('exact') is True}
    sizes, rows = {}, {}
    with open(functions_csv, newline='') as f:
        for row in csv.DictReader(f):
            sizes[int(row['address'], 16)] = row['size']
            rows[int(row['address'], 16)] = row
    seen = {}
    for f in functions:
        if f['address'] in seen:
            other = seen[f['address']]
            raise ManifestError('0x%08x claimed twice: %s:%d and %s:%d' % (
                f['address'], other.get('header', other['file']), other['line'],
                f.get('header', f['file']), f['line']))
        seen[f['address']] = f
        if f['address'] not in sizes:
            raise ManifestError('%s:%d: 0x%08x is not a function in %s' % (
                f.get('header', f['file']), f['line'], f['address'], os.path.relpath(functions_csv, REPO)))
        f['size'] = sizes[f['address']]
        entry, row = recorded.get(f['address'], {}), rows[f['address']]
        kind = deleting.kind(entry, row.get('mangled'), row.get('name'))
        if kind and 'global' not in f and 'generated' not in f:
            claim_deleting_destructor(f, kind)
        if f['kind'] != 'FUNCTION':
            f['modes'] = 'stub'
        elif f['address'] not in exact:
            # Not byte-exact yet: the source is kept and scored, but neither the object lift nor
            # the override table takes it, so the native build runs the original's lifted body.
            f['modes'] = 'partial'
        else:
            f['modes'] = 'vc6 guest'
        if 'global' in f or 'deleting' in f or 'generated' in f:
            # Generated from a global's definition, a virtual destructor or a class (the symbol
            # form): nothing in the guest can call it by a C++ name, so it has no entry point;
            # exact, only the object lift takes it.
            if 'deleting' in f and not library_member(f['name'], classes) and 'template' not in f:
                owner_class(f['name'], classes)
            f['class'], f['static'] = None, False
            if f['modes'] == 'vc6 guest':
                f['modes'] = 'vc6'
            continue
        if library_member(f['name'], classes) or 'template' in f:
            # A member of a library class (an instance the game's units compiled from the
            # compiler's own headers), or a template's definition or instance (the scanner keeps
            # no template declarations): exact, only the object lift takes it, since the guest
            # build has no declaration it can take a pointer from.
            f['class'], f['static'] = None, False
            if f['modes'] == 'vc6 guest':
                f['modes'] = 'vc6'
            continue
        record = owner_class(f['name'], classes)
        f['class'] = record
        f['static'] = bool(record) and find_member(record, f)['static']
        if f['modes'] == 'vc6 guest' and f.get('convention'):
            # The guest's entry points use the default conventions only; the lifted body keeps
            # the original's (DESIGN §6.3).
            f['modes'] = 'vc6'
        if f['modes'] == 'vc6 guest' and record is not None and is_constructor_or_destructor(f['name']):
            # C++ has no pointer to a constructor or destructor, so the guest build cannot wrap one
            # as an entry point; the lifted body stays until the object lifter (DESIGN §7.2) carries
            # the VC6 object in.
            f['modes'] = 'vc6'
    functions.sort(key=lambda f: f['address'])
    return functions, classes


def decorated_symbols(table):
    """{address 0x...: decorated symbol} of the symbol table's `claim` rows: what the claiming unit
    compiled. A row of another evidence (a guess from functions.csv or the callers) is not one."""
    return {a: sym for a, (sym, evidence) in table.items() if evidence == 'claim'}


def manifest_text(functions, decorated=None):
    decorated = decorated or {}
    out = ['\t'.join(COLUMNS)]
    for f in functions:
        out.append('\t'.join(['0x%08x' % f['address'], f['size'], symbol_of(f), f['file'], f['modes'],
                               decorated.get('0x%08x' % f['address'], '')]))
    return '\n'.join(out) + '\n'


def entry_expression(f):
    types = ', '.join(f['types'])
    if f['class'] is not None and not f['static']:
        sig = '%s(%s)%s' % (f['ret'], ' %s ' % types if types else '', ' const' if f['const'] else '')
        target = '::sfcop::guest::member< %s >( &%s )' % (sig, f['name'])
    else:
        target = 'static_cast< %s (*)(%s) >( &%s )' % (f['ret'], ' %s ' % types if types else '', f['name'])
    return '::sfcop::guest::Entry< %s >::run();' % target


def override_text(functions, classes):
    guest = [f for f in functions if 'guest' in f['modes']]
    bodies = {(f['name'], f['types'], f['const']) for f in functions}
    headers = sorted({f['class']['file'] for f in guest if f['class']} |
                     {c['file'] for c in classes.values() if c['vtable'] is not None})
    out = [
        '// Generated by tools/manifest.py from the annotations in op/ (DESIGN §6.3): do not edit.',
        '// Check: python3 tools/manifest.py --check',
        '#define SFCOP_GUEST_OVERRIDE_IMPLEMENTATION',
        '#include "app/guest/override.h"',
        '',
        '#if defined(SFCOP_GUEST_MODE_SOURCES)',
        '',
    ]
    out += ['#include "%s"' % h for h in headers]
    out += ['', '// Entry points: the lifted names, the guest calling convention.']
    for i, f in enumerate(guest):
        out += ['',
                '// %s, op/%s' % (symbol_of(f), f['file']),
                'extern "C" void sub_%08X(void) {' % f['address'],
                '    ::sfcop::guest::entered(%d);' % i,
                '    %s' % entry_expression(f),
                '}']
    out += ['', '// Dispatchers: virtual members with no body in op/, called through the guest vtable.']
    for qual in sorted(q for q, c in classes.items() if c['vtable'] is not None):
        for slot, (owner, m) in enumerate(vtable_slots(qual, classes)):
            if owner != qual or m['name'].startswith('~'):
                continue
            full = '%s::%s' % (qual, m['name'])
            if (full, m['types'], m['const']) in bodies:
                continue
            params = ', '.join('%s %s' % (t, n) for t, n in zip(m['types'], m['names']))
            args = ''.join(', %s' % n for n in m['names'])
            out += ['',
                    '// slot %d of %s\'s vtable (0x%08X)' % (slot, qual, classes[qual]['vtable']),
                    '%s %s(%s)%s {' % (m['ret'], full, ' %s ' % params if params else '',
                                       ' const' if m['const'] else ''),
                    '    return ::sfcop::guest::virtualCall< %s >( this, %d%s );' % (m['ret'], slot, args),
                    '}']
    out += ['', 'extern "C" {', '']
    if guest:
        out.append('const sfcop_guest_override sfcop_guest_overrides[] = {')
        for f in guest:
            out.append('    {0x%08Xu, sub_%08X, "%s", "%s"},' % (f['address'], f['address'], symbol_of(f), f['file']))
        out.append('};')
    else:
        out.append('const sfcop_guest_override sfcop_guest_overrides[] = {{0u, nullptr, nullptr, nullptr}};')
    out += ['const unsigned sfcop_guest_override_count = %du;' % len(guest), '', '}  // extern "C"', '',
            '#else  // the native build without SFCOP_GUEST_MODE_SOURCES: everything stays lifted',
            '',
            'extern "C" {',
            '',
            'const sfcop_guest_override sfcop_guest_overrides[] = {{0u, nullptr, nullptr, nullptr}};',
            'const unsigned sfcop_guest_override_count = 0u;',
            '',
            'sfcop_guest_entry sfcop_guest_override_lookup(uint32_t) { return nullptr; }',
            '',
            'uint32_t sfcop_guest_override_calls(uint32_t) { return 0u; }',
            '',
            '}  // extern "C"',
            '',
            '#endif',
            '']
    return '\n'.join(out)


def write_or_check(path, text, check):
    old = None
    if os.path.exists(path):
        with open(path, encoding='utf-8') as f:
            old = f.read()
    if old == text:
        return True
    if check:
        print('manifest: %s is not what the annotations give; run python3 tools/manifest.py'
              % os.path.relpath(path, REPO), file=sys.stderr)
        return False
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, 'w', encoding='utf-8') as f:
        f.write(text)
    print('wrote %s' % os.path.relpath(path, REPO))
    return True


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('--game', default=GAME)
    ap.add_argument('--functions', default=FUNCTIONS_CSV)
    ap.add_argument('--matched', default=MATCHED)
    ap.add_argument('--units', default=None, help='the unit map (default: UNITS.tsv in --game)')
    ap.add_argument('--manifest', default=MANIFEST)
    ap.add_argument('--symbols', default=None,
                    help='the symbol table (default: analysis/symbols/STARFLEETOP.tsv)')
    ap.add_argument('--override', default=None,
                    help="also write the native build's override table (the port's path)")
    ap.add_argument('--only-override', action='store_true',
                    help='write or check only --override, not the manifest')
    ap.add_argument('--check', action='store_true', help='exit 1 if an output is out of date')
    args = ap.parse_args(argv)
    try:
        functions, classes = build(args.game, args.functions, args.matched, args.units)
        decorated = decorated_symbols(symtab.load_table(args.symbols or paths.SYMBOL_TABLE))
        manifest, override = manifest_text(functions, decorated), override_text(functions, classes)
    except (ManifestError, symtab.TableError) as e:
        print('manifest: %s' % e, file=sys.stderr)
        return 2
    if args.only_override and not args.override:
        print('manifest: --only-override needs --override CPP', file=sys.stderr)
        return 2
    ok = True
    if not args.only_override:
        ok = write_or_check(args.manifest, manifest, args.check)
    if args.override:
        ok = write_or_check(args.override, override, args.check) and ok
    return 0 if ok else 1


if __name__ == '__main__':
    sys.exit(main())
