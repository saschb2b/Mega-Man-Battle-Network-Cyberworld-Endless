/* Battle Network 4: Red Sun (USA)'s Navis: their types, routines and the
 * engine's they share (docs/rom/bn4.md, BN4's Navis; docs/multirom/bn4.md,
 * Phase 2), apart from bn4.h, which includes it. */
#ifndef CW_BN4_NAVIS_H
#define CW_BN4_NAVIS_H

/* BN4's Navis (docs/rom/bn4.md, BN4's Navis; docs/multirom/bn4-navis.md): each a first-kind type of its own, as its
 * families are, its routine's jump table a family's (BN4_TYPE_INIT, _UPDATE, _DYING); its update the Navi pre-step and
 * the Navi state runner with its state table, BN4's six generic Navi states first, its own from 6. Ten (Red Sun's and
 * Blue Moon's Soul Navis) take their side's AI data at their init and name MegaMan's states in their table (their
 * attacks); the others keep their variables in the object, as the families do */
#define BN4_NAVI_FIRST_ID 128         /* Roll's V1: a Navi's four enemy ids in a row from here (V1, V2, V3, SP; BN4_ENEMY_VERSION 0-3) */
/* ... each proved Navi's V1 (his seat (id - BN4_NAVI_FIRST_ID) / 4; docs/multirom/bn4-navis.md, Navi by Navi), the names an area
 * of BN4's gives its guardians by (NetAreaDef.xguard) */
#define BN4_V1_ROLL       0x80
#define BN4_V1_GUTSMAN    0x84
#define BN4_V1_WINDMAN    0x88
#define BN4_V1_SEARCHMAN  0x8C
#define BN4_V1_FIREMAN    0x90
#define BN4_V1_THUNDERMAN 0x94
#define BN4_V1_JUNKMAN    0xA4
#define BN4_V1_AQUAMAN    0xA8
#define BN4_V1_WOODMAN    0xAC
/* ... and Bass, past BN4's 25 seats (228-230: Bass, BassSP and BassXX, their records' versions 0, 3 and 1; no fourth): on seat 13,
 * BN4's ShadeMan's, who is not moved (BN5's ShadeMan is), his ids in BN6 that seat's (docs/multirom/bn4-navis.md, Bass built) */
#define BN4_V1_BASS       0xE4
#define BN4_BASS_SEAT     13
#define BN4_NAVI_SEAT(v1) ((v1) == BN4_V1_BASS ? BN4_BASS_SEAT : ((v1) - BN4_NAVI_FIRST_ID) / 4)   /* (a Navi's seat by his V1 id) */
#define BN4_NAVI_VERSIONS(v1) ((v1) == BN4_V1_BASS ? 3 : 4)   /* (his records in a row from his V1) */
#define BN4_NAVI_SPRITES  8           /* a Navi's BN4_ENEMY_KIND: its battle sprite in list 2, its BN4_ENEMY_FAMILY the number (GutsMan 2) */
/* Their overworld sprites in list 6 (XRomLayout.sprite_lists), each at his mugshot's number in list 8 as BN5's and BN6's are:
 * found by each one's colours against his battle sprite's (list 2, his record's BN4_ENEMY_FAMILY), the four mugshots named in
 * docs/rom/bn4.md agreeing (docs/rom/bn4.md, Sprite lists) */
#define BN4_OW_ROLL       0x41
#define BN4_OW_GUTSMAN    0x42
#define BN4_OW_WOODMAN    0x47
#define BN4_OW_FIREMAN    0x4F
#define BN4_OW_AQUAMAN    0x51
#define BN4_OW_WINDMAN    0x54
#define BN4_OW_THUNDERMAN 0x58
#define BN4_OW_SEARCHMAN  0x59
#define BN4_OW_JUNKMAN    0x5A
#define BN4_OW_TOPMAN     0x53 /* (named as he joined the proved; the others the row names wait for theirs) */
#define BN4_OW_SPARKMAN   0x52 /* (named as he joined the proved, as TopMan) */
#define BN4_OW_BURNERMAN  0x57 /* (named as he joined the proved, as TopMan) */
#define BN4_OW_COLDMAN    0x56 /* (named as he joined the proved, as TopMan) */
#define BN4_OW_METALMAN   0x55 /* (named as he joined the proved, as TopMan: his saw and red frame, his battle sprite's colours; his eight
                                * views laid out as GutsMan's) */
#define BN4_OW_BASS       0x62 /* (named as he joined the proved, as TopMan) */
/* ... their standing animations, the four diagonals each draws (up-right, down-right, down-left, up-left; docs/rom/bn4.md,
 * Sprite lists): eight by BN6's facings (0 up, clockwise), each pair one diagonal's view, the left side's the right's
 * flipped by its own objects (BN4's MegaMan, list 6 0x40, draws all eight, 5-7 flipped 3-1), BN4's own NPC scripts
 * standing them in the odd ones alone (0x17 the sprite, 0x16 the animation), never mirroring (0x26); WindMan's four
 * alone, the diagonals in that order, his scripts standing him in 2 and 0; TopMan's and SparkMan's backs drawn empty;
 * WoodMan's, SearchMan's, JunkMan's and BurnerMan's eight all front views */
#define BN4_OW_VIEWS      { 1, 3, 5, 7 }
#define BN4_OW_VIEWS_FOUR { 0, 1, 2, 3 }
#define BN4_OW_VIEWS_FRONT { 3, 3, 5, 5 } /* (the backs empty: turned to the camera) */
#define BN4_NPCSCRIPT_SPRITE 0x17   /* NPC command: list 6's sprite of the next byte, its animation 0 (or a few sprites' own) */
#define BN4_NPCSCRIPT_ANIM   0x16   /* NPC command: the next byte the object's animation (its +0x14), as BN6's */
#define BN4_NAVI_TYPE_ROLL       0x1D /* Roll's (ids 128-131) first-kind type (BN4_ENEMY_TYPE of its records), Red Sun's Soul Navis first */
#define BN4_NAVI_TYPE_GUTSMAN    0x0A /* GutsMan's (132-135) first-kind type (BN4_ENEMY_TYPE of its records) */
#define BN4_NAVI_TYPE_WINDMAN    0x30 /* WindMan's (136-139) first-kind type (BN4_ENEMY_TYPE of its records) */
#define BN4_NAVI_TYPE_SEARCHMAN  0x2B /* SearchMan's (140-143) first-kind type (BN4_ENEMY_TYPE of its records) */
#define BN4_NAVI_TYPE_FIREMAN    0x0C /* FireMan's (144-147) first-kind type (BN4_ENEMY_TYPE of its records) */
#define BN4_NAVI_TYPE_THUNDERMAN 0x32 /* ThunderMan's (148-151) first-kind type (BN4_ENEMY_TYPE of its records) */
#define BN4_NAVI_TYPE_METALMAN   0x3F /* MetalMan's (160-163) first-kind type (BN4_ENEMY_TYPE of its records), Blue Moon's Soul Navis, fought in Red Sun too */
#define BN4_NAVI_TYPE_JUNKMAN    0x47 /* JunkMan's (164-167) first-kind type (BN4_ENEMY_TYPE of its records) */
#define BN4_NAVI_TYPE_AQUAMAN    0x0D /* AquaMan's (168-171) first-kind type (BN4_ENEMY_TYPE of its records) */
#define BN4_NAVI_TYPE_WOODMAN    0x46 /* WoodMan's (172-175) first-kind type (BN4_ENEMY_TYPE of its records) */
#define BN4_NAVI_TYPE_TOPMAN     0x09 /* TopMan's (176-179) first-kind type (BN4_ENEMY_TYPE of its records), the others: no AI data, their states all their own */
#define BN4_NAVI_TYPE_BURNERMAN  0x22 /* BurnerMan's (184-187) first-kind type (BN4_ENEMY_TYPE of its records) */
#define BN4_NAVI_TYPE_COLDMAN    0x4A /* ColdMan's (188-191) first-kind type (BN4_ENEMY_TYPE of its records) */
#define BN4_NAVI_TYPE_SPARKMAN   0x0B /* SparkMan's (192-195) first-kind type (BN4_ENEMY_TYPE of its records) */
#define BN4_NAVI_TYPE_LASERMAN   0x29 /* LaserMan's (208-211) first-kind type (BN4_ENEMY_TYPE of its records) */
#define BN4_NAVI_TYPE_KENDOMAN   0x2D /* KendoMan's (212-215) first-kind type (BN4_ENEMY_TYPE of its records) */
#define BN4_NAVI_TYPE_VIDEOMAN   0x2F /* VideoMan's (216-219) first-kind type (BN4_ENEMY_TYPE of its records) */
#define BN4_NAVI_TYPE_DUO        0x2A /* Duo's (224-227) first-kind type (BN4_ENEMY_TYPE of its records) */
#define BN4_NAVI_TYPE_BASS       0x36 /* Bass's (228-230: Bass, BassSP, BassXX) first-kind type (BN4_ENEMY_TYPE of its records), the other build */
#define BN4_NAVI_PRESTEP  0x080135A8u /* a Navi's update's first call (BN4_PRESTEP's), Duo's BN4_NAVI_PRESTEP_DUO */
#define BN4_NAVI_PRESTEP_DUO 0x0801374Au /* ... Duo's: the same chores in 41 instructions to its 65 */
#define BN4_NAVI_RUNNER   0x08013DB4u /* its second: r0 the Navi's state table, run by CurAction (+9) with r6 its collision data and r7 its
                                       * AI data (BN4_STATE_RUNNER's work for a Navi; BN6's status dispatcher 0x0801AF44 another body) */
#define BN4_NAVI_DYING    0x08010F61u /* a Navi's jump table's +8 (WindMan's BN4_DYING, the families') */
/* BN4's generic Navi states 0-5, every Navi's table's first six where it does not put its own (BN4_STATE_GENERIC_* the
 * families'); 2 is the families' 2, 5 BN6's and BN5's Navi state 5 by body, the others BN4's own */
#define BN4_NAVI_GENERIC_0 0x08010D31u
#define BN4_NAVI_GENERIC_1 0x08010FA7u
#define BN4_NAVI_GENERIC_2 0x08010D4Du
#define BN4_NAVI_GENERIC_3 0x08010E89u
#define BN4_NAVI_GENERIC_4 0x08010F09u
#define BN4_NAVI_GENERIC_5 0x08010FAFu
#define BN4_MEGAMAN       0x080EAEA8u /* MegaMan's routine (the first kind's type 0 calls it): his jump table, his update with his state table */
#define BN4_PLAYER_STATES 0x080EAEFCu /* MegaMan's state table (his update's literal): his generic 0-5, his own from 6; 44-111 among them
                                       * the Soul Navis' attacks, a Navi's table naming them after its own (GutsMan's 7-10 his 67-70) */
#define BN4_PLAYER_STATE_COUNT 116  /* ... how many (the table ends where a word is no Thumb routine's) */
#define BN4_AI_TAKE       0x0800C09Au /* a Soul Navi's init: its side's AI data (BN4_AI_OF_SIDE by +0x16) into its +0x58 */
#define BN4_AI_OF_SIDE    0x0800BFF4u /* r0 a side: BN4_AI_DATA + side * BN4_AI_DATA_SIZE, so one Navi with AI data a side */
#define BN4_AI_NAVI       0x64        /* AI data: the Navi's own 12 bytes before the attack's variables, its decision's sub-state first
                                       * (BN6's +0x80, 0x20 bytes there: HeatMan's decision reads its sub-state so) */
#define BN4_SET_ACTION    0x0800C9ACu /* r0 a state: CurAction set, its sub-state and the attack's variables' first u16 cleared */
#define BN4_ATTACK_END    0x0800CA28u /* a Soul Navi's attack's end: AI data +0x44's bits 0x3F and +9 to +0xB, +0x30, +0x32 cleared, CurAction 6;
                                       * 0x0800C9FC the same with the attack's +5 kept at +0x3A, 0x0800CA4A the CurAction alone */
/* (their spawns: BN4_SPAWN_1, BN4_SPAWN_3 and BN4_SPAWN_4 above, r0 the type, r1 to r3 the place, r4 the parameters) */
#define BN4_ENEMY_RECORD  0x08011878u /* r0 an enemy id: its BN4_ENEMY_STATS record */
#define BN4_SPAWN_ENEMY   0x080F00F4u /* r0 an enemy id: its type spawned on a free panel of the side (Roll's state 10, MegaMan's 47) */
#define BN4_PANEL_CRACK   0x08009AECu /* r0, r1 a panel: cracked (its type 3), or broken (1) where it was cracked, sound 0x95 (ColdMan, Duo;
                                       * GutsMan's moved objects call it too, tools/xnavirecipe_bn4.py) */
/* GutsMan, the first BN4 Navi derived (tools/xnavirecipe_bn4.py; docs/multirom/bn4-navis.md, GutsMan derived): found by his
 * type, each checked by the generator against his ROM */
#define BN4_GUTSMAN       0x080B73C8u /* his type's routine (BN4_T1_TYPES[BN4_NAVI_TYPE_GUTSMAN]): jump table init 0x080B73ED, update
                                       * 0x080B7443, dying BN4_NAVI_DYING; his block to 0x080B7734 */
#define BN4_GUTSMAN_STATES 0x080B7458u /* his state table (his update's literal for BN4_NAVI_RUNNER): BN4's generic Navi 0-5, his
                                       * decision 6 (0x080B7485), MegaMan's 67-70 as his 7-10 */
#define BN4_GUTSMAN_TABLES 0x080B73ACu /* his tables of bytes below his routine (his states' literals 0x080B73AC-0x080B73C4), past the
                                       * previous type's pool (0x080B73A0-0x080B73AB) */
/* The engine's routines GutsMan's states reach (tools/xnavirecipe_bn4.py's NAVI_COPIED and bn4_twins.py's pairs; docs/rom/bn4.md,
 * GutsMan derived) */
#define BN4_NAVI_PALETTE  0x0800B950u /* r0 a number: its byte of BN4_NAVI_PALETTE_NUMBERS times the version's (+4) of BN4_NAVI_PALETTE_VERSIONS, a
                                       * Navi's init's palette (GutsMan's 2 and FireMan's 5: V1-V3 0, SP 2; BN6's step 0 gives 0 to all) */
#define BN4_ATTACK_END_CLEAR 0x0800BDAAu /* BN4_ATTACK_END's: AI data +9, +0xA, +0xB, +0x30 and +0x32 zeroed */
#define BN4_AI_REQUESTS_CLEAR 0x0800BFC0u /* r0 bits: cleared in AI data +0x44 (BN4_AI_REQUESTS; BN4_ATTACK_END's 0x3F) */
#define BN4_SET_STATUS_GIVEN 0x08013212u /* r0 a status: the collision data's BN4_COLL_STATUS_GIVEN (BN6's twin 0x0801A258, +0x10) */
#define BN4_ON_FLOOR      0x08009ECCu /* its own panel (+0x12, +0x13) a floor: its flags' 0x10 (BN6's twin 0x0800CCA6, flags at +0x14) */
#define BN4_FREE_PANELS   0x0800A244u /* r0 a side, r2 and r3 the flags wanted and refused, r7 a buffer: its free panels, a byte each
                                       * (column | row << 4), r0 their count; its panel's side read at BN4_PANEL_ALLIANCE */
#define BN4_RANDOM_FREE_PANEL 0x0800FAD0u /* one of BN4_FREE_PANELS' for its side (+0x16) by the RNG (0x08001B16): r0 column, r1 row */
#define BN4_RANDOM_PANEL  0x0800F734u /* a panel of its side by BN4_RANDOM_PANEL_MASKS and the RNG, else its own: the callback GutsMan's
                                       * decision hands his step (MegaMan's 67) in the attack's variables' +0x1C */
#define BN4_RANDOM_PANEL_MASKS 0x0800F770u /* ... its masks by side, two words a side (0x10, 0x0F8800A0; 0x30, 0x0F880080), 16 bytes */
#define BN4_T3_1E_KINDS   0x080D0A60u /* the third kind's 0x1E's kinds (GutsMan's objects), 6 bytes each to its code at 0x080D0A74: its
                                       * speed, its +0x64, animation, collision's, the sound its init plays (+4: 0xA5, 0xA6, 0xA6), the
                                       * status it gives; read by its init by +4 (0x080D0AAE) */
#define BN4_NAVI_PALETTE_NUMBERS  0x0800B9B1u /* BN4_NAVI_PALETTE's byte by its r0 (GutsMan's 2 and FireMan's 5 give 1), ... */
#define BN4_NAVI_PALETTE_VERSIONS 0x0800B9ACu /* ... times its byte by the version (+4): 0, 0, 0, 2 (V1-SP) */
/* FireMan, the second BN4 Navi derived (tools/xnavirecipe_bn4.py; docs/multirom/bn4-navis.md, FireMan built) */
#define BN4_FIREMAN       0x080B7DB4u /* his type's routine (BN4_T1_TYPES[BN4_NAVI_TYPE_FIREMAN]): its jump table alone, no after-step;
                                       * init 0x080B7DD5 (its tail spawns his companion and runs his update), update 0x080B7E3F */
#define BN4_FIREMAN_STATES 0x080B7E5Cu /* his state table: BN4's generic Navi 0-2, his own 3-5 (his companion told, then BN4's generic),
                                       * his decision 6 (0x080B7EC9), MegaMan's 72-76 as his 7-11 */
#define BN4_FIREMAN_POST  0x080B81B0u /* his update's call after the runner: his companion told (BN4_FIRE_COMPANION_TELL) where his
                                       * animation changes (+0x10 against +0x11) */
#define BN4_FIREMAN_TABLES 0x080B7D98u /* his tables of bytes below his routine, to BN4_FIREMAN */
#define BN4_FIRE_COMPANION_TYPE 0x57  /* his companion: a first-kind type (no enemy) that draws list 4's 8 on him, his animation's + its +7 */
#define BN4_FIRE_COMPANION 0x080CC3D8u /* ... its routine; its modes +9: 0 and 4 wait on the battle's appear (4 through BN4's tile buffer
                                       * 0x02037810), 8 drawn; 8 where the battle state's +0x32 bit 0 is set */
#define BN4_FIRE_COMPANION_SPAWN 0x080CC5F4u /* ... spawned (r4 its word: list offset, number), its parent at its +0x4C, back r0 */
#define BN4_FIRE_COMPANION_TELL 0x080CC61Au /* r0 the companion: its +0x11 0xFF, its animation set up again */
#define BN4_FIREMAN_COMPANION 0x74    /* FireMan's object: his companion */
#define BN4_ATTACK_END_KEEP 0x0800C9FCu /* BN4_ATTACK_END's kin: the attack's +5 kept at AI data +0x3A first (FireMan's, WoodMan's) */
#define BN4_SPRITE_STEP   0x08014446u /* unless paused: a new animation set up (+0x11 its +0x10), else the sprite updated; BN6's nearest
                                       * 0x0801BBF4 updates it in the frame of the set-up too */
#define BN4_PAUSE_BYTE    0x080078ECu /* the battle's pause byte ([eToolkit +0x40] +9) in r0 (BN6_PAUSE_TEST's twin, flags unset) */
#define BN4_T3_1A_KINDS   0x080D013Cu /* the third kind's 0x1A's kinds (FireMan's), 6 bytes each, its sprite's list 4 number first */
#define BN4_FIREMAN_MASKS 0x080F1DB4u /* panels' masks by side his MegaMan state 0x080F1D98 reads (BN4_RANDOM_PANEL_MASKS' words) */
/* FireMan proved (docs/multirom/bn4-navis.md, FireMan built: fireman_v1) */
#define BN4_FIRE_COMPANION_SPRITE 0x080CC5D0u /* his companion's modes' tail: its parent's sprite fields copied, then, where its +6 is 0,
                                       * the after-step (0x080143FC, BN6's twin BN6_AFTER_STEP) unless time is stopped (BN4_TIME_STOP) */
#define BN4_FIRE_FLAME    0x080CE2D8u /* the third kind's 0x09 (his flame): its init (0x080CE309) gives its palette (BN4_T3_PALETTE) to
                                       * its sprite (0x080CE358, BN4_SPRITE_PALETTE_SET) */
#define BN4_FIRE_FLAME_SPAWN 0x080CE49Cu /* ... spawned: r0-r2 its column, row and element (+0x12, +0x13, +0x17), r7 its palette, r6 +0x2C */
#define BN4_T3_PALETTE    0x0E        /* a third-kind object's palette, its sprite's +4: BN6's +0xE is its element (BN4's +0x17), so a moved
                                       * object keeps it at BN6_T3_PALETTE (tools/xrecipe_bn4.py palette_imms) */
#define BN4_SPRITE_PALETTE_SET 0x08002DECu /* r0 into the sprite's +4 (BN6_SPRITE_PALETTE_SET, the same body) */
/* ThunderMan, the second (tools/xnavirecipe_bn4.py, his companion read by tools/xnavirecipe_bn4_init.py, his objects' needs
 * by tools/xnavirecipe_bn4_objects.py; docs/multirom/bn4-navis.md, ThunderMan built) */
#define BN4_THUNDERMAN    0x080C37F4u /* his type's routine: jump table init 0x080C3819, update 0x080C388D, dying BN4_NAVI_DYING; his block
                                       * to 0x080C3AF0; his init runs his update once at its end (0x080C387C), BN6's actor init none */
#define BN4_THUNDERMAN_STATES 0x080C38A4u /* his state table: BN4's generic Navi 0 and 2-5, his own 1 (0x080C38CD: a call of BN4's generic
                                       * 1 alone), his decision 6 (0x080C38D5), MegaMan's 85-87 as his 7-9 */
#define BN4_THUNDERMAN_COMPANION 0x080C3D84u /* r0 its +0x2C, r1 its version: the first-kind 0x33 spawned (its +0x4C the Navi), called
                                       * by his init after the collision setup (0x080C3874) with r0 0x14 << 16 | its byte of
                                       * BN4_THUNDERMAN_DAMAGE by his version (+4), r1 his version */
#define BN4_THUNDERMAN_DAMAGE 0x080C3888u /* ... 4 bytes: 20, 40, 60, 80 by version */
#define BN4_THUNDERCLOUDS 0x080C3AF0u /* the first kind's 0x33 (his companion): jump table init 0x080C3B15, update 0x080C3B41, dying
                                       * BN4_DYING; its variables from +0x70; it spawns the third kind's 0x6A (0x080DAC24) */
#define BN4_THUNDERCLOUD  0x080DAA90u /* the third kind's 0x6A (the companion's), its block to 0x080DAC54 */
/* The engine's routines ThunderMan's code reaches that the families' pairs lack */
#define BN4_CAN_MOVE_KIN  0x0800AD54u /* BN4_CAN_MOVE's body (0x0800AD2A) with the flags' mask 0x1040 (its literal 0x0800B12C) */
#define BN4_PANEL_BREAK   0x08009BF0u /* r0, r1 a panel: broken (type 1) where no occupant's flag (0x0F0A0080) is set, else cracked
                                       * (type 3, 0 back), sound 0x95; BN6's twin 0x0800CA8C (BN6_PANEL_BREAK, audited) */
#define BN4_SIDE_COUNT_DOWN 0x08007990u /* BattleState +4 + its side less one (BN4_DYING's); BN6's twin 0x0800A10C, the same body */
#define BN4_FLAG_1187_TEST 0x080406A4u /* its event flag 0x1187 (0x0802509C on eToolkit +0x48's flags); paired by the symbol map with
                                       * BN6's battle_isPaused (0x0800A03C), audited as an interim */
#define BN4_PAUSED_BLINK  0x0801466Au /* an object blinked (+0 bit 2 by the clock) while [BattleState +0x3C]+6 has 0x20; called while
                                       * the battle is not running; BN6's place a nullsub (0x0801BE28), audited as an interim */
#define BN4_NUDGE_X       0x080D97F8u /* r0: its +0x36 moved by r0 toward its side's front (+0x16); a leaf of the third kind's 0x69 */

/* WindMan, the third BN4 Navi derived (tools/xnavirecipe_bn4.py, xnavirecipe_bn4_init.py; docs/multirom/bn4-navis.md, WindMan
 * under way): found by his type, each checked by the generator against his ROM */
#define BN4_WINDMAN       0x080C3234u /* his type's routine (BN4_T1_TYPES[BN4_NAVI_TYPE_WINDMAN]): jump table init 0x080C3259, update
                                       * 0x080C32DF, dying BN4_DYING (the families'); his block to 0x080C355C */
#define BN4_WINDMAN_STATES 0x080C32F4u /* his state table: BN4's generic Navi 0-2 and 5, his own 3 and 4 (0x080C3321, 0x080C333D: his
                                       * wind, +0x60, told to end, then the generic flinch and paralysis), his decision 6 (0x080C3359),
                                       * MegaMan's 63-66 as his 7-10 */
#define BN4_WINDMAN_WIND  0x60        /* his object's wind (the fourth kind's 0x41 his decision spawns where none is); +0x64 his second
                                       * companion; each companion's +0x60 the address of his +0x60 */
#define BN4_T1_COMPANION  0x5C        /* the first kind's type a Navi's companions are (WindMan's two, kinds 2 and 3; AquaMan's): */
#define BN4_COMPANION     0x080CCC9Cu /* ... its routine: init by its kind's sprite (BN4_COMPANION_KINDS), its owner (+0x4C) followed */
#define BN4_COMPANION_SPAWN 0x080CCF34u /* ... its spawner: r4 its kind, its owner r5, its side his */
#define BN4_COMPANION_KINDS 0x080CCC94u /* ... its kinds' sprites, two bytes a kind (list offset, number): 4:0x06, 4:0x0C, 4:0x28, 4:0x29 */
#define BN4_COMPANION_AURA 0x080CCDC8u /* ... its state 4's first step: drawn again through BN4's tile buffer 0x02037810 (its init takes it
                                       * where the battle state's +0x32 lacks bit 0 and its settings' +6 has 0x20) */
#define BN4_SET_FLAG      0x08012F82u /* r0 ORed into the collision data's +0x64 (BN6's twin 0x0801A152, LAYOUT): WindMan's init's 0x30 */
#define BN4_WIND_SPAWN    0x080E68F8u /* a side's wind spawned (the fourth kind's 0x41) where the side's slot holds none of level 1 on */
#define BN4_WIND_END      0x080E69BCu /* r0 a wind: told to end (+8 8, +0x60 0) */
#define BN4_WIND_SLOTS    0x88        /* BattleState +0x88 + 4 x side: a side's wind, its level 8 past it (0x080E69C6, 0x080E69E8) */
#define BN4_WIND_TYPE     0x080E6820u /* the wind's routine (BN4_T4_TYPES[0x41]): init 0x080E6840 (sound 0x121), its state 4 0x080E6858
                                       * runs its step unasked (BN6_WIND_HOLD's twin), which spawns its gust (bl BN4_GUST_SPAWN at 0x080E68C2) */
#define BN4_GUST_SPAWN    0x080D68ACu /* a wind's gust spawned (the third kind's 0x49, its routine 0x080D6724) */
#define BN4_GUST_INIT     0x080D6748u /* the gust's init: sprite_load of list 0xC's 0x2E with the r0 its +0 flags left (0x080D6750-0x080D675C),
                                       * the sprite state's +3 (BN6_GUST_INIT passes 0x80) */
#define BN4_STEP_BEGIN    0x0801393Eu /* an object's step onto a panel begun: collision flags 0x100 and 4 (0x0801398C, 0x08013992), and no
                                       * byte of the object's (BN6_STEP_BEGIN's twin, which sets its +0x0F) */

/* MetalMan, the fourteenth (tools/xnavirecipe_bn4.py; docs/multirom/bn4-navis.md, MetalMan built): Blue Moon's Soul Navi, his
 * MetalGears obstacles of the obstacles' runner, his fist cracking and breaking panels, GearChng's name on BN4's chip-name banner */
#define BN4_METALMAN      0x080C7868u /* his type's routine (BN4_T1_TYPES[BN4_NAVI_TYPE_METALMAN]): jump table 0x080C7880 (init 0x080C788C,
                                       * update 0x080C7908: pre-step, BN4_METALMAN_PRE, the runner, the present) */
#define BN4_METALMAN_STATES 0x080C7924u /* his state table: BN4's generic Navi 0, his own 1 (BN4's 1 alone), BN4's 2-5, his decision 6,
                                         * MegaMan's 101-105 as his 7-11 */
#define BN4_METALMAN_TAIL 0x080C78E2u /* his init past his collision's set-up: his version at +0x60, his attack's +8 by 0x080C7CD4, his
                                       * two MetalGears set out by 0x080C795C (0x080C7C74 each, the third kind's 0x76) and his mark (the
                                       * fourth kind's 0x31, kind 5), +8 4, his update */
#define BN4_METALMAN_PRE  0x080C7CC8u /* (0x080C7C98, his update's call before his runner: while his +0x70 counts down, 0x080CD7E2 each frame) */
#define BN4_METALMAN_FIST 0x56        /* the third kind's falling fist (0x080D85AA to 0x080D87B0): its kinds just below (0x080D8580, 6 bytes
                                       * each: list 3's sprite, animation, its region's two bytes, a shake, 0 left 1 cracked else broken),
                                       * his kinds 2 + his version; lands on a panel and cracks or breaks it (0x08009AEC, 0x08009BAC) */
#define BN4_METALMAN_GEAR 0x76        /* the third kind's MetalGear (0x080DBD94 to 0x080DC048), an obstacle: 50 HP, its side's obstacle slot
                                       * (0x0800B230), sliding along its row, its states 0x080DBEDC run by BN4_OBSTACLE_RUN */
#define BN4_METALMAN_GEARCHNG 0x65    /* the fourth kind's GearChng (0x080E9200 to 0x080E93FC): GearChng's name on its side's banner */
#define BN4_CRACK_MARK    0x35        /* the fourth kind's panel marker (0x080E5E38 to 0x080E5EF4), its kinds just below (0x080E5E28: its
                                       * frames, its blink's period, count and step) */
#define BN4_OBSTACLE_RUN  0x0801427Au /* an obstacle's state run from the table in r0 by its CurAction (+9), its final damage taken from its
                                       * HP with sound 0xC8 first (BN6's twin 0x0801B878, BN6's gear's: 0-7 and own from 8) */
#define BN4_OBSTACLE_STEP 0x080139A0u /* BN4_STEP_BEGIN's kin without the heavy hit's clear, the gear's step (BN6's twin 0x0801AD6A) */
#define BN4_CHIP_GEARCHNG 0x17C       /* GearChng, an entry of BN4's chip names past its chips (380): MetalMan's attack's name */

/* ColdMan, the thirteenth (tools/xnavirecipe_bn4.py; docs/multirom/bn4-navis.md, ColdMan built): his ice cube an actor, his
 * IceCube's name on BN4's chip-name banner */
#define BN4_COLDMAN       0x080C9AECu /* his type's routine (BN4_T1_TYPES[BN4_NAVI_TYPE_COLDMAN]): jump table 0x080C9B04 (init 0x080C9B10,
                                       * update 0x080C9B78, dying BN4_NAVI_DYING) */
#define BN4_COLDMAN_STATES 0x080C9B90u /* his state table: BN4's generic Navi 0-2, his own 3-5 ending in BN4's, his own 6-12 */
#define BN4_COLDMAN_TAIL  0x080C9B60u /* his init past his collision's set-up: its hit effect 2 (0x08012F74), +0x81 1, +8 4, his update */
#define BN4_ACTOR_STEP_HEAVY 0x080139D8u /* BN4_STEP_BEGIN with, after a heavy hit, its hits' damages cleared (0x08013588: 0x14 bytes
                                          * from its collision data's +0x28): the ice cube's step (BN6's twin 0x0801AD9E, its
                                          * 0x0801A6A6 from +0x80) */
#define BN4_COLDMAN_CUBE      0x59        /* the third kind's ice cube (0x080D89D8 to 0x080D8BC8), an actor: its kinds by his version
                                           * just below (0x080D89C0, 6 bytes each: animation, a byte unread, HP / 2, its break's
                                           * effect kind, its break's sound as a u16), its states 0x080D8ABC run by BN4_ACTOR_RUN */
#define BN4_COLDMAN_BANNER    0x71        /* the fourth kind's IceCube (0x080E9EAC to 0x080EA05C): time stopped (BN4's battle flags'
                                           * 4), IceCube's name on its side's banner, its side's obstacles' HP 0, three cubes on its
                                           * panels (+4, +5, +6) by the cube's spawner 0x080D8B9E, sound 0xAA, 60 frames */
#define BN4_CHIP_BANNER0      0x08016454u /* BN4's chip-name banner of side 0 (r0 the chip id, r1 and r2 a power) */
#define BN4_CHIP_BANNER1      0x080164B4u /* ... of side 1 (r3 0 too) */
#define BN4_CHIP_BANNER_UP0   0x08016440u /* ... whether side 0's is still up (r0 1) */
#define BN4_CHIP_BANNER_UP1   0x080164A4u /* ... side 1's */
#define BN4_CHIP_ICECUBE      0x17E       /* IceCube, an entry of BN4's chip names past its chips (382): ColdMan's attack's name */

/* SearchMan, the fifth BN4 Navi derived (tools/xnavirecipe_bn4.py; docs/multirom/bn4-navis.md, SearchMan built): his hiding,
 * the engine's invisibility as BN6 has it at other offsets (bn6_panels.h BN6_COLL_INVISIBLE) */
#define BN4_SEARCHMAN     0x080C11F8u /* his type's routine (BN4_T1_TYPES[BN4_NAVI_TYPE_SEARCHMAN]): jump table 0x080C1210, init
                                       * 0x080C121C, update 0x080C1276, state table 0x080C128C (his decision 6, MegaMan's 58-61 his 7-10) */
#define BN4_COLL_INVISIBLE 0x1A       /* collision data: u16 the invisibility's frames, 0xFFFF for ever (BN6_COLL_INVISIBLE, +0x26) */
#define BN4_INVISIBLE_STEP 0x0800C0DAu /* its timer, from the Navi and player runners (0x08013EF2, 0x08013BE4): less 1 a frame,
                                       * flag 4 cleared under 0, sound 0xB0 as it ends (BN6_INVISIBLE_STEP, sound 0x94) */
#define BN4_INVISIBLE_HIT 0x0800C110u /* ... cleared where its hits word (+0x54) is not 0, from the pre-steps (BN6's 0x08010198) */
#define BN4_HIDE          0x0800C126u /* r0 frames: invisible (+0x1A, flag 4, the object's +0 bit 2 cleared; BN6_HIDE, LAYOUT) */
#define BN4_SHOW          0x0800C13Cu /* shown (+0x1A 0, flag 4 cleared; BN6_SHOW, LAYOUT) */
#define BN4_HIDE_STEP     0x0800C0A6u /* the invisible not drawn (its +0 bit 2 cleared), its marker (the fourth kind's 0x3E, 0x080E65C2)
                                       * kept at the collision data's +0x7C, from the runners before the state (0x08013F12, 0x08013C14):
                                       * BN6's twin BN6_HIDE_STEP, its marker at +0x50, called by nothing */
#define BN4_COLL_HIDE_MARKER 0x7C     /* collision data: u32 the invisible's marker (BN6_COLL_HIDE_MARKER, +0x50) */
#define BN4_T4_SCOPE      0x2E       /* the fourth kind's: his scope, walked over the panels toward MegaMan, its lock told to his AI
                                       * data's attack variables +0xC (0x080E571A); moved with him (no BN6 type of its body) */
#define BN4_SCOPE_SPAWN   0x080E5728u /* ... its spawner: r0 its kind (+4), r1 its +0x2C, its owner r5 at +0x4C */
/* AquaMan, derived after FireMan (tools/xnavirecipe_bn4.py; docs/multirom/bn4-navis.md, AquaMan built): found by his type, each
 * checked by the generator against his ROM */
#define BN4_AQUAMAN       0x080B820Cu /* his type's routine (BN4_T1_TYPES[BN4_NAVI_TYPE_AQUAMAN]): jump table 0x080B8224 (init
                                       * 0x080B8231, update 0x080B8293, dying BN4_NAVI_DYING), then the after-step; his block to 0x080B8520 */
#define BN4_AQUAMAN_STATES 0x080B82A8u /* his state table: BN4's generic Navi 0-5, his decision 6 (0x080B82D5), MegaMan's 81-84 as his 7-10 */
#define BN4_AQUAMAN_TABLES 0x080B81F8u /* his tables below his routine, to BN4_AQUAMAN */
#define BN4_AQUAMAN_PANEL 0x06        /* his object's +6 (u16): his panel, which his init keeps there (0x080B8264) and his decision reads as
                                       * his last (0x080B833E) and writes anew (0x080B8344); BN6's spawn leaves a Navi's 0 */
#define BN4_AQUAMAN_COMPANION 0x74    /* his object's companion (the first kind's 0x5C, BN4_T1_COMPANION, kind 1) */
#define BN4_COMPANION_UPDATE 0x080CCD3Cu /* the 0x5C's update: its owner's place, flag 2 and sprite fields copied, then its mode (+9) */
#define BN4_COMPANION_MODE8 0x080CCE8Cu /* ... its mode 8: its kind's routine (+4), then the after-step (0x080143FC) unless time is stopped */
#define BN4_COMPANION_KIND1 0x080CCECCu /* ... kind 1's (AquaMan's): +0xC set and flag 2 cleared while its owner's +0x10 is not 0, then
                                         * +0xC cleared and +0x11 0xFF (its animation set up again by the after-step) once it is */
#define BN4_EFFECT_PATTERN 0x0801457Eu /* effects spawned on the panels around (r0, r1) by a pattern (r3, BN4_EFFECT_PATTERNS'), r2 the
                                        * effect (each a call of BN4_SPAWN_EFFECT with r4 its r2), r4 the side: BN6_EFFECT_PATTERN the same body */
#define BN4_EFFECT_PATTERNS 0x080125B0u /* ... its patterns' pointers (its literal at 0x080146A0) */
/* Roll, the seventh BN4 Navi derived (tools/xnavirecipe_bn4.py, xnavirecipe_bn4_summon.py; docs/multirom/bn4-navis.md, Roll built):
 * found by her type, each checked by the generator against her ROM */
#define BN4_ROLL_NAVI     0x080BC0E4u /* her type's routine (BN4_T1_TYPES[BN4_NAVI_TYPE_ROLL]): jump table init 0x080BC109, update
                                       * 0x080BC169, dying BN4_NAVI_DYING, then the after-step; her block to 0x080BC3FC */
#define BN4_ROLL_STATES   0x080BC184u /* her state table: BN4's generic Navi 0 and 3-5, her own 1 (0x080BC1B5: +6 0, then the generic
                                       * 1) and 2 (0x080BC309: her summons' HP made 0, then the generic 2), her decision 6 (0x080BC1C1),
                                       * MegaMan's 44-48 as her 7-11 (47 her summon, BN4_SPAWN_ENEMY's caller) */
#define BN4_ROLL_PRE      0x080BC340u /* her update's call before the pre-step: her summons' words (+0x60, +0x64) let go where their HP
                                       * (+0x24) is 0 (BN6's hook A in the port) */
#define BN4_ROLL_SUMMONS  0x080BC3D8u /* by version, her summon list (a count, then BN4 enemy ids): V1 1; V2 2, 0xE; V3 3, 0xF, 0x39;
                                       * SP 4, 0x10; read in turn by 0x080BC3B4 (+6 the place) */
#define BN4_ROLL_SHOT_KINDS 0x080BC300u /* by version, her shot's kind (the third kind's 0x0B, BN4_SHOT_KINDS's): 6, 7, 8, 9 */
#define BN4_SUMMON_PANEL  0x080F00A4u /* MegaMan's state 47's panel for her to stand on: a free panel by 0x0800A0D8 and its masks by side
                                       * (0x080F00E4, two words a side), else her own */
#define BN4_SPAWN_ENEMY_DRAW 0x080F0118u /* BN4_SPAWN_ENEMY's draw's return (its bl to GetRNG at 0x080F0114: the free panel's
                                       * pick), the differential's key of the summon shim's draw (XV_SHIM_SUMMON_DRAW) */
#define BN4_SPAWN_ENEMY_MASKS 0x080F01A8u /* BN4_SPAWN_ENEMY's masks by side (wanted, refused; two words a side), BN4_FREE_PANELS' r2, r3 */
#define BN4_SUMMON_MARK   2           /* BN4_SPAWN_ENEMY's +5 (its spawn word's high byte, movs r4,#2 at 0x080F0140), which BN4's
                                       * generic state 0 sends on to BN4_SUMMONED_APPEAR (2 or more, 0x0800FCCE) */
#define BN4_SUMMONED_APPEAR 0x0801002Au /* BN4's generic state 0's appear where the object's +5 is 2 (BN4_SPAWN_ENEMY's spawn word) */
#define BN4_T4_FLASH      0x17        /* the fourth kind's flash (MegaMan's states 46 and 47: her warp and summon), moved with her */
#define BN4_FLASH         0x080E3A98u /* ... its routine (BN4_T4_TYPES[0x17]): 30 frames, every 8th the effect 0x2E at its place
                                       * jittered (0x08014620), its parameter a draw & 3 */
#define BN4_FLASH_SPAWN   0x080E3AD8u /* ... its spawner: r1-r3 its place */
#define BN4_T3_02_KINDS   0x080CD524u /* the third kind's 0x02's kinds (4 bytes each: its sprite's list offset and number, its palette,
                                       * its +0xC), read by its init by its +4; Roll's kind 7 list 3's 0xF */
/* Melody, the family of her V3's 0x39 (BN4's type 0x11, enemy ids 0x37-0x3C), moved for her summon (docs/multirom/bn4-navis.md,
 * Her Melody; tools/xrecipe_bn4.py) */
#define BN4_MELODY_TYPE   0x080B8BB8u /* its type routine (BN4_T1_TYPES[0x11]): its jump table 0x080B8BD0, init 0x080B8BDC, update
                                       * 0x080B8C3E (its pre-step from 0x080B8C44), the after-state */
#define BN4_MELODY_STATES 0x080B8C6Cu /* its state table: BN4's generic 0-5, its own 6-9 (0x080B8C99, 0x080B8EBF, 0x080B8F05,
                                       * 0x080B90B3) */
#define BN4_MELODY_OWN_STEP 0x080B8C08u /* its init's own step: its +0x2E by its version (BN4_MELODY_2E), its collision data, its
                                       * set-up with region 0x35 (0x080B8C1E), +8 4 (hook 5 entered here: bn4_twins.INIT_AGAIN) */
#define BN4_MELODY_2E     0x080B8C38u /* its +0x2E by version, 6 bytes (30 each), which the set-up copies into its collision's +5 */
/* WoodMan, the eighth BN4 Navi derived (tools/xnavirecipe_bn4.py; docs/multirom/bn4-navis.md, WoodMan built): found by his type,
 * each checked by the generator against his ROM */
#define BN4_WOODMAN       0x080C8EC0u /* his type's routine (BN4_T1_TYPES[BN4_NAVI_TYPE_WOODMAN]): jump table 0x080C8ED8 (init
                                       * 0x080C8EE5, update 0x080C8F3F, dying BN4_NAVI_DYING), then the after-step; his block to 0x080C91A8 */
#define BN4_WOODMAN_STATES 0x080C8F54u /* his state table: BN4's generic Navi 0-5, his decision 6 (0x080C8F81), MegaMan's 77 and 106-108
                                       * as his 7-10 */
#define BN4_ATTACK_END_BARE 0x0800CA4Au /* BN4_ATTACK_END's kin with its CurAction alone: +0x10 0, CurAction 6, the attack's +0 0
                                       * (WoodMan's MegaMan's 106 and 107, at 0x080F4C8E and 0x080F4D9A) */
#define BN4_WOODMAN_SHOT_KINDS 0x080F50E4u /* by his attack's +0xC (his version), his MegaMan state 108's shot's kind (the third kind's
                                       * 0x0B, BN4_T3_0B_KINDS'): 0x10, 0x11, 0x12, 0x12, between that state's pool words */
#define BN4_T3_07         0x080CDEB8u /* the third kind's 0x07 (his MegaMan's 107 spawns it, 0x080F4FE8; each spawns the next,
                                       * 0x080CE076): its routine; its spawner 0x080CE052 (r1-r3 its panel and element) */
#define BN4_T3_07_PANEL_TEST 0x080CDF78u /* ... its panel's flags (0x08009A86): let go unless they have 0x10 and none of 0x03840000
                                       * (its literal: occupants' alliance bits, the collision masks' high halves, BN6's alike) */
#define BN4_T3_94         0x080DF9B0u /* the third kind's 0x94 (his MegaMan's 106 spawns it after his slam's shake, 0x080F4D3C): its
                                       * routine; its spawner 0x080DFA38 sets r0 alone (r1-r3 the caller's: its +0x34 to +0x3C), it
                                       * spawns the third kind's 0x95 (0x080DFA64) */
#define BN4_T3_95         0x080DFA78u /* the third kind's 0x95: its routine; its spawner 0x080DFCA4 */
#define BN4_T3_95_HIT     0x080DFB74u /* ... its hits read: its collision's hits word (+0x54) against 0x0C000000, then 0xA0000000 with
                                       * its final damage (+0x28, BN4_COLL_FINAL_DAMAGE, at 0x080DFB8E: BN6's +0x80, past an ldrh's reach) */

/* JunkMan, derived after Roll (tools/xnavirecipe_bn4.py; docs/multirom/bn4-navis.md, JunkMan built): found by his type, each
 * checked by the generator against his ROM */
#define BN4_JUNKMAN       0x080C91A8u /* his type's routine (BN4_T1_TYPES[BN4_NAVI_TYPE_JUNKMAN]): jump table 0x080C91C0 (init
                                       * 0x080C91CD, update 0x080C9227, dying BN4_NAVI_DYING), then the after-step; his block to 0x080C95E8 */
#define BN4_JUNKMAN_STATES 0x080C9248u /* his state table: BN4's generic Navi 0 and 2-5, his own 1 (0x080C9271: the generic 1, then his
                                        * variables at +0x60 to +0x73 set, a draw among them), his decision 6 (0x080C92AF), MegaMan's 109-111 */
#define BN4_JUNKMAN_CLEAR 0x080C9498u /* his update's first call between his pre-step and his runner (r0 9, a CurAction of BN4's): his +0x73
                                       * cleared where it is set and his CurAction (+9) is not r0 */
#define BN4_JUNKMAN_JUNK  0x080C94AEu /* ... its second: while the fight runs (0x08007A8C's bit 0), his +0x64 counted down, at 0 set again
                                       * by his version (0x080C9570) and his junk (the third kind's 0x96) spawned on a panel at random */
#define BN4_JUNK_SPAWN    0x080DFF60u /* the third kind's 0x96's spawner (his junk): r0-r3 its place and words, the caller's r4 at its +4 */
#define BN4_JUNK_HITS     0x080DFF44u /* the junk's test of its collision data's hits word (+0x54) against 0x080DFF58's bits by side */
#define BN4_JUNK_SPAWN2   0x080E0170u /* the third kind's 0x97's spawner, from his copied MegaMan state 110 (0x080F41B4) */
/* (his records name list 1's 0x0A, raw, where his init loads list 2's: BN4_SPRITE_PRELOAD, their sprite's one reader (0x08002B0E),
 * unpacks an LZ77'd one alone, its bit 31 tested at 0x08002B44, and passes a raw one over) */

/* TopMan, derived after JunkMan, the first of the other build (no AI data, every state his own; tools/xnavirecipe_bn4.py;
 * docs/multirom/bn4-navis.md, TopMan built): found by his type, each checked by the generator against his ROM */
#define BN4_TOPMAN        0x080B68B0u /* his type's routine (BN4_T1_TYPES[BN4_NAVI_TYPE_TOPMAN]): jump table 0x080B68C8 (init
                                       * 0x080B68D5, update 0x080B6935, dying BN4_NAVI_DYING), then the after-step; his block to 0x080B73C8 */
#define BN4_TOPMAN_STATES 0x080B694Cu /* his state table: BN4's generic Navi 0-2, 4 and 5, his own 3 (0x080B697D: his flinch, ending in
                                       * BN4's generic 3, 0x08010E88), his own 6-11 (0x080B6995 his decision, 0x080B6D33 to 0x080B71F9) */
#define BN4_TOPMAN_PALETTE 0x080B68F2u /* his init's palette: movs r0,#0, his version (+4) compared with 3, movs r0,#3, then BN4's
                                        * palette set (0x08002DEC): 0 for V1-V3, 3 for his SP (the other build's form, as SparkMan's
                                        * 0x080B7776 and BurnerMan's 0x080BDA02, which gives 2) */
#define BN4_TOP           0x080D02F8u /* the third kind's 0x1B's block (his top) to 0x080D055C: its init loads list 2's 0x12, his own
                                       * battle sprite (movs r1,#8; movs r2,#0x12 at 0x080D031E) */
#define BN4_TOPMAN_DAMAGE 0x080B69BCu /* his decision's first step: his +0x2C (his attack's damage) against his collision data's +0x1E
                                       * (BN4_COLL_DAMAGE), copied there with his +0x2E into its +5 (BN4_COLL_OBJ_2E) where they differ */

/* SparkMan, derived after TopMan, the second of the other build (tools/xnavirecipe_bn4.py; docs/multirom/bn4-navis.md, SparkMan
 * built): found by his type, each checked by the generator against his ROM */
#define BN4_SPARKMAN      0x080B7734u /* his type's routine (BN4_T1_TYPES[BN4_NAVI_TYPE_SPARKMAN]): jump table 0x080B774C (init
                                       * 0x080B7759, update 0x080B77AF, dying BN4_NAVI_DYING), then the after-step; his block to 0x080B7DB4 */
#define BN4_SPARKMAN_STATES 0x080B77C4u /* his state table: BN4's generic Navi 0-5, his own 6-11 (0x080B77F5 his decision by his +0x78
                                         * sub-state, 0x080B7A29 to 0x080B7CC1) */
#define BN4_SPARKMAN_KEPT 0x080B7A62u /* his state 7's end: ldr r0,[r5,#0x60]; strb r0,[r5,#9], the CurAction he kept at his +0x60,
                                       * which only movs of his own CurActions store (tools/xrecipe_bn4.py saved_actions) */
#define BN4_SPARK_EFFECTS 0x080D191Cu /* his object's effects by his version (0x19, 0x17, 0x18, 0x18), read at 0x080D18B6 and spawned
                                       * with the other side in r4's second byte at 0x080D18CE */

/* BurnerMan, derived after SparkMan, the third of the other build (tools/xnavirecipe_bn4.py; docs/multirom/bn4-navis.md,
 * BurnerMan built): found by his type, each checked by the generator against his ROM */
#define BN4_BURNERMAN     0x080BD9C0u /* his type's routine (BN4_T1_TYPES[BN4_NAVI_TYPE_BURNERMAN]): jump table 0x080BD9D8 (init
                                       * 0x080BD9E5, update 0x080BDA99, dying BN4_NAVI_DYING), then the after-step; his block to 0x080BE168 */
#define BN4_BURNERMAN_STATES 0x080BDABCu /* his state table: BN4's generic Navi 1, 2, 4 and 5, his own 0 and 3, his own 6-10 */
#define BN4_BURNERMAN_TAIL 0x080BDA30u /* his init past his collision's set-up: his two flames set out (0x080BDA5A, r0 0 and 1, r1 his
                                        * +0x60 and +0x68), each word ORed with 8, +8 4, his update (XnInit.tail) */
#define BN4_BURNERMAN_FLAMES 0x080BDD5Cu /* his update's keeper of a flame's word (r0 its offset in him): counted up while 0 and time
                                          * runs, a flame set out again at 0x5A0, its bit 4 by his statuses */
#define BN4_FLAME         0x080D4158u /* the third kind's 0x39 (his flame): its init 0x080D418A (+0x20 its version * 0x50 + 0x3C),
                                       * its update 0x080D4264, which waits on the time-stop test (0x08007948) */
#define BN4_PANEL_PATTERN 0x08009EF6u /* a pattern of panels highlighted: r0, r1 a panel, r2 its pattern, r3 its side (0 forward);
                                       * each by 0x08009DA0. BN6's 0x0800CCD4 takes its side packed with a direction routine */
#define BN4_PANEL_PATTERNS 0x080125B0u /* its 24 patterns: pointers to signed (column, row) offsets, 0x7F ending each (BN6's
                                        * 0x08019B78 the same 24) */

/* Bass, the fourteenth, past BN4's 25 seats (BN4_V1_BASS, BN4_BASS_SEAT; tools/xnavirecipe_bn4.py; docs/multirom/bn4-navis.md, Bass
 * built): his own battle sprite (list 2 0x19) drawn by his companion, an object's kinds and his afterimage, his XX's barrier */
#define BN4_BASS          0x080C4694u /* his type's routine (BN4_T1_TYPES[BN4_NAVI_TYPE_BASS]): jump table 0x080C46AC (init 0x080C46B8,
                                       * update 0x080C4730: pre-step, runner, present, then BN4_BASS_POST; dying BN4_NAVI_DYING) */
#define BN4_BASS_STATES   0x080C474C  /* his state table: BN4's generic Navi 0-1, his own 2-3 ending in BN4's, generic 4-5, his own 6-12 */
#define BN4_BASS_PALETTE  0x080C46D6u /* his palette by version: 0 his Bass's (0), 7 his SP's (3), 9 every other (his XX's, 1), then
                                       * BN4's palette set (0x08002DEC) */
#define BN4_BASS_TAIL     0x080C4722u /* his init past his companion's spawn (the first kind's 0x57 drawing his battle sprite, its r4
                                       * 0x0E001908, kept at his +0x7C): his +0x74 10 (his XX's barrier's wait), +8 4, his update */
#define BN4_BASS_POST     0x080C4E4Eu /* his update's call after the present: his XX's (version 1) barrier, BN4's kind 4 (150 HP) by
                                       * BN4_BARRIER_SET when +0x74 counts down to 0 (sound 0x125), its look the fourth kind's 0x4B
                                       * spawned again while it holds (0x080E74B4) */
#define BN4_BASS_DELETED  0x080C4780u /* his state 2 (deleted): BN4's event flag 0x6F set (BN4_EVENT_FLAG_SET) where his version is
                                       * not 0, then BN4's generic 2 */
#define BN4_EVENT_FLAG_SET 0x08025048u /* an event flag set (r0 << 8 | r1, its bit in the flags at r10's +0x48) */
#define BN4_BASS_EFFECTS  0x080C4D5Au /* his effects by r1 (0 0x5B, 1 0x5C), spawned at 0x080C4D1A (BN4_SPAWN_EFFECT) */
#define BN4_BASS_PANELS   0x080C4C34u /* a free panel of his side at random by the masks in r2 and r3 (wanted 0, refused 0x20 or
                                       * 0x08000020: BN4_PANEL_FLAGS' side bit, an occupant's) and his own grid at his +0x60 */

#endif
