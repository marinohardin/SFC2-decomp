#!/usr/bin/env python3
"""Progress badges, bars and a treemap of the game's code, as SVG files for the README.

    python3 tools/progress_chart.py [--out DIR]

Reads, all from the repository:
  analysis/results/progress/op/progress.json   the figures scripts/progress.py wrote (the badges and
                                            the bars)
  ghidra/exports/functions.csv              every function's address, size, kind and library flag
  op/UNITS.tsv                            the translation units and their address ranges
  analysis/results/matched_set.json         the best verified score of every attempted function
  analysis/results/progress/op/eh_funclet_parents.tsv
                                            the parent of each C++ EH funclet, whose bytes count
                                            with its parent's as they do in progress.py

Writes into analysis/results/progress/op/ (or --out):
  badge-exact.svg       game code rebuilt byte-exact, % of game code bytes
  badge-functions.svg   game functions rebuilt byte-exact, % of game functions
  badge-partial.svg     game code claimed and scored but not yet exact, % of game code bytes
  badge-named.svg       game functions named from a real symbol, % of game functions
  bars.svg              two bars, game functions and game code bytes: exact, partial, not written
  treemap.svg           one rectangle per unit, area = its game code bytes (EH funclets counted
                        with their parent function, as in progress.py), grouped by top-level
                        directory; bright green when every function in it is exact, otherwise dark
                        grey shading toward green by the share of its bytes matched (exact bytes,
                        plus partial scores from the matched set weighted by size); a box shows
                        its unit's name and that share where they fit

The badges and the bars repeat progress.json, so they are only as current as it is: run
`python3 scripts/progress.py --markdown --matched-set analysis/results/matched_set.json` first,
then this, when a batch closes. The output has no timestamp, so running it twice on the same
inputs changes nothing. Standard library only.
"""
import argparse
import bisect
import csv
import html
import json
import os
import pathlib
import re
import sys

ROOT = pathlib.Path(__file__).resolve().parents[1]
PROGRESS = ROOT / 'analysis' / 'results' / 'progress' / 'op'

WIDTH, HEIGHT = 1200, 600
LABEL_SIZES = (12, 10, 8)  # a box's name takes the largest that fits it whole; smaller is unreadable
                           # in the README, which shows the map at about three quarters
LABEL_MIN_CHARS = 6        # a name cut shorter than this is not drawn
GROUP_GAP = 2           # pixels between top-level directory groups
COLOR_EMPTY = (0x33, 0x36, 0x33)
COLOR_PARTIAL = (0x3d, 0x8f, 0x3d)
COLOR_DONE = (0x00, 0xd0, 0x00)
BARS_WIDTH, BARS_HEIGHT = 1000, 236
BAR_X, BAR_WIDTH, BAR_HEIGHT = 200, 580, 30
BAR_EXACT, BAR_PARTIAL, BAR_NONE = '#2ea043', '#d29922', '#484f58'
BADGE_LABEL = '#555'
BADGE_VALUE = '#347abe'


# --- inputs ------------------------------------------------------------------------------------

def badge_values(progress):
    """(exact, partial, named, functions) percentages for the game-only scope.

    Partial is claimed and scored but not exact; a progress.json older than schema 3 has none.
    Functions is the share of game functions that are exact (the others are shares of bytes)."""
    g = progress['scopes']['game']
    st = g['status']
    exact = st['exact']['pct_bytes']
    partial = st.get('partial', {}).get('pct_bytes', 0.0)
    named = g['named_real_symbol']['pct_functions']
    functions = st['exact'].get('pct_functions', 0.0)
    return exact, partial, named, functions


def _addresses(entries):
    out = set()
    for e in entries or []:
        a = e.get('address') if isinstance(e, dict) else e
        if isinstance(a, int):
            out.add(a)
        elif a is not None:
            out.add(int(str(a), 16))
    return out


def read_funclet_parents(path):
    """funclet address -> parent function address, from eh_funclet_parents.tsv ({} if absent)."""
    out = {}
    if not path or not os.path.exists(path):
        return out
    with open(path) as f:
        for line in f:
            parts = line.rstrip('\n').split('\t')
            if line.startswith('#') or len(parts) < 2 or parts[0] == 'funclet':
                continue
            out[int(parts[0], 16)] = int(parts[1], 16)
    return out


def matched_exact(matched):
    return {int(k, 16) for k, v in (matched.get('functions') or {}).items() if v.get('exact')}


def read_units(functions_csv, units_tsv, progress, matched, funclet_parents=None):
    """[(group, unit, bytes, matched_bytes, complete)] for every unit with game code.

    A function's bytes include its EH funclets' (funclet_parents), as in progress.py; a funclet
    whose parent is not a game function in a unit is left out with it."""
    with open(units_tsv, newline='') as f:
        rows = sorted(((int(r['first'], 16), int(r['last'], 16), r['unit'])
                       for r in csv.DictReader(f, delimiter='\t') if r.get('unit')))
    starts = [r[0] for r in rows]
    exact = _addresses(progress.get('exact')) | _addresses(progress.get('functional'))
    scores = {}
    for k, v in (matched.get('functions') or {}).items():
        a = int(k, 16)
        if v.get('exact'):
            exact.add(a)
        scores[a] = float(v.get('score') or 0.0)
    funclet_parents = funclet_parents or {}
    sizes, funclet_bytes = {}, {}
    with open(functions_csv, newline='') as f:
        for r in csv.DictReader(f):
            size = int(r['size'] or 0)
            if size <= 0:
                continue
            a = int(r['address'], 16)
            if r['kind'] == 'function' and r['is_library'] != '1':
                sizes[a] = size
            elif r['kind'] == 'eh-funclet' and a in funclet_parents:
                p = funclet_parents[a]
                funclet_bytes[p] = funclet_bytes.get(p, 0) + size
    totals = {}
    for a in sorted(sizes):
        size = sizes[a] + funclet_bytes.get(a, 0)
        i = bisect.bisect_right(starts, a) - 1
        if i < 0 or a > rows[i][1]:
            continue
        unit = rows[i][2]
        t = totals.setdefault(unit, [0, 0.0, True])
        t[0] += size
        if a in exact:
            t[1] += size
        else:
            t[1] += size * scores.get(a, 0.0) / 100.0
            t[2] = False
    out = []
    for unit, (size, done, complete) in totals.items():
        out.append((group_of(unit), unit, size, done, complete))
    return out


def group_of(unit):
    parts = unit.split('/')
    if parts[0] in ('Source', 'Meta') and len(parts) > 2:
        return '/'.join(parts[:2])
    return parts[0] if len(parts) > 1 else '(root)'


# --- layout ------------------------------------------------------------------------------------

def _worst(row, side):
    s = sum(row)
    if s <= 0 or side <= 0:
        return float('inf')
    return max(max(side * side * r / (s * s), (s * s) / (side * side * r)) for r in row)


def squarify(values, x, y, w, h):
    """Squarified treemap: rectangles (x, y, w, h) for values (already sorted largest first,
    all > 0), filling the box exactly. Returns them in the input order."""
    total = float(sum(values))
    if total <= 0 or w <= 0 or h <= 0:
        return [(x, y, 0.0, 0.0) for _ in values]
    scale = w * h / total
    areas = [v * scale for v in values]
    rects = []
    i = 0
    while i < len(areas):
        side = min(w, h)
        row = [areas[i]]
        j = i + 1
        while j < len(areas) and _worst(row + [areas[j]], side) <= _worst(row, side):
            row.append(areas[j])
            j += 1
        s = sum(row)
        # The last row takes all the space that is left, so rounding never leaves a gap.
        if w >= h:  # lay the row down the left edge
            col_w = s / h if j < len(areas) else w
            yy = y
            for k, a in enumerate(row):
                hh = a / col_w if k < len(row) - 1 else y + h - yy
                rects.append((x, yy, col_w, hh))
                yy += hh
            x += col_w
            w -= col_w
        else:       # along the top edge
            row_h = s / w if j < len(areas) else h
            xx = x
            for k, a in enumerate(row):
                ww = a / row_h if k < len(row) - 1 else x + w - xx
                rects.append((xx, y, ww, row_h))
                xx += ww
            y += row_h
            h -= row_h
        i = j
    return rects


def color(done_fraction, complete):
    if complete:
        c = COLOR_DONE
    else:
        f = max(0.0, min(1.0, done_fraction))
        c = tuple(round(a + (b - a) * f) for a, b in zip(COLOR_EMPTY, COLOR_PARTIAL))
    return '#%02x%02x%02x' % c


# --- output ------------------------------------------------------------------------------------

def label_svg(unit, done_fraction, complete, x, y, w, h):
    """A unit's name (the innermost class, for a nested one; the address, for `fn_<address>`) and
    the matched share of its bytes, on two lines inside its box: as large as fits, else cut short,
    else nothing."""
    name = unit.rsplit('/', 1)[-1].rsplit('.', 1)[0]
    name = name.rsplit('__', 1)[-1] or name
    if re.fullmatch(r'fn_[0-9A-Fa-f]{8}', name):
        name = name[3:].lstrip('0')
    for size in LABEL_SIZES:
        chars = int((w - 3) / (0.61 * size))
        if chars >= max(len(name), 4) and h >= 2.4 * size:
            break
    else:
        if chars < LABEL_MIN_CHARS or h < 2.4 * size:
            return ''
        name = name[:chars - 1] + '\u2026'
    # Rounded down, so that only a complete unit reads 100%.
    pct = 100 if complete else min(99, int(100 * done_fraction + 1e-9))
    left = f'{x + 1.5:.1f}'
    return (f'<text x="{left}" y="{y + size:.1f}" font-size="{size}" '
            f'fill="{"#0d1117" if complete else "#f0f6fc"}">{html.escape(name)}'
            f'<tspan x="{left}" dy="{1.15 * size:.1f}">{pct}%</tspan></text>')


def treemap_svg(units, width=WIDTH, height=HEIGHT):
    groups = {}
    for g, unit, size, done, complete in units:
        groups.setdefault(g, []).append((unit, size, done, complete))
    order = sorted(groups.items(), key=lambda kv: (-sum(u[1] for u in kv[1]), kv[0]))
    out = [f'<svg xmlns="http://www.w3.org/2000/svg" width="{width}" height="{height}" '
           f'viewBox="0 0 {width} {height}">',
           f'<rect width="{width}" height="{height}" fill="#1b1d1b"/>',
           '<g stroke="#1b1d1b" stroke-width="0.5">']
    boxes = squarify([sum(u[1] for u in us) for _, us in order], 0, 0, width, height)
    labels = []
    for (g, us), (gx, gy, gw, gh) in zip(order, boxes):
        gx, gy = gx + GROUP_GAP / 2, gy + GROUP_GAP / 2
        gw, gh = max(gw - GROUP_GAP, 0), max(gh - GROUP_GAP, 0)
        us = sorted(us, key=lambda u: (-u[1], u[0]))
        out.append(f'<g><title>{html.escape(g)}</title>')
        for (unit, size, done, complete), (x, y, w, h) in zip(
                us, squarify([u[1] for u in us], gx, gy, gw, gh)):
            pct = 100.0 * done / size
            out.append(f'<rect x="{x:.1f}" y="{y:.1f}" width="{w:.1f}" height="{h:.1f}" '
                       f'fill="{color(done / size, complete)}"><title>{html.escape(unit)}: '
                       f'{pct:.1f}% of {size:,} bytes</title></rect>')
            labels.append(label_svg(unit, done / size, complete, x, y, w, h))
        out.append('</g>')
    out.append('</g>')
    # A faint outline around each top-level directory, so its units read as one block.
    out.append('<g fill="none" stroke="#5a625a" stroke-width="1">')
    for (gx, gy, gw, gh) in boxes:
        out.append(f'<rect x="{gx + 0.5:.1f}" y="{gy + 0.5:.1f}" width="{max(gw - 1, 0):.1f}" '
                   f'height="{max(gh - 1, 0):.1f}"/>')
    out.append('</g>')
    out.append('<g font-family="ui-monospace,SFMono-Regular,Menlo,Consolas,monospace">')
    out.extend(filter(None, labels))
    out.append('</g>')
    out.append('</svg>')
    return '\n'.join(out) + '\n'


def _text_width(s):
    # Verdana 11px, roughly, per character.
    narrow, wide = '.,:;il ', '%mwMW'
    return sum(3.9 if c in narrow else 10.0 if c in wide else 7.0 for c in s)


def badge_svg(label, value):
    lw = round(_text_width(label) + 12)
    vw = round(_text_width(value) + 12)
    w = lw + vw
    text = html.escape(f'{label}: {value}')
    return (f'<svg xmlns="http://www.w3.org/2000/svg" width="{w}" height="20" role="img" '
            f'aria-label="{text}"><title>{text}</title>'
            f'<clipPath id="r"><rect width="{w}" height="20" rx="3" fill="#fff"/></clipPath>'
            f'<g clip-path="url(#r)"><rect width="{lw}" height="20" fill="{BADGE_LABEL}"/>'
            f'<rect x="{lw}" width="{vw}" height="20" fill="{BADGE_VALUE}"/></g>'
            f'<g fill="#fff" text-anchor="middle" font-family="Verdana,Geneva,DejaVu Sans,'
            f'sans-serif" font-size="11"><text x="{lw / 2:.1f}" y="14">{html.escape(label)}</text>'
            f'<text x="{lw + vw / 2:.1f}" y="14">{html.escape(value)}</text></g></svg>\n')


def bars_svg(progress):
    """Two bars for the game-only scope, functions and code bytes: the exact share in green, the
    partial share (written and scored, not exact) after it in yellow, the rest in grey."""
    g = progress['scopes']['game']
    exact, partial = g['status']['exact'], g['status'].get('partial', {})
    rows = [('Functions', f'{g["functions"]:,} total', 34, 'pct_functions'),
            ('Code', f'{g["bytes"] / 1e6:.2f} MB total', 108, 'pct_bytes')]
    said = '; '.join(f'{name}: {exact[key]:.2f}% byte-exact, {partial.get(key, 0.0):.2f}% partial'
                     for name, _, _, key in rows)
    out = [f'<svg xmlns="http://www.w3.org/2000/svg" width="{BARS_WIDTH}" height="{BARS_HEIGHT}" '
           f'viewBox="0 0 {BARS_WIDTH} {BARS_HEIGHT}" role="img" aria-label="{said}" '
           f'font-family="-apple-system,Segoe UI,Helvetica,Arial,sans-serif">',
           f'<title>{said}</title>',
           f'<rect width="{BARS_WIDTH}" height="{BARS_HEIGHT}" rx="12" fill="#0d1117"/>']
    for name, total, y, key in rows:
        done, part = exact[key], partial.get(key, 0.0)
        out.append(f'<text x="28" y="{y + 16}" font-size="20" font-weight="600" fill="#f0f6fc">'
                   f'{name}</text>')
        out.append(f'<text x="28" y="{y + 37}" font-size="13" fill="#8b949e">{total}</text>')
        out.append(f'<clipPath id="{key}"><rect x="{BAR_X}" y="{y}" width="{BAR_WIDTH}" '
                   f'height="{BAR_HEIGHT}" rx="6"/></clipPath><g clip-path="url(#{key})">')
        out.append(f'<rect x="{BAR_X}" y="{y}" width="{BAR_WIDTH}" height="{BAR_HEIGHT}" '
                   f'fill="{BAR_NONE}"/>')
        x = float(BAR_X)
        for pct, fill, what in ((done, BAR_EXACT, 'byte-exact'), (part, BAR_PARTIAL, 'partial')):
            if pct:
                w = BAR_WIDTH * pct / 100
                out.append(f'<rect x="{x:.1f}" y="{y}" width="{w:.1f}" height="{BAR_HEIGHT}" '
                           f'fill="{fill}"><title>{name}: {pct:.2f}% {what}</title></rect>')
                x += w
        out.append('</g>')
        out.append(f'<text x="798" y="{y + 16}" font-size="14" fill="#8b949e"><tspan font-size="20" '
                   f'font-weight="700" fill="#3fb950">{done:.2f}%</tspan> byte-exact</text>')
        if part:
            out.append(f'<text x="798" y="{y + 37}" font-size="13" fill="#e3b341">'
                       f'+{part:.2f}% partial</text>')
    for x, fill, what in ((28, BAR_EXACT, 'Byte-exact'), (150, BAR_PARTIAL, 'Partial'),
                          (248, BAR_NONE, 'Not written yet')):
        out.append(f'<rect x="{x}" y="196" width="14" height="14" rx="3" fill="{fill}"/>'
                   f'<text x="{x + 22}" y="208" font-size="14" fill="#c9d1d9">{what}</text>')
    out.append('<text x="972" y="208" font-size="12" text-anchor="end" fill="#8b949e">'
               'game code only, library code left out</text>')
    out.append('</svg>')
    return '\n'.join(out) + '\n'


def warnings(progress, matched, treemap_bytes):
    """Where the treemap and the badges may disagree: the matched set holds exact functions
    progress.json does not (run scripts/progress.py first), or the units cover less game code
    than progress.json counts (functions outside every unit)."""
    out = []
    reported = _addresses(progress.get('exact')) | _addresses(progress.get('functional'))
    newer = matched_exact(matched) - reported
    if newer:
        out.append(f'{len(newer)} exact function(s) in the matched set are not in progress.json, '
                   'so the treemap is ahead of the badges: run scripts/progress.py first')
    game = progress.get('scopes', {}).get('game', {}).get('bytes')
    if game and treemap_bytes != game:
        out.append(f'the treemap covers {treemap_bytes:,} bytes of the {game:,} bytes of game code '
                   f'in progress.json ({game - treemap_bytes:+,} outside every unit)')
    return out


def write(path, text):
    with open(path, 'w', newline='\n') as f:
        f.write(text)


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('--out', default=str(PROGRESS))
    ap.add_argument('--progress', default=str(PROGRESS / 'progress.json'))
    ap.add_argument('--functions', default=str(ROOT / 'ghidra' / 'exports' / 'functions.csv'))
    ap.add_argument('--units', default=str(ROOT / 'op' / 'UNITS.tsv'))
    ap.add_argument('--matched-set', default=str(ROOT / 'analysis' / 'results' / 'matched_set.json'))
    ap.add_argument('--funclets', default=str(PROGRESS / 'eh_funclet_parents.tsv'))
    ap.add_argument('--not-started', action='store_true',
                    help='write only the four badges, each reading "not started", for a module '
                         'whose decompilation has not begun (--out analysis/results/progress/eaw)')
    a = ap.parse_args(argv)
    if a.not_started:
        os.makedirs(a.out, exist_ok=True)
        for name, label in (('exact', 'Exact'), ('functions', 'Functions'),
                            ('partial', 'Partial'), ('named', 'Named')):
            write(os.path.join(a.out, f'badge-{name}.svg'),
                  badge_svg(label, 'not started'))
        print(f'not started -> {a.out}')
        return 0
    with open(a.progress) as f:
        progress = json.load(f)
    matched = {}
    if os.path.exists(a.matched_set):
        with open(a.matched_set) as f:
            matched = json.load(f)
    exact, partial, named, functions = badge_values(progress)
    os.makedirs(a.out, exist_ok=True)
    for name, label, v in (('exact', 'Exact', exact), ('functions', 'Functions', functions),
                           ('partial', 'Partial', partial), ('named', 'Named', named)):
        write(os.path.join(a.out, f'badge-{name}.svg'), badge_svg(label, f'{v:.2f}%'))
    write(os.path.join(a.out, 'bars.svg'), bars_svg(progress))
    units = read_units(a.functions, a.units, progress, matched, read_funclet_parents(a.funclets))
    write(os.path.join(a.out, 'treemap.svg'), treemap_svg(units))
    done = sum(1 for u in units if u[4])
    print(f'exact {exact:.2f}%  partial {partial:.2f}%  named {named:.2f}%  '
          f'functions {functions:.2f}%  '
          f'units {len(units)} ({done} complete) -> {a.out}')
    for w in warnings(progress, matched, sum(u[2] for u in units)):
        print('warning: ' + w, file=sys.stderr)
    return 0


if __name__ == '__main__':
    sys.exit(main())
