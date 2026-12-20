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


#define BN4_HAWKCUT_CHIP_OBJECT        0x080E95E0u /* HawkCut, fourth kind 0x68, support routine 0x39 */
#define BN4_HAWKCUT_CHIP_NAVI          0x080C8A28u /* HawkCut, first kind 0x44, to 0x080C8CC4 */
#define BN4_HAWKCUT_CHIP_SPAWN         0x080C8C9Eu /* HawkCut's spawner */
#define BN4_NUMBRBL_CHIP_OBJECT        0x080E970Cu /* NumbrBl, fourth kind 0x69, support routine 0x3A */
#define BN4_NUMBRBL_CHIP_NAVI          0x080C8CC4u /* NumbrBl, first kind 0x45, to 0x080C8EC0 */
#define BN4_NUMBRBL_CHIP_SPAWN         0x080C8E98u /* NumbrBl's spawner */
#define BN4_WINDMAN_CHIP_OBJECT        0x080E6E68u /* WindMan, fourth kind 0x46, support routine 0x21 */
#define BN4_WINDMAN_CHIP_NAVI          0x080C3DA8u /* WindMan, first kind 0x34, to 0x080C3FB4 */
#define BN4_WINDMAN_CHIP_SPAWN         0x080C3F8Eu /* WindMan's spawner */
#define BN4_SEARCHMAN_CHIP_NAVI        0x080C355Cu /* SearchMan, first kind 0x31, to 0x080C37F4 */
#define BN4_SEARCHMAN_CHIP_SPAWN       0x080C37D4u /* SearchMan's spawner in MetalMan's table */
#define BN4_FIREMAN_CHIP_OBJECT        0x080E30BCu /* FireMan, fourth kind 0x0F, support routine 0x04 */
#define BN4_FIREMAN_CHIP_NAVI          0x080B92A2u /* FireMan, first kind 0x12, to 0x080B94E4 */
#define BN4_FIREMAN_CHIP_SPAWN         0x080B9482u /* FireMan's spawner */
#define BN4_THUNDERMAN_CHIP_NAVI       0x080C5920u /* ThunderMan, first kind 0x37, to 0x080C5B84 */
#define BN4_THUNDERMAN_CHIP_SPAWN      0x080C5B64u /* ThunderMan's spawner in MetalMan's table */
#define BN4_JUNKMAN_CHIP_NAVI          0x080C95E8u /* JunkMan, first kind 0x48, to 0x080C980C */
#define BN4_JUNKMAN_CHIP_SPAWN         0x080C97EEu /* JunkMan's spawner in MetalMan's table */
#define BN4_AQUAMAN_CHIP_OBJECT        0x080E3958u /* AquaMan, fourth kind 0x16, support routine 0x07 */
#define BN4_AQUAMAN_CHIP_NAVI          0x080BAF88u /* AquaMan, first kind 0x1A, to 0x080BB158 */
#define BN4_AQUAMAN_CHIP_SPAWN         0x080BB132u /* AquaMan's spawner */
#define BN4_WOODMAN_CHIP_OBJECT        0x080E9DDCu /* WoodMan, fourth kind 0x70, support routine 0x3F */
#define BN4_WOODMAN_CHIP_NAVI          0x080C980Cu /* WoodMan, first kind 0x49, to 0x080C9AEC */
#define BN4_WOODMAN_CHIP_SPAWN         0x080C9A70u /* WoodMan's spawner */
#define BN4_TOPMAN_CHIP_OBJECT         0x080E2B54u /* TopMan, fourth kind 0x0B, support routine 0x01 */
#define BN4_TOPMAN_CHIP_NAVI           0x080B8520u /* TopMan, first kind 0x0E, to 0x080B87AC */
#define BN4_TOPMAN_CHIP_SPAWN          0x080B8748u /* TopMan's spawner */
#define BN4_BURNERMAN_CHIP_OBJECT      0x080E3AE8u /* BurnerMan, fourth kind 0x18, support routine 0x08 */
#define BN4_BURNERMAN_CHIP_NAVI        0x080BE168u /* BurnerMan, first kind 0x23, to 0x080BE34C */
#define BN4_BURNERMAN_CHIP_SPAWN       0x080BE328u /* BurnerMan's spawner */
#define BN4_SPARKMAN_CHIP_OBJECT       0x080E2FECu /* SparkMan, fourth kind 0x0E, support routine 0x03 */
#define BN4_SPARKMAN_CHIP_NAVI         0x080B89C0u /* SparkMan, first kind 0x10, to 0x080B8BB8 */
#define BN4_SPARKMAN_CHIP_SPAWN        0x080B8B94u /* SparkMan's spawner */
#define BN4_CHIP_MOVEMENT              0x0800AE10u /* WindMan checks movement here */
#define BN4_OBSTACLE_THROW             0x0800B2C2u /* throw a field object towards r2,r3 with power r6 */
#define BN4_BLIND_MARK_TABLE           0x080E22C0u /* blindness marker animation table */
#define BN4_BLIND_MARK_SPRITE          0x083DBF10u /* blindness marker sprite */
#define BN4_SPARKMAN_FLASH             0x080E2B38u /* SparkMan calls this to spawn the fourth kind’s 0x0A */
#define BN4_OBSTACLE_WAIT              0x0800B3E8u /* wait for the thrown obstacles in JunkMan’s chip */

#define BN4_POPUP_OBJECT      0x080E6470u /* support 0x1E, fourth kind 0x3D */
#define BN4_POPUP_BODY        0x080CCF5Cu /* first kind 0x5D */
#define BN4_POPUP_SPAWN       0x080CD14Eu /* its spawner, r4 1 for the hide sequence */
#define BN4_POPUP_TIME        0x080CD130u /* 240 twice, to BN4_HIDE */
#define BN4_BODY_SPRITE       0x0800B90Au /* list and number by Navi and form */
#define BN4_BODY_PALETTE      0x0800BFFEu /* the player's palette */
#define BN4_BODY_DECORATE     0x0800B812u /* attach its decoration and store it at r7 */
#define BN4_BODY_REMOVE       0x0800B5DAu /* release the decoration if there is one */
#define BN4_BODY_HIDE         0x080E2D56u /* hide its owner */
#define BN4_BODY_RESTORE      0x080E2DCCu /* restore its owner */

#define BN4_BLAKWEAP_OBJECT 0x080EABFCu /* support 0x4B, fourth kind 0x7E */
#define BN4_BLAKWEAP_BODY   0x080CC93Cu /* temporary body, first kind 0x5A */
#define BN4_BLAKWEAP_SPAWN  0x080CCA9Cu /* that body's spawner */
#define BN4_BLAKWEAP_STATS  0x080CCA60u /* writes to the side's NaviStats at +0x0E, +0x2B, +7 and +6 */
#define BN4_BODY_ALT_PALETTE 0x0800B990u /* its flash's second palette, BN4_NAVI_PALETTE_NUMBERS indexed by Navi */
#define BN4_AUTO_ATTACK     0x080222B4u /* automated attack chooser, reads NaviStats +0x2B at 0x080222D6 */

#define BN4_SEARCHMAN_SIGHT_INIT       0x080E6B9Au /* sight, fourth kind 0x43, 300 ticks at +0x22 */
#define BN4_SEARCHMAN_SIGHT_MOVE       0x080E6C1Au /* step from the front row, delay by grade */
#define BN4_SEARCHMAN_SIGHT_DELAY      0x080E6C80u /* wait 6 ticks, or 4 for SP and DS */
#define BN4_SEARCHMAN_SIGHT_TARGET     0x080E6D22u /* chosen panel to SearchMan's +0x14 and +0x15 */
#define BN4_SEARCHMAN_SHOTS            0x080C36E8u /* five shots at the sight's panel */
#endif
