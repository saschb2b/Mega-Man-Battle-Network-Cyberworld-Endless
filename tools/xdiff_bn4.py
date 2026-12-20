"""xdiff_bn4.py: the differential's BN4 view, for tools/xdiff.py (docs/devtools/differential.md, BN4).

A spec whose "game" is "bn4" fights BN4 Red Sun's own battle on the guest core, traced as BN5's is but in BN6's units
(src/dev/xdiff_bn4_trace.h: each part read from BN4's layout and written at BN6's offsets, BN4's other bytes kept), and
compares it frame by frame by the battle's timer:

  "kind": "control"   BN4's battle fought twice, each in a process of its own (game=bn4:trace): the two traces must be
                      the same at every frame, every byte, the pipeline's own check (its keys, its timer, its seeding);
                      with "again" (items of the spec's the second run takes instead) they must part, the comparator's
                      own check, and the spec passes where they do
  "against": "bn6"    BN4's battle against BN6's with the foes by BN6's ids (game=bn4:bn6): a family BN4 and BN6 both
                      have, or a BN4 family moved into BN6's engine ("dev": ["bn4families"], its ids BN6's by its recipe),
                      "rng": "replay" giving BN6's draws BN4's (src/dev/xdiff_events.h, BN4's hooks on its own routines)

Objects are matched by role (xdiff_snap.assign_roles: an enemy by its id, an attack by its type, an effect by its type
and id), their bytes from their list node on, their AI's data and their collision data compared as BN6 lays them out,
a pointer by what it names (xdiff_snap.Frame.ptr; a moved family's sprite by its offset in it, bn4_sprites); the panels,
the RNG words, the songs begun and the run order each frame. Against BN6's, BN4's numbers are read as BN6's where a map
says so with its evidence (a moved family's enemy ids and object type, CurActions: bn4_families, bn4_as_bn6); its
sounds, effects and alliance words are its own still. The fields BN4 has none of are masked (BN4_LACKS, each with why),
and only where BN4's trace holds nothing there. Against BN6's, the family's own records (family_roles) fail the spec at
their first unexplained difference; one in the world's alone makes it INCONCLUSIVE from there, never PASS (the BN5
differential's stop rule), the family compared on. A control fails at its first difference of any kind."""
import copy
import json
import os
import re

from functools import lru_cache

import shards
from xdiff_bn4_effects import compare_hp
from xdiff_bn4_opening import CompanionClock, Opening
from xdiff_bn4_souls import Souls4
from xdiff_masks import CACHE, NO_PALETTE, NO_PLACE, places
from xdiff_snap import (BLINK, DRAW, KEPT, NODE, SPRITE, OBJ_ACTION, OBJ_EFFECT, OBJ_NAME_ID, OBJ_TYPE, PLAYER_PENDING, REPLAYED, RESERVE, ROOT, SIZE,
                        SOUND, SPAWN, SPRITE_SET, UNMAPPED, UNMATCHED, Diff, Frame, assign_roles, c_defines, is_ptr, read_trace, role_name,
                        sprite_numbers_of, T1_MOVED, T3_PAGE4,
                        u16, u32)

XV_FIRST_ID = 0x200   # (src/emu/xvirus_recipe.h: the moved families' enemy ids from here)
XN_BN4_FIRST_ID = 0x380   # (src/emu/xnavi_recipe.h: BN4's moved Navis' enemy ids from here, four a seat)
XN_BN4_ART = 0x08800000 + 0x750000   # (src/emu/free_space.h FREE_BN4_NAVI_ART: what the battle's BN4 Navi draws, xnavi_bn4_art.h)
# BN4's Souls' companion (BN4_SOUL_COMPANION's first-kind 0x57) as BN6's companion overlay (its type 0x56, its +4 the kind
# soul_room.h SOUL_OVERLAY_BN4): src/emu/soulcompanion.c
BN4_COMPANION_TYPE, BN6_OVERLAY_TYPE, OBJ_OVERLAY_KIND, SOUL_OVERLAY_BN4 = 0x57, 0x56, 0x04, 61
XN_BN4_SPRITE, XN_BN4_SPRITE_SIZE = 0x08800000 + 0x77C000, 0x10000   # (FREE_BN4_NAVI_SPRITE: the battle's Navi's battle sprite, xnavi_bn4_room.h)
RECIPES = ('xvirus_bn4.c', 'xnavi_bn4.c', 'xchips_bn4.c')   # (src/emu: BN4's families' recipes, its Navis', its chips' units)


def recipes_text():
    """BN4's recipes as the generators write them: the families' (tools/xrecipe_bn4.py) and the Navis'
    (tools/xnavirecipe_bn4.py), one text"""
    out = []
    for name in RECIPES:
        path = os.path.join(ROOT, 'src', 'emu', name)
        if os.path.exists(path):
            out.append(open(path).read())
    return '\n'.join(out)


def bn4_families():
    """BN4's families moved into BN6's engine, from their recipe (src/emu/xvirus_bn4.c, the generator's numbers): each its
    BN4 object type (.src_ai: its first-kind type, BN4 having no AI index) and its six BN4 enemy ids with BN6's for them
    (.names, .first_id: Billy's 13-18 BN6's 0x2C0-0x2C5)"""
    text = recipes_text()
    # (each family's struct, `static const XVirusFamily bn4_NAME = { ... };`, and the rows it names: its effects, `.effects =
    # NAME_effects` and `static const XvId NAME_effects[] = { { 0x15, 0x90 }, ... }`, BN4's id and BN6's; a family naming
    # none has none, so each family's are its own, never the next one's. A Navi's, `static const XNavi bn4_NAME = { .code =
    # { ... }, ... };`, its ids from XN_BN4_FIRST_ID, four)
    rows = {k: v for k, v in re.findall(r'static const Xv\w+ (\w+)\[\] = \{(.*?)\};', text, re.S)}
    out = []
    for body in re.findall(r'static const (?:XVirusFamily|XNavi) \w+ = \{(.*?)\n\};', text, re.S):
        navi = '.versions = ' in body
        base = XN_BN4_FIRST_ID if navi else XV_FIRST_ID
        src, first, names = (re.search(p, body, re.S) for p in (r'\.src_ai = (0x[0-9A-Fa-f]+)',
                                                                 r'\.first_id = (?:XV_FIRST_ID|XN_BN4_FIRST_ID) \+ (0x[0-9A-Fa-f]+)',
                                                                 r'\.names = \{ ([^}]*) \}'))
        eff = re.search(r'\.effects = (\w+)', body)
        effects = {int(a, 0): int(b, 0) for a, b in re.findall(r'\{ (0x[0-9A-Fa-f]+), (0x[0-9A-Fa-f]+) \}', rows.get(eff.group(1), ''))} \
            if eff else {}
        if src and first and names:
            ids = [int(x, 0) for x in names.group(1).split(',')]
            out.append(dict(type=int(src.group(1), 0), ids={v: base + int(first.group(1), 0) + k for k, v in enumerate(ids)},
                            effects=effects, navi=navi))
    return out


def summoned_foes(foes):
    """the BN4 enemy ids the spec's Navis summon (src/emu/xnavi_bn4.c: a Navi's `.summon = &NAME_summon`, its NAME_summon_ids
    rows of BN4's id and BN6's), each a family of her fight's as her own is: Roll's Mettaurs and Billys (docs/multirom/bn4-navis.md,
    Roll built)"""
    text = recipes_text()
    rows = {k: v for k, v in re.findall(r'static const XnSummonId (\w+)\[\] = \{(.*?)\};', text, re.S)}
    out = []
    for body in re.findall(r'static const XNavi \w+ = \{(.*?)\n\};', text, re.S):
        names, summon = re.search(r'\.names = \{ ([^}]*) \}', body), re.search(r'\.summon = &(\w+),', body)
        if not names or not summon or not {int(x, 0) for x in names.group(1).split(',')} & set(foes):
            continue
        ids = rows.get(f'{summon.group(1)}_ids', '')
        out += [int(a, 0) for a, b in re.findall(r'\{ (0x[0-9A-Fa-f]+), (0x[0-9A-Fa-f]+) \}', ids) if int(b, 0)]
    return out


def bn4_moved_types():
    """the object types the recipe moves into BN6's engine, run by the second-level dispatch (xvirus_recipe.h XvType: kind,
    the dispatch's number, XV_TYPE_MOVED, BN4's own number): {(kind, the dispatch's number): BN4's own}, the thunder's copy
    (BN6's third-kind 0x2A) among them. A dispatched object's type reads in the BN6 trace as the dispatch's side-table
    number (xdiff_snap.dispatched: Spikey's moved 0x30 runs at 0xE0); read back as BN4's own, so each meets BN4's"""
    text = recipes_text()
    return {(int(k), int(a, 0)): int(of, 0) for k, a, of in
            re.findall(r'\{ (\d), (0x[0-9A-Fa-f]+), XV_TYPE_MOVED, (0x[0-9A-Fa-f]+) \}', text)}


XV_ART = 0x08B80000   # (src/emu/xvirus_recipe.h: the families' art in BN6's free space, xdiff_snap.XV_CODE's end)
XV_LATE_ART = 0x08800000 + 0x4D0000   # (src/emu/free_space.h FREE_LATE_FAMILIES: the late families' art, xvirus_recipe.h XV_LATE_ART)
XC4_ART = 0x08800000 + 0x0EF000 + 0x30000   # (src/emu/xchips_bn4.h XC4_ART: BN4's chips' units' art, FREE_BN4_CHIPS + 0x30000)
# (src/emu/xchips_bn4_art.h: the art's room, its slots after their tags; row k of the units' sprites sits at a slot's start +
# 4 x k, wherever an object's load put it, so a frame's objects tell where each row is: room_rows)
XC4_ROOM_SLOT0, XC4_ROOM_END, XC4_SLOT = XC4_ART + 0x100, 0x08800000 + 0x0EF000 + 0x50000 - 0xA00, 0x800   # (to XC4_PAGE)
SPRITE_BLOCK, SPRITE_DATA = 0x02, 0x18   # (an object's +2's high four bits x 16 its sprite state; its sprite's data's pointer)


def bn4_sprites(rom4, foes=None):
    """the sprites BN4's moved families copied (src/emu/xvirus_bn4.c's XvSprite rows: BN4's list and number, BN6's copy's
    place and room): each (BN4's sprite's address, BN6's copy's, its room, its cache key, its room in BN4's RAM), BN4's from
    its sprite lists (src/core/rom.c's BN4 layout, sprite_lists) in its ROM; a pointer into either read by its offset in the
    sprite (its frames' data). A sprite BN4 keeps LZ77'd (its list word's bit 31: the recipe's `(LZ77 in BN4)`) is drawn
    from RAM, where BN4's battle preload put it (src/emu/bn4.h BN4_SPRITE_PRELOAD): its address None, found by its key
    (BN4_SPRITE_CACHED's, its list's offset << 8 | its number) in the frame's cache (bn4_cache), its room there the LZ77
    header's size less the size word the cache's pointer passes (the recipe's copy drops it too: tools/xrecipe.py sprite)"""
    lists, rows = sprite_rows(foes)
    if not lists or not rom4:
        return []
    import xrecipe as X   # (its sprite_len, xnavi.c's: as tools/xdiff_snap.py reads it)
    out = []
    for lst, idx, room_base, off, room in rows:
        word = u32(rom4, u32(rom4, lists - 0x08000000 + 4 * int(lst)) - 0x08000000 + 4 * int(idx, 16))
        base, key = word & 0x7FFFFFFF, (4 * int(lst)) << 8 | int(idx, 16)
        lz = bool(word & 0x80000000)
        # (a raw one's room in BN4's ROM its own bytes, not the copy's rounded room, which may reach into the next sprite: the
        # wind's gust's list 3 0x2E past SearchMan's marker's 0x2D)
        own = X.sprite_len(rom4[base - 0x08000000:base - 0x08000000 + 0x40000], 0x40000) if not lz else 0
        # (a chip unit's: a row of the art's room, ('room', its row), placed by the frame's objects: room_rows)
        b6 = ('room', int(off)) if room_base == 'XC4_ROOM_ROW' else \
            {'XN_BN4_ART': XN_BN4_ART, 'XN_BN4_SPRITE': XN_BN4_SPRITE, 'XV_LATE_ART': XV_LATE_ART, 'XC4_ART': XC4_ART}.get(room_base, XV_ART) + int(off, 16)
        out.append((None if lz else base, b6, int(room, 16), key, (u32(rom4, base - 0x08000000) >> 8) - 4 if lz else (own or int(room, 16))))
    return out


def sprite_rows(foes=None):
    """BN4's sprite lists (src/core/rom.c's BN4 layout, sprite_lists) and the recipe's XvSprite rows (src/emu/xvirus_bn4.c:
    BN4's list and number, BN6's copy's place and room, as text), in the recipe's order: bn4_sprites'. A Navi's battle sprite
    in the room the battles share (XN_BN4_SPRITE, src/emu/xnavi_bn4_room.h) is his only where his ids (his recipe's .names)
    are among the battle's `foes` (BN4's ids), the room holding his alone: every other Navi's there left out. So are his
    attacks' sprites in the art's room (XN_BN4_ART, src/emu/xnavi_bn4_art.h), each Navi's laid out over the others': the
    room holds the battle's Navi's alone, read for him"""
    text = recipes_text()
    rom_c = open(os.path.join(ROOT, 'src', 'core', 'rom.c')).read()
    m = re.search(r'\[XROM_BN4_RED_SUN_US\].*?\.sprite_lists = (0x[0-9A-Fa-f]+)', rom_c, re.S)
    row = re.compile(r'\{ (\d+), 0x([0-9A-Fa-f]+), \d+, 0x[0-9A-Fa-f]+, (?:(XV_ART|XV_LATE_ART|XN_BN4_ART|XC4_ART) \+ 0x([0-9A-Fa-f]+), 0x([0-9A-Fa-f]+)|'
                     r'(XN_BN4_SPRITE), XN_BN4_SPRITE_SIZE|(XC4_ROOM_ROW)\((\d+)\), 0x([0-9A-Fa-f]+)) \}')
    rows = []
    for arr in re.finditer(r'static const XvSprite (\w+)\[\] = \{(.*?)\n\};', text, re.S):
        names = re.search(r'\.names = \{ ([^}]*) \},[^;]*?\.sprites = ' + arr.group(1) + r',', text, re.S)
        ids = {int(x, 0) for x in names.group(1).split(',')} if names else set()
        for r in row.finditer(arr.group(2)):
            if (r.group(6) or r.group(3) == 'XN_BN4_ART') and foes is not None and not ids & set(foes):
                continue
            if r.group(7):   # (a chip unit's row of the art's room: its row's number in the offset's place)
                rows.append((r.group(1), r.group(2), 'XC4_ROOM_ROW', r.group(8), r.group(9)))
                continue
            rows.append(r.groups()[:5] if not r.group(6) else (r.group(1), r.group(2), 'XN_BN4_SPRITE', '0', f'{XN_BN4_SPRITE_SIZE:X}'))
    return (0x08000000 + int(m.group(1).rstrip('uU'), 0) if m else None), rows


CACHE_SLOTS, CACHE_KEYS, CACHE_SPRITES = 8, 0x04, 0x14   # (src/emu/bn4.h BN4_SPRITE_CACHE: its count, keys and sprites)


def bn4_cache(fr):
    """BN4's battle sprite cache at this frame, {its key: its sprite's address}, from the trace's block BN6 keeps apart
    (src/dev/xdiff.c apart4_out: BN4_SPRITE_CACHE's bytes first; a trace of before, zeros, holds none)"""
    if 'sprite_cache' not in fr:
        b = fr.get('apart', b'')
        fr['sprite_cache'] = {} if len(b) < CACHE_SPRITES + 4 * CACHE_SLOTS else \
            {u16(b, CACHE_KEYS + 2 * i): u32(b, CACHE_SPRITES + 4 * i) for i in range(min(b[0], CACHE_SLOTS))}
    return fr['sprite_cache']


def sprite_ptr(sprites, game, v, cache=None):
    """a pointer into a moved family's sprite (bn4_sprites) as ('sprite', which, its offset); None where it is none. BN4's
    LZ77'd sprite by the frame's cache (bn4_cache): where its key is not there, BN4 drew none of it. A room is the copy's,
    rounded up past the sprite's own end, so in BN4's ROM it may reach into the next sprite's (list 4's 0x0D, 0x520 bytes
    in a room of 0x800, runs into 0x0E, GutsMan's rocks'): the pointer is the sprite's whose start is nearest below it"""
    best = None
    first = {}   # (one BN4 sprite one name, whichever recipe's copy BN6 draws: Walla's and a chip unit's of the same effect's)
    for i, (b4, b6, room, key, room4) in enumerate(sprites):
        first.setdefault(key, i)
        if game == 4 and b4 is None:
            b4 = (cache or {}).get(key)
        if game == 4:
            room = room4   # (BN4's own sprite's bytes: bn4_sprites)
        if game == 6 and isinstance(b6, tuple):
            b6 = (cache or {}).get(b6)   # (a row of the chips' art's room: where this frame's objects hold it, room_rows)
        base = b4 if game == 4 else b6 if game == 6 else None
        if base is not None and base <= v < base + room and (best is None or v - base < best[2]):
            best = ('sprite', first[key], v - base)
    return best


def room_rows(f):
    """the rows of BN4's chips' art's room this frame's objects hold, {('room', row): its sprite's address}: each object's
    sprite's data pointer (its sprite state's +0x18, the sprite's address + 4) in the room names its row by its place in its
    slot (src/emu/xchips_bn4_art.h)"""
    if 'room_rows' not in f.fr:
        rows = {}
        for o in f.fr['objs']:
            st = NODE + ((o.rec[NODE + SPRITE_BLOCK] >> 4) << 4) + SPRITE_DATA
            at = u32(o.rec, st) - 4 if st + 4 <= len(o.rec) else 0
            if XC4_ROOM_SLOT0 <= at < XC4_ROOM_END:
                rows[('room', (at - XC4_ROOM_SLOT0) % XC4_SLOT // 4)] = at
        f.fr['room_rows'] = rows
    return f.fr['room_rows']


class Bn4Canon:
    """canon (xdiff_snap.Canon) with BN4's moved families' ids read as BN6's (bn4_families), where a BN4 trace is compared
    with BN6's; everything else canon's own"""

    def __init__(self, canon, fams, foes=()):
        self.canon, self.ids = canon, {k: v for f in fams for k, v in f['ids'].items()}
        # (the effects of the spec's own families alone, those its foes are versions of: another family's ids none of its)
        own = [f for f in fams if set(f['ids']) & set(foes)] or fams
        self.effects = {k: v for f in own for k, v in f['effects'].items()}
        self.moved_types = bn4_moved_types()
        # (the effects BN4's chips' units moved, src/emu/xchips_bn4.c's XvId rows: BN6's id of the copy -> BN4's own)
        chips = os.path.join(ROOT, 'src', 'emu', 'xchips_bn4.c')
        self.chip_effects = {int(b, 16): int(a, 16) for row in re.findall(r'XvId \w+_effects\[\] = \{(.*?)\};', open(chips).read() if os.path.exists(chips) else '', flags=re.S)
                             for a, b in re.findall(r'\{ 0x([0-9A-F]{2}), 0x([0-9A-F]{2}) \}', row)}
        self.moved1_sprites = sprite_numbers_of([os.path.join('src', 'emu', 'xnavi_bn4.c')])
        self.chip_sprites = sprite_numbers_of([os.path.join('src', 'emu', 'xchips_bn4.c')])   # (spawn_word_sprite_as_bn6)
        # (BN4's Navi chips' units, src/emu/xchips_bn4.c's XCHIP_NAVI rows: BN4's subfamily -> the unit's number in BN6's grown
        # Navi routines; each one's object's type in BN4, read from its routine: navi_object_types)
        self.navi_units = {int(a, 16): int(b, 16) for a, b in re.findall(r'\{ XCHIP_NAVI, 0x([0-9A-F]{2}), 0x([0-9A-F]{2}),', open(chips).read() if os.path.exists(chips) else '')}
        self.navi_types, self.navi_rule = None, bool(bn4_rule('navi_chips'))

    def nid(self, game, v):
        return self.ids.get(v, self.canon.nid(game, v)) if game == 4 else self.canon.nid(game, v)

    def fx(self, game, v):
        """an effect's id as BN6's: the spec's families' BN4 effects as their recipe moved them (xvirus_bn4.c's XvId rows:
        Billy's 0x15 and 0x16 BN6's 0x90 and 0x91, its move's flashes, from BN4's effects table 0x080E1698). Any BN4 effect
        of that number is read so; one the engine spawned would then meet BN6's own of its number and differ, never hide one"""
        if game == 4:
            return self.effects.get(v, v)
        # (BN6's: a chip unit's copy of a BN4 effect, at an id of the chips' own, read back as BN4's and then as BN4's is read:
        # one BN4 effect one number in the comparison, whichever track's copy draws it: Walla's 7 at 0x96, Repair's at 0xCE)
        back = self.chip_effects.get(v)
        return self.effects.get(back, back) if back is not None else self.canon.fx(game, v)

    def t3(self, game, v, moved=True):
        """a third-kind type as BN4 numbers it: BN6's dispatched one, its side-table number, read back as BN4's own where the
        recipe moved it (bn4_moved_types); BN4's as it is, and BN6's own (moved False: a dispatch number may be one of BN6's own
        types too, VideoMan's 0x03 BN6's collision region, thunderman_v1's regions at t278)"""
        return self.moved_types.get((3, v), v) if game == 6 and moved else self.canon.t3(game, v) if game != 6 else v

    def t3_native(self, game, v):
        """a third-kind type BN6's own code runs (no dispatch: xdiff_snap.Obj.moved False), its number BN6's whatever a moved
        type's side-table number is"""
        return self.canon.t3(game, v)

    def t4(self, game, o):
        """a fourth-kind type as BN4 numbers it: BN6's dispatched one, its side-table number, read back as BN4's own where a
        recipe moved it (bn4_moved_types' kind 4: SearchMan's scope 0x2E and his marker 0x3E, Roll's flash 0x17); BN4's as it is"""
        v = o.o8(OBJ_TYPE)
        if game == 4 and self.navi_units and self.navi_rule and v in navi_object_types(self):
            return NAVI_OBJECT6   # (a moved Navi chip's object, BN6's one Navi chip object's part: legit.json's bn4 navi_chips)
        return self.moved_types.get((4, v), v) if game == 6 and o.moved else v

    def t1_moved(self, game, o):
        """a first-kind object of a type the recipe moves (bn4_moved_types' kind 1: FireMan's companion 0x57), no enemy:
        its type, BN6's dispatched one's side-table number read back as BN4's; else None (an enemy, by its NameID)"""
        if game == 6:
            # (BN6's companion overlay of BN4's Souls' kind: BN4's companion 0x57 as BN6's own 0x56, src/emu/soulcompanion.c)
            if not o.moved and o.o8(OBJ_TYPE) == BN6_OVERLAY_TYPE and o.o8(OBJ_OVERLAY_KIND) == SOUL_OVERLAY_BN4:
                return BN4_COMPANION_TYPE
            return self.moved_types.get((1, o.o8(OBJ_TYPE))) if o.moved else None
        return o.o8(OBJ_TYPE) if o.o8(OBJ_TYPE) in {v for (k, _), v in self.moved_types.items() if k == 1} else None

    def __getattr__(self, name):
        return getattr(self.canon, name)


# BN4's numbers in an object's record read as BN6's, only against BN6's trace (a control's two BN4 traces as they are):
#   its type (+1): a moved family's object runs as BN6's virus type 0 (its recipe's .src_ai the BN4 type its code was; BN6's
#     viruses all type 0, their AI index in their AI data, bn6_families.h BN6_AI_INDEX)
#   its CurAction (+9): BN4's generic states 0-5 BN6's 0-5 (tools/bn4_twins.py GENERIC4, each BN6's of the same place), its
#     own from 6 BN6's from 8 (BN6's 6 and 7, frozen and bubbled, BN4 has none of): the recipe's state table (BN6's eight
#     generic states, then BN4's own 0x080B95A9, 0x080B979D, 0x080B97B1, 0x080B98A7) and its immediates (CurAction 6-9
#     written as 8-11, src/emu/xvirus_bn4.c billy_imms); MegaMan's ready state the same way, 6 against BN6's 8 (BN5's map
#     too, legit.json's action)
#   (not its damage word, +0x2C: its top bits are the hit's properties in both games, read by the collision setup's
#     0x08012860 / 0x08019F44, never an element: a difference there is the family's)
# - its saved state word's CurAction (+0x5D) by the same map: the status a hit gives (BN4 0x0800AE80, BN6's twin 0x0800E760:
#   ldr r0,[r5,#0x5c]; if 0, ldr r0,[r5,#8]; str r0,[r5,#0x5c]; then CurAction 4) keeps the object's +8 to +0xB at +0x5C to
#   +0x5F while it holds him, the action it gives back after (MegaMan's ready, 6 in BN4 and 8 in BN6)
OBJ_SAVED_ACTION = 0x5D


# MegaMan's CurAction while he uses a chip is the chip's family in both games (BN4's family is a state of his, BN4's
# player state table by its number; BN6's an attack family, its table by the number less 0x10), and the families are
# numbered otherwise: BN4's family read as BN6's of the chips both games name alike, measured over their records (+0xB)
# for every chip of one name in both (86 chips, each BN4 family one BN6 family but BN4's 0x0C, its support chips' 0x15
# and its Navi chips' 0x1B: the support chips', 32 of its 37). Cannon's: BN4 0x0B at t32, BN6 0x14 at t33 (bn4_chip_cannon)
# His plain buster's too, no chip's: BN4's plain shot's power attack (0, 0x0800CC2E) returns his state 8, BN6's (0x08011A26)
# its family 0x11, each its game's buster shot, ten frames in both (bn4_soul_guts_rapid's five plain shots, BN4 t34-t43
# against BN6 t35-t44 at the spec's lag); before it BN4's 8 read as one of his own states, BN6's 0xA
PLAYER_FAMILY = {0x08: 0x11, 0x09: 0x12, 0x0A: 0x13, 0x0B: 0x14, 0x0C: 0x15, 0x1D: 0x20, 0x1F: 0x17, 0x20: 0x1C, 0x23: 0x21, 0x28: 0x2F,
                 0x2B: 0x23, 0x32: 0x3F, 0x36: 0x53, 0x5A: 0x54}
MEGAMAN_ID = 0x1A0
# ... and a family of BN4's whose state is moved into BN6's engine as a unit of BN4's chips' code (tools/xchiprecipe_bn4.py's
# 'attack' units, legit.json's bn4 attack_families): BN4's family read as the unit's number in BN6's grown attack families,
# by the rows of src/emu/xchips_bn4.c (XCHIP_ATTACK, BN4's family, the number)
XCHIP_ATTACK_ROW = re.compile(r'\{ XCHIP_ATTACK, 0x([0-9A-Fa-f]{2}), 0x([0-9A-Fa-f]{2}), ')
MOVED_FAMILIES = {}


def moved_families():
    """{BN4's attack family: its number in BN6's grown attack families}, where legit.json's bn4 attack_families names the
    units' file; a family split into units by its subfamilies (tools/xchiprecipe_bn4.py ATTACK_SUBS: the bombs' 0x09, SeekBom's
    0xD2 and DarkBomb's 0xFC) read as the unit the spec's chips' registry rows name (their `sub`, the unit's number)"""
    rule = bn4_rule('attack_families')
    if rule and not MOVED_FAMILIES:
        for a, b in XCHIP_ATTACK_ROW.findall(open(os.path.join(ROOT, rule['units'])).read()):
            MOVED_FAMILIES.setdefault(int(a, 16), []).append(int(b, 16))
    out = {}
    for fam, numbers in MOVED_FAMILIES.items():
        # DrkCanon alone moved. Cannon and its upgrades still run BN6's family 0x14.
        if fam == 0x0B and not chip_units().intersection(numbers):
            continue
        mine = [n for n in numbers if n in chip_units()] if len(numbers) > 1 else numbers
        out[fam] = (mine or numbers)[0]
    return out


CHIP_UNITS = {}   # (BN4's chip id: its registry row's unit number, a moved row's `sub`)
XREG4_MOVED_BN4 = re.compile(r'\{\s*(\d+),\s*\d+,\s*XREG_MOVED,\s*\d+,\s*0x([0-9A-Fa-f]{2}),')


def chip_units():
    """the units the spec's chips (SPEC_CHIPS, BN4's ids) run as, by their registry rows (src/core/xchips_registry_bn4.c)"""
    if not CHIP_UNITS:
        text = open(os.path.join(ROOT, 'src', 'core', 'xchips_registry_bn4.c')).read()
        CHIP_UNITS.update({int(a): int(b, 16) for a, b in XREG4_MOVED_BN4.findall(text)})
    return {CHIP_UNITS[c] for c in SPEC_CHIPS if c in CHIP_UNITS}


def bn4_as_bn6(rec, fams, navi_family=None):
    """an object's record (a T1's, from its node) with BN4's numbers as BN6's: its type, its CurAction and the one its
    saved state word keeps; MegaMan's action a chip's family where it is one both games pair (PLAYER_FAMILY), BN4's support
    state BN6's Navi family where the chip he uses is a Navi chip's row (`navi_family`: legit.json's bn4 navi_chips)"""
    types = {f['type'] for f in fams}
    if rec[NODE + OBJ_TYPE] in types:
        rec[NODE + OBJ_TYPE] = 0
    megaman = rec[NODE + OBJ_NAME_ID] | rec[NODE + OBJ_NAME_ID + 1] << 8 == MEGAMAN_ID
    moved = moved_families()
    for at in (OBJ_ACTION, OBJ_SAVED_ACTION):
        if megaman and rec[NODE + at] in moved:
            rec[NODE + at] = moved[rec[NODE + at]]
        elif megaman and rec[NODE + at] in PLAYER_FAMILY:
            rec[NODE + at] = PLAYER_FAMILY[rec[NODE + at]]
            if navi_family and rec[NODE + at] == PLAYER_FAMILY[SUPPORT_STATE4]:
                rec[NODE + at] = navi_family
        elif rec[NODE + at] >= 6:
            rec[NODE + at] += 2
    return rec


# MegaMan's chip in the run's numbers (legit.json's bn4 chip_id): BN4's chip id where his AI data keeps one, and his attack's
# subfamily where it is the chip's record's. Not a mask: each read as BN6's engine has it, by the registry's row
CHIP_RECORDS, CHIP_RECORD_SIZE, CHIP_SUBFAMILY, BN6_CHIPS = {4: 0x197EC, 6: 0x21DA8}, 0x2C, 0x0C, 411
XREG4_ROW = re.compile(r'\{\s*(\d+),\s*(\d+),\s*XREG_\w+,')
XREG4_TWIN = re.compile(r'\{\s*\d+,\s*(\d+),\s*XREG_RECORD,\s*(\d+),\s*0x([0-9A-Fa-f]{2}),')
XREG4_MOVED = re.compile(r'\{\s*\d+,\s*(\d+),\s*XREG_(?:MOVED|PA|OP),\s*\d+,\s*0x([0-9A-Fa-f]{2}),')   # (a Program Advance's row too, once it names its unit)
XREG4_MOVED_TWIN = re.compile(r'\{\s*\d+,\s*(\d+),\s*XREG_(?:MOVED|PA),\s*([1-9]\d*),')
SUPPORT_STATE4, CHIP_FAMILY = 0x0C, 0x0B   # (BN4's support state, its Navi chips' too: bn4_chips.h; a record's family, +0xB)
MOVED_FAMILY = {}   # (the run's id of a moved row that names a twin for its family, a Navi chip's: the twin, chip_ids)

TWINS = {}   # (the run's id of a registry row on BN6's code: its twin and subfamily, chip_ids)
ROW_PARAMS = {}   # (BN4's id of a row on BN6's code whose first parameter the row gives: xreg4_params, chip_ids)
XREG4_PARAMS = re.compile(r'xreg4_params\[\]\[2\] = \{(.*?)\};', re.S)
CHIP_PARAM0 = 0x10   # (a record's first parameter: bn6_chips.h BN6_CHIP_PARAMS, BN4's the same place)
OBJ_ELEMENT4, OBJ_ELEMENT6 = 0x17, 0x0E   # (a fourth-kind object's element: bn4.h BN4_T1_ELEMENT, BN6's BN6_T1_ELEMENT)
XC4_FIRST_SUPPORT = 0x80   # (src/emu/xchips_bn4.h: a moved BN4 unit's number in BN6's grown support routines, less BN4's subfamily)
XC4_FIRST_ATTACK = 0xD0    # (... and XC4_FIRST_ATTACK: a moved row's `sub` from here its family's number in BN6's grown attack families)


def chip_ids(spec):
    """{BN4's chip id: the run's}: the registry's rows (legit.json's bn4 chip_id, registry), then each pair the spec's folders
    name in the same place (folder4[i], folder6[i]), a chip both games name being BN6's own"""
    rule = bn4_rules().get('chip_id')
    if not rule:
        return {}
    rows = open(os.path.join(ROOT, rule['registry'])).read()
    ids = {int(x): int(to) for x, to in XREG4_ROW.findall(rows)}
    # (a row on BN6's code, XREG_RECORD: the BN6 chip whose family and subfamily its record takes, or the row's own subfamily)
    TWINS.clear()
    TWINS.update({int(to): (int(twin), None if sub.upper() == 'FF' else int(sub, 16)) for to, twin, sub in XREG4_TWIN.findall(rows)})
    # (a row whose code is moved, XREG_MOVED: no twin, its subfamily its unit's number in BN6's grown support routines)
    # (... or, from XC4_FIRST_ATTACK, its family's number in BN6's grown attack families: its subfamily BN4's own, attack_families)
    # (a Program Advance whose code is moved, XREG_PA with its unit's number, tools/xreg_bn4.py PAS: read as a moved chip's; one
    # that names none, 0xFF, is unformed and no row here)
    TWINS.update({int(to): (None, int(sub, 16) if int(sub, 16) < XC4_FIRST_ATTACK else None) for to, sub in XREG4_MOVED.findall(rows)
                  if sub.upper() != 'FF'})
    # (... and one that names a twin for its family alone: a Navi chip's row, BN6's Navi family: legit.json's bn4 navi_chips)
    MOVED_FAMILY.clear()
    MOVED_FAMILY.update({int(to): int(twin) for to, twin in XREG4_MOVED_TWIN.findall(rows)})
    # (... and a row on BN6's code whose first parameter is the row's own, where BN6's routine reads it otherwise than BN4's)
    ROW_PARAMS.clear()
    m = XREG4_PARAMS.search(rows)
    ROW_PARAMS.update({int(x): int(v) for x, v in re.findall(r'\{\s*(\d+),\s*(\d+)\s*\}', m.group(1))} if m else {})
    for e4, e6 in zip(spec.get('folder4', []), spec.get('folder6', [])):
        ids[int(e4, 16) & 0x1FF] = int(e6.split(':')[0], 16) if ':' in e6 else int(e6, 16) & 0x1FF
    # (... and the chips a Soul shoots by name, no folder's, its "chips": BN4's id and the run's, WindSoul's WindRack)
    for pair in spec.get('chips', []):
        e4, e6 = pair.split(':')
        ids[int(e4, 16)] = int(e6, 16)
    return ids


NAVI_OBJECT6 = 0x10   # (BN6's Navi chip object, the fourth kind's: bn6_chips.h BN6_T4_CHIP_NAVI)
OBJ_NAVI_SUB6 = 0x19  # (... its subfamily's copy, BN6_CHIP_NAVI_SUB)
OBJ_SPAWN_R2, BN4_CHIP_KIND4, ELEMENT_FLAGS6 = 0x38, 0x07, 0x080129E0   # (the spawn's r2; bn4.h BN4_CHIP_KIND; the literal naming BN6's flags by icon element)


def navi_object_types(canon):
    """{BN4's fourth-kind type: its units by subfamily} of the objects BN4's moved Navi chips' routines spawn (each routine of
    BN4's support table the common spawner, support_spawners: the type its movs names), read from BN4's ROM once"""
    if canon.navi_types is None:
        table = SUPPORT_TABLES[4][0]
        w32 = lambda a: int.from_bytes(canon.roms[4][a - 0x08000000:a - 0x08000000 + 4], 'little')
        canon.navi_types = {}
        for sub, number in canon.navi_units.items():
            a = (w32(table + 4 * sub) & ~1) - 0x08000000
            kind = canon.roms[4][a + 4]   # (push {lr}; push {r0,r1,r2,r5}; movs r0, #kind)
            if sub in support_spawners_all(canon.roms, 4, kind):
                canon.navi_types.setdefault(kind, {})[sub] = number
    return canon.navi_types


def support_spawners_all(roms, game, kind):
    """the support subfamilies whose routine is the spawner of the type `kind`, whether or not its code loads its +0x3C"""
    import xrecipe_thumb as T
    rom = T.Rom(roms[game], f'bn{game}')
    table, count, spawn, _ = SUPPORT_TABLES[game]
    w32 = lambda a: int.from_bytes(roms[game][a - 0x08000000:a - 0x08000000 + 4], 'little')
    out = set()
    for sub in range(count):
        a = w32(table + 4 * sub) & ~1
        ins = [i for _, i in sorted(T.walk(rom, a, 0x40).insns.items())]
        if [i.text for i in ins[:3]] == ['push {lr}', 'push {r0, r1, r2, r5}', f'movs r0, #{kind:#x}'] and [i.target for i in ins if i.form == 'bl'][:1] == [spawn]:
            out.add(sub)
    return out


def navi_object_as_bn6(rec, canon):
    """a BN4 Navi chip's object's record (its type one of navi_object_types) as BN6's Navi chip object holds it: its type,
    its element at BN6's place, the spawn's r3 the unit's number where BN4's is its routine's own address (bx r3), and that
    number's copy at BN6's +0x19 (legit.json's bn4 navi_chips)"""
    # Type 0x42 and its spawner are shared by six chips' Navis. Select the unit by the chip's own
    # subfamily before checking r3. Choosing the last registered unit loses the other five.
    units = navi_object_types(canon).get(rec[NODE + OBJ_TYPE])
    if not units:
        return
    chip4 = rec[NODE + OBJ_SPAWN_CHIP] | rec[NODE + OBJ_SPAWN_CHIP + 1] << 8
    if chip4 >= 0x200:
        return
    sub = canon.roms[4][CHIP_RECORDS[4] + chip4 * CHIP_RECORD_SIZE + CHIP_SUBFAMILY]
    number = units.get(sub)
    if number is None:
        return
    rec[NODE + OBJ_TYPE] = NAVI_OBJECT6
    if rec[NODE + OBJ_ELEMENT6] == 0:
        rec[NODE + OBJ_ELEMENT6], rec[NODE + OBJ_ELEMENT4] = rec[NODE + OBJ_ELEMENT4], 0
    # (its element as the run hands it, the spawn's r2 and BN6's object's +0x0E: BN4's use copies the record's element alone
    # into AttackVars +2 (0x0800D50C), BN6's ORs in a flag by its icon element (0x0801271E-0x08012728, its table 0x080129E4:
    # Sword 0x80, Cursor 0x40, Wind 0x20, Break 0x10), its record's icon element BN4's kind's (src/core/xchips_record.c
    # xrec_from_bn4); MetalMan's, a Break chip, 0x10 in BN6. No code of his chip's reads it: his spawner drops r2)
    if canon.roms.get(6):
        kind = canon.roms[4][CHIP_RECORDS[4] + chip4 * CHIP_RECORD_SIZE + BN4_CHIP_KIND4]
        icon = 10 if kind == 8 else (0, 1, 2, 3, 10, 4, 5, 10, 6, 7, 8, 9, 10, 11)[kind] if kind < 14 else 10
        table = int.from_bytes(canon.roms[6][ELEMENT_FLAGS6 - 0x08000000:ELEMENT_FLAGS6 - 0x08000000 + 4], 'little')
        flag = canon.roms[6][table - 0x08000000 + icon] if icon < 16 else 0
        for at in (OBJ_ELEMENT6, OBJ_SPAWN_R2):
            if flag and rec[NODE + at] == canon.roms[4][CHIP_RECORDS[4] + chip4 * CHIP_RECORD_SIZE + 4]:
                rec[NODE + at] |= flag
    r3 = int.from_bytes(rec[NODE + OBJ_SPAWN_R3:NODE + OBJ_SPAWN_R3 + 4], 'little')
    table = SUPPORT_TABLES[4][0]
    w32 = lambda a: int.from_bytes(canon.roms[4][a - 0x08000000:a - 0x08000000 + 4], 'little')
    if w32(table + 4 * sub) == r3:
        rec[NODE + OBJ_SPAWN_R3:NODE + OBJ_SPAWN_R3 + 4] = number.to_bytes(4, 'little')
        if rec[NODE + OBJ_NAVI_SUB6] == 0:
            rec[NODE + OBJ_NAVI_SUB6] = number
    if chip4 in canon.chips and canon.chips[chip4] in MOVED_FAMILY:
        rec[NODE + OBJ_SPAWN_CHIP:NODE + OBJ_SPAWN_CHIP + 2] = canon.chips[chip4].to_bytes(2, 'little')


def navi_family(o, canon):
    """BN6's family of the chip MegaMan's attack uses where its row is a Navi chip's (a moved row that names a twin for its
    family: legit.json's bn4 navi_chips), else None: his AI data's chip (chip_id's place), the twin's record's family"""
    rule = getattr(canon, 'chip_rule', None)
    ai = getattr(o, 'ai', None)
    if not rule or ai is None or not MOVED_FAMILY or not canon.chip_rule.get('navi_chips'):
        return None
    for at in rule['places']:
        twin = MOVED_FAMILY.get(canon.chips.get(ai[at] | ai[at + 1] << 8))
        if twin:
            return canon.roms[6][CHIP_RECORDS[6] + twin * CHIP_RECORD_SIZE + CHIP_FAMILY]
    return None


def megaman_chip_as_bn6(ai, canon):
    """MegaMan's AI data of BN4's with the chip his attack uses as the run's id (the places of legit.json's bn4 chip_id) and,
    where his attack's subfamily is the chip's record's in BN4, as the record's BN6's engine runs the chip by: the chip's own
    where it is one of BN6's, a registry row's twin's where the row is on BN6's code (XREG_RECORD)"""
    rule = getattr(canon, 'chip_rule', None)
    if not rule or ai is None:
        return ai
    ai, ids, roms = bytearray(ai), canon.chips, canon.roms
    lock = bn4_rule('megaman_lockout')
    if lock:   # (his lock-out after a chip, the attack's end's store: BN4's place read at BN6's, legit.json's bn4 megaman_lockout)
        b4, b6 = int(lock['bn4'], 0), int(lock['bn6'], 0)
        if not ai[b6] and not ai[b4 + 1]:
            ai[b6], ai[b4] = ai[b4], 0
    for at in rule['places']:
        chip = ai[at] | ai[at + 1] << 8
        if chip not in ids:
            continue
        to = ids[chip]
        own = roms[4][CHIP_RECORDS[4] + chip * CHIP_RECORD_SIZE + CHIP_SUBFAMILY]
        twin, sub = TWINS.get(to, (to if to < BN6_CHIPS else None, None))
        if sub is None and twin is not None:
            sub = roms[6][CHIP_RECORDS[6] + twin * CHIP_RECORD_SIZE + CHIP_SUBFAMILY]
        for sat in rule['subfamily'] if sub is not None else ():
            if ai[sat] == own:
                ai[sat] = sub
        # (a chip both games name, BN6's own in a run: what the use copies of its record, where BN4's is its record's, as BN6's)
        r4, r6 = CHIP_RECORDS[4] + chip * CHIP_RECORD_SIZE, CHIP_RECORDS[6] + to * CHIP_RECORD_SIZE
        for aat, rat, n in rule.get('record', ()) if to < BN6_CHIPS else ():
            if ai[aat:aat + n] == roms[4][r4 + rat:r4 + rat + n]:
                ai[aat:aat + n] = roms[6][r6 + rat:r6 + rat + n]
        # (a row on BN6's code whose first parameter the registry gives, xreg4_params: BlakBarr's barrier's kind, BN4's 3
        # through its own table and BN6's 6 read as it is. Only that byte, only where BN4's copy is its record's own)
        for aat, rat, n in rule.get('record', ()) if chip in ROW_PARAMS and to >= BN6_CHIPS else ():
            if rat == CHIP_PARAM0 and ai[aat] == roms[4][r4 + rat]:
                ai[aat] = ROW_PARAMS[chip]
        ai[at:at + 2] = to.to_bytes(2, 'little')
    return ai


# A support chip's object read in BN6's terms (legit.json's bn4 support_objects): what its spawn copies of the caller's
# registers, each checked in both ROMs before it is read so (support_spawners), never assumed
SUPPORT_TABLES = {4: (0x080220E0, 0x4E, 0x08003344, 0x08003F78), 6: (0x0802CCB4, 0x27, 0x080033AC, 0x080042C8)}
SUPPORT_SPAWNERS = {}
OBJ_SPAWN_R4, OBJ_SPAWN_R6, OBJ_SPAWN_CHIP, OBJ_SPAWN_R3 = 0x04, 0x2C, 0x30, 0x3C


def support_spawners(roms, game, kind):
    """{subfamily: its routine} of `game`'s support subfamilies whose routine is the spawner of the fourth kind's type
    `kind` (push {lr}; push {r0,r1,r2,r5}; movs r0,#kind; bl the spawn; ...; str r6,[r0,#0x2c]; str r7,[r0,#0x30]) where no
    routine of the type, down its jump tables, loads the object's +0x3C; {} where one does (tools/xrecipe_thumb.py walks)"""
    if (game, kind) in SUPPORT_SPAWNERS:
        return SUPPORT_SPAWNERS[game, kind]
    import xrecipe_thumb as T
    rom = T.Rom(roms[game], f'bn{game}')
    table, count, spawn, types = SUPPORT_TABLES[game]
    w32 = lambda a: int.from_bytes(roms[game][a - 0x08000000:a - 0x08000000 + 4], 'little')
    out = {}
    for sub in range(count):
        a = w32(table + 4 * sub) & ~1
        text = [i.text for _, i in sorted(T.walk(rom, a, 0x40).insns.items())][:16]
        calls = [i.target for _, i in sorted(T.walk(rom, a, 0x40).insns.items()) if i.form == 'bl']
        if text[:3] == ['push {lr}', 'push {r0, r1, r2, r5}', f'movs r0, #{kind:#x}'] and calls[:1] == [spawn] and \
                'str r6, [r0, #0x2c]' in text and 'str r7, [r0, #0x30]' in text:
            out[sub] = a
    seen, todo = set(), [w32(types + 4 * kind)] if out else []
    while todo:   # (the type's routines: its own, then each its literals' tables name)
        a = todo.pop() & ~1
        if a in seen or len(seen) > 48:
            continue
        seen.add(a)
        wk = T.walk(rom, a)
        if any(i.text.startswith('ldr') and '#0x3c]' in i.text for i in wk.insns.values()):
            out = {}
            break
        for lit in wk.lits.values():
            for k in range(12 if rom.has(lit, 4) and not lit & 1 else 0):
                v = w32(lit + 4 * k)
                if not (v & 1 and 0x08000000 < v < 0x08200000):
                    break
                todo.append(v)
    SUPPORT_SPAWNERS[game, kind] = out
    return out


def support_object_as_bn6(rec, canon):
    """a BN4 fourth-kind object's record with its spawn's copies as BN6's engine would hold them, where its type is a support
    chip's object in both games (support_spawners) and its +0x3C is BN4's spawner's own address: the chip (+0x30) as the
    run's id, +0x3C as BN6's spawner's address (the run's chip's subfamily's), and for a chip both games name the record's
    copies (+4 the parameters, +0x2C the power and the record's +0x0A above it) as BN6's record's"""
    roms, kind = canon.roms, rec[NODE + OBJ_TYPE]
    s4, s6 = support_spawners(roms, 4, kind), support_spawners(roms, 6, kind)
    r3 = int.from_bytes(rec[NODE + OBJ_SPAWN_R3:NODE + OBJ_SPAWN_R3 + 4], 'little')
    chip = rec[NODE + OBJ_SPAWN_CHIP] | rec[NODE + OBJ_SPAWN_CHIP + 1] << 8
    if s4 and r3 - 1 in s4.values() and TWINS.get(canon.chips.get(chip), (0, None)) == (None, XC4_FIRST_SUPPORT + next(k for k, v in s4.items() if v == r3 - 1)):
        # (a chip whose code is BN4's moved, XREG_MOVED: BN4's spawner of the shape, BN6's its copy, no spawner of BN6's ROM;
        # its chip as the run's id, the rest of its record as it is)
        rec[NODE + OBJ_SPAWN_CHIP:NODE + OBJ_SPAWN_CHIP + 2] = canon.chips[chip].to_bytes(2, 'little')
        canon.spawner_read.add(r3)   # (+0x3C the same routine in both, BN6's its copy, read back as BN4's address: a number)
        # (its element, the spawner's store of r3: BN4's +0x17, the recipe's immediate BN6's +0x0E, where BN4's +0x0E holds 0)
        if rec[NODE + OBJ_ELEMENT6] == 0:
            rec[NODE + OBJ_ELEMENT6], rec[NODE + OBJ_ELEMENT4] = rec[NODE + OBJ_ELEMENT4], 0
        return
    if not s4 or not s6 or r3 - 1 not in s4.values() or chip not in canon.chips:
        return
    to = canon.chips[chip]
    twin, sub = TWINS.get(to, (to if to < BN6_CHIPS else None, None))
    if sub is None and twin is not None:
        sub = roms[6][CHIP_RECORDS[6] + twin * CHIP_RECORD_SIZE + CHIP_SUBFAMILY]
    if sub not in s6:
        return
    rec[NODE + OBJ_SPAWN_R3:NODE + OBJ_SPAWN_R3 + 4] = (s6[sub] | 1).to_bytes(4, 'little')
    canon.spawner_read.add(s6[sub] | 1)   # (BN6's address in BN4's record: a number, whatever BN4's ROM holds there)
    rec[NODE + OBJ_SPAWN_CHIP:NODE + OBJ_SPAWN_CHIP + 2] = to.to_bytes(2, 'little')
    r4, r6 = CHIP_RECORDS[4] + chip * CHIP_RECORD_SIZE, CHIP_RECORDS[6] + to * CHIP_RECORD_SIZE
    for at, rat, n in ((OBJ_SPAWN_R4, 0x10, 4), (OBJ_SPAWN_R6, 0x1A, 2), (OBJ_SPAWN_R6 + 2, 0x0A, 1)) if to < BN6_CHIPS else ():
        if rec[NODE + at:NODE + at + n] == roms[4][r4 + rat:r4 + rat + n]:
            rec[NODE + at:NODE + at + n] = roms[6][r6 + rat:r6 + rat + n]
    # (a row on BN6's code whose first parameter the registry gives, xreg4_params: the spawn's copy of it, +4's first byte,
    # only where BN4's is its record's own)
    if chip in ROW_PARAMS and to >= BN6_CHIPS and rec[NODE + OBJ_SPAWN_R4] == roms[4][r4 + CHIP_PARAM0]:
        rec[NODE + OBJ_SPAWN_R4] = ROW_PARAMS[chip]


ELEMENT_OBJECTS = {}


def object_element_as_bn6(rec):
    """a BN4 fourth-kind object's element read at BN6's place (+0x17 as +0x0E), for the types legit.json's bn4 object_element
    names, each a chip unit's object whose own spawner stores it and whose recipe gives the store BN6's offset; where BN4's
    +0x0E holds 0 (the trace lays a first- and a third-kind object's out so itself, src/dev/xdiff_bn4_trace.c obj_segs; a
    support chip's object's is support_object_as_bn6's)"""
    if not ELEMENT_OBJECTS:
        ELEMENT_OBJECTS.update({int(k, 0): v for k, v in bn4_rule('object_element').get('T4', {}).items()} or {-1: None})
    if rec[NODE + OBJ_TYPE] in ELEMENT_OBJECTS and rec[NODE + OBJ_ELEMENT6] == 0:
        rec[NODE + OBJ_ELEMENT6], rec[NODE + OBJ_ELEMENT4] = rec[NODE + OBJ_ELEMENT4], 0


OBJ_DAMAGE, OBJ_DAMAGE_KIND, COLL_DAMAGE_KIND, CHIP_POWER, CHIP_DAMAGE_KIND = 0x2C, 0x2E, 0x07, 0x1A, 0x0A
ACTOR_OWN4, ACTOR_OWN6 = 6, 8   # (an actor's own states: BN4's from 6, BN6's from 8, tools/bn4_twins.py GENERIC4)


SPAWN_SPRITE_OBJECTS = {}   # (legit.json's bn4 spawn_word_sprites: its types, filled at the first read)


def navi_list2(rom4, foes):
    """the battle's BN4 Navis' battle sprites, {BN4's list 2 number (his record's +4): BN6's (XNAVI_SPRITE_BN4 + his seat,
    src/emu/xnavi_sprites.h)}, for an object of his his spawn's word draws him by (spawn_word_sprite_as_bn6)"""
    out = {}
    for i in foes if rom4 else ():
        if 128 <= i < 256:
            rec = rom4[0x11888 + 12 * i:0x11888 + 12 * i + 12]   # (BN4_ENEMY_STATS, 12 bytes a record: +3 its kind, +4 its number)
            if rec[3] == 8:
                out[rec[4]] = 0x40 + (i - 128) // 4
    return out


def spawn_word_sprite_as_bn6(rec, canon):
    """a BN4 fourth-kind object's sprite named by its spawn's word (+4 the list's offset, +5 the number) read as the copy's
    number, for the types legit.json's bn4 spawn_word_sprites names, by the chips' units' XvSprite rows"""
    if not SPAWN_SPRITE_OBJECTS:
        SPAWN_SPRITE_OBJECTS.update({int(k, 0): v for k, v in bn4_rule('spawn_word_sprites').get('T4', {}).items()} or {-1: None})
    if rec[NODE + OBJ_TYPE] not in SPAWN_SPRITE_OBJECTS or rec[NODE + 4] & 3:
        return
    copies = canon.chip_sprites.get((rec[NODE + 4] // 4, rec[NODE + 5]))
    if copies:
        rec[NODE + 5] = copies[0][1]
    elif rec[NODE + 4] == 4 * 2 and rec[NODE + 5] in getattr(canon, 'navi_list2', {}):
        # (the battle's Navi's own battle sprite, list 2: VideoMan's afterimage, BN6's at his seat's number)
        rec[NODE + 5] = canon.navi_list2[rec[NODE + 5]]


NAVI_SPAWN_SPRITE_OBJECTS = {}   # (legit.json's bn4 spawn_word_sprites' navi_T4: its types, filled at the first read)


def navi_spawn_word_sprite_as_bn6(rec, canon):
    """a BN4 Navi's moved fourth-kind object's sprite named by its spawn's word (+4 the list's offset, +5 the number: KendoMan's
    afterimage, his own battle sprite) read as the copy's number, by the Navis' XvSprite rows (src/emu/xnavi_bn4.c), for the
    types legit.json's bn4 spawn_word_sprites' navi_T4 names alone"""
    if not NAVI_SPAWN_SPRITE_OBJECTS:
        NAVI_SPAWN_SPRITE_OBJECTS.update({int(k, 0): v for k, v in bn4_rule('spawn_word_sprites').get('navi_T4', {}).items()} or {-1: None})
    if rec[NODE + OBJ_TYPE] not in NAVI_SPAWN_SPRITE_OBJECTS or rec[NODE + 4] != 4 * 2:   # (list 2, his battle sprite's)
        return
    copies = canon.moved1_sprites.get((rec[NODE + 4] // 4, rec[NODE + 5]))
    if copies:
        rec[NODE + 5] = copies[0][1]


@lru_cache(maxsize=1)
def bn4_rules():
    """Deserialize the read-only rules once, even when comparing every sound on every frame."""
    return shards.load('legit').get('bn4', {})


def bn4_rule(name):
    return bn4_rules().get(name) or {}


WAIT_UNIT = re.compile(r'\{ XCHIP_MISC, 0x[0-9A-Fa-f]{2}, 0x([0-9A-Fa-f]{2}), .*, 0, 0, 0x[0-9A-Fa-f]{2} \},')


def megaman_wait_as_bn6(ai, rec):
    """MegaMan's AI data of BN4's with his misc state's phase as BN6's while a waiting unit's wrapper counts (legit.json's bn4
    megaman_misc_wait): BN4's own state alone (its CurAction), the phase BN4's run's own mark, and his attack's subfamily a
    unit's that waits (src/emu/xchips_bn4.c's rows with a wait, as megaman_chip_as_bn6 left it); every other byte as it is"""
    rule = bn4_rule('megaman_misc_wait')
    if not rule or ai is None or rec is None:
        return ai
    at, sub = int(rule['phase'], 0), int(rule['subfamily'], 0)
    waits = {int(n, 16) for n in WAIT_UNIT.findall(open(os.path.join(ROOT, 'src', 'emu', 'xchips_bn4.c')).read())}
    if rec[NODE + OBJ_ACTION] == int(rule['action4'], 0) and ai[at] == int(rule['bn4'], 0) and not ai[at + 1] and ai[sub] in waits:
        ai = bytearray(ai)
        ai[at:at + 2] = int(rule['bn6'], 0).to_bytes(2, 'little')
    return ai


ACTOR_OBJECTS = {}
ACTOR_KEPT = 0x5C   # (an actor's +8 word kept as it was pushed: attack_object_as_bn6)


def attack_object_as_bn6(rec, canon):
    """a BN4 third-kind object's record in BN6's terms where a chip's attack made it: its damage word's byte above the power
    (+0x2E), the chip's record's +0x0A as the support run handed it on, read as BN6's record's for a chip both games name
    (legit.json's bn4 chip_id, record); and, for a type both engines run by the actors' state runner (legit.json's bn4
    actor_objects), its CurAction's own states as BN6 numbers them"""
    roms = canon.roms
    for chip, to in canon.chips.items():
        if to >= BN6_CHIPS:
            continue
        r4, r6 = CHIP_RECORDS[4] + chip * CHIP_RECORD_SIZE, CHIP_RECORDS[6] + to * CHIP_RECORD_SIZE
        if rec[NODE + OBJ_DAMAGE:NODE + OBJ_DAMAGE + 2] == roms[4][r4 + CHIP_POWER:r4 + CHIP_POWER + 2] and \
                rec[NODE + OBJ_DAMAGE_KIND] == roms[4][r4 + CHIP_DAMAGE_KIND] and roms[4][r4 + CHIP_DAMAGE_KIND] != roms[6][r6 + CHIP_DAMAGE_KIND]:
            rec[NODE + OBJ_DAMAGE_KIND] = roms[6][r6 + CHIP_DAMAGE_KIND]
            break
    if not ACTOR_OBJECTS:
        ACTOR_OBJECTS.update({int(k, 0): v for k, v in bn4_rule('actor_objects').get('T3', {}).items()} or {-1: None})
    if rec[NODE + OBJ_TYPE] in ACTOR_OBJECTS and rec[NODE + OBJ_ACTION] >= ACTOR_OWN4:
        rec[NODE + OBJ_ACTION] += ACTOR_OWN6 - ACTOR_OWN4
    # (and the state it was in as it was pushed, kept by the runner as its +8 word at its +0x5C: BN4 0x0801400E-0x08014016,
    # BN6 0x0801B476-0x0801B47E; its CurAction byte +0x5D read in BN6's numbers alike)
    if rec[NODE + OBJ_TYPE] in ACTOR_OBJECTS and rec[NODE + ACTOR_KEPT + 1] >= ACTOR_OWN4:
        rec[NODE + ACTOR_KEPT + 1] += ACTOR_OWN6 - ACTOR_OWN4


# A collision data's alliance words (+0x30 and +0x34 in BN6's layout, BN4's +0x58 and +0x5C), each read by the same
# routine from its game's table by alliance and region (BN4 0x08012EF6 from 0x08012660, its 122 words; BN6 0x0801A0BA
# from BN6_COLL_MASKS, 0x08019C7C, 178): BN4's word read as BN6's entry at its place in BN4's table, where every place of
# it gives the same (BN6's first 122 are BN4's, 98 of them with bit 0x80: read from both ROMs, bn4_alliance)
BN4_MASKS, BN4_MASK_WORDS, BN6_MASKS = 0x08012660, 122, 0x08019C7C
COLL_MASKS = (0x30, 0x34)
# (and the words a hit ORs another's alliance word into, BN6's +0x6C and +0x70, BN4's +0x50 and +0x54: the hit pass, BN4
# 0x08012D3C / 0x08012BE2, BN6 0x081D7BD2 / 0x081D783A; read as BN6's entry where the word is one of BN4's table's, which
# a hit by one alone makes; an OR of several stays as it is and differs where their bit 0x80 does)
HIT_WORDS = (0x6C, 0x70)


def bn4_alliance(rom4, rom6):
    """BN4's alliance words as BN6's: {BN4's word: BN6's}, where its every place in BN4's table gives one BN6 entry"""
    if not rom4 or not rom6:
        return {}
    seen = {}
    for i in range(BN4_MASK_WORDS):
        a, b = u32(rom4, BN4_MASKS - 0x08000000 + 4 * i), u32(rom6, BN6_MASKS - 0x08000000 + 4 * i)
        seen.setdefault(a, set()).add(b)
    return {a: next(iter(bs)) for a, bs in seen.items() if len(bs) == 1}


# A collision data's direction of its last move (BN6's +0xC, BN4's +0xA: the collision panels' update, BN4 0x08012D9A /
# BN6 0x0801A04C, writes what BN4 0x0800AF90 / BN6 0x0800E994 make of the old panel and the new): BN4's by the screen,
# 0 none, 1 up, 2 down, 3 left, 4 right; BN6's the same up and down, but left and right by its side (left 3 on side 0 and
# 4 on side 1, right the other: 0x0800E9C4 and 0x0800E9D0 test the side, r4, the object's +0x16) and 5 a move of two
# panels or more toward column or row 7 (0x0800E998-0x0800E99E: new less old 2 or more) or a diagonal one
# (0x0800E9B0-0x0800E9C2, 0x0800E9CC), which BN4 does not tell apart: BN4's read as BN6's from the old panel and the new
# (its panel at the record before and at this one: the update stores the new over the old, 0x08012DA4 / 0x0801A056),
# where BN4's own rule gives BN4's value from them, and kept while its value and panel stay (spikey_v1's diagonal step at
# t4, (5,2) to (4,1): BN4's 3, BN6's 5); else its 3 and 4 by the side, its others as they are
COLL_ALLIANCE, COLL_DIRECTION, COLL_PANEL = 0x04, 0x0C, 0x0A
MOVES = {}   # (each role's last move read as BN6's: BN4's value, its panel, BN6's value; compare clears it)


def bn4_direction(old, new):
    """BN4's 0x0800AF90 on the old panel and the new (column, row), r0 - r2 new less old: 4 and 3 by the column, 2 and 1
    by the row, 0 none"""
    dx, dy = new[0] - old[0], new[1] - old[1]
    return 4 if dx > 0 else 3 if dx < 0 else 2 if dy > 0 else 1 if dy < 0 else 0


def bn6_direction(old, new, side):
    """BN6's 0x0800E994 on the same, r4 the object's side: 5 a move of two or more toward 7 or a diagonal one, left and right
    by the side, 2 and 1 by the row, 0 none"""
    dx, dy = new[0] - old[0], new[1] - old[1]
    if dx >= 2 or dy >= 2 or (dx and dy):
        return 5
    if dx:
        return (3 if side else 4) if dx > 0 else (4 if side else 3)
    return 2 if dy > 0 else 1 if dy < 0 else 0


def direction_as_bn6(role, raw, old, new, side):
    """a BN4 collision data's last move's direction as BN6's (the comment above): by the move where BN4's rule gives its
    value from the old panel and the new, by that move while its value and panel stay, else by the side"""
    if old is not None and raw and old != new and bn4_direction(old, new) == raw:
        MOVES[role] = (raw, new, bn6_direction(old, new, side))
    if MOVES.get(role, (None, None))[:2] == (raw, new):
        return MOVES[role][2]
    return raw ^ 7 if raw in (3, 4) and side else raw


# A panel read in BN6's terms (BN6's field init, 0x0800C51A-0x0800C566, r4 the column and r5 the row, writes what BN4's
# keeps none of; BN4's, 0x08009120-0x0800920C, its type, side and three u16): BN6's +0 and +0xC from its two tables by
# row * 8 + column (BN6_PANEL_IN_FIELD_TABLE, BN6_PANEL_SPOT_TABLE: constants of the place), its column and row at +0xA
# and +0xB, its type again at +6 (BN6_PANEL_ANIM, the type it is drawn as) and its side again at +4 and +7, as BN6's
# init writes them from BN4's own type and side; a side by its column (BN6's per-column table, 0x0800C8C2, read for every
# panel: 0xFF on columns 0 and 7, a column's side on the border rows too), where BN4's border holds 0 (its side table
# BN4_PANEL_SIDES, 0x08009218: 0 off the 18): BN4's ring read so while it holds its start's 0, the column's side that of
# BN4's own panel of the column's row 1 at the field's start (a grab changes the 18's side and leaves the border's and
# every +4: BN6's field update, 0x0800C7E8 on, copies +3 to +7 for rows 1-3 and columns 1-6 alone); the timers idle in both read alike (BN4's +0xE 0x3C0 and +0x12 0x80BE at its
# start, BN6's +0x10 0 and +0x12 BN6_PANEL_TIMER_IDLE 0x708), any count compared as it is. Never a mask: BN6's own
# record must hold what its init writes, and BN4's own type and side are what it is held to
PANEL_HOLE, PANEL_PLAIN, PANEL_STATE = 1, 2, 0x0E
PANEL_TYPE, PANEL_SIDE, PANEL_IN_FIELD, PANEL_SIDE_COPY, PANEL_ANIM, PANEL_SIDE_DRAWN = 0x02, 0x03, 0x00, 0x04, 0x06, 0x07
PANEL_COLUMN, PANEL_ROW, PANEL_SPOT, PANEL_SIDE_TIMER, PANEL_TIMER = 0x0A, 0x0B, 0x0C, 0x10, 0x12
BN6_IN_FIELD_TABLE, BN6_SPOT_TABLE, BN4_SIDES = 0x0800C590, 0x0800C5B8, 0x08009218
BN4_TIMERS_IDLE, BN6_TIMERS_IDLE = (0x3C0, 0x80BE), (0, 0x708)
# BN4's panel types BN6 numbers otherwise (its type byte, the flags' low nibble, which BN4's flags update ORs the type into,
# 0x0800A376, as BN6's does, and its blink's type, xd4_panel_blinks): BN4's holy 9 BN6's 5 (BN4_PANEL_HOLY, the same word
# 0x12010) and its Hole 0xB the engine's 16 (src/emu/xpanels.h XPANEL_HOLE: plain's word in both, its flags' low byte 0x10 in BN6, the type's
# bit 4 plain's own); a moved chip's kinds' table
# holds BN6's numbers for them (tools/xchiprecipe_bn4.py TABLES' bytes). And BN4's set type's timer: BN4_SET_PANEL_TYPE gives
# +0x12 0xBE, which BN4's panel step (BN4_PANEL_STEP) counts on a holding panel (0xA) alone, as it counts 0x80BE nowhere: on
# any other type both are BN4's idle, BN6's 0x708 (BN6_PANEL_TIMER, written every frame on most types)
PANEL_TYPES4 = {9: 5, 0xB: 16, 8: 0xD, 0xA: 17}
# ... and BN4's lava, 8 (0x11010's word, BN5's lava's), the engine's XPANEL_LAVA 0xD (BN5's lava as src/emu/xpanels.c runs it):
# BN4 counts its 960 frames at its +0xE (the trace's +0x10, BN4_PANEL_STEP), BN6's engine at +0x12 (BN6_PANEL_TIMER, xpanels.c
# MADE_FRAMES), its +0x10 0
BN4_PANEL_LAVA, LAVA_FRAMES = 8, 960
PANEL_FLAGS, PANEL_BLINK_TYPE, BN4_PANEL_HOLDING, BN4_SET_TIMER = 0x14, 0x08, 0x0A, 0xBE


def panel_tables(rom4, rom6):
    """the tables panel_as_bn6 reads: BN6's two by place, BN4's sides at the field's start"""
    if not rom4 or not rom6:
        return None
    at = lambda rom, a: rom[a - 0x08000000:a - 0x08000000 + 40]
    return dict(in_field=at(rom6, BN6_IN_FIELD_TABLE), spot=at(rom6, BN6_SPOT_TABLE), sides4=at(rom4, BN4_SIDES))


def panel_as_bn6(i, p, tabs, panels, start=None):
    """BN4's panel i (in BN6's layout, xdiff_bn4_trace.c) as BN6's field init would hold it (the comment above); start: the
    trace's first frame's panels, the field's start"""
    out, col, row = bytearray(p), i % 8, i // 8
    if out[PANEL_SIDE] == tabs['sides4'][i] and (col in (0, 7) or row in (0, 4)):
        out[PANEL_SIDE] = 0xFF if col in (0, 7) else (start or panels)[8 + col][PANEL_SIDE]
    # (+0 the table's where BN4 draws the panel, 0 where it does not: BN4_PANEL_BLINKS' 0x40, the trace's byte there; Duo's back
    # columns hidden, BN4_PANEL_HIDE and BN6's object_hidePanel)
    out[PANEL_IN_FIELD], out[PANEL_SPOT] = tabs['in_field'][i] if p[PANEL_IN_FIELD] else 0, tabs['spot'][i]
    out[PANEL_COLUMN], out[PANEL_ROW] = col, row
    # (+7 the side as drawn, the field's update's copy of +3 each frame for the 18 in the field, 0x0800C7F4-0x0800C7F6; +4
    # the side of the field's start, which a grab leaves: bn4_chip_areagrab, BN6's column 4 with +3 0 and +4 1 from t35 on)
    border = col in (0, 7) or row in (0, 4)
    out[PANEL_ANIM], out[PANEL_SIDE_DRAWN] = out[PANEL_TYPE], out[PANEL_SIDE]
    out[PANEL_SIDE_COPY] = out[PANEL_SIDE] if border or start is None else start[i][PANEL_SIDE]
    t = out[PANEL_TYPE]
    # Gregar's hole step (0x0800C3D4) draws plain on bit 1 of the last 60 ticks. Red Sun has no +6, so derive it
    # from its own timer, leaving the actual type and countdown to compare with Gregar's as usual.
    if t == PANEL_HOLE:
        left = u16(out, PANEL_STATE)
        if left <= 60 and left & 2:
            out[PANEL_ANIM] = PANEL_PLAIN
    if t in PANEL_TYPES4:
        out[PANEL_TYPE] = out[PANEL_ANIM] = PANEL_TYPES4[t]
        if out[PANEL_FLAGS] & 0xF == t:
            out[PANEL_FLAGS] = out[PANEL_FLAGS] & 0xF0 | PANEL_TYPES4[t]
    out[PANEL_BLINK_TYPE] = PANEL_TYPES4.get(out[PANEL_BLINK_TYPE], out[PANEL_BLINK_TYPE])
    timers = u16(out, PANEL_SIDE_TIMER), u16(out, PANEL_TIMER)
    # Holding panels count down the timer at +0x12 in both engines. The unused lava timer stays idle.
    if t == BN4_PANEL_HOLDING and timers[0] == BN4_TIMERS_IDLE[0]:
        out[PANEL_SIDE_TIMER:PANEL_SIDE_TIMER + 2] = BN6_TIMERS_IDLE[0].to_bytes(2, 'little')
        return out
    if t == BN4_PANEL_LAVA and timers[1] in (BN4_TIMERS_IDLE[1], BN4_SET_TIMER):
        out[PANEL_SIDE_TIMER:PANEL_SIDE_TIMER + 2] = (0).to_bytes(2, 'little')
        out[PANEL_TIMER:PANEL_TIMER + 2] = timers[0].to_bytes(2, 'little')
        return out
    # At zero the holding panel turns plain (0x08009834). BN4 leaves the spent timer at zero on plain
    # panels. BN6 restores its idle timer as it changes the type (0x0800C472).
    if t == 2 and timers == (BN4_TIMERS_IDLE[0], 0):
        timers = BN4_TIMERS_IDLE
    if timers == (BN4_TIMERS_IDLE[0], BN4_SET_TIMER) and t != BN4_PANEL_HOLDING:
        timers = BN4_TIMERS_IDLE
    if timers == BN4_TIMERS_IDLE:
        out[PANEL_SIDE_TIMER:PANEL_SIDE_TIMER + 2] = BN6_TIMERS_IDLE[0].to_bytes(2, 'little')
        out[PANEL_TIMER:PANEL_TIMER + 2] = BN6_TIMERS_IDLE[1].to_bytes(2, 'little')
    return out


def coll_as_bn6(coll, alliance, role=None, prev=None):
    """a BN4 collision data (in BN6's layout) with its alliance words (bn4_alliance) and its last move's direction as
    BN6's (direction_as_bn6; prev: its collision data at the record before, the old panel)"""
    out = bytearray(coll)
    for at in COLL_MASKS + HIT_WORDS:
        w = u32(out, at)
        out[at:at + 4] = alliance.get(w, w).to_bytes(4, 'little')
    old = tuple(prev[COLL_PANEL:COLL_PANEL + 2]) if prev is not None else None
    out[COLL_DIRECTION] = direction_as_bn6(role, out[COLL_DIRECTION], old, tuple(out[COLL_PANEL:COLL_PANEL + 2]), out[COLL_ALLIANCE] & 1)
    return out

# The fields of BN6's battle BN4's has none of, in BN6's units (part, BN6's offset, bytes): each masked where BN4's trace
# holds none (zero, or no AI data at all) and the other is BN6's, never where BN4 holds something there
BN4_LACKS = [
    dict(name='bn4 no ai index', part='ai', offset=0x01, size=1,
         why="BN6's AI data +1 is the AI index its virus dispatcher runs a family's AI by (bn6.h, BN6_T1_AI_DATA; xvirus_dispatch.h); "
             "BN4's viruses have no AI data at all (bn4.h, BN4_T1_AI_DATA: 0 on a virus; its one AI data a side is MegaMan's and "
             "a Navi's, BN4_AI_DATA), its families' routines run by their object's type alone (BN4_T1_TYPES)"),
    dict(name='bn4 no ai data', part='ai', offset=0x00, size=0, present=True,
         why="a virus's AI data, BN6's own (its spawner gives each virus one of its eight, BN6_AI_DATA_SIZE), which BN4's viruses "
             "have none of (bn4.h, BN4_T1_AI_DATA: 0 on a virus): BN4 keeps a virus's state in its object"),
    dict(name='bn4 no ai data pointer', part='obj', offset=0x58, size=4,
         why="a virus's pointer to that AI data (bn6.h, BN6_T1_AI_DATA), 0 on every BN4 virus (bn4.h, BN4_T1_AI_DATA), as above"),
    dict(name='bn4 no freeze', part='coll', offset=0x2A, size=2,
         why="BN6's collision data +0x2A, the frames left frozen in an ice block (bn6.h, BN6_COLL_FREEZE): BN4 has no freeze "
             "(bn4.h, BN4_COLL_INVULNERABLE: its statuses paralysis, confusion, blindness and the hold, +0x10-+0x17)"),
    dict(name='bn4 no struck-by mask', part='coll', offset=0x7C, size=4,
         why="BN6's collision data +0x7C, the strikers' index bits a hit pass ORs in (bn6_panels.h BN6_COLL_STRUCK_BY: "
             "0x081D7832-0x081D7838, ldr r3,[r7,#0x44]; ldr r2,[r6,#0x7c]; orrs; str): BN4's hit pass, its twin, ORs the "
             "striker's alliance word alone there (0x08012BDC-0x08012BE8: bn4.h BN4_COLL_HITS_WORD), and keeps the pairs met "
             "apart as BN6 does (BN4_COLL_MET, BN6's +0x68)"),
    dict(name='bn4 no doubling counts', part='coll', offset=0x74, size=2,
         why="BN6's collision data +0x74 and +0x75, the doublings its hit pass counts for the struck (0x081D78C8-0x081D78F4: "
             "the two elements' by 0x081D792E and the rest, for its frame's step to shift the damage by): BN4's hit pass shifts "
             "the damage by its doubling at once (0x08012C56-0x08012C82, r4 by 0x08012C94) and keeps no count. A Wood "
             "MegaMan's body meeting an Elec object counts one there in BN6 (bn4_soul_wood_guard: Billy's ball)"),
    dict(name='bn6 hit-clear slip', part='coll', offset=0x54, size=4,
         why="BN6's hit-clear (0x0801A018) keeps a time stop's hits at +0x54 but stores r1, its caller's leftover, there "
             "(0x0801A022: str r1,[r4,#0x54]) until time runs again (tests/xdiff/legit/layouts/collision.json, bn6_slips, as BN5's "
             "comparator reads it); BN4's twin ORs them into its +0x80 (0x08012D66-0x08012D6E), read at BN6's +0x54, which holds "
             "none where no hit came in the stop. coldman_v1 at t883: his IceCube stops time and the ice cubes' updates leave "
             "0x10 there in BN6's alone"),
    dict(name='bn4 no bubble', part='coll', offset=0x2C, size=2,
         why="BN6's collision data +0x2C, the frames left in a bubble (bn6.h, BN6_COLL_BUBBLE): BN4 has no bubble (bn4.h, as the "
             "freeze)"),
]


# BN6's NameIDs of BN4's moved Navis (their recipes', bn4_families' navi=True: one() sets them): a Navi's AI data is BN4's
# too (his side's, BN4_AI_DATA), so the virus masks of BN4_LACKS, which explain a virus's AI data BN4 has none of, never
# hold for his
NAVI_NAMES = set()
# ... and the BN4_LACKS masks that may explain a Navi's: his AI data whole and its pointer, BN4 holding none (lacks)
NAVI_NO_AI = ('bn4 no ai data', 'bn4 no ai data pointer')


def navi_role(role):
    """whether a role is one of BN4's moved Navis' objects (its role's NameID, ('T1', 0x384, ...) as 'T1:0x384#0' names it,
    among NAVI_NAMES)"""
    if isinstance(role, tuple):
        return len(role) > 1 and role[0] == 'T1' and role[1] in NAVI_NAMES
    m = re.match(r'T1:0x([0-9a-fA-F]+)#', role) if isinstance(role, str) else None
    return bool(m) and int(m.group(1), 16) in NAVI_NAMES


def lacks(d, ta, tb):
    """the BN4_LACKS mask that explains d (BN4's side a, BN6's b), None where none does"""
    if ta['game'] != 4 or tb['game'] != 6:
        return None
    navi = navi_role(d.role)
    if navi and not (d.part == 'ai' or (d.part == 'obj' and d.off == 0x58)):
        navi = False
    for m in BN4_LACKS:
        # (a Navi of the other build, TopMan's on: his BN4 object holds no AI data at all, +0x58 0, as a virus's, where BN6's
        # Navi object gives every Navi one of its pool. Only the whole AI data and its pointer may be explained so, which hold
        # only where BN4's has none: a Soul Navi's is BN4's own, BN4_AI_DATA, and never masked)
        if navi and m['name'] not in NAVI_NO_AI:
            continue
        if d.part != m['part']:
            continue
        if m.get('present') and d.off == 0 and d.a is False and d.b is True:
            return m['name']
        if not m.get('present') and m['offset'] <= d.off < m['offset'] + m['size'] and d.a in (0, None, ('raw', 0)):
            return m['name']
    return None


def named(canon, game, o, fams=None, reserved=(), blinked=()):
    """an object's bytes from its node with its NameID as BN6 numbers it (canon.nid: BN4's MegaMan, enemy id 0, BN6's; a
    moved family's by its recipe); against BN6's (fams given), a BN4 T1's type and CurAction as BN6's too (bn4_as_bn6),
    one that has reserved a panel with BN6's 0x20 (reserved_roles), and one BN4's blink step ran on with its visible bit
    in BN6's phase (blinked_roles)"""
    rec = bytearray(o.rec[:SIZE[o.kind]])
    for k, v in o.over.items():   # (the family's renderer places as its ranks: bn4_renderer)
        if k < len(rec):
            rec[k] = v
    moved1 = o.kind == 'T1' and getattr(canon, 't1_moved', None) is not None and canon.t1_moved(game, o) is not None
    if o.kind == 'T1' and not moved1:
        at, nid = NODE + OBJ_NAME_ID, rec[NODE + OBJ_NAME_ID] | rec[NODE + OBJ_NAME_ID + 1] << 8
        if not (game == 4 and nid == 0 and rec[NODE + OBJ_TYPE] != 0):   # (BN4's NameID 0 MegaMan's on his type alone: xdiff_snap.identity)
            rec[at:at + 2] = canon.nid(game, nid).to_bytes(2, 'little')
        if game == 4 and fams is not None:
            rec = bn4_as_bn6(rec, fams, navi_family(o, canon))
    elif moved1 and game == 4:
        # (a moved first-kind object's own code reads its record: no enemy id, no CurAction; its spawn's word at +4 its sprite's
        # list offset and number, BN4's list 4 number read as the recipe's copy: FireMan's companion, xnavi_bn4.c)
        copies = canon.moved1_sprites.get((rec[NODE + 4] // 4, rec[NODE + 5])) if rec[NODE + 4] & 3 == 0 else None
        if copies:
            rec[NODE + 5] = copies[0][1]
    if game == 4 and fams is not None and o.role in reserved:
        rec[NODE] |= OBJ_RESERVED
    if game == 4 and fams is not None and o.role in blinked:
        rec[NODE] ^= OBJ_VISIBLE
    moved = getattr(canon, 'moved_types', None)
    # (a dispatched object's type, its side-table number, as BN4's own: bn4_moved_types; on BN4's chips' page it is already)
    if game == 6 and moved and o.moved and o.moved != T3_PAGE4:
        rec[NODE + OBJ_TYPE] = moved.get((int(o.kind[1]), rec[NODE + OBJ_TYPE]), rec[NODE + OBJ_TYPE])
    if game == 4 and fams is not None and o.kind == 'T4' and getattr(canon, 'chip_rule', None):
        if canon.chip_rule.get('navi_chips') and getattr(canon, 'navi_units', None) and rec[NODE + OBJ_TYPE] in navi_object_types(canon):
            navi_object_as_bn6(rec, canon)   # (a moved Navi chip's object as BN6's Navi chip object: legit.json's bn4 navi_chips)
        else:
            support_object_as_bn6(rec, canon)   # (a support chip's object's spawn's copies: legit.json's bn4 support_objects)
        object_element_as_bn6(rec)   # (a chip unit's own object's element at BN6's place: legit.json's bn4 object_element)
        spawn_word_sprite_as_bn6(rec, canon)   # (its sprite named by its spawn's word, the copy's: legit.json's bn4 spawn_word_sprites)
        navi_spawn_word_sprite_as_bn6(rec, canon)   # (a Navi's own battle sprite so named: spawn_word_sprites' navi_T4)
    if game == 4 and fams is not None and o.kind == 'T3' and getattr(canon, 'chip_rule', None):
        attack_object_as_bn6(rec, canon)   # (a chip's attack's object: legit.json's bn4 chip_id record, actor_objects)
    if game == 4 and fams is not None and o.kind == 'T4' and rec[NODE + OBJ_TYPE] == 0:   # (an effect object's id: Bn4Canon.fx)
        rec[NODE + OBJ_EFFECT] = canon.fx(game, rec[NODE + OBJ_EFFECT])
    if game == 6 and o.kind == 'T4' and rec[NODE + OBJ_TYPE] == 0 and rec[NODE + OBJ_EFFECT] in getattr(canon, 'chip_effects', ()):
        rec[NODE + OBJ_EFFECT] = canon.fx(game, rec[NODE + OBJ_EFFECT])   # (a chip unit's copy of a BN4 effect: Bn4Canon.fx)
    if fams is not None or game == 6:
        rec[NODE + OBJ_SLOT] = (rec[NODE + OBJ_SLOT] - o.slot) & 0xFF
    return rec


# An object's +3 is its own slot in its kind's table in both games (every object record of billy_v1's traces, 2,902 in
# BN4's and 4,096 in BN6's, holds it; BN5's differential reads it so too, legit.json's maps, slot): read against BN6's as counted from
# its own, so another game's object taking a slot first (BN6's opening effect 0x08) leaves it the same
OBJ_SLOT = 0x03


# An object that has reserved a panel, read in BN6's terms from BN4's own events, as tools/xdiff_events.py reads BN5's:
# BN6's object_reservePanel (0x0801BB1C) sets the object's +0 bit 0x20 at its first reservation (0x0801BB36-0x0801BB3C:
# ldrb r0,[r5]; movs r1,#0x20; orrs; strb) and nothing clears it while the object lives; BN4's (0x080143A8, its research
# twin) reserves the panel alike (+0x14 the reserver, its flags' 0x80) and sets no bit in the object (bn4.h
# BN4_RESERVE_PANEL). Not a mask: the object's own record read as BN6 would have written it
OBJ_RESERVED = 0x20


def reserved_roles(trace):
    """each frame's roles that have reserved a panel by its end (BN4's reservation events, XD_RESERVE), into fr['reserved']"""
    roles = set()
    for fr in trace['frames']:
        by_addr = {o.addr: o for o in fr['objs']}
        roles |= {by_addr[e.object].role for e in fr['events'] if e.kind == RESERVE and e.object in by_addr}
        fr['reserved'] = frozenset(roles)


# An object flashing after a hit, its visible bit read in BN6's phase from BN4's own blink events, as tools/xdiff_events.py
# reads BN5's: both games' blink step (BN4 0x08010440, BN6 0x08016944, the same steps) takes an object whose flags hold
# 0x202 (BN4 0x0801044A, BN6 0x0801694E) and shifts its collision data's flash timer right twice (BN4's +0x18, BN6's +0x24,
# BN4_COLL_FLASH: the same count, compared), clearing its +0 0x02 past BN4's bcs (0x08010456: bit 1 clear hides it) or
# BN6's bcc (0x0801695A: bit 1 set hides it), the hooks' BN4_BLINK_FLASHING and BN6_BLINK_FLASHING: opposite phases of one
# timer (walla_v1's MegaMan, struck at t68, shown at BN4's t68-t69 and hidden at t70-t71, hidden at BN6's of the same fight
# frames and shown at the next two). Not a mask: the object's own record read as BN6 would have written it
OBJ_VISIBLE = 0x02
# An object's sprite: its block at the object's +0x02's high nibble times 16 (BN6 0x0800307C, sprite_setCoordinates's
# `ldrb r3,[r5,#2]; lsrs #4; lsls #4; adds r3,r5`), its screen place at the block's +0x0A to +0x0F (the coordinates
# stored at +0x0C and +0x0E): the object's place with the camera's offset, so the camera's shake moves every object's alike
# on a frame (tests/xdiff/legit/bn4/rng_twins.json, camera_doShakeEffect's draws; bn4_chip_bighamr1 t55-t70, MegaMan's,
# the Mettaur's and the hammer's each shifted by the same offset in each game). Its place: +0x34 to +0x3F (x, y, z, 16.16)
OBJ_SPRITE_AT, SPRITE_SCREEN, OBJ_PLACE = 0x02, (0x0A, 0x10), (0x34, 0x40)
AI_KEYS = (0x22, 0x32)   # a player's keys in his AI data, BN6's places (BN6_AI_HELD to BN6_AI_LAST and the second set; BN4_AI_KEYS)


def blinked_roles(trace):
    """each frame's roles BN4's blink step ran on in it (BN4's blink events, XD_BLINK, at BN4_BLINK_FLASHING), into
    fr['blinked']"""
    for fr in trace['frames']:
        by_addr = {o.addr: o for o in fr['objs']}
        fr['blinked'] = frozenset(by_addr[e.object].role for e in fr['events'] if e.kind == BLINK and e.object in by_addr)


AI_NUMBER_WORDS = (0x08, 0x10)   # (MegaMan's AI data's words of numbers whose top byte is a count that can look like a pointer's
                                 # region: +0x08 his B and left's power attack (BN6_AI_POWER_C) beside BN4's charge's level (1-3,
                                 # its leftover at +0x0B); +0x10 beside his B-and-direction window (1-8, BN6_AI_LEFT_WINDOW, +0x13))


def cells(fa, fb, part, ba, bb, start=0, numbers=()):
    """the places two parts' bytes differ, a word that is a pointer in either by what it names (Frame.ptr: an object by
    its role and part, a panel; a pointer into a ROM as it is, BN4's ROM's data not yet read as BN6's); the words at
    `numbers` read as bytes alone, never as the pointer a count in their top byte can look like"""
    out, k = [], start
    while k < max(len(ba), len(bb)):
        if k % 4 == 0 and k + 4 <= min(len(ba), len(bb)) and k not in numbers:
            wa, wb = u32(ba, k), u32(bb, k)
            if is_ptr(wa) or is_ptr(wb):
                sprites = getattr(fa.canon, 'sprites', ())   # (a moved family's sprite by its offset in it: bn4_sprites)
                view = (sprite_ptr(sprites, fa.game, wa, bn4_cache(fa.fr) if fa.game == 4 else room_rows(fa)) or let_go(fa, fa.ptr(wa)),
                        sprite_ptr(sprites, fb.game, wb, bn4_cache(fb.fr) if fb.game == 4 else room_rows(fb)) or let_go(fb, fb.ptr(wb)))
                # (a word the same in both games that one reads as a place in a moved sprite and the other as a number is no
                # pointer: a frame's animations and panel, +0x10 to +0x13, 0x02020000 for animation 0 at (2,2), which Duo's
                # battle sprite, 0xEE6C bytes cached from 0x02014004 in BN4, spans in duo_v1)
                same = wa == wb and {view[0][0], view[1][0]} == {'sprite', 'raw'}
                if view[0] != view[1] and not same:
                    out.append((part, k, view[0], view[1]))
                k += 4
                continue
        a, b = ba[k] if k < len(ba) else None, bb[k] if k < len(bb) else None
        if a != b:
            out.append((part, k, a, b))
        k += 1
    return out


def occupants(trace):
    """{fight frame: {(kind, slot): the role last in it}} by then, kept in the trace (let_go's)"""
    if 'occupants' not in trace:
        now, out = {}, {}
        for fr in trace['frames']:
            now.update({(o.kind, o.slot): o.role for o in fr['objs']})
            out[fr['t']] = dict(now)
        trace['occupants'] = out
    return trace['occupants']


def let_go(f, view):
    """a pointer to a slot let go (Frame.ptr's '<kind> slot <n> (let go)') named by the role last in it (occupants): each
    game numbers its slots by what else it holds (BN6's MegaMan's companion takes a fourth-kind slot BN4's has free), so
    a stale pointer to the same object reads alike in both; a slot no role held named as it was"""
    m = re.match(r'(T[134]) slot (\d+) \(let go\)$', view[0]) if isinstance(view, tuple) and isinstance(view[0], str) else None
    role = occupants(f.trace).get(f.fr['t'], {}).get((m.group(1), int(m.group(2)))) if m else None
    return (f'{role_name(role)} (let go)',) + view[1:] if role is not None else view


OBJ_OWNER, AI_COMPANION = 0x4C, 0x58


def companions(f):
    """the role names of BN6's MegaMan's companions this frame: the fourth kind's 0x08 objects MegaMan owns (+0x4C), which
    BN6's player init spawns and keeps at his AI data +0x58 (legit.json's bn4 allowed, BN6's MegaMan's companion)"""
    mm = [o for o in f.fr['objs'] if o.kind == 'T1' and o.slot == 0]
    return {role_name(o.role) for o in f.fr['objs'] if mm and o.kind == 'T4' and o.o8(OBJ_TYPE) == 8 and o.o32(OBJ_OWNER) == mm[0].addr}


def holds_nothing(a, d):
    """an allowed range's direction kept (one game's own field the other has none of): "BN4 has, BN6 not" applies only
    where BN6's side reads 0 there, "BN6 has, BN4 not" only where BN4's does, so the other game's own field, should it
    ever hold something there, is compared as ever; a range with no direction, as it is"""
    zero = lambda v: v == 0 or v == ('raw', 0)
    return {'BN4 has, BN6 not': lambda: zero(d.b), 'BN6 has, BN4 not': lambda: zero(d.a)}.get(a.get('direction'), lambda: True)()


def raw_int(v):
    """a cell's value as a number: an int as it is, a raw word's ('raw', n) its n, else None"""
    if isinstance(v, bool):
        return None
    if isinstance(v, int):
        return v
    return v[1] if isinstance(v, tuple) and len(v) == 2 and v[0] == 'raw' and isinstance(v[1], int) else None


def allowed_world(d, fb):
    """the allowed difference of legit.json's bn4 a world's difference against BN6's is (MegaMan's own sprite; BN6's
    MegaMan's companion, its being in play and his AI data's pointer to it), None where none"""
    if not isinstance(d.role, tuple):
        return None
    for a in bn4_allowed():
        if a.get('whose') != 'megaman' or d.role[0] != a['kind'] or d.role[1] != int(a['type'], 0):
            if not (a.get('whose') == 'megaman' and a['kind'] == 'T4' and d.role[0] == 'T1' and d.role[1] == 0x1A0
                    and d.part == 'ai' and d.off == AI_COMPANION and d.a == ('raw', 0) and isinstance(d.b, tuple)
                    and d.b[0] in companions(fb)):
                continue
            return a['name']
        if 'offsets' in a:
            lo, hi = (int(x, 0) for x in a['offsets'])
            if d.part == a['part'] and lo <= d.off <= hi and holds_nothing(a, d):
                return a['name']
        elif 'bit' in a:
            # (that bit alone: every other bit of the word compared as ever; a word read as a raw value, its number)
            bit0, va, vb, k = int(a['bit'], 0), raw_int(d.a), raw_int(d.b), d.off - int(a['offset'], 0)
            if d.part == a['part'] and 0 <= k < 4 and isinstance(va, int) and isinstance(vb, int):
                # (the word read whole at its offset, or one byte of it: that byte's share of the bit)
                bit = bit0 if k == 0 and max(va, vb) > 0xFF else (bit0 >> (8 * k)) & 0xFF
                if bit and va ^ vb == bit and vb & bit:
                    return a['name']
        elif 'cells' in a:
            # (a pair of numbers at an offset, BN4's and BN6's, exactly: MegaMan's dark palette)
            va, vb = raw_int(d.a), raw_int(d.b)
            if d.part == a['part'] and any(int(o, 0) == d.off and (va, vb) == (int(x, 0), int(y, 0)) for o, x, y in a['cells']):
                return a['name']
        elif role_name(d.role) in companions(fb) and d.part == 'in play' and d.a is False and d.b is True:
            return a['name']
    return None


SPEC_FOES = set()   # (the spec's foes, BN4's ids: a sound row of a Navi's, its "foes", holds in their battles alone; compare sets it)


SPEC_SUBJECT = set()   # (the spec's subject, where it names one: bn6_sounds_alone)
SPEC_CHIPS = set()     # (the spec's chips, BN4's ids of its folder4: a sound row of a chip unit's, its "chips", holds in their specs alone)
SPEC_SOULS = set()     # (the spec's BN4 Souls by BN4's numbers, its souls4's bits: a sound row of a moved Soul's, its "souls")
SPEC_NAVI_CHIPS = set()   # (the run's ids of the moved Navi chips the spec's folder plays, MOVED_FAMILY's: bn4_sounds; compare sets it)


def bn4_sounds():
    """legit.json's bn4 sounds: {BN4's sound: (BN6's, its clock)}, each pair by the routines that play them in both games;
    a BN4 sound not there is compared as its own number, by the state's clock. A row naming "foes" (a moved Navi's copy of
    a number another row pairs otherwise: ThunderMan's 0xAD, the thunder's launch's in BN4's own code) holds only in a battle
    of one of them, over the other"""
    rows = [r for r in bn4_rules().get('sounds', []) if 'bn4' in r]
    # (... and a row naming "chips", BN4's ids: a chip unit's copy of a number another row pairs otherwise, Thunder's ball's
    # 0xAD, in the specs whose folder holds one of them alone, over the others)
    # (a row naming "navi_chips", a moved Navi chip's own Navi's sound: in a spec whose folder plays such a chip, over the rest)
    # (... and a row naming "souls", BN4's Soul numbers: a moved Soul's charged shot's copy of a number, in the specs whose
    # BN4 MegaMan holds one of them, over the others)
    scoped = lambda r: 4 if r.get('navi_chips') else 3 if 'souls' in r else 2 if 'chips' in r else 1 if 'foes' in r else 0
    mine = lambda r: bool(SPEC_SOULS & {int(x, 0) for x in r['souls']}) if 'souls' in r else \
        bool(SPEC_CHIPS & {int(x, 0) for x in r['chips']}) if 'chips' in r else bool(SPEC_FOES & {int(x, 0) for x in r['foes']})
    return {int(r['bn4'], 0): (int(r['bn6'], 0), r.get('clock', 'state'))
            for r in sorted(rows, key=scoped) if 'callers' not in r and
            (bool(SPEC_NAVI_CHIPS) if r.get('navi_chips') else not scoped(r) or mine(r))}


def bn4_sounds_called():
    """legit.json's bn4 sounds' rows naming "callers" (BN4's return addresses from its PlaySoundEffect, as the trace's sound
    events give them): {(BN4's sound, a caller): (BN6's, its clock)}, held over bn4_sounds' where one of those calls played it
    (ColdMan's ice cube's break's 0x95, a copy in the pool, where BN4's panel crack plays the same number as BN6's own 0x97),
    a row with "foes" in a battle of one of them alone"""
    rows = [r for r in bn4_rules().get('sounds', []) if 'bn4' in r and 'callers' in r]
    return {(int(r['bn4'], 0), int(c, 0)): (int(r['bn6'], 0), r.get('clock', 'state')) for r in rows for c in r['callers']
            if 'foes' not in r or SPEC_FOES & {int(x, 0) for x in r['foes']}}


def bn6_sounds_alone():
    """legit.json's bn4 sounds, the rows of BN6's alone (no "bn4"): a sound BN6's engine plays where BN4's twin routine plays
    none, each for the specs of its subject alone ("subject": "megaman", a chip's spec: SPEC_SUBJECT)"""
    rows = bn4_rules().get('sounds', [])
    return {int(r['bn6'], 0) for r in rows if 'bn4' not in r and r.get('subject') in SPEC_SUBJECT}


def sounds_diff(fa, fb, fbt, t):
    """the frame's sounds begun: BN4's as BN6's numbers (bn4_sounds), each against BN6's by its own clock: a state's at
    the battle's offset (fb), the battle's timer's at the same fight frame (fbt, BN6's frame of BN4's t); None where alike"""
    sa = [s for _, s in fa.fr['sounds']]
    if fb.game != 6 or fa.game != 4:
        sb = [s for _, s in fb.fr['sounds']]
        return None if sorted(sa) == sorted(sb) else (sorted(sa), sorted(sb))
    m, mc = bn4_sounds(), bn4_sounds_called()
    timer6 = {b for b, c in m.values() if c == 'timer'}
    # (a sound one of its rows' callers played read by that row: each of the frame's sounds of that number its own caller's)
    callers = {k: list(v) for k, v in fa.fr.get('sound_callers', {}).items()}
    pairs = []
    for s in sa:
        c = callers.get(s, [None]).pop(0) if callers.get(s) else None
        pairs.append(mc.get((s, c), m.get(s, (s, 'state'))))
    state_a = sorted(b for b, c in pairs if c == 'state')
    timer_a = sorted(b for b, c in pairs if c == 'timer')
    alone = bn6_sounds_alone()
    state_b = sorted(s for _, s in fb.fr['sounds'] if s not in timer6 and s not in alone)
    # GodHammr strikes Billy and its user one frame apart. The obstacle
    # hit runs in both engines, but Gregar's sound 0x85 (priority 128)
    # shares player 21 with the preceding 0x6D (160). Compare the call
    # only on this exact overlap, including both callers and the player.
    if (0xD7 in SPEC_CHIPS and 0x85 in state_a and 0x85 not in state_b and
            fa.fr['sound_callers'].get(0xC8) == [0x08013F5B] and
            fb.fr['sound_callers'].get(0x85) == [0x0801B3B3] and
            fbt and (21, 0x6D) in fbt.fr['sounds']):
        state_b = sorted(state_b + [0x85])
    timer_b = sorted(s for _, s in (fbt.fr['sounds'] if fbt else ()) if s in timer6)
    return None if (state_a, timer_a) == (state_b, timer_b) else (state_a + timer_a, state_b + timer_b)


FAMILY_SOUNDS = "the family's sounds"   # (the role of a frame's sounds where one they part on is the family's code's)


def sounds_played(trace):
    """each frame's sounds the family's code played (a sound event its code led to, xdiff_events.h's family), into
    fr['family_sounds']: the frame before's events, as a frame's sounds begun are those its trace's frame before began
    (src/dev/xdiff.c's sounds, kept for the next frame traced)"""
    prev = ()
    for fr in trace['frames']:
        fr['family_sounds'] = frozenset(e.a for e in prev if e.kind == SOUND and e.family)
        calls = {}
        for e in prev:
            if e.kind == SOUND:
                calls.setdefault(e.a, []).append(e.caller)
        fr['sound_callers'] = calls   # (each sound's callers, in the order played: bn4_sounds_called's)
        prev = fr['events']


def family_sounds(fa, fb, sd):
    """whether a sound the frame's two lines part on (sounds_diff's, BN6's numbers) was played by the family's code in
    either game (sounds_played), BN4's in BN6's numbers (bn4_sounds). Such a line is the family's, failing the spec as
    its records do (its sound played as another, or on a player that begins nothing); the rest the world's"""
    left, right = list(sd[0]), list(sd[1])
    for x in list(left):
        if x in right:
            left.remove(x)
            right.remove(x)
    m, mc = bn4_sounds(), bn4_sounds_called()
    mine = {m.get(v, (v, ''))[0] for v in fa.fr.get('family_sounds', ())} | {b for (v, _), (b, _) in mc.items() if v in fa.fr.get('family_sounds', ())} | set(fb.fr.get('family_sounds', ()))
    return bool((set(left) | set(right)) & mine)


SPRITE_COUNT = 0x91   # (a first-kind object's sprite +1: the frames its animation's count runs, legit.json's bn4 clocks)


LAVA_COUNT = "the lava's count, by the fight's frames"


def lava_count(d, fa, fbt):
    """legit.json's bn4 clocks, the lava's count: a lava panel's 960 frames (BN4's type 8, counted at its +0xE by its panel step
    BN4_PANEL_STEP; BN6's engine's XPANEL_LAVA, BN5's, at +0x12 by its own, src/emu/xpanels.c), which each panel step counts as
    the main loop runs it, not a state: compared at the same fight frame (panel_as_bn6 lays BN4's at BN6's place). True where
    BN6's of BN4's t holds the same; at the frame a spec's panel is given lava (xdiff.c panels_step, BN4's after its panel step
    had run that frame), BN4's its 960 not yet counted, BN6's one counted"""
    if not (fbt and isinstance(d.role, str) and d.role.startswith('panel ') and d.part == 'panel' and PANEL_TIMER <= d.off < PANEL_TIMER + 2):
        return False
    x, y = (int(v) for v in d.role.split(' ')[1].split(','))
    pa, pb = fa.fr['panels'][y * 8 + x], fbt.fr['panels'][y * 8 + x]
    if pa[PANEL_TYPE] != BN4_PANEL_LAVA or pb[PANEL_TYPE] != PANEL_TYPES4[BN4_PANEL_LAVA]:
        return False
    a, b = u16(pa, PANEL_SIDE_TIMER), u16(pb, PANEL_TIMER)   # (BN4's frame as traced: its count at the trace's +0x10)
    return a == b or (a == LAVA_FRAMES and b == LAVA_FRAMES - 1)


def opening_count(d, fa, fbt):
    """legit.json's bn4 clocks, the opening's animation count: an object's sprite +1 at the frames the count from the
    opening's animation set runs (BN4's t1 and t2, the count 2 when the first fight frame's sprite update begins), which the
    sprite update counts by the fight's frames, compared at the same fight frame: True where BN6's of BN4's t holds the same"""
    if not (d.part == 'obj' and d.off == SPRITE_COUNT and isinstance(d.role, tuple) and d.role[0] == 'T1' and fbt
            and fa.fr['t'] <= 2):
        return False
    ob = next((o for o in fbt.fr['objs'] if o.role == d.role), None)
    return ob is not None and ob.o8(SPRITE_COUNT) == d.a


NAVI_ANIM_FIRST = {}   # (each moved Navi's animation, +0x90 and +0x11, at his first fight frame: compare clears it)
NAVI_ART_SAME = {}     # (the fight frame's roles' sprite differences at BN4's same fight frame, by frame_diffs: compare clears it)


def same_frame(d, fa, fbt):
    """whether BN6's record of BN4's same fight frame holds d's field as BN4's (frame_diffs of that pair, cached by frame)"""
    key = fa.fr['t']
    if key not in NAVI_ART_SAME:
        NAVI_ART_SAME.clear()
        NAVI_ART_SAME[key] = {(x.role, x.part, x.off) for x in frame_diffs(fa, fbt)}
    return (d.role, d.part, d.off) not in NAVI_ART_SAME[key]


LAST_FRAMES = {}
STOP_LOOPS = set()   # (legit.json's bn4 navi_opening_art objects with "stops": their sprite after a time stop)
FIRST_STOPS = {}


def first_stop(fa):
    """the fight frame after the battle's first time stop in fa's game (its raw frames jump there), past the last where none"""
    trace = getattr(fa, 'trace', None)
    if trace is None:
        return 1 << 30
    if id(trace) not in FIRST_STOPS:
        FIRST_STOPS.clear()
        frs = trace['frames']
        FIRST_STOPS[id(trace)] = next((b['t'] for a, b in zip(frs, frs[1:]) if b['f'] - a['f'] > 1), 1 << 30)
    return FIRST_STOPS[id(trace)]


def last_frame(fa, o):
    """whether object o of frame fa is gone from its game's next frame (its last: taken back by another's code, a MetalGear by
    his GearChng, metalman_v1 at t665, as its time stop begins a frame later in BN6's by the battle's lag)"""
    trace = getattr(fa, 'trace', None)
    if trace is None:
        return False
    key = id(trace)
    if key not in LAST_FRAMES:
        LAST_FRAMES.clear()
        frs = trace['frames']
        # (gone, or its slot another's by then: a spawn there in the next frame, or another type in it)
        out = set()
        for a, b in zip(frs, frs[1:]):
            after = {x.addr: x for x in b['objs']}
            fresh = {e.object for e in b.get('setup', []) + b['events'] if e.kind == SPAWN}
            out |= {(a['t'], o2.addr) for o2 in a['objs'] if o2.addr not in after or o2.addr in fresh or
                    after[o2.addr].kind != o2.kind or after[o2.addr].o8(1) != o2.o8(1)}
        LAST_FRAMES[key] = out
    return (fa.fr['t'], o.addr) in LAST_FRAMES[key]


def navi_opening_art(d, fa, fbt):
    """legit.json's bn4 navi_opening_art: a moved Navi's sprite state (+0x90 to +0xBB, as xdiff_bn4_opening.SPRITE_STATE) while his animation is the one his
    init set before the fight (SparkMan's state 7 writes the same 0 again, 0x080B7A2C): its frames run by the fight's frames,
    as opening_count's count, so compared at the same fight frame: True where BN6's of BN4's t differs from BN4's there in
    none of those bytes of his"""
    held = {(o['kind'], int(o['type'], 0)) for o in bn4_rule('navi_opening_art').get('objects', [])}
    STOP_LOOPS.update((o['kind'], int(o['type'], 0)) for o in bn4_rule('navi_opening_art').get('objects', []) if o.get('stops'))
    other = isinstance(d.role, tuple) and len(d.role) > 1 and (d.role[0], d.role[1]) in held
    # (its sprite state where its kind keeps it: a fourth-kind object's at +0x80, MetalMan's mark's, the others' +0x90)
    at = 0x80 if other and d.role[0] == 'T4' else ANIM
    if not (fbt and d.part == 'obj' and at <= d.off < at + 0x2C and (navi_role(d.role) or other)):
        return False
    oa = fa.by_role.get(d.role)
    if oa is None:
        return False
    # (one of his objects in its last frame, its mode 8 and its drawn bit (+0's 2) clear, its slot freed at the next: its update
    # stopped before its after-state in BN4's frame, a fight frame after BN6's last sprite update, which the battle's lag puts a
    # frame later; not drawn again in either: metalman_v1 at t43, a MetalGear taken back, its count 2 against BN6's 1)
    if other and (oa.o8(8) == 8 and not oa.o8(0) & 2 or last_frame(fa, oa)):
        return True
    # (and one its state shows (+0's drawn bit), the battle's lag a frame later in BN6's, where BN6's of the same fight frame is
    # not drawn yet: its first drawn frame's data words (+0x18 to +0x27 of its sprite) are each game's frame of the count, BN4's
    # the frame its count stood at, BN6's the next; metalman_v1 at t68, his mark shown, its +0xA4 a frame's tiles apart)
    # (and one that animates through a time stop (its "stops"), after the battle's first: the stop's length each engine's banner's,
    # BN6's own (BN6_BANNER), so its loop a phase apart after it; metalman_v1 from t666, his mark after his GearChng, BN4's
    # stop 89 frames, BN6's 98)
    if other and (d.role[0], d.role[1]) in STOP_LOOPS and fa.fr['t'] >= first_stop(fa) and at <= d.off < at + 0x2C:
        return True
    ob = fbt.by_role.get(d.role) if hasattr(fbt, 'by_role') else None
    if other and ob is not None and oa.o8(0) & 2 and not ob.o8(0) & 2 and at + 0x18 <= d.off < at + 0x28:
        return True
    now = (oa.o8(at), oa.o8(0x11))
    if NAVI_ANIM_FIRST.setdefault(d.role, now) != now:
        return False
    # (its renderer place and palette slot, ranks among the family's drawn objects (bn4_renderer), of an object held here
    # by its kind: the others it is ranked with run by the battle's frames, it by the fight's, so no one frame holds the
    # set its rank is counted in: Bass's companion against his blinking markers, which share its tiles in BN4 where they
    # draw its frame (bass_v1 t51); its own animation, count, art and frame stay compared at the same fight frame)
    if other and (d.off in (at + RANK_PLACE, at + RANK_PLACE + 1) or d.off == at + RANK_PALETTE and (d.a ^ d.b) & 0xF == 0):
        return True
    return same_frame(d, fa, fbt)


def companion_count(d, fa, fbt):
    """legit.json's bn4 companion_opening_count: a Navi's companion (a first-kind object of a type his recipe moves, its role
    T1_MOVED | its type: FireMan's 0x57) counts the animation its init set up in the paused opening by the fight's frames,
    its mode's after-step (BN4 0x080143FC, BN6's twin 0x0801BBAC) running the sprite update at every fight frame, as the
    Navi's own (opening_count): True where BN6's of BN4's t holds the same at the same fight frame"""
    r = d.role
    return (isinstance(r, tuple) and len(r) > 1 and r[0] == 'T1' and isinstance(r[1], int) and bool(r[1] & T1_MOVED)
            and opening_count(d, fa, fbt))


# MegaMan's animation in each game's own art (legit.json's bn4 allowed, "MegaMan's own art's animation"): a first-kind
# object's sprite state holds its animation (+0x90), its frame's count (+0x91), its flags (+0x92: 0x80 as its last frame
# runs), its art (+0xA8, the sprite + 4, its animations' table) and its frame's record (+0xAC: 20 bytes a frame, its
# duration at +16, +18's 0x80 its last, as tools/xsoul.py anim_life reads them); the sprite update (BN4 0x0800285C, BN6
# 0x080026C4) loads a frame's duration less 1 and counts it down, a frame each fight frame
ANIM, ANIM_FLAGS, ANIM_FRAME, ANIM_LAST, ANIM_ART = 0x90, 0x92, 0xAC, 0x80, 0xA8
RANK_PLACE, RANK_PALETTE = 0x08, 0x15   # (a sprite state's renderer place and its palette slot's nibble: bn4_renderer's ranks)
FRAME_SIZE, FRAME_DURATION, FRAME_FLAGS, MEGAMAN = 20, 16, 18, ('T1', 0x1A0)


def art_place(o, rom):
    """(its animation, the frames run of it, its frame its art's last) of a first-kind object's animation in its own art
    (rom, the game's whose art +0xA8 names), None where its frame is not one of the animation's or its count not in it"""
    art, frame, anim, BUS = o.o32(ANIM_ART), o.o32(ANIM_FRAME), o.o8(ANIM), 0x08000000
    g32 = lambda a: int.from_bytes(rom[a - BUS:a - BUS + 4], 'little') if BUS <= a and a + 4 <= BUS + len(rom) else None
    n = g32(art) if rom else None
    if n is None or anim >= n // 4 or g32(art + 4 * anim) is None:
        return None
    at, run = art + g32(art + 4 * anim), 0
    for _ in range(256):
        if not BUS <= at or at + FRAME_SIZE > BUS + len(rom):
            return None
        dur, last = rom[at - BUS + FRAME_DURATION], rom[at - BUS + FRAME_FLAGS] & ANIM_LAST
        if at == frame:
            count = o.o8(SPRITE_COUNT)
            return (anim, run + dur - 1 - count, bool(last)) if count < dur else None
        if last:
            return None
        run, at = run + dur, at + FRAME_SIZE
    return None


ANIM_SET, ANIM_SET_NOW = 0x10, 0x11   # (a first-kind object's animation asked for and the one its sprite runs; +0x90 its sprite state's)
MEGAMAN_ANIMATION = "MegaMan's animation, each art's own number for a moved family's state"


def megaman_animations(family):
    """legit.json's bn4 megaman_animations: {BN4's animation of MegaMan: BN6's} for a moved attack family (its number in BN6's
    grown attack families), the numbers its recipe's immediates give his state's stores"""
    return {int(r['bn4'], 0): int(r['bn6'], 0) for r in bn4_rule('megaman_animations').get('rows', []) if int(r['family'], 0) == family}


def megaman_animation(d, fa, fb):
    """legit.json's bn4 megaman_animations: MegaMan's animation's number (his object's +0x10 and +0x11, his sprite state's
    +0x90) where his CurAction is a moved attack family's in both and BN4's number is the one the family's rows give BN6's
    for: each art's own number of one animation. True where the difference is that alone (the word at +0x10 holds his panel
    above: compared as ever)"""
    if not (d.part == 'obj' and isinstance(d.role, tuple) and d.role[:2] == MEGAMAN and d.off in (ANIM_SET, ANIM_SET_NOW, ANIM)):
        return False
    oa = next((o for o in fa.fr['objs'] if o.role == d.role), None)
    ob = next((o for o in fb.fr['objs'] if o.role == d.role), None)
    # (BN4's record as traced: its CurAction BN4's family, BN6's the unit's number)
    if oa is None or ob is None or moved_families().get(oa.o8(OBJ_ACTION)) != ob.o8(OBJ_ACTION):
        return False
    rows = megaman_animations(ob.o8(OBJ_ACTION))
    va, vb = raw_int(d.a), raw_int(d.b)
    if not rows or not isinstance(va, int) or not isinstance(vb, int):
        return False
    if d.off == ANIM_SET and max(va, vb) > 0xFF:   # (the word read whole: the animation asked for, the one run, his panel)
        if va >> 16 != vb >> 16:
            return False
        a0, b0, a1, b1 = va & 0xFF, vb & 0xFF, va >> 8 & 0xFF, vb >> 8 & 0xFF
        return rows.get(a0) == b0 and (a1 == b1 or rows.get(a1) == b1)
    return rows.get(va) == vb


INTERRUPTED_ATTACK = "MegaMan's attack's flag 0x400000 after a hit ended his attack, which BN4's struck state leaves"


def interrupted_attack(d, fa, fb):
    """legit.json's bn4 interrupted_attack: his collision flags' 0x400000, which an attack's state sets as it begins and its end
    clears, where a hit ended the attack instead: BN4's struck state's end clears 0x400 alone and leaves it, BN6's clears both.
    True where the difference is that bit alone, BN4's holding it and BN6's not, while his CurAction is a generic state's in
    both (BN4's 6 or under, BN6's 8 or under): in an attack's state the flag is compared as ever"""
    rule = bn4_rule('interrupted_attack')
    if not (rule and d.part == 'coll' and isinstance(d.role, tuple) and d.role[:2] == MEGAMAN and d.off == COLL_FLAGS6):
        return False
    va, vb, bit = raw_int(d.a), raw_int(d.b), int(rule['bit'], 0)
    if not isinstance(va, int) or not isinstance(vb, int) or va ^ vb != bit or not va & bit:
        return False
    oa = next((o for o in fa.fr['objs'] if o.role == d.role), None)
    ob = next((o for o in fb.fr['objs'] if o.role == d.role), None)
    return oa is not None and ob is not None and oa.o8(OBJ_ACTION) <= 6 and ob.o8(OBJ_ACTION) <= 8


ANGER4, ANGER6 = 0x2E, 0x34   # (his anger's frames: bn4_battle.h BN4_AI_ANGER, bn6_forms.h BN6_AI_ANGER)


def bn6_anger(d, fa, fb):
    """legit.json's bn4 bn6_anger: MegaMan angered by BN6's rule alone, a hit of 300 or more (BN6 0x0801430E: its final
    damage / 2 at least 150 sets his struck word's 0x200, then 0x08014362 600 frames of anger), where BN4's sets it by his
    struck frames alone (0x0800C552): while BN6's anger counts and BN4's does not, its timer, his collision flags' bits
    the rule names and his sprite state's byte it names; True where d is one"""
    rule = bn4_rule('bn6_anger')
    if not rule or not isinstance(d.role, tuple) or d.role[:2] != ('T1', MEGAMAN_ID):
        return False
    oa, ob = fa.by_role.get(d.role), fb.by_role.get(d.role)
    if oa is None or ob is None or oa.ai is None or ob.ai is None or u16(oa.ai, ANGER4) or not u16(ob.ai, ANGER6):
        return False
    if d.part == 'ai':
        return ANGER6 <= d.off < ANGER6 + 2
    if d.part == 'obj':
        return d.off in [int(x, 0) for x in rule['obj']]
    if d.part == 'coll' and ob.coll is not None and oa.coll is not None:
        k = int(rule['coll_flags'], 0)
        bits = int(rule['bits'], 0)
        va, vb = u32(oa.coll, k), u32(ob.coll, k)
        return k <= d.off < k + 4 and (va ^ vb) & ~bits == 0
    return False


def own_animation(d, fa, fb):
    """legit.json's bn4 allowed, MegaMan's own art's animation: his sprite's count (+0x91) and its last frame's bit (+0x92's
    0x80) where each game's are what its own art gives at the same place in the same animation (the frames run of it the
    same in both, by art_place): BN4's art and BN6's cut one animation into other frames (walla_v1's struck, his
    animation 1: BN4's 4,2,2,2,2,2,4,4,2, BN6's 4,2,2,2,2,4,5,3, 24 frames each). True where it is that alone"""
    if not (d.part == 'obj' and isinstance(d.role, tuple) and d.role[:2] == MEGAMAN and d.off in (SPRITE_COUNT, ANIM_FLAGS)):
        return False
    roms = getattr(fa.canon, 'roms', {})
    oa = next((o for o in fa.fr['objs'] if o.role == d.role), None)
    ob = next((o for o in fb.fr['objs'] if o.role == d.role), None)
    pa = art_place(oa, roms.get(4, b'')) if oa else None
    pb = art_place(ob, roms.get(6, b'')) if ob else None
    # (the same animation: the same number, or, where his state is a moved family's and BN4's number is one of its rows, the
    # number the row gives BN6's, megaman_animations: there BN4's own number in BN6's art is another animation)
    rows = megaman_animations(ob.o8(OBJ_ACTION)) if ob else {}
    same = pa is not None and pb is not None and (rows[pa[0]] == pb[0] if pa[0] in rows else pa[0] == pb[0])
    if not same or pa[1] != pb[1]:
        return False
    if d.off == SPRITE_COUNT:
        return True
    return d.a ^ d.b == ANIM_LAST and bool(d.a & ANIM_LAST) == pa[2] and bool(d.b & ANIM_LAST) == pb[2]


MEGAMAN_ART = {4: 0x08214000, 6: 0x081D8000}   # (each game's MegaMan's battle sprite, list 0's first: legit.json's bn4 engine_megaman_art)


def engine_megaman_art(d, fa, fb):
    """legit.json's bn4 engine_megaman_art: a moved object of the family's drawn with each engine's own MegaMan (its art,
    +0xA8, BN4's 0x08214004 and BN6's 0x081D8004: tools/xrecipe_bn4.py ENGINE_SPRITES, VideoMan's third kind 0x88), its
    frame's record and the pointers into that art (+0xA8 to +0xBB) read as its place in its animation (art_place): True
    where both are at the same animation and the same frames run of it"""
    if not bn4_rule('engine_megaman_art') or not (d.part == 'obj' and isinstance(d.role, tuple) and d.role[0] == 'T3' and
                                                   ANIM_ART <= d.off < 0xBC):
        return False
    roms = getattr(fa.canon, 'roms', {})
    oa, ob = fa.by_role.get(d.role), fb.by_role.get(d.role)
    if oa is None or ob is None or oa.o32(ANIM_ART) != MEGAMAN_ART[4] + 4 or ob.o32(ANIM_ART) != MEGAMAN_ART[6] + 4:
        return False
    pa, pb = art_place(oa, roms.get(4, b'')), art_place(ob, roms.get(6, b''))
    return pa is not None and pb is not None and pa[:2] == pb[:2]


SHADER, SHADER_ON, PARALYSED, COLL_FLAGS6 = 0x96, 0x3FF, 0x800, 0x3C   # (legit.json's bn4 clocks, the paralysis's flash)


def paralysis_flash(d, fa, fb):
    """legit.json's bn4 clocks, the paralysis's flash: a first-kind object's colour shader (its sprite +6, u16) is 0x3FF
    while its collision flags hold 0x800 (a state's clock, the battle's offset) and its battle timer's bit 1 is set (the
    timer's), else 0, in both games (BN4 0x08010408, BN6 0x080168C8): True where BN4's at t and BN6's at t + 1 are each
    that, by BN6's flags of t + 1 and each game's own timer"""
    if not (d.part == 'obj' and d.off in (SHADER, SHADER + 1) and isinstance(d.role, tuple) and d.role[0] == 'T1'):
        return False
    oa = next((o for o in fa.fr['objs'] if o.role == d.role), None)
    ob = next((o for o in fb.fr['objs'] if o.role == d.role), None)
    if oa is None or ob is None or ob.coll is None:
        return False
    gate = int.from_bytes(bytes(ob.coll[COLL_FLAGS6:COLL_FLAGS6 + 4]), 'little') & PARALYSED
    want = lambda t: SHADER_ON if gate and t & 2 else 0
    return oa.o16(SHADER) == want(fa.fr['t']) and ob.o16(SHADER) == want(fb.fr['t'])


HELD, HOLD_TIMER, HOLD_COLOUR = 0x4000, 0x22, 0xFFFF


def hold_flash(d, fa, fb):
    """Only BN6 flashes MegaMan while held (0x0801690A). Compare both games' flags and hold timers as usual,
    and allow the shader difference only when both report the same hold and BN6's own timer selects white."""
    if not (d.part == 'obj' and d.off in (SHADER, SHADER + 1) and isinstance(d.role, tuple) and d.role[:2] == ('T1', MEGAMAN_ID)):
        return False
    oa, ob = fa.by_role.get(d.role), fb.by_role.get(d.role)
    if oa is None or ob is None or oa.coll is None or ob.coll is None:
        return False
    return (u32(oa.coll, COLL_FLAGS6) & u32(ob.coll, COLL_FLAGS6) & HELD != 0 and
            u16(oa.coll, HOLD_TIMER) == u16(ob.coll, HOLD_TIMER) != 0 and
            fb.fr['t'] & 2 != 0 and oa.o16(SHADER) == 0 and ob.o16(SHADER) == HOLD_COLOUR)


LOCKED, GLOW_PERIOD, GLOW_SHIFT = 0x08, 0x20, 5   # (legit.json's bn4 lockout_glow)


def lockout_glow(d, fa, fb):
    """legit.json's bn4 lockout_glow: a first-kind object's colour shader (its sprite +6, u16; MegaMan's +0x96) while its
    collision flags hold 8 (his lock-out's, set by BN4's 0x0800B018 and BN6's twin 0x0800EAFA: GutsSoul's rapid buster's state
    0) and its CurAction is not 0: twin routines (BN4 0x080103BC, BN6's at 0x0801687C) set it from the battle timer's low five
    bits through the same table of 32 bytes (BN4's 0x080103E8, BN6's 0x080168A8: 0, 2, ... 0x1E, 0x1E, ... 0, twice the
    nearer end) shifted by 5, else 0, before the object's state steps: BN4's at t and BN6's at t + 1 each that, by its own
    game's flags and CurAction of the frame before and its own timer"""
    # (its word +0x94 read whole where the trace reads it as a pointer's look: its low half the same in both)
    if not (d.part == 'obj' and d.off in (SHADER - 2, SHADER, SHADER + 1) and isinstance(d.role, tuple) and d.role[0] == 'T1'):
        return False
    oa = next((o for o in fa.fr['objs'] if o.role == d.role), None)
    ob = next((o for o in fb.fr['objs'] if o.role == d.role), None)
    if oa is None or ob is None or ob.coll is None or (d.off == SHADER - 2 and oa.o16(SHADER - 2) != ob.o16(SHADER - 2)):
        return False
    def want(f):
        # (each game's glow runs before its state's step: its object's flags and CurAction as the frame before left them)
        before = next((x for x in f.trace['frames'] if x['t'] == f.fr['t'] - 1), None)
        o = next((x for x in before['objs'] if x.role == d.role), None) if before else None
        if o is None or o.coll is None or not int.from_bytes(bytes(o.coll[COLL_FLAGS6:COLL_FLAGS6 + 4]), 'little') & LOCKED or \
                not o.rec[NODE + OBJ_ACTION]:
            return 0
        t = f.fr['t'] % GLOW_PERIOD
        return 2 * min(t, GLOW_PERIOD - 1 - t) << GLOW_SHIFT
    return oa.o16(SHADER) == want(fa) and ob.o16(SHADER) == want(fb)


SHOT, SHOT_KIND, SHOT_ROW = 0x00, 0x04, 0x4C   # (legit.json's bn4 shot_row: the third kind's buster shot, its kind, its row)
SHOT_ROWS = {4: (0x080CD2A8, 9), 6: (0x080C64E8, 12)}   # (each game's table of the shots' kinds: its place, a row's bytes)
SHOT_ROW_BYTES = 9
ROM4 = {}


def shot_row(d, fa, fb):
    """legit.json's bn4 shot_row: a buster shot's (the third kind's 0, each engine's own: BN4's spawner 0x080CD45A, BN6's twin
    0x080C686E) +0x4C, its kind's row (its +4) in its own game's table of the shots' kinds, BN4's rows of 9 bytes at 0x080CD2A8
    (0x080CD354-0x080CD360), BN6's of 12 at 0x080C64E8: True where each is its game's row of the same kind and the two rows
    hold the same 9 bytes"""
    if not (d.part == 'obj' and isinstance(d.role, tuple) and d.role[:2] == ('T3', SHOT) and SHOT_ROW <= d.off < SHOT_ROW + 4):
        return False
    oa, ob = fa.by_role.get(d.role), fb.by_role.get(d.role)
    if oa is None or ob is None or oa.o8(SHOT_KIND) != ob.o8(SHOT_KIND):
        return False
    k, rows = oa.o8(SHOT_KIND), []
    if not ROM4:
        with open(os.path.join(ROOT, '.build', 'xdiff', 'rom', 'bn4.gba'), 'rb') as f:
            ROM4[4] = f.read()
        with open(os.path.join(ROOT, '.build', 'xdiff', 'rom', 'bn6.gba'), 'rb') as f:
            ROM4[6] = f.read()
    for g, o in ((4, oa), (6, ob)):
        base, size = SHOT_ROWS[g]
        if o.o32(SHOT_ROW) != base + size * k:
            return False
        at = base + size * k - 0x08000000
        rows.append(ROM4[g][at:at + SHOT_ROW_BYTES])
    return rows[0] == rows[1]


SPARK, SPARK_SPRITE = 0x04, (0x80, 0xBB)   # (the fourth kind's hit spark and its sprite state: legit.json's bn4 allowed)
SPARKS_SEEN = set()   # (the sparks in play in both games at a frame compared before: compare keeps it)


def is_spark(role):
    return isinstance(role, tuple) and role[0] == 'T4' and role[1] == SPARK


def spark_own(d):
    """legit.json's bn4 allowed, the hit's spark: each engine's own effect, its sprite state and its life (how long its own
    art's animation runs); its place, its spawn and everything else of it compared as ever"""
    if not is_spark(d.role):
        return False
    # (its end, the frame one game's animation ends: its update's +0 0x02 cleared and its state 8, the delete)
    end = d.part == 'obj' and ((d.off == 0x08 and 8 in (d.a, d.b)) or (d.off == 0x00 and isinstance(d.a, int) and d.a ^ d.b == 0x02))
    # (in play in one game alone only once both had it in play: its life's end, never a spawn one game lacks)
    return (d.part == 'obj' and SPARK_SPRITE[0] <= d.off <= SPARK_SPRITE[1]) or (d.part == 'in play' and d.role in SPARKS_SEEN) or end


# Full Synchro's aura, the first kind's 0x5E in both games, each engine's own object (legit.json's bn4 allowed, Full
# Synchro's aura): BN6's spawn sets its +0's 0x04 where BN4's does not (0x080C64A0-0x080C64A6), the spawn's r4 at its +4 to +7
# is each caller's leftover (BN4 0x0800D9C8, BN6 0x080139F0: neither sets r4), and its sprite state is its own art's; the word
# of MegaMan's AI data that keeps it, its place at its +0x64, is BN4's +0x60 and BN6's +0x5C (bn4_battle.h BN4_AI_SYNCHRO,
# bn6_ai.h BN6_AI_SYNCHRO), each the other's 0 there. Not laid out by the trace (src/dev/xdiff_bn4_trace.c ai_segs): BN4's
# unmapped words fill BN6's spare whole, and its +0x5C would spill onto BN6's own fields
SYNCHRO_AURA, AURA_FLAG, AURA_LEFTOVER, AURA_PLACE, AI_SYNCHRO = 0x5E, 0x04, (0x04, 0x07), 0x64, {4: 0x60, 6: 0x5C}


def is_aura(frame, name):
    """the object of that role name in that frame is Full Synchro's aura"""
    return any(o.kind == 'T1' and role_name(o.role) == name and o.o8(OBJ_TYPE) == SYNCHRO_AURA for o in frame.fr['objs'])


def aura_place(v, game):
    """a value read as a pointer to the word of MegaMan's AI data that keeps the aura, in that game's place"""
    return isinstance(v, tuple) and len(v) == 3 and v[1] == 'ai' and v[2] == AI_SYNCHRO[game] and \
        isinstance(v[0], str) and v[0].startswith(f'T1:{MEGAMAN_ID:#x}#')


def synchro_aura(d, fa, fb):
    """legit.json's bn4 allowed, Full Synchro's aura: a difference of the aura's own (an object of the first kind's 0x5E in
    both frames) in its +0's 0x04 bit in BN6's direction, its +4 to +7, its place or its sprite state; or MegaMan's AI data's
    word that keeps it, each game's own, the other's 0; True where so"""
    if not isinstance(d.role, tuple) or d.role[0] != 'T1':
        return False
    if d.part == 'ai' and d.role[1] == MEGAMAN_ID and d.off in AI_SYNCHRO.values():
        own, other = (d.a, d.b) if d.off == AI_SYNCHRO[4] else (d.b, d.a)
        frame = fa if d.off == AI_SYNCHRO[4] else fb
        return isinstance(own, tuple) and own[1:] == ('obj', 0) and is_aura(frame, own[0]) and other == ('raw', 0)
    if d.part != 'obj':
        return False
    oa, ob = fa.by_role.get(d.role), fb.by_role.get(d.role)
    if oa is None or ob is None or oa.o8(OBJ_TYPE) != SYNCHRO_AURA or ob.o8(OBJ_TYPE) != SYNCHRO_AURA:
        return False
    if d.off == 0x00:
        return isinstance(d.a, int) and isinstance(d.b, int) and d.a ^ d.b == AURA_FLAG and bool(d.b & AURA_FLAG)
    if d.off == AURA_PLACE:
        return aura_place(d.a, 4) and aura_place(d.b, 6)
    return AURA_LEFTOVER[0] <= d.off <= AURA_LEFTOVER[1] or SPRITE['T1'] <= d.off < SIZE['T1'] - NODE


def blind_mark_as_bn6(rec, a, fa, b, fb):
    """BN4's native blindness icon as BN6 draws it. Require reciprocal host pointers, a live timer
    on the same actor and the native graphics in each game. Keep the timer and animation compared."""
    if a.o8(4) != 1 or b.o8(4) != 1:
        return
    rule = bn4_rule('blind_mark')
    if not rule:
        return
    hosts = []
    for mark, frame, offset in ((a, fa, 0x70), (b, fb, 0x4C)):
        # The BN4 trace already puts the blindness count at BN6_COLL_BLIND and the mark at +0x4C.
        host = next((o for o in frame.fr['objs'] if o.kind == 'T1' and o.coll and
                     u32(o.coll, 0x4C) == mark.addr and o.o32(0x54) + offset == mark.o32(0x64)), None)
        if host is None or not u16(host.coll, 0x20):
            return
        hosts.append(host)
        native = rule[f'bn{frame.game}']
        if mark.o32(0x60) != int(native['table'], 0) or mark.o32(0x98) != int(native['sprite'], 0):
            return
    if hosts[0].role != hosts[1].role or a.o16(0x12) or b.o16(0x12) != hosts[1].o16(0x12):
        return
    # BN4 keeps the height separately. BN6 includes it in the sprite position.
    rec[NODE + 0x12:NODE + 0x14] = b.o16(0x12).to_bytes(2, 'little')
    rec[NODE + 0x8E:NODE + 0x90] = ((a.o16(0x8E) + a.o16(0x3E)) & 0xFFFF).to_bytes(2, 'little')
    rec[NODE + 0x3E:NODE + 0x40] = bytes(2)
    for off in (0x60, 0x64):
        rec[NODE + off:NODE + off + 4] = b.o32(off).to_bytes(4, 'little')
    for off in (0x98, 0x9C, 0xA0, 0xA4):
        # The frame data at +0xA0 follows another 0x40 bytes in BN6. Compare every frame offset.
        pointer = b.o32(0x98) + a.o32(off) - a.o32(0x98) + (0x40 if off == 0xA0 else 0)
        rec[NODE + off:NODE + off + 4] = (pointer & 0xFFFFFFFF).to_bytes(4, 'little')
    # Both records now hold BN6 addresses. Compare them byte for byte instead of interpreting them
    # a second time, under BN4's memory layout on the left.
    return tuple(NODE + off for off in (0x60, 0x64, 0x98, 0x9C, 0xA0, 0xA4))


def frame_diffs(fa, fb, fbt=None):
    """each difference of one frame: the objects by role, the RNG words, the songs, the run order, the panels"""
    t, out = fa.fr['t'], []
    ra, rb = {o.role: o for o in fa.fr['objs']}, {o.role: o for o in fb.fr['objs']}
    for role in sorted(set(ra) | set(rb), key=role_name):
        oa, ob = ra.get(role), rb.get(role)
        if oa is None or ob is None:
            out.append(Diff(t, role, 'in play', 0, oa is not None, ob is not None))
            continue
        # (from its node's +8: its links compared as the run order; BN4's numbers as BN6's only against BN6's)
        fams = getattr(fa.canon, 'fams', None) if fb.game == 6 else None
        na = named(fa.canon, fa.game, oa, fams, fa.fr.get('reserved', ()), fa.fr.get('blinked', ()))
        nb = named(fb.canon, fb.game, ob)
        mark = ()
        if fb.game == 6 and oa.kind == ob.kind == 'T4' and oa.o8(OBJ_TYPE) == ob.o8(OBJ_TYPE) == 6:
            mark = blind_mark_as_bn6(na, oa, fa, ob, fb) or ()
        found = []
        # (a sprite state that is the slot's last occupant's in either game, its object spawned and no sprite set up since:
        # no state of the object's, compared from its sprite's set-up on, as xdiff_snap.obj_cells reads BN5's: leftovers)
        if getattr(oa, 'leftover', False) != getattr(ob, 'leftover', False):
            found.append(('obj', SPRITE[oa.kind], 'no sprite set up' if oa.leftover else 'its sprite set up',
                          'no sprite set up' if ob.leftover else 'its sprite set up'))
        if getattr(oa, 'leftover', False) or getattr(ob, 'leftover', False):
            na, nb = na[:SPRITE[oa.kind] + NODE], nb[:SPRITE[oa.kind] + NODE]
        # (its +8 word read as bytes: its state, CurAction and two sub-states, never a pointer, which KendoMan's 04 0D 10 08 looks
        # like, an address in a block BN4's ROM moved: kendoman_v1 at t998)
        found += [(p, off - NODE, a, b) for p, off, a, b in cells(fa, fb, 'obj', na, nb, 8, (NODE + 8, *mark))
                  # (a support object's +0x3C read as BN6's spawner's address, support_object_as_bn6: the same number)
                  if not (off - NODE == OBJ_SPAWN_R3 and oa.kind == 'T4' and isinstance(a, tuple) and isinstance(b, tuple)
                          and a[1:] == b[1:] and a[1] in getattr(fa.canon, 'spawner_read', ()))]
        alliance = getattr(fa.canon, 'alliance', None) if fb.game == 6 else None
        before = getattr(fa, 'before', {}).get(role)   # (its record at the frame before: a move's old panel)
        ca = coll_as_bn6(oa.coll, alliance, role, before.coll if before else None) if alliance and oa.coll is not None else oa.coll
        if fb.game == 6 and oa.kind == 'T3' and ca is not None and na[NODE + OBJ_DAMAGE_KIND] != oa.rec[NODE + OBJ_DAMAGE_KIND] and \
                ca[COLL_DAMAGE_KIND] == oa.rec[NODE + OBJ_DAMAGE_KIND]:
            # (its collision data's copy of the object's +0x2E, the set-up's: BN6 0x08019FD8-0x08019FDA, BN4 0x080129C6-0x080129C8)
            ca = bytearray(ca)
            ca[COLL_DAMAGE_KIND] = na[NODE + OBJ_DAMAGE_KIND]
        aa = megaman_chip_as_bn6(oa.ai, fa.canon) if fb.game == 6 and isinstance(role, tuple) and role[:2] == ('T1', MEGAMAN_ID) else oa.ai
        if aa is not oa.ai:   # (his misc state's phase while a unit's wrapper waits)
            aa = megaman_wait_as_bn6(aa, oa.rec)
        him = isinstance(role, tuple) and role[:2] == ('T1', MEGAMAN_ID)
        for part, xa, xb in (('ai', aa, ob.ai), ('coll', ca, ob.coll)):
            if (xa is None) != (xb is None):
                found.append((part, 0, xa is not None, xb is not None))
            elif xa is not None:
                found += cells(fa, fb, part, xa, xb, numbers=AI_NUMBER_WORDS if him and part == 'ai' else ())
        out += [Diff(t, role, part, off, a, b) for part, off, a, b in found]
    if fa.fr['rng'] != fb.fr['rng'] and not replayed_world(fa, fb):
        out.append(Diff(t, 'battle', 'rng', 0, fa.fr['rng'], fb.fr['rng']))
    # (the family's own draws, each given BN4's: one BN6 made with none of BN4's to give it, or none of its code's place, is
    # the family's difference, never the world's)
    for e in fb.fr['events'] if fb.game == 6 and fa.game == 4 else ():
        if e.kind == DRAW and e.family and e.flags & (UNMATCHED | UNMAPPED):
            out.append(Diff(t, FAMILY_DRAWS, 'draw', 0, None, f'{e.family:#x} drawn as it is'))
    sd = sounds_diff(fa, fb, fbt, t)   # (each by its clock: legit.json's bn4 sounds; the family's where its code played one)
    if sd:
        out.append(Diff(t, FAMILY_SOUNDS if fb.game == 6 and fa.game == 4 and family_sounds(fa, fb, sd) else 'battle', 'sounds', 0,
                        sd[0], sd[1]))
    oa, ob = [fa.ptr(x) for x in fa.fr['order']], [fb.ptr(x) for x in fb.fr['order']]
    if fb.game == 6 and fa.game == 4:   # (BN6's MegaMan's companion, BN6's alone: legit.json's bn4 allowed)
        ob = [x for x in ob if not (isinstance(x, tuple) and x[0] in companions(fb))]
        # (a hit's spark in play in one game alone, its own art's life: legit.json's bn4 allowed, the hit's spark)
        ra = {role_name(o.role) for o in fa.fr['objs'] if is_spark(o.role) and o.role in SPARKS_SEEN}
        rb = {role_name(o.role) for o in fb.fr['objs'] if is_spark(o.role) and o.role in SPARKS_SEEN}
        oa = [x for x in oa if not (isinstance(x, tuple) and x[0] in ra - rb)]
        ob = [x for x in ob if not (isinstance(x, tuple) and x[0] in rb - ra)]
    if oa != ob:
        out.append(Diff(t, 'battle', 'run order', 0, oa, ob))
    # (MegaMan's pending form: BN4's AI data +0x10 at the player block's pending record +0, BN6_CROSS_PENDING's form, by
    # src/dev/xdiff_bn4_trace.c's XD4_PENDING; the record's other bytes BN6's own)
    pa, pb = fa.fr.get('player', b''), fb.fr.get('player', b'')
    if fa.game == 4 and pa and pb and pa[PLAYER_PENDING] != pb[PLAYER_PENDING]:
        out.append(Diff(t, 'player', 'pending form', 0, pa[PLAYER_PENDING], pb[PLAYER_PENDING]))
    tabs = getattr(fa.canon, 'panels', None) if fb.game == 6 else None
    for i, (pa, pb) in enumerate(zip(fa.fr['panels'], fb.fr['panels'])):
        pa = panel_as_bn6(i, pa, tabs, fa.fr['panels'], fa.trace['frames'][0]['panels']) if tabs else pa
        out += [Diff(t, f'panel {i % 8},{i // 8}', part, off, a, b) for part, off, a, b in cells(fa, fb, 'panel', pa, pb)]
    return out


def said(d, tb):
    """a difference as a line, each side by its game"""
    fmt = lambda v: f'{v:#x}' if isinstance(v, int) and not isinstance(v, bool) else str(v)
    who = role_name(d.role) if isinstance(d.role, tuple) else d.role
    return f't{d.t} {who} {d.part}+{d.off:#04x}: BN4 {fmt(d.a)} | BN{tb["game"]} {fmt(d.b)}'


def family_roles(trace, canon):
    """the roles of a BN4 family moved into BN6's engine (canon.fams: their enemies by BN6's ids) and of the objects their
    code spawned (a spawn event whose chain passed through the family's code, xdiff_events.h's family): the family's own
    records, whose differences fail the spec where the world's (MegaMan, the engine, the RNG, the panels) stop it"""
    ids = {v for f in getattr(canon, 'fams', ()) for v in f['ids'].values()}
    out = set()
    for fr in trace['frames']:
        by_addr = {o.addr: o for o in fr['objs']}
        for o in fr['objs']:
            if o.kind == 'T1' and isinstance(o.role, tuple) and o.role[1] in ids:
                out.add(o.role)
        for e in fr['events']:
            if e.kind == SPAWN and e.family and e.object in by_addr:
                out.add(by_addr[e.object].role)
    return out


# Both RNG words against BN6's where BN6's draws are replayed from BN4's: BN6 steps them three times a frame (its main
# loop's 0x080050FC and 0x08005100 and 0x0800031C: bn6.h BN6_RNG_PRIMARY and BN6_RNG_SECONDARY; 1473 each in billy_v1's
# 1200 fight frames, from 0x08005101, 0x08005105 and 0x08000321) and BN4 never does (its 177 draws there none of a
# frame's own: its callers' counts 42, 42, 30, 30, 15, 15, 2, 1), so the words part at the fight's first frame and stay
# apart whatever either battle does; with the replay every draw of the family's code reads BN4's word (its own draws
# compared one by one, below), so the words are read only there
FAMILY_DRAWS = "the family's draws"   # (the role of a draw of the family's that the replay could not give BN4's word)


def replayed_world(fa, fb):
    """whether BN6's battle here replays its draws from BN4's (its trace's draw events marked so), the words left uncompared"""
    return fa.game == 4 and fb.game == 6 and any(e.kind == DRAW and e.flags & (REPLAYED | UNMATCHED | UNMAPPED)
                                                 for fr in fb.trace['frames'][:64] for e in fr['events'])


def bn4_renderer(fa, fb, fam, last):
    """the family's renderer places read as its own, as BN5's are (legit.json, maps, renderer; tools/xdiff_masks.py
    renderer_ranks, whose reading this is with the family's roles given): the renderer hands each object it draws its tile
    place (its sprite state's +0x08) and palette slot (+0x15's high nibble) from running counts over all it draws before
    it, so what else each game draws (MegaMan's own art, BN6's thunder's own art, BN6's opening effect) moves the numbers:
    a family object drawn this frame reads its rank among those the family's drawn objects take, in the order they ran;
    one not drawn keeps its last rank where its place stayed; one never drawn none. Into each object's `over`. A hit's
    spark takes no rank (legit.json's bn4 spark_ranks): its life is its own art's (legit.json's bn4 allowed, the hit's spark),
    so one drawn in one game alone would move the ranks of the family's drawn after it. The world's natives (is_native: each
    engine's own objects of the third and fourth kinds, the wind's gust) are ranked so among themselves"""
    held = {(o['kind'], int(o['type'], 0)) for o in bn4_rule('navi_opening_art').get('objects', [])}
    for f in (fa, fb):
        # (a Navi's object navi_opening_art holds to the fight's frames ranked among its own kind apart: the rest of the
        # family runs a fight frame behind in BN6, so a rank counted over both mixes the two clocks; VideoMan's recorders
        # behind his afterimage, videoman_v1 at t432)
        own = [o for o in f.fr['objs'] if o.role in fam]
        apart = [o for o in own if isinstance(o.role, tuple) and len(o.role) > 1 and (o.role[0], o.role[1]) in held]
        # (... and one drawn with each engine's own MegaMan, whose art takes its tiles and palettes as each engine's MegaMan
        # does: legit.json's bn4 engine_megaman_art, VideoMan's third kind 0x88 shifting his 0x02's palette slot at t1008)
        mm = [o for o in own if o not in apart and o.kind in SPRITE and o.kind != 'T4' and
              o.o32(SPRITE[o.kind] + 0x18) == MEGAMAN_ART.get(f.game, 0) + 4] if bn4_rule('engine_megaman_art') else []
        # Debris uses each engine's rock art (legit.json's "the rock's debris"). It shares the falling rock's palette
        # only in Red Sun. Counting it among the moved objects would shift the next palette rank in Gregar (gaia_v3).
        debris = [o for o in own if isinstance(o.role, tuple) and o.role[:2] == ('T4', 9)]
        for group in ([o for o in own if o not in apart and o not in mm and o not in debris], apart, mm, debris,
                      [o for o in f.fr['objs'] if is_native(o, fam, f.game)]):
            ranks_into(f, group, last)


def chip_spec():
    """whether the spec's subject is MegaMan (a chip's spec): there a moved object that is not the foe's family's is a chip
    unit's (src/emu/xchips_bn4.c), which BN4's own battle runs as its own object of that type, a native there: ranked with
    the natives in both games, so its renderer places meet"""
    return 'megaman' in SPEC_SUBJECT


CHARGE_GLOW = {4: 0x05, 6: 0x08}   # (MegaMan's buster's charge glow, the fourth kind's: BN4's spawned at 0x0800BDA2 into his AI +0x58,
                                   # BN6's at 0x080173CE)


def is_native(o, fam, game=6):
    """an object of the world each engine runs as its own and draws from its own art, ranked among its kind by bn4_renderer:
    the third or fourth kind, not moved (but a chip unit's in a chip's spec: chip_spec), not the family's, not a hit's spark
    (its life its own art's), not MegaMan's buster's charge glow (each engine's own, from its own frame of his charge:
    CHARGE_GLOW, BN6's the fourth kind's 0x08 in both games' traces as before)"""
    return o.role not in fam and o.kind in ('T3', 'T4') and (not o.moved or chip_spec()) and not is_spark(o.role) and \
        not (o.kind == 'T4' and o.o8(OBJ_TYPE) in (CHARGE_GLOW[6], CHARGE_GLOW.get(game, CHARGE_GLOW[6])))


BORROWED_TILES = {}   # (legit.json's bn4 borrowed_tiles: its fourth-kind types, filled at the first read)


def borrows_tiles(o):
    """an object of the types legit.json's bn4 borrowed_tiles names whose sprite draws on another's tiles (its +3 bit 0 clear):
    no rank (ranks_into), its places no place in both games"""
    if not BORROWED_TILES:
        BORROWED_TILES.update({int(k, 0): v for k, v in bn4_rule('borrowed_tiles').get('T4', {}).items()} or {-1: None})
    return isinstance(o.role, tuple) and o.role[0] == 'T4' and o.role[1] in BORROWED_TILES and \
        not o.rec[SPRITE[o.kind] + NODE + 3] & 1


def ranks_into(f, own, last):
    """one group's renderer places as their ranks among the group's drawn objects this frame (bn4_renderer), into `over`"""
    drawn = [o for o in own if o.o8(0) & 2 and o.rec[SPRITE[o.kind] + NODE + 3] & 2 and u32(o.rec, SPRITE[o.kind] + NODE + CACHE)
             and not is_spark(o.role) and not borrows_tiles(o)]
    run = {}
    for n, a in enumerate(f.fr['order']):
        for o in drawn:
            if o.addr - NODE <= a < o.addr - NODE + SIZE[o.kind]:
                run.setdefault(o.role, n)
    drawn.sort(key=lambda o: (run.get(o.role, len(f.fr['order'])), o.kind, o.slot))
    for k in (0, 1):
        taken = []
        for o in drawn:
            if places(o)[k] not in taken and not (k and places(o)[k] == NO_PALETTE):
                taken.append(places(o)[k])
        for o in own:
            raw, key, rank, sp = places(o)[k], (f.game, o.role, k), None, SPRITE[o.kind] + NODE
            if k and raw == NO_PALETTE:
                continue
            if o in drawn:
                rank = taken.index(raw)
                last[key] = (raw, rank)
            elif key in last and (last[key][0] == raw or k):
                # (... or, its palette slot, not drawn this frame and moved since it was: kept at its last rank, each renderer
                # leaving an undrawn one's word as it falls, VideoMan's blinking third kind 0x02 at t1008)
                rank = last[key][1]
            elif key not in last:
                raw = NO_PALETTE if k else NO_PLACE
            if k:
                o.over[sp + 0x15] = (rank if rank is not None else raw) << 4 | o.rec[sp + 0x15] & 0xF
            else:
                v = rank if rank is not None else raw if raw == NO_PLACE else 0x8000 | raw
                o.over[sp + 8], o.over[sp + 9] = v & 0xFF, v >> 8


def unexplained(fa, fb, ta, tb, used, fbt=None):
    """a frame's differences no BN4_LACKS mask explains (the masks applied counted into used)"""
    diffs = frame_diffs(fa, fb, fbt)
    for d in diffs:
        d.mask = lacks(d, ta, tb)
        if d.mask:
            used[d.mask] = used.get(d.mask, 0) + 1
    return [d for d in diffs if not d.mask]


def allowed_lag(spec):
    """the fight frames BN6's whole battle runs behind BN4's: the spec's "lag", only where legit.json's bn4 allowed names
    exactly that lag for the battle (its reason and both games' code paths there: BN6's engine runs no state while the
    opening is paused, BN4's does); 0 none. Every record of BN6's battle is compared at t + lag against BN4's at t, never a
    field or a role apart; any other lag is refused"""
    lag = spec.get('lag', 0)
    if not lag:
        return 0
    ok = [a for a in bn4_allowed() if a.get('whose') == 'battle' and a.get('lag') == lag]
    if not ok:
        raise SystemExit(f'lag {lag}: no allowed difference of tests/xdiff/legit.json (bn4) names it')
    return lag


def alignments(spec):
    """legit.json's bn4 align as the spec's poke= items (src/dev/xdiff_spec.c), for a BN4 spec against BN6's alone (the
    harness's, spec_text: BN4's side and BN5's specs never): each a movs r0,#imm8 of BN6's own code by its name in
    src/emu/bn6*.h, BN6's ROM (.build/xdiff/rom) checked to hold `was` there, its immediate `was`'s plus `frames`, written
    into BN6's copy before the spec's own pokes (so a mutation's of the same place is the one that stands). BN6's opening a
    frame longer is its first blink step's (BN6_APPEAR_BLINK_FIRST), the appear queue's first object's: the queue blinks its
    objects one after another, so a spec of more than one foe is refused rather than aligned wrong"""
    rows = bn4_rules().get('align', [])
    if not rows:
        return []
    foes = [x for x in spec.get('foes', '').split(',') if x]
    if len(foes) != 1:
        raise SystemExit(f'legit.json\'s bn4 align ({rows[0]["name"]}) is the appear queue\'s first object\'s: {len(foes)} foes')
    heads = sorted(os.path.join('src', 'emu', n) for n in os.listdir(os.path.join(ROOT, 'src', 'emu')) if re.match(r'bn6\w*\.h$', n))
    names = c_defines(*heads)
    rom6 = open(os.path.join(ROOT, '.build', 'xdiff', 'rom', 'bn6.gba'), 'rb').read()
    items = []
    for r in rows:
        at, was, n = names[r['at']], int(r['was'], 0), int(r['frames'])
        have = u16(rom6, at - 0x08000000)
        if have != was or was >> 8 != 0x20 or not 0 < (was & 0xFF) + n <= 0xFF:
            raise SystemExit(f'legit.json\'s bn4 align {r["name"]}: BN6 {at:#x} holds {have:04x}, not the movs r0,#imm8 {was:04x}')
        items.append(f'{at:08X}:{was + n:04X}:2')
    return items


def bn4_allowed():
    """legit.json's bn4 allowed differences (each with its reason and both games' code)"""
    return bn4_rules().get('allowed', [])


def allowed_bit(d, fam):
    """the allowed difference of legit.json's bn4 a family's difference is (a bit of its object BN6 has and BN4 not, the
    whole difference that bit), None where none: never on another's records, never more than its bit"""
    if d.role not in fam:
        return None
    for a in bn4_allowed():   # (a range of one kind and type's own object: the thunder's sprite state)
        if 'offsets' not in a or a.get('part') != d.part or not isinstance(d.role, tuple):
            continue
        lo, hi = (int(x, 0) for x in a['offsets'])
        if d.role[0] == a['kind'] and d.role[1] == int(a['type'], 0) and lo <= d.off <= hi:
            return a['name']
    if not isinstance(d.a, int) or not isinstance(d.b, int) or isinstance(d.a, bool):
        return None
    for a in bn4_allowed():
        if 'bit' not in a or a.get('part') != d.part or int(a['offset'], 0) != d.off:
            continue
        bit = int(a['bit'], 0)
        if d.a ^ d.b == bit and d.b & bit:
            return a['name']
    return None


FIELD_ROWS = (1, 3)   # (the field's rows, both games: row 0 and 4 its border, past them none)


def off_field(r, d, fa, fb):
    """a spawn leftover's "off_field" form: its row (+row, a byte its spawn took from a register its caller never set), the
    place made from it (+place, first and last byte) or its collision data's copy of it (+coll_row), where the object's row
    in both games lies off the field's rows, so its collision region meets no panel either game's hits test"""
    o = r['off_field']
    ob4, ob6 = (fa.by_role.get(d.role) if fa else None), (fb.by_role.get(d.role) if fb else None)
    if ob4 is None or ob6 is None:
        return False
    row = int(o['row'], 0)
    if any(FIELD_ROWS[0] <= x.o8(row) <= FIELD_ROWS[1] for x in (ob4, ob6)):
        return False
    lo, hi = (int(x, 0) for x in o['place'])
    return (d.part == 'obj' and (d.off == row or lo <= d.off <= hi)) or (d.part == 'coll' and d.off == int(o['coll_row'], 0))


def spawn_leftover(d, fa=None, fb=None):
    """legit.json's bn4 allowed spawn leftovers: a word of a moved object's record its spawn took from a register its caller
    never set, each game's caller's leftover there, which no code of the object reads: the allowance d is, None where none"""
    if d.part not in ('obj', 'coll') or not isinstance(d.role, tuple) or len(d.role) < 2:
        return None
    for a in bn4_allowed():
        r = a.get('spawn_leftover')
        if r and 'off_field' in r and d.role[0] == r['kind'] and d.role[1] == int(r['type'], 0) and off_field(r, d, fa, fb):
            return a['name']
        # (a word's bytes compared one by one: each byte's pair, BN4's and BN6's, as numbers; ThunderMan's 0x71's +5 and +6; its
        # collision data's where the object copies one there, "coll_bytes": Bass's 0x74's row at its +0x0B)
        rows = (r.get('bytes', {}) if d.part == 'obj' else r.get('coll_bytes', {})) if r else {}
        if rows and d.role[0] == r['kind'] and d.role[1] == int(r['type'], 0) and \
                [d.a, d.b] == [int(x, 0) for x in rows.get(f'{d.off:#04x}', ['-1', '-1'])]:
            return a['name']
        if d.part != 'obj':
            continue
        # (its word's upper bytes alone r4's, the spawner's strb writing +4's own, BN4's 0 where they differ: each byte that differs
        # one of +5 to +7 and BN4's 0, as the object's own code writes +5 or +6 later; MetalMan's 0x8F)
        if r and r.get('upper') and d.role[0] == r['kind'] and d.role[1] == int(r['type'], 0) and d.off == int(r['word'], 0) and \
                isinstance(d.a, tuple) and isinstance(d.b, tuple) and d.a[0] == d.b[0] == 'raw':
            ba, bb = d.a[1].to_bytes(4, 'little'), d.b[1].to_bytes(4, 'little')
            if ba[0] == bb[0] and all(x == y or (k and not x) for k, (x, y) in enumerate(zip(ba, bb))):
                return a['name']
        if r and r.get('upper') and d.role[0] == r['kind'] and d.role[1] == int(r['type'], 0) and \
                0 < d.off - int(r['word'], 0) < 4 and d.a == 0 and isinstance(d.b, int):
            return a['name']   # (one of those bytes compared alone)
        # (BN6's a number, or a pointer as the comparator names it: ThunderMan's 0x70's +4, his AI data's address)
        b6 = (('raw', int(r['bn6'], 0)) if isinstance(r.get('bn6'), str) else tuple(r.get('bn6', ()))) if r else None
        if r and 'word' in r and d.role[0] == r['kind'] and d.role[1] == int(r['type'], 0) and d.off == int(r['word'], 0) and \
                d.a == tuple(r['bn4']) and d.b == b6:
            return a['name']
        # (... or as plain numbers, where the comparator reads the word so: MetalMan's GearChng's +0x38)
        if r and 'word' in r and isinstance(d.a, int) and isinstance(d.b, int) and d.role[0] == r['kind'] and \
                d.role[1] == int(r['type'], 0) and d.off == int(r['word'], 0) and isinstance(r.get('bn6'), str) and \
                r.get('bn4', [None])[0] == 'raw' and d.a == r['bn4'][1] and d.b == int(r['bn6'], 0):
            return a['name']
    return None


SUPPORT_FAMILY, AI_ATTACK_PHASE = 0x15, 0xA1
SUPPORT_END = "BN6's support attack's end, a frame after its routine"
CLOCK_REJOIN = "MegaMan's clock rejoining the battle's at a state the world gives him"
GENERIC_STATES = 6   # (the engine's states both games number alike, 0-5: tools/bn4_twins.py GENERIC4)


def support_end(d, fb):
    """legit.json's bn4 allowed, BN6's support attack's end a frame after its routine: MegaMan's CurAction and his attack's
    phase (AttackVars +1) on the one frame BN6's holds the support family with its phase 1, the chip's routine run and the
    attack's end still to come, where BN4's has ended it already; True where so"""
    if not isinstance(d.role, tuple) or d.role[:2] != ('T1', MEGAMAN_ID):
        return False
    ob = next((o for o in fb.fr['objs'] if o.role == d.role), None)
    if ob is None or ob.ai is None or ob.rec[NODE + OBJ_ACTION] != SUPPORT_FAMILY or ob.ai[AI_ATTACK_PHASE] != 1:
        return False
    return (d.part == 'obj' and d.off == OBJ_ACTION and d.b == SUPPORT_FAMILY and d.a != SUPPORT_FAMILY) or \
        (d.part == 'ai' and d.off == AI_ATTACK_PHASE and (d.a, d.b) == (0, 1))


def slide_direction(d, foe=False):
    """legit.json's bn4 allowed, a slide's direction by each engine's clock: MegaMan's collision data's last move's direction
    (+0x0C, BN4's read as BN6's) where one game holds 0 and the other the direction of his last move read as BN6's
    (MOVES, the BN4 trace's own moves): BN4's collision panels' update writes it on the frame his panel changes and 0 on
    the next, BN6's slide once at its end, kept; True where so"""
    if d.part != 'coll' or d.off != COLL_DIRECTION or not isinstance(d.role, tuple) or (d.role[0] != 'T1' if foe else d.role[:2] != ('T1', 0x1A0)):
        return False
    a, b = d.a, d.b
    if isinstance(a, tuple) and isinstance(b, tuple) and len(a) == len(b) == 2 and a[0] == b[0] == 'raw':
        # (a word read whole, its bytes looking like a pointer: his hit bits at +0x0F 3, struck, over the direction's byte,
        # 0x03000004 an IWRAM address in magtect_v1 at t273; held to the direction's byte alone, every other byte the same)
        if (a[1] ^ b[1]) & ~0xFF:
            return False
        a, b = a[1] & 0xFF, b[1] & 0xFF
    last = MOVES.get(d.role, (None, None, None))[2]
    return bool(last) and sorted((a, b)) == sorted((0, last))


FOE_SLIDE_STEP = "a slid foe's blocked slide's step, BN4's"
FOE_SLIDE_DIRECTION = "a slid foe's slide's direction, each engine's clock"
FOE_STRUCK_STEP = "a struck foe's blocked push's step, BN4's"
FOE_SLIDE_CUT = "a foe struck on its slide's last step, each runner's order"
STRUCK_PUSHED = 5   # (the engine's state of an object struck and pushed, both games': tools/bn4_twins.py GENERIC4)
OBJ_STEP, OBJ_SLIDE, OBJ_SLIDE_LEFT, OBJ_SLIDE_FRAMES = 0x0B, 0x1B, 0x1E, 0x1F


def foe_slide(d, fam, fa, fb):
    """legit.json's bn4 allowed, a chip's foe under a slide the chip's hit gave it (a pull or a push), a first-kind object
    of the family's in a chip's spec; the allowance's name, None where none or its entry is not in legit.json:
    - the two differences of the engines' slides that MegaMan's entries name ("MegaMan's blocked slide's step, BN4's" and
      "a slide's direction, each engine's clock"): its blocked slide's step (+0x1B to +0x1D) where BN6's holds 0, and its
      collision data's direction where one game holds 0 and the other its last move's;
    - the same blocked step in its struck-and-pushed state, kept at +0x0B: both in that state, BN6's 0;
    - its slide cut on its last step by a struck-and-pushed hit: BN4's record a slide ended (+0x1B 5, +0x1E and +0x1F 0),
      BN6's the slide with one step left (+0x1B 6, +0x1E 1), those three bytes"""
    if d.role not in fam or not isinstance(d.role, tuple) or d.role[0] != 'T1':
        return None
    names = {a['name'] for a in bn4_allowed()}
    if FOE_SLIDE_STEP in names and d.part == 'obj' and 0x1B <= d.off <= 0x1D and d.b in (0, ('raw', 0)):
        return FOE_SLIDE_STEP
    oa, ob = (next((o for o in f.fr['objs'] if o.role == d.role), None) for f in (fa, fb))
    if d.part == 'obj' and oa is not None and ob is not None:
        a8, b8 = (lambda off: oa.rec[NODE + off]), (lambda off: ob.rec[NODE + off])
        if FOE_STRUCK_STEP in names and d.off == OBJ_STEP and a8(OBJ_ACTION) == b8(OBJ_ACTION) == STRUCK_PUSHED and d.b == 0:
            return FOE_STRUCK_STEP
        if FOE_SLIDE_CUT in names and d.off in (OBJ_SLIDE, OBJ_SLIDE_LEFT, OBJ_SLIDE_FRAMES) and \
                (a8(OBJ_SLIDE), a8(OBJ_SLIDE_LEFT), a8(OBJ_SLIDE_FRAMES)) == (5, 0, 0) and (b8(OBJ_SLIDE), b8(OBJ_SLIDE_LEFT)) == (6, 1):
            return FOE_SLIDE_CUT
    return FOE_SLIDE_DIRECTION if FOE_SLIDE_DIRECTION in names and slide_direction(d, foe=True) else None


def spawner_kept(d):
    """legit.json's bn4 allowed spawners: a word of an engine's object in which BN6's spawn keeps its spawner and BN4's twin
    keeps nothing (the wind's +0x4C, BN6_WIND_SPAWN's), only where BN4's is 0 and BN6's names a moved Navi's object, its
    record's start: the allowance d is, None where none"""
    if d.part != 'obj' or not isinstance(d.role, tuple) or len(d.role) < 2:
        return None
    for a in bn4_allowed():
        r = a.get('spawner')
        if r and d.role[0] == r['kind'] and d.role[1] == int(r['type'], 0) and d.off == int(r['word'], 0) and \
                d.a == ('raw', 0) and isinstance(d.b, tuple) and len(d.b) == 3 and d.b[1:] == ('obj', 0) and navi_role(d.b[0]):
            return a['name']
    return None


LANDING, OFF_FLOOR = 0x3E, 0x00100040   # (a collision's flags' byte of bit 0x80000, its bit 3; BN6's pre-step's test: landing_deferred)


def landing_deferred(d, fb):
    """legit.json's bn4 landing_deferred: a moved Navi's landing bit (collision +0x3E bit 3) BN4's pre-step has cleared and BN6's
    keeps while his flags hold 0x40 or 0x100000 (BN6's 0x0801A38E); its name, None else"""
    if d.part != 'coll' or d.off != LANDING or not navi_role(d.role) or not isinstance(d.a, int) or not isinstance(d.b, int) or \
            d.a ^ d.b != 0x08 or not d.b & 0x08:
        return None
    ob = next((o for o in fb.fr['objs'] if o.role == d.role), None)
    if ob is None or ob.coll is None or not u32(ob.coll, LANDING - 2) & OFF_FLOOR:
        return None
    return bn4_rule('landing_deferred').get('name')


STALE_OWNER = {}   # (legit.json's bn4 stale_owner: its third-kind types, filled at the first read)


def stale_owner(d, fa):
    """legit.json's bn4 stale_owner: a difference of a region of its types (its object, collision data or being in play) while
    BN4's slot its +0x4C names holds no object (its owner let go): its name, None else"""
    if not STALE_OWNER:
        STALE_OWNER.update({int(k, 0): v for k, v in bn4_rule('stale_owner').get('T3', {}).items()} or {-1: None})
    if not (isinstance(d.role, tuple) and d.role[0] == 'T3' and d.role[1] in STALE_OWNER) or d.part not in ('obj', 'coll', 'in play'):
        return None
    oa = next((o for o in fa.fr['objs'] if o.role == d.role), None) or next(
        (o for o in getattr(fa, 'before', {}).values() if getattr(o, 'role', None) == d.role), None)
    if oa is None:
        return None
    owner = u32(oa.rec, NODE + OBJ_OWNER)
    if any(o.addr == owner for o in fa.fr['objs']):
        return None
    return bn4_rule('stale_owner').get('name')


def kept_action(d):
    """legit.json's bn4 navi_kept_actions: a word of a moved Navi's object that keeps a CurAction he writes back to +9 later
    (SparkMan's +0x60, 0x080B7A62), BN4's own states from 6 and BN6's from 8 as his recipe gives each store: its name where
    BN6's is BN4's + 2, None else"""
    if d.part != 'obj' or not navi_role(d.role) or not isinstance(d.a, int) or not isinstance(d.b, int):
        return None
    nid = d.role[1] if isinstance(d.role, tuple) else int(re.match(r'T1:0x([0-9a-fA-F]+)#', d.role).group(1), 16)
    for k in bn4_rule('navi_kept_actions').get('kept', []):
        if nid in {int(x, 0) for x in k['names']} and d.off == int(k['offset'], 0) and 6 <= d.a <= 0xF and d.b == d.a + 2:
            return k['what']
    return None


def navi_ai(d):
    """legit.json's bn4 allowed of a Navi's AI data (navi_ai: a range of its offsets, BN6's bookkeeping or BN4's, each with both
    games' code): the allowance d is, on a moved Navi's AI data alone (NAVI_NAMES), None where none"""
    if d.part != 'ai' or not navi_role(d.role):
        return None
    # (a word read whole, as its value looks like a pointer, held to the bytes of it that differ: roll_v3's version, BN6's
    # 0x02020000 at +0x14 against BN4's 0, its +0x16 and +0x17 alone)
    raw = isinstance(d.a, tuple) and isinstance(d.b, tuple) and None not in (raw_int(d.a), raw_int(d.b))
    span = [d.off + k for k in range(4) if raw and (raw_int(d.a) ^ raw_int(d.b)) >> 8 * k & 0xFF]
    for a in bn4_allowed():
        if 'navi_ai' in a and a.get('part') == 'ai':
            lo, hi = (int(x, 0) for x in a['navi_ai'])
            if lo <= d.off <= hi or (span and lo <= span[0] and span[-1] <= hi):
                return a['name']
    return None


def leftovers(trace):
    """{fight frame: the roles of the objects there that hold the slot's last occupant's sprite state}: an object spawned
    while the hooks watched that has set up no sprite since, in each game (its spawn clears its record to its sprite state,
    the first and third kinds' 0x8C bytes from +4: BN4 0x08003210's, BN6 0x080032AC; the state its last occupant's), as
    tools/xdiff_events.py's Translations marks BN5's and BN6's (Obj.leftover, read by xdiff_snap.obj_cells: its sprite state
    compared from its sprite's set-up on)"""
    spawned, drawn, out = set(), set(), {}
    for fr in trace['frames']:
        for e in fr.get('setup', []) + fr['events']:
            role = next((o.role for o in fr['objs'] if o.addr == e.object), None)
            if role is not None and e.kind in (SPAWN, SPRITE_SET):
                (spawned if e.kind == SPAWN else drawn).add(role)
                # (a spawn clears its slot's sprite state's owner: a record of many frames, a unison's, holds an earlier
                # occupant's set-up at the same address, which is not this object's)
                if e.kind == SPAWN:
                    drawn.discard(role)
        out[fr['t']] = {o.role for o in fr['objs'] if o.role in spawned and o.role not in drawn}
    return out


def arts_set(trace):
    """{fight frame: {role: (its last sprite set-up's CRC32, its list and number)}}: each role's sprite as its game last set
    it up from its own lists by then (the hooks' sprite events, src/dev/xdiff_events.c: a the bytes' CRC32, b its list's
    offset << 8 | its number), kept in the trace"""
    if 'arts' not in trace:
        now, out = {}, {}
        for fr in trace['frames']:
            by_addr = {o.addr: o.role for o in fr['objs']}
            for e in fr.get('setup', []) + fr['events']:
                if e.kind == SPRITE_SET and e.object in by_addr:
                    now[by_addr[e.object]] = (e.a, e.b)
            out[fr['t']] = dict(now)
        trace['arts'] = out
    return trace['arts']


OWN_ART = (0x18, 0x28)   # (a sprite state's words into its sprite: the sprite + 4, its frame's records, BN4 0x080028C4 / BN6 0x0800272C on)


def own_art(d, fa, fb):
    """legit.json's bn4 allowed, a native's own art: a world's object each engine runs as its own whose sprite both games set
    up from their own lists with the same bytes (its last sprite events' CRC32 and list and number alike, arts_set), a word
    of its sprite state into that sprite read by its offset from the sprite's start (its +0x18, the sprite + 4) and alike
    where the offsets are; True where so"""
    if d.part != 'obj' or not isinstance(d.role, tuple) or d.role[0] not in SPRITE:
        return False
    sp = SPRITE[d.role[0]]
    if not (sp + OWN_ART[0] <= d.off < sp + OWN_ART[1] and (d.off - sp) % 4 == 0):
        return False
    va, vb = raw_int(d.a), raw_int(d.b)
    art_a = arts_set(fa.trace).get(fa.fr['t'], {}).get(d.role)
    art_b = arts_set(fb.trace).get(fb.fr['t'], {}).get(d.role)
    oa, ob = fa.by_role.get(d.role), fb.by_role.get(d.role)
    if va is None or vb is None or art_a is None or art_a != art_b or oa is None or ob is None or oa.moved or ob.moved:
        return False
    return va - oa.o32(sp + OWN_ART[0]) == vb - ob.o32(sp + OWN_ART[0])


def allowed_engine(d):
    """legit.json's bn4 allowed bits of an engine's own object in the world (whose "engine", its kind and type, a bit of
    one byte one game sets and the other not, in its direction): the allowance d is, None where none"""
    if not isinstance(d.role, tuple) or len(d.role) < 2:
        return None
    for a in bn4_allowed():   # (a range of an engine's own object: each engine's own field or art there)
        if a.get('whose') == 'engine' and 'offsets' in a and d.part == a.get('part') and d.role[0] == a['kind'] and \
                d.role[1] == int(a['type'], 0) and int(a['offsets'][0], 0) <= d.off <= int(a['offsets'][1], 0) and holds_nothing(a, d):
            return a['name']
    if not isinstance(d.a, int) or not isinstance(d.b, int) or isinstance(d.a, bool):
        return None
    for a in bn4_allowed():
        if a.get('whose') != 'engine' or 'bit' not in a or d.part != a.get('part') or d.role[0] != a['kind'] or \
                d.role[1] != int(a['type'], 0) or d.off != int(a['offset'], 0):
            continue
        bit = int(a['bit'], 0)
        if d.a ^ d.b == bit and (d.b if a.get('direction') == 'BN6 has it, BN4 not' else d.a) & bit:
            return a['name']
    return None


def mark_leftovers(f, left):
    """a frame's objects told whether their sprite state is the slot's last occupant's (leftovers)"""
    roles = left.get(f.fr['t'], set())
    for o in f.fr['objs']:
        o.leftover = o.role in roles


def expected_foe_hp(spec, ta, tb, canon, lag):
    """Check the first listed foe against the measured HP on both sides. A matching miss must fail too."""
    samples = spec.get('expect', {}).get('foe_hp')
    if not samples:
        return None
    target = ('T1', canon.nid(4, int(spec['foes'].split('@', 1)[0], 16)), 0)
    for trace, shift in ((ta, 0), (tb, lag)):
        frames = {f['t']: f['objs'] for f in trace['frames']}
        for t, want in samples:
            got = next((o.o16(0x24) for o in frames.get(t + shift, ()) if o.role == target), None)
            if got != want:
                return t, f'  BN{trace["game"]} foe HP at t{t + shift} was {got}, expected {want}'
    return None


def compare(spec, ta, tb, canon, show=6):
    """('PASS'|'FAIL'|'INCONCLUSIVE', the frame of it, lines): against BN6's, the first frame with a difference no
    BN4_LACKS mask explains in the family's own records (family_roles) fails it; one in the world's alone (MegaMan, the
    engine, the RNG, the songs, the panels) makes it INCONCLUSIVE from there (the battle no longer the same battle for the
    family: the BN5 differential's stop rule), the family's still compared on and its first difference said. A control
    (two BN4 traces) fails at its first difference of any kind"""
    bt, used, n = {f['t']: f for f in tb['frames']}, {}, 0
    against = tb['game'] == 6
    fam = family_roles(ta, canon) | family_roles(tb, canon) | {FAMILY_DRAWS, FAMILY_SOUNDS} if against else set()
    if against:
        sounds_played(ta)
        sounds_played(tb)
    # (allowed_lag: BN6's whole battle, every record of it, against BN4's of `lag` fight frames before)
    lag = allowed_lag(spec) if against else 0
    if against and "effect_hp" in spec:
        return compare_hp(spec, ta, tb, lag, MEGAMAN_ID)
    SPEC_SUBJECT.clear()
    SPEC_SUBJECT.update({spec['subject']} if spec.get('subject') else ())
    SPEC_NAVI_CHIPS.clear()
    SPEC_NAVI_CHIPS.update(v for v in chip_ids(spec).values() if v in MOVED_FAMILY and
                           any((int(e.split(':')[0], 16) if ':' in e else int(e, 16) & 0x1FF) == v for e in spec.get('folder6', [])))
    SPEC_FOES.clear()
    SPEC_FOES.update(int(x.split('@')[0], 16) for x in spec.get('foes', '').split(',') if x)
    SPEC_CHIPS.clear()
    SPEC_CHIPS.update(int(x, 16) & 0x1FF for x in spec.get('folder4', []))
    SPEC_SOULS.clear()
    SPEC_SOULS.update(n + 1 for n in range(16) if int(spec.get('souls4', '0'), 16) >> n & 1)
    # (a BN4 Soul against its move: xdiff_bn4_souls.py's rules, where both MegaMen hold one)
    souls = Souls4(ta, tb, getattr(canon, 'roms', {}).get(4, b''), lag) if against and SPEC_SOULS and int(spec.get('souls6', '0'), 16) else None
    stop, lines, ranks, before = None, [], {}, None
    left_a, left_b = (leftovers(ta), leftovers(tb)) if against else ({}, {})
    SPARKS_SEEN.clear()
    MOVES.clear()
    NAVI_ANIM_FIRST.clear()
    NAVI_ART_SAME.clear()
    # (legit.json's bn4 opening_animation: a moved object's animation run through the paused opening, by the openings' lengths)
    opening = Opening(ta, tb, getattr(canon, 'sprites', []), getattr(canon, 'roms', {}).get(4, b'')) if against else None
    clock = CompanionClock() if against else None   # (legit.json's bn4 companion_clock)
    held = 0   # (legit.json's bn4 megaman_clock: the frames BN6's support runs have held MegaMan so far)
    megaman = lambda fr: next((o for o in fr['objs'] if isinstance(o.role, tuple) and o.role[:2] == ('T1', MEGAMAN_ID)), None)
    for k, fra in enumerate(ta['frames']):
        frb = bt.get(fra['t'] + lag)
        if frb is None:
            continue
        later = bt.get(fra['t'] + lag + held) if held else None
        if later:
            # (MegaMan's own record of BN6's as his own clock has it, the frame `held` later: his object and AI data, what his
            # state runner drives; his collision data stays the battle's frame's, its timers the status routines')
            his = {o.role: o for o in later['objs'] if isinstance(o.role, tuple) and o.role[:2] == ('T1', MEGAMAN_ID)}
            objs = []
            for o in frb['objs']:
                if o.role in his:
                    own = copy.copy(his[o.role])
                    own.coll = o.coll
                    hp_bug = frb.get('player') and frb['player'][0x18]   # BN6's battle NaviStats, HP drain active
                    # (his keys, AI data +0x22 to +0x31: the key update's of the battle's frame, BN4 0x0800BA78 and BN6
                    # 0x08012DFC, run whatever his state; the input stopped at the battle's end, the last foe's deletion, on
                    # that frame: bn4_chip_bighamr3 t55, BN6_KEYS_VALID cleared)
                    if own.ai is not None and o.ai is not None:
                        own.ai = own.ai[:AI_KEYS[0]] + o.ai[AI_KEYS[0]:AI_KEYS[1]] + own.ai[AI_KEYS[1]:]
                        # BN6_AI_HP_BUG counts every unpaused frame in BN6's 0x08010230 as BN4's 0x0800C164
                        # does, even while the support routine holds his own state for an extra frame.
                        if hp_bug:
                            own.ai = own.ai[:9] + o.ai[9:10] + own.ai[10:]
                    # (his visible bit, the blink's: the status routines' by the collision data's timer, the battle's frame's)
                    own.rec = bytearray(own.rec)
                    # Current HP is changed on that same frame by the HP bug, BN6_T1_HP.
                    if hp_bug:
                        own.rec[NODE + 0x24:NODE + 0x26] = o.rec[NODE + 0x24:NODE + 0x26]
                    own.rec[NODE] = (own.rec[NODE] & ~OBJ_VISIBLE) | (o.rec[NODE] & OBJ_VISIBLE)
                    # (his sprite's screen place, the camera's offset over his place: the battle's frame's while his place
                    # is the same in both frames, the camera's shake the battle's clock; a move of his own still his clock's)
                    at = (o.rec[NODE + OBJ_SPRITE_AT] >> 4) << 4
                    if at and own.rec[NODE + OBJ_PLACE[0]:NODE + OBJ_PLACE[1]] == o.rec[NODE + OBJ_PLACE[0]:NODE + OBJ_PLACE[1]]:
                        lo, hi = NODE + at + SPRITE_SCREEN[0], NODE + at + SPRITE_SCREEN[1]
                        own.rec[lo:hi] = o.rec[lo:hi]
                    o = own
                objs.append(o)
            frb = dict(frb, objs=objs)
        n += 1
        fa = Frame(ta, fra, canon)
        fb = Frame(tb, frb, canon)
        if against:
            mark_leftovers(fa, left_a)
            mark_leftovers(fb, left_b)
        fa.before = {o.role: o for o in before['objs']} if before else {}
        before = fra
        if against:
            bn4_renderer(fa, fb, fam, ranks)
        frt = bt.get(fra['t'])   # (BN6's frame of the same fight frame: what the battle's timer drives, legit.json's bn4 clocks)
        open_ = unexplained(fa, fb, ta, tb, used, Frame(tb, frt, canon) if frt and lag else fb)
        if souls:
            souls.see(fa)
            open_ += souls.checks(fa, fb, Diff)
            for d in open_:
                d.mask = d.mask or souls.mask(d, fa, fb)
                if d.mask:
                    used[d.mask] = used.get(d.mask, 0) + 1
            open_ = [d for d in open_ if not d.mask]
        world = [d for d in open_ if d.role not in fam] if against else []
        ft = Frame(tb, frt, canon) if frt and lag else None
        for d in world:   # (legit.json's bn4 clocks: what the fight's frames count, at the same fight frame)
            d.mask = ("the opening's animation count, by the fight's frames" if opening_count(d, fa, ft) else
                      LAVA_COUNT if lava_count(d, fa, ft) else
                      "the hit's spark, each engine's own" if spark_own(d) else
                      "Full Synchro's aura, each engine's own" if synchro_aura(d, fa, fb) else
                      "the paralysis's flash, its gate a state's and its phase the timer's" if paralysis_flash(d, fa, fb) else
                      "the held player's flash by BN6's timer" if hold_flash(d, fa, fb) else
                      "the lock-out's glow, its gate a state's and its phase the timer's" if lockout_glow(d, fa, fb) else
                      "a buster shot's row of its kind, each game's table" if shot_row(d, fa, fb) else
                      "MegaMan's own art's animation" if own_animation(d, fa, fb) else
                      "MegaMan's anger, BN6's rule alone" if bn6_anger(d, fa, fb) else
                      MEGAMAN_ANIMATION if megaman_animation(d, fa, fb) else
                      INTERRUPTED_ATTACK if interrupted_attack(d, fa, fb) else None)
            if d.mask:
                used[d.mask] = used.get(d.mask, 0) + 1
        world = [d for d in world if not d.mask]
        for d in world:   # (legit.json's bn4 allowed of the world's: MegaMan's own sprite, BN6's companion of his, an engine's own)
            d.mask = allowed_world(d, fb) or allowed_engine(d) or ("a native's own art, the same bytes" if own_art(d, fa, fb) else None) or \
                ("a slide's direction, each engine's clock" if slide_direction(d) else None) or \
                ((spawn_leftover(d) or (SUPPORT_END if support_end(d, fb) else None))
                 if spec.get('subject') == 'megaman' else None)
            if d.mask:
                used[d.mask] = used.get(d.mask, 0) + 1
        held += any(d.mask == SUPPORT_END for d in world if d.part == 'obj')
        if held and later and k + 1 < len(ta['frames']):
            # (his clock rejoins the battle's where the world gives him a state, a hit: BN6's record of his own clock holds it
            # `held` frames before BN4's does, each at the battle's frame; BN4's frames between have no twin of his)
            m4, m6, n4 = megaman(fra), megaman(later), megaman(ta['frames'][k + 1])
            act = m6.rec[NODE + OBJ_ACTION] if m6 else None
            if m4 and n4 and act is not None and act < GENERIC_STATES and m4.rec[NODE + OBJ_ACTION] != act and n4.rec[NODE + OBJ_ACTION] == act:
                for d in world:
                    if not d.mask and isinstance(d.role, tuple) and d.role[:2] == ('T1', MEGAMAN_ID):
                        d.mask = CLOCK_REJOIN
                        used[d.mask] = used.get(d.mask, 0) + 1
                held = 0
        world = [d for d in world if not d.mask]
        mine = [d for d in open_ if d.role in fam] if against else open_
        for d in mine:   # (legit.json's bn4 allowed bits of the family's own, each counted)
            # (a hit's spark the family's code spawned through the engine's hit routine is the engine's effect still: its
            # sprite state and its life its own art's, legit.json's bn4 allowed, the hit's spark)
            d.mask = allowed_bit(d, fam) or navi_ai(d) or kept_action(d) or (landing_deferred(d, fb) if against else None) or (stale_owner(d, fa) if against else None) or spawn_leftover(d, fa, fb) or spawner_kept(d) or (foe_slide(d, fam, fa, fb) if spec.get('subject') == 'megaman' else None) or ("the hit's spark, each engine's own" if spark_own(d) and against else None) or \
                ("the paralysis's flash, its gate a state's and its phase the timer's" if against and paralysis_flash(d, fa, fb) else None) or \
                ("the lock-out's glow, its gate a state's and its phase the timer's" if against and lockout_glow(d, fa, fb) else None) or \
                ("the opening's animation count, by the fight's frames" if navi_role(d.role) and opening_count(d, fa, ft) else None) or \
                ("a Navi's companion's opening count, by the fight's frames" if companion_count(d, fa, ft) else None) or \
                ("a Navi's opening animation, by the fight's frames" if navi_opening_art(d, fa, ft) else None) or \
                ("each engine's own MegaMan, the same place in its animation" if engine_megaman_art(d, fa, fb) else None) or \
                (clock.holds(d, fa, ft) if clock else None)
            if d.mask:
                used[d.mask] = used.get(d.mask, 0) + 1
        if clock:
            clock.see(fa, fb)
        if opening:
            opening.see(fa, fb)
            for d in [d for d in mine if not d.mask and opening.phase(d, fa, fb)]:
                d.mask = opening.name
                used[d.mask] = used.get(d.mask, 0) + 1
        mine = [d for d in mine if not d.mask]
        SPARKS_SEEN.update({o.role for o in fa.fr['objs'] if is_spark(o.role)} & {o.role for o in fb.fr['objs'] if is_spark(o.role)})
        if world and spec.get('subject') == 'megaman':
            # (a chip's spec: MegaMan, what he owns and the engine's effects are the subject, as the BN5 differential's
            # "subject": "megaman": a difference of theirs no map or mask explains fails it, never INCONCLUSIVE)
            lines += [f'  {n} fight frames compared; MegaMan\'s (the spec\'s subject) or the world\'s first unexplained difference at t{fra["t"]}:'] + \
                [f'    {said(d, tb)}' for d in world[:show]] + ([f'    ... {len(world) - show} more'] if len(world) > show else [])
            return 'FAIL', fra['t'], lines
        if world and stop is None:
            stop = fra['t']
            lines += [f'  INCONCLUSIVE from t{stop}: the world parts there (no map or mask explains it), the family compared on:'] + \
                [f'    {said(d, tb)}' for d in world[:show]] + ([f'    ... {len(world) - show} more'] if len(world) > show else [])
        if mine:
            whose = 'the family\'s first' if against else 'first'
            lines += [f'  {n} fight frames compared; {whose} unexplained difference at t{fra["t"]}:'] + \
                [f'    {said(d, tb)}' for d in mine[:show]] + ([f'    ... {len(mine) - show} more'] if len(mine) > show else [])
            return 'FAIL', fra['t'], lines
    if stop is not None:
        return 'INCONCLUSIVE', stop, lines + [f'  {n} fight frames compared: the family\'s own records the same in all of them']
    lines = [f'  {n} fight frames compared (t{ta["frames"][0]["t"]}-t{ta["frames"][-1]["t"]}), masks applied: ' +
             (', '.join(f'{k} x{v}' for k, v in sorted(used.items())) or 'none')]
    if len(ta['frames']) + lag != len(tb['frames']):
        lines.append(f'  the traces are {len(ta["frames"])} and {len(tb["frames"])} fight frames long' + (f' (BN6\'s {lag} more)' if lag else ''))
        return 'FAIL', min(len(ta['frames']), len(tb['frames'])), lines
    if against:
        mismatch = expected_foe_hp(spec, ta, tb, canon, lag)
        if mismatch:
            return 'FAIL', mismatch[0], lines + [mismatch[1]]
    return 'PASS', None, lines


def rng_twins():
    """legit.json's bn4 rng twins as the spec's twin= items (src/dev/xdiff_spec.c): each BN6's and BN4's bytes the same over
    its length but where both hold a BL (each to its own game's routine), checked against both ROMs (.build/xdiff/rom)"""
    rows = bn4_rules().get('rng_twins', [])
    roms = {g: open(os.path.join(ROOT, '.build', 'xdiff', 'rom', f'bn{g}.gba'), 'rb').read() for g in (4, 6)} if rows else {}
    items = []
    for t in rows:
        a6, a4, n = (int(t[k], 0) for k in ('bn6', 'bn4', 'len'))
        b6, b4 = roms[6][a6 - 0x08000000:a6 - 0x08000000 + n], roms[4][a4 - 0x08000000:a4 - 0x08000000 + n]
        k = 0
        while k + 1 < n:
            h6, h4 = b6[k] | b6[k + 1] << 8, b4[k] | b4[k + 1] << 8
            if h6 >> 11 == 0x1E and h4 >> 11 == 0x1E and k + 3 < n:   # (a BL's two halves)
                k += 4
                continue
            if h6 != h4:
                raise SystemExit(f'legit.json\'s bn4 twin BN6 {a6:#x} / BN4 {a4:#x} differs at +{k:#x}: {h6:04x} | {h4:04x}')
            k += 2
        # (its word: the one BN4's draws there take where BN6's draws from its other, the camera's shake's)
        items.append(f'twin={a6:08X}:{a4:08X}:{n:X}' + (f':{t["word"]}' if 'word' in t else ''))
    return items


def megaman_items(spec, game):
    """a chip spec's folders and Custom screens' keys as src/dev/xdiff_spec.c takes them: BN4's (folder4, cust4: xd4_folder_put),
    and BN6's where it is fought against (folder6, cust6, deck6)"""
    parts = []
    for g in ('4', '6') if game == 'bn4:bn6' else ('4',):
        if spec.get(f'folder{g}'):
            parts.append(f'folder{g}=' + ','.join(spec[f'folder{g}']))
        for screen, steps in sorted(spec.get(f'cust{g}', {}).items(), key=lambda x: int(x[0])):
            parts.append(f'cust{g}={screen}:' + '/'.join(f'{k or "-"}.{n}' for k, n in steps))
    if spec.get('deck4'):   # (BN4's battle deck in the spec's order, BN4_BATTLE_DECK: a Program Advance's parts in one hand)
        parts.append('deck4=' + ','.join(spec['deck4']))
    if game == 'bn4:bn6' and spec.get('deck6'):   # (BN6's battle deck in the spec's order, as a BN5 spec's: two chips in one hand)
        parts.append('deck6=' + ','.join(spec['deck6']))
    for key in ('calm4', 'confuse6', 'mood4'):   # (an attack DarkChip's spec, and its mutation: src/dev/xdiff_spec.h)
        if spec.get(key):
            parts.append(f'{key}=1')
    if spec.get('panels'):   # (panels given a type in both games as the fight begins: a panel chip's spec, src/dev/xdiff.c panels_step)
        parts.append('panels=' + ','.join(spec['panels']))
    if spec.get('karma4') is not None:   # (MegaMan's karma in BN4's battle: a dark chip's spec, bn4_chips.h's BN4_CHIP_ALIGN)
        parts.append(f'karma4={spec["karma4"]}')
    if spec.get('souls4'):   # (the Souls BN4's MegaMan holds, each past BN4's gate: xd4_souls_put; a Soul's spec)
        parts.append(f'souls4={spec["souls4"]}')
    if game == 'bn4:bn6' and spec.get('souls6'):   # (... and BN6's, its Souls installed over the proxy form: soulunite.h)
        parts.append(f'souls6={spec["souls6"]}')
    for key in ('unitebreak', 'soulbreak'):   # (a mutation's break of BN6's Souls, as a BN5 spec's: soulunite.h)
        if game == 'bn4:bn6' and spec.get(key):
            parts.append(f'{key}={spec[key]}')
    return parts


def spec_text(spec, out, game):
    """the spec's items as src/dev/xdiff_spec.c takes them, its battle BN4's (game: bn4:trace, bn4:bn6)"""
    keys = ','.join(f'{t}:{k}:{n}' for t, k, n in spec.get('keys', []))
    parts = [f'game={game}', f'foes={spec["foes"]}', f'mm={spec.get("mm", "22")}', f'hp={spec.get("hp", 100)}',
             f'frames={spec.get("frames", 1200)}', f'seed={spec.get("seed", "12345678:9ABCDEF0")}', f'out={out}']
    # (rng=replay: BN6's draws given BN4's, keyed as BN5's are, xdiff_events.h; legit.json's bn4 align, BN6's opening a frame
    # longer, against BN6's alone and first; poke=, call=, poke6=: a mutation's break of the subject)
    extra = ([f'rng={spec["rng"]}'] if spec.get('rng') and game == 'bn4:bn6' else []) + \
        ([f'lag={spec["lag"]}'] if spec.get('lag') and game == 'bn4:bn6' else []) + \
        (rng_twins() if spec.get('rng') == 'replay' and game == 'bn4:bn6' else []) + \
        [f'poke={p}' for p in (alignments(spec) if game == 'bn4:bn6' else []) + spec.get('poke', [])] + \
        [f'call={c}' for c in spec.get('call', [])] + [f'poke6={p}' for p in spec.get('poke6', [])] + \
        (['film=' + ':'.join(str(x) for x in spec['film'])] if spec.get('film') else []) + \
        ([f'state4={spec["state4"]}'] if spec.get('state4') else []) + \
        [f'shot={g}:{n}:{f}:{path}' for g, n, f, path in spec.get('shots', [])]   # (pictures, as xdiff.py's; BN4's state for romlab)
    return ';'.join(parts + megaman_items(spec, game) + ([f'keys={keys}'] if keys else []) + (['safe=1'] if spec.get('safe') else []) + extra)


def opening_draws(ta, tb):
    """(legit.json's bn4 opening_draws: the engines' openings, a family's draws before the fight paired from the opening's end)
    each key's setup draws in both traces, BN4's kept and BN6's replayed (the reference's k-th of its key, xd_replay_setup):
    {key: (BN4's, BN6's)}, the key BN4's place as the replay keys it; None where a draw of BN6's had no twin"""
    # (a draw before the fight: one of a frame before the first fight frame's, whose own draws come in its record at the frame
    # before its record's, timer 0 as the opening's)
    keyed, n4, n6 = {}, {}, {}
    first4, first6 = ta['frames'][0]['f'] - 1, tb['frames'][0]['f'] - 1
    for fr in ta['frames']:
        for e in fr['events'] + fr['setup']:
            if e.kind == DRAW and e.frame < first4 and e.flags & KEPT:
                key = (e.family or e.caller) & ~1
                keyed[e.ref] = key
                n4[key] = n4.get(key, 0) + 1
    for fr in tb['frames']:
        for e in fr['events'] + fr['setup']:
            if e.kind != DRAW or e.frame >= first6 or not e.family:
                continue
            if not e.flags & REPLAYED or e.ref not in keyed:
                return None
            n6[keyed[e.ref]] = n6.get(keyed[e.ref], 0) + 1
    return {k: (n4.get(k, 0), n) for k, n in n6.items()}


def twinless_draws(ta, key):
    """BN4's draws of `key` in the two unpaused frames of its opening BN6's has no twin of (legit.json's bn4 opening_draws): its
    family's object's init frame, whose init ends in its update, and the frame before the appear's bit 0, which BN4 sets a frame
    later; each read from BN4's trace by its frame: the object's spawn (SPAWN) and the appear's sound (BN4_APPEAR's step 0 as
    it sees bit 0, the frame it leaves the wait). None where the trace holds either anchor not, or more than one of a kind"""
    appear = c_defines(os.path.join('src', 'emu', 'bn4_battle.h'))['BN4_APPEAR']
    first4 = ta['frames'][0]['f'] - 1
    opening = [e for fr in ta['frames'] for e in fr['events'] + fr['setup'] if e.frame < first4]
    draws = [e for e in opening if e.kind == DRAW and e.flags & KEPT and (e.family or e.caller) & ~1 == key]
    objs = {e.object for e in draws}
    if len(objs) != 1:
        return None
    obj = objs.pop()
    spawns = sorted({e.frame for e in opening if e.kind == SPAWN and e.object == obj})
    seen = sorted({e.frame for e in opening if e.kind == SOUND and e.object == obj and appear <= e.caller < appear + 0x100})
    if len(spawns) != 1 or len(seen) != 1:
        return None
    frames = {spawns[0], seen[0] - 1}
    return sum(e.frame in frames for e in draws)


def opening_skips(ta, tb):
    """the setupskip= items of a second run where BN4's opening made more of a key's draws than BN6's (legit.json's bn4
    opening_draws): KEY:N, BN4's first N of the key with no twin of BN6's, N exactly BN4's draws of it in the two frames BN6's
    opening has no twin of (twinless_draws); [] none, the rule not in legit.json, or a key whose gap is not those draws (a
    draw of BN6's dropped or added: the spec runs as it is and fails where the family's state parts)"""
    if not bn4_rules().get('opening_draws'):
        return []
    out = []
    for k, (n4, n6) in sorted((opening_draws(ta, tb) or {}).items()):
        if n4 <= n6:
            continue
        twinless = twinless_draws(ta, k)
        if twinless != n4 - n6:
            print(f'  xdiff: the opening\'s draws of {k:08X} not paired from its end: BN4\'s {n4} against BN6\'s {n6}, '
                  f'{twinless} of BN4\'s in the frames BN6\'s has no twin of')
            return []
        out.append(f'{k:08X}:{n4 - n6}')
    return out[:4]


def dev_args(spec):
    """the host build's arguments a spec asks for (its "dev": --dev bn4families, BN4's families moved into BN6's engine)"""
    return ['--dev', ','.join(spec['dev'])] if spec.get('dev') else []


def one(name, spec, a, canon, run_xdiff, work):
    """one BN4 spec run and compared: its verdict and kind. run_xdiff(text) runs the host build's --xdiff (tools/xdiff.py)"""
    runs = os.path.join(work, 'runs')
    control = spec.get('kind') == 'control'
    if control:
        paths = [os.path.join(runs, f'{name}{k}.bn4') for k in ('', '_again')]
        # (the second run's spec the first's but for its "again" items: the control broken on purpose, which must FAIL)
        for k, sp in (('', spec), ('_again', dict(spec, **spec.get('again', {})))) if not a.no_run else ():
            run_xdiff(spec_text(sp, f'/src/.build/xdiff/runs/{name}{k}', 'bn4:trace'))
    else:
        paths = [os.path.join(runs, f'{name}.{g}') for g in ('bn4', 'bn6')]
        if not a.no_run:
            text = spec_text(spec, f'/src/.build/xdiff/runs/{name}', 'bn4:bn6')
            run_xdiff(text, dev_args(spec))
            # (the engines' openings: where BN4's made more of a family's draws before the fight than BN6's, the battle again
            # with BN6's paired from the opening's end, BN4's first ones of the key left without a twin; legit.json's bn4
            # opening_draws. BN6's count must be what it was: its opening's draws do not hang on the words they draw)
            skips = opening_skips(read_trace(paths[0]), read_trace(paths[1])) if spec.get('rng') == 'replay' else []
            if skips:
                before = opening_draws(read_trace(paths[0]), read_trace(paths[1]))
                print(f'  xdiff: the opening\'s draws paired from its end, BN4\'s first left without a twin: {", ".join(skips)}')
                run_xdiff(f'{text};setupskip={",".join(skips)}', dev_args(spec))
                after = opening_draws(read_trace(paths[0]), read_trace(paths[1]))
                if after is None or {k: n for k, (_, n) in after.items()} != {k: n for k, (_, n) in (before or {}).items()}:
                    print(f'{name}: INCONCLUSIVE (bn4: the opening\'s draws of BN6\'s changed with their pairing: {before} then {after})')
                    return 'INCONCLUSIVE', 'bn4'
    ta, tb = read_trace(paths[0]), read_trace(paths[1])
    if not control:   # (a pointer into BN4's ROM where BN6's install moved it, as BN5's: its blocks, xdiff_snap.Frame.ptr's 'rom')
        ta['code'] = tb['moved']
    if not control:   # (BN4's moved families' ids as BN6's, their recipe's: bn4_families)
        fams = bn4_families()
        foes = [int(x.split("@")[0], 16) for x in spec.get("foes", "").split(",") if x]
        canon = Bn4Canon(canon, fams, foes + summoned_foes(foes))
        canon.fams = fams
        NAVI_NAMES.clear()
        NAVI_NAMES.update(v for f in fams if f.get('navi') for v in f['ids'].values())
        rom4 = os.path.join(work, 'rom', 'bn4.gba')
        rom4b = open(rom4, 'rb').read() if os.path.exists(rom4) else b''
        rom6 = os.path.join(work, 'rom', 'bn6.gba')
        canon.sprites = bn4_sprites(rom4b, [int(x.split("@")[0], 16) for x in spec.get("foes", "").split(",") if x])
        canon.navi_list2 = navi_list2(rom4b, [int(x.split("@")[0], 16) for x in spec.get("foes", "").split(",") if x])
        rom6b = open(rom6, 'rb').read() if os.path.exists(rom6) else b''
        canon.alliance = bn4_alliance(rom4b, rom6b)
        canon.panels = panel_tables(rom4b, rom6b)
        canon.roms = {4: rom4b, 6: rom6b}
        canon.chips = chip_ids(spec)   # (legit.json's bn4 chip_id: megaman_chip_as_bn6)
        canon.spawner_read = set()
        canon.chip_rule = bn4_rules().get('chip_id')
        if canon.chip_rule:
            rule = canon.chip_rule
            canon.chip_rule = dict({k: [int(x, 0) for x in rule[k]] for k in ('places', 'subfamily')},
                                   record=[(int(a, 0), int(r, 0), n) for a, r, n in rule.get('record', [])])   # (each game's own art read where a record follows it: own_animation)
            canon.chip_rule['navi_chips'] = bool(bn4_rule('navi_chips'))   # (a Navi chip's row's family: navi_family)
    for tr in (ta, tb):
        assign_roles(tr, canon)
    if not control:
        reserved_roles(ta)
        blinked_roles(ta)
    verdict, at, lines = compare(spec, ta, tb, canon, a.show)
    print('\n'.join(lines))
    kind = 'control' if control else 'bn4'
    what = 'against BN6\'s' if not control else 'fought twice, the second as "again" changes it, which must part' \
        if spec.get('again') else 'fought twice, its traces the same'
    if spec.get('again'):   # (the comparator's own test: the change must be found, at the frame it shows)
        verdict = 'PASS' if verdict == 'FAIL' else 'FAIL'
    rec = spec.get('verdict')
    if rec and not spec.get('poke') and not spec.get('call'):
        # (a verdict the spec records while its port is under way, as tools/xdiff.py's own: held where the run ends the same,
        # at the same frame; a change either way is the suite's to see, and a mutation's run, its pokes or calls, is judged
        # as any other)
        held = verdict == rec['is'] and at == rec.get('at')
        print(f'{name}: {verdict}{f" at t{at}" if at is not None else ""} ({kind}: BN4\'s battle {what}; its recorded verdict, '
              f'{rec["is"]} at t{rec.get("at")}, {"held" if held else "NOT HELD"}: {rec["why"]})')
        return verdict, 'recorded' if held else kind
    print(f'{name}: {verdict}{f" at t{at}" if at is not None else ""} ({kind}: BN4\'s battle {what})')
    return verdict, kind
