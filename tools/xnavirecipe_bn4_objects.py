"""xnavirecipe_bn4_objects.py: what BN4's Navis' moved objects ask of tools/xnavirecipe_bn4.py's walk past the families'
machinery (docs/multirom/bn4-navis.md, ThunderMan built): the routines they call that the families' pairs lack (their twins,
audits and copies), their sprites of list 5, a sound past a byte named by a movs and an adds, the routines their jump tables
name that are copied with them. A Navi's init and the companions it spawns are tools/xnavirecipe_bn4_init.py's.

Imported by tools/xnavirecipe_bn4.py alone. Numbers only: BN4's and BN6's addresses, read from both ROMs and each said why."""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import bn4_navis as N  # noqa: E402
import bn4_twins  # noqa: E402
import xrecipe_bn4 as X4  # noqa: E402
import xrecipe_thumb as T  # noqa: E402

# the fourth kind's types (bn4.h BN4_T4_TYPES, 130) and its spawner (BN4_SPAWN_4)
T4_TYPES, NT4, SPAWN4 = 0x08003F78, 130, 0x08003344

# BN4's routines his code calls with a BN6 twin the families' pairs did not find (tools/bn4_twins.py's way: BN4 -> BN6, its
# source), each body read in both ROMs (tools/xrecipe_thumb.py's walk)
TWINS = {
    # the panels of a type on a side counted (BN4_PANEL_COUNT, r0 the type, r1 the side): BN6's BN6_PANEL_COUNT, the chips' pair
    # (tools/xchiprecipe_bn4.py, NaviPowers'), its type given BN6's by panel_args; LaserMan's Holes (0x080BFC30)
    0x08009F40: (0x0800CDB4, 'laserman'),
    # a side's count of enemies standing (BattleState +4 + its side) less one, the families' dying's (BN4_DYING): BN6's
    # 0x0800A10C the same eight instructions (ldrb [r5,#0x16]; adds #4; [eToolkit +0x18]; ldrb, subs #1, strb; mov pc,lr)
    0x08007990: (0x0800A10C, 'thunderman'),
    # a panel broken where it stands free, else cracked (his 0x71's, at 080DB6B0): BN6's 0x0800CA8C (audited, AUDITS)
    0x08009BF0: (0x0800CA8C, 'thunderman'),
    # SearchMan's hiding (docs/multirom/bn4-navis.md, SearchMan built): an object made invisible for r0 frames (its collision
    # data's +0x1A, flag 4, its +0 bit 2 cleared), and shown again (+0x1A 0, flag 4 cleared): BN6's 0x080101AE and 0x080101C4
    # the same bodies at BN6's +0x26 (its invisibility's timer, BN6's 0x08010162 against BN4's 0x0800C0DA): LAYOUT
    0x0800C126: (0x080101AE, 'searchman'),
    0x0800C13C: (0x080101C4, 'searchman'),
    # his marker's (the fourth kind's 0x3E, moved: MOVE4): its end (+8 8, BN6's of the same bytes at 0x080E60E2, its twin
    # marker's), its dying (the object freed, BN6's 0x08016C9C the same), and whether a side's object is seen (audited, AUDITS)
    0x080E65DA: (0x080E60E2, 'searchman'),
    0x0801056E: (0x08016C9C, 'searchman'),
    0x0800B0CA: (0x0800EB6C, 'searchman'),
    # ColdMan's ice cube (the third kind's 0x59, an actor: ACTOR_RUN4), each audited (AUDITS): its step begun, its states run
    # from its table, its generic 5 (pushed, the cube's kin's)
    0x080139D8: (0x0801AD9E, 'coldman'),
    0x08013F3E: (0x0801B394, 'coldman'),
    0x0801143C: (0x08017E26, 'coldman'),
    # MetalMan's MetalGear (the third kind's 0x76, an obstacle the obstacles' runner runs: ACTOR_RUNS4), each audited (AUDITS):
    # its step begun, its states run from its table with its HP, its generic 5 (pushed, BN6's gear's own: 0x080D8FD4's table)
    0x080139A0: (0x0801AD6A, 'metalman'),
    0x0801427A: (0x0801B878, 'metalman'),
    0x080112C4: (0x08017CC0, 'metalman'),
    # KendoMan's test of a side's player's flags (his state 9's, 0x080C2172: r0 0x40, r1 the side's index by 0x08007EFA): the
    # battle state's players (BN4's +0x44 by the index, BN6's +0x80) and their AI data's flags word (BN4's +0x4C, BN6's +0x48),
    # ANDed with r0; BN6's 0x08010300 the same body at its offsets (LAYOUT), each game's neighbours the flags' set, clear,
    # write and read (BN4's 0x0800C1E8-0x0800C202, BN6's 0x08010312-0x0801032C). Its bit 0x40 is the same in both: MegaMan's
    # state of a chip in use sets it after clearing 0x10 (BN4's 0x080EECD6, BN6's 0x080F18F0) and clears it as it ends (BN4's
    # 0x080EEB96, BN6's 0x080F16D8); BN6's own reader of it is a virus's (0x080D5832, r0 0x40)
    0x0800C1D6: (0x08010300, 'kendoman'),
}
# the collision data's offsets his code names that the families' (xrecipe_bn4.COLL4TO6) lack: BN4's -> BN6's, each from both
# games' code
COLL4TO6 = {
    # the invisibility's timer: BN4's 0x0800C0DA (from the Navi and player runners, 0x08013EF2 and 0x08013BE4) and BN6's
    # 0x08010162 (from the status step, 0x0801B12E) the same body, 0xFFFF for ever, else less 1 a frame and flag 4 cleared
    # under 0 (sound 0xB0 and 0x94 as it ends); a hit clears it (BN4's 0x0800C110, BN6's 0x08010198)
    0x1A: 0x26,
    # the invisible's marker, kept by the hide step (BN4's 0x0800C0A6 at +0x7C, BN6's twin 0x0801012C at +0x50, BN5's sea's
    # marker's place too)
    0x7C: 0x50,
}
# fourth-kind types moved with him though a twin of BN6's spawns one of that number: the reason each (a type of BN6's of
# another body)
MOVE4 = {
    0x47: "Bass's marker (his 0x080C502C, through its spawner 0x080E70D6): blinking a frame in three while its +5 counts down; "
          "BN6's spawner the symbol map pairs it with (0x080C1CB8) spawns the fourth kind's 0x29 and copies its owner's +0x20 "
          "from r7, not its own +0x20",
    0x3E: "the invisible's marker: BN6's 0x3E (0x080E5FF8) spawns effect 0x5D on its first update (its +0xB the flag) and "
          "draws list 3's 0, BN4's (0x080E64FC) neither, drawing list 3's 0x2D",
    0x31: "his shots' trails (his state 60's kind 0, the third kind's 0x60's kinds 1 and 2): BN6's 0x31 (0x080E50A8) runs its kinds "
          "by its own tables (its sprites at 0x080E5084, its kinds' routines at its +4's table) as other objects; BN4's kind 1 ran "
          "its state 0x28 where BN6's ran 0 (searchman_v1 at t741, +9)",
}
AUDITS = {
    (0x08009BF0, 0x0800CA8C): ('ok', "a panel (r0, r1) of a floor (0x10) broken (type 1, its flags' low bits 1, the crack's sound) "
                                     "where none of its occupants' flags is set, else cracked (type 3, flags + 0x40); BN6's the "
                                     "same at its offsets (flags +0x14, type +2 and its drawn type +6) and its own sound (0x97), "
                                     "but: BN4's test of flag 0x20000 first (no change), which only BN4's type 5 gives and no BN6 "
                                     "panel has (GutsMan's crack's audit); BN4's occupants' mask 0x0F0A0080 where BN6's is "
                                     "0x0F880080 (BN6 counts 0x00800000 an occupant's, BN4's break does not); and BN4 returns 0 "
                                     "after a crack where BN6 returns 1, which his one call (080DB6B0) drops (movs r0,#1 next). "
                                     "The mask's bit is the differential's to show: his panels' flags are compared each frame"),
    (0x0800B0CA, 0x0800EB6C): ('ok', "whether side r0's object is seen (his marker's update, 0x080E65B0): 1 where r0 is MegaMan's "
                                     "side (the battle state's +0xD; BN6's 0x0800A9EC the same test), else 0 where that side's "
                                     "player has collision flag 0x2000, else 1. BN4 reads the player at the battle state's +0x44 "
                                     "(MegaMan's side's, BN4_BATTLE_PLAYERS' first), BN6 the other side's by 0x080103BC: the same "
                                     "object wherever r0 is not MegaMan's side, the only case either reads it (two sides). Only r0 "
                                     "is read after the call (tst r0,r0 at 0x080E65B4)"),
    (0x08010276, 0x080166AE): ('ok', "the engine's generic state 3 (struck), each game's own body: the entry of ColdMan's ice cube's "
                                     "BN4 table, which no code reads once its table in BN6's layout is the one handed to the "
                                     "runner (actors); BN6's generic 3 there, as in every moved family's states (the chips' audit of "
                                     "TimeBomb's bomb)"),
    (0x080139D8, 0x0801AD9E): ('ok', "an actor's step begun (ColdMan's ice cube's update, 0x080D8A9A), each engine's own: BN4_STEP_BEGIN's "
                                     "statuses (0x0801393E, BN6's twin 0x0801AD12, the chips' audit) and, after a hit that pushes an "
                                     "obstacle, its flags 0x100 and 4 set (so the actors' runner enters its state 5, pushed) and its "
                                     "hits' damages cleared (BN4's 0x08013588: 0x14 bytes from its collision data's +0x28; BN6's "
                                     "0x0801A6A6 from +0x80) and BN6's +0x0F 1. BN6's own obstacles call it (0x080C8ADC, 0x080D1296, "
                                     "0x080D3B9E, 0x080D9D5C) where BN4's one caller is the cube: the statuses are each engine's rules, "
                                     "as a moved family runs BN6's. The push's test is each engine's own too: BN4's its hit bits' (+0xD) "
                                     "0xFC with bit 1, BN6's its hit bits' (+0xF) 0x40, which a BN4 attack that pushes is given "
                                     "(PUSH_BIT6: ColdMan's kick)"),
    (0x08013F3E, 0x0801B394): ('ok', "the actors' runner, each engine's own (the chips' audit, TimeBomb's bomb): r0 the object's state "
                                     "table, its CurAction the entry run; BN4's generic 0-5 and own from 6, BN6's 0-7 and from 8, so "
                                     "the cube's table is handed in BN6's layout (ACTOR_RUN4, actors) and its own states' numbers "
                                     "shift"),
    (0x0801143C, 0x08017E26): ('ok', "an obstacle's state 5, pushed (BN4's rock cube's slot, BN6's RockCube's): three steps by its +0xD, "
                                     "the third the same body; the first BN4's with BN6's own rule added (its push's way kept at "
                                     "+0xC and a step by a table where its panel's flags have 0x20, 0x08017EA2), the second "
                                     "likewise BN6's. A pushed cube slides by BN6's rule, as a pushed foe does (bn4_chip_magbolt's "
                                     "notes); ColdMan's ice cube's slot 5, no ColdMan spec pushes one"),
    (0x080139A0, 0x0801AD6A): ('ok', "an obstacle's step begun (MetalMan's MetalGear's update, 0x080DBE6C), each engine's own: "
                                     "BN4_STEP_BEGIN's kin without the heavy hit's clear (0x080139D8 has it), BN6's the same steps "
                                     "(0x0801AD6A, the kin before 0x0801AD9E). BN4 clears its sprite's +0x15 high nibble (0x08002E44) "
                                     "only while the battle runs (0x08007A8C's bit 0), BN6 (0x08002DD8, the same body) every frame "
                                     "before its test: a frame of the paused opening apart, the differential's to show"),
    (0x0801427A, 0x0801B878): ('ok', "the obstacles' runner (r0 the state table, its CurAction +9 the entry run), each engine's own: "
                                     "BN4's generic 0-5 and own from 6, BN6's 0-7 and from 8 (its one caller, 0x080D8FD4, BN6's gear "
                                     "of the same states: 0 and 2 its own, 5 0x08017CC0), so the MetalGear's table is handed in BN6's "
                                     "layout (actors) and its own states' numbers shift. Its steps the same (its final damage taken "
                                     "from its HP with the hit's sound, ended where its HP runs out, its statuses), but: BN6 ends it "
                                     "on a hit of BN6_ACTOR_ENDING_HITS (0x0C800002, BN4's the same word) only where its +0x64 is 0, "
                                     "its HP zeroed (BN4 keeps it), and on its flags' second word's 0x8000 too. His gear's +0x64 "
                                     "is never written (0, so ended as BN4's) and no code of it reads its HP after; a gear struck "
                                     "so is not reached by metalman_v1 (MegaMan idle)"),
    (0x080112C4, 0x08017CC0): ('ok', "an obstacle's state 5, pushed (the MetalGear's slot; BN6's gear's, 0x080D9008's fifth): three "
                                     "steps by its +0xD, the third the same body, the first and second the same steps but its slide "
                                     "4 px a frame faster in BN4 (0x80000 against BN6's 0x60000, 0x08011364) and BN4's stop on its "
                                     "panel type 0xA (none in BN6). A pushed gear slides by BN6's rule, as ColdMan's pushed cube "
                                     "does; no MetalMan spec pushes one"),
    (0x0800C1D6, 0x08010300): ('ok', "a side's player's flags ANDed with r0 (KendoMan's state 9, 0x080C2172: r0 0x40, MegaMan's chip in "
                                     "use; r1 the side's index): the battle state's player by r1 (BN4's +0x44, BN6's +0x80: each "
                                     "engine's own table of its players), his AI data (+0x58 in both) and its flags word (BN4's +0x4C, "
                                     "BN6's +0x48), each game's own place of the same word: the bit's setters and clearers are "
                                     "MegaMan's chip state's in both (0x10 cleared and 0x40 set as a chip is used: BN4's 0x080EECCE-"
                                     "0x080EECD6, BN6's 0x080F18E8-0x080F18F0; 0x40 cleared as it ends, BN4's 0x080EEB94, BN6's "
                                     "0x080F16D6). Only r0's flags (beq at 0x080C2176) are read after the call"),
    # (the symbol map's pairs by their calls alone, bn6f's names: each body read in both ROMs, and judged where they are called)
    (0x0801466A, 0x0801BE28): ('ok', "called by his companion's and his cloud's (the third kind's 0x6A) updates only while the battle "
                                     "is not running (0x08007A8C's bit 0 clear, BN6's 0x0800A0F0 the same body), in its place: "
                                     "BN4's blinks the object (its +0 bit 2 by the clock's bit 1, 0x080019C0) while [BattleState "
                                     "+0x3C]+6 has 0x20, BN6's (bn6f's nullsub_10) does nothing. Interim, assumed inert: that bit's "
                                     "setter unread; the differential compares his objects' +0 in the paused opening"),
    (0x080406A4, 0x0800A03C): ('ok', "called by his cloud's update (0x080DAB54) and the third kind's 0x6F's (0x080DB2F8, "
                                     "0x080DB314) before they move: BN4's tests its event flag 0x1187 (0x0802509C, eToolkit +0x48's "
                                     "flags), BN6's (bn6f's battle_isPaused) BattleSettings +0xA. Interim, assumed: neither set in a "
                                     "run's battle (flag 0x1187's meaning unread); the differential shows both answer 0 in its battle"),
}
# the engine's routines his code calls with no BN6 twin, copied with him (tools/xnavirecipe_bn4.py NAVI_COPIED's way)
COPIED = {
    0x080CB0D0: "an effect (0x6D) at a place about the object at random (0x08014620's offsets, its mask 0x1F; BN6's twin "
                "0x0801BDDE) at its height + 0x22: Bass's state 6's tail (0x080C4B06), a leaf of the first kind 0x4F's block "
                "(0x080CBxxx), no BN6 routine of its body; copied",
    0x080D4002: "BurnerMan's flame's collision region spawned (r4 its word 0x04050101, r6 its damage, r7 3, then the third kind "
                "0x7C's spawner 0x080DCD3A) and its +0x20, +0x17 and +0's bit 0x10 set from its spawner: a leaf of another type's "
                "block (0x080D3xxx), no BN6 routine of its body; copied",
    0x080DCD84: "an object's +0x20 made 1 where r0 holds one (a leaf in the third kind 0x7C's block, its region's end): no BN6 "
                "routine of its body; copied",
    0x0800AD54: "the can-move check's kin (its flags against 0x1040, then its panel's type): BN4_CAN_MOVE's body (0x0800AD2A, "
                "0x5040) with another mask, no BN6 routine of its body; copied, its panel's type read at BN6's +2 (BN4's +0)",
    0x080D97F8: "an object's x moved by r0 toward its side's front (its +0x36 by +0x16): a leaf in the third kind's 0x69's block, "
                "its fields BN6's the same (its spawn's +0x34 a word, +0x16 its side); copied",
    0x0801052C: "the families' dying (BN4_DYING), his companion's jump table's +8: its collision data let go (BN6's 0x080198CE, "
                "LAYOUT), its object freed and its side's count less one (0x08007990, BN6's 0x0800A10C); no BN6 routine of its "
                "body (BN6's virus object keeps its own); copied",
    0x0800A2E4: "SearchMan's: the panels of the rows 3 to 1 and the columns from his side's edge whose flags (0x08009A86, BN6's "
                "0x0800C8F8) have r2 and none of r3, into r7's bytes (column | row << 4), r1's flags met first counted; no BN6 "
                "routine of its body (a search of BN6 by its bytes); copied, its fields none but the object's side",
    0x0800C0A6: "the invisible not drawn and its marker kept (BN4_HIDE_STEP, run by BN4's runners before every state): BN6's twin "
                "(0x0801012C) spawns BN6's own marker, another object (MOVE4); copied, its marker BN4's moved, its +0x7C BN6's +0x50",
    0x080DFF44: "JunkMan's junk's test (the third kind 0x97's update, 0x080E0058): its collision data's hits word (BN4's +0x54, "
                "BN6's +0x70) against its table by its side (0x00550000 side 0's, 0x00AA0000 side 1's: the alliance bits of "
                "BN4_COLL_MASKS' words of regions 2, 13 and 20, BN6_COLL_MASKS' the same); a leaf before the third kind 0x96's "
                "spawner, no BN6 routine of its body; copied, its +0x54 BN6's +0x70, its table with it (NAVI_COPIED_DATA)",
    0x080DF332: "SearchMan's shot's test: its collision data's hits word (BN4's +0x54, BN6's +0x70) against the other side's "
                "bits (0x0A800000 a side 1 object's, 0x05800000 a side 0 one's, BN6's alliance bits the same: BN4_COLL_MASKS); "
                "a leaf in the third kind's 0x5F's block, no BN6 routine of its body; copied, its +0x54 BN6's +0x70",
    # (KendoMan's: docs/multirom/bn4-navis.md, KendoMan built)
    0x080B5770: "KendoMan's search ahead (his decision, 0x080C1CD2): r6 the other side, r4 4, then 0x0800F902 (BN6's 0x08015D46, "
                "SAME) with his r0-r3 and r7: a leaf of NormalNavi's block (0x080B5xxx), no BN6 routine of its body; copied",
    0x080CD708: "an object's end where r0 holds one (+8 8): a leaf in the third kind 0x02's block, which he moves, called by his "
                "state 12 (0x080C249A) on the object he keeps at his +0x4C; its body is six other blocks' too (ambiguous by "
                "bytes alone), so copied as his moved block's own",
}
# effects his code spawns by an id ORed with a flip (r4 = movs id | bit 9 drawn: BN4_SPAWN_EFFECT's r4 high byte its flags):
# the effect's site -> (the movs of its id, the orrs, why); the id given BN6's as xrecipe_bn4.effects_of gives a movs's
FLIPPED_EFFECTS = {
    0x080D8840: (0x080D8830, 0x080D8832, "his shot's hit (the third kind's 0x57): r4 8 ORed with the RNG's bit 1 shifted to bit 9, "
                                         "BN4_SPAWN_EFFECT's flip, the id its low byte"),
    0x080F3E4A: (0x080F3E46, 0x080F3E48, "MetalMan's fist's landing (MegaMan's state 105's step, 0x080F3E36): r4 0x47 ORed with his "
                                         "side shifted to the second byte, BN4_SPAWN_EFFECT's flags, the id its low byte"),
}
# effects his code spawns by an id added last to a word his side and flags were ORed into (movs r4,#2; lsls r4,#16; his side
# << 8 ORed; adds r4,#id: BN4_SPAWN_EFFECT's r4, its flags above the id's byte): the effect's site -> (the adds, why); the id
# given BN6's as a movs's is
ORRED_EFFECTS = {
    0x080C2362: (0x080C234E, "KendoMan's slash's effect (his state 11, 0x080C2340-0x080C2362): r4 0x20000 ORed with his side "
                             "<< 8, then the id added"),
    0x080C88A8: (0x080C8892, "KendoMan's Navi chip's slash's effect (the first kind's 0x43, 0x080C8888-0x080C88A8): r4 ORed with "
                             "the other side << 8, then the id added"),
}
# effects his code spawns by an id read from a table by his version (ldr r2,=table; ldrb r4,[r2,version]; then the other
# side ORed into r4's second byte, BN4_SPAWN_EFFECT's flags): the effect's site -> (the table, in a block he moves, its
# entries, why); each entry's effect given BN6's as a movs's is, the copy's bytes rewritten (XvByte)
EFFECT_TABLES = {
    0x080C4D1A: (0x080C4D5A, 2, "Bass's effect by its r1 (0 or 1: 0x5B, 0x5C) at a column offset by his facing (0x080C4D58), "
                                "his side in r4's second byte (his calls at 0x080C5784, 0x080C582A, 0x080C588E)"),
    0x080CE212: (0x080CE277, (2,), "VideoMan's third kind 0x08's effect by its +4 (7 bytes: 0, 0, 0, 0, 0, 0, 0x2B) handed the "
                                   "pattern of effects (0x0801457E) in r2; he spawns its kind 2 alone (0x080DE59C), the entries he "
                                   "never spawns left as BN4's"),
    0x080D18CE: (0x080D191C, 4, "SparkMan's object's effect by his version (0x080D18B4-0x080D18C0: 0x19, 0x17, 0x18, 0x18), the "
                                "other side ORed into r4's second byte"),
}
# the battle's flags (BN4's 0x08007A8C, BN6's 0x0800A2F0 the same body) where a moved object no state runs gates its update on
# their bit 0, the fight's: BN4's state runner runs the Navi's states through the paused opening, so his first own state and
# that object's first gated frame are the fight's first in BN4; BN6's runs none there (0x0801B1C4's pause test), his first
# own state a frame into the fight. Aimed at the dispatch's XV_FIGHT_FLAGS (bit 0 from the fight's second frame,
# src/emu/xvirus_dispatch.c), the object starts with his first own state as in BN4. By the Navi's BN4 type, its sites read
FIGHT_FLAGS4 = 0x08007A8C
FIGHT_GATED = {
    0x32: "ThunderMan's companion's update (0x080C3B42) and his cloud's (0x080DAB26): each gated on bit 0, else the paused "
          "blink alone; thunderman_v1's cloud a step ahead at the battle's offset before (+7 2 against 1 at t1)",
    0x3F: "MetalMan's MetalGears' state 0 (0x080DBEFA): on to their own state 6 at bit 0, else the paused blink; metalman_v1's "
          "gears a step ahead at the battle's offset before (+9 8 and +0xB 4, their slide begun, against BN4's 6 and 0 at t1)",
}
# ... and where they wait on the battle's time-stop test instead (BN4's 0x08007948: the flags' bit 4, set through the paused
# opening; BN6's 0x0800A098 the same body), every call of it in his recipe aimed at XV_FIGHT_STOP (bit 4 through the fight's
# first frame too, src/emu/xvirus_dispatch.c): his objects and his update's calls start with his first own state; his states'
# calls of it see nothing new, BN6's state runner running none at the fight's first frame. By the Navi's BN4 type, its sites
STOP4 = 0x08007948
STOP_GATED = {
    0x22: "BurnerMan's flames' update (0x080D4280) and his update's two calls before his runner (0x080BDD60): each waits while "
          "bit 4 is set, so in BN4 they begin at the fight's first frame with his first own state; burnerman_v1's flames' timer "
          "and his +0x60 a frame ahead in BN6 at the battle's offset before (their +0x20 0x3B against 0x3A at t1, his flames' "
          "region spawned at BN4's t121 and BN6's)",
    0x2F: "VideoMan's update's two calls after his present (0x080C2D88, 0x080C2DF4: his recorders' counters, Rewind's HP) and "
          "his recorders' update (the third kind 0x5B): each waits while bit 4 is set, so in BN4 they begin at the fight's first "
          "frame with his first own state",
}

# its pools' words that look like addresses and are numbers (bn4_twins.NUMBERS' way)
NUMBERS = {
    0x04050301: "a collision region's spawn word (object_spawnCollisionRegion's r4, as 0x04050601 and 0x0405FF01): BN6's own "
                "attacks pass the same (its pools at 0x080E4A44 and 0x08101400)",
    0x05800000: "SearchMan's shot's test (0x080DF332): the hits word's bits of a side 0 object's foes (0x0A800000 a side 1 "
                "one's), as BN4_COLL_MASKS' and BN6_COLL_MASKS' alliance bits",
    0x0405FF09: "a collision region's spawn word (SearchMan's shot's, 0x080D7D56, r4 of 0x080CD7E2: BN6's 0x080C6BDA), as "
                "0x0405FF01",
    0x04050201: "a collision region's spawn word (AquaMan's third kind 0x27's, 0x080D1B60, its r4 to 0x080CD7E2): BN6's own "
                "attacks pass the same to its twin (0x080CABAC's to 0x080C6BDA)",
    0x06050A01: "a collision region's spawn word (JunkMan's third kind 0x98's, 0x080E02D8, its r4 to 0x080CD7E2): BN6's own "
                "attacks pass the same to its twin 0x080C6BDA (seven of its pools, 0x080BD3A0 the first)",
    0x04050001: "a collision region's spawn word (object_spawnCollisionRegion's r4, Roll's MegaMan's state 44 at 0x080EF9EC, as "
                "0x04050301): its bytes as 0x04050301's, its third byte 0",
    # (WoodMan's: docs/multirom/bn4-navis.md, WoodMan built)
    0x03840000: "a panel's occupants' bits WoodMan's third kind 0x07 may not stand on (0x080CDF82, its panel's flags by "
                "0x08009A86, BN6's 0x0800C8F8): each game's panel flags OR in their occupants' alliance words' high halves "
                "(BN4's collision +0x58 at 0x0800A410, BN6's +0x30 at IWRAM 0x03007974), the same words of both games' "
                "collision masks' tables (BN4_COLL_MASKS, BN6_COLL_MASKS: 0x2A80, 0x5584 alike)",
    # (ColdMan's: docs/multirom/bn4-navis.md, ColdMan built)
    0x07800000: "a panel's flags ColdMan's steps may not find (r3 of object_checkPanelParameters, 0x08009EAC, BN6's 0x0800CC86 "
                "the same body, at 0x080C9D7C; and of 0x08009FC4, BN6's 0x0800CE64, at 0x080C9DCA): 0x03800000's bits and the "
                "enemy's alliance 0x04000000 (CirKill's 0x04080080); BN6's own code names the same mask (0x080BF7C4, r3 of a panel "
                "search)",
    # (KendoMan's: docs/multirom/bn4-navis.md, KendoMan built)
    0x04050501: "a collision region's spawn word (KendoMan's slashes, 0x080C276E and his third kind 0x8B's 0x080DEADA, r4 of "
                "0x080CD7E2: BN6's 0x080C6BDA), the form of 0x04050301",
    0x0405FF04: "a collision region's spawn word (KendoMan's slash at 0x080C2334, r4 of 0x080CD7E2: BN6's 0x080C6BDA), the form "
                "of 0x0405FF01",
    0x08800000: "the hits word's bits KendoMan's third kind 0x8B tests (0x080DEA54, its collision's +0x54, BN6's +0x70): the "
                "attackers' alliance words ORed in by both games' hit passes, as 0x08000000 (SparkMan's) and 0x0C000000",
    0x0C000000: "the hits word's bits WoodMan's third kind 0x95 tests (0x080DFB78, its collision's +0x54, BN6's +0x70): the "
                "attackers' alliance words ORed in by both games' hit passes (0x08012BE8, BN6's 0x081D7840), as 0x0A800000",
    # (LaserMan's: docs/multirom/bn4-navis.md, LaserMan built)
    0x0B05FF08: "a collision region's spawn word (LaserMan's third kind 0x41's, 0x080D58CE, its r4 to 0x080CD81E), as 0x0405FF09 "
                "with its first and last bytes its own",
}
# the kinds a moved object's code spawns of a type whose kinds' table bn4_twins.TABLES reads, where r4 is no constant but a
# byte of a table by the Navi's version: the spawn's site -> (the table, why)
KINDS_BY_VERSION = {
    0x080EFB20: (0x080BC300, "Roll's MegaMan's state 45 spawns the third kind's 0x0B with r4 her attack's +0xC, set by her "
                             "decision (0x080BC2D8) from this table by her version (6, 7, 8, 9)"),
    0x080F50B6: (0x080F50E4, "WoodMan's MegaMan's state 108 spawns the third kind's 0x0B with r4 this table's byte by his "
                             "attack's +0xC, his version (0x080C9018, the one decision that sets CurAction 10): 0x10, 0x11, "
                             "0x12, 0x12"),
}
# ... and where r4 is a kind by a compare of the Navi's version (movs r1,#a; its version against 3; movs r1,#b; then r4 0x1A00 | r1):
# the spawn's site -> (its kinds, why)
KINDS_BY_COMPARE = {
    0x080C04DC: ((0x29, 0x33), "Duo's init's tail spawns the third kind's 0x02 (0x080C04C0) with kind 0x29, his SP's 0x33 "
                               "(0x080C04C2-0x080C04D0)"),
    0x080C0C06: ((0x29, 0x33), "Duo's state 14 spawns it again (0x080C0BF2-0x080C0C00), the same kinds"),
}


def install(pairs):
    """his pairs, audits, copies and numbers into the shared tables, for the Navis' walk (after the families')"""
    pairs.twins.update({a: b for a, (b, _) in TWINS.items()})
    pairs.twin_src.update({a: 'project:' + s for a, (_, s) in TWINS.items()})
    bn4_twins.AUDITS.update(AUDITS)
    bn4_twins.NUMBERS.update(NUMBERS)
    for k, v in COLL4TO6.items():
        X4.COLL4TO6.setdefault(k, v)


def t4_of(b4, t):
    """the fourth-kind type whose code holds `t` (its routine to the next type's): (type, lo, hi), else None"""
    types = [b4.u32(T4_TYPES + 4 * i) & ~1 for i in range(NT4)]
    starts = sorted(set(a for a in types if T.is_code_ptr(a | 1, b4)))
    lo = max((a for a in starts if a <= t), default=None)
    if lo is None or lo == starts[-1] or t - lo > 0x1000:
        return None
    tys = [k for k, a in enumerate(types) if a == lo]
    return (tys[0] if len(tys) == 1 else None), lo, starts[starts.index(lo) + 1]


def moved4(b4, f, pairs):
    """his calls into a fourth-kind type's spawner BN6 has no twin of (SearchMan's scope, 0x2E): the type moved with him, its
    region one of his (walked from its routine), the call his own; the new roots"""
    roots = set()
    for t in sorted(f.calls):
        hit = None if t in X4.SPAWNERS4 else t4_of(b4, t)
        if hit is None or hit[0] is None:
            continue
        ty, lo, hi = hit
        if pairs.twin(t)[0] is not None and ty not in MOVE4:
            continue   # (a spawner with a twin of BN6's: GutsMan's debris, BN4_SPAWN_DEBRIS)
        w = T.walk(b4, t, region=(lo, hi))
        if not any(s == SPAWN4 and T.back_value(w, a, 0)[0] == ty for a, s in w.bls.items()):
            continue
        moved = getattr(f, 'moved4', {})
        f.moved4 = moved
        if ty not in moved:
            moved[ty] = dict(lo=lo, hi=hi, routine=lo)
            f.regions.append((lo, hi, ('4', ty)))
            f.notes.append(f'its fourth-kind {ty:#x} ({lo:08X}-{hi:08X}): no BN6 type of its body, moved with him')
        del f.calls[t]
        roots |= {t, lo}
    return roots


def spawns4(f, alloc):
    """each spawn of a fourth-kind type he moves: the dispatch's number of its own (alloc.types[4], distinct across the Navis),
    the movs that names it changed, its call to the dispatch's spawner; xrecipe_bn4.spawns_of's decision answered"""
    for e, w in sorted(f.walks.items()):
        for site, t in sorted(w.bls.items()):
            if t != SPAWN4:
                continue
            ty, chain = T.back_value(w, site, 0)
            if ty not in getattr(f, 'moved4', {}) or len(chain) != 1 or chain[0][1] != 'movs':
                continue
            m = f.moved4[ty]
            if 'as' not in m:
                m['as'] = X4.type_number(f, alloc, 4)
                f.types.append((4, m['as'], ty))
            f.imms.append(dict(at=chain[0][0], form='THUMB_MOVS', rd=0, rn=0, was=ty, now=m['as'],
                               why=f'its object\'s type {ty:#x} (the fourth kind): moved, the dispatch\'s {m["as"]:#x}'))
            f.spawn_calls[t] = X4.SPAWNERS4[t][1]
            f.decisions = [d for d in f.decisions if d != ('type', f'{site:08X}: it spawns a 4 type {ty:#x} which it does not move')]


def navi_shared(b4, f, alloc, e4):
    """effect e4's sprite where another Navi copied it (xrecipe_bn4.move_effect shares it, "installed with it"): its row listed
    in his sprites too, the same place and number, which the installer finds written the same and keeps (xvirus.c sprites_set),
    so his effect finds its sprite among his own (a family's it finds among the families installed before)"""
    row = b4.bytes(X4.BN4['effects'] + 4 * e4, 4)
    have = alloc.effect_sprites.get((row[0] // 4, row[1]))
    if have is None or have[1] == f.name or have[1] in {name for _, name, _ in X4.FAMILIES}:
        return
    if not any(s['to_list'] == have[0]['to_list'] and s['to_index'] == have[0]['to_index'] for s in f.attack_sprites):
        f.attack_sprites.append(dict(have[0]))


def orred_effects(b4, b6, f, alloc):
    """his effects of ORRED_EFFECTS: the adds's id, BN6's of the same look or moved, the adds given it; the decision effects_of
    left open answered"""
    for site, (at, why) in ORRED_EFFECTS.items():
        if not any(site in w.bls for w in f.walks.values()):
            continue
        i = T.decode(b4, at)
        if i.form != 'adds8' or i.f[0] != 4:
            continue
        got = effect_of(b4, b6, f, alloc, i.f[1])
        if got is None:
            continue
        e6, how = got
        f.decisions = [d for d in f.decisions if not (d[0] == 'effect' and d[1].startswith(f'an effect spawned at {site:08X} '))]
        if e6 != i.f[1]:
            f.imms.append(dict(at=at, form='THUMB_ADDS', rd=4, rn=0, was=i.f[1], now=e6, why=f'its effect: {i.f[1]:#x} in BN4, '
                               f'{e6:#x} in BN6 ({how}; {why})'))
        f.notes.append(f'its effect {i.f[1]:#x} at {site:08X} (an id added to his side and flags): BN6\'s {e6:#x} ({how})')


def flipped_effects(b4, b6, f, alloc):
    """his effects of FLIPPED_EFFECTS: the id's movs read, BN6's effect of its look (xrecipe_bn4.effect_twin) given it; the
    decision effects_of left open answered"""
    for site, (at, orr, why) in FLIPPED_EFFECTS.items():
        if not any(site in w.bls for w in f.walks.values()):
            continue
        i, o = T.decode(b4, at), T.decode(b4, orr)
        if i.form != 'movs' or i.f[0] != 4 or o.form != 'orrs' or o.f[0] != 4:
            continue
        v = i.f[1]
        e6, how = X4.effect_twin(b4, b6, v), 'the same look'
        if e6 is None:
            e6, how = X4.move_effect(b4, f, alloc, v), 'moved'
            navi_shared(b4, f, alloc, v)
        if e6 is None:
            continue
        f.decisions = [d for d in f.decisions if not (d[0] == 'effect' and d[1].startswith(f'an effect spawned at {site:08X} '))]
        if e6 != v:
            f.imms.append(dict(at=at, form='THUMB_MOVS', rd=4, rn=0, was=v, now=e6, why=f'its effect: {v:#x} in BN4, {e6:#x} in BN6 '
                               f'({how}; {why})'))
        f.notes.append(f'its effect {v:#x} at {site:08X} (an id ORed with a flip): BN6\'s {e6:#x} ({how})')


# the tables of a moved fourth-kind type's kinds its init reads its sprite from (its +4, r4's low byte at its spawn): table ->
# its type, its entries' size, the sprite's list offset's and number's places, the kinds his code spawns (each site read), why;
# the table, before the type's routine, copied with its region (its lo moved down to it)
T4_SPRITE_TABLES = {
    0x080E589C: dict(ty=0x31, entry=4, sprite=(0, 1), kinds=(0, 1, 2),
                     why="the fourth kind's 0x31's kinds (4 bytes each: its sprite's list offset and number, its animation, its "
                         "palette), read by its init (0x080E58E2, by +4); SearchMan's states spawn kind 0 (0x080F13C4), the "
                         "third kind's 0x60 kinds 1 and 2 (0x080D972A, 0x080D97E4: movs, then its side ORed in above the byte)",
                     by={'MetalMan': (5,)}),   # (MetalMan's init's tail spawns kind 5, list 4's 0x39, at 0x080C79B2: his alone)
}


# ... and a fourth-kind type's kinds' table of numbers alone before its routine, copied with its region (its bytes raw)
T4_KIND_TABLES = {
    0x080E5E28: dict(ty=0x35, why="the fourth kind's 0x35's kinds (4 bytes each: its frames, its blink's period, its count and "
                                  "step), read by its init (0x080E5E6E, by +4): MetalMan's cracked panels' marker (0x080D8664)"),
}


def t4_regions(f):
    """a moved fourth-kind type whose kinds' table lies before its routine (T4_SPRITE_TABLES, T4_KIND_TABLES): its region from
    the table on"""
    for v, t in list(T4_SPRITE_TABLES.items()) + list(T4_KIND_TABLES.items()):
        m = getattr(f, 'moved4', {}).get(t['ty'])
        if m is None or m['lo'] <= v:
            continue
        f.regions = [(v, r[1], r[2]) if r[2] == ('4', t['ty']) else r for r in f.regions]
        m['lo'] = v


def t4_sprite_tables(b4, f, alloc):
    """the kinds' sprites of T4_SPRITE_TABLES his moved fourth-kind types load, copied (list 4), each kind's byte the copy's; the
    sprite decision art_of left at the type's load answered"""
    for v, t in T4_SPRITE_TABLES.items():
        m = getattr(f, 'moved4', {}).get(t['ty'])
        if m is None:
            continue
        kinds = t.get('by', {}).get(f.name, t['kinds'])
        for k in kinds:
            at = v + t['entry'] * k
            lst, num = b4.u8(at + t['sprite'][0]), b4.u8(at + t['sprite'][1])
            s = X4.list4_sprite(b4, f, alloc, num) if lst == 0x10 else None
            if s is None:
                f.decide('sprite', f'{at:08X}: its table\'s kind {k} draws {lst // 4}:{num:#x}, which the generator moves none of')
                continue
            f.bytes.append((at + t['sprite'][1], num, s['to_index'], f'its fourth-kind {t["ty"]:#x}\'s kind {k}: list 4 {num:#x} in '
                                                                    f'BN4, {s["to_index"]:#x} copied'))
        loads = {site for e, w in f.walks.items() if m['lo'] <= e < m['hi'] for site, x in w.bls.items() if x == X4.BN4['sprite_load']}
        f.decisions = [d for d in f.decisions if not (d[0] == 'sprite' and any(d[1].startswith(f'{a:08X}:') for a in loads))]
        f.notes.append(f'its fourth-kind {t["ty"]:#x}\'s kinds by its table {v:08X}: {", ".join(map(str, kinds))}')


def list5_sprites(b4, b6, f, alloc):
    """his objects' loads of a list 5 sprite (r1 0x14, r2 its number, each a movs): BN6's of the same bytes, else copied into
    list 5 at a number of its own (the families' list 5 range, an effect's sprite the same entry)"""
    for e, w in sorted(f.walks.items()):
        for site, t in sorted(w.bls.items()):
            if t != X4.BN4['sprite_load']:
                continue
            lst, c1 = T.back_value(w, site, 1)
            num, c2 = T.back_value(w, site, 2)
            if lst != 0x14 or num is None or len(c2) != 1 or c2[0][1] != 'movs':
                continue
            msg = f'{site:08X}: a moved object\'s sprite {lst}:{num}, which the generator moves none of (list 4 alone, by a movs)'
            tw = X4.bn6_sprite_twin(b4, b6, 5, num)
            how = 'BN6\'s of the same bytes'
            if tw is None:
                s = alloc.effect_sprites.get((5, num), (None,))[0]
                if s is None:
                    p, raw = X4.sprite(b4, X4.BN4['sprites'], 5, num)
                    X4.lists_room(alloc)
                    if raw is None or X4.list5_spent(alloc.list5):
                        continue
                    s = dict(list=5, index=num, to_list=5, to_index=alloc.list5, at=alloc.art,
                             room=X4.rounded(len(raw), X4.ROOM_EFFECT), lz=bool(p & 0x80000000))
                    f.attack_sprites.append(s)
                    alloc.effect_sprites[(5, num)] = (s, f.name)
                    alloc.list5 += 1
                    alloc.art += s['room']
                tw, how = s['to_index'], 'copied'
            f.decisions = [d for d in f.decisions if d != ('sprite', msg)]
            if tw != num:
                f.imms.append(dict(at=c2[0][0], form='THUMB_MOVS', rd=2, rn=0, was=num, now=tw,
                                   why=f'its object\'s sprite: list 5 {num:#x} in BN4, {tw:#x} in BN6 ({how})'))
            f.notes.append(f'{site:08X}: its object\'s sprite 5:{num:#x}, BN6\'s 5:{tw:#x} ({how})')


def wide_movs(f, pool):
    """his sounds past a byte named by movs r0,#lo and adds r0,#0xFF (BN4's 0x143 so): where the pool's slot fits a movs, the
    movs its slot and the adds 0; where it is past a byte (SearchMan's 0x105, 0x109, 0x128, 0x12F), the call aimed at the shim
    that makes r0 the slot (f.wide_calls, which wide_sounds makes XvSoundCalls of), its movs and adds left as BN4's"""
    f.wide_calls = []
    for e, w in sorted(f.walks.items()):
        for site, t in sorted(w.bls.items()):
            if t != X4.BN4['sound']:
                continue
            v, chain = T.back_value(w, site, 0)
            if v is not None and v in pool and len(chain) == 1 and chain[0][1] == 'ldr_lit':
                # (a sound past a byte by a pool word, ldr r0,=snd: VideoMan's 0x14F at 0x080D9168): the word the pool's slot
                # where it fits a word's number, or the call through the shim past a byte as below, the word left as BN4's
                f.decisions = [d for d in f.decisions if not (d[0] == 'sound' and d[1].startswith(f'its sound {v:#x} at {site:08X} named otherwise'))]
                f.wide_calls.append(dict(at=site, slot=pool[v], why=f'its sound {v:#x} (ldr r0 of a pool word) at the pool\'s {pool[v]:#x}'))
                continue
            if v is None or v not in pool or len(chain) != 2 or chain[0][1] != 'adds8' or chain[1][1] != 'movs' \
                    or chain[0][2] != 0xFF:
                continue
            f.decisions = [d for d in f.decisions if not (d[0] == 'sound' and d[1].startswith(f'its sound {v:#x} at {site:08X} named otherwise'))]
            if pool[v] > 0xFF:
                f.wide_calls.append(dict(at=site, slot=pool[v], why=f'its sound {v:#x} (movs and adds #0xff) at the pool\'s '
                                                                    f'{pool[v]:#x}, past a byte'))
                continue
            why = f'its sound {v:#x} (movs and adds #0xff) at the pool\'s {pool[v]:#x}'
            f.imms.append(dict(at=chain[1][0], form='THUMB_MOVS', rd=0, rn=0, was=chain[1][2], now=pool[v], why=why))
            f.imms.append(dict(at=chain[0][0], form='THUMB_ADDS', rd=0, rn=0, was=0xFF, now=0, why=why))


# A moved object's wait before a palette fade down it then waits on (BN4's 0x08005AFC, its end tested by 0x08005B7C; BN6's twins
# 0x08006270 and 0x080062F8 the same bodies): the fade's step ends where its level meets its end in BN6 (0x08006366: the level
# clamped at 0, then ble at 0x08006382) and only past it in BN4 (0x08005BDE: blt at 0x08005BF4), so a fade whose level meets its
# end exactly runs a frame longer in BN4. The wait's movs -> (BN4's count, why): one frame more, so what follows the fade (the
# time stop's end) comes at BN4's frame
FADE_WAITS = {
    0x080E8E0C: (0x32, "KendoMan's banner attack (the fourth kind's 0x61, moved): its wait of 0x32 frames after his statues set out "
                       "(0x080E8E0C-0x080E8E1C), then its fade 0x38 (0x080E8E3C) down from the 0x40 its fade 0x3C left (0x080E8D6C) "
                       "by 4 to 0, which meets its end, then the stop's end and its own (0x080E8E56); kendoman_v1 at t797 its "
                       "statues in play a fight frame longer in BN6 before"),
    0x080E9FF2: (0x3C, "ColdMan's IceCube (the fourth kind's 0x71, moved): its wait of 0x3C frames after its three cubes set out "
                       "(0x080E9FF2-0x080EA000), then its fade 0x38 (0x080EA014) down from the 0x40 its fade 0x3C left (0x080E9F04) "
                       "by 4 to 0, which meets its end (tested at 0x080EA020), then the stop's end and its own (0x080EA02E)"),
    0x080E3D86: (0x32, "LaserMan's DarkLase (the fourth kind's 0x1A, moved): its wait of 0x32 frames after his laser set out "
                       "(0x080E3D86-0x080E3D96), then its fade 0x38 (0x080E3DB0) down from the 0x40 its fade 0x3C left (0x080E3CF0) "
                       "by 4 to 0, which meets its end, then the stop's end and its own (0x080E3DD0); no spec reaches DarkLase"),
    0x080E8360: (0x32, "VideoMan's attacks' banner (the fourth kind's 0x57, moved): its wait of 0x32 frames flashing him "
                       "(0x080E8360-0x080E83A4), then its fade 0x38 (0x080E83B8) down from the 0x40 its fade 0x3C left (0x080E82DC) "
                       "by 4 to 0, which meets its end, then the stop's end and its own (0x080E83D2); no spec reaches FastFwd or "
                       "Rewind"),
}


def fade_waits(b4, f):
    """the waits of FADE_WAITS his walked code holds, one frame longer: BN6's fade down a frame shorter where it meets its end"""
    for at, (n, why) in FADE_WAITS.items():
        i = T.decode(b4, at)
        if not any(at in w.insns for w in f.walks.values()) or i.form != 'movs' or i.f[1] != n:
            continue
        f.imms.append(dict(at=at, form='THUMB_MOVS', rd=i.f[0], rn=0, was=n, now=n + 1,
                           why=f'its wait before a fade down that meets its end, a frame longer as BN4\'s fade runs ({why})'))


def lit_sounds(f, pool):
    """his sounds named by a literal word (ldr r0,=0x127: KendoMan's 0x080C270E and his third kind 0x8B's 0x080DEAEC, past a
    movs's byte): the word given the pool's slot (a number row); the decision sounds_of left open answered"""
    for e, w in sorted(f.walks.items()):
        for site, t in sorted(w.bls.items()):
            if t != X4.BN4['sound']:
                continue
            v, chain = T.back_value(w, site, 0)
            if v is None or v not in pool or len(chain) != 1 or chain[0][1] != 'ldr_lit':
                continue
            lit = w.insns[chain[0][0]].lit
            f.decisions = [d for d in f.decisions if not (d[0] == 'sound' and d[1].startswith(f'its sound {v:#x} at {site:08X} named otherwise'))]
            if lit not in [x[0] for x in f.numbers]:
                f.numbers.append((lit, v, pool[v], f'its sound {v:#x} (a literal word) at the pool\'s {pool[v]:#x}'))


def copied_entries(f):
    """the entries of his moved objects' jump tables out of their regions that are routines copied with him (COPIED: his
    companion's dying, BN4_DYING): walked as his own, so the table's word names the copy, not a twin"""
    out = set()
    for x in list(f.outs):
        if x & ~1 in COPIED:
            out.add(x & ~1)
            del f.outs[x]
    return out


# his hiding (BN4_HIDE, its twin BN6_HIDE): BN4's Navi runner hides the invisible before every state (BN4_HIDE_STEP at
# 0x08013F12: its +0 bit 2 cleared after the blink step set it, the marker kept at the collision data's +0x7C), where BN6's
# status step calls its twin (BN6_HIDE_STEP, its marker at +0x50) nowhere (BN6_STATUS_HIDE its place, a flag read): run before
# each of his states by stubs of his home (XNavi.hide_step, src/emu/xnavi_init.c)
# BN4's own hide step is copied with him, its marker (the fourth kind's 0x3E) moved: BN6's twin step spawns BN6's own 0x3E,
# another object of that number (BN6 0x080E5FF8: its update spawns effect 0x5D once, its +0xB the flag, and it draws list 3's
# 0, where BN4's 0x080E64FC draws list 3's 0x2D and spawns none: searchman_v1 at t216)
HIDE4, HIDE_STEP4 = 0x0800C126, 0x0800C0A6


def hide_roots(f):
    """his hide step walked as his own where his code hides"""
    return {HIDE_STEP4} if HIDE4 in f.calls and HIDE_STEP4 not in f.walks else set()


def hide_steps(f):
    """a Navi whose code hides (a call of BN4_HIDE): his copy of BN4's hide step before each of his states (f.hide_step)"""
    if HIDE4 in f.calls:
        f.hide_step = HIDE_STEP4
        f.notes.append(f'it hides (BN4_HIDE, {len(f.calls[HIDE4])} calls): its copy of BN4\'s hide step ({HIDE_STEP4:08X}) before each '
                       'of its states, as BN4\'s Navi runner runs it (at 0x08013F12)')


# BN4's Navi runner runs a state with r4 as BN4's object runner left it (ldrb r4,[r5,#0] at 0x08003166: the object's +0, kept by
# every routine before the state), where BN6's state caller (0x0801B9E6) runs it with r4 the object's AI data. A state that
# spawns with r4 unset gives the spawned object +4 as a word (BN4's spawn, 0x08003210), and where that object reads +4 to +7
# before its own code writes them its state differs. By the Navi's BN4 type: his states run through stubs of his home that
# load r4 so (XNavi.runner_r4, src/emu/xnavi_init.c), its reason each
RUNNER_R4 = {
    0x47: "JunkMan's MegaMan state 110 (0x080F41B4) spawns the third kind's 0x97 (0x080E0170: push {r0,r1,r2,r5}, movs r0,#0x97, "
          "the spawn) with r4 his state's; 0x97's state 0x080E00E8 reads its +7 (0x080E0130) where only that state writes it "
          "(0x080E010A): BN4's 0, BN6's the AI data's address's top byte 0x02 (junkman_v1 at t347)",
}


def runner_r4(f):
    """his states run with BN4's runner's r4 (RUNNER_R4, by his BN4 type): f.runner_r4"""
    f.runner_r4 = f.ty in RUNNER_R4
    if f.runner_r4:
        f.notes.append('its states run with r4 its +0 byte, as BN4\'s Navi runner leaves the object runner\'s (RUNNER_R4): ' +
                       RUNNER_R4[f.ty])


def fight_gates(f):
    """his objects' gates on the battle's flags aimed at XV_FIGHT_FLAGS (FIGHT_GATED, by his BN4 type), and on its time-stop
    bit at XV_FIGHT_STOP (STOP_GATED): a fight frame later in BN6, with his first own state"""
    if f.ty in STOP_GATED and STOP4 in f.calls:
        f.aim[STOP4] = ('XV_FIGHT_STOP', 'the battle\'s time-stop test, set through the fight\'s first frame too: his objects no '
                                         'state runs begin with his first own state, a frame into BN6\'s fight (STOP_GATED)')
    if f.ty in FIGHT_GATED and FIGHT_FLAGS4 in f.calls:
        f.aim[FIGHT_FLAGS4] = ('XV_FIGHT_FLAGS', 'the battle\'s flags, bit 0 from the fight\'s second frame: his objects no state '
                                                 'runs begin with his first own state, a frame into BN6\'s fight (FIGHT_GATED)')


def effects_of(b4, b6, f, alloc, navis):
    """the effects his code spawns, as xrecipe_bn4.effects_of gives a family's, and what a Navi's ask past it: an effect of a
    sprite he copies for his objects draws his copy, not a second (AquaMan's 0x23, his third kind 0x23's 4:0x0F); one spawned
    with his side in r4 (facing_effects) or ORed with a flip (flipped_effects); one handed an engine routine (pattern_effects); one whose sprite another Navi copied listed by him too (navi_effect_sprites)"""
    for sp in f.attack_sprites:
        alloc.effect_sprites.setdefault((sp['list'], sp['index']), (sp, f.name))
    X4.effects_of(b4, b6, f, alloc)
    facing_effects(b4, b6, f, alloc)
    flipped_effects(b4, b6, f, alloc)
    orred_effects(b4, b6, f, alloc)
    table_effects(b4, b6, f, alloc)
    pattern_effects(b4, b6, f, alloc)
    helper_effects(b4, b6, f, alloc)
    navi_effect_sprites(b4, f, alloc, navis)
    f.effects = list(dict.fromkeys(f.effects))


def navi_sprite_add(f, alloc, sp):
    """a sprite of another list a Navi's objects load copied into list 4 (tools/xnavirecipe_bn4.py list_moves), kept for the Navis
    after him: BN4's (list, number) -> (the copy, his name)"""
    if not hasattr(alloc, 'navi_sprites'):
        alloc.navi_sprites = {}
    alloc.navi_sprites.setdefault((sp['list'], sp['index']), (sp, f.name))


def navi_sprite(f, alloc, lst, num):
    """another Navi's copy of BN4's (lst, num) (navi_sprite_add), listed by him too at its place and number, its bytes checked
    the same there where that Navi installed first (xvirus.c sprites_set; AquaMan's third kind 0x24's 3:0x02, FireMan's copy):
    the copy's row, else None"""
    have = getattr(alloc, 'navi_sprites', {}).get((lst, num))
    if have is None or have[1] == f.name:
        return None
    sp = dict(have[0])
    f.attack_sprites.append(sp)
    f.notes.append(f'its sprite {lst}:{num:#x} is {have[1]}\'s copy (list {sp["to_list"]} {sp["to_index"]:#x}): listed by him too, at its place')
    return sp


# The engine's routines that spawn an effect his code names in another register than the effect spawner's r4: routine -> its
# register, why (each pair's body the same in both games, tools/bn4_twins.py)
EFFECT_CALLS = {
    0x0801457E: (2, "a pattern of effects on the panels around (r0, r1), r3 the pattern (its table 0x080125B0), r4 the side: each "
                    "a call of the effect spawner (0x080E18EE at 0x080145D2) with r4 its r2; BN6's twin 0x0801BD3C the same body "
                    "(map:bytes, SAME)"),
}


# A helper of his own block that spawns an effect with r4 its r2 + 0x100 (Duo's 0x080C07E0: r0 and r1 offsets from his panel,
# then the effect spawner 0x080E18EE): its callers' r2 the ids, a movs each or a table's halfword; the helper -> its spawn's
# site, the register, the tables its callers read (table -> (entries, entry size, the call that reads it)), the compares of
# the id after a call, why
EFFECT_HELPERS = {
    0x080C07E0: dict(spawn=0x080C07FE, reg=2, tables={0x080C0D30: (5, 6, 0x080C0C8A)}, compares=(0x080C0C8E,),
                     why="Duo's helper spawning an effect at an offset from his panel (r2 its id, r4 its id + 0x100): his states' "
                         "calls with movs r2 (0x53, 0x54, 0x55) and his state 14's from its table of five (id, x, y halfwords), "
                         "the id compared with 0x50 after (cmp r4)"),
}


def helper_effects(b4, b6, f, alloc):
    """the effects EFFECT_HELPERS's helpers spawn: each id its callers hand them BN6's (a movs's, a table's byte, a compare's),
    the helper's spawn's decision answered"""
    for h, d in EFFECT_HELPERS.items():
        if h not in f.walks:
            continue
        done, calls = True, {c for _, _, c in d['tables'].values()}
        for e, w in sorted(f.walks.items()):
            for site, t in sorted(w.bls.items()):
                if t != h or site in calls:
                    continue
                v, chain = T.back_value(w, site, d['reg'])
                got = effect_of(b4, b6, f, alloc, v) if v is not None and len(chain) == 1 and chain[0][1] == 'movs' else None
                if got is None:
                    done = False
                    f.decide('effect', f'{site:08X}: an effect handed {h:08X} in r{d["reg"]} made otherwise ({chain})')
                    continue
                if got[0] != v:
                    f.imms.append(dict(at=chain[0][0], form='THUMB_MOVS', rd=d['reg'], rn=0, was=v, now=got[0],
                                       why=f'its effect (r{d["reg"]} of {h:08X}): {v:#x} in BN4, {got[0]:#x} in BN6 ({got[1]})'))
        ids = {}
        for table, (n, size, _) in d['tables'].items():
            for k in range(n):
                e4 = b4.u16(table + size * k)
                got = effect_of(b4, b6, f, alloc, e4)
                if got is None:
                    done = False
                    f.decide('effect', f'{table + size * k:08X}: its table\'s effect {e4:#x} has no id of BN6\'s')
                    continue
                ids[e4] = got[0]
                if got[0] != e4 and all(b[0] != table + size * k for b in f.bytes):
                    f.bytes.append((table + size * k, e4, got[0], f'its effect of {h:08X}\'s table, entry {k}: {e4:#x} in BN4, '
                                                                  f'{got[0]:#x} in BN6 ({got[1]})'))
        for c in d['compares']:
            i = T.decode(b4, c)
            v = i.f[1]
            if v not in ids:
                done = False
                f.decide('effect', f'{c:08X}: an effect id compared ({v:#x}) not among its table\'s')
                continue
            if ids[v] != v:
                f.imms.append(dict(at=c, form='THUMB_CMP', rd=i.f[0], rn=0, was=v, now=ids[v],
                                   why=f'its effect compared: {v:#x} in BN4, {ids[v]:#x} in BN6'))
        if done:
            f.decisions = [x for x in f.decisions if not (x[0] == 'effect' and x[1].startswith(f'an effect spawned at {d["spawn"]:08X} '))]
            f.notes.append(f'{d["spawn"]:08X}: its effect by its callers\' r{d["reg"]} ({d["why"]})')


def effect_of(b4, b6, f, alloc, e4):
    """BN4's effect e4 as BN6's: BN6's of the same look, else moved (xrecipe_bn4.effects_of's way): (BN6's id, how), None"""
    if e4 >= X4.BN4['neffects']:
        return None
    e6 = X4.effect_twin(b4, b6, e4)
    if e6 is not None:
        return e6, 'the same look'
    e6 = X4.move_effect(b4, f, alloc, e4)
    return (e6, 'moved') if e6 is not None and e6 <= 0xFF else None


def pattern_effects(b4, b6, f, alloc):
    """the effects his code hands an engine routine of EFFECT_CALLS (AquaMan's third kind 0x23's movs r2,#0x25 at
    0x080D13C8 to 0x0801457E): each BN6's id, the movs given it"""
    for e, w in sorted(f.walks.items()):
        for site, t in sorted(w.bls.items()):
            if t not in EFFECT_CALLS or site in EFFECT_TABLES:
                continue
            reg, why = EFFECT_CALLS[t]
            v, chain = T.back_value(w, site, reg)
            got = effect_of(b4, b6, f, alloc, v) if v is not None and len(chain) == 1 and chain[0][1] == 'movs' else None
            if got is None:
                f.decide('effect', f'{site:08X}: an effect handed {t:08X} in r{reg} made otherwise ({chain})')
                continue
            if got[0] != v:
                f.imms.append(dict(at=chain[0][0], form='THUMB_MOVS', rd=reg, rn=0, was=v, now=got[0],
                                   why=f'its effect (r{reg} of {t:08X}): {v:#x} in BN4, {got[0]:#x} in BN6 ({got[1]})'))
            f.notes.append(f'{site:08X}: its effect {v:#x} handed {t:08X} ({why}): BN6\'s {got[0]:#x} ({got[1]})')


def navi_effect_sprites(b4, f, alloc, navis):
    """an effect's sprite another Navi copied (xrecipe_bn4.move_effect's 'listed by'): the installer finds one a family
    installed before him (xvirus.c sprite_of), not a Navi, so its row is his too at the same place, its bytes checked the
    same there where that Navi installed first (xvirus.c sprites_set; AquaMan's effect 0x0, WindMan's 5:0x0)"""
    for e4, _ in f.effects:
        row = b4.bytes(X4.BN4['effects'] + 4 * e4, 4)
        key = (row[0] // 4, row[1])
        have = alloc.effect_sprites.get(key)
        if have is None or have[1] == f.name or have[1] not in navis or any((s['list'], s['index']) == key for s in f.attack_sprites):
            continue
        f.attack_sprites.append(dict(have[0]))
        f.notes.append(f'its effect {e4:#x}\'s sprite {key[0]}:{key[1]:#x} is {have[1]}\'s copy ({have[0]["to_list"]}:'
                       f'{have[0]["to_index"]:#x}): listed by him too, at its place')


def table_effects(b4, b6, f, alloc):
    """his effects whose ids a table by his version holds (EFFECT_TABLES): each entry BN6's of the same look or moved, the
    table's copied bytes given BN6's ids; effects_of's decision for the site answered"""
    for site, (table, n, why) in sorted(EFFECT_TABLES.items()):
        w = next((w for w in f.walks.values() if site in w.bls), None)
        if w is None:
            continue
        if not any(m['lo'] <= table < m['hi'] for m in getattr(f, 'moved3', {}).values()) and not f.lo <= table < f.hi:
            f.decide('effect', f'{site:08X}: its effects\' table {table:08X} is in no block it moves')
            continue
        done = True
        for v in (n if isinstance(n, tuple) else range(n)):
            e4 = b4.u8(table + v)
            got = effect_of(b4, b6, f, alloc, e4)
            if got is None:
                done = False
                continue
            e6, how = got
            if e6 != e4 and all(b[0] != table + v for b in f.bytes):
                f.bytes.append((table + v, e4, e6, f'its effect by version {v}: {e4:#x} in BN4, {e6:#x} in BN6 ({how})'))
        if done:
            f.decisions = [d for d in f.decisions if not (d[0] == 'effect' and (d[1].startswith(f'an effect spawned at {site:08X} ') or
                                                                               d[1].startswith(f'{site:08X}: an effect handed ')))]
            f.notes.append(f'{site:08X}: its effect by its version from {table:08X} ({why})')


def facing_effects(b4, b6, f, alloc):
    """his effects spawned with his side in r4's second byte (lsls r4,r0,#8 of 0x0800ACA6's, then adds r4,#id: AquaMan's
    0x080F459E): the id the adds's, BN6's of the same look or moved as xrecipe_bn4.effects_of gives a movs's, the adds given
    BN6's id; effects_of's decision for it answered"""
    for e, w in sorted(f.walks.items()):
        for site, t in sorted(w.bls.items()):
            if t != X4.BN4['effect']:
                continue
            v, chain = T.back_value(w, site, 4)
            if v is not None or len(chain) != 2 or chain[0][1] != 'adds8' or chain[1][1] != 'lsls':
                continue
            sh = w.insns[chain[1][0]]
            e4 = chain[0][2]
            if tuple(sh.f[::2]) != (4, 8):
                continue
            got = effect_of(b4, b6, f, alloc, e4)
            if got is None:
                continue
            e6, how = got
            f.decisions = [d for d in f.decisions if d != ('effect', f'an effect spawned at {site:08X} by an id made otherwise ({chain})')]
            if e6 != e4:
                f.imms.append(dict(at=chain[0][0], form='THUMB_ADDS', rd=4, rn=0, was=e4, now=e6,
                                   why=f'its effect (its side in r4\'s second byte): {e4:#x} in BN4, {e6:#x} in BN6 ({how})'))
            f.notes.append(f'{site:08X}: its effect {e4:#x} spawned with its side: BN6\'s {e6:#x} ({how})')
def list_tables(b4, f, alloc, kinds):
    """a table of bn4_twins.TABLES whose kind's sprite is of a list the families' room does not grow (LIST_MOVES: list 3):
    copied into list 4 at a number of its own, the entry's list offset and number BN6's (bytes); kinds: the table -> its
    kinds (the Navi's spawns')"""
    for v, ks in kinds.items():
        t = bn4_twins.TABLES[v]
        for k in ks:
            at = v + t['entry'] * k
            lst, num = b4.u8(at + t['sprite'][0]), b4.u8(at + t['sprite'][1])
            if lst == 8 and f.s1.get('list') == 2 and num == f.s1.get('index'):
                # (his own battle sprite, list 2 at his init's number: Duo's third kind 0x02's kinds 0x29 and 0x33, his hands;
                # BN6's list 2 at his seat's, XNAVI_SPRITE_BN4, the list's offset the same)
                if all(b[0] != at + t['sprite'][1] for b in f.bytes):
                    f.bytes.append((at + t['sprite'][1], num, f.sprite['to_index'], f'its table\'s kind {k}: his own battle sprite, '
                                                                                   f'list 2 {num:#x} in BN4, {f.sprite["to_index"]:#x} in BN6'))
                f.decisions = [d for d in f.decisions if not (d[0] == 'sprite' and d[1].startswith(f'{at:08X}:'))]
                continue
            if lst & 3 or lst // 4 not in LIST_MOVES:
                continue
            to = LIST_MOVES[lst // 4]
            p, raw = X4.sprite(b4, X4.BN4['sprites'], lst // 4, num)
            if raw is None:
                continue
            sp = next((x for x in f.attack_sprites if (x['list'], x['index']) == (lst // 4, num)), None)
            if sp is None:
                X4.lists_room(alloc)
                sp = dict(list=lst // 4, index=num, to_list=to, to_index=alloc.list4, at=alloc.art,
                          room=X4.rounded(len(raw), X4.ROOM_ATTACK), lz=bool(p & 0x80000000))
                f.attack_sprites.append(sp)
                alloc.list4 += 1
                alloc.art += sp['room']
            f.bytes.append((at + t['sprite'][0], lst, 4 * to, f'its table\'s kind {k}: its sprite\'s list {lst // 4} in BN4, copied into {to}'))
            f.bytes.append((at + t['sprite'][1], num, sp['to_index'], f'its table\'s kind {k}: list {lst // 4} {num:#x} in BN4, list {to} '
                                                                     f'{sp["to_index"]:#x} copied'))
            f.decisions = [d for d in f.decisions if not (d[0] == 'sprite' and d[1].startswith(f'{at:08X}:'))]


# A sprite of a list the families' room does not grow (3), loaded by its moved objects, copied into list 4 (which it does), as
# tools/xnavirecipe_bn4.py's LIST_MOVES
LIST_MOVES = {3: 4}


# ---- a moved object that is an actor (ColdMan's ice cube: docs/multirom/bn4-navis.md, ColdMan built) ----
# Its update hands its state table to the actors' runner in r0 (BN4_ACTOR_RUN, its twin BN6_ACTOR_RUN), which numbers the
# engine's states 0-5 and an object's own from 6 in BN4, 0-7 and from 8 in BN6 (bn4_twins.GENERIC4): the table rebuilt in BN6's
# layout at the top of the Navi's home (XN_HOME_ACTOR, below which his veneers and shims stay), the pool word that names
# BN4's aimed there (a number row), and the object's own code's CurAction from 6 shifted. One actor a Navi
ACTOR_RUN4 = 0x08013F3E
# ... and BN4's obstacles' runner (0x0801427A: an actor with HP, its final damage taken each frame; MetalMan's MetalGear), whose
# table is laid out as the actors' runner's and whose twin (BN6's 0x0801B878, its gear's) is called as it is, no shim: runner ->
# the shim of the project's its calls are aimed at (xnavi_init.c ACTOR_RUN and OBSTACLE_RUN: BN6's runner, the ended actor's HP kept)
ACTOR_RUNS4 = {ACTOR_RUN4: 'XN_BN4_ACTOR_RUN', 0x0801427A: 'XN_BN4_OBSTACLE_RUN'}
HOME_ACTOR = 0x800 - 0x40   # (xnavi_recipe.h XN_HOME_ACTOR: XV_HOME_SIZE less 16 entries)
GENERIC6 = X4.GENERIC6
# a moved third-kind type's kinds' table just below its routine, read by its init by the object's +4: table -> its type,
# why; copied with its region (its lo moved down to it), its bytes raw
T3_KIND_TABLES = {
    0x080CE088: dict(ty=0x08, why="VideoMan's third kind 0x08's kinds by its +4 (7 of 4 bytes: its collision set-up's r1, r2 "
                                  "and r3, its palette), read by its init (0x080CE0F8, kept at its +0x60)"),
    0x080D89C0: dict(ty=0x59, why="ColdMan's ice cube's kinds by its +4, his version (4 of 6 bytes: its animation, a byte no code "
                                  "reads, its HP / 2 (0 HP 1), the effect's kind its break spawns, its break's sound, a u16), "
                                  "read by its init (0x080D8A38) and its break (0x080D8B5A, 0x080D8B88)"),
    0x080D8580: dict(ty=0x56, why="MetalMan's falling fist's kinds by its +4 (7 of 6 bytes: its sprite's number in list 3, "
                                  "its animation, its collision region's two bytes, its screen shake, its panel: 0 left, 1 cracked, "
                                  "else broken), read by its init (0x080D85D8); its sprites T3_LIST_TABLES'"),
}
# a moved third-kind type's kinds' table holding its sprite's number of a list the families' room does not grow (LIST_MOVES), the
# list a movs of its init's load: each kind he spawns copied into list 4 (its byte the copy's), the movs list 4's. table -> its
# type, the entry's size, the kinds he spawns, the number's byte, the list's movs and the load, why
T3_LIST_TABLES = {
    0x080D8580: dict(ty=0x56, entry=6, kinds=(2, 3, 4, 5), number=0, movs=0x080D85DE, load=0x080D85E4,
                     why="his fist's kinds: his third-kind 0x8F spawns kind 2 + his version (0x080DF490), list 3's 0x49 each; "
                         "kinds 0, 1 and 6 (list 3's 0x31) are other objects' (0x080E5D3E, 0x080EAE56, 0x080EE656), not his"),
}


def t3_list_tables(b4, f, alloc):
    """T3_LIST_TABLES of his moved types: each kind's sprite copied into list 4 (or another Navi's copy), its byte the copy's,
    its load's list movs list 4's; the sprite decision at the load answered"""
    for v, t in T3_LIST_TABLES.items():
        if t['ty'] not in f.moved3:
            continue
        w = next((w for w in f.walks.values() if t['movs'] in w.insns), None)
        i = w.insns[t['movs']] if w else None
        if i is None or i.form != 'movs' or i.f[0] != 1 or i.f[1] & 3 or i.f[1] // 4 not in LIST_MOVES:
            f.decide('sprite', f'{t["movs"]:08X}: its table\'s list is no movs of r1 of a list LIST_MOVES moves')
            continue
        lst = i.f[1] // 4
        to = LIST_MOVES[lst]
        for k in t['kinds']:
            at = v + t['entry'] * k + t['number']
            num = b4.u8(at)
            sp = next((x for x in f.attack_sprites if (x['list'], x['index']) == (lst, num)), None) or navi_sprite(f, alloc, lst, num)
            if sp is None:
                p, raw = X4.sprite(b4, X4.BN4['sprites'], lst, num)
                if raw is None:
                    f.decide('sprite', f'{at:08X}: its table\'s kind {k} draws {lst}:{num:#x}, not one the generator reads')
                    continue
                X4.lists_room(alloc)
                sp = dict(list=lst, index=num, to_list=to, to_index=alloc.list4, at=alloc.art,
                          room=X4.rounded(len(raw), X4.ROOM_ATTACK), lz=bool(p & 0x80000000))
                f.attack_sprites.append(sp)
                alloc.list4 += 1
                alloc.art += sp['room']
                navi_sprite_add(f, alloc, sp)
            f.bytes.append((at, num, sp['to_index'], f'its third-kind {t["ty"]:#x}\'s kind {k}: list {lst} {num:#x} in BN4, list {to} '
                                                     f'{sp["to_index"]:#x} copied'))
        f.imms.append(dict(at=t['movs'], form='THUMB_MOVS', rd=1, rn=0, was=4 * lst, now=4 * to,
                           why=f'its object\'s sprite\'s list: {lst} in BN4, copied into {to} (T3_LIST_TABLES)'))
        f.decisions = [d for d in f.decisions if not (d[0] == 'sprite' and d[1].startswith(f'{t["load"]:08X}:'))]
        f.notes.append(f'its third-kind {t["ty"]:#x}\'s kinds by its table {v:08X}: {", ".join(map(str, t["kinds"]))} ({t["why"]})')


def t3_kind_regions(f):
    """a moved third-kind type whose kinds' table lies below its routine (T3_KIND_TABLES): its region from the table on"""
    for v, t in T3_KIND_TABLES.items():
        m = f.moved3.get(t['ty'])
        if m is None or m['lo'] <= v:
            continue
        f.regions = [(v, r[1], r[2]) if r[2] == t['ty'] and r[0] == m['lo'] else r for r in f.regions]
        m['lo'] = v
        f.notes.append(f'{v:08X}: {t["why"]}: copied with its type\'s region')


def actors(b4, f, pairs):
    """his moved object that the actors' runner runs (ACTOR_RUN4): its state table in BN6's layout (f.actor_states: the
    engine's generic 0-7 BN6's, a slot it fills with an engine routine of BN4's that routine's twin, its own from 8) at his
    home's HOME_ACTOR, the pool word that names BN4's table aimed there, its own code's CurAction from 6 shifted"""
    f.actor_states = []
    for e, w in sorted(f.walks.items()):
        for site, run in sorted((s, t) for s, t in w.bls.items() if t in ACTOR_RUNS4):
            reg = X4.own_region(f, e)
            tab, chain = T.back_value(w, site, 0)
            if f.actor_states or reg is None or reg[2] is None or tab is None or len(chain) != 1 or chain[0][1] != 'ldr_lit' \
                    or tab not in f.tables:
                f.decide('actor', f'{site:08X}: the actors\' runner called with a table this tool does not rebuild '
                                  f'({"a second actor" if f.actor_states else "no table of its region read from its pool"})')
                continue
            ents = f.tables[tab]
            states = [('BN6', GENERIC6[k] | 1) for k in range(8)]
            for k, x in enumerate(ents):
                if X4.own_region(f, x & ~1):
                    ref = ('OWN', x | 1)
                else:
                    tw = pairs.twin(x & ~1)[0]
                    if tw is None or (k < 6 and x & ~1 == bn4_twins.GENERIC4[k] and tw != GENERIC6[k]):
                        f.decide('actor', f'{x:08X}: its state {k} is no routine of its own and has no twin that serves')
                        continue
                    ref = ('BN6', tw | 1)
                if k < 6:
                    states[k] = ref
                else:
                    states.append(ref)
            if len(states) > 16 or any(r[0] != 'OWN' for r in states[8:]):
                f.decide('actor', f'{tab:08X}: its state table has {len(states)} states in BN6\'s layout, or one past the generic not its own')
            f.actor_states = states
            lit = w.insns[chain[0][0]].lit
            f.numbers.append((lit, tab, f.home + HOME_ACTOR, 'its actor\'s state table: in BN6\'s layout, at its home\'s XN_HOME_ACTOR'))
            if run != ACTOR_RUN4:
                f.aim[run] = (ACTOR_RUNS4[run], 'BN4_OBSTACLE_RUN: BN6\'s obstacles\' runner (BN6_OBSTACLE_RUN) through a shim that ends '
                                                'an obstacle an alliance hit strikes as BN4\'s does, its HP kept (BN6\'s zeroes it: '
                                                'metalman_v1 at t43, his MetalGear)')
                f.notes.append(f'its third-kind {reg[2]:#x} is an obstacle ({site:08X}: the obstacles\' runner with its table {tab:08X}, '
                               f'{len(ents)} states): its table in BN6\'s layout, {len(states)} states, its own from 8, at its home\'s top')
            else:
                f.aim[ACTOR_RUN4] = ('XN_BN4_ACTOR_RUN', 'BN4_ACTOR_RUN: BN6\'s actors\' runner through the shared shim that ends an actor an '
                                                         'alliance hit strikes as BN4\'s does, its HP kept (BN6\'s zeroes it, which the ice '
                                                         'cube\'s break reads: coldman_v1 at t183)')
                f.notes.append(f'its third-kind {reg[2]:#x} is an actor ({site:08X}: the actors\' runner with its table {tab:08X}, '
                               f'{len(ents)} states): its table in BN6\'s layout, {len(states)} states, its own from 8, at its home\'s top')
            for e2, w2 in sorted(f.walks.items()):
                if X4.own_region(f, e2) == reg:
                    addrs = sorted(w2.insns)
                    for k, a in enumerate(addrs):
                        X4.curaction(f, w2, addrs, k, w2.insns[a])


# ---- the attack-name banner (BN4's five remaining Navis', ColdMan's first: docs/multirom/bn4-navis.md, ColdMan built) ----
# BN4 shows a Navi's attack's name as a chip's (its time stopped, the name on his side's banner) through its chip-name banner:
# 0x08016454 side 0's, 0x080164B4 side 1's (r0 the chip id, r1 and r2 a power or 0; r3 0), 0x08016440 and 0x080164A4 its
# side's banner still up (r0 1). BN6's one routine shows it by its banners' dispatch (0x0801E792: r0 0x4C side 0's, 0x50 side
# 1's, r3 the id; BN6's support chips' step 4, 0x0800BA0A and 0x0800BA14) and tells whether it is up (0x0801E754): three shims
# of the project's (xnavi_install.c banner_set) at the last bytes of BN4's Navis' code room, each BN4 call aimed at one
BANNER_AT = 0x08800000 + 0x750000 - 0x80   # (xnavi_recipe.h XN_BN4_SHIMS, XN_BN4_BANNER: XN_BN4_ART less 0x80)
# ... and the obstacles' runner's shim below them (XN_BN4_OBSTACLE_RUN, 0x50 bytes): the Navis' code room ends there
CODE_END = BANNER_AT - 0x50
# ... and BN4's Duo's pre-step's below that (XN_BN4_PRESTEP_BOSS, 0xC0 bytes)
CODE_END -= 0xC0
BANNER = {
    0x08016454: ('XN_BN4_BANNER_SHOW0', 'BN4\'s chip-name banner of side 0 (r0 the id): the banner shim, BN6\'s dispatch 0x0801E792 '
                                        'with r0 0x4C and r3 the id'),
    0x080164B4: ('XN_BN4_BANNER_SHOW1', 'BN4\'s chip-name banner of side 1 (r0 the id, r3 0): the banner shim, BN6\'s dispatch '
                                        '0x0801E792 with r0 0x50 and r3 the id'),
    0x08016440: ('XN_BN4_BANNER_UP', 'BN4\'s test of side 0\'s banner, still up: BN6\'s 0x0801E754 (its banner flag 0x8000)'),
    0x080164A4: ('XN_BN4_BANNER_UP', 'BN4\'s test of side 1\'s banner, still up: BN6\'s 0x0801E754 (its banner flag 0x8000)'),
}
# the attacks' names the banner shows: BN4's chip id (its names' archive's entry, past its chips) -> the id BN6's tables
# name it at (src/core/xchips_registry.h xreg4_names: a name alone, never a chip a run hands out)
BANNER_NAMES = {0x17E: 736, 0x17C: 737, 0x170: 747,   # IceCube (ColdMan's), MetalMan's (claims: bn4-metalman), DarkLase (LaserMan's)
                0x17B: 746,   # KendoMan's (BN4's chip 379)
                0x179: 744, 0x17A: 745}   # FastFwd, Rewind (VideoMan's)
# a table of the names the banner shows by the object's +4 (a u16 each, read by ldrh into r0 before the show calls): table ->
# its entries, its show calls' sites, why; each entry given BN6's id, its two bytes
BANNER_TABLES = {
    0x080E8354: (2, (0x080E831C, 0x080E8324), "VideoMan's fourth kind 0x57's names by its +4 (0x080E8302-0x080E8308): his "
                                              "CurAction less 10 at its spawn (0x080C30C2), FastFwd's 0 and Rewind's 1"),
}


def banner(f):
    """his calls of BN4's chip-name banner aimed at the shims (BANNER), and the id each show call names (r0 from a pool word)
    given BN6's (BANNER_NAMES, a number row), or from a table of them (BANNER_TABLES, its bytes)"""
    tabled = set()
    for v, (n, sites, why) in BANNER_TABLES.items():
        if not any(s in w.bls for w in f.walks.values() for s in sites):
            continue
        tabled |= set(sites)
        for k in range(n):
            b4 = f.b4.u16(v + 2 * k)
            if b4 not in BANNER_NAMES:
                f.decide('banner', f'{v + 2 * k:08X}: the banner\'s table names {b4:#x}: no name of BANNER_NAMES')
                continue
            b6 = BANNER_NAMES[b4]
            for j in range(2):
                if (b4 >> 8 * j & 0xFF) != (b6 >> 8 * j & 0xFF):
                    f.bytes.append((v + 2 * k + j, b4 >> 8 * j & 0xFF, b6 >> 8 * j & 0xFF, f'its attack\'s name by its +4 {k}, BN4\'s '
                                    f'chip {b4} at BN6\'s id {b6} (xreg4_names: a name alone), its {("low", "high")[j]} byte'))
        f.notes.append(f'{v:08X}: its attacks\' names on the banner by its +4 ({why}), each BN6\'s id')
    for e, w in sorted(f.walks.items()):
        for site, t in sorted(w.bls.items()):
            if t not in BANNER:
                continue
            f.aim[t] = BANNER[t]
            if t not in (0x08016454, 0x080164B4) or site in tabled:
                continue
            # (r0 kept across the side's test by a push and a pop, ColdMan's 0x080E9F40-0x080E9F4A, LaserMan's 0x080E3D16-0x080E3D32:
            # the pool word loaded into r0 just before, its value a name of BANNER_NAMES; KendoMan's side 1 call 0x1C past it,
            # 0x080E8D92-0x080E8DAE)
            near = sorted((a, i.lit) for a, i in w.insns.items() if site - 0x20 <= a < site and i.form == 'ldr_lit' and i.f[0] == 0)
            lit = near[-1][1] if near else None
            v = w.lits.get(lit) if lit is not None else None
            if v not in BANNER_NAMES:
                f.decide('banner', f'{site:08X}: the banner shows {v} (r0 from the pool word {lit}): no name of BANNER_NAMES')
                continue
            if lit not in [x[0] for x in f.numbers]:
                f.numbers.append((lit, v, BANNER_NAMES[v], f'its attack\'s name, BN4\'s chip {v}, at BN6\'s id {BANNER_NAMES[v]} '
                                                           '(xreg4_names: a name alone)'))


# The engine's panel routines that take a panel type in a register, and which: BN4's set type (BN4_SET_PANEL_TYPE, r2; BN6's
# object_setPanelType 0x0800CC0A) and its count (BN4_PANEL_COUNT, r0; BN6_PANEL_COUNT)
PANEL_ARGS = {0x08009DC4: 2, 0x08009F40: 0}
# ... BN4's panel types BN6 numbers otherwise (tools/xdiff_bn4.py PANEL_TYPES4's): its holy 9 BN6's 5, its Hole 0xB the engine's
# 16 (src/emu/xpanels.h XPANEL_HOLE, installed with BN4's ROM, xfields.c); 1-4, 6 and 7 BN6's own numbers (bn4.h, Its panel types)
PANEL_ARG_TYPES = {1: 1, 2: 2, 3: 3, 4: 4, 6: 6, 7: 7, 9: 5, 0xB: 16}


def panel_args(f):
    """a panel type its code hands PANEL_ARGS' routines by a movs: given BN6's number (PANEL_ARG_TYPES); a type made otherwise
    or one BN6 has none of a decision (LaserMan's Holes: his laser leaves them, 0x080D5572, his update counts them, 0x080BFC32)"""
    for _, w in sorted(f.walks.items()):
        for site, t in sorted(w.bls.items()):
            if t not in PANEL_ARGS:
                continue
            reg = PANEL_ARGS[t]
            v, chain = T.back_value(w, site, reg)
            if v is None or len(chain) != 1 or chain[0][1] != 'movs':
                if t == 0x08009F40 or v is not None:
                    f.decide('panel', f'{site:08X}: its panel type for {t:08X} (r{reg}) made otherwise ({chain})')
                continue
            if v not in PANEL_ARG_TYPES:
                f.decide('panel', f'{site:08X}: its panel type {v:#x} for {t:08X}, which BN6 has none of')
                continue
            if PANEL_ARG_TYPES[v] != v and not any(i['at'] == chain[0][0] for i in f.imms):
                f.imms.append(dict(at=chain[0][0], form='THUMB_MOVS', rd=reg, rn=0, was=v, now=PANEL_ARG_TYPES[v],
                                   why=f'BN4\'s panel type {v:#x} for {t:08X}: BN6\'s {PANEL_ARG_TYPES[v]:#x} (PANEL_ARG_TYPES)'))


# a store of the families' element rule (BN4's +0x17, BN6's +0x0E: xrecipe_bn4.field_imms) into a fourth-kind object he moves,
# whose +0x17 is no element but its own byte: the store kept at BN4's place, the reason each
KEPT_17 = {
    0x080EA04C: "ColdMan's IceCube (the fourth kind's 0x71) given its spawner's r3 at +0x17 (0x080EA03C), which none of its code "
                "reads; BN6's +0x0E of a fourth-kind object is its own too: kept at +0x17 as BN4 has it (coldman_v1 at t128)",
}


def kept_17(f):
    """the element rule's stores KEPT_17 names left as BN4's"""
    for a, why in KEPT_17.items():
        if any(i['at'] == a for i in f.imms):
            f.imms = [i for i in f.imms if i['at'] != a]
            f.notes.append(f'{a:08X}: {why}')


# the battle state's obstacles by side (BN4's +0x68, BN6's +0xA0, three words a side in both: BN4_BATTLE_OBSTACLES,
# BN6_BATTLE_OBSTACLES; BN4_OBSTACLE_ADD 0x0800B230 and its twin 0x0800F614 the same body but for that offset), read inline
OBSTACLES4, OBSTACLES6 = 0x68, 0xA0


def battle_obstacles(f):
    """an adds of BN4's obstacles' offset to a register that holds the battle state ([r10]'s +0x18, as xrecipe_bn4.
    battle_players tracks it): BN6's offset (ColdMan's test of his ice cubes, 0x080C9E7E; his IceCube's, 0x080E9F7C)"""
    done = {m['at'] for m in f.imms}
    for e, w in sorted(f.walks.items()):
        state = {}
        for a in sorted(w.insns):
            i = w.insns[a]
            if i.form == 'hi_mov' and i.f[1] == 10 and i.f[0] < 8:
                state[i.f[0]] = 'toolkit'
                continue
            if i.form == 'ldr' and state.get(i.f[1]) == 'toolkit' and i.f[2] == 0x18:
                state[i.f[0]] = 'battle'
                continue
            if i.form == 'adds8' and state.get(i.f[0]) == 'battle' and i.f[1] == OBSTACLES4 and a not in done:
                f.imms.append(dict(at=a, form='THUMB_ADDS', rd=i.f[0], rn=0, was=OBSTACLES4, now=OBSTACLES6,
                                   why='the battle state\'s obstacles by side: BN4 +0x68, BN6 +0xA0'))
                done.add(a)
            for r in range(8):
                if T.writes(i, r):
                    state.pop(r, None)


# An attack of his that pushes an obstacle by BN4's rule (its collision region's hit bits, r7's low byte to BN4's spawner
# 0x080CD7E2, hold one of 0xFC with bit 1: BN4_ACTOR_STEP_HEAVY's test) is given BN6's push bit as well (BN6's obstacles' step
# 0x0801AD9E tests its hit bits' 0x40 alone, 0x0801ADD4), so it pushes the same obstacles in BN6; BN6's Navis' and MegaMan's
# pre-steps read none of 0x40 (their heavy bits 0x3C: xnavirecipe_bn4.COLL_ARG6's note). The movs of each such r7: why
PUSH_BIT6 = 0x40
REGION4 = 0x080CD7E2
PUSHES = {
    0x080CA428: "ColdMan's kick (his state 12, 0x080CA40A): a collision region before him with r7 0x21, no damage, which pushes his "
                "ice cube there in BN4 (coldman_v1 at t171)",
}


def push_bits(f):
    """his attacks' hit bits PUSHES names given BN6's push bit (PUSH_BIT6), each read where it reaches the region's spawner"""
    for e, w in sorted(f.walks.items()):
        for site, t in sorted(w.bls.items()):
            if t != REGION4:
                continue
            v, chain = T.back_value(w, site, 7)
            if v is None or len(chain) != 1 or chain[0][1] != 'movs' or chain[0][0] not in PUSHES:
                continue
            if not (v & 0xFC and v & 1) or v & PUSH_BIT6:
                f.decide('push', f'{chain[0][0]:08X}: r7 {v:#x} pushes no obstacle by BN4\'s rule, or has BN6\'s bit')
                continue
            f.imms.append(dict(at=chain[0][0], form='THUMB_MOVS', rd=7, rn=0, was=v, now=v | PUSH_BIT6,
                               why=f'its hit bits {v:#x}, which push an obstacle in BN4: BN6\'s push bit 0x40 too ({PUSHES[chain[0][0]]})'))
