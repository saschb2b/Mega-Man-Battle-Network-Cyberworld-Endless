#!/usr/bin/env python3
"""Compare each generated layer with its area's source maps after build.py tiles.
Write a local report beside the atlas. See docs/devtools/map-use.md.
"""
import argparse
from collections import Counter, defaultdict
from html import escape
from pathlib import Path
import re
from statistics import median
import sys
from typing import NamedTuple

from PIL import Image

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from build import AREAS  # noqa: E402


def grid_floor(path, source):
    rows = [line for line in path.read_text().splitlines() if not line.startswith('(')]
    if not source:
        rows = [line.split()[1] for line in rows]
    # The source calls pads P/Q. A generated stripe is walkway floor,
    # uppercase marks a defect, and * is a marked empty cell.
    codes = {'a': 'a', 'b': 'b', 'P': 'p', 'Q': 'p'} if source else dict(a='a', b='b', p='p', s='b')
    return {(x, y): codes.get(c, '?') for y, row in enumerate(rows)
            for x, c in enumerate(row if source else row.lower()) if c not in '.*'}


def square_graph(path, source):
    floor = grid_floor(path, source)
    inside = [(i, j) for i in (-1, 0, 1) for j in (-1, 0, 1)]
    outside = [(i, j) for i in (-2, -1, 1, 2) for j in (-2, -1, 1, 2) if abs(i) + abs(j) == 3]
    squares = {(x, y) for x, y in floor
               if all((x+i, y+j) in floor for i, j in inside)
               and all((x+i, y+j) not in floor for i, j in outside)}
    graph = {point: set() for point in squares}
    for x, y in squares:
        for i, j in ((1, 0), (0, 1)):
            other = x + 4*i, y + 4*j
            if other in squares and (x + 2*i, y + 2*j) in floor:
                graph[x, y].add(other)
                graph[other].add((x, y))
    return floor, graph


def square_strings(graph):
    """Sizes of connected groups of linked squares, including turns and forks."""
    unseen = set(graph)
    sizes = []
    while unseen:
        pending = [unseen.pop()]
        size = 0
        while pending:
            size += 1
            new = graph[pending.pop()] & unseen
            unseen.difference_update(new)
            pending.extend(new)
        if size > 1:
            sizes.append(size)
    return sorted(sizes, reverse=True)


def hub_counts(path, source):
    """Whole squares, links, occupied sides and one-panel dead ends."""
    floor, squares = square_graph(path, source)
    return count_sides(floor, squares)


def count_sides(floor, squares):
    links = sum(map(len, squares.values())) // 2
    occupied = docks = 0
    for x, y in squares:
        for i, j in ((1, 0), (0, 1), (-1, 0), (0, -1)):
            if (x + 2*i, y + 2*j) in floor:
                occupied += 1
                # Both flanks are empty by the whole-square test.
                docks += (x + 3*i, y + 3*j) not in floor
    return len(squares), links, occupied, docks


def square_links(path, source):
    return hub_counts(path, source)[:2]


def street_spans(floor):
    """Horizontal pairs one panel apart, with alternating cross-links and openings."""
    pairs = {(x, y) for x, y in floor if (x, y + 2) in floor}

    def extends(x, y):
        return (x + 1, y) in pairs and (((x, y + 1) in floor) != ((x + 1, y + 1) in floor))

    spans = []
    for x, y in pairs:
        if (x - 1, y) in pairs and extends(x - 1, y):
            continue
        end = x
        while extends(end, y):
            end += 1
        if end - x + 1 >= 5:
            spans.append(end - x + 1)
    return sorted(spans, reverse=True)


def square_label(path, source):
    floor, graph = square_graph(path, source)
    squares, links, occupied, docks = count_sides(floor, graph)
    strings = ', '.join(map(str, square_strings(graph))) or 'none'
    spans = street_spans(floor)
    streets = ', '.join(map(str, spans)) or 'none'
    return (f'3×3 squares · {squares} · single-panel links · {links} · '
            f'string sizes · {strings} · occupied sides · {occupied} · of which one-panel docks · {docks} · parallel street spans · {streets}')


def neighbourhoods(path, source, outline=False):
    """3x3 material patterns or 5x5 floor outlines, including third surfaces."""
    floor = grid_floor(path, source)
    if outline:
        floor = dict.fromkeys(floor, '#')
    r = 2 if outline else 1
    width = 2 * r + 1
    result = Counter()
    for x, y in floor:
        pattern = ''.join(floor.get((i, j), '.') for j in range(y-r, y+r+1) for i in range(x-r, x+r+1))
        if '?' in pattern:
            continue
        # A horizontal reflection of the isometric world swaps the two grid axes.
        mirror = ''.join(pattern[i::width] for i in range(width))
        result[min(pattern, mirror)] += 1
    return result


def patches(path, ids, mirror=False):
    """Overlapping 2x2 groups of complete 8x8 tiles. Keep sky at the edge,
    omit all-sky groups. Intern pixels within one area, never save them."""
    with Image.open(path) as im:
        im = im.convert('RGB')
        if mirror:
            im = im.transpose(getattr(Image, 'Transpose', Image).FLIP_LEFT_RIGHT)
        w, h = im.size
        if w % 8 or h % 8:
            raise ValueError(f'{path} is off the tile grid')
        raw = im.tobytes()
    stride = 3 * w
    previous = []
    result = Counter()
    for y in range(0, h, 8):
        lines = [raw[i*stride:(i+1)*stride] for i in range(y, y+8)]
        row = []
        for x in range(0, stride, 24):
            tile = b''.join(line[x:x+24] for line in lines)
            row.append(ids.setdefault(tile, len(ids)))
        if previous:
            result.update(zip(previous, previous[1:], row, row[1:]))
        previous = row
    result.pop((0, 0, 0, 0), None)
    return result


def percent(items, seen):
    total = sum(items.values())
    return 100 * sum(n for k, n in items.items() if k in seen) / total if total else None


def share(items, seen):
    value = percent(items, seen)
    return '—' if value is None else f'{value:.1f}%'


def read_atlas(directory):
    sources = defaultdict(dict)
    layers = defaultdict(list)
    for line in (directory / 'lent.txt').read_text().splitlines():
        key, counts = line.split(': ', 1)
        kind, area, _, name = key.split()
        if not re.fullmatch(r'[0-9a-f]{2}:\d+', name):
            raise ValueError(f'invalid source map {key}')
        maps = sources[int(area)]
        if kind == 'planes':
            ground, bridge = counts.split(', ')
            stem = f'src_b{int(area):02d}_{name.replace(":", "_")}'
            view, = directory.glob(f'{stem}_z*.txt')
            maps[name] = f'{ground} tiles used. Both planes combined · {maps[name]}'
            maps[name + view.stem[len(stem):]] = f'{bridge} tiles used'
        else:
            maps[name] = counts
    for line in (directory / 'report.txt').read_text().splitlines():
        if not line.startswith('biome '):
            continue
        key, counts = line.split(': ', 1)
        _, area, _, layout, style, _, depth, _, seed = key.split()
        if 'coordinates ' not in counts:
            raise ValueError(f'incomplete layer {key}')
        name = f'b{int(area):02d}_l{int(layout)}_d{int(depth)}_s{int(seed)}'
        signature = re.search(r'signature ([^,]+)', counts)[1]
        layers[int(area)].append((name, f'{style[1:-1]} · {signature} · depth {depth} · seed {seed}', counts))
    if not layers or layers.keys() != sources.keys():
        raise ValueError('need matching report.txt and lent.txt from a complete tile test')
    return sources, layers


class Match(NamedTuple):
    tiles: str
    panels: str
    outline: str
    patterns: int
    exclusive: int


def controls(originals, generated, outlines):
    """Compare an original and the generated layers to the same other maps."""
    result = {}
    if len(originals) > 1:
        for key, base in originals.items():
            others = set().union(*(outlines[k] for k in originals if k != key))
            samples = [percent(layer, others) for layer in generated if layer]
            if base and samples:
                result[key] = percent(base, others), median(samples)
    return result


def compare(directory, area, sources, layers):
    # VOID_ARGB in src/dev/atlas.c, written as RGB.
    ids = {bytes((40, 40, 48)) * 64: 0}
    art, shapes, outlines = {}, {}, {}
    originals, generated = {}, []
    for name in sources:
        stem = f'b{area:02d}_{name.replace(":", "_")}'
        art[name], shapes[name], outlines[name] = set(), set(), set()
        # A map with separate plane counts gets a column for each surface.
        # The composite preview would credit the deck to the ground again.
        split = any(key.startswith(name + '_z') for key in sources)
        views = [directory / f'src_{stem}.txt']
        if not split:
            views.extend(directory.glob(f'src_{stem}_z*.txt'))
        for view in views:
            shapes[name].update(neighbourhoods(view, True))
            outline = neighbourhoods(view, True, outline=True)
            if view.stem == f'src_{stem}':
                originals[name] = outline
            outlines[name].update(outline)
            pictures = [directory / view.name.replace('src_', 'src1_').replace('.txt', '.bmp')]
            if not split:
                pictures.append(view.with_suffix('.png'))
            for picture in pictures:
                for flip in (False, True):
                    art[name].update(patches(picture, ids, flip))
        for road in directory.glob(f'roads_{stem}*.txt'):
            if road.stem == 'roads_' + stem or (not split and road.stem.startswith('roads_' + stem + '_z')):
                shapes[name].update(neighbourhoods(road, True))
                outlines[name].update(neighbourhoods(road, True, outline=True))
    owners = Counter(group for groups in art.values() for group in groups)
    art['Any'], shapes['Any'] = set(owners), set().union(*shapes.values())
    outlines['Any'] = set().union(*outlines.values())
    used = Counter()
    rows = []
    for name, title, counts in layers:
        groups = patches(directory / f'{name}.png', ids)
        grid = directory / f'cells_{name}.txt'
        floor = neighbourhoods(grid, False)
        outline = neighbourhoods(grid, False, outline=True)
        generated.append(outline)
        matches = {}
        for key in art:
            unique = sum(owners[group] == 1 for group in groups.keys() & art[key])
            matches[key] = Match(share(groups, art[key]), share(floor, shapes[key]),
                                 share(outline, outlines[key]), len(shapes[key] & floor.keys()), unique)
        used.update(floor)
        rows.append((name, title, counts, matches))
    return rows, shapes, used, controls(originals, generated, outlines)


def missing(key, patterns, used):
    gaps = sorted(patterns.difference(used))
    if not gaps:
        return f'<p>All {len(patterns)} reference patterns occur.</p>' if patterns else '<p>No eligible reference patterns.</p>'
    samples = ''.join(f'<code>{s[:3]}<br>{s[3:6]}<br>{s[6:]}</code>' for s in gaps)
    return (f'<details><summary>{len(gaps)} of {len(patterns)} patterns absent from the sample</summary>'
            f'<div class="patterns" aria-label="Missing patterns from {key}">{samples}</div></details>')


def scarce(original, sample):
    """Where the original spends more of its floor, including patterns seen only rarely."""
    base, total = sum(original.values()), sum(sample.values())
    if not base or not total:
        return ''
    gaps = []
    for pattern, count in original.items():
        seen = sample.get(pattern, 0)
        gap = count * total - seen * base
        if gap > 0:
            gaps.append((-gap, pattern, count, seen))
    if not gaps:
        return ''
    cells = []
    for _, s, count, seen in sorted(gaps)[:5]:
        cells.append(f'<code>{s[:3]}<br>{s[3:6]}<br>{s[6:]}<br>'
                     f'{count} ({100*count/base:.2f}%)<br>{seen} ({100*seen/total:.2f}%)</code>')
    return ('<details><summary>Patterns less common on generated layers</summary>'
            f'<p>Largest gaps in share of eligible panels. Original base grid ({base}) above '
            f'the pooled sample ({total}).</p><div class="patterns">' + ''.join(cells) + '</div></details>')


def comparison(area, maps, name, label, counts, matches, shapes):
    pictures = {k: f'src_b{area:02d}_{k.replace(":", "_")}.png' for k in maps}
    first = next(iter(pictures.values()))
    options = ''.join(f'<option value="{path}">{k}</option>' for k, path in pictures.items())
    values = []
    for key, match in matches.items():
        extra = f' · {match.exclusive} exclusive' if len(maps) > 1 else ''
        values.append(f'<td>{match.tiles} / {match.panels} / {match.outline}<br>'
                      f'{match.patterns}/{len(shapes[key])} patterns{extra}</td>')
    return f'''<tr><td><button type="button" aria-expanded="false"
onclick="toggleLayer(this)">{escape(label)}</button></td>{''.join(values)}</tr>
<tr hidden><td colspan="{len(matches)+1}"><section>
<figure><figcaption>Original <select aria-label="Original map" onchange="chooseMap(this)">
{options}</select></figcaption><a href="{first}">
<img loading="lazy" src="{first}" alt="Original map"></a></figure>
<figure><figcaption>Generated · <a href="seams_{name}.png">Show seams</a></figcaption>
<a href="{name}.png"><img loading="lazy" src="{name}.png" alt="Generated layer"></a></figure>
</section><p>{escape(counts)}</p></td></tr>'''


def report(directory):
    sources, layers = read_atlas(directory)
    out = ['''<!doctype html><meta charset="utf-8"><title>Layer comparisons</title>
<style>body{background:#171922;color:#e8eaf5;font:16px/1.5 system-ui;margin:2em}
a{color:#8edbff} summary{cursor:pointer} section{display:flex;flex-wrap:wrap;gap:1em}
figure{margin:0;flex:1 1 22em} img{width:100%;height:18em;object-fit:contain;background:#282830}
table{width:100%;text-align:left}th,td{padding:5px;border-bottom:1px solid #444}
details{margin:.8em 0} p{max-width:80ch}.patterns{display:flex;flex-wrap:wrap}
code{background:#282830;font-size:15px;padding:6px;line-height:1.15;margin:3px}
th,td{font-variant-numeric:tabular-nums}tr:nth-child(even){background:#20232e}
button,select{cursor:pointer;background:#282830;font:inherit;color:#8edbff;border:1px solid #57617a}
td:last-child{color:#8edbff}td:not(:first-child){white-space:nowrap}
table{display:block;overflow:auto}td section{width:min(82vw,80em)}</style>
<script>
function toggleLayer(button) {
    const row = button.closest('tr').nextElementSibling
    row.hidden = !row.hidden
    button.setAttribute('aria-expanded', String(!row.hidden))
}
function chooseMap(select) {
    const link = select.closest('figure').querySelector('a')
    link.href = link.querySelector('img').src = select.value
}
</script>
<h1>What each layer shares with the original maps</h1>
<p>Each row shows how much of a generated layer matches each map, in this order.
<b>Tiles</b> checks 2×2 tile groups, <b>panels</b> checks 3×3 material patterns and
<b>outline</b> checks 5×5 floor shapes regardless of material. The fraction shows how many distinct original
patterns appear on this layer. Shared art can match several maps. Any counts each match once.
Exclusive groups count distinct tile groups on this layer found in only one of the area’s originals.
Open a row to compare maps side by side. Click a map for full size.</p>
<p>The source counts below each original go the other way. They count its single tiles used
anywhere across the area’s sample. The unused tiles link shows them in red.</p>
<p>Missing patterns use a for platform, b for walkway, p for pad and . for open space.
All comparisons accept mirror images. Outlines and square counts include third surfaces.
A 3×3 square can have exits at the middle of its sides.
Occupied sides count floor at those exits, including one-panel dead ends (docks). A single-panel link joins two
such squares across one panel of floor. String sizes count the squares in each connected group of two
or more, including bends, forks and loops. A separate height column uses only that surface. Its unused tiles link shows the full map.
Parallel street spans count consecutive panels along two rows separated by one panel.
The gap must alternate crossings and openings over at least five panels.
Object markers can obscure tile matches. A local match says nothing about the length of a route.</p>''']
    for area, maps in sorted(sources.items()):
        title = AREAS[area] if area < len(AREAS) else str(area)
        out.append(f'<details><summary><b>{area} · {escape(title)}</b> · {len(layers[area])} layers · {len(maps)} originals</summary><section>')
        rows, shapes, used, checks = compare(directory, area, maps, layers[area])
        for key, counts in maps.items():
            stem = f'b{area:02d}_{key.replace(":", "_")}'
            control = ''
            if key in checks:
                original, generated = checks[key]
                control = (f'<p>Outline matches against the other originals only · '
                           f'this map {original:.1f}% · median generated layer {generated:.1f}%</p>')
            grid = directory / f'src_{stem}.txt'
            frequency = scarce(neighbourhoods(grid, True), used)
            base = stem.split('_z')[0]
            out.append(f'<figure><a href="src_{stem}.png"><img loading="lazy" src="src_{stem}.png" alt="Map {key}"></a>'
                       f'<figcaption>{key} · <a href="lent_{base}.bmp">Unused tiles</a> · {escape(counts)}</figcaption>'
                       f'<p>{square_label(grid, True)}</p>'
                       + control + frequency + missing(key, shapes[key], used) + '</figure>')
        out.append('</section><table><tr><th>Layer</th>' + ''.join(f'<th>{k}</th>' for k in [*maps, 'Any']) + '</tr>')
        for name, label, counts, matches in rows:
            squares = square_label(directory / f'cells_{name}.txt', False)
            out.append(comparison(area, maps, name, label, f'{squares} · {counts}', matches, shapes))
            print(area, name, *matches['Any'][:3])
        out.append('</table></details>')
    (directory / 'map-use.html').write_text('\n'.join(out), encoding='utf-8')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('directory', nargs='?', type=Path, default=ROOT / '.build' / 'atlas')
    report(parser.parse_args().directory)
