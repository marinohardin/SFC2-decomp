"""One function on two real classes: the relocation break that `--all` fails (harness/README.md,
step 8, "Two real classes").

A relocation of an exact function that names another symbol than the symbol table (or the claim)
has at its target is usually a stand-in: the caller declared the callee on an invented class,
which is normal while the callee is unwritten. It is a mistake when both symbols place the
function on a real class or namespace and the two differ: one of them names the wrong class, and
nothing else would ever challenge it. `verdict` says whether a break is that case; the caller
(harness/lib/verify.py) leaves out a `folded` break, whose several names are the original's.

A scope is real when no component of it is a stand-in, as the harness already judges one: a
placeholder name of harness/lib/standins.py (`fn_<address>_<Word>`, `c_...`, `<name>_<address>`)
or a `t...` class no evidence knows (standins.kind_of), a placeholder component of the symbol
table's rules (tools/symbols.py is_placeholder: `tObject_<address>`, `c_<Class>_Field<N>`,
`vfunction<N>`, ...), or any name holding eight hex digits (an address). A function with no
scope (a free function in the global namespace) is on no class, and is never this case.
"""
import os
import re

from . import paths, standins, symtab

HEX8 = re.compile(r'[0-9a-fA-F]{8}')
_TOOL = None


def tool():
    global _TOOL
    if _TOOL is None:
        _TOOL = symtab.tool()
    return _TOOL


def known_names():
    """The class names the evidence knows (standins.known_tokens of its default files)."""
    return standins.known_tokens(standins.default_known_files())


def scope(symbol):
    """'Outer::Inner' of a plain MSVC function symbol, '' for a free function in the global
    namespace, None for a symbol the table's decoder does not read with certainty."""
    t = tool()
    d = t.decode_symbol(symbol)
    if d is None:
        return None
    return t.split_qualified(d[0])[0]


def member(symbol):
    """The function's own name (last component) of a symbol, or None."""
    t = tool()
    d = t.decode_symbol(symbol)
    return None if d is None else t.split_qualified(d[0])[1]


def is_standin(name, known):
    """True when one scope component is a stand-in (see the module's description). Any name
    holding eight hex digits counts as one, even a real class whose name happens to: the check is
    conservative, so such a class is never judged real, and a break on it is missed (a known
    false negative)."""
    return (bool(standins.kind_of(name, known)) or tool().is_placeholder(name)
            or bool(HEX8.search(name)))


def is_real(scope_text, known):
    """True for a non-empty scope none of whose components is a stand-in."""
    return bool(scope_text) and not any(is_standin(c, known)
                                        for c in tool().components(scope_text))


def verdict(table_symbol, reloc_symbol, known):
    """(table scope, relocation scope) when both symbols place the function on a real class or
    namespace and the two differ, else None."""
    ts, rs = scope(table_symbol), scope(reloc_symbol)
    if ts is None or rs is None or ts == rs:
        return None
    if is_real(ts, known) and is_real(rs, known):
        return ts, rs
    return None


def declaring_header(scope_text, name, decls, repo=None):
    """The header (path relative to the repository) that declares the class or namespace
    `scope_text` and mentions the function `name`, from `decls`
    (standins.tree_declarations: {class name: (path, line)}), or ''."""
    repo = repo or paths.REPO
    last = tool().components(scope_text)[-1]
    hit = decls.get(last)
    if not hit or not hit[0].endswith(('.h', '.hpp', '.inl')):
        return ''
    try:
        with open(os.path.join(repo, hit[0]), errors='replace') as f:
            text = f.read()
    except OSError:
        return ''
    if name and not re.search(r'(?<![A-Za-z0-9_])~?' + re.escape(name) + r'\s*\(', text):
        return ''
    return hit[0]


def advice(b, table_scope, reloc_scope, header, claimed_target):
    """What the author does about the break `b` in the same pull request."""
    if header:
        first = (f'if {table_scope} is right, call it through the declaration in {header} '
                 '(include it, cast if needed) instead of a local one')
    else:
        first = (f'if {table_scope} is right, declare the callee on {table_scope} (no header '
                 'under op/ declares it yet)')
    if claimed_target:
        second = (f'if {reloc_scope} is right, the claim at {b["target"]} is on the wrong class: '
                  'move it there')
    else:
        second = (f'if {reloc_scope} is right, correct the table: python3 tools/symbols.py replace '
                  f'{b["target"]} \'{b["symbol"]}\' --reason "<why>"')
    return f'{first}; {second}'
