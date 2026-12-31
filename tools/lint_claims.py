#!/usr/bin/env python3
"""Check the claims in op/ for the rule breaks the byte build cannot see.

None of these lowers a score, so the harness and the progress gate pass them; each is a rule
in AGENTS.md or docs/CONVENTIONS.md that a reviewer otherwise has to find by reading. Each break
is printed as `path:line: <check>: <message>`, the path relative to the repository root.

empty-body
    A `// FUNCTION:` or `// STUB:` annotation whose definition has an empty body: `{}`, or only
    whitespace, comments, preprocessor lines and stray `;` between the braces (AGENTS.md, "No
    claim sits on a body that is not the original's code"). A definition that ends in `;` (a
    global object's, claimed by stacked annotations) has no body and is not checked. Allowed:

    - a claim that analysis/results/matched_set.json records exact: `{}` compiling to the
      original's bytes is the evidence that the original's body was empty too. Size is not: of
      the 63 exact empty bodies on develop when this check was written, two are a bare `ret` /
      `ret N` (3 bytes) and the rest are constructors, destructors and functions with a
      by-value parameter, 7 to 432 bytes of code VC6 generates around an empty body (vftable
      stores, base and member destructors, a parameter's destructor), so a size limit would
      reject the original's own code. An empty body that is not exact is a placeholder, however
      small the original;
    - a constructor with a member-initializer list (`A::A() : fB(0) {}`): its code is the list;
    - the deleting-destructor form (harness/SRC_LAYOUT.md): annotations stacked on a class's
      out-of-class destructor, the evidence naming one a scalar or vector deleting destructor
      (harness/lib/deleting.py). The empty destructor is legal when it is the class's real
      destructor. The stack shows that by claiming the destructor too, exact (a claim in the
      stack that is not a deleting destructor, judged by the rule above); or the deleting
      destructor is exact and a `// MATCH-ONLY:` comment directly above the stack says why the
      empty definition is the class's (its destructor implicit, or folded with a base's:
      CONVENTIONS §4.1, "a compiler-generated member written out"); or the destructor's claim is
      not exact but stands under an exact deleting destructor: a deleting destructor claimed in
      the stack is exact, the destructor's own claim scores at least 50% (DTOR_MIN_SCORE), and a
      `// HYPOTHESIS:` comment directly above the stack says what differs. The exact deleting
      destructor calls this destructor, so the empty body is the one the original compiled from;
      the difference is in code VC6 generates around it (a vftable store, a member's destructor),
      and leaving the destructor unclaimed is refused by the whole-tree check, since the body
      carries the original's symbol. Under 50%, without the comment, or with no exact deleting
      destructor, it is a break like any other empty body that is not exact. A stack of deleting
      destructors alone on an empty destructor with none of these is a break: the body may stand
      in for a destructor the original wrote elsewhere, with code (the case of `~tCountMap()` and
      0x004361cb), and an exact score alone cannot tell, since a scalar deleting destructor
      calls the destructor out of line. Not exact, it is the case of the empty explicit
      specializations on 0x0057ab52 and 0x0057ab6f.

fragment-claim
    A claim on an address that analysis/results/boundary_errors.tsv lists as `body-fragment` or
    `library-instance`: the lanes moved those there because they are not functions of their own.
    Also a claim on an address strictly inside a ghidra/exports/functions.csv row: the analysis
    does not start a function there, so it is the tail of its neighbour. The usual case is a row
    tagged `eh-prolog-joined`, whose exception prolog and body the analysis joined, the body's
    old start now inside it (ghidra/scripts/join_eh_prologs.py).

address-order
    Within one unit (a `.cpp` or `.c` file), the definitions appear in ascending address order
    (docs/CONVENTIONS.md §4.1, harness/SRC_LAYOUT.md "Order"). A stack of annotations on one
    definition counts once, by the address of the definition itself: the lowest of its
    annotations that are not deleting destructors (a global's initializer, sitting directly
    above, is the lowest of its stack in practice; a deleting destructor is emitted where the
    compiler puts it), or of all of them when every one is a deleting destructor. The breaks are
    the definitions outside one longest ascending run, so that one misplaced function is
    reported once, not as every neighbour it sits between. A `// MATCH-ONLY:` comment that names
    a reason, in the comment block directly above the stack, excuses its definition (§4.1: the
    form exists only to make VC6 emit the original bytes). Headers are not units: their claims
    compile in the unit op/UNITS.tsv names, so their order is not checked.

falls-through
    A claim whose original bytes end by falling through into code that is not part of it: the
    analysis cut a longer function short, typically at a call it took for no-return, and the
    claim covers only the first bytes (`fldz; push ecx; fstp [esp]; call X`, then the original
    goes on for a thousand bytes). The harness scores those bytes exact, a consumer that compiles
    the claims links them in, and execution falls off the end into the original's own
    continuation, which is not a function. The rule reads the executable's .text: the claim's
    bytes, with trailing padding (0x90, 0xCC) stripped, end in `E8 rel32` (a near call), and
    nothing in the image refers to the claim's end address (address + size, and the address after
    any padding that follows the call: the next function starts there). A real function that
    ends in a call to a no-return function is followed by the next function, which something
    refers to; a cut-off one is followed by its own unreferenced continuation. "Refers" is any
    `E8`/`E9`/`0F 8x` rel32 in .text whose target is that address, or any 4-byte little-endian
    value equal to it at any byte offset of the mapped image (a pointer, a vftable entry, a jump
    table); a byte scan over-approximates, which only lets a doubtful claim through. The claim's
    size is its ghidra/exports/functions.csv row's. A claim that is exact (matched_set.json) is
    never excused by the baseline: the harness says it is right and it is wrong, so it fails
    until the claim is removed (move the address to boundary_errors.tsv). A non-exact one may be
    baselined as a break known when the check started. The rule needs the retail executable
    (checked against analysis/results/retail_hashes.sha256 first): without it (a fork's or a
    hosted job's checkout) it prints an INFO line, skips, and leaves its baseline rows alone.
    `--exe FILE` names another file.

own-name
    This project's own names (`dc_<Name>`, `dc_g_<name>`; docs/CONVENTIONS.md §3.1) never lose the
    address they stand for, and never stand for two. A break is:

    - a `dc_` function name, with its class or namespace, on two claimed definitions, overloads and
      file-local (`static`) functions included: §3.1 asks for two names;
    - a `dc_` function that is called, but that no `// FUNCTION:` claim defines and no line gives an
      address (`// 0x0049f46c`, or a virtual function's `// slot 12`);
    - a declaration or definition of a `dc_` variable that has an address (a global, a static)
      without that address in a comment on the same line (`extern tShip *dc_g_ship;	// 0x00917cdc`),
      or with another address than elsewhere;
    - a `dc_` data member without its offset (`int dc_crew;	// +0x510`), or a `dc_` virtual function
      declared in its class without its slot (`// slot 12`), in a comment on the same line;
    - one address with two variable names, or whose old name (`fn_<address>`, `g_<address>`) is still
      used in the code beside the new one.

    A name that starts with `dc_t` and a capital is a class; a function's name starts with a verb.
    Not checked: that an offset or a slot is the right one, and an override that does not repeat
    `virtual`. Whether a name is true is for the reviewer; no script can tell. Never excused by the baseline.

non-source
    A file under op/ that is not a source or header (`.cpp`, `.c`, `.h`, `.inl`), a `README.md`,
    or one of the tables at op/'s root (`UNITS.tsv`, `manifest.tsv`), or one of the original's
    standard-library headers named in ROOT_LIBRARY_HEADERS at op/'s root (`xstring`, `xtree`).
    Names beginning with `.` are not read (a desktop's `.DS_Store` is not the tree's).

The baseline, analysis/results/lint_baseline.tsv, lists the breaks develop had when the check
started (columns check, path, address, reason; `-` for a file-level break's address). A break in
it is reported as known and does not fail; one not in it fails. A baseline row that no longer
occurs fails too, until it is deleted, so the baseline only shrinks. The address-order
check sets the baseline's addresses aside before it finds the ascending run, so a new function
cannot shift the blame onto a neighbour, and fixing one listed function stales only its row.
`--write-baseline` rewrites the file to the breaks found now, keeping the reasons of rows that
stay; it is for the integrator, after a fix, not for making a new break pass.

    python3 tools/lint_claims.py                 # check; exit 0 when nothing new and nothing stale
    python3 tools/lint_claims.py --all           # also print the breaks the baseline holds

line-macro (a warning)
    A claimed (`// FUNCTION:`) function whose body uses a line macro (`__LINE__`, `__FILE__`,
    `assert` unless op/ defines it itself, and every macro under op/ whose replacement mentions
    one, found transitively at run time from the `#define` lines; a project `assert` counts only
    when its replacement does, judged by the file's own or directly included definition, and
    when that cannot be told it is not flagged) has the source line number in its bytes, so it needs a `#line`
    directive to pin it. A use is governed when a `#line` directive sits between the end of the
    previous claimed definition (or the start of the file) and that use: before the function,
    inside it ahead of the use, as `#line N` / `#line M` around a throw. Uses in comments and
    string literals do not count. It is printed as `warning`, counted apart, never written to the
    baseline, and does not change the exit status.

Exit 0 when every break is in the baseline and every baseline row still occurs, 1 otherwise, 2
when an input cannot be read.
"""
import argparse
import bisect
import csv
import json
import os
import re
import struct
import sys

REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, REPO)
from harness.lib import deleting  # noqa: E402  (the one rule for deleting destructors)
from harness.lib.coff import CoffError, PeImage  # noqa: E402

MODULE = 'STARFLEETOP'
# Group 4, when present, is the decorated symbol of the symbol form (harness/SRC_LAYOUT.md):
# a compiler-generated function claimed by name. It claims its address like any other.
ANNOTATION = re.compile(r'^\s*//\s*(FUNCTION|STUB):\s*(\w+)\s+0x([0-9A-Fa-f]{1,8})(?:\s+([?_]\S*))?\s*$')
MATCH_ONLY = re.compile(r'//\s*MATCH-ONLY:\s*\S')
HYPOTHESIS = re.compile(r'//\s*HYPOTHESIS:\s*\S')
# The least score a non-exact empty destructor needs to stand under an exact deleting destructor.
DTOR_MIN_SCORE = 50.0
SOURCE_EXTS = ('.cpp', '.c')
HEADER_EXTS = ('.h', '.inl')
ROOT_TABLES = ('UNITS.tsv', 'manifest.tsv', 'X86_ASSEMBLY.tsv')
# The original's copies of standard-library headers, kept at op/'s root under the library's own
# extensionless name so that the library's `#include <name>` reaches them first. Named one by one.
ROOT_LIBRARY_HEADERS = ('xstring', 'xtree')
FRAGMENT_KINDS = ('body-fragment', 'library-instance')
JOINED_TAG = 'eh-prolog-joined'
BASELINE_COLUMNS = ('check', 'path', 'address', 'reason')
LINE_DIRECTIVE = re.compile(r'^[ \t]*#[ \t]*line\b', re.M)
DEFINE = re.compile(r'^[ \t]*#[ \t]*define[ \t]+(\w+)((?:[^\n]|(?<=\\)\n)*)', re.M)
BASE_LINE_MACROS = ('__LINE__', '__FILE__', 'assert')
CHECKS = ('empty-body', 'fragment-claim', 'falls-through', 'address-order', 'own-name', 'non-source')
OWN_FUNCTION = re.compile(r'\b((?:\w+::)*)(dc_(?!g_|t[A-Z])\w+)\s*\(')
OWN_CALL = re.compile(r'\b(dc_(?!g_|t[A-Z])\w+)\s*\(')
# A function's declaration: a type before the name and a `;` after the arguments, not a call.
OWN_DECLARED = re.compile(r'^\s*(?!(?:return|else|delete|throw|case)\b)[A-Za-z_][\w:<>,&*\s]*[\s*&]'
                          r'(dc_(?!g_|t[A-Z])\w+)\s*\([^;=]*\)\s*(?:const\s*)?(?:=\s*0\s*)?;')
# The declaration of a variable with an address: `extern` or `static` anywhere, or a line that starts
# at column 0. A `(` after the name is a constructor's arguments only when the name is `dc_g_...`.
OWN_GLOBAL = re.compile(r'^(?:\s*(?:extern|static)\b|(?=[A-Za-z_])(?!(?:class|struct|union|enum|typedef|'
                        r'using|friend)\b))[^;=(){}]*?\b'
                        r'(?:(dc_\w+)\s*(?:\[[^\]]*\]\s*)*[;=]|(dc_g_\w+)\s*\()')
# A data member's declaration, plain or a pointer to a function; and a virtual function's.
OWN_MEMBER = re.compile(r'^\s*(?!(?:static|extern|typedef|using|friend|return)\b)[A-Za-z_]'
                        r'(?:[^;=(){}]*?[\s*&,](dc_(?!t[A-Z])\w+)\s*(?:\[[^\]]*\]\s*)*[;:,]'
                        r'|[^;={}]*?\(\s*(?:\w+\s+)*(?:\w+::)*\*\s*(dc_(?!t[A-Z])\w+)\s*\)\s*\()')
OWN_VIRTUAL = re.compile(r'^\s*virtual\b[^;={}(]*[\s*&](dc_(?!g_|t[A-Z])\w+)\s*\(')
OFFSET_COMMENT = re.compile(r'//.*?\+0x[0-9A-Fa-f]+\b')
SLOT_COMMENT = re.compile(r'//.*?\bslot \d+\b')
CLASS_KEY = re.compile(r'\b(?:class|struct|union)\s+(?:__declspec\s*\([^)]*\)\s*)?(\w+(?:::\w+)*)')
CLASS_REST = re.compile(r'\s*(?:<.*>)?\s*(?:$|:(?!:))', re.S)
NAMESPACE = re.compile(r'\b(?:namespace(?:\s+(\w+))?|extern\s*"\s*")\s*$')
ADDRESS_COMMENT = re.compile(r'//.*?\b0x([0-9A-Fa-f]{8})\b')
HOME_COMMENT = re.compile(r'//.*?\b(?:0x[0-9A-Fa-f]{8}|slot \d+)\b')
ADDRESS_NAME = re.compile(r'\b(?:fn|FUN|g)_([0-9A-Fa-f]{8})\b')
PADDING = b'\x90\xcc'
CALL_REL32 = 0xE8

csv.field_size_limit(1 << 24)


class Break:
    __slots__ = ('check', 'path', 'line', 'address', 'message', 'hard')

    def __init__(self, check, path, line, address, message, hard=False):
        self.check, self.path, self.line = check, path, line
        self.address, self.message = address, message
        self.hard = hard    # never excused by the baseline

    @property
    def key(self):
        return (self.check, self.path, self.address)

    def __str__(self):
        return f'{self.path}:{self.line}: {self.check}: {self.message}'


class Stack:
    """The annotations stacked on one definition, and what follows them."""
    __slots__ = ('anns', 'first_line', 'def_line', 'body', 'header', 'match_only', 'hypothesis',
                 'span', 'generated')

    def __init__(self, anns, first_line):
        self.anns = anns              # [(kind, address, line)]
        self.first_line = first_line  # line of the first annotation
        self.def_line = None          # line the definition starts on
        self.body = None              # None: no body (`;`); else the body's code, comments blanked
        self.header = ''              # the definition's code before its body
        self.match_only = False       # a MATCH-ONLY: comment directly above the stack
        self.hypothesis = False       # a HYPOTHESIS: comment directly above the stack
        self.span = None              # (offset of the body's first character, offset of its `}`)
        self.generated = None         # the decorated symbol of a symbol-form annotation


# --- reading C++ -----------------------------------------------------------------------------

def blank_comments(text):
    """`text` with comments and the contents of string and character literals replaced by spaces,
    newlines kept, so offsets and line numbers stay those of the original."""
    out, i, n = [], 0, len(text)
    while i < n:
        c = text[i]
        if c == '/' and text.startswith('//', i):
            j = text.find('\n', i)
            j = n if j < 0 else j
            out.append(' ' * (j - i))
            i = j
        elif c == '/' and text.startswith('/*', i):
            j = text.find('*/', i + 2)
            j = n if j < 0 else j + 2
            out.append(re.sub(r'[^\n]', ' ', text[i:j]))
            i = j
        elif c in '"\'':
            j = i + 1
            while j < n and text[j] != c and text[j] != '\n':
                j += 2 if text[j] == '\\' else 1
            j = min(j, n - 1)
            out.append(c + re.sub(r'[^\n]', ' ', text[i + 1:j]) + text[j])
            i = j + 1
        else:
            out.append(c)
            i += 1
    return ''.join(out)


def line_scopes(code):
    """For each line of `code` (comments blanked), (scopes, inside) at its first character: the open
    braces as [(kind, name)], kind being 'namespace', 'class' or 'block' (a function's body, an
    enum, an initializer), and whether a parenthesis is open. Every branch of an `#if` starts from
    the state before it."""
    out, stack, parens, head, saved = [], [], 0, '', []
    for line in code.split('\n'):
        out.append((list(stack), parens > 0))
        directive = re.match(r'\s*#\s*(\w+)', line)
        if directive:
            word = directive.group(1)
            if word in ('if', 'ifdef', 'ifndef'):
                saved.append((list(stack), parens, head))
            elif word in ('else', 'elif') and saved:
                stack, parens, head = list(saved[-1][0]), saved[-1][1], saved[-1][2]
            elif word == 'endif' and saved:
                saved.pop()
            continue
        for piece in re.split(r'([{}();])', line):
            if piece == '{':
                stack.append(_scope(head))
                head = ''
            elif piece == '}':
                if stack:
                    stack.pop()
                head = ''
            elif piece == ';' and not parens:
                head = ''
            else:
                parens = max(0, parens + (piece == '(') - (piece == ')'))
                head += piece
        head += ' '
    return out


def _scope(head):
    """(kind, name) of the brace that follows `head`, the code since the statement began."""
    m = NAMESPACE.search(head)
    if m:
        return 'namespace', m.group(1) or ''
    for m in CLASS_KEY.finditer(head):
        if CLASS_REST.match(head, m.end()):
            return 'class', m.group(1)
    return 'block', ''


# The end of a header that is naming an operator: its `=` is part of the name, not an
# initializer (operator=, operator==, operator<=, operator+=, ...).
OPERATOR_TAIL = re.compile(r'\boperator\s*[=!<>+\-*/%&|^]*$')


def _match(code, i, opener, closer):
    """The index of the `closer` that closes the `opener` at code[i], or -1."""
    depth = 0
    for j in range(i, len(code)):
        if code[j] == opener:
            depth += 1
        elif code[j] == closer:
            depth -= 1
            if depth == 0:
                return j
    return -1


def _is_empty(body):
    lines = [ln for ln in body.split('\n') if not ln.strip().startswith('#')]
    return not ''.join(lines).replace(';', '').strip()


def _has_initializer_list(header):
    i = header.find('(')
    if i < 0:
        return False
    j = _match(header, i, '(', ')')
    return j >= 0 and re.search(r'(?<!:):(?!:)', header[j + 1:]) is not None


def is_destructor(header):
    return re.search(r'::\s*~\s*\w+\s*\(', header) is not None


def read_stacks(text):
    """[Stack] for the FUNCTION/STUB annotations of MODULE in a file's text, in file order."""
    lines = text.split('\n')
    code = blank_comments(text)
    starts, pos = [], 0
    for ln in lines:
        starts.append(pos)
        pos += len(ln) + 1
    code_lines = code.split('\n')
    stacks, cur = [], None
    for n, raw in enumerate(lines, 1):
        m = ANNOTATION.match(raw)
        if m and m.group(2) == MODULE and m.group(4):
            # The symbol form (harness/SRC_LAYOUT.md) stands alone and claims a function with no
            # source line: a stack of its own, at its own line, with no definition after it.
            cur = Stack([(m.group(1), int(m.group(3), 16), n)], n)
            cur.def_line, cur.generated = n, m.group(4)
            stacks.append(cur)
            cur = None
        elif m and m.group(2) == MODULE:
            if cur is None:
                cur = Stack([], n)
                stacks.append(cur)
            cur.anns.append((m.group(1), int(m.group(3), 16), n))
        elif cur is not None and not (raw.strip().startswith('//')
                                      and not code_lines[n - 1].strip()):
            cur = None
    for s in stacks:
        above = comment_block_above(lines, s.first_line)
        s.match_only = any(MATCH_ONLY.search(c) for c in above)
        s.hypothesis = any(HYPOTHESIS.search(c) for c in above)
        if s.generated:
            continue
        last = s.anns[-1][2]
        k = next((k for k in range(last, len(lines)) if code_lines[k].strip()), None)
        if k is None:
            continue
        s.def_line = k + 1
        i = starts[k]
        depth = 0
        while i < len(code):
            c = code[i]
            if c == '(':
                depth += 1
            elif c == ')':
                depth -= 1
            elif depth == 0 and c in ';}':
                break
            elif depth == 0 and c == '=' and not OPERATOR_TAIL.search(code[starts[k]:i]):
                break  # a global's initializer, `T g = {...};`: no body
            elif depth == 0 and c == '{':
                j = _match(code, i, '{', '}')
                if j >= 0:
                    s.header = code[starts[k]:i]
                    s.body = code[i + 1:j]
                    s.span = (i + 1, j)
                break
            i += 1
    return stacks


def comment_block_above(lines, line):
    """The comment-only lines directly above line `line` (1-based), nearest last."""
    out, k = [], line - 2
    while k >= 0 and lines[k].strip().startswith('//'):
        out.append(lines[k])
        k -= 1
    return out[::-1]


# --- the evidence ----------------------------------------------------------------------------

def load_matched(path):
    with open(path) as f:
        return {int(k, 16): v for k, v in json.load(f).get('functions', {}).items()}


def load_boundaries(path):
    """{address: kind} from boundary_errors.tsv, or {} when it is absent."""
    if not os.path.isfile(path):
        return {}
    with open(path, newline='') as f:
        return {int(r['address'], 16): r.get('kind', '') for r in csv.DictReader(f, delimiter='\t')
                if r.get('address')}


def load_functions(path):
    """{address: (size, mangled, name, tags)} from functions.csv, or {} when it is absent."""
    if not os.path.isfile(path):
        return {}
    out = {}
    with open(path, newline='') as f:
        for r in csv.DictReader(f):
            out[int(r['address'], 16)] = (int(r.get('size') or 0), r.get('mangled') or '',
                                          r.get('name') or '',
                                          tuple(t for t in (r.get('tags') or '').split(';') if t))
    return out


def load_baseline(path):
    """{(check, path, address): reason}; {} when the file is absent."""
    if not os.path.isfile(path):
        return {}
    with open(path, newline='') as f:
        return {(r['check'], r['path'], r['address']): r.get('reason', '')
                for r in csv.DictReader(f, delimiter='\t') if r.get('check')}


class Image:
    """The executable's mapped sections, for the falls-through rule: what the claim's bytes end
    in, and whether anything refers to an address."""

    def __init__(self, raw):
        pe = PeImage(raw)
        self.pe = pe
        self.sections = [(pe.image_base + va, raw[roff:roff + rsize])
                         for _, va, vsize, roff, rsize in pe.sections if rsize]
        self.text = [(pe.image_base + va, raw[roff:roff + rsize])
                     for name, va, vsize, roff, rsize in pe.sections if name == '.text' and rsize]
        self._targets = None

    def code_targets(self):
        """Every address an E8, E9 or 0F 8x rel32 in .text points at, any byte offset (built
        once; overlapping matches included, so it over-approximates)."""
        if self._targets is None:
            t = set()
            for base, data in self.text:
                for m in re.finditer(rb'(?=([\xe8\xe9]|\x0f[\x80-\x8f]))', data):
                    i = m.start() + len(m.group(1))
                    if i + 4 <= len(data):
                        t.add((base + i + 4 + struct.unpack_from('<i', data, i)[0]) & 0xFFFFFFFF)
            self._targets = t
        return self._targets

    def referenced(self, address):
        if address in self.code_targets():
            return True
        pat = struct.pack('<I', address)
        return any(data.find(pat) != -1 for _, data in self.sections)

    def falls_through(self, address, size):
        """The address the bytes fall through to, or None. They fall through when the `size`
        bytes at `address` end in a near call (padding stripped) and nothing refers to the
        address after them: address + size, or where the padding that follows the call ends
        (functions.csv sizes stop at the code, the matched set's include the padding)."""
        if size <= 0:
            return None
        try:
            body = self.pe.read(address, size).rstrip(PADDING)
            if len(body) < 5 or body[-5] != CALL_REL32:
                return None
            end = address + len(body)
            while self.pe.read(end, 1) in (b'\x90', b'\xcc'):
                end += 1
        except CoffError:
            return None
        ends = {address + size, end}
        return None if any(self.referenced(e) for e in ends) else max(ends)


class Evidence:
    def __init__(self, matched, boundaries, functions, image=None):
        self.matched, self.boundaries, self.functions = matched, boundaries, functions
        self.image = image
        self.rows = sorted((a, v[0]) for a, v in functions.items())

    def kind(self, address):
        row = self.functions.get(address, (0, '', '', ()))
        return deleting.kind(self.matched.get(address), row[1], row[2])

    def exact(self, address):
        return bool((self.matched.get(address) or {}).get('exact'))

    def score(self, address):
        """The recorded score of `address`, or 0.0 when it has none."""
        try:
            return float((self.matched.get(address) or {}).get('score') or 0.0)
        except (TypeError, ValueError):
            return 0.0

    def container(self, address):
        """The functions.csv row that holds `address` strictly inside it, or None."""
        i = bisect.bisect_left(self.rows, (address, -1)) - 1
        if i >= 0:
            start, size = self.rows[i]
            if start < address < start + size:
                return start
        return None


# --- the checks ------------------------------------------------------------------------------

def hx(a):
    return f'0x{a:08x}'


def check_empty(rel, stack, ev):
    if stack.body is None or not _is_empty(stack.body):
        return []
    if _has_initializer_list(stack.header):
        return []
    out = []
    dtor = is_destructor(stack.header)
    own = [(k, a, n) for k, a, n in stack.anns if not (dtor and ev.kind(a))]
    dels = [(k, a, n) for k, a, n in stack.anns if dtor and ev.kind(a)]
    # A non-exact destructor under an exact deleting destructor, with its HYPOTHESIS: the docstring.
    under_exact = (dtor and stack.hypothesis and any(ev.exact(a) for _, a, _ in dels))
    stands = [(k, a, n) for k, a, n in own
              if under_exact and k == 'FUNCTION' and not ev.exact(a)
              and ev.score(a) >= DTOR_MIN_SCORE]
    hint = ''
    if dtor and any(ev.exact(a) for _, a, _ in dels):
        hint = (f'; under an exact deleting destructor a destructor stands from '
                f'{DTOR_MIN_SCORE:g}% with a // HYPOTHESIS: line directly above the stack '
                'saying what differs')
    for kind, a, n in own:
        if not ev.exact(a) and (kind, a, n) not in stands:
            out.append(Break('empty-body', rel, n, hx(a),
                             f'{kind} {hx(a)} claims an empty body and is not exact: an empty '
                             'body is allowed only where it compiles to the original\'s bytes'
                             + hint))
    if dels and not any(ev.exact(a) for _, a, _ in own):
        for kind, a, n in dels:
            if (stack.match_only or stands) and ev.exact(a):
                continue
            out.append(Break('empty-body', rel, n, hx(a),
                             f'{kind} {hx(a)} ({ev.kind(a)} deleting destructor) sits on an empty '
                             'destructor the stack does not claim exact, and is not itself exact '
                             'under a MATCH-ONLY comment: the body may stand in for the '
                             "class's real destructor"))
    return out


def check_fragments(rel, stack, ev):
    out = []
    for kind, a, n in stack.anns:
        bk = ev.boundaries.get(a)
        if bk in FRAGMENT_KINDS:
            out.append(Break('fragment-claim', rel, n, hx(a),
                             f'{kind} {hx(a)} is listed as {bk} in boundary_errors.tsv: '
                             'not a function of its own'))
            continue
        host = ev.container(a)
        if host is not None:
            joined = JOINED_TAG in ev.functions[host][3]
            out.append(Break('fragment-claim', rel, n, hx(a),
                             f'{kind} {hx(a)} lies inside {hx(host)}'
                             + (f' ({JOINED_TAG}: its exception prolog and body joined)'
                                if joined else '')
                             + ' in functions.csv: the tail of its neighbour'))
    return out


def check_falls_through(rel, stack, ev):
    out = []
    if ev.image is None:
        return out
    for kind, a, n in stack.anns:
        row = ev.functions.get(a)
        end = None if row is None else ev.image.falls_through(a, row[0])
        if end is None:
            continue
        exact = ev.exact(a)
        out.append(Break('falls-through', rel, n, hx(a),
                         f'{kind} {hx(a)} ({row[0]} bytes) ends in a call and nothing refers to '
                         f'{hx(end)}: the original goes on past the claim, which is the '
                         'head of a longer function'
                         + ('; it is exact, so the baseline cannot excuse it' if exact else ''),
                         hard=exact))
    return out


def stack_address(stack, ev, dtor):
    own = [a for _, a, _ in stack.anns if not (dtor and ev.kind(a))]
    return min(own or [a for _, a, _ in stack.anns])


def longest_ascending(values):
    """Indices of one longest strictly ascending subsequence of `values` (the earliest-ending
    one on ties), in order."""
    tails, tail_idx, prev = [], [], [None] * len(values)
    for i, v in enumerate(values):
        j = bisect.bisect_left(tails, v)
        if j == len(tails):
            tails.append(v)
            tail_idx.append(i)
        else:
            tails[j] = v
            tail_idx[j] = i
        prev[i] = tail_idx[j - 1] if j else None
    out, k = [], tail_idx[-1] if tail_idx else None
    while k is not None:
        out.append(k)
        k = prev[k]
    return out[::-1]


def check_order(rel, stacks, ev, known=()):
    """The address-order breaks among `stacks` of the unit `rel`. `known` holds the addresses the
    baseline lists for this unit: they are set aside first, so the run of the others, and with
    it what a new break is, does not move as the baseline shrinks. A known address is still a
    break while it sits out of that run's order, and stops being one (the baseline row goes
    stale) once it is moved into place."""
    entries = []
    for s in stacks:
        if s.def_line is None or s.match_only:
            continue
        dtor = s.body is not None and is_destructor(s.header)
        entries.append((stack_address(s, ev, dtor), s))
    rest = [i for i, (a, _) in enumerate(entries) if hx(a) not in known]
    keep = {rest[k] for k in longest_ascending([entries[i][0] for i in rest])}
    out = []
    for i, (a, s) in enumerate(entries):
        if i in keep:
            continue
        before = [entries[j] for j in sorted(keep) if j < i]
        after = [entries[j] for j in sorted(keep) if j > i]
        if hx(a) in known and (not before or before[-1][0] < a) and (not after or a < after[0][0]):
            continue
        where = []
        if before:
            where.append(f'after {hx(before[-1][0])} (line {before[-1][1].first_line})')
        if after:
            where.append(f'before {hx(after[0][0])} (line {after[0][1].first_line})')
        out.append(Break('address-order', rel, s.first_line, hx(a),
                         f'{hx(a)} is out of address order: it sits ' + ' and '.join(where)))
    return out


def check_own_names(files):
    """The own-name breaks of `files`, [(path, text, stacks)] of the whole tree."""
    out, functions, noted, global_at, global_of, calls = [], {}, set(), {}, {}, []

    def add(path, line, address, message):
        out.append(Break('own-name', path, line, '-' if address is None else hx(address),
                         message, hard=True))

    for path, text, stacks in files:
        if 'dc_' not in text:
            continue
        raws, blanked = text.split('\n'), blank_comments(text)
        codes, scopes = blanked.split('\n'), line_scopes(blanked)
        for s in stacks:
            m = OWN_FUNCTION.search(s.header)
            if not m or '(' in s.header[:m.start()]:
                continue
            # A stack claims one definition at several addresses: they share its name. The classes
            # and namespaces around the definition are part of it.
            around = ''.join(n + '::' for _, n in scopes[s.def_line - 1][0] if n)
            name, own = around + m.group(1) + m.group(2), [a for _, a, _ in s.anns]
            first = functions.setdefault(name, own)
            if first is not own:
                add(path, s.def_line, own[-1], f'{name} is already the name of {hx(first[-1])}: '
                    'one name, one address')
        for n, (raw, code) in enumerate(zip(raws, codes), 1):
            if 'dc_' not in code:
                continue
            for m in OWN_CALL.finditer(code):
                calls.append((path, n, m.group(1)))
            m = OWN_DECLARED.match(code)
            if m and HOME_COMMENT.search(raw):
                noted.add(m.group(1))
            around, inside = scopes[n - 1]
            if not inside and around and around[-1][0] == 'class':
                m = OWN_VIRTUAL.match(code)
                if m and not SLOT_COMMENT.search(raw):
                    add(path, n, None, f'{m.group(1)} is declared without its slot: end the line '
                        'with `// slot <n>`')
                m = OWN_MEMBER.match(code)
                if m and not OFFSET_COMMENT.search(raw):
                    add(path, n, None, f'{m.group(1) or m.group(2)} is declared without its offset: '
                        'end the line with `// +0x<offset>`')
            # Indented or not, what stands directly in a namespace has an address.
            free = around and not inside and all(kind == 'namespace' for kind, _ in around)
            m = OWN_GLOBAL.match(code.lstrip() if free else code)
            if not m:
                continue
            name, at = m.group(1) or m.group(2), ADDRESS_COMMENT.search(raw)
            if not at:
                add(path, n, None, f'{name} is declared without its address: end the line with '
                    '`// 0x<address>`')
                continue
            address = int(at.group(1), 16)
            first = global_at.setdefault(name, address)
            other = global_of.setdefault(address, name)
            if first != address:
                add(path, n, address, f'{name} is {hx(first)} elsewhere: one name, one address')
            elif other != name:
                add(path, n, address, f'{hx(address)} is already named {other}')
    claimed, told = {n.split('::')[-1] for n in functions}, set()
    for path, n, name in calls:
        if name not in claimed and name not in noted and name not in told:
            told.add(name)
            add(path, n, None, f'{name} has no claimed definition and no address on any line that '
                'declares it: its address is lost')
    renamed = {a: n for n, own in functions.items() for a in own}
    renamed.update(global_of)
    if renamed:
        for path, text, _ in files:
            if not any(int(a, 16) in renamed for a in ADDRESS_NAME.findall(text)):
                continue
            for n, code in enumerate(blank_comments(text).split('\n'), 1):
                for m in ADDRESS_NAME.finditer(code):
                    address = int(m.group(1), 16)
                    if address in renamed:
                        add(path, n, address, f'{m.group(0)} is named {renamed[address]} now: '
                            'rename every use')
    return out


def check_files(op_root, repo):
    out = []
    for d, dirs, files in os.walk(op_root):
        dirs[:] = sorted(x for x in dirs if not x.startswith('.'))
        for name in sorted(files):
            if name.startswith('.'):
                continue
            p = os.path.join(d, name)
            if name.lower().endswith(SOURCE_EXTS + HEADER_EXTS) or name == 'README.md':
                continue
            if d == op_root and name in ROOT_TABLES + ROOT_LIBRARY_HEADERS:
                continue
            rel = os.path.relpath(p, repo).replace(os.sep, '/')
            out.append(Break('non-source', rel, 1, '-',
                             'not a source, header, README.md or one of op/\'s tables'))
    return out


def lint(repo, op_root, ev, baseline=()):
    """Every break under op_root, sorted by path and line. `baseline` holds the baseline's
    (check, path, address) keys, which check_order sets aside."""
    out, read = check_files(op_root, repo), []
    for d, dirs, files in os.walk(op_root):
        dirs[:] = sorted(x for x in dirs if not x.startswith('.'))
        for name in sorted(files):
            low = name.lower()
            if name.startswith('.') or not low.endswith(SOURCE_EXTS + HEADER_EXTS):
                continue
            p = os.path.join(d, name)
            rel = os.path.relpath(p, repo).replace(os.sep, '/')
            with open(p, encoding='latin1') as f:
                text = f.read()
            stacks = read_stacks(text)
            read.append((rel, text, stacks))
            for s in stacks:
                out += check_empty(rel, s, ev)
                out += check_fragments(rel, s, ev)
                out += check_falls_through(rel, s, ev)
            if low.endswith(SOURCE_EXTS):
                known = {k[2] for k in baseline if k[0] == 'address-order' and k[1] == rel}
                out += check_order(rel, stacks, ev, known)
    out += check_own_names(read)
    return sorted(out, key=lambda b: (b.path, b.line, b.check))


def lint_lines(repo, op_root):
    """(warnings, uses, governed): the line-macro warnings; they never reach the baseline."""
    macros, asserts = line_macros(op_root)
    out, uses, governed = [], 0, 0
    for d, dirs, files in os.walk(op_root):
        dirs[:] = sorted(x for x in dirs if not x.startswith('.'))
        for name in sorted(files):
            if name.startswith('.') or not name.lower().endswith(SOURCE_EXTS + HEADER_EXTS):
                continue
            p = os.path.join(d, name)
            rel = os.path.relpath(p, repo).replace(os.sep, '/')
            with open(p, encoding='latin1') as f:
                text = f.read()
            w, u, g = check_lines(rel, text, read_stacks(text), macros,
                              assert_is_line(p, text, asserts) is True)
            out += w
            uses += u
            governed += g
    return sorted(out, key=lambda b: (b.path, b.line)), uses, governed


def line_macros(op_root):
    """(macros, asserts): the line macros other than `assert`, being `__LINE__`, `__FILE__` and
    every macro defined anywhere under op_root whose replacement mentions one, to a fixed
    point; and [(path, reaches)] for each project definition of `assert`, `reaches` saying
    whether its replacement mentions one. `assert` is a built-in line macro only when the
    project does not define it."""
    defs, asserts = {}, []
    for d, dirs, files in os.walk(op_root):
        dirs[:] = sorted(x for x in dirs if not x.startswith('.'))
        for name in sorted(files):
            if name.startswith('.') or not name.lower().endswith(SOURCE_EXTS + HEADER_EXTS):
                continue
            with open(os.path.join(d, name), encoding='latin1') as f:
                text = blank_comments(f.read())
            for m in DEFINE.finditer(text):
                if m.group(1) == 'assert':
                    asserts.append((os.path.join(d, name), m.group(2)))
                else:
                    defs[m.group(1)] = m.group(2)
    found = {'__LINE__', '__FILE__'}
    grew = True
    while grew:
        grew = False
        for name, repl in defs.items():
            if name not in found and any(re.search(r'\b%s\b' % re.escape(f), repl) for f in found):
                found.add(name)
                grew = True
    return found, [(p, any(re.search(r'\b%s\b' % re.escape(f), r) for f in found))
                   for p, r in asserts]


def assert_is_line(path, text, asserts):
    """True, False or None (cannot be told) for `assert` in the file at `path`: its own
    definition if it has one, else the definitions of the defining headers it directly
    includes, else all of them when they agree. No project definition: the built-in, True."""
    if not asserts:
        return True
    own = {r for p, r in asserts if p == path}
    if own:
        return own.pop() if len(own) == 1 else None
    included = {os.path.basename(i) for i in re.findall(
        r'^[ \t]*#[ \t]*include[ \t]*[<"]([^>"]+)', text, re.M)}
    seen = {r for p, r in asserts if os.path.basename(p) in included} or {r for _, r in asserts}
    return seen.pop() if len(seen) == 1 else None


def check_lines(rel, text, stacks, macros, assert_line=True):
    """(warnings, uses, governed) for the claimed functions of one file."""
    code = blank_comments(text)
    names = sorted(macros) + (['assert'] if assert_line else [])
    use = re.compile(r'\b(?:%s)\b' % '|'.join(map(re.escape, names)))
    warnings, uses, governed = [], 0, 0
    prev_end = 0
    for s in stacks:
        if s.span is None:
            continue
        lo, hi = s.span
        start, prev_end = prev_end, hi
        if not any(k == 'FUNCTION' for k, _, _ in s.anns):
            continue
        m = use.search(code, lo, hi)
        if not m:
            continue
        uses += 1
        if LINE_DIRECTIVE.search(code, start, m.start()):
            governed += 1
            continue
        line = code.count('\n', 0, m.start()) + 1
        warnings.append(Break('line-macro', rel, line, hx(s.anns[0][1]),
                              f'warning: {hx(s.anns[0][1])} uses {m.group(0)} and no #line '
                              'directive governs it'))
    return warnings, uses, governed


def baseline_text(breaks, old):
    rows = ['\t'.join(BASELINE_COLUMNS)]
    seen = set()
    for b in sorted(breaks, key=lambda b: (b.check, b.path, b.address)):
        if b.key in seen or b.hard:
            continue
        seen.add(b.key)
        reason = old.get(b.key) or b.message
        rows.append('\t'.join((b.check, b.path, b.address, reason.replace('\t', ' '))))
    return '\n'.join(rows) + '\n'


def load_image(exe, no_hash):
    """The executable as an Image, or None (after an INFO line) when there is none. A file that
    is not the retail one raises OSError: the rule would judge the wrong bytes."""
    if exe is None:
        from harness.lib import paths
        exe = paths.EXE
    if not os.path.isfile(exe):
        print(f'lint_claims: INFO no executable at {exe}: the falls-through rule is skipped')
        return None
    if not no_hash:
        sys.path.insert(0, os.path.join(REPO, 'tools'))
        import rtti_symbols
        problem = rtti_symbols.exe_hash_problem(exe)
        if problem:
            raise OSError(problem)
    with open(exe, 'rb') as f:
        return Image(f.read())


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('--repo', default=REPO, help='repository root (default: this checkout)')
    ap.add_argument('--op', help='source tree (default: <repo>/op)')
    ap.add_argument('--matched-set', help='default: <repo>/analysis/results/matched_set.json')
    ap.add_argument('--boundaries', help='default: <repo>/analysis/results/boundary_errors.tsv')
    ap.add_argument('--functions', help='default: <repo>/ghidra/exports/functions.csv')
    ap.add_argument('--baseline', help='default: <repo>/analysis/results/lint_baseline.tsv')
    ap.add_argument('--exe', help='the retail executable for the falls-through rule '
                    '(default: the install the harness uses; absent: the rule is skipped)')
    ap.add_argument('--no-hash', action='store_true', help='skip the retail hash check (tests)')
    ap.add_argument('--all', action='store_true', help='also print the breaks the baseline holds')
    ap.add_argument('--write-baseline', action='store_true',
                    help='rewrite the baseline to the breaks found now, keeping existing reasons')
    args = ap.parse_args(argv)
    repo = os.path.abspath(args.repo)
    res = os.path.join(repo, 'analysis', 'results')
    op_root = os.path.abspath(args.op or os.path.join(repo, 'op'))
    baseline_path = args.baseline or os.path.join(res, 'lint_baseline.tsv')
    try:
        image = load_image(args.exe, args.no_hash)
        ev = Evidence(load_matched(args.matched_set or os.environ.get('HARNESS_MATCHED_SET')
                                   or os.path.join(res, 'matched_set.json')),
                      load_boundaries(args.boundaries or os.path.join(res, 'boundary_errors.tsv')),
                      load_functions(args.functions
                                     or os.path.join(repo, 'ghidra', 'exports', 'functions.csv')),
                      image)
        baseline = load_baseline(baseline_path)
    except (OSError, ValueError, KeyError, CoffError) as e:
        print(f'lint_claims: cannot read an input: {e}', file=sys.stderr)
        return 2
    if not os.path.isdir(op_root):
        print(f'lint_claims: no source tree at {op_root}', file=sys.stderr)
        return 2
    if args.write_baseline and image is None and any(k[0] == 'falls-through' for k in baseline):
        print('lint_claims: --write-baseline needs the executable here: without it the '
              'falls-through rule does not run, and its baseline rows would be dropped',
              file=sys.stderr)
        return 2
    breaks = lint(repo, op_root, ev, () if args.write_baseline else baseline)
    if args.write_baseline:
        with open(baseline_path, 'w', newline='') as f:
            f.write(baseline_text(breaks, baseline))
        print(f'lint_claims: wrote {len({b.key for b in breaks})} rows to {baseline_path}')
        return 0
    warnings, uses, governed = lint_lines(repo, op_root)
    found = {b.key for b in breaks}
    new = [b for b in breaks if b.hard or b.key not in baseline]
    known = [b for b in breaks if not b.hard and b.key in baseline]
    # Without the executable the falls-through rule did not run: its rows cannot be judged.
    stale = sorted(k for k in baseline if k not in found
                   and not (image is None and k[0] == 'falls-through'))
    for b in new:
        print(b)
    if args.all:
        for b in known:
            print(f'{b} (in the baseline)')
    for check, path, address in stale:
        print(f'{path}: {check}: {address} is in the baseline but no longer occurs; '
              'delete its row from the baseline')
    for w in warnings:
        print(w)
    print(f'lint_claims: line macros: {uses} claimed functions use one, {governed} governed by '
          f'#line, {len(warnings)} flagged (warnings; exit status unaffected)')
    counts = ', '.join(f'{c} {sum(1 for b in new if b.check == c)}' for c in CHECKS)
    print(f'lint_claims: {len(new)} new ({counts}), {len(known)} in the baseline, '
          f'{len(stale)} stale baseline rows')
    return 1 if new or stale else 0


if __name__ == '__main__':
    sys.exit(main())
