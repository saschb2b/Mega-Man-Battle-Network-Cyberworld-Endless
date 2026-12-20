"""Reconcile the world tables with NetAreaDef, netmap_learn and xbackdrop.

The DS adapter is sparse. Enumerate the original DS files independently, and
keep a prepared-view pointer distinct from a native file or a generated kit.
"""
from bisect import bisect_left
from collections import Counter, defaultdict
from pathlib import Path
import re
import struct
import subprocess
import tempfile

from rom_pair import build_probe

import bn5_ds

ROOT = Path(__file__).resolve().parents[1]
BUS = bn5_ds.BUS
NET = 0x80
GAMES = ('bn6', 'bn5', 'bn4')

# Use the actual registries (including their macros), map routine recognizer,
# decompressor and battle rolls. Discard the unrelated game entry points.
# The probe receives a verified view on stdin and returns only numbers.
PROBE = r'''
#include "rom.c"
#include "run.c"
#include "xbackdrop.c"
#include "bn6_map.h"
#include "bn4_tournament.h"
#include "academy.h"
#include "aster_land.h"
#include "lan_house.h"
#include "lanhp.h"
#include "rom_ds_spans.inc"

static uint8_t view[ROM_SIZE];

static uint32_t word(uint32_t p) {
    return xptr(p, 4) ? get32(view + (p - BUS)) : 0;
}

static size_t decoded(uint32_t p) {
    if (!xptr(p, 4)) return 0;
    size_t n = 0;
    free(lz77_decompress(view + (p - BUS), ROM_SIZE - (p - BUS), &n));
    return n;
}

/* A list ends at the next group. The last one ends where the descriptor
 * and coordinate streams stop pointing to matching compressed data.
 * Gregar has three map slots with a shared placeholder for both. */
static bool descriptor(unsigned g, unsigned n, uint32_t d, uint32_t c) {
    uint32_t ts = word(d), pal = word(d + 4), tm = word(d + 8), coord = word(c);
    if (!xptr(ts, 24) || !xptr(pal, 4) || !xptr(tm, 16) || !xptr(coord, 20)) return false;
    size_t bytes = decoded(tm + 12), walls = decoded(coord + 16), gfx = 0;
    if (tm != coord && (!bytes || !walls)) return false;
    for (unsigned k = 0; k < 2; k++) {
        uint32_t size = word(ts + 12*k) * 4;
        if (!size) continue;
        size_t have = decoded(ts + word(ts + 12*k + 4));
        if (!have) return false;
        gfx += size < have ? size : have;
    }
    const uint8_t *map = view + (tm - BUS);
    int bpp = g < RW_GROUPS || map[BN6_TILEMAP_COLOURS] == 1 ? 8 : 4;
    printf("map %u %u %u %u %u %u %d %d %d %zu %zu %zu\n", g, n, ts, pal, tm, coord,
           map[0], map[1], bpp, bytes, walls, gfx);
    return true;
}

/* The real-world lists precede EnterMapGroup. Accept only the loader
 * shape and the same BL target as the first Net group's script loader.
 * The paired dispatch literals are checked independently below. */
static uint32_t real_world_lists(uint32_t table, uint32_t anims, int i) {
    uint32_t rw = (word(BUS + table + i*4) & ~1u) - BUS;
    uint32_t net = (word(BUS + anims) & ~1u) - BUS;
    if (!code_is(view, rw, group_anims, 4) || !code_is(view, net, group_anims, 4)
        || rw > ROM_SIZE-12 || net > ROM_SIZE-12) return 0;
    uint32_t target = bl_dest(view, rw + 8);
    if (!target || target != bl_dest(view, net + 8)) return 0;
    return pc_load(view, rw + 4);
}

static void groups(uint32_t maps, uint32_t coords, int first, int count, int following,
                   uint32_t enters, uint32_t anims) {
    for (int i = 0; i < count; i++) {
        int g = first + i;
        uint32_t d = word(BUS + maps + i*4), c = word(BUS + coords + i*4);
        MapTables t = {0};
        if (d && !map_tables(view, enters, anims, g, &t)) t = (MapTables){0};
        if (!first && d) t.lists = real_world_lists(enters - count*4, anims, i);
        unsigned end = 256;
        if (d && c) {
            for (int j = i + 1; j < count + following; j++) {
                uint32_t next = word(BUS + maps + j*4);
                if (next > d && (next-d)/12 < end) end = (next-d)/12;
            }
            for (unsigned n = 0; n < end; n++) {
                if (descriptor(g, n, d + n*12, c + n*4)) continue;
                if (end == 256) { end = n; break; }
            }
        } else end = 0;
        printf("group %d %u %u %u %u %u %u\n", g, d, c, t.records, t.lists, t.scroll, end);
    }
}

/* Emit the global area index used by net_area_def, including held boards.
 * Group/number references from 'more' may cross into the next group. */
static void role(int area, const char *what, int g, int n) {
    if (g) printf("%s %d %d %d\n", what, area, g, n);
}

static void kit(int k, const NetAreaDef *a) {
    int g = a->xrom ? a->over[0] : a->group;
    int n = a->xrom ? a->over[1] : a->host ? a->host - 1 : a->number;
    printf("kit %d %d %d %d %d\n", k, a->held ? 1 : k == BIOME_SECRET ? 2 : 0, a->xrom ? a->like : k, g, n);
    role(k, "primary", a->group, a->number);
    role(k, "backdrop", a->xrom ? a->group : g, a->xrom ? a->number : n);
    if (!a->xrom) {
        role(k, "backdrop", a->alt_bg[0], a->alt_bg[1]);
        role(k, "layer_pad", LANHP_GROUP, LANHP_NUMBER);
    }
    role(k, "counter", a->counter[0], a->counter[1]);
    for (int i = 0; i < NET_MORE_MAPS && a->more[i][0]; i++) {
        role(k, "extra", a->more[i][0], a->more[i][1]);
        if (a->leads & (1 << i)) role(k, "alternate_lead", a->more[i][0], a->more[i][1]);
        if (a->shape_leads & (1 << i)) role(k, "shape_lead", a->more[i][0], a->more[i][1]);
    }
    for (int i = 0; i < 2; i++) {
        role(k, "arrows", a->arrow_maps[i][0], a->arrow_maps[i][1]);
        if (a->sides & 1) role(k, "sides", a->side_maps[i][0], a->side_maps[i][1]);
    }
    if (!a->xrom) {
        printf("roll %d %d %d\n", k, biome_backdrop(k, 0), biome_backdrop(k, 1));
        for (int i = 0; i < a->nmaps; i++) role(k, "encounter", a->battles, a->first + i);
    } else {
        if (!a->held) printf("roll %d %d\n", k, a->xbg);
        for (int i = 0; i < 3; i++) role(k, "encounter", a->xbattles[i][0], a->xbattles[i][1]);
    }
}

int main(int argc, char **argv) {
    if (argc != 2 || fread(view, 1, ROM_SIZE, stdin) != ROM_SIZE) return 1;
    int game = atoi(argv[1]);
    if (game == 4) printf("special %d %d %d %d\n", BN4_BG_DUO, BN4_BG_DEN, BN4_BG_EAGLE, BN4_BG_RED_SUN);
    if (game == 6) {
        printf("indoor %d %d %d\n", LAN_HOUSE_GROUP, LAN_HOUSE, LAN_ROOM);
        printf("indoor %d %d\n", ASTER_GROUP, ASTER_LAND);
        printf("indoor %d %d %d %d %d\n", ACADEMY_GROUP, ACADEMY_FOYER,
               ACADEMY_HALL_1F, ACADEMY_HALL_2F, ACADEMY_CLASS_6_1);
        printf("home %d %d\n", LANHP_GROUP, LANHP_NUMBER);
    }
    const RomLayout *l = &layouts[ROM_BN6_GREGAR_US];
    const XRomLayout *f = &xlayouts[XROM_BN5_DS_US];
    const XRomLayout *x = game == 6 ? NULL : game == 5 ? f :
        !memcmp(view + 0xAC, blue_moon.code, 4) ? &blue_moon : &xlayouts[XROM_BN4_RED_SUN_US];
    uint32_t en = x ? x->map_enters : l->map_enters, an = x ? x->map_anims : l->map_anims;
    int rw = x ? x->rw_groups : RW_GROUPS, net = x ? x->net_groups : (int)(an - en) / 4;
    if (game != 5) printf("dispatch %u %u\n", BUS + en - 4*rw, BUS + an);
    else for (size_t i = 0; i < sizeof ds_span / sizeof *ds_span; i++)
        printf("span %u %u %u\n", ds_span[i][0], ds_span[i][1], ds_span[i][2]);
    groups(x ? x->map_table_rw : MAP_TABLE_RW, x ? x->coord_table_rw : COORD_TABLE_RW, 0, rw, net, en, an);
    groups(x ? x->map_table : MAP_TABLE, x ? x->coord_table : COORD_TABLE, BN6_GROUP_INTERNET, net, 0, en, an);
    uint32_t b = x ? x->battle_bgs : l->battle_bgs, a = x ? x->battle_bg_anims : l->battle_bg_anims;
    printf("tables %u %u %u %u\n", b, a, x ? x->battle_bg_scroll : l->battle_bg_scroll,
           x && x->bg_words == 9 ? 9u : 7u);
    for (int i = 0; i < (x ? x->nareas : NET_AREAS); i++)
        kit(i + (x ? NET_AREAS : 0) + (game == 4 ? f->nareas : 0), x ? &x->areas[i] : &l->net_area[i]);
    return 0;
}
'''


def _build(program):
    # The five Gregar constants are private to the renderer. Avoid pulling in SDL.
    source = (ROOT / 'src/map/area_src.c').read_text()
    defines = re.findall(r'^#define (?:MAP_TABLE|COORD_TABLE|RW_GROUPS)\b.*|'
                         r'^#define (?:MAP_TABLE|COORD_TABLE)_RW\b.*', source, re.M)
    if len(defines) != 5:
        raise ValueError('world census: Gregar map or coordinate table definition moved')
    build_probe(program, '\n'.join(defines) + PROBE)


def _probe(program, game, rom):
    result = subprocess.run([program, game[-1]], input=rom, stdout=subprocess.PIPE, check=True)
    records = defaultdict(list)
    for line in result.stdout.decode('ascii').splitlines():
        field, *values = line.split()
        records[field].append(tuple(map(int, values)))
    return records


def _offset(rom, pointer):
    if not pointer:
        return None
    if not BUS <= pointer < BUS + len(rom):
        raise ValueError(f'world census: invalid pointer {pointer:#x}')
    return pointer - BUS


def _word(rom, offset):
    return struct.unpack_from('<I', rom, offset)[0]


def _script(rom, at):
    command = rom[at + 8]
    kind = {0: 'palette', 4: 'tiles_4bpp', 0x0C: 'palette_transform', 0x18: 'tiles_8bpp'}.get(command, 'other')
    row = dict(id=at, command=command, kind=kind)
    if kind == 'other':
        return row
    frame = at + 12
    while _word(rom, frame) > 2:
        if kind != 'palette_transform':
            _offset(rom, _word(rom, frame))
        frame += 8
    row.update(frames=(frame - at - 12) // 8, end=_word(rom, frame))
    return row


class Backgrounds:
    """Map and battle records share resources, including entire scripts."""
    def __init__(self, rom, words):
        self.rom = rom
        self.columns = (0, 3, 6) if words == 9 else (0, 2, 4)
        self.scripts = {}
        self.scroll = {}

    def sequence(self, animations):
        data = self.rom
        seq = _offset(data, _word(data, animations))
        if seq is None:
            return None
        scripts = []
        while _word(data, seq) != 0xFFFFFFFF:
            sid = _offset(data, _word(data, seq))
            if sid is None:
                raise ValueError(f'world census: null animation at {seq:#x}')
            if sid not in self.scripts:
                self.scripts[sid] = _script(data, sid)
            scripts.append(sid)
            seq += 4
        return scripts

    def read(self, record, animations, scroll):
        data = self.rom
        rec = _offset(data, _word(data, record))
        scripts = self.sequence(animations)
        if rec is None and scripts is None:
            return None
        row = dict(record=rec, scripts=scripts or [])
        if rec is not None:
            for field, i in zip(('tile_set', 'tile_map', 'palette'), self.columns):
                row[field] = _offset(data, _word(data, rec + 4*i))
        # A scroll ID is the offset of the first identical callback tuple.
        row['scroll_id'] = self.scroll.setdefault(data[scroll:scroll+16], scroll)
        return row


def _battle(rom, game, rows, graphics):
    b, a, scroll, _ = rows['tables'][0]
    kits = defaultdict(list)
    for k, *ids in rows['roll']:
        for bg in sorted(set(ids)):
            kits[bg].append(k)
    if game == 'bn5':
        # The DS loader materializes only the imports, not a dense table.
        slots = sorted(kits)
    else:
        count = (_offset(rom, _word(rom, b)) - b) // 4
        if _offset(rom, _word(rom, a)) != a + count*4 or b - 4 != scroll + count*16:
            raise ValueError('world census: battle table bounds disagree')
        slots = range(count)
    result = []
    for i in slots:
        bg = graphics.read(b + i*4, a + i*4, scroll + i*16)
        special = next((ids for ids in rows['special'] if i in ids), None)
        route = ('duo' if i == special[0] else 'tournament') if special else None
        result.append(dict(id=i, kits=kits[i], special=route, background=bg))
    if any((row['kits'] or row['special']) and not row['background'] for row in result) or set(kits) - set(slots):
        raise ValueError('world census: missing battle background used by a kit')
    return result


def _maps(rom, game, rows, graphics):
    maps, groups = {}, []
    if game != 'bn5' and rom.count(struct.pack('<II', *rows['dispatch'][0])) != 1:
        raise ValueError(f'world census: {game} real-world and Net animation dispatch pair missing')
    decoded = {(g, n): values for g, n, *values in rows['map']}
    aliases = {}
    for g, start, coords, bg, lists, scroll, count in rows['group']:
        groups.append(dict(id=g, net=g >= NET, slots=count, backdrop_tables=bool(bg), script_table=bool(lists)))
        for n in range(count):
            key = g * 256 + n
            aliases[start + 12*n] = key
            row = maps[key] = dict(id=key, group=g, number=n, roles={})
            if (g, n) in decoded:
                tiles, pal, tm, coord, w, h, bpp, size, walls, gfx = decoded[g, n]
                if tm == coord:
                    row.update(state='placeholder', tile_set=tiles-BUS, tile_map=tm-BUS,
                               palette=pal-BUS, coordinates=coord-BUS)
                elif w and h and size >= w*h*2 and walls and gfx:
                    row.update(state='decoded', tile_set=tiles-BUS, tile_map=tm-BUS, palette=pal-BUS,
                               coordinates=coord-BUS, width=w, height=h, bpp=bpp,
                               planes=size // (w*h*2), tile_bytes=gfx)
                else:
                    raise ValueError(f'world census: malformed {game} map {key:#x}')
            elif not any(struct.unpack_from('<III', rom, start-BUS+12*n)):
                row['state'] = 'outside_view' if game == 'bn5' else 'empty'
            else:
                raise ValueError(f'world census: {game} map {key:#x} failed to decode')
            if g < NET and game != 'bn5':
                if not lists:
                    raise ValueError(f'world census: {game} real-world group {g} loader mismatch')
                row['ambient_scripts'] = graphics.sequence(lists-BUS+4*n)
            if bg:
                info = graphics.read(bg-BUS+4*n, lists-BUS+4*n, scroll-BUS+16*n)
                if info:
                    row['background'] = info
        # Gregar includes a coordinate entry without a matching descriptor.
        next_coords = [c for _, _, c, *_ in rows['group'] if c > coords]
        if coords and next_coords and min(next_coords) - coords > 4*count:
            groups[-1]['additional_coordinates'] = [
                _offset(rom, _word(rom, off-BUS)) for off in range(coords+4*count, min(next_coords), 4)]
    return groups, maps, aliases


def _kits(rows, maps, aliases):
    starts = {g: d for g, d, *_ in rows['group']}
    kits = {k: dict(id=k, route=('ordinary', 'liberation', 'secret')[route], biome=like,
                    bn6_host=g*256+n, sources={}) for k, route, like, g, n in rows['kit']}
    # These are encounter keys, independent of whether the same number
    # supplies a drawable map (formations.c and xbattles.c).
    for k, g, n in rows['encounter']:
        kits[k].setdefault('encounter_keys', []).append(g*256+n)
    unresolved = []
    for role in ('primary', 'extra', 'alternate_lead', 'shape_lead', 'arrows', 'sides', 'counter', 'layer_pad', 'backdrop'):
        for k, g, n in rows[role]:
            # Same resolution as xbackdrop.c own_map, notably for BN5 0x90:n.
            key = aliases.get(starts[g] + 12*n)
            m = maps.get(key)
            readable = m and (m.get('background') if role == 'backdrop' else m['state'] == 'decoded')
            if not readable:
                unresolved.append(dict(kit=k, role=role, requested=g*256+n, id=key))
                continue
            kits[k]['sources'].setdefault(role, []).append(key)
            m['roles'].setdefault(role, []).append(k)
    return list(kits.values()), unresolved


def _gregar_home(rows, maps):
    # home_places.c installs the house, the shop and the four open academy rooms.
    def mark(key, role):
        if maps[key]['state'] != 'decoded':
            raise ValueError(f'world census: missing {role} source {key:#x}')
        maps[key].setdefault('other_uses', []).append(role)

    for g, *numbers in rows['indoor']:
        for n in numbers:
            mark(g*256+n, 'interior')
    # Only HOME_STYLE is chosen without the developer override in town.c.
    town = (ROOT / 'src/world/town.c').read_text()
    styles = town.split('static const Style styles[] = {')[1].split('};')[0]
    home = int(re.search(r'#define HOME_STYLE\s+(\d+)', town)[1])
    ids = re.findall(r'^\s*\{ (0x\w+), (0x\w+),', styles, re.M)
    if not ids:
        raise ValueError('world census: town style table moved')
    for i, (g, n) in enumerate(ids):
        mark(int(g, 0)*256 + int(n, 0), 'town' if i == home else 'developer_town_style')
    g, n = rows['home'][0]
    mark(g*256+n, 'home_and_den_pad')
    # hp_map.c swaps these backdrops. lanhp.c chooses one of two spare homes.
    mark(g*256+6, 'home_backdrop')
    mark(g*256+5, 'den_backdrop')
    for number in (1, 5):
        mark(g*256+number, 'den_host')
    for filename, call, role in (('hp_tiles', 'open_map', 'home_garden'),
                                 ('den_tiles', 'source', 'den_scenery')):
        code = (ROOT / f'src/map/{filename}.c').read_text()
        uses = re.findall(rf'\b{call}\(&?\w+, (0x\w+|\d+), (\d+),', code)
        if not uses:
            raise ValueError(f'world census: {filename} sources moved')
        for group, number in sorted(set(uses)):
            mark(int(group, 0)*256 + int(number), role)


# Named file families in the DS FAT. A file's four hexadecimal digits are a
# resource key, not proof of a separate playable map. Match full files only.
DS_ASSET = re.compile(r'data/(rom(?:_usa)?)/([abk])/(?:[bk]_)?(st|bg|bf)'
                      r'([0-9a-f]{4})([pc][0-9a-f])?\.(pib|srb|clb|scb|pix|clt)')
DS_STAGE = re.compile(r'data/rom_usa/a/st([0-9a-f]{4})_([abcdxz])_LZ.bin')
PARTS = dict(tile_set='pib', tile_map='srb', palette='clb', coordinates='scb')
FLOOR = {'primary', 'extra'}
LAYER_TILES = FLOOR | {'layer_pad'}
LEAD = {'primary', 'alternate_lead'}


def _ds_targets(rom, maps, battles, scripts):
    targets = defaultdict(dict)

    def visit(row, used):
        for field, part in PARTS.items():
            pos = row.get(field)
            if pos is not None:
                targets[part][pos] = used or targets[part].get(pos, False)
    for row in maps.values():
        visit(row, bool(FLOOR.intersection(row['roles'])))
        visit(row.get('background', {}), 'backdrop' in row['roles'])
    for row in battles:
        visit(row['background'], bool(row['kits']))
    for script in scripts:
        at = script['id']
        if script['kind'].startswith('tiles'):
            ptr = _offset(rom, _word(rom, at))
            targets['pix'][ptr] = script['layer'] or targets['pix'].get(ptr, False)
        elif script['kind'] == 'palette':
            for i in range(script['frames']):
                ptr = _offset(rom, _word(rom, at + 12 + 8*i))
                targets['clt'][ptr] = script['layer'] or targets['clt'].get(ptr, False)
    return targets


def _ds_references(targets, spans):
    # A palette frame can start inside a colour file, and the engine
    # changes some component headers. Capture direct source reads too.
    offsets = sorted(set().union(*targets.values()))
    reads = []
    for start, to, size in spans:
        for off in offsets[bisect_left(offsets, to):bisect_left(offsets, to+size)]:
            reads.append((start + off-to, off))
    return sorted(reads)


def _native(ds, rom, targets, spans):
    header = bn5_ds.constants('bn5_ds.h', 'BN5_DS_')
    start = _word(ds, header['FAT'])
    size = _word(ds, header['FAT_SIZE'])
    ids = {span: i for i, span in enumerate(struct.iter_unpack('<II', ds[start:start+size]))}
    reads = _ds_references(targets, spans)
    assets, stages = [], defaultdict(dict)
    for name, span in bn5_ds.catalog(ds, header).items():
        stage = DS_STAGE.fullmatch(name)
        if stage:
            stages[int(stage[1], 16)][stage[2]] = ids[span]
        match = DS_ASSET.fullmatch(name)
        if not match:
            continue
        region, bank, family, raw, variant, part = match.groups()
        key = int(raw, 16)
        lo, hi = span
        component = ds[lo:hi]
        same = [off for off in targets[part] if rom.startswith(component, off)]
        source = [off for _, off in reads[bisect_left(reads, (lo,)):bisect_left(reads, (hi,))]
                  if off in targets[part]]
        row = dict(id=ids[span], resource=key, bank=bank, us=region.endswith('usa'),
                   family=family, part=part, equal_offsets=sorted(same), source_offsets=source,
                   layer_reference=any(targets[part][off] for off in source),
                   layer_match=any(targets[part][off] for off in same))
        if variant:
            row['variant'] = int(variant[1], 16)
        assets.append(row)
    if not stages or not all({'d', 'x', 'z'} <= set(entries) for entries in stages.values()):
        raise ValueError('world census: DS stage banks disagree')
    return dict(stage_keys=[dict(id=k, files=v) for k, v in sorted(stages.items())],
                resources=sorted(assets, key=lambda a: a['id']),
                parts=dict(Counter(a['part'] for a in assets)),
                matched_parts=dict(Counter(a['part'] for a in assets if a['equal_offsets'])),
                referenced_parts=dict(Counter(a['part'] for a in assets if a['source_offsets'])),
                layer_parts=dict(Counter(a['part'] for a in assets if a['layer_reference'])),
                layer_matched_parts=dict(Counter(a['part'] for a in assets if a['layer_match'])))


def _summary(maps, kits, battle, scripts):
    decoded = [m for m in maps if m['state'] == 'decoded']
    net = [m for m in decoded if m['group'] >= NET]
    donor = [m for m in net if FLOOR.intersection(m['roles'])]
    leads = [m for m in donor if LEAD.intersection(m['roles'])]
    real = [m for m in decoded if m['group'] < NET]
    ordinary = [k for k in kits if k['route'] == 'ordinary']
    bg = [m for m in maps if m.get('background', {}).get('record') is not None]
    fights = [r for r in battle if r['background']]
    return dict(kits=len(kits), ordinary_kits=len(ordinary), liberation_kits=sum(k['route'] == 'liberation' for k in kits),
                secret_kits=sum(k['route'] == 'secret' for k in kits),
                decoded_maps=len(decoded), net_maps=len(net), real_world_maps=len(decoded)-len(net),
                known_real_world_uses=sum('other_uses' in m for m in real),
                in_play_real_world_uses=sum(bool(set(m.get('other_uses', ())) - {'developer_town_style'}) for m in real),
                floor_donors=len(donor), lead_maps=len(leads),
                tile_sets=len({m['tile_set'] for m in decoded}),
                net_tile_sets=len({m['tile_set'] for m in net}),
                layer_tile_sets=len({m['tile_set'] for m in net if LAYER_TILES.intersection(m['roles'])}),
                tile_maps=len({m['tile_map'] for m in decoded}),
                palettes=len({m['palette'] for m in decoded}),
                coordinate_sets=len({m['coordinates'] for m in decoded}),
                map_background_slots=len(bg),
                net_scripts=len({s for m in maps for s in m.get('background', {}).get('scripts', [])}),
                battle_scripts=len({s for r in fights for s in r['background']['scripts']}),
                map_backgrounds=len({m['background']['record'] for m in bg}),
                layer_map_backgrounds=len({m['background']['record'] for m in bg if 'backdrop' in m['roles']}),
                battle_backgrounds=len(fights),
                special_battle_backgrounds=sum(bool(r['special']) for r in fights),
                battle_records=len({r['background']['record'] for r in fights}),
                layer_battle_backgrounds=sum(bool(r['kits']) for r in fights),
                real_world_scripts=len({s for m in decoded for s in m.get('ambient_scripts') or []}),
                animation_scripts=len(scripts), layer_scripts=sum(r['layer'] for r in scripts),
                animation_kinds=dict(Counter(r['kind'] for r in scripts)))


def _game(program, game, roms):
    rom = roms[game]
    rows = _probe(program, game, rom)
    graphics = Backgrounds(rom, rows['tables'][0][-1])
    groups, maps, aliases = _maps(rom, game, rows, graphics)
    kits, unresolved = _kits(rows, maps, aliases)
    if game == 'bn6':
        _gregar_home(rows, maps)
    battle = _battle(rom, game, rows, graphics)
    donors = {m['tile_set'] for m in maps.values() if LAYER_TILES.intersection(m['roles'])}
    for m in maps.values():
        if m['state'] == 'decoded':
            m['layer_tile_set'] = m['tile_set'] in donors
    used = [m['background'] for m in maps.values() if 'backdrop' in m['roles']]
    used.extend(r['background'] for r in battle if r['kits'])
    active = {sid for b in used for sid in b['scripts']}
    scripts = [dict(script, layer=sid in active) for sid, script in sorted(graphics.scripts.items())]
    result = dict(groups=groups, kits=kits, unresolved_inputs=unresolved, battle_backgrounds=battle,
                  animation_scripts=scripts)
    if game == 'bn5':
        files = _native(roms['nds'], rom, _ds_targets(rom, maps, battle, scripts), rows['span'])
        result['native_files'] = files
        for stage in files['stage_keys']:
            key = stage['id']
            maps.setdefault(key, dict(id=key, group=key >> 8, number=key & 255,
                                      state='outside_view', roles={}))['native_stage'] = True
        for group in groups:
            group['native_stage_keys'] = sum(stage['id'] >> 8 == group['id'] for stage in files['stage_keys'])
    result['maps'] = [maps[k] for k in sorted(maps)]
    result['summary'] = _summary(result['maps'], kits, battle, scripts)
    return result


def census(roms):
    """Use only the verified images supplied by rom_census.load_roms."""
    with tempfile.TemporaryDirectory() as work:
        program = Path(work) / 'world'
        _build(program)
        result = {g: _game(program, g, roms) for g in GAMES}
    summaries = [result[g]['summary'] for g in GAMES]
    totals = {k: sum(row[k] for row in summaries) for k, v in summaries[0].items() if isinstance(v, int)}
    totals['animation_kinds'] = dict(sum((Counter(r['animation_kinds']) for r in summaries), Counter()))
    result['summary'] = totals
    result['coverage'] = {
        'ids': 'Map ID = group * 256 + number. Kit IDs match net_area_def. Apart from native DS file IDs, assets use '
               'ROM or prepared-view offsets. Equal offsets in one game identify shared resources.',
        'maps': 'Descriptor lists end at the next group. The final group ends at the first non-map. '
                'Decoded requires compressed tile graphics, tile map and coordinate data. '
                'Net groups start at 128. Empty and placeholder slots are separate.',
        'generation': 'Kit definitions describe eligibility. Actual selections depend on the seed and options. '
                      'Ordinary imports require the older-game option. Liberation kits supply mission boards. '
                      'Primary and extra maps feed floor learning. Only primary and alternate leads may '
                      'lead floor selection. Shape leads can guide geometry. Encounter keys select '
                      'battle tables independently of the graphics for a given map number.',
        'home': 'Known Gregar home, town, interior and Den uses are marked separately. Developer town '
                'styles need an override. An empty roles table makes no claim about other engine use.',
        'backgrounds': 'Net BGAnimData and GFXAnim through xbackdrop map routines, plus battle tables. '
                       'Map background counts use distinct records. Battle counts use populated IDs. '
                       'Shared scripts count once. GBA real-world scripts are included. Sprite animations are outside '
                       'these tables. Other commands are counted without interpreting their frames.',
        'ds': 'BN5 map and background decoding covers the prepared view. Battle IDs are the configured '
              'imports only. Native FAT IDs include numbered stage and background components and US '
              'stage banks. Matching D, X and Z keys do not prove a distinct playable layout. Resource '
              'keys can differ from map IDs. A match means whole-file equality at a referenced component, '
              'sheet or frame start. Source offsets trace those starts to files through the adapter spans, '
              'including individual palette frames. Other transformed or partial reads are outside that count.'
    }
    return result
