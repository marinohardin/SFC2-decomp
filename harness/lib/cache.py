"""The incremental build and the score cache.

A unit is rebuilt only when its build key changes: the compile command, the compiler (its
wrapper and its files, or the image), and the content of every file the unit includes. The
includes are found by following `#include` lines through the command's /I folders, every one
of them whatever `#if` surrounds it, so a header is never missed; a unit with an include this
cannot read (`#include MACRO`) is always rebuilt. The key and the objects stay in the unit's
build folder, per checkout, because listings carry the checkout's paths.

A function is rescored only when its score key changes: its compiled object (timestamp masked),
the symbol scored, its address and size, the original exe, the function index and its funclet
parents, the judge's own code and objdiff. Scores are content-addressed, so they are shared by every checkout, under
HARNESS_SHARED/cache/. Only a completed objdiff comparison is stored.

HARNESS_NO_CACHE=1 turns both off: every unit is compiled and every function scored. CI runs
that way, so no cached build or score stands in a pull request's check.
"""
import contextlib
import hashlib
import json
import os
import re
import subprocess
import threading

from . import paths
from .claims import INCLUDE

# The environment the wrappers and the compiler read.
KEY_ENV = ('MSVC_VERSION', 'MSVC_EXTRA_INCLUDE', 'MSVC_LIB', 'MSVC_LIB_SET', 'SFCOP_ROOT',
           'SFCOP_MSVC_IMAGE', 'CL', '_CL_', 'INCLUDE', 'LIB')
ANY_INCLUDE = re.compile(r'^\s*#\s*include\b')
LIB = os.path.dirname(os.path.abspath(__file__))
_memo = {}
_lock = threading.Lock()


def enabled():
    return os.environ.get('HARNESS_NO_CACHE', '') in ('', '0')


def _hash_files(h, files):
    for p in files:
        h.update(p.encode() + b'\0')
        try:
            with open(p, 'rb') as f:
                for chunk in iter(lambda: f.read(1 << 20), b''):
                    h.update(chunk)
        except OSError:
            h.update(b'<missing>')
        h.update(b'\0')


def _memoized(key, compute):
    with _lock:
        if key in _memo:
            return _memo[key]
    value = compute()
    with _lock:
        _memo[key] = value
    return value


def _tree(root):
    out = []
    for d, dirs, files in os.walk(root):
        dirs.sort()
        out += [os.path.join(d, f) for f in sorted(files)]
    return out


def compiler_id(cl, version):
    """A hash of everything the compiler wrapper `cl` runs for MSVC_VERSION `version`, or None
    when it cannot be told (no image): then nothing is reused."""
    def compute():
        h = hashlib.sha256()
        here = os.path.dirname(os.path.abspath(cl))
        name = os.path.basename(cl)
        if name == 'cl-native':
            tools = os.environ.get('SFCOP_TOOLS') or paths.TOOLS
            _hash_files(h, [cl, paths.wibo(tools)]
                        + _tree(os.path.join(tools, 'msvc6', f'msvc{version}')))
        elif name == 'cl' and os.path.isfile(os.path.join(here, 'msvc-run')):
            image = os.environ.get('SFCOP_MSVC_IMAGE', 'sfcop-msvc6:latest')
            try:
                p = subprocess.run(['docker', 'image', 'inspect', '--format', '{{.Id}}', image],
                                   capture_output=True, text=True, timeout=60)
            except (OSError, subprocess.TimeoutExpired):
                return None
            if p.returncode != 0 or not p.stdout.strip():
                return None
            h.update(p.stdout.strip().encode())
            _hash_files(h, [cl, os.path.join(here, 'msvc-run')])
        else:
            _hash_files(h, [cl])
        return h.hexdigest()
    return _memoized(('compiler', cl, version), compute)


def include_dirs(cmd, env):
    """The folders a compile command searches: its /I arguments, then MSVC_EXTRA_INCLUDE."""
    dirs = []
    for i, a in enumerate(cmd):
        if a in ('/I', '-I') and i + 1 < len(cmd):
            dirs.append(cmd[i + 1])
        elif a[:2] in ('/I', '-I') and len(a) > 2:
            dirs.append(a[2:])
    for d in (env.get('MSVC_EXTRA_INCLUDE') or '').split(';'):
        if d:
            dirs.append(d[2:] if re.match(r'^[A-Za-z]:', d) else d)
    return dirs


def compiler_include_dir(cl, version):
    """The compiler's own include folder, or None when it cannot be told from here (the image's
    headers are not on this machine): then the closure stops at the headers it cannot find, as
    before. compiler_id hashes this folder's files, so their content is not hashed again."""
    if os.path.basename(cl) != 'cl-native':
        return None
    d = os.path.join(os.environ.get('SFCOP_TOOLS') or paths.TOOLS, 'msvc6', f'msvc{version}',
                     'Include')
    return d if os.path.isdir(d) else None


def _includes(p, fixed):
    """The (delimiter, name) of every #include line of file `p`, or None when a line names no file.
    A file of the compiler's folder (`fixed`) is scanned once, and a macro include in it is
    skipped, not fatal."""
    def compute():
        try:
            with open(p, encoding='latin1') as f:
                lines = f.readlines()
        except OSError:
            return ()
        out = []
        for line in lines:
            if not ANY_INCLUDE.match(line):
                continue
            m = INCLUDE.match(line)
            if m:
                out.append((m.group(1), m.group(2)))
            elif not fixed:
                return None
        return tuple(out)
    return _memoized(('scan', p), compute) if fixed else compute()


_kept_paths = None


@contextlib.contextmanager
def paths_kept():
    """While this is open, a path's existence and real path are asked of the disk once. The units
    of one batch share their headers and the folders searched for them; a batch reads one state of
    the tree. Contents are not kept: build_key hashes every file anew for each unit. Outside it,
    every question goes to the disk, so a header that appears between two builds is seen."""
    global _kept_paths
    before, _kept_paths = _kept_paths, {}
    try:
        yield
    finally:
        _kept_paths = before


def _asked(question, p):
    # Two threads may both ask the disk for one path; the answers are the same.
    kept = _kept_paths
    if kept is None:
        return question(p)
    key = (question, p)
    if key not in kept:
        kept[key] = question(p)
    return kept[key]


def _is_file(p):
    return _asked(os.path.isfile, p)


def _real(p):
    return _asked(os.path.realpath, p)


def dependencies(unit_path, dirs, missing=None, fixed_dir=None):
    """Every file the unit reads that can be found: itself and what it includes, directly or
    through other files, following every #include line. None when an #include line names no
    file (a macro include): such a unit cannot be keyed.

    A quoted include is looked for as MSVC does: beside the including file, then beside each
    file that included it, back to the unit, then on `dirs`; an angle include only on `dirs`.
    Each path looked at before the one found (every path, when none is) is added to `missing`,
    so a header that later appears earlier on the search changes the key. `dirs` ends with the
    compiler's own folder `fixed_dir`, when it is known: the closure follows into it, so a header
    of `dirs` that a compiler header includes, or that shadows one, is found."""
    seen, todo = set(), [(_real(unit_path), ())]
    while todo:
        p, parents = todo.pop()
        if p in seen:
            continue
        seen.add(p)
        fixed = bool(fixed_dir) and p.startswith(_real(fixed_dir) + os.sep)
        incs = _includes(p, fixed)
        if incs is None:
            return None
        chain = (os.path.dirname(p),) + parents
        for delim, name in incs:
            search = (list(chain) if delim == '"' else []) + list(dirs)
            found = None
            for d in search:
                cand = os.path.join(d, name)
                if _is_file(cand):
                    found = _real(cand)
                    break
                if missing is not None:
                    missing.append(os.path.normpath(cand))
            if found is not None:
                todo.append((found, chain))
    return sorted(seen)


def build_key(cmd, cwd, env, unit_path):
    """The build key of one compile, or None when it cannot be keyed."""
    if not enabled():
        return None
    version = env.get('MSVC_VERSION', '6.4')
    comp = compiler_id(cmd[0], version)
    if comp is None:
        return None
    dirs = [d if os.path.isabs(d) else os.path.join(cwd, d) for d in include_dirs(cmd, env)]
    missing = []
    fixed = compiler_include_dir(cmd[0], version)
    deps = dependencies(unit_path, dirs + ([fixed] if fixed else []), missing, fixed)
    if deps is None:
        return None
    if fixed:
        # compiler_id already covers the compiler's own files.
        root = _real(fixed) + os.sep
        deps = [d for d in deps if not d.startswith(root)]
    h = hashlib.sha256(b'build 2\0' + comp.encode() + b'\0' + cwd.encode() + b'\0')
    h.update('\0'.join(cmd).encode() + b'\0')
    for v in KEY_ENV:
        h.update(f'{v}={env.get(v, "")}\0'.encode())
    h.update('\0'.join(sorted(set(missing))).encode() + b'\0')
    _hash_files(h, deps)
    return h.hexdigest()


def judge_files():
    """The judge's code: every module of harness/lib, so a change to any of them, imported by the
    scorer or not, compares every function again."""
    return sorted(os.path.join(LIB, f) for f in os.listdir(LIB) if f.endswith('.py'))


def _judge_id():
    def compute():
        h = hashlib.sha256(b'judge 1\0')
        _hash_files(h, judge_files() + [paths.OBJDIFF])
        return h.hexdigest()
    return _memoized('judge', compute)


def _inputs_id(exe_sha):
    def compute():
        h = hashlib.sha256(b'inputs 2\0' + exe_sha.encode() + b'\0')
        _hash_files(h, [paths.FUNCTIONS_CSV, paths.FUNCLET_PARENTS, paths.DATA_SYMBOLS]
                    + list(paths.SYMBOL_TSVS))
        return h.hexdigest()
    return _memoized(('inputs', exe_sha), compute)


def _file_sha(path):
    def compute():
        h = hashlib.sha256()
        _hash_files(h, [path])
        return h.hexdigest()
    return _memoized(('file', path), compute)


def object_hash(obj_path):
    """The object's hash with its COFF timestamp (bytes 4 to 8) masked: a recompile of the same
    source gives the same hash."""
    with open(obj_path, 'rb') as f:
        raw = bytearray(f.read())
    raw[4:8] = b'\0\0\0\0'
    return hashlib.sha256(raw).hexdigest()


def score_key(obj_path, symbol, address, size, exe=None, extra=''):
    """The key of one function's score, or None (nothing reused). `exe` is the image scored
    against: verify's check_exe gives it the sha256 of its bytes; None stands for paths.EXE.
    `extra` is the rest of what the comparison read (verify.claim_credits: the source claims
    credited to the symbols the object names); when it is empty the key is the one it was before
    `extra` existed, so the stored scores of every other object stay valid."""
    if not enabled():
        return None
    exe_sha = _file_sha(paths.EXE) if exe is None else getattr(exe, 'sha256', None)
    if exe_sha is None:
        return None
    h = hashlib.sha256(b'score 1\0')
    for part in (object_hash(obj_path), symbol, f'{address:08x}', str(size), _judge_id(),
                 _inputs_id(exe_sha)) + ((extra,) if extra else ()):
        h.update(part.encode() + b'\0')
    return h.hexdigest()


def _score_path(key):
    return os.path.join(paths.SHARED, 'cache', 'scores', key[:2], key + '.json')


def load_score(key):
    """The stored entry, or None: a missing, unreadable or malformed entry is a miss."""
    if key is None:
        return None
    try:
        with open(_score_path(key)) as f:
            entry = json.load(f)
    except (OSError, ValueError):
        return None
    if (not isinstance(entry, dict) or not isinstance(entry.get('result'), dict)
            or not isinstance(entry.get('side_by_side'), str)):
        return None
    return entry


def store_score(key, value):
    if key is None:
        return
    path = _score_path(key)
    tmp = f'{path}.{os.getpid()}.{threading.get_ident()}.part'
    # A cache never changes a result: an entry that cannot be written is left out.
    try:
        os.makedirs(os.path.dirname(path), exist_ok=True)
        with open(tmp, 'w') as f:
            json.dump(value, f)
        os.replace(tmp, path)
    except OSError:
        try:
            os.remove(tmp)
        except OSError:
            pass


# The unit-results cache: what one --all run scored for a unit's functions, kept so a scoped run
# (verify --all --reuse, the loop's per-round whole-tree check) need not score them again while
# nothing they depend on has changed (harness/README.md, "Scoped round checks"). It lives in the
# checkout's build folder, since results name its files, and goes when that folder is cleaned.
# Only a run given --reuse reads it: a full --all still scores every function, through the score
# cache, as before.
UNIT_RESULTS = '.unit-results'


def unit_key(out_dir, exe_sha, signature):
    """The key of one unit's results, or None (nothing kept): the unit's build key (its compile
    command, the compiler and every file it includes, as compile_unit stamped it in `out_dir`),
    the judge's code and objdiff, the inputs (the exe, the function index, the SDK tables), and
    `signature`, a text naming everything else its scoring read (verify.unit_signature: which
    functions, their annotations, their claim rows and their matched-set entries)."""
    if not enabled() or not exe_sha or not out_dir:
        return None
    try:
        with open(os.path.join(out_dir, 'build.key')) as f:
            bkey = f.read().strip()
    except OSError:
        return None
    if not bkey:
        return None
    h = hashlib.sha256(b'unit 1\0')
    for part in (bkey, _judge_id(), _inputs_id(exe_sha), signature):
        h.update(part.encode() + b'\0')
    return h.hexdigest()


def _unit_path(key):
    return os.path.join(paths.BUILD, UNIT_RESULTS, key[:2], key + '.json')


def load_unit(key):
    """The results stored under `key`, or None: a missing, unreadable or malformed entry is a
    miss."""
    if key is None:
        return None
    try:
        with open(_unit_path(key)) as f:
            entry = json.load(f)
    except (OSError, ValueError):
        return None
    results = entry.get('results') if isinstance(entry, dict) else None
    if not isinstance(results, list) or not all(isinstance(r, dict) for r in results):
        return None
    return results


def store_unit(key, results):
    """Keep `results` under `key`; an entry that cannot be written is left out."""
    if key is None:
        return
    path = _unit_path(key)
    tmp = f'{path}.{os.getpid()}.{threading.get_ident()}.part'
    try:
        os.makedirs(os.path.dirname(path), exist_ok=True)
        with open(tmp, 'w') as f:
            json.dump({'results': results}, f)
        os.replace(tmp, path)
    except (OSError, TypeError, ValueError):
        try:
            os.remove(tmp)
        except OSError:
            pass
