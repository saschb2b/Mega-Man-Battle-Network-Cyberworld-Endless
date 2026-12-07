/* Battle Network 5: Team Colonel (USA): DarkMegaMan, mission 4's Darkloid,
 * a MegaMan of the player's kind (docs/multirom/navis.md, DarkMegaMan;
 * docs/rom/navis.md, DarkMegaMan in BN6's engine). His recipe's addresses
 * are tools/xdarkmega.py's; these the C reads of him. */
#ifndef CW_BN5_DARKMEGA_H
#define CW_BN5_DARKMEGA_H

#define BN5_DARKMEGA_V1   0x18F        /* his id of mission 4's board: version 0 (the ids table, BN5_ENEMY_IDS: type 2, AI 23) */
#define BN5_DARKMEGA_SP   0x190        /* ... version 3 (0x18E a second id of version 0 no battle names) */
#define BN5_DARKMEGA_HP   0x080F1EC6u  /* his HP by version, a byte each (x 100: 800 V1-V3, 2000 the SP's), read by his set-up
                                          (0x080F218E: sub_800FE28, by AIData +0x16) into his side's NaviStats +0x3E, +0x40, +0x42 */
#define BN5_DARKMEGA_HP_STEP 100

#endif
