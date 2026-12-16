"""Which units read a header: the include scan of the scoped round check (harness/README.md,
"Scoped round checks").

A round that changed headers under the source root is checked over the units that read one of
them, directly or through other headers, plus its own units; every other unit keeps its results.
The scan follows `#include` lines exactly as the build key does (harness/lib/cache.py
`dependencies`): through each unit's own /I folders (harness/units.json, `source._flags`),
MSVC_EXTRA_INCLUDE and the compiler's own include folder, every include whatever `#if` surrounds
it. A path the search probes before the one it finds counts as read, so a new header that would
shadow an old one is caught.

It cannot be trusted, and Untrusted is raised (the caller then runs the full check), when:

  - a unit has an `#include` this cannot follow (`#include MACRO`), since it may read anything;
  - a unit has no compile profile, so its include folders are unknown;
  - the compiler's own include folder is not on this machine (the image's compiler), since a
    header of the source tree reached through a compiler header would be missed.

The answer is kept in $HARNESS_STATE/include-scan.json under a key of HEAD, the content of every
file the round changed under the source root, harness/units.json, the include environment and
the size and time of every file in the include folders outside the source root, so
the loop's own check after the Stop hook's reads it instead of scanning again.

    python3 -m harness.lib.includers <header> [...]   prints each header's readers, paths
                                                      relative to the source root
"""
import hashlib
import json
import os
import subprocess
import sys

from . import cache, paths, source

VERSION = 1
HEADER_EXTENSIONS = ('.h', '.hpp', '.hh', '.inl')
RECORD = 'include-scan.json'


class Untrusted(Exception):
    """The scan cannot say which units read a file; the message says why."""


def is_header(rel):
    """A file the scan may scope: a header extension, or none at all (op/xtree, op/xstring shadow
    the compiler's own extensionless headers)."""
    ext = os.path.splitext(rel)[1].lower()
    return ext in HEADER_EXTENSIONS or ext == ''


def _real(p):
    return os.path.normpath(os.path.realpath(p))


def unit_reads(unit_path, profile, src_root, environ, fixed):
    """The files compiling the unit reads or probes, as normalized real paths; None when an
    include cannot be followed. The same search as cache.build_key: the compile runs in the unit's
    own folder."""
    here = os.path.dirname(os.path.abspath(unit_path))
    dirs = [d if os.path.isabs(d) else os.path.join(here, d)
            for d in cache.include_dirs(source._flags(profile, src_root), environ)]
    missing = []
    deps = cache.dependencies(unit_path, dirs + ([fixed] if fixed else []), missing, fixed)
    if deps is None:
        return None
    return {_real(p) for p in deps} | {_real(p) for p in missing}


def scan(headers, cfg=None, src_root=None, environ=None, fixed=None, cl=None):
    """{header: sorted units that read it}, both relative to the source root. `fixed`: the
    compiler's include folder (default: the harness compiler's, cache.compiler_include_dir)."""
    cfg = cfg or source.load_units()
    src_root = src_root or paths.SRC_ROOT
    environ = os.environ if environ is None else environ
    cl = cl or paths.HARNESS_CL
    folders = {}

    def compiler_folder(profile):
        if fixed is not None:
            return fixed
        version = str(profile.get('compiler', '6.4'))
        if version not in folders:
            folders[version] = cache.compiler_include_dir(cl, version)
        if folders[version] is None:
            raise Untrusted('the compiler\'s own include folder is not on this machine, so a '
                            'header reached through it cannot be followed')
        return folders[version]
    wanted = {_real(os.path.join(src_root, h)): h for h in headers}
    out = {h: set() for h in headers}
    for rel in sorted(cfg['units']):
        path = os.path.join(src_root, rel)
        try:
            _, profile = source.unit_profile(cfg, src_root, path)
        except source.SourceError:
            raise Untrusted(f'{rel} has no compile profile, so its include folders are unknown')
        reads = unit_reads(path, profile, src_root, environ, compiler_folder(profile))
        if reads is None:
            raise Untrusted(f'{rel} has an #include the scan cannot follow (a macro), so it may '
                            'read any header')
        for p in reads & wanted.keys():
            out[wanted[p]].add(rel)
    return {h: sorted(u) for h, u in out.items()}


def _git(args, cwd):
    try:
        p = subprocess.run(['git'] + args, cwd=cwd, capture_output=True, text=True, timeout=60)
    except (OSError, subprocess.TimeoutExpired):
        return None
    return p.stdout.strip() if p.returncode == 0 else None


def outside_folders(cfg=None, src_root=None, environ=None, cl=None):
    """The include folders outside the source root the scan may read: MSVC_EXTRA_INCLUDE, any
    absolute /I of a profile that is not under the source root, and the compiler's own folder."""
    cfg = cfg or source.load_units()
    src_root = _real(src_root or paths.SRC_ROOT)
    environ = os.environ if environ is None else environ
    cl = cl or paths.HARNESS_CL
    out = set()
    for profile in cfg['profiles'].values():
        for d in cache.include_dirs(source._flags(profile, src_root), environ):
            if os.path.isabs(d):
                out.add(_real(d))
        fixed = cache.compiler_include_dir(cl, str(profile.get('compiler', '6.4')))
        if fixed:
            out.add(_real(fixed))
    return sorted(d for d in out if d != src_root and not d.startswith(src_root + os.sep))


def _stat_tree(h, folder):
    """The path, size and modification time of every file under `folder`, into hash h: a header
    there that changes, appears or goes changes the key without reading every file."""
    for p in cache._tree(folder):
        try:
            st = os.stat(p)
            h.update(f'{p}\0{st.st_size}\0{st.st_mtime_ns}\0'.encode())
        except OSError:
            h.update(f'{p}\0<missing>\0'.encode())


def tree_key(changed, src_root=None, environ=None, folders=None):
    """A key for the tree the scan reads: HEAD, the content of every changed file (paths relative
    to the source root), harness/units.json, the include environment, and the size and time of
    every file in the include folders outside the source root (`folders`, default
    outside_folders()). None without a HEAD."""
    src_root = src_root or paths.SRC_ROOT
    environ = os.environ if environ is None else environ
    head = _git(['rev-parse', 'HEAD'], src_root)
    if not head:
        return None
    h = hashlib.sha256(f'includers {VERSION}\0{head}\0{_real(src_root)}\0'.encode())
    for v in ('MSVC_EXTRA_INCLUDE', 'SFCOP_TOOLS', 'HARNESS_CL', 'HARNESS_COMPILER'):
        h.update(f'{v}={environ.get(v, "")}\0'.encode())
    cache._hash_files(h, [paths.UNITS] + [os.path.join(src_root, p) for p in sorted(changed)])
    for folder in (outside_folders(src_root=src_root, environ=environ) if folders is None
                   else folders):
        h.update(f'folder {folder}\0'.encode())
        _stat_tree(h, folder)
    return h.hexdigest()


def _record_path():
    return os.path.join(paths.STATE, RECORD)


def readers(headers, changed=None, scanner=None):
    """scan(headers), through the record when its key matches. `changed`: every file the round
    changed under the source root (for the key); without it nothing is kept."""
    headers = sorted(headers)
    key = tree_key(changed) if changed is not None else None
    if key:
        try:
            with open(_record_path()) as f:
                r = json.load(f)
            if r.get('key') == key and r.get('headers') == headers:
                return r['readers']
        except (OSError, ValueError, AttributeError):
            pass
    found = (scanner or scan)(headers)
    if key:
        try:
            os.makedirs(paths.STATE, exist_ok=True)
            tmp = _record_path() + '.part'
            with open(tmp, 'w') as f:
                json.dump({'key': key, 'headers': headers, 'readers': found}, f)
            os.replace(tmp, _record_path())
        except OSError:
            pass
    return found


def main(argv=None):
    a = list(sys.argv[1:] if argv is None else argv)
    if not a or a[0].startswith('-'):
        print(__doc__)
        return 2
    try:
        found = scan(a)
    except Untrusted as e:
        print(f'untrusted: {e}')
        return 1
    for h in a:
        print(f'{h}: {len(found[h])} units')
        for u in found[h]:
            print(f'  {u}')
    return 0


if __name__ == '__main__':
    sys.exit(main())
