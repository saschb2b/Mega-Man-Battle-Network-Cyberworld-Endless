/* Battle Network 4: Red Sun (USA)'s Navis moved past bn4_navis.h's room (a header of 400 lines at most): their routines and
 * the engine's they call (docs/rom/bn4.md; docs/multirom/bn4-navis.md), included by bn4_navis.h. */
#ifndef CW_BN4_NAVIS_MORE_H
#define CW_BN4_NAVIS_MORE_H

#define BN4_OW_KENDOMAN   0x60 /* his overworld sprite in list 6 (named as he joined the proved, as TopMan) */
/* KendoMan, the fifteenth (tools/xnavirecipe_bn4.py; docs/multirom/bn4-navis.md, KendoMan built) */
#define BN4_KENDOMAN      0x080C1B54u /* his type's routine: jump table 0x080C1B6C, state table 0x080C1BE4 (own 3, 5 and 6-13) */
#define BN4_PLAYER_FLAGS_OF 0x0800C1D6u /* r0 & side r1's player's AI flags (state +0x44, AI +0x4C; BN6's 0x08010300: +0x80, +0x48) */
#define BN4_AI_CHIP_IN_USE 0x40       /* ... a chip in use: MegaMan's chip state sets it (0x080EECD6), clears it (0x080EEB96) */
#define BN4_KENDOMAN_BANNER 0x61      /* the fourth kind's banner attack (0x080E8D14): time stopped, name 379, two statues (0x62) */
#define BN4_CHIP_KENDO    0x17B       /* KendoMan's attack's name, an entry of BN4's chip names past its chips (379) */
#define BN4_FADE_DOWN     0x08005BDEu /* a fade's step down: done below its end (blt), BN6's 0x08006366 at it (ble): a frame less */

#endif
