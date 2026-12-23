/* Battle Network 4: Red Sun (USA)'s Navis of the other build moved last, ColdMan, LaserMan and KendoMan, and Bass past BN4's
 * seats (docs/rom/bn4.md, ColdMan derived, LaserMan derived, KendoMan derived, Bass derived; docs/multirom/bn4-navis.md), apart
 * from bn4_navis.h, which includes it: the attack-name banner they share (BN4_CHIP_BANNER*), ColdMan's ice cube, LaserMan's
 * calls before his pre-step and his Holes, KendoMan's read of a player's flags,
 * VideoMan's calls after his present and his attacks' names (VideoMan derived). */
#ifndef CW_BN4_NAVIS_OTHER_H
#define CW_BN4_NAVIS_OTHER_H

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

/* LaserMan, the fourteenth (tools/xnavirecipe_bn4.py; docs/multirom/bn4-navis.md, LaserMan built): his update's calls before his
 * pre-step past the battle's time-stop test, the Holes his laser leaves and heals him by, his DarkLase's name on the banner */
#define BN4_LASERMAN      0x080BFAECu /* his type's routine (BN4_T1_TYPES[BN4_NAVI_TYPE_LASERMAN]): jump table 0x080BFB04 (init 0x080BFB10,
                                       * update BN4_LASERMAN_UPDATE, dying BN4_NAVI_DYING) */
#define BN4_LASERMAN_UPDATE 0x080BFB6Eu /* his update: BN4's time-stop test (0x08007948), past it (bne to the pre-step) his two calls
                                         * BN4_LASERMAN_HOLES and BN4_LASERMAN_RAIN, then BN4's Navi pre-step, runner and present */
#define BN4_LASERMAN_STATES 0x080BFB94u /* his state table: BN4's generic Navi 0-4, his own 5 ending in BN4's (0x080BFBC8), his own 6-12 */
#define BN4_LASERMAN_HOLES 0x080BFC30u /* the Holes of both sides counted (BN4_PANEL_COUNT with BN4_PANEL_HOLE) into his +0x60; while any, a
                                        * HP healed (0x0800ABBA, r0 1) every BN4_LASERMAN_HEAL_FRAMES[version] frames, counted at his +0x22 */
#define BN4_LASERMAN_HEAL_FRAMES 0x080BFC6Cu /* ... 4 bytes by his version: 10, 8, 6, 4 */
#define BN4_LASERMAN_RAIN 0x080BFC70u /* while his +0x64 counts down: at his +0x68's end (a byte of 0x080BFD10 by the RNG: 20 to 40) the
                                       * third kind's 0x1D on a panel (0x0800F83C's pick where the RNG's 16th is under 0x080BFCD4's
                                       * byte by version, else the other side's player's: 0x0800A192), its power 0x080BFCDC's by version
                                       * (50, 100, 150, 200) */
#define BN4_BURNERMAN_ROW_PANEL 0x080BDD2Cu /* BurnerMan's block's helper LaserMan's step calls (0x080BFED2): a free panel on the other side's
                                             * player's row (0x0800A17A's row, 0x0800A10E's panels into a buffer, the last), r0 its column,
                                             * r1 its row, r0 0 none */
#define BN4_CHIP_DARKLASE     0x170       /* DarkLase, an entry of BN4's chip names past its chips (368): LaserMan's attack's name (his
                                           * fourth-kind 0x1A's banner, 0x080E3D16) */

/* VideoMan, the sixteenth (tools/xnavirecipe_bn4.py; docs/multirom/bn4-navis.md, VideoMan built): two calls after his present,
 * his attacks FastFwd and Rewind named on BN4's chip-name banner */
#define BN4_VIDEOMAN      0x080C2A9Cu /* his type's routine (BN4_T1_TYPES[BN4_NAVI_TYPE_VIDEOMAN]): jump table 0x080C2AB4 (init 0x080C2AC0,
                                       * update 0x080C2B34, dying BN4_NAVI_DYING) */
#define BN4_VIDEOMAN_STATES 0x080C2B54u /* his state table: BN4's generic Navi 0-2, his own 3 ending in BN4's, 4-5 BN4's, his own 6-12 */
#define BN4_VIDEOMAN_POST 0x080C2D88u /* his update's call after his present: his two recorders' counters (+0x68, +0x6C) run down, a
                                       * recorder (the third kind 0x5B, by 0x080C2DDC) set out at 0; held while time is stopped */
#define BN4_VIDEOMAN_REWIND 0x080C2DF4u /* ... the next: while Rewind holds (+0x64), 1 HP back (0x0800ABBA, BN6's twin 0x0800E2EC)
                                         * each time +0x70 runs out, by his version from 0x080C2E28 (12, 10, 8, 6 frames) */
#define BN4_VIDEOMAN_ATTACKS 0x080C2C50u /* the CurAction his decision takes in turn by +0x83: 10 FastFwd, 11 Rewind (BN6's 12, 13) */
#define BN4_VIDEOMAN_FLAGS 0x080C30F0u /* his field set to 1 by the attack less 10: +0x60 FastFwd (his waits' shift right), +0x64 Rewind */
#define BN4_VIDEOMAN_BANNER   0x57        /* the fourth kind's attack name (0x080E8284 to 0x080E83F8), by his CurAction less 10: time
                                           * stopped (0x08007A74 with 4), its name on its side's banner from 0x080E8354 (a u16 by its
                                           * +4), him flashing in his palette 3 on (+4 + 3), 50 frames */
#define BN4_VIDEOMAN_AFTERIMAGE 0x28      /* the fourth kind's afterimage (0x080E4F5C to 0x080E503C): a sprite by its spawn's r4 (+4 the
                                           * list's offset, +5 the number, +6 the animation, +7 the palette), r6 a blend, r7 its frames:
                                           * his own battle sprite (0x080C2CC2: list 2, his number) where he steps */
#define BN4_VIDEOMAN_KINDS    0x080CE088u /* the third kind 0x08's kinds by its +4 (7 of 4 bytes: its collision set-up's three, its
                                           * palette), just below its routine */
#define BN4_CHIP_FASTFWD      0x179       /* FastFwd and Rewind, entries of BN4's chip names past its chips (377, 378): his attacks' */
#define BN4_CHIP_REWIND       0x17A

/* Duo, BN4's last foe (tools/xnavirecipe_bn4.py; docs/multirom/bn4-navis.md, Duo built): his own pre-step, his deletion an
 * engine state of its own, his back columns' panels hidden */
#define BN4_DUO           0x080C03F4u /* his type's routine (BN4_T1_TYPES[BN4_NAVI_TYPE_DUO]): jump table 0x080C040C (init 0x080C0418,
                                       * update 0x080C04E2: BN4_NAVI_PRESTEP_DUO, the runner on BN4_DUO_STATES, the present) */
#define BN4_DUO_STATES    0x080C04F8u /* his state table: BN4's generic Navi 0, 3, 5, his own 1 and 4 ending in BN4's, his deletion
                                       * BN4_DUO_DELETED at 2, his own 6-15 */
#define BN4_DUO_DELETED   0x08010DF9u /* his state 2: BN4's generic 2's (0x08010D4D) by a table of three steps (0x08010E0C): its
                                       * first the same, the explosions and 0x5A frames, a fade (0x08005AFC, 4, 4) waited on
                                       * (0x08005B7C) before the deletion */
#define BN4_DUO_TAIL      0x080C046Cu /* his init past his collision's set-up: 0x080C06B8, his hands (0x080D9A48, kept at +0x70),
                                       * 0x080C04C0, his two back columns' six panels hidden by BN4_PANEL_HIDE, +8 4, his update */
#define BN4_PANEL_HIDE    0x08009E74u /* a panel (r0 its column, r1 its row) not drawn: bit 0x40 of its BN4_PANEL_BLINKS byte (row * 8 +
                                       * column cleared (every one 0x40 at the battle's start, 0x08009186; the field's draw tests it,
                                       * 0x08009396); BN6's object_hidePanel (0x0800CE32, its panel data's +0 0) */
#define BN4_DUO_EFFECT_AT 0x080C07E0u /* his helper: an effect (r2 its id, r4 its id + 0x100) at an offset (r0, r1) from his panel */
#define BN4_VIDEOMAN_NEAR 0x080C3024u /* VideoMan's helper Duo's states call: a panel near the other side's player at random (his
                                       * column and row by 0x0800A192, less one each by the RNG's bit 0, held to columns 1-5, rows 1-2) */
#define BN4_SINE          0x08005D98u /* the sine table (0x80 signed halfwords; BN6's at 0x080065E0, the same bytes) */
#define BN4_COSINE        0x08005E18u /* the cosine table (BN6's at 0x08006660) */
#define BN4_OW_KENDOMAN   0x60 /* his overworld sprite in list 6 (named as he joined the proved, as TopMan) */
/* KendoMan (tools/xnavirecipe_bn4.py; docs/multirom/bn4-navis.md, KendoMan built) */
#define BN4_KENDOMAN      0x080C1B54u /* his type's routine: jump table 0x080C1B6C, state table 0x080C1BE4 (own 3, 5 and 6-13) */
#define BN4_PLAYER_FLAGS_OF 0x0800C1D6u /* r0 & side r1's player's AI flags (state +0x44, AI +0x4C; BN6's 0x08010300: +0x80, +0x48) */
#define BN4_AI_CHIP_IN_USE 0x40       /* ... a chip in use: MegaMan's chip state sets it (0x080EECD6), clears it (0x080EEB96) */
#define BN4_KENDOMAN_BANNER 0x61      /* the fourth kind's banner attack (0x080E8D14): time stopped, name 379, two statues (0x62) */
#define BN4_CHIP_KENDO    0x17B       /* KendoMan's attack's name, an entry of BN4's chip names past its chips (379) */
#define BN4_FADE_DOWN     0x08005BDEu /* a fade's step down: done below its end (blt), BN6's 0x08006366 at it (ble): a frame less */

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

/* MegaMan in the field, his colours in the order of BN6's (BN6_LOOK_FIELD_PALS; docs/rom/bn4.md, MegaMan in the field): the
 * frames of him in the air the jack-in takes (src/director/jack_in_diver.c) */
#define BN4_OW_MEGAMAN    0x40        /* sprite list 6 */
#define BN4_OW_ANIM_FALLS 0x3A        /* ... head over heels: tucked, stretched out, kicking (3 frames, 8 long, looping) */
#define BN4_OW_ANIM_LEAPS 0x48        /* ... + 0-3, in mid-leap, arms flung wide, four ways (1 frame) */
#define BN4_OW_ANIM_HOPS  0x6E        /* ... a hop toward the eye: off the ground, arms out (2 frames) */

#endif
