/* Battle Network 4: Red Sun (USA)'s Navis of the other build moved last, ColdMan, LaserMan and KendoMan (docs/rom/bn4.md,
 * ColdMan derived, LaserMan derived, KendoMan derived; docs/multirom/bn4-navis.md), apart from bn4_navis.h, which includes
 * it: the attack-name banner they share (BN4_CHIP_BANNER*), ColdMan's ice cube, LaserMan's calls before his pre-step and his
 * Holes, KendoMan's read of a player's flags. */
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
/* KendoMan, the seventeenth (tools/xnavirecipe_bn4.py; docs/multirom/bn4-navis.md, KendoMan built) */
#define BN4_KENDOMAN      0x080C1B54u /* his type's routine: jump table 0x080C1B6C, state table 0x080C1BE4 (own 3, 5 and 6-13) */
#define BN4_PLAYER_FLAGS_OF 0x0800C1D6u /* r0 & side r1's player's AI flags (state +0x44, AI +0x4C; BN6's 0x08010300: +0x80, +0x48) */
#define BN4_AI_CHIP_IN_USE 0x40       /* ... a chip in use: MegaMan's chip state sets it (0x080EECD6), clears it (0x080EEB96) */
#define BN4_KENDOMAN_BANNER 0x61      /* the fourth kind's banner attack (0x080E8D14): time stopped, name 379, two statues (0x62) */
#define BN4_CHIP_KENDO    0x17B       /* KendoMan's attack's name, an entry of BN4's chip names past its chips (379) */
#define BN4_FADE_DOWN     0x08005BDEu /* a fade's step down: done below its end (blt), BN6's 0x08006366 at it (ble): a frame less */

#endif
