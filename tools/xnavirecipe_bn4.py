#!/usr/bin/env python3
"""xnavirecipe_bn4.py [--check] [NAVI ...]: BN4 Red Sun's Navis' recipes, derived from BN4's ROM and BN6 Gregar's, as
tools/xrecipe_bn4.py derives BN4's virus families' and tools/xnavirecipe.py BN5's Navis' (docs/multirom/bn4-navis.md,
What tools/xnavirecipe.py needs for BN4; docs/devtools/recipe-generator.md).

A BN4 Navi is a first-kind object type of its own, as BN4's families are; its update runs BN4's Navi pre-step, the Navi
state runner with its state table (r6 its collision data, r7 its AI data, as BN6's status dispatcher 0x0801AF44 runs a
Navi's state: both read +0x54 and +0x58 so) and the present. In BN6 it runs as a Navi of BN6's one Navi object, by its
AI index in the grown Navi tables: BN6's Navi generic states 0-7 in its table's first eight, its own from 8, as BN5's
Navis run. This walks it as tools/xrecipe_bn4.py walks a family (its own block, the third-kind objects it spawns moved
with it, its calls paired with BN6's twins: tools/bn4_twins.py, the symbol map's, a BN6 routine of the same body), and
what a Soul Navi has more (docs/multirom/bn4-navis.md, How a BN4 Navi runs):

- MegaMan's own states its table names after its own (BN4_PLAYER_STATES; GutsMan's 7-10 MegaMan's 67-70), walked in
  MegaMan's block and copied as its own, with every routine of MegaMan's block they reach;
- the engine's routines a Soul Navi's states call that BN6 has no twin of (NAVI_COPIED: the state set, the attack's
  end), copied with it;
- its AI data's offsets as BN6 lays the AI data out (BN4_AI_NAVI +0x64, 12 bytes, at BN6's +0x80; the attack's variables
  +0x70, 0x50 bytes, at BN6's +0xA0): each `adds rN,#imm` that makes a pointer into its AI data (a register tracker from
  the state runner's r7 and +0x58 loads) given BN6's offset;
- its init's taking of its side's AI data (BN4_AI_TAKE) dropped: BN6's pool gives every Navi one (bn6_ai.h);
- its CurActions: BN4's generic 0-5 BN6's 0-5, its own from 6 BN6's from 8 (a compare, a store, the state set's r0);
- a panel's side read after BN4's getPanel (+1, BN6's +3), its palette from its init (BN4_NAVI_PALETTE), its objects' list 3
  sprites into list 4 (LIST_MOVES), and the sounds its objects play by a table's byte (xnavirecipe_bn4_sounds.SOUND_TABLES).

  python3 tools/xnavirecipe_bn4.py            derive every Navi of NAVIS: .build/xnavirecipe/bn4_report.md, what each
                                              takes and what stays open (no C file yet: none is whole)
  python3 tools/xnavirecipe_bn4.py --check    write nothing: exit 0 (no C file to hold to its generator yet)

Local only: both ROMs. Nothing of either is written: addresses, counts and CRC32s."""
import argparse
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import bn4_navis as N  # noqa: E402
import bn4_twins  # noqa: E402
import xnavirecipe_bn4_init as I  # noqa: E402
import xrecipe_bn4 as X4  # noqa: E402
import xrecipe_thumb as T  # noqa: E402
import xnavirecipe_bn4_objects as C  # noqa: E402
import xnavirecipe_bn4_summon as S  # noqa: E402
import xnavirecipe_bn4_sounds as SND  # noqa: E402
import xnavirecipe_bn4_art as A  # noqa: E402

ROOT = X4.ROOT
WORK = os.path.join(ROOT, '.build', 'xnavirecipe')
OUT_C = os.path.join(ROOT, 'src', 'emu', 'xnavi_bn4.c')

# The Navis derived, in the order of docs/multirom/bn4-navis.md (The order, by cost): (its first-kind type, the
# project's name, its V1's enemy id), its V2, V3 and SP after it (BN4_NAVI_FIRST_ID's rows)
NAVIS = ((0x0A, 'GutsMan', 132), (0x32, 'ThunderMan', 148), (0x30, 'WindMan', 136), (0x0C, 'FireMan', 144), (0x2B, 'SearchMan', 140),
         (0x0D, 'AquaMan', 168),
         (0x1D, 'Roll', 128),
         (0x46, 'WoodMan', 172),
         (0x47, 'JunkMan', 164),
         (0x09, 'TopMan', 176),
         (0x0B, 'SparkMan', 192),
         (0x22, 'BurnerMan', 184),
         (0x4A, 'ColdMan', 188),
         (0x3F, 'MetalMan', 160),
         (0x29, 'LaserMan', 208),
         (0x2A, 'Duo', 224),
         (0x36, 'Bass', 228),
         (0x2D, 'KendoMan', 212),
         (0x2F, 'VideoMan', 216))

# BN4's Navi machinery (src/emu/bn4_navis.h): the pre-step, the state runner, the present (BN4_VIRUS_PRESENT, the
# families' too), the dying, the type routine's after-step, the AI data's take: BN6's Navi object does their work
NAVI4 = dict(prestep=0x080135A8, runner=0x08013DB4, present=0x08012D62, dying=0x08010F60, after=0x080143FC, take=0x0800C09A,
             set_action=0x0800C9AC, attack_end=0x0800CA28, palette=0x0800B950)
# BN4's dyings a Navi's jump table may name (BN6's Navi object's dying stands in for each: its jump table is BN6's): the
# Navis' (BN4_NAVI_DYING: a step of its own, then the families'), and the families' alone (BN4_DYING: WindMan's)
DYINGS4 = {NAVI4['dying']: 'BN4\'s Navis\' dying', 0x0801052C: 'the families\' dying (BN4_DYING), without the Navis\' step before it '
                                                             '(0x08010F60: a sound by 0x080083E8\'s table, +5 cleared)'}
# BN6's Navi generic states 0-7 (src/emu/bn6_navis.h BN6_NAVI_SPAWN_STATE to BN6_NAVI_BUBBLED), its table's first eight
GENERIC_NAVI6 = (0x08016381, 0x08017889, 0x080170C5, 0x080174FF, 0x080175B9, 0x080178B7, 0x08017689, 0x08017769)
# The engine's routines a Soul Navi's states call that BN6 has no twin of, copied with it (docs/multirom/bn4-navis.md,
# The engine's routines to port once): the reason each
NAVI_COPIED = {
    NAVI4['set_action']: 'the state set (BN4_SET_ACTION): r0 its CurAction, its sub-state and the attack\'s variables\' first u16 '
                         'cleared; no BN6 routine of its body (BN6\'s Navis set theirs inline); copied, its AI data\'s +0x70 BN6\'s +0xA0',
    NAVI4['attack_end']: 'a Soul Navi\'s attack\'s end (BN4_ATTACK_END): its requests\' bits, its flags, CurAction 6; no BN6 routine of '
                         'its body; copied, its CurAction BN6\'s 8',
    0x0800BDAA: 'the attack\'s end\'s clear of its AI data\'s +9, +0xA, +0xB, +0x30 and +0x32: no BN6 routine of its body; copied, '
                'its offsets kept (an interim: BN6\'s meaning of them for a Navi\'s AI data unread)',
    0x0800F734: 'a panel of its side at random (its table of panels\' masks by side, 0x0800F770, then the RNG), else its own: the '
                'callback GutsMan\'s decision hands his step (MegaMan\'s 67) in the attack\'s variables\' +0x1C; no BN6 routine of its '
                'body; copied, its table with it',
    0x0800FAD0: 'a free panel of its side at random (0x0800A244, then the RNG): no BN6 routine of its body; copied',
    0x0800A244: 'the free panels of a side (r0 the side, r2 and r3 the flags wanted and refused, r7 a buffer: a byte each, column | '
                'row << 4, r0 back their count): no BN6 routine of its body; copied, its panel\'s side read at BN6\'s +3 (BN4\'s +1)',
    # (FireMan's: docs/multirom/bn4-navis.md, FireMan built)
    0x0800C9FC: 'a Soul Navi\'s attack\'s end keeping the attack\'s +5 at its AI data\'s +0x3A (BN4_ATTACK_END_KEEP): no BN6 routine '
                'of its body; copied, its CurAction BN6\'s 8, its +0x3A kept at its offset (BN6\'s code never reads a Navi\'s +0x3A)',
    0x08014446: 'a moved object\'s sprite step (BN4_SPRITE_STEP: unless paused, a new animation set up and its +0x11 made its +0x10, '
                'else the sprite updated): BN6\'s nearest (0x0801BBF4) updates the sprite in the frame its animation is set up too, '
                'a frame ahead of BN4\'s; copied, its pause test BN6\'s',
    # (WoodMan's: docs/multirom/bn4-navis.md, WoodMan built)
    # (BurnerMan's: docs/multirom/bn4-navis.md, BurnerMan built)
    0x08009EF6: 'a pattern of panels highlighted (r0, r1 its panel, r2 the pattern, r3 its side: 0 forward, else back; the '
                'pattern\'s offsets from its table 0x080125B0, each panel through 0x08009DA0): BN6\'s 0x0800CCD4 takes its side '
                'packed with a direction routine (0x0800E2CE) where BN4\'s passes it plain; copied, its table BN6\'s of the same '
                'patterns (bn4_twins.DATA_TWINS)',
    # (ColdMan's: docs/multirom/bn4-navis.md, ColdMan built)
    0x080BB8A0: 'a free panel of its side picked at random (HealNavi\'s block: its side\'s two masks from its table by 0x080B3878 (BN6\'s twin 0x0800EC48), '
                'the panels found by 0x0800A0D8 into a buffer on the stack, one drawn by the RNG and swi 6; its own panel where '
                'none), ColdMan\'s state 8\'s step (0x080C9D3A): another type\'s helper, no BN6 routine of its body; copied, '
                'its table with it (NAVI_COPIED_DATA)',
    # (LaserMan's: docs/multirom/bn4-navis.md, LaserMan built)
    0x080BDD2C: 'a free panel on the other side\'s player\'s row (BurnerMan\'s block: the row by 0x0800A17A, its free panels '
                'into a buffer on the stack by 0x0800A10E, the last of them back, r0 its column and r1 its row, r0 0 where none), '
                'LaserMan\'s step\'s target (0x080BFED2): another type\'s helper, no BN6 routine of its body; copied',
    0x0800CA4A: 'a Soul Navi\'s attack\'s end with its CurAction alone (BN4_ATTACK_END_BARE: +0x10 0, CurAction 6, the attack\'s '
                'variables\' first u16 0; none of BN4_ATTACK_END\'s requests, clear or flag): no BN6 routine of its body; copied, its '
                'CurAction BN6\'s 8, its AI data\'s +0x70 BN6\'s +0xA0',
    # (Duo's: docs/multirom/bn4-navis.md, Duo built)
    0x080C3024: 'a panel near the other side\'s player at random (VideoMan\'s block: his column and row by 0x0800A192 (BN6\'s twin '
                '0x0800D06A), less one each by two draws of the RNG\'s bit 0, held to columns 1-5 and rows 1-2): Duo\'s states\' '
                'step (0x080C0DEA, 0x080C0E88), another type\'s helper, no BN6 routine of its body; copied',
}
# A panel's fields a copied routine reads after BN4's getPanel (bn4_twins.GET_PANEL) past its type (xrecipe_bn4.panel_type's):
# BN4's offset -> BN6's (bn4.h BN4_PANEL_ALLIANCE, BN6's +3)
PANEL4TO6_FIELDS = {0x01: 0x03}
# the data a copied routine of NAVI_COPIED reads, copied with it as raw bytes (bn4_twins.COPIED_DATA's way): entry -> (lo,
# hi, why), read from the ROM
NAVI_COPIED_DATA = {
    0x0800F734: (0x0800F770, 0x0800F780, 'its table of panels\' masks by side (two words a side: 0x10, 0x0F8800A0; 0x30, 0x0F880080)'),
    0x080DFF44: (0x080DFF58, 0x080DFF60, 'its table of the hits word\'s bits by side (0x00550000, 0x00AA0000)'),
    0x080BB8A0: (0x080BB8EC, 0x080BB8FC, 'its table of panels\' masks by side (two words a side: 0x10, 0x0F8800A0; 0x30, '
                                         '0x0F880080), the words 0x0800F734\'s table holds'),
}
# The AI data's blocks a Soul Navi's code names (bn4.h BN4_AI_NAVI, BN4_AI_ATTACK_VARS) and BN6's in their place
# (bn6.h BN6_T1_AI_DATA: +0x80 its state, +0xA0 its attack's variables): (BN4's first, its size, BN6's first)
AI_BLOCKS = ((0x64, 0x0C, 0x80), (0x70, 0x50, 0xA0))
# The Navis' numbers (a decision of this generator's, docs/multirom/bn4-navis.md): BN4's Navi of V1 id n at seat
# (n - 128) / 4, a fixed place each (the static model, issue #82), its AI index BN4_NAVI_AI0 + seat in BN6's grown
# Navi tables (past BN5's Navis' 32-42 and the room BN5's Darkloids keep: 48 on), its ids four from
# BN4_NAVI_ID0 + 4 * seat, past every family's ids (XV_FIRST_ID + 6 * XV_FAMILIES = 0x380) and below XV_IDS (0x400)
BN4_NAVI_AI0, BN4_NAVI_ID0 = 48, 0x380
# Their room (the owner's call of 5 November 2026; src/emu/free_space.h FREE_BN4_NAVIS, xnavi_recipe.h XN_BN4_*): their homes
# (a seat each), their code and objects' (0x20000), then what they draw and play, one room the battles share (tools/
# xnavirecipe_bn4_art.py: the coming battle's Navi's alone, filled at its start, src/emu/xnavi_bn4_art.h), to the battle sprites'
ROOM_HOMES = 0x08800000 + 0x720000
ROOM_CODE, ROOM_ART, ROOM_END = ROOM_HOMES + 0x10000, ROOM_HOMES + 0x30000, 0x08800000 + 0x790000
VERSIONS = 4
# The Navis whose records are not V1, V2, V3 and SP in a row: name -> the version byte of each of his records in a row from
# his first id, each BN6 record given his BN4 record's byte (xnavi_install.c): Bass's Bass, BassSP and BassXX (228-230: 0, 3, 1;
# docs/multirom/bn4-navis.md, Bass built)
RECORD_VERSIONS = {'Bass': (0, 3, 1)}
# ... and those past BN4's 25 seats (ids 228 on: no seat of their own), each on a seat whose Navi is not moved, his first id
# -> the seat (src/emu/bn4_navis.h BN4_NAVI_SEAT): Bass on 13, BN4's ShadeMan's (BN5's ShadeMan is the one moved)
SEATS = {228: 13}
# The collision setup's r3 BN6's actor init gives every actor (0x08016FE8: movs r3,#3), the hit bits its body's hit ORs into
# the struck's (BN6_COLL_SETUP_ARG); a Navi whose init passes another keeps its own (XNavi.coll_arg). The struck's pre-step
# reads them alike in both games (BN4's Navi pre-step 0x080135E6, BN6's 0x0801AEB2): bit 1 its flag 4, bit 2 its flag 2, a
# heavier bit (BN4's 0xFC, BN6's 0x3C, 0x20 among them) its flag 0x10 or, with bit 1, its flag 0x100
COLL_ARG6 = 3
# Their battle sprites in BN6's list 2, the Navis' (src/emu/xnavi_sprites.h XNAVI_SPRITE_BN4: past BN5's 0x20-0x2A): a seat each
NAVI_SPRITE0 = 0x40
# ... their bytes in one room the battles share, none resident in their art (docs/multirom/bn4-navis.md, Battle sprites by
# battle; src/emu/xnavi_bn4_room.h, free_space.h FREE_BN4_NAVI_SPRITE, xnavi_recipe.h XN_BN4_SPRITE): the coming battle's
# Navi's copied in from the player's ROM, unpacked; the room holds the largest, Duo's 61040 bytes. Their art ends at it
SPRITE_ROOM, SPRITE_ROOM_SIZE = 0x08800000 + 0x77C000, 0x10000


def battle_sprite_place(f, raw):
    """a Navi's battle sprite's place, as xrecipe_bn4.art_of asks it (alloc.battle_place): the room the battles share, not
    his art (a decision where it does not fit)"""
    if len(raw) > SPRITE_ROOM_SIZE:
        f.decide('room', f'its battle sprite\'s {len(raw):#x} bytes past the sprite room\'s {SPRITE_ROOM_SIZE:#x}')
    return dict(at=SPRITE_ROOM, room=SPRITE_ROOM_SIZE)


def ai_tracker(w, entry_regs):
    """the registers that point into its AI data, by offset, before each instruction (bn4_navis.track's rules: the state
    runner's r7, a +0x58 load from the object, adds of an immediate); and each instruction that makes such a pointer
    with an immediate: (its address, its form, rd, rn, BN4's offset it adds, the AI offset it makes)"""
    regs, makes, imm = dict(entry_regs), [], {}   # (imm: a register's movs, its address and value)
    for a in sorted(w.insns):
        i, f = w.insns[a], w.insns[a].form
        if f == 'adds' and len(i.f) == 3:
            rd, rs, rn = i.f
            base, num = (rs, rn) if rs in regs and rn in imm else (rn, rs) if rn in regs and rs in imm else (None, None)
            if base is not None:
                at, v = imm[num]
                makes.append((at, 'THUMB_MOVS', num, 0, v, regs[base] + v))
                regs[rd] = regs[base] + v
                imm.pop(rd, None)
                continue
        if f == 'movs':
            for r in range(8):
                if T.writes(i, r):
                    regs.pop(r, None)
            imm[i.f[0]] = (a, i.f[1])
            continue
        for r in range(8):
            if T.writes(i, r) or (f == 'bl' and r < 4):
                imm.pop(r, None)
        if f in T.MEM_FORMS and len(i.f) == 3:
            rd, rn, off = i.f
            if rn in regs and rn != rd:
                makes.append((a, 'MEM:' + f, rd, rn, off, regs[rn] + off))
            if f == 'ldr' and rn == 5 and off == 0x58:
                regs[rd] = 0
            elif f.startswith('ldr'):
                regs.pop(rd, None)
            continue
        if f == 'adds8' and i.f[0] in regs:
            makes.append((a, 'THUMB_ADDS', i.f[0], 0, i.f[1], regs[i.f[0]] + i.f[1]))
            regs[i.f[0]] += i.f[1]
            continue
        if f == 'adds3' and i.f[1] in regs:
            if i.f[2]:
                makes.append((a, 'THUMB_ADDS3', i.f[0], i.f[1], i.f[2], regs[i.f[1]] + i.f[2]))
            regs[i.f[0]] = regs[i.f[1]] + i.f[2]
            continue
        if f == 'hi_mov' and max(i.f) < 8 and i.f[1] in regs:
            regs[i.f[0]] = regs[i.f[1]]
            continue
        if f == 'bl':
            for r in (0, 1, 2, 3):
                regs.pop(r, None)
            continue
        for r in range(8):
            if T.writes(i, r):
                regs.pop(r, None)
    return makes


# the most each load or store's offset reaches (Thumb's imm5, scaled by its size)
MEM_MAX = {'ldr': 124, 'str': 124, 'ldrh': 62, 'strh': 62, 'ldrb': 31, 'strb': 31}


def mem_access(f, a, form, rd, rn, imm, off):
    """a load or store through a pointer into its AI data: where the pointer is the AI data's own (+0) and the field one of
    AI_BLOCKS, the offset BN6's (where it fits); a field out of the blocks noted for the trace's map (f.ai_fields)"""
    to = ai_offset6(off)
    if to is None:
        f.ai_fields.setdefault(off, []).append(a)
        return
    if off == imm and to != off:
        if to > MEM_MAX[form]:
            f.decide('AI data', f'{a:08X}: {form} of its AI data\'s +{off:#x} (BN6\'s +{to:#x}) past what the instruction reaches')
        else:
            f.imms.append(dict(at=a, form=X4.FORMS[form], rd=rd, rn=rn, was=imm, now=to,
                               why=f'its AI data\'s +{off:#x} in BN4, +{to:#x} in BN6 (AI_BLOCKS)'))


def ai_offset6(off):
    """BN6's offset for BN4's AI data offset `off` within a block of AI_BLOCKS, else None"""
    for lo, n, to in AI_BLOCKS:
        if lo <= off < lo + n:
            return to + off - lo
    return None


def ai_imms(f):
    """its AI data's pointers made by an immediate, given BN6's offset (AI_BLOCKS); an access out of the blocks a
    decision"""
    for e, w in sorted(f.walks.items()):
        entry = {7: 0} if e in f.state_entries else {}
        for a, form, rd, rn, imm, off in ai_tracker(w, entry):
            if form.startswith('MEM:'):
                mem_access(f, a, form[4:], rd, rn, imm, off)
                continue
            to = ai_offset6(off)
            if to is None:
                f.decide('AI data', f'{a:08X}: a pointer to its AI data\'s +{off:#x}, in no block BN6 lays out alike (AI_BLOCKS)')
                continue
            now = imm + to - off
            if form == 'THUMB_ADDS3' and now != imm:
                f.decide('AI data', f'{a:08X}: its AI data\'s +{off:#x} made by adds rd,rn,#imm3, which the installer\'s forms do not rewrite')
                continue
            if now > 0xFF:
                f.decide('AI data', f'{a:08X}: its AI data\'s +{off:#x} (BN6\'s +{to:#x}) made by an immediate too small for it')
                continue
            if now != imm:
                f.imms.append(dict(at=a, form=form, rd=rd, rn=rn, was=imm, now=now,
                                   why=f'its AI data\'s +{off:#x} in BN4, +{to:#x} in BN6 (AI_BLOCKS)'))


def panel_fields(f):
    """a panel's side read after BN4's getPanel, BN6's offset (PANEL4TO6_FIELDS)"""
    for e, w in sorted(f.walks.items()):
        addrs = sorted(w.insns)
        for k, a in enumerate(addrs):
            i = w.insns[a]
            if i.form != 'bl' or i.target != bn4_twins.GET_PANEL:
                continue
            for b in addrs[k + 1:k + 6]:
                j = w.insns[b]
                if j.form in ('ldrb', 'strb') and j.f[1] == 0 and j.f[2] in PANEL4TO6_FIELDS:
                    to = PANEL4TO6_FIELDS[j.f[2]]
                    f.imms.append(dict(at=b, form=X4.FORMS[j.form], rd=j.f[0], rn=0, was=j.f[2], now=to,
                                       why=f'a panel\'s side: BN4 +{j.f[2]:#x}, BN6 +{to:#x}'))
                if j.form == 'bl' or T.writes(j, 0):
                    break


# A side's player read inline from the battle state: the families' generator's port (xrecipe_bn4.battle_players), his too
PLAYERS4, PLAYERS6, battle_players = X4.PLAYERS4, X4.PLAYERS6, X4.battle_players


def set_action_imms(f):
    """its calls to the state set (r0 the CurAction, a movs): BN4's own from 6 BN6's from 8"""
    for e, w in sorted(f.walks.items()):
        for site, t in sorted(w.bls.items()):
            if t != NAVI4['set_action']:
                continue
            v, chain = T.back_value(w, site, 0)
            if v is None or len(chain) != 1 or chain[0][1] != 'movs':
                f.decide('curaction', f'{site:08X}: the state set with r0 from {chain}')
            elif v >= 6:
                f.imms.append(dict(at=chain[0][0], form='THUMB_MOVS', rd=0, rn=0, was=v, now=v + 2,
                                   why=f'CurAction {v} set (BN4_SET_ACTION\'s r0)'))


def navi_init(f):
    """its init's calls past what BN6's Navi init does by its records (the sprite, shadow, palette, facing, collision): a
    decision each, the AI data's take dropped (BN6's pool)"""
    w = T.walk(f.b4, f.init, region=(f.lo, f.hi))
    std = X4.INIT_STD | {NAVI4['take'], NAVI4['palette']}
    setup = [s for s, t in w.bls.items() if t == X4.BN4['setup_coll']]
    args = [T.back_value(w, setup[0], r)[0] for r in (1, 2, 3)] if len(setup) == 1 else None
    done = I.init_calls(f.b4, f, w, args, setup)
    tail = I.init_tail(f, w, done, std)
    for site, t in sorted(w.bls.items()):
        if site in done:
            continue
        if t == NAVI4['take']:
            f.notes.append(f'{site:08X}: its init takes its side\'s AI data (BN4_AI_TAKE): dropped, BN6\'s Navi init takes one from the pool')
        elif t not in std and not (tail and site >= tail):
            f.decide('init', f'{site:08X}: its init calls {t:08X}, which BN6\'s Navi init makes nothing of')
    navi_palette(f, w)
    f.coll_arg = args[2] if args and args[2] is not None and args[2] != COLL_ARG6 else 0
    f.notes.append(f'its collision set up with {args}: BN6\'s actor init passes r3 {COLL_ARG6}, so its own '
                   f'{"is written over at its spawn\'s end (XNavi.coll_arg)" if f.coll_arg else "is the same"}')
    return w


def navi_palette(f, w):
    """its palette from its init's call of BN4's Navi palette (BN4_NAVI_PALETTE, r0 a number: the byte of
    BN4_NAVI_PALETTE_NUMBERS for it times the byte of BN4_NAVI_PALETTE_VERSIONS for its version, +4): V1's palette 0 given
    as BN6's step 0, which BN6's actor init (0x0800F334: its table by the version times AI data +3) makes 0 for every
    version; a version whose BN4 palette is not 0 (SP's) set at its spawn's end over that 0 (XNavi.palettes, a byte a
    version: xnavi_init.c; docs/multirom/bn4-navis.md, Roll's versions)"""
    f.palettes = 0
    sites = [s for s, t in w.bls.items() if t == NAVI4['palette']]
    if not sites:
        return navi_palette_set(f, w)
    if len(sites) != 1:
        return
    k, _ = T.back_value(w, sites[0], 0)
    pw = T.walk(f.b4, NAVI4['palette'], limit=0x10)
    if k is None or sorted(pw.lits.values()) != sorted(PALETTE4):
        f.decide('struct1', f'{sites[0]:08X}: its palette from BN4_NAVI_PALETTE with r0 {k}')
        return
    pal = [f.b4.bytes(PALETTE4[0] + k, 1)[0] * f.b4.bytes(PALETTE4[1] + v, 1)[0] for v in range(VERSIONS)]
    if pal[0]:
        f.decide('struct1', f'{sites[0]:08X}: its V1\'s palette {pal[0]} (BN4_NAVI_PALETTE\'s {k}), BN6\'s step 0 gives 0')
        return
    f.s1['palette'] = 0
    f.palettes = sum(p << 8 * v for v, p in enumerate(pal)) if max(pal) <= 0xFF else 0
    odd = ', '.join(f'version {v} {p}' for v, p in enumerate(pal) if p)
    f.notes.append(f'its palette: BN4_NAVI_PALETTE\'s {k}, V1\'s 0, BN6\'s step 0' +
                   (f' (BN4 gives {odd}: set at its spawn\'s end, XNavi.palettes)' if odd else ' for every version'))


# The other build's palette (TopMan's 0x080B68F2, SparkMan's, BurnerMan's): movs r0,#a; ldrb r1,[r5,#4] (its version); cmp
# r1,#v; bne; movs r0,#b; then BN4's palette set (0x08002DEC) itself: palette a for every version but v's, b
PALETTE_BY_ONE = ('movs', 'ldrb', 'cmp', 'bcc', 'movs')


def navi_palette_set(f, w):
    """its palette set by BN4's palette set with r0 a for every version but one (PALETTE_BY_ONE: the other build's, no
    BN4_NAVI_PALETTE): V1's 0 as BN6's step 0, the one's at its spawn's end (XNavi.palettes), as navi_palette's"""
    sites = [s for s, t in w.bls.items() if t == X4.BN4['palette']]
    if len(sites) != 1:
        return
    if palette_by_two(f, w, sites[0]):
        return
    prev = [w.insns[a] for a in sorted(w.insns) if a < sites[0]][-5:]
    if tuple(i.form for i in prev) != PALETTE_BY_ONE or prev[0].f[0] != 0 or tuple(prev[1].f) != (1, 5, 4) or \
            prev[2].f[0] != 1 or prev[4].f[0] != 0:
        return
    a, v, b = prev[0].f[1], prev[2].f[1], prev[4].f[1]
    pal = [b if k == v else a for k in range(VERSIONS)]
    if pal[0]:
        f.decide('struct1', f'{sites[0]:08X}: its V1\'s palette {pal[0]}, BN6\'s step 0 gives 0')
        return
    f.s1['palette'] = 0
    f.palettes = sum(p << 8 * k for k, p in enumerate(pal))
    odd = ', '.join(f'version {k} {p}' for k, p in enumerate(pal) if p)
    f.notes.append(f'{sites[0]:08X}: its palette set by version (PALETTE_BY_ONE), V1\'s 0, BN6\'s step 0' +
                   (f' (BN4 gives {odd}: set at its spawn\'s end, XNavi.palettes)' if odd else ' for every version'))


# ... and Bass's (0x080C46D6): movs r0,#0; ldrb r1,[r5,#4]; cmp r1,#v; bne; movs r0,#b; b; cmp r1,#0; beq; movs r0,#c; then
# BN4's palette set: palette b for version v, 0 for V1, c for every other
PALETTE_BY_TWO = ('movs', 'ldrb', 'cmp', 'bcc', 'movs', 'b', 'cmp', 'bcc', 'movs')


def palette_by_two(f, w, site):
    """its palette set as PALETTE_BY_TWO (Bass's: his SP's 7, his XX's 9): V1's 0 as BN6's step 0, the others' at its spawn's
    end (XNavi.palettes), as navi_palette_set's; True where so"""
    prev = [w.insns[a] for a in sorted(w.insns) if a < site][-9:]
    if tuple(i.form for i in prev) != PALETTE_BY_TWO or tuple(prev[0].f) != (0, 0) or tuple(prev[1].f) != (1, 5, 4) or \
            prev[2].f[0] != 1 or prev[4].f[0] != 0 or tuple(prev[6].f) != (1, 0) or prev[8].f[0] != 0:
        return False
    v, b, c = prev[2].f[1], prev[4].f[1], prev[8].f[1]
    pal = [b if k == v else 0 if k == 0 else c for k in range(VERSIONS)]
    f.s1['palette'] = 0
    f.palettes = sum(p << 8 * k for k, p in enumerate(pal))
    f.notes.append(f'{site:08X}: its palette set by version (PALETTE_BY_TWO), V1\'s 0, BN6\'s step 0 (BN4 gives ' +
                   ', '.join(f'version {k} {p}' for k, p in enumerate(pal) if p) + ': set at its spawn\'s end, XNavi.palettes)')
    return True


# BN4_NAVI_PALETTE's tables (bn4_navis.h): the byte by its number, the byte by the version (+4) it is multiplied by
PALETTE4 = (0x0800B9B1, 0x0800B9AC)


# ---- a call after the state runner (FireMan's; docs/multirom/bn4-navis.md, FireMan built); what its init does past BN6's
# actor init, its companions among it, is tools/xnavirecipe_bn4_init.py's ----

# Duo's own pre-step (BN4_NAVI_PRESTEP_DUO: BN4's Navi pre-step without its panels' and statuses' chores and with no flinch
# from a heavy hit) and BN6's bosses' (BN6_NAVI_PRESTEP_D) that stands in for it (navi_update)
PRESTEP_DUO, PRESTEP6_BOSSES = 0x0801374A, 'XN_BN4_PRESTEP_BOSS_ENTRY'


def navi_update(f, tw, uw):
    """its type routine's and update's calls: BN4's Navi after-step after its jump table's entry (GutsMan's), or in its update
    after its own call past the runner (FireMan's: pre-step, runner, his call, after-step, present); that call is BN6's post
    hook (table 5, which BN6's Navi frame 0x080F36A8 runs after its status dispatcher, as BN4's runs it after the runner)"""
    f.post = f.pre = None
    f.pre_r4 = False
    f.pres, f.posts = [], []
    f.prestep6 = PRESTEP6
    tcalls = [t for _, t in sorted(tw.bls.items())]
    calls = [t for _, t in sorted(uw.bls.items())]
    if tcalls == [NAVI4['after']] and calls == [NAVI4['prestep'], NAVI4['runner'], NAVI4['present']]:
        return
    if tcalls == [NAVI4['after']] and len(calls) >= 4 and calls[0] == NAVI4['prestep'] and calls[-2:] == [NAVI4['runner'], NAVI4['present']] \
            and all(f.lo <= t < f.hi for t in calls[1:-2]):
        I.navi_pres(f, uw)
        return
    if tcalls == [NAVI4['after']] and len(calls) >= 5 and calls[:3] == [NAVI4['prestep'], NAVI4['runner'], NAVI4['present']] \
            and all(f.lo <= t < f.hi for t in calls[3:]):
        # (VideoMan's 0x080C2D88 and 0x080C2DF4 after his present: docs/multirom/bn4-navis.md, VideoMan built)
        I.navi_pres(f, uw, posts=True)
        return
    if tcalls == [NAVI4['after']] and calls[1:] == [NAVI4['prestep'], NAVI4['runner'], NAVI4['present']] and f.lo <= calls[0] < f.hi:
        # (Roll's 0x080BC340: her summons' words let go where their HP is 0. BN6's hook A runs after its pre-step, BN4's call
        # before it: the pre-step reads and writes her own collision and statuses alone, the call her +0x60 and +0x64 and her
        # summons' HP, so the order is not seen)
        f.pre = calls[0]
        f.notes.append(f'its update calls {calls[0]:08X} before its pre-step: BN6\'s hook A (table 2, which BN6\'s Navi frame runs '
                       'after its pre-step, 0x080F368C), the two touching nothing of each other\'s')
        return
    if tcalls == [NAVI4['after']] and calls[-3:] == [NAVI4['prestep'], NAVI4['runner'], NAVI4['present']] and len(calls) >= 5 and \
            calls[0] == STOP4 and all(f.lo <= t < f.hi for t in calls[1:-3]) and stop_gate(uw):
        # (LaserMan's 0x080BFB6E: bl 0x08007948; bne past his two calls to his pre-step. BN6's hook A runs after its pre-step, BN4's
        # calls before it: his calls read and write his +0x22 and +0x60 to +0x68 and spawn his effects, the pre-step his own
        # collision and statuses alone, so the order is not seen; the gate the dispatch's time-stop test, held at the fight's
        # first frame too, as BurnerMan's calls' (STOP_GATED))
        f.pres = [(STOP4, 'gate')] + [(t, None) for t in calls[1:-3]]
        f.pre_r4 = True   # (r4 as BN4's object runner leaves it: his strike's spawn keeps it, 0x080BFCC8; laserman_v1 at t1001)
        f.notes.append('its update calls ' + ', '.join(f'{t:08X}' for t in calls[1:-3]) + ' before its pre-step, past the battle\'s '
                       'time-stop test (0x08007948, bne to its pre-step): BN6\'s hook A (table 2, after its pre-step, 0x080F368C), '
                       'a shim of its home making the test (XV_FIGHT_STOP, a gate: XN_R0_GATE) and them in turn (XNavi.pre)')
        return
    if not tcalls and len(calls) == 5 and calls[:2] == [NAVI4['prestep'], NAVI4['runner']] and calls[3:] == \
            [NAVI4['after'], NAVI4['present']] and f.lo <= calls[2] < f.hi:
        f.post = calls[2]
        f.notes.append(f'its update calls {calls[2]:08X} after its state runner: BN6\'s post hook (table 5); its after-step in its '
                       'update, before the present, BN6\'s after its present in its Navi object\'s routine (0x080F3664)')
        return
    if tcalls == [NAVI4['after']] and len(calls) == 4 and calls[:3] == [NAVI4['prestep'], NAVI4['runner'], NAVI4['present']] and \
            f.lo <= calls[3] < f.hi:
        # (Bass's 0x080C4E4E, after the present: his XX's barrier. BN6's post hook runs before its present; BN4's present
        # (0x08012D62) writes his collision's +0xD, +0xF, +0x26, +0x28-0x57 and +0x80, and the call reads its +4 and +0x20 alone)
        f.post = calls[3]
        f.notes.append(f'its update calls {calls[3]:08X} after its present: BN6\'s post hook (table 5, after its status dispatcher '
                       'and before its present), the call reading none of its collision\'s fields the present writes')
        return
    if tcalls == [NAVI4['after']] and calls == [PRESTEP_DUO, NAVI4['runner'], NAVI4['present']]:
        f.prestep6 = PRESTEP6_BOSSES
        f.notes.append(f'its pre-step its own ({PRESTEP_DUO:08X}, BN4_NAVI_PRESTEP_DUO): BN6\'s bosses\' (BN6_NAVI_PRESTEP_D, '
                       'Gregar\'s and Falzar\'s) call for call in its place without its panels\' and statuses\' chores, as BN4\'s '
                       'leaves BN4\'s of that place out (0x0801309E, 0x08012DF8, 0x08012FF2, 0x080132E6, 0x0801335A, 0x0800B08E): '
                       'a shim of the project\'s, XN_BN4_PRESTEP_BOSS (xnavi_init.c); the same hits read without a flinch (BN6\'s '
                       '0x0801AF0E, BN4\'s inline) and the same status tail (0x0801A58E, BN4\'s 0x08013498)')
        return
    f.decide('pre-step', f'its type routine calls {tcalls} and its update {", ".join(f"{t:08X}" for t in calls)}, not BN4\'s '
                         'Navi pre-step, runner and present, with its after-step in its type routine or after a call of its own')


# BN4's battle time-stop test (its flags' bit 4; xnavirecipe_bn4_objects.STOP4)
STOP4 = 0x08007948


def stop_gate(uw):
    """whether its update's call of STOP4 is followed by a bne to its call of the pre-step (its calls between skipped while time
    is stopped)"""
    stop = next(a for a, t in uw.bls.items() if t == STOP4)
    pre = next(a for a, t in uw.bls.items() if t == NAVI4['prestep'])
    i = uw.insns.get(stop + 4)
    return i is not None and i.form == 'bcc' and i.text.startswith('bne') and i.target == pre


# Tables of CurActions its states write by an index (ldrb rX,[table,rI], then strb rX,[r5,#9]): the store -> (table, entries,
# why); each entry of its own states (6 on) given BN6's number (8 on), the table's bytes
ACTION_TABLES = {
    0x080C2BFC: (0x080C2C50, 2, "VideoMan's decision (0x080C2BDC): his attacks FastFwd (10) and Rewind (11) in turn by his +0x83"),
}


def action_tables(b4, f):
    """ACTION_TABLES' tables: each entry BN6's CurAction, the curaction decision for the store answered"""
    for at, (v, n, why) in ACTION_TABLES.items():
        if not any(at in w.insns for w in f.walks.values()):
            continue
        for k in range(n):
            a = b4.u8(v + k)
            if a >= 6:
                f.bytes.append((v + k, a, a + 2, f'its CurAction {a} by an index ({why}): BN6\'s {a + 2}'))
        f.decisions = [d for d in f.decisions if not (d[0] == 'curaction' and d[1].startswith(f'{at:08X}:'))]
        f.notes.append(f'{at:08X}: its CurAction from a table ({v:08X}, {why}), its entries BN6\'s')


def action_subs(f):
    """its own CurAction made an index (ldrb rX,[r5,#9], then subs rX,#n, n one of its own states: VideoMan's 0x080C30C2 and
    0x080C30D2, FastFwd's 10 and Rewind's 11 made 0 and 1): the subs BN6's number, so the index is as BN4's"""
    for e, w in sorted(f.walks.items()):
        if not f.lo <= e < f.hi:
            continue
        addrs = sorted(w.insns)
        for k, a in enumerate(addrs):
            i = w.insns[a]
            if i.form != 'ldrb' or tuple(i.f[1:]) != (5, 9) or k + 1 >= len(addrs):
                continue
            j = w.insns[addrs[k + 1]]
            if j.form == 'subs8' and j.f[0] == i.f[0] and 6 <= j.f[1] <= 0xF:
                f.imms.append(dict(at=j.at, form='THUMB_SUBS', rd=j.f[0], rn=0, was=j.f[1], now=j.f[1] + 2,
                                   why=f'its CurAction less {j.f[1]}, its first own state of the two it tells apart: BN6\'s {j.f[1] + 2}'))


def own_table_sprites(b4, f):
    """a table's kind its moved object draws his own battle sprite by (list 2, his init's number: VideoMan's third kind 0x02's
    kind 43, 0x080CD5D0): BN6's list 2 at his seat's number (NAVI_SPRITE0, XNAVI_SPRITE_BN4), the entry's byte; the sprite
    decision answered"""
    to = NAVI_SPRITE0 + f.slot
    for d in list(f.decisions):
        m = re.match(r'([0-9A-F]{8}): its table\'s kind (\d+) draws 2:(0x[0-9a-f]+), which', d[1]) if d[0] == 'sprite' else None
        if not m or int(m.group(3), 16) != f.s1['index'] or f.s1['list'] != 2:
            continue
        at, num = int(m.group(1), 16), int(m.group(3), 16)
        if b4.u8(at + 1) != num:
            continue
        if to != num:
            f.bytes.append((at + 1, num, to, f'its table\'s kind {m.group(2)}: his own battle sprite, list 2 {num:#x} in BN4, {to:#x} in '
                                             'BN6 (XNAVI_SPRITE_BN4)'))
        f.decisions.remove(d)
        f.notes.append(f'{at:08X}: its table\'s kind {m.group(2)} draws his own battle sprite: BN6\'s list 2 {to:#x}')


# Spawns of a moved fourth-kind object whose sprite its spawner's r4 names (its +4 the list's offset, +5 the number: its init
# loads them, 0x080E4F88-0x080E4F8C): the movs of the number in r4's making -> (the load in the object it answers, why); his
# own battle sprite (list 2, his init's number) BN6's at his seat's
OWN_SPRITE_WORDS = {
    0x080C2CCE: (0x080E4F8C, "VideoMan's afterimage (the fourth kind 0x28, by 0x080C2CC2): r4 his side, 0, his battle sprite's "
                             "number and list 2's offset, a byte each from the top"),
}


def own_sprite_words(f):
    to = NAVI_SPRITE0 + f.slot
    for at, (load, why) in OWN_SPRITE_WORDS.items():
        i = next((w.insns[at] for w in f.walks.values() if at in w.insns), None)
        if i is None:
            continue
        if i.form != 'movs' or i.f[1] != f.s1['index'] or f.s1['list'] != 2:
            f.decide('sprite', f'{at:08X}: not the movs of his battle sprite\'s number OWN_SPRITE_WORDS reads')
            continue
        if to != i.f[1]:
            f.imms.append(dict(at=at, form='THUMB_MOVS', rd=i.f[0], rn=0, was=i.f[1], now=to,
                               why=f'its object\'s sprite: his own battle sprite, list 2 {i.f[1]:#x} in BN4, {to:#x} in BN6 ({why})'))
        f.decisions = [d for d in f.decisions if not (d[0] == 'sprite' and d[1].startswith(f'{load:08X}:'))]
        f.notes.append(f'{at:08X}: its object draws his own battle sprite by its spawn\'s r4: BN6\'s list 2 {to:#x}')


# Tables of its moved objects' kinds whose bytes name a list 4 sprite their code loads (r1 a movs of 0x10, r2 a byte of the
# entry): its address -> its entries' size, the number's place in an entry, the loads, why; each kind its code spawns (the
# spawns' r4 of the type whose region holds the load) its sprite copied and its byte given the copy's
SPRITE_TABLES = {
    0x080D013C: dict(entry=6, number=0, loads=(0x080D019E,),
                     why='the third kind\'s 0x1A\'s kinds (6 bytes each, its sprite\'s number first), read by its init by +4 '
                         '(0x080D018C, kept at its +0x60)'),
}


def sprite_tables(b4, f, alloc):
    """the kinds' sprites of SPRITE_TABLES its code loads, copied (list 4), each kind's byte the copy's"""
    for v, t in SPRITE_TABLES.items():
        ty = next((x for x, m in f.moved3.items() if all(m['lo'] <= a < m['hi'] for a in t['loads'])), None)
        if ty is None:
            continue
        m = f.moved3[ty]
        sp = {e for e, w in f.walks.items() if m['lo'] <= e < m['hi'] and any(x in X4.SPAWNERS4 for x in w.bls.values())}
        kinds = sorted({T.back_value(w, site, 4)[0] for w in f.walks.values() for site, x in w.bls.items() if x in sp} - {None})
        for k in kinds:
            at = v + t['entry'] * (k & 0xFF) + t['number']
            num = b4.u8(at)
            s = X4.list4_sprite(b4, f, alloc, num)
            if s is None:
                f.decide('sprite', f'{at:08X}: its table\'s kind {k} draws 4:{num:#x}, which the generator moves none of')
                continue
            f.bytes.append((at, num, s['to_index'], f'its table\'s kind {k & 0xFF}: list 4 {num:#x} in BN4, {s["to_index"]:#x} copied'))
        f.notes.append(f'its third-kind {ty:#x}\'s kinds by its table {v:08X}: {", ".join(str(k & 0xFF) for k in kinds)} (its spawns\' r4)')
        f.decisions = [d for d in f.decisions if not (d[0] == 'sprite' and any(d[1].startswith(f'{a:08X}:') for a in t['loads']))]


# A barrier or aura set (BN4_BARRIER_SET, r0 its kind) and BN6's (BN6_BARRIER_SET, bn6_chips.h): BN4's kinds numbered otherwise,
# each given BN6's of the same row (HP, aura, frames: BN4_BARRIER_KINDS, BN6_BARRIER_KINDS), its kind at its collision's +4,
# BN6's +6 (COLL4TO6), its HP's u16 at +0x20, BN6's u8 at +0x16
BARRIER4, BARRIER6, KINDS4, KINDS6 = 0x08012DCE, 0x0801A7CC, (0x080185E0, 8), (0x08020B2C, 14)
# ... his reads of its HP through a register (movs rN,#0x20; ldrb rN,[rC,rN]: Bass's XX's barrier come back, 0x080C4E70)
BARRIER_HP_MOVS = {0x080C4E70: 'his barrier\'s HP read (+0x20 in BN4, a u16 read by its low byte; BN6\'s u8 at +0x16)'}


def barriers(f):
    """its barrier sets (BARRIER4) aimed at BN6's, each r0's movs given BN6's kind of the same row; its reads of the barrier's
    HP through a register given BN6's place (BARRIER_HP_MOVS)"""
    if BARRIER4 not in f.calls:
        return
    rows = lambda rom, t: [tuple(rom.u16(t[0] + 6 * k + 2 * j) for j in range(3)) for k in range(t[1])]
    r4, r6 = rows(f.b4, KINDS4), rows(f.b6, KINDS6)
    for e, w in sorted(f.walks.items()):
        for site, t in sorted(w.bls.items()):
            if t != BARRIER4:
                continue
            v, chain = T.back_value(w, site, 0)
            to = r6.index(r4[v]) if v is not None and v < len(r4) and r4[v] in r6 else None
            if to is None or len(chain) != 1 or chain[0][1] != 'movs':
                f.decide('barrier', f'{site:08X}: a barrier of kind {v} ({chain}), no kind of BN6\'s of its row')
                continue
            if to != v:
                f.imms.append(dict(at=chain[0][0], form='THUMB_MOVS', rd=0, rn=0, was=v, now=to,
                                   why=f'a barrier\'s kind: BN4\'s {v} {r4[v]}, BN6\'s {to} of the same row (BN6_BARRIER_KINDS)'))
    f.aim[BARRIER4] = (BARRIER6, 'BN4_BARRIER_SET: BN6_BARRIER_SET, the same work at BN6\'s places (its kind +6, its HP +0x16, its '
                                 'aura +0x17, its frames +0x1A, its mark +0x14), each kind given BN6\'s of its row')
    for at, why in BARRIER_HP_MOVS.items():
        w = next((w for w in f.walks.values() if at in w.insns), None)
        if w is None:
            continue
        i = w.insns[at]
        if i.form != 'movs' or i.f[1] != 0x20:
            f.decide('barrier', f'{at:08X}: not the movs of 0x20 BARRIER_HP_MOVS names ({i.text})')
            continue
        f.imms.append(dict(at=at, form='THUMB_MOVS', rd=i.f[0], rn=0, was=0x20, now=0x16, why=why))


# The engine's routines its code calls whose work has no place in a run, aimed at BN6's empty routine: why each
DROPPED = {
    0x08025048: 'BN4\'s event flag set (r0 << 8 | r1, its bit in the flags at r10\'s +0x48): Bass\'s deleted state sets BN4\'s '
                'flag 0x6F where a version past V1 is deleted (0x080C4792), a story flag of BN4\'s, which BN6\'s flags of that number '
                'are not; dropped',
}


def dropped_calls(f):
    for t, why in DROPPED.items():
        if t in f.calls:
            f.aim[t] = (X4.NULLSUB6 & ~1, why)


# His objects' spawn words naming his own battle sprite (list 2 at his init's number, a byte of a spawn's r4 the object loads
# its sprite by: Bass's afterimage, the fourth kind's 0x28, its +4 the list and +5 the number, loaded at 0x080E4F8C): the movs
# of the number -> why
OWN_SPRITE_MOVS = {0x080DBB9E: 'his afterimage\'s sprite (the fourth kind\'s 0x28, spawned by the third kind\'s 0x73 with r4 side, '
                               'animation, number, list 2)'}
OWN_SPRITE_LOADS = {0x080E4F8C: 0x080DBB9E}   # (the load by the spawn's bytes, answered by the movs)


def own_sprite_movs(f):
    for at, why in OWN_SPRITE_MOVS.items():
        w = next((w for w in f.walks.values() if at in w.insns), None)
        if w is None:
            continue
        i = w.insns[at]
        if i.form != 'movs' or i.f[1] != f.s1['index']:
            f.decide('sprite', f'{at:08X}: not the movs of his battle sprite\'s number OWN_SPRITE_MOVS names ({i.text})')
            continue
        if f.own_sprite_to != i.f[1]:
            f.imms.append(dict(at=at, form='THUMB_MOVS', rd=i.f[0], rn=0, was=i.f[1], now=f.own_sprite_to,
                               why=f'{why}: his own battle sprite, list 2 {i.f[1]:#x} in BN4, {f.own_sprite_to:#x} in BN6 (XNAVI_SPRITE_BN4)'))
    for load, movs in OWN_SPRITE_LOADS.items():
        if any(movs in w.insns for w in f.walks.values()):
            f.decisions = [d for d in f.decisions if not (d[0] == 'sprite' and d[1].startswith(f'{load:08X}:'))]


def later_regions(f, pairs):
    """its calls with no twin into a region moved after the walk that met them (Bass's 0x080CD708, a leaf of the third kind's
    0x02 he moves): walked as its own, no more calls out"""
    out = {t for t in f.calls if X4.own_region(f, t) is not None and t != f.update and pairs.twin(t)[0] is None}
    for t in out:
        del f.calls[t]
    return out


def derive(b4, b6, pairs, ty, name, first, alloc):
    f = X4.Family(ty, name, first)
    f.b4, f.b6, f.navi_data, f.ai_fields = b4, b6, {}, {}
    seat = SEATS.get(first, (first - 128) // 4)
    f.versions = RECORD_VERSIONS.get(name, tuple(range(VERSIONS)))
    f.slot, f.ai, f.first_id = seat, BN4_NAVI_AI0 + seat, BN4_NAVI_ID0 + 4 * seat
    f.home = ROOM_HOMES + X4.XV_HOME_SIZE * seat
    f.own_sprite_to = NAVI_SPRITE0 + seat
    A.begin(f, alloc, ROOM_ART)
    f.lo, f.hi = X4.region_of(b4, ty)
    f.regions, f.roots, f.regions_roots = [(f.lo, f.hi, None), (N.PLAYER, N.PLAYER_END, 'MegaMan')], [], []
    tt, tw, ents = X4.type_table(b4, f)
    if not ents:
        f.decide('type', f'its routine ({f.lo:08X}) names no jump table of three')
        return f
    f.type_table, f.init, f.update = tt, ents[0] & ~1, ents[1] & ~1
    if ents[2] & ~1 not in DYINGS4:
        f.decide('type', f'its dying entry is {ents[2]:08X}, not BN4\'s Navis\' {NAVI4["dying"]:08X}')
    uw = T.walk(b4, f.update, region=(f.lo, f.hi))
    navi_update(f, tw, uw)
    site = [s for s, t in uw.bls.items() if t == NAVI4['runner']]
    f.st = T.back_value(uw, site[0], 0)[0] if site else None
    states = X4.table_at(b4, f.st, f.lo, f.hi, 24) if f.st else []
    f.states = [('BN6', a) for a in GENERIC_NAVI6]
    I.own_generic(b4, f, states, N.NAVI_GENERIC, GENERIC_NAVI6)
    f.own = states[6:]
    f.states += [('OWN', x | 1) for x in f.own]
    f.megaman = [k for k, x in enumerate(f.own, 6) if N.PLAYER <= x & ~1 < N.PLAYER_END]
    f.state_entries = {x & ~1 for x in f.own} | {x[1] & ~1 for x in f.states[:6] if x[0] == 'OWN'}
    f.s1 = X4.struct1_of(b4, f, f.init)
    navi_init(f)
    if f.s1['palette'] is not None:
        f.decisions = [d for d in f.decisions if not (d[0] == 'struct1' and d[1].endswith('gives no palette the generator reads'))]
    del f.walks[f.init]
    f.roots += [r for r in (f.post, f.pre, getattr(f, 'init_tail', 0)) if r] + [t for t, v in f.pres if v != 'gate'] + [t for t, _ in f.posts]
    S.split_regions(f)
    f.dead = [(f.lo, tw), (f.init, T.walk(b4, f.init, region=(f.lo, f.hi))), (f.update, uw)]
    saved = dict(bn4_twins.COPIED)
    bn4_twins.COPIED.update(NAVI_COPIED)
    bn4_twins.COPIED.update(C.COPIED)
    try:
        roots = [x & ~1 for x in f.own] + f.roots
        I.cut_before(b4, f)
        while roots:
            X4.walk_code(b4, f, roots, {f.type_table, f.st} | set(I.UNWALKED_TABLES), pairs)
            roots = sorted((callbacks(b4, f) | C.copied_entries(f) | C.moved4(b4, f, pairs) | C.hide_roots(f) | later_regions(f, pairs))
                           - set(f.walks))
        I.cut_after(f)
        C.t4_regions(f)
        C.t3_kind_regions(f)
    finally:
        bn4_twins.COPIED.clear()
        bn4_twins.COPIED.update(saved)
    # (MegaMan's routines its states reach are copied as routines, not his block whole)
    f.copied = sorted(set(f.copied) | {e for e in f.walks if N.PLAYER <= e < N.PLAYER_END})
    f.regions = [r for r in f.regions if r[2] != 'MegaMan']
    # (a copied routine within a region it moves is that region's code: ThunderMan's leaf 0x080D97F8 in SearchMan's third-kind 0x60)
    f.copied = [e for e in f.copied if X4.own_region(f, e) is None]
    tables_of(b4, f)
    C.actors(b4, f, pairs)
    C.banner(f)
    f.mm_bytes = sum(i.size for e, w in f.walks.items() if N.PLAYER <= e < N.PLAYER_END for i in w.insns.values())
    X4.side_sites(f)
    X4.scan(f)
    X4.saved_actions(f)
    far_loads(f)
    # (the state set's own store of r0 is its callers' CurAction: set_action_imms gives each call's)
    f.decisions = [d for d in f.decisions if not (d[0] == 'curaction' and d[1].startswith(f'{NAVI4["set_action"]:08X}:'))]
    ai_imms(f)
    panel_fields(f)
    battle_players(f)
    set_action_imms(f)
    action_tables(b4, f)
    action_subs(f)
    S.summon(b4, f, alloc, {}, getattr(alloc, 'families', []))
    X4.spawns_of(f, alloc)
    I.spawns1(f, alloc)
    C.spawns4(f, alloc)
    I.companion_modes(f)
    C.fight_gates(f)
    C.hide_steps(f)
    C.runner_r4(f)
    C.kept_17(f)
    C.battle_obstacles(f)
    C.panel_args(f)
    C.push_bits(f)
    barriers(f)
    dropped_calls(f)
    C.fade_waits(b4, f)
    X4.pair_calls(f, pairs)
    navi_records(b4, f)
    saved = dict(bn4_twins.COPIED_DATA)
    bn4_twins.COPIED_DATA.update(f.navi_data)
    bn4_twins.COPIED_DATA.update(NAVI_COPIED_DATA)
    try:
        X4.blocks_of(b4, f, alloc)
    finally:
        bn4_twins.COPIED_DATA.clear()
        bn4_twins.COPIED_DATA.update(saved)
    X4.words_of(f, pairs)
    navi_art(b4, b6, f, alloc)
    I.companion_art(b4, f, alloc)
    C.list_tables(b4, f, alloc, f.table_kinds)
    C.t3_list_tables(b4, f, alloc)
    own_table_sprites(b4, f)
    own_sprite_words(f)
    sprite_tables(b4, f, alloc)
    C.t4_sprite_tables(b4, f, alloc)
    C.list5_sprites(b4, b6, f, alloc)
    own_sprite_rows(f)
    C.effects_of(b4, b6, f, alloc, {x[1] for x in NAVIS})
    A.own_rows(f, alloc)
    pool = SND.pool_of(b4, b6, f)
    saved = dict(X4.SOUND_SLOTS)
    X4.SOUND_SLOTS.update(pool)
    try:
        X4.sounds_of(b4, b6, f)
        SND.table_sounds(b4, b6, f)
        C.wide_movs(f, pool)
        C.lit_sounds(f, pool)
        f.numbers.sort()
        SND.wide_sounds(f)
    finally:
        X4.SOUND_SLOTS.clear()
        X4.SOUND_SLOTS.update(saved)
    SND.songs_of(b4, f, pool, alloc)
    A.end(f, alloc)
    own_sprite_movs(f)
    if getattr(f, 'summon', None):
        f.summon['sound'] = pool.get(f.summon['sound4'], X4.SOUND_SLOTS.get(f.summon['sound4']))
        if f.summon['sound'] is None and X4.song_sig(b4, X4.BN4['songs'], f.summon['sound4']) != X4.song_sig(b6, X4.SONGS6, f.summon['sound4']):
            f.decide('summon', f'its sound {f.summon["sound4"]:#x} has no slot')
        f.summon['sound'] = f.summon['sound'] or f.summon['sound4']
    seen, out = set(), []
    for i in sorted(f.imms, key=lambda x: x['at']):
        if i['at'] not in seen:
            seen.add(i['at'])
            out.append(i)
    f.imms = out
    return f


# Odd literals into its block that are no routine: a table of bytes at an odd address (KendoMan's panel offsets, each a column
# and a row byte pair ended by 0xFF 0xFF, r4 of his panel search 0x0800F83C, BN6's 0x08015D80: 0x080C1DC1 among his
# 0x080C1DB0-0x080C1DC7, 0x080C1E53 among 0x080C1E50-0x080C1E5F, 0x080C1ECF among 0x080C1ECC-0x080C1EDB, each loaded by an
# ldr r4 before the search's call): not walked, its bytes raw (a walk of them reads half a BL, which the installer refuses)
NOT_CALLBACKS = {0x080C1DC1, 0x080C1E53, 0x080C1ECF}


def callbacks(b4, f):
    """the routines its walked code names by a literal (a Thumb pointer handed on, a callback: MegaMan's states pass
    theirs), in its own block or MegaMan's: walked and copied with it"""
    out = set()
    for w in f.walks.values():
        for v in w.lits.values():
            if v in NOT_CALLBACKS:
                continue
            if v and v & 1 and T.is_code_ptr(v, b4) and (f.lo <= v & ~1 < f.hi or N.PLAYER <= v & ~1 < N.PLAYER_END
                                                         or v & ~1 in NAVI_COPIED):
                out.add(v & ~1)
    return out


def tables_of(b4, f):
    """the data its walked code names that no block holds: a table right past a copied routine of MegaMan's (its bytes to
    the next code walked), copied with that routine as raw bytes (bn4_twins.COPIED_DATA's way, NAVI_DATA), and its own
    tables just below its routine (the bytes from the lowest to its routine, a region of its own, raw)"""
    code = sorted({a for w in f.walks.values() for a in w.insns})
    ends = {}
    for e in f.copied:
        w = f.walks[e]
        ends[e] = max(max(a + i.size for a, i in w.insns.items()), max((x + 4 for x in w.lits), default=0))
    below = []
    for w in f.walks.values():
        for v in w.lits.values():
            if not v or v & 1 or v in bn4_twins.TABLES:
                continue
            if f.lo - 0x40 <= v < f.lo:
                below.append(v)
                continue
            if not N.PLAYER <= v < N.PLAYER_END:
                continue
            if any(lo <= v < hi for lo, hi, _ in f.navi_data.values()):
                continue
            # (a table between a copied routine's own pool words, its size known: raw with that routine, WoodMan's 0x080F50E4)
            inner = next((k for k, hi in ends.items() if k <= v < hi), None)
            if inner is not None and v in MM_TABLE_SIZES:
                f.navi_data[inner] = (v, v + MM_TABLE_SIZES[v][0], MM_TABLE_SIZES[v][1])
                continue
            # (the copied routine nearest below it, no code walked between its end and the table: WindMan's tables past
            # their pools' last word, two of them past one routine; to the next code walked or the next of MegaMan's states,
            # where his walked code ends before it, unless its size is known)
            e = max((k for k, hi in ends.items() if hi <= v and not any(hi <= a < v for a in code)), key=lambda k: ends[k], default=None)
            states = [b4.u32(N.PLAYER_STATES + 4 * k) & ~1 for k in range(PLAYER_STATE_COUNT)]
            nxt = v + MM_TABLE_SIZES[v][0] if v in MM_TABLE_SIZES else min([a for a in code if a > v] + [a for a in states if a > v],
                                                                           default=None)
            if e is None or nxt is None:
                f.decide('literal', f'{v:08X}: a table of MegaMan\'s block past no copied routine\'s end')
                continue
            lo = min(v, f.navi_data[e][0]) if e in f.navi_data else v
            f.navi_data[e] = (lo, nxt, 'a table of MegaMan\'s block its copied routine reads, to the next code walked')
    if below:
        f.regions.append((min(below), f.lo, None))
        f.notes.append(f'its tables below its routine, {min(below):08X}-{f.lo:08X}: a region of its own, raw')


# The tables of MegaMan's block past the last code walked, by their size (a table past a copied routine is taken to the next
# code walked): address -> (size, why)
MM_TABLE_SIZES = {
    0x080F00E4: (0x10, 'Roll\'s MegaMan\'s state 47\'s panel pick (0x080F00A4): panels\' masks by side, two words a side, up to '
                       'BN4_SPAWN_ENEMY (0x080F00F4), which her summon\'s shim stands in for (tools/xnavirecipe_bn4_summon.py)'),
    0x080F1DB4: (0x10, 'FireMan\'s states\' (0x080F1D98, MegaMan\'s): panels\' masks by side, two words a side (0x10, 0x0F8800A0; '
                       '0x30, 0x0F880080, BN4_RANDOM_PANEL_MASKS\' words)'),
    0x080F50E4: (0x04, 'WoodMan\'s MegaMan\'s state 108\'s (0x080F509C): the third kind 0x0B\'s kind by the attack\'s +0xC (0x10, 0x11, '
                       '0x12, 0x12), between its pool\'s words'),
}


# The offsets an immediate's load or store reaches, by its form (Thumb's imm5 scaled by the access): BN6's place of a field
# past it is no immediate's (src/emu/thumb_reloc.h)
REACH = {'THUMB_LDR': 0x7C, 'THUMB_STR': 0x7C, 'THUMB_LDRH': 0x3E, 'THUMB_STRH': 0x3E, 'THUMB_LDRB': 0x1F, 'THUMB_STRB': 0x1F}


# A byte stored to a collision field BN6 keeps past a strb's reach whose high byte BN4's code never sets, made a halfword store at
# BN6's place (strh, which reaches 0x3E): the instruction's two bytes rewritten in the copy (XvByte): BN4's address -> why
STRB_WIDENS = {
    0x080BE034: "BurnerMan's state's strb r0,[r3,#0x18] of 0 into his collision data's flashing after a hit (BN4_COLL_FLASH, a u16 "
                "from 0x78 counted down, its high byte always 0; BN6's +0x24): strh r0,[r3,#0x24] writes the same",
}


def far_loads(f):
    """its loads of a field BN6 keeps past the immediate's reach (xrecipe_bn4.field_imms' offsets: BN4's collision data's final
    damage +0x28, BN6's +0x80; WoodMan's third kind 0x95 at 0x080DFB8E): an ldrh the instruction after compares with 0, in a
    routine that pushes lr, made a call to a shim of his home (XnFar, src/emu/xnavi_init.c fars_set); any other a decision"""
    f.fars, keep = [], []
    for i in f.imms:
        if i['now'] <= REACH.get(i['form'], 0xFFFF):
            keep.append(i)
            continue
        if i['form'] == 'THUMB_STRB' and i['at'] in STRB_WIDENS and not i['now'] & 1 and i['now'] <= REACH['THUMB_STRH']:
            was = 0x7000 | i['was'] << 6 | i['rn'] << 3 | i['rd']
            now = 0x8000 | (i['now'] // 2) << 6 | i['rn'] << 3 | i['rd']
            f.bytes += [(i['at'], was & 0xFF, now & 0xFF, f'{STRB_WIDENS[i["at"]]} (its low byte)'),
                        (i['at'] + 1, was >> 8, now >> 8, f'{STRB_WIDENS[i["at"]]} (its high byte)')]
            continue
        w = next((w for w in f.walks.values() if i['at'] in w.insns), None)
        nxt, first = (w.insns.get(i['at'] + 2), w.insns.get(w.entry)) if w else (None, None)
        if i['form'] != 'THUMB_LDRH' or not nxt or nxt.form != 'cmp' or nxt.f != (i['rd'], 0) or not first or \
                first.form != 'push' or not first.f[1] or i['now'] > 0xFF:
            f.decide('collision', f'{i["at"]:08X}: {i["why"]}, past its form\'s reach ({i["form"]}) and no load and compare a shim takes')
            keep.append(i)
            continue
        f.fars.append(dict(at=i['at'], rd=i['rd'], rb=i['rn'], was=i['was'], now=i['now'],
                           why=f'{i["why"]}, past an ldrh\'s reach: its load and compare with 0 a shim\'s (its routine '
                               f'{w.entry:08X} pushes lr)'))
    f.imms = keep


# A sprite of a list the families' room does not grow (3), loaded by its moved objects, copied into list 4 (which it does):
# its load's list offset made list 4's, as tools/xnavirecipe.py's NAVI_LIST_MOVES does BN5's (a list is read as the sprite
# is loaded, by its offset, and nowhere after)
LIST_MOVES = C.LIST_MOVES


def own_sprite(f, lst, num, c1, c2):
    """a moved object's load of the Navi's own battle sprite (list 2, its init's number: TopMan's top 0x080D031E, drawn as
    he is): BN6's list 2 at his seat's number (NAVI_SPRITE0, XNAVI_SPRITE_BN4), where his battle's room holds it, the
    number's movs BN6's; True where it is one"""
    if lst != 4 * 2 or f.s1['list'] != 2 or num != f.s1['index'] or len(c1) != 1 or len(c2) != 1 \
            or c1[0][1] != 'movs' or c2[0][1] != 'movs':
        return False
    to = NAVI_SPRITE0 + f.slot
    if to != num:
        f.imms.append(dict(at=c2[0][0], form='THUMB_MOVS', rd=2, rn=0, was=num, now=to,
                           why=f'its object\'s sprite: his own battle sprite, list 2 {num:#x} in BN4, {to:#x} in BN6 (XNAVI_SPRITE_BN4)'))
    f.notes.append(f'{c2[0][0]:08X}: its object draws his own battle sprite: BN6\'s list 2 {to:#x}')
    return True


# A moved object that draws his own battle sprite by a byte its spawner packs into r4 (KendoMan's afterimage, the fourth kind's
# 0x28: its init loads list 2 by its +4 and +5, 0x080E4F8C; his 0x080C20D0 adds the number 0xD as r4's third byte): the movs
# of the number -> (the load it reaches, why), the number BN6's (his seat's list 2, XNAVI_SPRITE_BN4)
OWN_SPRITE_MOVS = {
    0x080C20DC: (0x080E4F8C, "KendoMan's afterimage (the fourth kind's 0x28, spawned by 0x080C20D0: r4 his side, his "
                             "animation, his sprite's number and list 2's offset, a byte each)"),
}


def own_sprite_rows(f):
    """his own battle sprite where a moved object reads it otherwise than by a movs into r2: a byte of a kinds' table (the
    third kind 0x02's kind 45, KendoMan's, 2:0xD at 0x080CD5D8) and a byte packed into a spawn's r4 (OWN_SPRITE_MOVS), each
    given BN6's list 2 number at his seat (XNAVI_SPRITE_BN4); the sprite decisions answered"""
    if f.s1['list'] != 2:
        return
    num, to = f.s1['index'], NAVI_SPRITE0 + f.slot
    for d in list(f.decisions):
        m = re.match(r"([0-9A-F]{8}): its table's kind (\d+) draws 2:(0x[0-9a-f]+), which the generator moves none of", d[1])
        if d[0] != 'sprite' or not m or int(m.group(3), 16) != num:
            continue
        at = int(m.group(1), 16)
        f.bytes.append((at + 1, num, to, f'its table\'s kind {m.group(2)}: his own battle sprite, list 2 {num:#x} in BN4, {to:#x} '
                                         'in BN6 (XNAVI_SPRITE_BN4)'))
        f.decisions.remove(d)
    for at, (load, why) in OWN_SPRITE_MOVS.items():
        i = T.decode(f.b4, at)
        if not any(at in w.insns for w in f.walks.values()) or i.form != 'movs' or i.f[1] != num:
            continue
        f.imms.append(dict(at=at, form='THUMB_MOVS', rd=i.f[0], rn=0, was=num, now=to,
                           why=f'his own battle sprite packed into a spawn\'s r4, list 2 {num:#x} in BN4, {to:#x} in BN6 ({why})'))
        f.decisions = [d for d in f.decisions if not (d[0] == 'sprite' and d[1].startswith(f'{load:08X}:'))]


def list_moves(b4, f, alloc):
    """its moved objects' loads of a sprite of LIST_MOVES' lists (r1 the list's offset, r2 its number, each a movs): the
    sprite copied into the list it moves to at a number of its own, both immediates BN6's"""
    done = set()
    for e, w in sorted(f.walks.items()):
        for site, t in sorted(w.bls.items()):
            if t != X4.BN4['sprite_load']:
                continue
            lst, c1 = T.back_value(w, site, 1)
            num, c2 = T.back_value(w, site, 2)
            if own_sprite(f, lst, num, c1, c2):
                done.add(site)
                continue
            if lst is None or lst & 3 or lst // 4 not in LIST_MOVES or num is None or len(c1) != 1 or len(c2) != 1 \
                    or c1[0][1] != 'movs' or c2[0][1] != 'movs':
                continue
            to = LIST_MOVES[lst // 4]
            p, raw = X4.sprite(b4, X4.BN4['sprites'], lst // 4, num)
            if raw is None:
                f.decide('sprite', f'{site:08X}: its sprite {lst // 4}:{num:#x} is not one the generator reads')
                continue
            sp = next((x for x in f.attack_sprites if (x['list'], x['index']) == (lst // 4, num)), None) or C.navi_sprite(f, alloc, lst // 4, num)
            if sp is None:
                room = X4.rounded(len(raw), X4.ROOM_ATTACK)
                X4.lists_room(alloc)
                sp = dict(list=lst // 4, index=num, to_list=to, to_index=alloc.list4, at=alloc.art, room=room, lz=bool(p & 0x80000000))
                f.attack_sprites.append(sp)
                alloc.list4 += 1
                alloc.art += room
                C.navi_sprite_add(f, alloc, sp)
            f.imms.append(dict(at=c1[0][0], form='THUMB_MOVS', rd=1, rn=0, was=lst, now=4 * to,
                               why=f'its object\'s sprite\'s list: {lst // 4} in BN4, copied into {to} (LIST_MOVES)'))
            f.imms.append(dict(at=c2[0][0], form='THUMB_MOVS', rd=2, rn=0, was=num, now=sp['to_index'],
                               why=f'its object\'s sprite: list {lst // 4} {num:#x} in BN4, list {to} {sp["to_index"]:#x} in BN6 (copied)'))
            done.add(site)
    return done


def table_kinds(f):
    """the kinds its code spawns of each moved type whose kinds' table bn4_twins.TABLES reads (the type's init loads it: its
    region holds the table's loads; r4 the kind, a constant, at each call of a spawner in that region): table -> kinds; a
    kind not constant a decision"""
    out = {}
    for v, tab in bn4_twins.TABLES.items():
        ty = next((t for t, m in f.moved3.items() if any(m['lo'] <= x < m['hi'] for x in tab['loads'])), None)
        if ty is None:
            continue
        m = f.moved3[ty]
        sp = {e for e, w in f.walks.items() if m['lo'] <= e < m['hi'] and any(t in X4.SPAWNERS4 for t in w.bls.values())}
        kinds = set()
        for e, w in sorted(f.walks.items()):
            for site, t in sorted(w.bls.items()):
                if t in sp:
                    k, _ = T.back_value(w, site, 4)
                    if k is None and site in C.KINDS_BY_VERSION:
                        kinds |= {f.b4.u8(C.KINDS_BY_VERSION[site][0] + v) for v in range(VERSIONS)}
                    elif k is None and site in C.KINDS_BY_COMPARE:
                        kinds |= set(C.KINDS_BY_COMPARE[site][0])
                    elif k is None:
                        f.decide('sprite', f'{site:08X}: its third-kind {ty:#x} spawned with a kind (r4) not a constant')
                    else:
                        kinds.add(k & 0xFF)
        out[v] = tuple(sorted(kinds))
        f.notes.append(f'its third-kind {ty:#x}\'s kinds by its table {v:08X}: {", ".join(str(k) for k in out[v])} (its spawns\' r4)')
    out.update(I.table_kinds1(f))
    return out


def navi_art(b4, b6, f, alloc):
    """what it draws, as xrecipe_bn4.art_of copies a family's (its moved objects' list 4 sprites, a table's by the kinds it
    spawns: table_kinds, not the family's that bn4_twins.TABLES names), its objects' list 3 sprites into list 4
    (LIST_MOVES), and its battle sprite in list 2, the Navis' list (BN4_NAVI_SPRITES), not list 1"""
    moved = list_moves(b4, f, alloc)
    f.table_kinds = kinds = table_kinds(f)
    saved = {v: t['kinds'] for v, t in bn4_twins.TABLES.items()}
    # (a list 4 sprite a family copied is his too, at its number: the mover finds it among the families installed before him,
    # xvirus.c sprite_of, and an effect of the same sprite is the same entry; left out of his own sprites)
    f.attack_sprites += [sp for (lst, _), sp in sorted(getattr(alloc, 'family_sprites', {}).items()) if lst == 4]
    try:
        for v, k in kinds.items():
            bn4_twins.TABLES[v]['kinds'] = k
        X4.art_of(b4, b6, f, alloc)
    finally:
        for v, k in saved.items():
            bn4_twins.TABLES[v]['kinds'] = k
    for sp in f.attack_sprites:
        if sp.get('shared') and any(sp['to_index'] in (i['now'],) and 'sprite' in i['why'] for i in f.imms) or \
                sp.get('shared') and any(b[2] == sp['to_index'] and 'list 4' in b[3] for b in f.bytes):
            f.notes.append(f'its sprite 4:{sp["index"]:#x} is {sp["shared"]}\'s copy (list 4 {sp["to_index"]:#x})')
    f.attack_sprites = [sp for sp in f.attack_sprites if not sp.get('shared')]
    f.decisions = [d for d in f.decisions if not (d[0] == 'sprite' and any(d[1].startswith(f'{x:08X}:') for x in moved))]
    alloc.list1 -= 1
    f.sprite.update(to_list=2, to_index=NAVI_SPRITE0 + f.slot)
    f.notes.append(f'its battle sprite (list {f.s1["list"]} {f.s1["index"]:#x}) at BN6\'s list 2 {NAVI_SPRITE0 + f.slot:#x} (xnavi_sprites.h '
                   'XNAVI_SPRITE_BN4), its arm points\' record the installer\'s')


def navi_records(b4, f):
    """its four enemy records (V1, V2, V3, SP): its type, its battle sprite (list 2, BN4_NAVI_SPRITES), each version"""
    st = X4.BN4['stats']
    f.recs = [b4.bytes(st + X4.BN4['stat_size'] * (f.first + v), X4.BN4['stat_size']) for v in range(len(f.versions))]
    I.record_list(b4, f)
    for v, r in enumerate(f.recs):
        if r[2] != f.ty or r[5] != f.versions[v] or r[3] != 4 * (f.record_list or f.s1['list']) or r[4] != f.s1['index']:
            f.decide('records', f'enemy id {f.first + v}\'s record names type {r[2]:#x}, sprite {r[3]}:{r[4]}, version {r[5]}')
    f.hp = [int.from_bytes(r[0:2], 'little') & 0xFFF for r in f.recs]
    f.element = min(int.from_bytes(r[0:2], 'little') >> 12 for r in f.recs)


def report_navi(f):
    L = [f'- region {f.lo:08X}-{f.hi:08X}, its routine\'s jump table {f.type_table:08X} (init {f.init:08X}, update {f.update:08X})',
         f'- state table {f.st:08X}: {len(f.own)} states its own from 6 (BN6\'s from 8); MegaMan\'s at {f.megaman}',
         f'- as AI {f.ai}, ids {f.first_id:#x}-{f.first_id + len(f.versions) - 1:#x}; HP {f.hp}, element {f.element}',
         f'- {len(f.walks)} routines walked ({f.mm_bytes} bytes of MegaMan\'s), {len(f.copied)} copied as routines, '
         f'{len(f.imms)} immediates rewritten',
         f'- moved types: ' + ', '.join(f'3:{t:#x} as {a:#x}' for k, a, t in f.types),
         f'- blocks: ' + ', '.join(f'{lo:08X}-{hi:08X}' for lo, hi, at, _ in getattr(f, 'blocks', [])), '', '### Calls out', '']
    for t, tw, how, cls, sites, audited in getattr(f, 'pairs', []):
        L.append(f'- {t:08X} x{len(sites)}: ' + (f'{tw} ({how})' if isinstance(tw, str) else f'BN6 {tw:08X} ({how}, {cls}'
                                               f'{", audited" if audited else ""})' if tw else f'none ({how})'))
    L += ['', '### Immediates', ''] + [f'- {i["at"]:08X} {i["form"]} {i["was"]:#x} -> {i["now"]:#x}: {i["why"]}' for i in f.imms]
    L += ['', '### Bytes', ''] + [f'- {at:08X} {was:#x} -> {now:#x}: {why}' for at, was, now, why in f.bytes]
    L += ['', '### Its AI data\'s fields out of AI_BLOCKS (kept at their offsets: the engine\'s)', '']
    L += [f'- +{k:#x}: {", ".join(f"{a:08X}" for a in sorted(v))}' for k, v in sorted(f.ai_fields.items())]
    return L


def report(navis, path, alloc):
    L = ['# BN4\'s Navis as tools/xnavirecipe_bn4.py derives them', ''] + A.report(navis, alloc)
    for f in navis:
        L += [f'## {f.name} (type {f.ty:#x}, enemy ids {f.first}-{f.first + len(f.versions) - 1})', '']
        if hasattr(f, 'own'):
            L += report_navi(f)
        L += ['', f'### Open decisions ({len(f.decisions)})', ''] + [f'- **{k}**: {d}' for k, d in f.decisions]
        L += ['', '### Notes', ''] + [f'- {n}' for n in f.notes] + ['']
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, 'w', encoding='utf-8') as fh:
        fh.write('\n'.join(L))


def families_alloc(b4, b6, pairs):
    """the numbers BN4's families take, as tools/xrecipe_bn4.py's main derives them (BN6's copied types first, then each
    family in install order): their list 1 and list 4 numbers, effects and their sprites and the dispatch's types, which
    the Navis' continue past, their sprites and effects shared where a Navi draws the same (alloc.effects, effect_sprites);
    the code and art room the families' (the Navis' own room set after)"""
    alloc = X4.Alloc()
    for ty in sorted(bn4_twins.COPIED6):
        c = X4.xrecipe_bn4_copy.derive(b6, ty, alloc.code, ty)
        alloc.code = X4.rounded(c.room_end, X4.CODE_STEP)
        if not c.decisions:
            pairs.copies[c.spawner] = c
    alloc.family_sprites, alloc.families = {}, []
    for k, (ty, name, first) in enumerate(X4.FAMILIES):
        fam = X4.derive(b4, b6, pairs, ty, name, first, k, alloc)
        alloc.families.append(fam)
        # (a late family's, moved after the Navis took their numbers, none of theirs: their own copies kept, X4.LATE_FROM)
        for sp in [] if fam.late else getattr(fam, 'attack_sprites', []):
            alloc.family_sprites.setdefault((sp['list'], sp['index']), dict(sp, shared=fam.name))
    return alloc


# BN6's Navi object's tables for a Navi of BN4's (src/emu/bn6_navis.h): the Navis' own pre-step (A), the empty hook A and
# hooks, the empty companion (BN5's Navis' without one), its ice block's size (BN6_ICE_SIZES' 2, a Navi of his size)
PRESTEP6, NULLSUB_NAVI6, NO_COMPANION6, ICE = 0x0801A9B9, 0x080F3BE9, 0x080114D5, 2
# MegaMan's states (BN4_PLAYER_STATE_COUNT, bn4_navis.h), whose entries bound a table of his block past his walked code
PLAYER_STATE_COUNT = 116
# the room's bases the C file names its places by (src/emu/xnavi_recipe.h): the families' generator's text names XV_CODE's and
# XV_ART's, given BN4's Navis' room's where they are in it
XV_CODE_AT, XV_ART_AT = X4.XV_CODE, X4.XV_ART

HEADER = '''/* xnavi_bn4.c: BN4 Red Sun's Navis' recipes, written by tools/xnavirecipe_bn4.py from BN4's and BN6's ROMs
 * (python3 tools/xnavirecipe_bn4.py; --check says whether this is what it writes). Do not edit: change the generator (or
 * tools/bn4_twins.py, its pairs and their audits) and write it again. Numbers alone (docs/multirom/bn4-navis.md): addresses
 * in BN4 Red Sun (USA) and BN6 Cybeast Gregar (USA), counts and CRC32s. The Navis here are the generator's whole ones (no
 * decision open), each a Navi of BN6's Navi object at its seat's numbers (src/emu/xnavi_recipe.h XN_BN4_*), installed where
 * BN4's ROM is read, after BN4's families (their art's and the dispatch's numbers continue past theirs). */
#include "xnavi_bn4.h"

#include "bn4.h"
#include "bn6.h"
#include "rom.h"
#include "xvirus_dispatch.h"

#define OWN(a) { (a), true, 0 }
#define BN6(a) { (a), false, 0 }
'''


def rebase(text):
    """the families' generator's places (XV_CODE + n, XV_ART + n) named by BN4's Navis' room where they are in it"""
    def code(m):
        a = XV_CODE_AT + int(m.group(1), 16)
        return f'XN_BN4_CODE + 0x{a - ROOM_CODE:X}' if ROOM_CODE <= a < ROOM_ART else m.group(0)

    def art(m):
        a = XV_ART_AT + int(m.group(1), 16)
        return f'XN_BN4_ART + 0x{a - ROOM_ART:X}' if ROOM_ART <= a < ROOM_END else m.group(0)
    # (the battle sprite's room by its names: battle_sprite_place)
    room = f'XV_ART + 0x{SPRITE_ROOM - XV_ART_AT:X}, 0x{SPRITE_ROOM_SIZE:X}'
    text = text.replace(room, 'XN_BN4_SPRITE, XN_BN4_SPRITE_SIZE')
    return re.sub(r'XV_ART \+ 0x([0-9A-F]+)', art, re.sub(r'XV_CODE \+ 0x([0-9A-F]+)', code, text))


def c_navi(f):
    """its recipe as an XNavi: the families' generator's arrays (xrecipe_bn4.c_recipe's), then its code as a family's and the
    Navi's tables' entries"""
    n = re.sub(r'[^a-z0-9]', '', f.name.lower())
    arrays = X4.c_recipe(f)[0]
    arrays = arrays[:arrays.index(f'\nstatic const XVirusFamily bn4_{n} = {{')]
    arrays = arrays.split('\n', 1)[1]
    head = (f'/* ---- BN4\'s {f.name} (its type {f.ty:#x} there, its enemy ids {f.first}-{f.first + len(f.versions) - 1}), as Navi AI {f.ai} '
            f'with ids {f.first_id:#x}-{f.first_id + len(f.versions) - 1:#x} ---- */')
    count = lambda a: f'(int)(sizeof {n}_{a} / sizeof *{n}_{a})'
    if f.sound_calls:
        arrays += f'static const XvSoundCall {n}_sound_calls[] = {{\n' + ''.join(
            f'\t{{ 0x{c["at"]:08X}, 0x{c["slot"]:X} }},   /* {c["why"]} */\n' for c in f.sound_calls) + '};\n'
    init_text, init_line = I.c_init(f, n)
    arrays += init_text
    summon_text, summon_line = S.c_summon(f, n)
    arrays += summon_text
    if f.fars:
        arrays += f'static const XnFar {n}_fars[] = {{\n' + ''.join(
            f'\t{{ 0x{k["at"]:08X}, {k["rd"]}, {k["rb"]}, 0x{k["was"]:X}, 0x{k["now"]:X} }},   /* {k["why"]} */\n' for k in f.fars) + '};\n'
    if f.pres:
        arrays += f'static const XnPreCall {n}_pre[] = {{\n' + ''.join(
            (f'\t{{ BN6(XV_FIGHT_STOP | 1u), XN_R0_GATE }},   /* its update\'s time-stop test (0x{t:08X}), the calls after it skipped '
             'while it is set */\n' if v == 'gate' else f'\t{{ OWN(0x{t | 1:08X}), {"XN_R0_ANY" if v is None else v} }},\n')
            for t, v in f.pres) + '};\n'
    if f.posts:
        arrays += f'static const XnPreCall {n}_post[] = {{\n' + ''.join(
            f'\t{{ OWN(0x{t | 1:08X}), {"XN_R0_ANY" if v is None else v} }},\n' for t, v in f.posts) + '};\n'
    if getattr(f, 'actor_states', None):
        arrays += (f'static const XvRef {n}_actor_states[] = {{\n\t' + ', '.join(f'{k}(0x{a:08X})' for k, a in f.actor_states) +
                   ',\n};\n')
    L = [head, rebase(arrays), '', f'static const XNavi bn4_{n} = {{', '\t.code = {', f'\t\t.name = "{f.name} (BN4\'s)",',
         '\t\t.game = XROM_BN4_RED_SUN_US,', f'\t\t.src_ai = 0x{f.ty:02X},   /* (its first-kind type: BN4 has no AI index) */',
         f'\t\t.ai = {f.ai},', f'\t\t.first_id = XN_BN4_FIRST_ID + 0x{f.first_id - BN4_NAVI_ID0:X},',
         f'\t\t.home = XN_BN4_HOMES + 0x{f.home - ROOM_HOMES:X},']
    for field, there in (('blocks', True), ('data', True), ('calls', True), ('words', f.words), ('imms', True), ('ranges', f.ranges),
                         ('sides', f.sides), ('numbers', f.numbers), ('bytes', f.bytes), ('types', f.types), ('states', True)):
        if there:
            L.append(f'\t\t.{field} = {n}_{field}, .n{field} = {count(field)},')
    hooks = [f'BN6(0x{NULLSUB_NAVI6:08X})'] * 8
    if f.post:
        hooks[0] = f'OWN(0x{f.post | 1:08X})'
    L.append('\t\t.hooks = { ' + ', '.join(hooks) + ' },' + ('   /* (its post hook its update\'s call after its state runner) */' if f.post else ''))
    rec = X4.BN4['stats'] + X4.BN4['stat_size'] * f.first
    L.append(f'\t\t.struct1 = 0x{rec:08X}, .struct2 = 0x{rec:08X},   /* (its V1\'s enemy record: BN4 has no struct1 or struct2) */')
    L.append('\t\t.names = { ' + ', '.join(f'0x{f.first + v:02X}' for v in range(len(f.versions))) + ' },')
    L.append(f'\t\t.ice = {ICE},')
    L.append(f'\t\t.traits = {{ .laid = true, .mode = 0x00, .element = 0, .weakness = 0, .shadow = {"true" if f.s1["shadow"] else "false"}, '
             f'.palette = {f.s1["palette"]}, .flags = 0x{f.flags:02X} }},')
    L.append(f'\t\t.sprites = {n}_sprites, .nsprites = {count("sprites")},')
    if f.effects:
        L.append(f'\t\t.effects = {n}_effects, .neffects = {count("effects")},')
    if f.songs:
        L.append(f'\t\t.songs = {n}_songs, .nsongs = {count("songs")},   /* (its sounds in the pool: xnavi_bn4_sounds.c) */')
    if f.sound_calls:
        L.append(f'\t\t.sound_calls = {n}_sound_calls, .nsound_calls = {count("sound_calls")},')
    hook_a = f'OWN(0x{f.pre | 1:08X})' if f.pre else f'BN6(0x{NULLSUB_NAVI6:08X})'
    L += ['\t},', f'\t.versions = {len(f.versions)},', f'\t.prestep = BN6({f.prestep6 if isinstance(f.prestep6, str) else f"0x{f.prestep6:08X}"}), .hook_a = {hook_a},' +
          ('   /* (its hook A its update\'s call before its pre-step) */' if f.pre else ''),
          f'\t.companion = BN6(0x{NO_COMPANION6:08X}), .companion_end = BN6(0x{NO_COMPANION6:08X}), .hide = BN6(0x{NO_COMPANION6:08X}),',
          '\t.sprite_of = -1,   /* (its battle sprite its recipe\'s first: list 2 at its seat\'s number, XNAVI_SPRITE_BN4) */']
    if f.coll_arg:
        L.append(f'\t.coll_arg = 0x{f.coll_arg:02X},   /* (its init\'s collision setup\'s r3, BN6\'s actor init\'s {COLL_ARG6:#x}: the hit bits '
                 f'its body gives, read alike by both games\' pre-steps) */')
    if getattr(f, 'palettes', 0):
        L.append(f'\t.palettes = 0x{f.palettes:08X},   /* (its palette by version, BN4_NAVI_PALETTE\'s, a byte each from V1\'s: set at its '
                 f'spawn\'s end over BN6\'s actor init\'s 0, xnavi_init.c) */')
    if init_line:
        L.append(init_line)
    if getattr(f, 'hide_step', None):
        L.append(f'\t.hide_step = OWN(0x{f.hide_step | 1:08X}),   /* (its copy of BN4\'s hide step before each of its states, as BN4\'s Navi '
                 'runner runs it: xnavirecipe_bn4_objects.hide_steps) */')
    if summon_line:
        L.append(summon_line)
    if f.fars:
        L.append(f'\t.fars = {n}_fars, .nfars = {count("fars")},   /* (its loads past an immediate\'s reach, through shims of its home) */')
    if f.pres:
        L.append(f'\t.pre = {n}_pre, .npre = {len(f.pres)},   /* (its update\'s calls between its pre-step and its runner, its hook A\'s shim) */')
        if getattr(f, 'pre_r4', False):
            L.append('\t.pre_r4 = true,   /* (its hook A\'s calls with r4 its +0 byte, as BN4\'s object runner leaves it before its pre-step) */')
    if f.posts:
        L.append(f'\t.post = {n}_post, .npost = {len(f.posts)},   /* (its update\'s calls after its state runner, its post hook\'s shim) */')
    if f.runner_r4:
        L.append('\t.runner_r4 = true,   /* (its states run with r4 its +0 byte, as BN4\'s Navi runner: xnavirecipe_bn4_objects.RUNNER_R4) */')
    if getattr(f, 'actor_states', None):
        L.append(f'\t.actor_states = {n}_actor_states, .nactor_states = {count("actor_states")},   /* (its actor\'s state table in BN6\'s '
                 'layout, at its home\'s XN_HOME_ACTOR: xnavirecipe_bn4_objects.actors) */')
    if f.record_list:
        L.append(f'\t.record_list = {f.record_list},   /* (its records\' sprite list, BN4\'s preload\'s alone: its battle sprite its init\'s) */')
    L.append('};')
    return '\n'.join(L), f'&bn4_{n}'


# The whole Navis held from the install while their spec cannot run (written and compiled, xnavi_bn4_held, not installed):
# name -> why (docs/multirom/bn4-navis.md)
HELD = {}


def c_file(whole):
    parts, refs, held = [HEADER], [], []
    for f in whole:
        t, ref = c_navi(f)
        parts.append(t)
        (held if f.name in HELD else refs).append(ref)
    parts.append('const XNavi *const xnavi_bn4[] = { ' + ', '.join(refs) + ' };\n'
                 'const int xnavi_bn4_count = (int)(sizeof xnavi_bn4 / sizeof *xnavi_bn4);\n')
    why = '; '.join(f'{k}: {v}' for k, v in HELD.items()) or 'none'
    parts.append(f'/* held from the install (tools/xnavirecipe_bn4.py HELD): {why} */\n'
                 'const XNavi *const xnavi_bn4_held[] = { ' + (', '.join(held) or 'NULL') + ' };\n'
                 f'const int xnavi_bn4_held_count = {len(held)};\n')
    return '\n'.join(parts)


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('--check', action='store_true')
    ap.add_argument('navi', nargs='*')
    a = ap.parse_args()
    if a.check and not os.path.isdir(X4.ROM_DIR):
        print('xnavirecipe_bn4: no ROMs here: not checked')
        return 0
    b4, b6 = X4.find_roms()
    pairs = N.Pairs(b4, b6)
    alloc = families_alloc(b4, b6, pairs)
    alloc.code, alloc.code_end, alloc.art, alloc.art_end, alloc.room = ROOM_CODE, C.CODE_END, ROOM_ART, SPRITE_ROOM, 'the proposed room'
    alloc.battle_place = battle_sprite_place
    C.install(pairs)
    navis = [derive(b4, b6, pairs, ty, name, first, alloc) for ty, name, first in NAVIS]
    text = c_file([f for f in navis if not f.decisions])
    if a.check:
        with open(OUT_C, encoding='utf-8') as fh:
            if fh.read() != text:
                print(f'xnavirecipe_bn4: {OUT_C} is not what the generator writes (python3 tools/xnavirecipe_bn4.py)')
                return 1
        return 0
    with open(OUT_C, 'w', encoding='utf-8') as fh:
        fh.write(text)
    navis = [f for f in navis if not a.navi or f.name in a.navi]
    path = os.path.join(WORK, 'bn4_report.md')
    report(navis, path, alloc)
    for f in navis:
        print(f'{f.name}: {len(f.decisions)} decisions open, {len(f.imms)} immediates, {len(getattr(f, "pairs", []))} calls out')
    print(f'wrote {OUT_C} ({sum(1 for f in navis if not f.decisions)} whole) and {path}')
    return 0


if __name__ == '__main__':
    sys.exit(main())
