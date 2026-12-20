"""xchiprecipe_bn4_navi.py: what a Navi chip of BN4's asks of tools/xchiprecipe_bn4.py past a support chip's unit
(docs/devtools/chip-recipe-generator.md, The BN4 path, A Navi chip's unit; docs/multirom/bn4-chips.md, The build plan's
unit 6).

BN4 runs a Navi chip from its support state's one table (BN4_CHIP_ROUTINES): its routine spawns a fourth-kind object of
the Navi's own (GutsMan's 0x10, FireMan's 0x0F, AquaMan's 0x16; 0x42 for six of them, by the record's third parameter),
which steps MegaMan out (BN4's fourth-kind 0x0C), waits, calls the spawner of the Navi as his chip shows him (a first-kind
type of his own, not the type he fights as: GutsMan's 0x14), waits for that Navi's word that he is done, and steps MegaMan
in. BN6 has that object once for every Navi chip (its fourth-kind 0x10, BN6_NAVI_OBJECT: the same four states, a routine of
BN6_NAVI_ROUTINES by the chip's subfamily where BN4's object names its Navi's spawner) and steps MegaMan out by its own
object, which knows his Crosses and Beast Out. So a Navi chip's unit is the chip's Navi alone: his first-kind type's
region moved, its entry his spawner at BN6's grown Navi routines' NUMBER0 + BN4's subfamily (src/emu/xchips_code.h
XC_NAVI), run by BN6's Navi object under BN6's Navi family, as BN5's Navi chips are (tools/xchiprecipe.py's 'navi' units).
What his attack spawns is the Navi's own objects, which the Navi's recipe moved already (src/emu/xnavi_bn4.c): the unit's
calls into those blocks go to the Navi's copy, one copy run by both, and his battle sprite is the Navi's list 2 number.

Imported by tools/xchiprecipe_bn4.py alone. Numbers only: BN4's and BN6's addresses, read from both ROMs and each said why."""
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import xnavirecipe_bn4_objects as C  # noqa: E402
import xrecipe_bn4 as X4  # noqa: E402
import xrecipe_thumb as T  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
NAVIS_C = os.path.join(ROOT, 'src', 'emu', 'xnavi_bn4.c')
SPAWN4_1 = 0x080032B8        # BN4_SPAWN_1 (r0 the type)
NAVI_OBJECT6 = 0x080E2B28    # BN6_NAVI_OBJECT: BN6's fourth-kind 0x10, the Navi chips' one object, to:
NAVI_OBJECT6_END = 0x080E2C6C   # ... its spawner (BN6_NAVI_OBJECT_SPAWN)
# The dispatch's first-kind numbers the chips' Navis take: past BN5's own types' (0x5C the highest a BN5 track names), below
# BN4's families' and Navis' (0xE0 on)
TYPES1 = (0xA0, 0xC0)
SPRITE_FIRST = 0x40          # list 2's numbers of BN4's Navis, a seat each (src/emu/xnavi_sprites.h XNAVI_SPRITE_BN4)
# The spawner's shape, GutsMan's (0x080B9B1C): the Navi spawned, his panel (r0, r1), element (r2), parent and side (r5), power
# (r6) and the word he clears when he is done (r7, a byte set to 1): what BN6's Navi object hands a routine of
# BN6_NAVI_ROUTINES (0x080E2BC8-0x080E2BE8: r0, r1 its panel, r2 its element, r4 its parameters, r6 its power, r7 its own
# +0x18, r5 MegaMan), register for register
SHAPE_XY = ('push', 'push', 'movs', 'bl', 'adds3', 'pop', 'bcc', 'strb', 'strb', 'strb', 'str', 'ldrb', 'strb', 'str', 'str',
            'movs', 'strb', 'pop')
# ... and RollAro's (0x080C83D4): no element and no parent, its panel twice, and its side from r3 (strb r3,[r0,#0x16]), which
# BN4's object hands it (ldrb r3,[r5,#0x16] before the call, 0x080E9048) and BN6's object does not: its r3 is the routine's
# own address (0x080E2BCE). The unit's entry is then a wrapper of the installer's that loads r3 from the user BN6 hands in
# r5 (XChipUnit.r3 XC4_R3_SIDE: src/emu/xchips_code.c r3_stage)
SHAPE_SIDE = ('push', 'push', 'movs', 'bl', 'adds3', 'pop', 'bcc', 'strb', 'strb', 'strb', 'strb', 'strb', 'str', 'str',
              'movs', 'strb', 'pop')
SIDE_STORE = 'strb r3, [r0, #0x16]'
# ... and where the spawner is GutsMan's shape or ColdMan's (SHAPE_XY, SHAPE_WORD), r3 goes through it untouched to BN4's spawn
# (0x080032B8, its 0x08003210: r1, r2, r3 and r4 the Navi's +0x34, +0x38, +0x3C and +4), so r3 is the Navi's height (+0x3C, z):
# where BN4's object hands r3 a 0 (ColdMan's movs r3,#0 at 0x080EAB02) and BN6's object its routine's own address, the Navi
# stands that high above his panel, off the screen with his shadow left on it. The unit's entry is then a wrapper that sets
# r3 to 0 (XChipUnit.r3 XC4_R3_ZERO). GutsMan's object hands r3 nothing (0x080E3290-0x080E32A8) and his Navi sets his +0x3C
# himself (0x080B99FC): no wrapper
R3_SIDE, R3_ZERO = 1, 2
# ... and MetalMan's (0x080C8102): his panel a halfword (strh r2,[r0,#0x12], r1 the column | the row << 8 as BN4's object of
# the chip hands it, ldrh r1,[r5,#0x12] at 0x080E6AC4) and his side from r3, no element or parent, his word's address at his
# +0x64: BN6's object hands the column and row apart (r0, r1) and r3 its routine's address. The unit's entry is a wrapper that
# joins the panel into r1 and loads r3 from the user (XChipUnit.r3 XC4_R3_SIDE_XY: src/emu/xchips_code.c r3_stage)
R3_SIDE_XY = 3
SHAPE_XY_SIDE = ('push', 'push', 'movs', 'bl', 'adds3', 'pop', 'bcc', 'strh', 'strb', 'str', 'str', 'movs', 'strb', 'pop')
XY_SIDE_STORES = ('strh r2, [r0, #0x12]', 'strb r3, [r0, #0x16]')
# ... and ColdMan's (0x080CC2C0): GutsMan's but that it keeps no parent, keeps the word's address at the Navi's +0x4C and sets
# the word with a str, a word where BN6's object has a byte (BN6_CHIP_NAVI_BUSY, +0x18): the Navi's set and clear
# (0x080CC2E0, 0x080CC088) write BN6's object's +0x19-+0x1B too, its subfamily (BN6_CHIP_NAVI_SUB) 0 after them. BN6's object
# reads +0x19 after the spawn in its last state alone (0 skips MegaMan's step in) and at 0x080E2BF6 for its own Navi chips'
# ids (0xDD-0x118, +0x30), neither ours; +0x1A and +0x1B no code of its reads. So the unit needs WAITS: its stubs know the
# unit by the subfamily's word at +0x3C (the spawn's r3, which BN6's spawner copies to +0x19) and step MegaMan in themselves
SHAPE_WORD = ('push', 'push', 'movs', 'bl', 'adds3', 'pop', 'bcc', 'strb', 'strb', 'strb', 'ldrb', 'strb', 'str', 'str',
              'movs', 'str', 'pop')
WORD_STORES = ('str r7, [r0, #0x4c]', 'str r1, [r7, #0x0]')
# ... KendoMan's (0x080C89C0) the same but that his Navi keeps the word's address at +0x48 (his 0x080C2498-side clears read it there)
# WoodMan's 0x080C9A70 keeps it at +0x40 with the same word store.
WORD_STORES_KEPT = ('str r7, [r0, #0x4c]', 'str r7, [r0, #0x48]', 'str r7, [r0, #0x40]')
# BN4's Navi chip objects read against BN6's Navi object (NAVI_OBJECT6), each by hand in both ROMs: BN4's fourth-kind type ->
# why BN6's object serves in its place. One not here is a decision
SPRITE_ONLY = {7: "ProtoMan's (HawkCut's Navi)", 8: "NumberMan's (NumbrBl's Navi)"}
OBJECTS = {
    0x46: "WindMan's (0x080E6E68): FireMan's 0x0F with registers r4, r6 and r7 saved and restored, the parameter "
          "at +4 a word, the spawner 0x080C3F8E. Only the wait after his attack differs (WAITS)",
    0x16: "AquaMan's (0x080E3958): GutsMan's 0x10 with extra saved registers r4, r6 and r7 and a call "
          "at 0x080E3A18 to his spawner (0x080BB132). The same check of the user's version byte",
    0x0F: "FireMan's (0x080E30BC): GutsMan's 0x10 without the user's version check, his parameter just "
          "the low byte of +4 (the upper three bytes zero in all three chip records), his spawner 0x080B9482",
    0x70: "WoodMan's (0x080E9DDC): ColdMan's 0x7B with the call at 0x080E9E60 to his spawner (0x080C9A70), "
          "the word's address held at +0x40",
    0x0B: "TopMan's (0x080E2B54): ColdMan's 0x7B with his own spawner (0x080B8748), r4 from +4 a byte "
          "where ColdMan's object loads a word. The upper three bytes are zero in all three chip records",
    0x18: "BurnerMan's (0x080E3AE8): as TopMan's 0x0B, his spawner 0x080BE328. The same three zero parameter bytes",
    0x0E: "SparkMan's (0x080E2FEC): as TopMan's 0x0B, his spawner 0x080B8B94. The same three zero parameter bytes",
    0x69: "NumbrBl's (0x080E970C): HawkCut's object (0x68) with the call at 0x080E97BA to NumberMan's spawner "
          "(0x080C8E98), the same registers and waits",
    0x68: "HawkCut's (0x080E95E0): RollAro's object (0x63) but for the registers its state that calls the Navi's spawner "
          "uses on the way (r7 for the power's low half where RollAro's uses r3; the side in r3 before them): the same "
          "words handed, r3 his side, which his spawner (GutsMan's shape) overwrites before it reads it",
    0x78: "DarkNeo's object (0x080EA668), as ColdMan's, with the same waits: step out by side, r3 zero for "
          "the first kind's 0x51 (0x080CB6E4), its word at +0x48, and step in on the frame the second count expires",
    0x10: "GutsMan's (0x080E31E8): its four states are BN6's Navi object's instruction for instruction (MegaMan stepped out and "
          "0x1E frames, the Navi's spawner called and his word waited for, 0x1E frames, MegaMan stepped in and 0x1E frames) but "
          "for three things. It steps MegaMan out by BN4's fourth-kind 0x0C (0x080E2D26, by his side), BN6 by its first-kind "
          "0x2D (0x080E266E, by his object): each engine's own, MegaMan's forms each game's. It hands the Navi bit 8 of r4 set "
          "where the user's AI data's +0x15 is 3 or more (0x080E3284-0x080E3296), which BN6's object does not (r4 the "
          "parameters alone): that byte is 0 for MegaMan (in every frame of bn4_chip_gutsman's BN4 trace; a Navi's AI data holds "
          "his version there), and the chip's GutsMan never reads his +5 (his region read whole). And its word for the Navi is its +5, BN6's its +0x18: "
          "the Navi keeps the address he is given",
    0x64: "GutPnch's (0x080E90CC): GutsMan's object (0x10) state for state, its timers and its step out and in the same "
          "calls (0x080E2D26), but for two things. Its state that calls the Navi's spawner hands him r4 the parameters whole "
          "([r5,#4], as BN6's object does) and no bit 8 by the user's AI data, with r3 his side, which the spawner "
          "(0x080C85C2) overwrites before it reads it. And its last state plays sound 0xB0 as it steps MegaMan in "
          "(0x080E91BC: movs r0,#0xb0), which GutsMan's does not and BN6's object does not: STEP_IN",
    0x63: "RollAro's (0x080E8FA0): GutPnch's object (0x64) state for state without its sound as MegaMan steps in, so "
          "GutsMan's but that it hands its Navi the parameters whole, and his side in r3 (ldrb r3,[r5,#0x16] at 0x080E9048), "
          "which his spawner stores: SHAPE_SIDE",
    0x7B: "ColdMan's (0x080EAA88; its routine BN4_CHIP_ROUTINES' 0x49, 0x080EAB36): BN6's Navi object's work in one state of "
          "three steps (its +0xB) where BN6's has four states, on other waits (WAITS): MegaMan stepped out by BN4's fourth-kind "
          "0x0C (0x080EAAE0, by his side, as GutsMan's), the Navi's spawner called with r4 the parameters whole, r3 0 and r7 "
          "its +0x60, a word (WORD), his word waited for, and MegaMan stepped in (0x080EAB30) as the object ends, with no wait "
          "after it. Its step out and in, the registers it hands its Navi and its end (+9 0x10, +0xA 0) are BN6's object's; "
          "its frames are the unit's waits",
    0x75: "LaserMan's (0x080EA3F8; its routine BN4_CHIP_ROUTINES' 0x43, 0x080EA4A6): ColdMan's object (0x7B) instruction for "
          "instruction, but its spawner's call (his, 0x080CAD98), its type's number and the spawn's store of r7 at +0x30: the "
          "same waits (WAITS) and the same word (WORD)",
    0x5F: "VideoMan's (0x080E8BA8; its routine BN4_CHIP_ROUTINES' 0x34, 0x080E8C56): ColdMan's object (0x7B) instruction for "
          "instruction at other places, so BN6's Navi object's work on ColdMan's waits (WAITS) and his word (WORD; his spawner "
          "0x080C7844 SHAPE_WORD's)",
    0x42: "MetalMan's (0x080E6A18; its routine BN4_CHIP_ROUTINES' 0x3C, his chips' third parameter its table's 0x10, the "
          "object six of BN4's Navis share): BN6's Navi object's states 0 and 4 instruction for instruction (MegaMan stepped out "
          "by BN4's fourth-kind 0x0C, 0x080E2D26, by his side, as GutsMan's; 0x1E frames; the Navi's spawner called the frame "
          "after, his word waited for), and its state 8 BN6's state 0xC (MegaMan stepped in, 0x1E frames, the object ended: "
          "+9 0x10). BN6's object waits 0x1E more in a state 8 of its own between the word and the step in, which BN4's has "
          "not: the unit steps in at once (IN_NOW). It hands the spawner its panel as a halfword and its side in r3, its word "
          "at its +5, its element its +0x17: SHAPE_XY_SIDE",
    0x66: "KendoMan's (0x080E93FC; its routine BN4_CHIP_ROUTINES' 0x37): ColdMan's 0x7B instruction for instruction (its routine, "
          "its states and its step: tools/xrecipe_thumb.py compare SAME), its Navi the first kind's 0x43 by his spawner "
          "0x080C89C0 (WORD, his word's address at the Navi's +0x48): the same reading, its frames the unit's waits",
}
# A BN4 Navi chip object whose waits are BN6's Navi object's but that steps MegaMan in as soon as the Navi is done, where BN6's
# waits 0x1E first (its state 8): BN4's fourth-kind type -> (its waits as timers() reads them, why). The unit carries it
# (XChipUnit.in_now): BN6's object's state 8 is aimed at a stub of the unit's home that, for its number alone, goes on to
# BN6's state 0xC in the same frame (src/emu/xchips_code.c in_now_stage)
IN_NOW = {
    0x42: ((0x1E, 0x1E), "MetalMan's object waits 0x1E out of its state 0 as BN6's, calls the Navi the frame after, and on the "
                         "frame his word is clear goes to its state 8, which steps MegaMan in and waits 0x1E before it ends "
                         "(0x080E6AF8): BN6's state 0xC's work, with no wait of BN6's state 8 before it"),
}
# A BN4 Navi chip object that waits other frames than BN6's Navi object (TIMERS6): BN4's fourth-kind type -> (its waits as
# timers() reads them, why). The unit carries them (XChipUnit.waits): the installer aims BN6's object's states 0, 8 and 0xC
# at stubs of the unit's home that, for this unit's number alone, set BN6's timers so that the Navi is called and MegaMan
# stepped in on BN4's frames (src/emu/xchips_code.c waits_stage)
WAITS = {
    0x46: ((0x1E, 0x3C, 0x1E), "WindMan's state 8 (0x080E6F30) waits 0x3C before the step in, the other counts BN6's"),
    0x70: ((0x0A, 0x14), "WoodMan's object (0x080E9DDC) counts the same frames in ColdMan's states"),
    0x0B: ((0x0A, 0x14), "TopMan's object (0x080E2B54) counts the same frames in ColdMan's states"),
    0x18: ((0x0A, 0x14), "BurnerMan's object (0x080E3AE8) counts the same frames in ColdMan's states"),
    0x0E: ((0x0A, 0x14), "SparkMan's object (0x080E2FEC) counts the same frames in ColdMan's states"),
    0x78: ((0x0A, 0x14), "DarkNeo's object waits as ColdMan's (0x080EA6BC, 0x080EA6F6)"),
    0x7B: ((0x0A, 0x14), "ColdMan's object steps MegaMan out and counts 0x0A down in the same frame (0x080EAADC-0x080EAAF2), "
                         "calls the Navi's spawner on the frame its count goes under 0 (the eleventh), counts 0x14 down only "
                         "while his word is 0 (0x080EAB16-0x080EAB22) and steps MegaMan in and ends on the frame that count "
                         "goes under 0: no wait after the step in. BN6's object waits 0x1E out of its own state, calls the "
                         "routine a frame after, waits 0x1E in a state of its own after the word and 0x1E more after its step "
                         "in"),
    0x75: ((0x0A, 0x14), "LaserMan's object waits as ColdMan's (0x080EA458, 0x080EA480: 0x0A, then 0x14 while his word is 0)"),
    0x66: ((0x0A, 0x14), "KendoMan's object, ColdMan's code (0x080E945C, 0x080E9484: the same counts at the same steps)"),
    0x5F: ((0x0A, 0x14), "VideoMan's object, ColdMan's instruction for instruction (0x080E8BFC-0x080E8C12 its step out and first "
                         "count, 0x080E8C36-0x080E8C42 its count while his word is 0, 0x080E8C50 its step in): the same waits"),
}
# A sound BN4's object plays as it steps MegaMan in, which BN6's Navi object does not: BN4's fourth-kind type -> (the movs that
# names it, the sound), checked against the instruction and its call. The unit carries the sound's slot (XChipUnit.step_in):
# the installer aims BN6's object's last state at a stub of the unit's home that plays it for this unit's number alone
# (src/emu/xchips_code.c step_in_stage)
STEP_IN = {0x64: (0x080E91BC, 0xB0)}
PLAY4 = 0x08000560   # BN4's PlaySoundEffect (r0 the song)
# The frames a BN4 Navi chip object waits (each `movs r0, #N; strh r0, [r5, #0x20]` of its states, in address order), BN6's
# Navi object's the control, read each run
TIMERS6 = (0x1E, 0x1E, 0x1E)


def navi_blocks():
    """the blocks BN4's Navis moved (src/emu/xnavi_bn4.c, in install order): (BN4's start, end, the copy's place as the C
    file names it, the Navi)"""
    with open(NAVIS_C, encoding='utf-8') as fh:
        text = fh.read()
    # A routine between a copied function and its literal pool can lie inside the block while
    # its bytes were zeroed. WindMan's movement test at 0x0800AE10 is in just such a gap.
    gaps = {}
    for name, body in re.findall(r'static const XvData (\w+)_data\[\] = \{(.*?)\};', text, re.S):
        zero = re.findall(r'\{ 0x([0-9A-F]{8}), 0x([0-9A-F]{8}), XV_ZERO \}', body)
        gaps[name] = [(int(lo, 16), int(hi, 16)) for lo, hi in zero]
    out = []
    for name, body in re.findall(r'static const XvBlock (\w+)_blocks\[\] = \{(.*?)\};', text, re.S):
        for lo, hi, base, off in re.findall(r'\{ 0x([0-9A-F]{8}), 0x([0-9A-F]{8}), (XN_BN4_CODE) \+ 0x([0-9A-F]+),', body):
            out.append((int(lo, 16), int(hi, 16), base, int(off, 16), name, gaps.get(name, ())))
    return out


def navi_sprites():
    """each moved BN4 Navi's battle sprite: BN4's list 2 number -> (BN6's list 2 number, the Navi), the one room's rows of
    src/emu/xnavi_bn4.c"""
    with open(NAVIS_C, encoding='utf-8') as fh:
        text = fh.read()
    out = {}
    for name, body in re.findall(r'static const XvSprite (\w+)_sprites\[\] = \{(.*?)\};', text, re.S):
        for num, to in re.findall(r'\{ 2, 0x([0-9A-F]{2}), 2, 0x([0-9A-F]{2}), XN_BN4_SPRITE, XN_BN4_SPRITE_SIZE \}', body):
            out[int(num, 16)] = (int(to, 16), name)
    return out


def t1_of(b4, t):
    """the first-kind type whose code holds `t`: (type, lo, hi), else None"""
    types = [b4.u32(X4.BN4['t1'] + 4 * i) & ~1 for i in range(X4.BN4['nt1'])]
    starts = sorted(set(types))
    lo = max((a for a in starts if a <= t), default=None)
    if lo is None or lo == starts[-1]:
        return None
    tys = [k for k, a in enumerate(types) if a == lo]
    return (tys[0] if len(tys) == 1 else None), lo, starts[starts.index(lo) + 1]


def region_walks(rom, lo, hi):
    """every routine of a type's region, from its routine and its jump tables: {entry: walk}"""
    todo, seen = [lo], {}
    while todo:
        e = todo.pop() & ~1
        if e in seen or not lo <= e < hi:
            continue
        w = T.walk(rom, e, region=(lo, hi))
        seen[e] = w
        todo += [t for t in w.bls.values() if lo <= t < hi]
        for v in w.lits.values():
            if v and lo <= v < hi and not v & 3:
                todo += [x for x in X4.table_at(rom, v, lo, hi) if lo <= (x & ~1) < hi]
    return seen


def timers(walks):
    """the frames an object's states wait: each movs r0, #N stored to its +0x20 by the next instruction, in address order"""
    out = []
    for e, w in sorted(walks.items()):
        addrs = sorted(w.insns)
        for a, b in zip(addrs, addrs[1:]):
            i, j = w.insns[a], w.insns[b]
            if i.form == 'movs' and i.f[0] == 0 and j.form == 'strh' and tuple(j.f) == (0, 5, 0x20):
                out.append((a, i.f[1]))
    return tuple(n for _, n in sorted(set(out)))


def spawner_of(b4, f, ty4, lo4, hi4):
    """the spawner of the chip's Navi its object calls: a routine in a first-kind type's region that spawns that type (BN4's
    first-kind spawner, r0 the type), named by a call of the object's or, where the object serves several Navis, by its
    table at the record's third parameter"""
    walks = region_walks(b4, lo4, hi4)
    def spawns(t):
        hit = t1_of(b4, t)
        if hit is None or hit[0] is None:
            return None
        w = T.walk(b4, t, region=hit[1:])
        return hit if any(s == SPAWN4_1 and T.back_value(w, a, 0)[0] == hit[0] for a, s in w.bls.items()) else None
    called = sorted({t for w in walks.values() for t in w.bls.values() if spawns(t)})
    if len(called) == 1:
        return called[0], spawns(called[0]), walks
    tabled = [[x & ~1 for x in X4.table_at(b4, v, lo4, hi4)] for w in walks.values() for v in w.lits.values() if v and lo4 <= v < hi4 and not v & 3]
    tabled = [t for t in tabled if t and all(spawns(x) for x in t)]
    idx = {r[0x12] for _, r in f.chips}
    if len(tabled) == 1 and len(idx) == 1 and not next(iter(idx)) & 3 and next(iter(idx)) // 4 < len(tabled[0]):
        t = tabled[0][next(iter(idx)) // 4]
        f.notes.append(f'its object serves {len(tabled[0])} Navis by a table of their spawners: its chips\' third parameter {next(iter(idx)):#x}, {t:08X}')
        return t, spawns(t), walks
    f.decide('entry', f'its object (the fourth kind\'s {ty4:#x}, {lo4:08X}-{hi4:08X}) names no one spawner of a first-kind type')
    return None, None, walks


def begin(b4, b6, f, ty4):
    """a Navi chip's unit: its object read against BN6's Navi object, its Navi's first-kind type's region the unit's block,
    its spawner the unit's entry"""
    types = [b4.u32(C.T4_TYPES + 4 * i) & ~1 for i in range(C.NT4)]
    starts = sorted(set(types))
    lo4 = types[ty4]
    hi4 = starts[starts.index(lo4) + 1]
    spawner, hit, walks = spawner_of(b4, f, ty4, lo4, hi4)
    if spawner is None:
        return False
    if ty4 not in OBJECTS:
        f.decide('object', f'its object (the fourth kind\'s {ty4:#x}, {lo4:08X}-{hi4:08X}) is not read against BN6\'s Navi object yet (OBJECTS)')
    else:
        f.notes.append(f'its object, the fourth kind\'s {ty4:#x} ({lo4:08X}-{hi4:08X}), not moved: BN6\'s Navi object in its place')
    f.step_in = 0
    if ty4 in STEP_IN:
        at, song = STEP_IN[ty4]
        i, nxt = T.decode(b4, at), T.decode(b4, at + 2)
        if not lo4 <= at < hi4 or i.text != f'movs r0, #{song:#x}' or nxt.form != 'bl' or nxt.target != PLAY4:
            f.decide('object', f'its object\'s sound as it steps MegaMan in is not movs r0,#{song:#x} and its call at {at:08X} (STEP_IN)')
        else:
            f.step_in = song
            f.notes.append(f'its object plays {song:#x} as it steps MegaMan in ({at:08X}), BN6\'s Navi object none: the unit\'s step_in')
    t6 = timers(region_walks(b6, NAVI_OBJECT6, NAVI_OBJECT6_END))
    if t6 != TIMERS6:
        sys.exit(f'xchiprecipe_bn4: BN6\'s Navi object at {NAVI_OBJECT6:08X} waits {t6}, not what this tool reads')
    t4 = timers(walks)
    f.waits, f.in_now = (), False
    if t4 != TIMERS6 and ty4 in IN_NOW and t4 == IN_NOW[ty4][0]:
        f.in_now = True
        f.notes.append(f'its object waits {tuple(hex(x) for x in t4)} frames, BN6\'s Navi object {tuple(hex(x) for x in TIMERS6)}: '
                       f'the unit steps MegaMan in at once ({IN_NOW[ty4][1]})')
    elif t4 != TIMERS6 and ty4 in WAITS and t4 == WAITS[ty4][0]:
        f.waits = t4
        f.notes.append(f'its object waits {tuple(hex(x) for x in t4)} frames, BN6\'s Navi object {tuple(hex(x) for x in TIMERS6)}: '
                       f'the unit\'s waits ({WAITS[ty4][1]})')
    elif t4 != TIMERS6:
        f.decide('object', f'its object waits {tuple(hex(x) for x in t4)} frames, BN6\'s Navi object {tuple(hex(x) for x in TIMERS6)}')
    sw = T.walk(b4, spawner)
    forms = tuple(sw.insns[a].form for a in sorted(sw.insns))
    f.r3 = R3_SIDE if forms == SHAPE_SIDE and SIDE_STORE in [sw.insns[a].text for a in sw.insns] else 0
    if f.r3:
        f.notes.append(f'his spawner ({spawner:08X}) takes his side in r3, which BN6\'s Navi object does not hand: the unit\'s entry a wrapper that loads it')
    elif forms == SHAPE_XY_SIDE and all(x in [sw.insns[a].text for a in sw.insns] for x in XY_SIDE_STORES):
        f.r3 = R3_SIDE_XY
        f.notes.append(f'his spawner ({spawner:08X}) takes his panel as a halfword in r1 and his side in r3, which BN6\'s Navi object '
                       'hands apart and not: the unit\'s entry a wrapper that joins the one and loads the other (R3_SIDE_XY)')
    elif forms == SHAPE_WORD and WORD_STORES[1] in [sw.insns[a].text for a in sw.insns] and \
            any(x in [sw.insns[a].text for a in sw.insns] for x in WORD_STORES_KEPT):
        if not f.waits:
            f.decide('entry', f'his spawner ({spawner:08X}) sets a word where BN6\'s Navi object has a byte, and the unit has no waits\' stubs (WORD)')
        else:
            f.notes.append(f'his spawner ({spawner:08X}) sets a word at BN6\'s object\'s +0x18 (SHAPE_WORD): the waits\' stubs know the unit by +0x3C')
    elif forms != SHAPE_XY:
        f.decide('entry', f'his spawner ({spawner:08X}) is not the shape BN6\'s Navi object calls (GutsMan\'s, 0x080B9B1C): a shim to write')
    if forms in (SHAPE_XY, SHAPE_WORD):
        handed = {T.back_value(w, a, 3)[0] for w in walks.values() for a, t in w.bls.items() if t == spawner}
        if handed == {0}:
            f.r3 = R3_ZERO
            f.notes.append(f'its object hands his spawner ({spawner:08X}) r3 0, his height (+0x3C) as BN4\'s spawn sets it, which '
                           f'BN6\'s Navi object hands its routine\'s address: the unit\'s entry a wrapper that sets it (R3_ZERO)')
    ty1, lo1, hi1 = hit
    f.entry, f.ty, f.lo, f.hi = spawner, ty1, lo1, hi1
    f.regions, f.roots = [(lo1, hi1, ('1', ty1))], [spawner, lo1]
    if ty1 == 0x12:
        # FireMan's key sequence table starts ten bytes before his dispatch entry. His code's two
        # pointers to that table and its pointer to the sequence move with the block (X4.pointers).
        if b4.u32(lo1 - 10) != lo1 - 6 or b4.u32(lo1 - 6) != 0x00100080 or b4.u16(lo1 - 2):
            f.decide('object', "FireMan's command sequence is not before his routine")
        f.regions[0] = (lo1 - 10, hi1, ('1', ty1))
    f.moved1 = {ty1: dict(lo=lo1, hi=hi1, routine=lo1)}
    f.navi_blocks, f.navi_calls = navi_blocks(), {}
    f.notes.append(f'the chip\'s Navi, the first kind\'s {ty1:#x} ({lo1:08X}-{hi1:08X}), which his spawner ({spawner:08X}) spawns: moved')
    return True


def navi_block(f, t):
    """the Navi's moved block that holds `t` (the first to install it): the copy's place as the C file names it, else None"""
    for lo, hi, base, off, name, gaps in getattr(f, 'navi_blocks', ()):
        if lo <= t < hi and not any(a <= t < b for a, b in gaps):
            return f'{base} + 0x{off + t - lo:X}', name
    return None


def aim_calls(f):
    """its calls into code a BN4 Navi's recipe moved: to that copy (the Navi's own objects, one copy run by both)"""
    for t in sorted(f.calls):
        hit = navi_block(f, t)
        if hit:
            f.aim[t] = (hit[0], f'{hit[1]}\'s copy of BN4\'s {t:08X} (src/emu/xnavi_bn4.c): the Navi\'s own object\'s code, one copy run by both')


def spawns1(f, alloc):
    """the spawn of the first-kind type it moves: the dispatch's number of the chips' Navis (TYPES1), the movs that names it
    changed, its call to the dispatch's spawner; xrecipe_bn4.spawns_of's decision answered"""
    for e, w in sorted(f.walks.items()):
        for site, t in sorted(w.bls.items()):
            if t != SPAWN4_1:
                continue
            ty, chain = T.back_value(w, site, 0)
            if ty not in getattr(f, 'moved1', {}) or len(chain) != 1 or chain[0][1] != 'movs':
                continue
            m = f.moved1[ty]
            if 'as' not in m:
                m['as'] = alloc.types1
                alloc.types1 += 1
                if m['as'] >= TYPES1[1]:
                    f.decide('type', 'the chips\' first-kind dispatch numbers (TYPES1) are spent')
                f.types.append((1, m['as'], ty))
            f.imms.append(dict(at=chain[0][0], form='THUMB_MOVS', rd=0, rn=0, was=ty, now=m['as'],
                               why=f'the chip\'s Navi\'s type {ty:#x} (the first kind): moved, the dispatch\'s {m["as"]:#x}'))
            f.spawn_calls[t] = X4.SPAWNERS4[t][1]
            f.decisions = [d for d in f.decisions if d != ('type', f'{site:08X}: it spawns a 1 type {ty:#x} which it does not move')]


def battle_sprite(f, site, chain, num):
    """his battle sprite (list 2): the moved Navi's own number there, which the Navis' rooms fill (src/emu/xnavi_bn4_room.h);
    True where answered"""
    moved = navi_sprites()
    hit = moved.get(num)
    if hit is None:
        # (a Navi BN4's battles have not moved: his sprite alone, at his seat's number of list 2, a seat a list 2 number
        # (Roll's 1 seat 0); the chips' sprite room filled from BN4's ROM as his chip runs, XChipUnit.sprite)
        seat = num - 1
        if num not in SPRITE_ONLY or seat in [to - SPRITE_FIRST for to, _ in moved.values()]:
            f.decide('sprite', f'{site:08X}: his battle sprite 2:{num:#x} is no moved BN4 Navi\'s (src/emu/xnavi_bn4.c) and none of SPRITE_ONLY')
            return True
        f.seat, f.sprite = seat, num
        f.notes.append(f'his battle sprite 2:{num:#x} ({site:08X}): {SPRITE_ONLY[num]}, no moved Navi\'s: his sprite alone at list 2\'s {SPRITE_FIRST + seat:#x} (seat {seat})')
        f.imms.append(dict(at=chain[0][0], form='THUMB_MOVS', rd=2, rn=0, was=num, now=SPRITE_FIRST + seat,
                           why=f'his battle sprite: BN4\'s list 2 {num:#x}, his seat\'s {SPRITE_FIRST + seat:#x} in BN6 (the sprite alone)'))
        return True
    to, name = hit
    f.seat = to - SPRITE_FIRST
    if site == 0x080CB382:
        f.imms.append(dict(at=0x080CB3C0, form='THUMB_ADDS', rd=4, rn=0, was=num, now=to,
                           why="DarkNeo's shadow: the battle sprite as the second byte of r4 at 0x080CB3C6"))
    # A Navi's effect that uses his battle sprite (DarkNeo's Bass, 0x59) is installed by the Navi already.
    with open(NAVIS_C, encoding='utf-8') as fh:
        found = re.search(r'static const XvId ' + re.escape(name) + r'_effects\[\] = \{(.*?)\};', fh.read(), re.S)
    if found:
        f.navi_effects = {(num, int(k, 16)): int(v, 16) for k, v in re.findall(r'\{ 0x([0-9A-F]+), 0x([0-9A-F]+) \}', found[1])}
    f.notes.append(f'his battle sprite 2:{num:#x} ({site:08X}): {name}\'s, list 2\'s {to:#x} (seat {f.seat})')
    f.imms.append(dict(at=chain[0][0], form='THUMB_MOVS', rd=2, rn=0, was=num, now=to,
                       why=f'his battle sprite: BN4\'s list 2 {num:#x}, the moved Navi\'s {to:#x} in BN6 ({name}\'s)'))
    return True
