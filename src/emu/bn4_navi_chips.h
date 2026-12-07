/* bn4_navi_chips.h: BN4's Navi chips: their objects, Navis and spawners, GutsMan's, GutPnch's, RollAro's and ColdMan's, part of bn4_chips.h's addresses (it includes this). */
#ifndef CW_BN4_NAVI_CHIPS_H
#define CW_BN4_NAVI_CHIPS_H

/* A Navi chip (docs/rom/bn4.md, Its Navi chips): its routine there spawns a fourth-kind object of the Navi's own, BN6's
 * one Navi chip object's twin state for state (BN6_CHIP_NAVI_OBJECT), which steps MegaMan out, spawns the Navi as his chip
 * shows him (a first-kind type of his own, not the type he fights as), waits for his word and steps MegaMan in */
#define BN4_CHIP_NAVI_STEP    0x080E2D26u /* MegaMan stepped out (r1 1) or in (r1 0): r0 his side; the fourth kind's 0x0C (0x080E2C24),
                                             BN6_CHIP_NAVI_STEP's part */
#define BN4_REGION_SPAWN_FROZEN 0x080CD81Eu /* a collision region spawned (0x080CD7E2) and its +0 given bit 0x10 (BN6_REGION_SPAWN_FROZEN) */
#define BN4_GUTSMAN_CHIP_OBJECT 0x080E31E8u /* GutsMan's chip's object (the fourth kind's 0x10; its routine BN4_CHIP_ROUTINES' 5, 0x080E3304) */
#define BN4_GUTSMAN_CHIP_NAVI 0x080B999Cu /* ... and the chip's GutsMan (the first kind's 0x14): he appears (sound 0xB0), strikes the
                                             ground at frame 20 of 90 (his shockwave's spawner, 0x080D0894: the third kind's 0x0B, the
                                             Navi's own; kind 1, or 2 for his SP and DS by his +4) and a hit before him, and is gone */
#define BN4_GUTSMAN_CHIP_SPAWN 0x080B9B1Cu /* ... his spawner: r0, r1 his panel, r2 his element, r5 his user, r6 his power, r7 the byte he
                                             sets to 1 and clears when he is done */
/* GutPnch1-3 (its chips 154-156, support subfamily 0x36): a Navi chip by its shape, moved as a unit of kind navi */
#define BN4_GUTPNCH_OBJECT    0x080E90CCu /* its object (the fourth kind's 0x64; its routine BN4_CHIP_ROUTINES' 0x36, 0x080E91DC): GutsMan's
                                             chip's object state for state, but that it hands its Navi the parameters whole and plays
                                             BN4_GUTPNCH_IN_SOUND as it steps MegaMan in */
#define BN4_GUTPNCH_IN_SOUND  0x080E91BCu /* ... movs r0,#0xb0 in its last state, after its step: a sound BN6's Navi object has none of */
#define BN4_GUTPNCH_NAVI      0x080C83F8u /* ... and the chip's Navi (the first kind's 0x42, to 0x080C85E8): GutsMan's sprite and palette, he
                                             appears (sound 0xB0), punches the panel ahead at frame 0xC of his state (sound 0xA4;
                                             BN4_REGION_SPAWN_FROZEN, its bits BN4_GUTPNCH_BITS) and is gone */
#define BN4_GUTPNCH_BITS      0x080C855Au /* ... movs r7,#0x21: the punch's bits, struck and pushed (BN4_STRUCK_PUSHED) */
#define BN4_GUTPNCH_SPAWN     0x080C85C2u /* ... his spawner, GutsMan's chip's shape (BN4_GUTSMAN_CHIP_SPAWN) */
/* RollAro1-3 (its chips 151-153, support subfamily 0x35): a Navi chip by its shape, moved as a unit of kind navi */
#define BN4_ROLLARO_OBJECT    0x080E8FA0u /* its object (the fourth kind's 0x63; its routine BN4_CHIP_ROUTINES' 0x35): GutPnch's object without its
                                             sound, and it hands its Navi his side in r3 (ldrb r3,[r5,#0x16] at 0x080E9048) */
#define BN4_ROLLARO_NAVI      0x080C8120u /* ... and the chip's Navi (the first kind's 0x41, to 0x080C83F8): Roll's sprite, she appears (sound
                                             0xB0) and looses an arrow down her row (BN4_ROLLARO_ARROW; sound 0x132) and is gone */
#define BN4_ROLLARO_ARROW     0x080C82CEu /* ... her arrow's spawn (bl 0x080CE80E: kind 0xF, height 0x24, her power), given the bit that runs
                                             it while time is frozen (0x10 into its +0, 0x080C82D4) */
#define BN4_ROLLARO_SPAWN     0x080C83D4u /* ... her spawner: r0, r1 her panel (stored twice), r3 her side, r6 her power, r7 the byte she sets
                                             to 1 and clears when she is done; no element, no parent */
/* ColdMan (its chip 266, support subfamily 0x49): a Navi chip, moved as a unit of kind navi whose object's waits are the unit's */
/* MetalMan's Navi chips (MetalMan, MetlMnSP: BN4's 245 and 246; docs/multirom/bn4-chips.md, MetalMan is the fifth) */
#define BN4_METALMAN_CHIP_OBJECT 0x080E6A18u /* its object (the fourth kind's 0x42, to 0x080E6B44; its routine BN4_CHIP_ROUTINES' 0x3C,
                                              * 0x080E6B22), six of BN4's Navis' by its table of spawners at the chips' third
                                              * parameter: BN6's Navi object's states 0 and 4, its state 8 BN6's 0xC (no wait before) */
#define BN4_METALMAN_CHIP_NAVI 0x080C7D44u /* ... the chip's Navi (the first kind's 0x40, to 0x080C8120): his init takes his side's AI
                                              * data (0x0800C09A), whose keys aim his fist; his fist lands with the panel crack
                                              * 0x08009C4C (sound 0xA2) */
#define BN4_METALMAN_CHIP_SPAWN 0x080C8102u /* ... his spawner: his panel a halfword (strh r2,[r0,#0x12]), his side from r3, his word's
                                              * address at his +0x64 */
#define BN4_SIDE_AI       0x0800BFF4u /* a side's AI data (r0 the side): 0x02035B20 + 0xC0 x side (BN6's 0x08010022: its player's +0x58) */
#define BN4_PANEL_SMASH   0x08009C4Cu /* a panel broken where it stands free, else cracked, 1 back either way (BN6's 0x0800CA8C) */
#define BN4_COLDMAN_CHIP_OBJECT 0x080EAA88u /* its object (the fourth kind's 0x7B, to 0x080EAB58; its routine BN4_CHIP_ROUTINES' 0x49,
                                             0x080EAB36): one state of three steps (+0xB), MegaMan stepped out and 0x0A frames, the
                                             Navi called and his word waited for, 0x14 frames and MegaMan stepped in as it ends */
#define BN4_COLDMAN_CHIP_NAVI 0x080CC04Cu /* ... and the chip's Navi (the first kind's 0x56, to 0x080CC3D8): ColdMan's sprite (unpacked by
                                             BN4_SPRITE_UNPACK first), he appears (sound 0xB0), kicks every obstacle on the field whose
                                             panel behind is free (BN4_OBSTACLE_KICKED; sound 0xAA where there are more than one), or
                                             sets an ice cube down before him (BN4_COLDMAN_CHIP_CUBE) and kicks it (sound 0x150, bits
                                             0x21, BN4_REGION_SPAWN_FROZEN), and is gone */
#define BN4_COLDMAN_CHIP_SPAWN 0x080CC2C0u /* ... his spawner: GutsMan's chip's shape (BN4_GUTSMAN_CHIP_SPAWN) but no parent, the word's
                                             address at his +0x4C and the word set with a str (a u32 where BN6's object has a byte) */
#define BN4_COLDMAN_CHIP_CUBE 0x080E13FCu /* ... his ice cube (the third kind's 0xA3, to 0x080E15C8; its spawner 0x080E159C, sound 0xAA as it is
                                             set down): it slides down the row (+0x40 a frame) once a hit leaves bits of 0xFC in its
                                             collision's +0xD (BN4_COLL_HIT_BITS), and breaks where an alliance's hit takes it (0x0C800000
                                             of its +0x54) or it meets a panel it may not cross, sound 0xA3. BN6's own third kind 0xA3
                                             (0x080DB0BC) is the same cube but its look, sounds, an effect and its mask (0x3C of +0xF) */
#define BN4_SPRITE_UNPACK     0x08002BA6u /* r0 an enemy id: its battle sprite, where it is packed (LZ77), unpacked into a cache of eight
                                             slots before it is drawn (1 where it was); BN6 keeps no such cache */
#define BN4_OBSTACLE_KICKED   0x0800B44Cu /* r0 an obstacle, r1 1 where the panel behind it is free: the kicker's (r5's) side and power given
                                             it where r1 is set, and 0x2000, or with r1 0x4000, ORed into its collision's BN4_COLL_STRUCK
                                             (BN6_OBSTACLE_KICKED, 0x1000 and 0x2000 there) */

#endif
