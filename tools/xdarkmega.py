#!/usr/bin/env python3
"""xdarkmega.py [--check] [--report]: BN5's DarkMegaMan's recipe, made from the two ROMs (issue #1057;
docs/multirom/navis.md, DarkMegaMan).

DarkMegaMan (BN5's enemy ids 0x18E-0x190) is no Navi of BN5's Navi tables: his ids table names type 2, the player's kind,
AI 23. He is a MegaMan the game drives: the player's object and states (BN5's player state table at 0x080EB0AC is the
player's own but for its state 2, the Navis' deletion), his AI's routine reached from the player's AI state (BN5's
0x080EB0C8, its table at 0x080EB150 by struct1 +4) and the DS version's chip AI he enters (BN5_CHIP_AI_ENTER, run by
BN5_CHIP_AI_RUN). BN6's player kind has the same tables at AI 23, all of BN6's defaults there: he goes into BN6's engine
as a MegaMan of AI 23 too (src/emu/xnavi_player.c), and this walks his code as the Navis' generator walks a Navi's
(tools/xnavirecipe.py's NaviDeriver: BN6's twins, the stubs, the RAM twins), from his own routines: his AI's (the
player's AI table, entry 23), his set-up's (the player kind's spawn-start table) and his spawn's end's.

  python3 tools/xdarkmega.py            write src/emu/xnavi_darkmega.c
  python3 tools/xdarkmega.py --check    write nothing: fail where it is not what this would write
  python3 tools/xdarkmega.py --report   what the walk took and what still needs a decision

Local only: both ROMs. Nothing of either is written: the C file holds addresses, counts and CRC32s.
"""
import argparse
import os
import sys
import zlib

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import xnavirecipe as N  # noqa: E402
import xrecipe as X  # noqa: E402
import xrecipe_thumb as T  # noqa: E402
from xrecipe_family import Family  # noqa: E402

ROOT = X.ROOT
OUT_C = os.path.join(ROOT, 'src', 'emu', 'xnavi_darkmega.c')
WORK = os.path.join(ROOT, '.build', 'xdarkmega')

AI = 23                       # his AI index in the player's kind (both games)
IDS5 = (0x18F, 0x18F, 0x18F, 0x190)   # BN5's ids of his versions V1, V2, V3, SP (0x18F version 0, 0x190 version 3; 0x18E a
                                      # second id of version 0, no battle's: BN6's V2 and V3 take V1's id's name and rows)
REGION = (0x080F1E38, 0x080F2310)     # his records and code: struct1, his tables, his routines, to AI 24's
STRUCT1 = 0x080F1E38
STRUCT2 = 0x080F1E40   # (his struct2: four rows of six bytes, HP 800 each, right after his struct1)
ROOTS = {'ai': 0x080F1ECA, 'init': 0x080F218E, 'spawned': 0x080F220A}
# BN5's attack setup 0, the player's buster's (0x0800F51A, the setups' table 0x0800F368's first), copied with him: BN6's
# (0x08011A26) gives the buster's power by its own rule and draws no number where BN5's draws one each shot
SETUP0 = 0x0800F51A
# BN5's attack family 0x11, the player's buster (its table 0x080EB514's second; 0x080EBA9A, its states 0x080EBAB4 and 0x080EBB36),
# moved with him as BN6's grown 0x61 (XN_FAMILY_OF): BN6's own 0x11 draws no arm for a player of an AI past 0 (0x080EC916) and
# its muzzle is BN6's kind, where BN5's arm (0x080EBBA6) gives AI 23 his own (r6 0xE) and its muzzle is the image object's 0xD;
# setup 0's movs r0,#0x11 (0x0800F59A) made BN6's number
FAMILY = (0x11, 0x080EBA9A, (0x080EBAB4, 0x080EBB36))
FAMILY_MOVS = 0x0800F59A
XN_FAMILY_FIRST = 0x50
# BN5's player kind's tables by AI (each 24 words) and BN6's (25), the entry 23 he takes in each
TABLES5 = {'states': 0x080EAE90, 'struct1': 0x080EB210, 'struct2': 0x080EB270, 'update': 0x080EB2D0, 'init': 0x080EB330, 'spawned': 0x080EB390,
           'ai': 0x080EB150}
# (his state table in BN5: the player's but its state 2)
STATES5 = 0x080EB0AC
PLAYER_STATES5 = 0x080EAEF0
PLAYER_STATES6 = 0x080EB86C
EMPTY5 = 0x080F2222           # his update (table 'update'): push {lr}; pop {pc}
# his chips: their table (BN5's chip id a u32, then its power table's pointer), named by his state 0's literal at 0x080F1F8C, its
# rows those its index table (0x080F1F88's literal, 16 bytes) names; and his DrkSword's movs (188, past an immediate in BN6)
CHIPS, CHIP_INDEX_LIT, CHIPS_LIT, CHIP_MOVS = 0x080F1F90, 0x080F1F88, 0x080F1F8C, 0x080F214A
CODE_STEP = 0x100


# What his walk takes otherwise than a Navi's (tools/bn5_navi_twins.py's STUBS, TWINS): the DS version's chip AI, which
# he enters (BN5_CHIP_AI_TEST, _ENTER, _RUN), copied with him; the attack setups' dispatcher (BN5's 0x0800F350), which he
# calls with 0, the player's buster's setup, BN6's own (0x080117BA: its table's entry 0 the player's buster, BN6's own rules
# beside it); a side's battle NaviStats set to their defaults (BN5's 0x08010BE2, BN6's 0x08013422: each game's own array
# and size, BN5 0x60, BN6 0x64); and the Liberation board's unit's HP (BN5's 0x08053B9E, from BN5's board's units, which
# BN6 has none of: a stub that answers as BN5's does off a board, no unit, r0 and r1 -1)
COPIED = (0x0802C10A, 0x0802C114, 0x0802B804, 0x0800F350)
TWINS = {0x08010BE2: (0x08013422, 'a side\'s battle NaviStats set to their defaults: each game\'s own array (BN5 0x60 a side, BN6 0x64)')}
STUBS = {0x08053B9E: 'XN_PLAYER_NO_UNIT',
         # (the attack setups by number, BN5's 0x0800F350, which he calls with 0 alone: a stub of his that sets r6 and r7 as the
         # dispatcher does and calls his copy of setup 0, SETUP0)
         0x0800F350: 'XN_PLAYER_SETUP'}
# (his CurActions made otherwise: his buster's, the attack setup's family BN6's own)
CURACTIONS = {0x080F205E: 'the player\'s buster: its family the attack setup\'s (his copy of BN5\'s 0x11, BN6\'s 0x61)',
              0x0800F24C: 'the move\'s family 0x10, BN6\'s own of the same number and body (0x080116C0)'}


def derive(b5, b6, pairs):
    for a in COPIED:
        N.NT.STUBS.pop(a, None)
        N.NT.STUB_ARGS.pop(a, None)
    N.NT.STUBS.update(STUBS)
    N.NT.STUB_ARGS[0x0800F350] = 0
    N.NT.FAMILIES[AI] = {FAMILY[0]: (FAMILY[1], FAMILY[2], "the player's buster, as BN5 runs it")}
    N.NT.COPIED = set(N.NT.COPIED) | {0x0802C10A, 0x0802C114, 0x0802B804, 0x0800F5EC, 0x0800F5B4, 0x0800F22C}   # (and setup 0's charged shots' setups; the move's setAttack, whose BN5 body sets AttackVars +0xD for the player's kind, BN6's not)
    for a5, (a6, why) in TWINS.items():
        N.bn5_twins.AUDITS[(a5, a6)] = ('ok', why, ())
    for a5, (a6, why) in TWINS.items():
        pairs.twins[a5], pairs.twin_src[a5] = a6, 'darkmega'
    d = N.NaviDeriver(b5, b6, pairs, N.NAVI5)
    f = Family(AI)
    f.region = REGION
    f.s1 = STRUCT1
    f.st, f.states5 = REGION[1], []   # (his state table is the player kind's, outside his region)
    # (his tables at AI 23 are what this walk starts from: checked)
    for k, roots in (('ai', ROOTS['ai']), ('init', ROOTS['init']), ('spawned', ROOTS['spawned'])):
        v = b5.u32(TABLES5[k] + 4 * AI)
        if v & ~1 != roots:
            sys.exit(f'xdarkmega: BN5\'s table {k} names {v:08X} for AI {AI}, not {roots:08X}')
    if b5.u32(TABLES5['states'] + 4 * AI) != STATES5 or b5.u32(TABLES5['struct1'] + 4 * AI) != STRUCT1 or \
            b5.u32(TABLES5['update'] + 4 * AI) & ~1 != EMPTY5 or b5.u32(TABLES5['struct2'] + 4 * AI) != STRUCT2:
        sys.exit('xdarkmega: BN5\'s player tables at AI 23 are not the ones read')
    d.walk_navi(f, sorted(list(ROOTS.values()) + [SETUP0, FAMILY[1]]))
    blocks = blocks_of(d, f)
    for _ in range(8):
        dead = [x for x in d.dead_roots(f, blocks) if x not in f.walks]
        if not dead:
            break
        f.notes += [f'dead code at {x:08X} (nothing names it): walked and fixed up as if live' for x in dead]
        d.walk_navi(f, dead)
        blocks = blocks_of(d, f)
    for _ in range(8):
        f.data = N.pointer_words(b5, d.classify(f, blocks), blocks)
        dead = [int(det.split('-')[0], 16) for k, det in f.decisions if k == 'unreached']
        # (a routine of its game's between a block and the pool it reads, joined to it, nothing of his calls: its bytes
        # copied as they are, dead in the copy, as tools/xnavirecipe.py's derive has it)
        gap = lambda a: any(lo <= a < hi for lo, hi in getattr(f, 'joined_gaps', ()))
        f.notes += [f'{a:08X}: a routine between its code and a pool it reads, which nothing of it calls: copied as it is, dead'
                    for a in dead if gap(a)]
        f.decisions = [x for x in f.decisions if not (x[0] == 'unreached' and gap(int(x[1].split('-')[0], 16)))]
        dead = [a for a in dead if not gap(a)]
        if not dead:
            break
        f.decisions = [x for x in f.decisions if x[0] != 'unreached']
        f.notes += [f'unreached code at {x:08X}: walked and fixed up as if live' for x in dead]
        d.walk_navi(f, dead)
        blocks = blocks_of(d, f)
    d.scan(f)
    for k, det in [x for x in f.decisions if x[0] == 'curaction']:
        a = int(det.split(':')[0], 16)
        if a in N.NT.CURACTIONS or a in CURACTIONS:
            f.decisions.remove((k, det))
            f.notes.append(f'{a:08X}: {N.NT.CURACTIONS.get(a) or CURACTIONS[a]}')
    N.unflipped(f)
    N.raw_code_pointers(d, f, b5)
    d.scan_words(f, blocks)
    r = N.Recipe()
    r.f, r.ai5, r.slot, r.control = f, AI, None, False
    r.blocks, at = [], 0
    for lo, hi in blocks:
        at = X.rounded(at, CODE_STEP) + (lo & 3)
        r.blocks.append((lo, hi, at, zlib.crc32(b5.bytes(lo, hi - lo)) & 0xFFFFFFFF))
        at += hi - lo
    r.size = at
    r.data = f.data
    N.calls_of(r, d, blocks)
    r.clones = []
    r.imms, r.words, r.numbers, r.sounds, r.bytes = [], [], [], [], []
    r.more_imms, r.sprites, r.effects, r.types, r.needs, r.kinds = [], [], [], [], [], []
    N.panel_types(r)
    N.table_sounds(r, b5, b6)
    N.sounds_of(r, b5, b6)
    X.conditions_of(r, pairs)
    if b5.u16(FAMILY_MOVS) != 0x2000 | FAMILY[0]:
        f.decide('family', f'{FAMILY_MOVS:08X} is not movs r0,#{FAMILY[0]:#x}')
    r.more_imms.append(dict(at=FAMILY_MOVS, form='THUMB_MOVS', rd=0, rn=0, was=FAMILY[0], now=XN_FAMILY_FIRST + FAMILY[0],
                            why=f'setup 0\'s family, BN5\'s {FAMILY[0]:#x}: its copy at BN6\'s {XN_FAMILY_FIRST + FAMILY[0]:#x}'))
    r.imms = X.unique_imms(f.imms + r.more_imms)
    r.numbers = sorted((lit, was, now) for lit, (was, now, why) in f.numbers.items())
    r.words = sorted((v, to) for v, (to, why, tw) in f.words.items())
    # his state table BN6's way: BN6's player's, its state 2 the Navis' deletion as his BN5's is
    st5 = [b5.u32(STATES5 + 4 * k) for k in range(7)]
    pl5 = [b5.u32(PLAYER_STATES5 + 4 * k) for k in range(7)]
    diff = [k for k in range(7) if st5[k] != pl5[k]]
    if diff != [2] or st5[2] & ~1 not in N.NT.GENERIC_TWINS:
        f.decide('states', f'his state table differs from the player\'s at {diff}')
    r.states = [b6.u32(PLAYER_STATES6 + 4 * k) for k in range(9)]
    r.states[2] = N.NT.GENERIC_TWINS[st5[2] & ~1] | 1
    r.names = list(IDS5)
    if b5.u32(CHIPS_LIT) != CHIPS or b5.u16(CHIP_MOVS) != 0x20BC:
        f.decide('chips', 'his chips\' table or his DrkSword\'s movs are not where read')
    index = b5.u32(CHIP_INDEX_LIT)
    r.nchips = max(b5.u8(index + k) for k in range(16)) + 1
    r.name = X.text(b5, N.NAVI5['names'], IDS5[0] - 0x100)
    return r


def blocks_of(d, f):
    """his blocks: his region from his struct1 on (his records and tables raw, his code walked), then the code of BN5's
    he copies from outside it, each run of it a block"""
    cov = d.covered(f)
    inside = [a for a in cov if f.region[0] <= a < f.region[1]]
    hi = (max(inside) + 1 + 3) & ~3
    blocks = [(f.region[0], hi)]
    run = None
    # (runs joined across a gap of up to 0x10 bytes: a branch of the DS chip AI's (0x0802BE56) jumps past the routine between,
    # 0x0802BE58, which the copy then holds too)
    for a in sorted(a for a in cov if not f.region[0] <= a < f.region[1]):
        if run and a <= run[1] + 0x10:
            run[1] = a + 1
        else:
            if run:
                blocks.append((run[0], (run[1] + 1) & ~1))
            run = [a, a + 1]
    if run:
        blocks.append((run[0], (run[1] + 1) & ~1))
    return N.pools_joined(f, blocks)


HEADER = '''/* xnavi_darkmega.c: BN5's DarkMegaMan's recipe, written by tools/xdarkmega.py from the two ROMs (python3
 * tools/xdarkmega.py; --check says whether this is what it writes). Do not edit: change the generator and write it again.
 * Numbers alone (docs/multirom/navis.md, DarkMegaMan): addresses in BN5 Team Colonel (USA) and BN6 Cybeast Gregar (USA),
 * counts and the CRC32s of the ranges the install copies from the player's ROM; nothing of either game's. */
#include "xnavi_player.h"

#include "bn5.h"
#include "bn6.h"
#include "rom.h"
#include "xvirus_dispatch.h"

#define OWN(a) { (a), true, 0 }
#define BN6(a) { (a), false, 0 }
'''


def c_file(r):
    n = 'darkmega'
    L = [HEADER]
    L += N.c_code(r, n, 0, 'XN_PLAYER_CODE')
    L.append(f'static const XnFamily {n}_families[] = {{ {{ 0x{FAMILY[0]:02X}, 0x{XN_FAMILY_FIRST + FAMILY[0]:02X}, OWN(0x{FAMILY[1] | 1:08X}) }} }};   '
             f'/* BN5\'s attack family moved with him (XN_FAMILY_OF) */')
    L.append(f'static const XvRef {n}_states[] = {{')
    L.append('\t' + ', '.join(f'BN6(0x{s:08X})' for s in r.states) + ',')
    L.append('};')
    count = lambda a: f'(int)(sizeof {n}_{a} / sizeof *{n}_{a})'
    L += ['', 'const XnPlayer xnavi_darkmega = {', '\t.navi = {', '\t\t.code = {', '\t\t\t.name = "DarkMegaMan (BN5\'s)",',
          '\t\t\t.game = XROM_BN5_COLONEL_US,', f'\t\t\t.src_ai = {AI},', '\t\t\t.ai = XN_PLAYER_AI,', '\t\t\t.first_id = XN_PLAYER_FIRST_ID,',
          '\t\t\t.home = XN_PLAYER_HOME,']
    for field, have in (('blocks', True), ('data', True), ('calls', True), ('words', r.words), ('imms', r.imms), ('numbers', r.numbers),
                        ('states', True)):
        if have:
            L.append(f'\t\t\t.{field} = {n}_{field}, .n{field} = {count(field)},')
    L.append(f'\t\t\t.struct1 = 0x{STRUCT1:08X},')
    L.append('\t\t\t.names = { ' + ', '.join(f'0x{x:03X}' for x in r.names) + ' },')
    L += ['\t\t},', '\t\t.versions = XN_PLAYER_VERSIONS,', '\t},']
    L.append(f'\t.ai_routine = OWN(0x{ROOTS["ai"] | 1:08X}), .init = OWN(0x{ROOTS["init"] | 1:08X}), '
             f'.spawned = OWN(0x{ROOTS["spawned"] | 1:08X}),')
    L.insert(L.index('\t\t.versions = XN_PLAYER_VERSIONS,'), f'\t\t.families = {n}_families, .nfamilies = 1,')
    L.append(f'\t.struct2 = 0x{STRUCT2:08X}, .setup0 = OWN(0x{SETUP0 | 1:08X}),')
    L.append(f'\t.chips = 0x{CHIPS:08X}, .nchips = {r.nchips}, .chip_movs = 0x{CHIP_MOVS:08X},')
    L.append('};')
    return '\n'.join(L) + '\n'


def report(r, path):
    f = r.f
    lines = [f'# DarkMegaMan as tools/xdarkmega.py derives him ({r.name})', '',
             f'- code: {len(r.blocks)} blocks, {r.size} bytes in his room; calls {len(r.calls)}; imms {len(r.imms)}; words {len(r.words)}',
             '- blocks: ' + ', '.join(f'{lo:08X}-{hi:08X}' for lo, hi, _, _ in r.blocks),
             '- calls: ' + ', '.join(f'{c["bn5"]:08X}->{(c["bn6"] or 0):08X} {c["source"]}' + (f' {c["spawner"]}' if c['spawner'] else '')
                                     for c in r.calls),
             '- states: ' + ', '.join(f'{s:08X}' for s in r.states),
             '- notes: ' + '; '.join(dict.fromkeys(f.notes)),
             '- decisions: ' + ('none' if not f.decisions else '')]
    for k, d in f.decisions:
        lines.append(f'  - {k}: {d}')
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, 'w', encoding='utf-8') as o:
        o.write('\n'.join(lines) + '\n')


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n\n')[0])
    ap.add_argument('--check', action='store_true')
    ap.add_argument('--report', action='store_true')
    a = ap.parse_args()
    b5, b6 = X.find_roms()
    pairs = N.pairs_with_navis(b5, b6)
    r = derive(b5, b6, pairs)
    if a.report:
        report(r, os.path.join(WORK, 'report.md'))
        print(f'xdarkmega: {os.path.join(WORK, "report.md")}')
        return 0
    if r.f.decisions:
        sys.exit('xdarkmega: decisions open: ' + '; '.join(f'{k}: {d}' for k, d in r.f.decisions))
    text_ = c_file(r)
    if a.check:
        with open(OUT_C, encoding='utf-8') as f:
            same = f.read() == text_
        print(f'xdarkmega: {os.path.relpath(OUT_C, ROOT)} {"is" if same else "is NOT"} what the generator writes')
        return 0 if same else 1
    with open(OUT_C, 'w', encoding='utf-8') as f:
        f.write(text_)
    print(f'xdarkmega: written into {os.path.relpath(OUT_C, ROOT)} ({r.size} bytes of code)')
    return 0


if __name__ == '__main__':
    sys.exit(main())
