/* bn6_chip_navi.h: BN6's one Navi chip object: its states, the words that name them, its fields and MegaMan's step out and in, part of bn6_chips.h's addresses (it includes this). */
#ifndef CW_BN6_CHIP_NAVI_H
#define CW_BN6_CHIP_NAVI_H

#define BN6_CHIP_NAVI_OBJECT  0x080E2B28u /* the Navi chips' object (the fourth kind's BN6_T4_CHIP_NAVI), one for every Navi chip: its own states
                                             (its +0xA: 0 MegaMan stepped out by BN6_CHIP_NAVI_STEP and 0x1E frames, 4 the chip's routine of
                                             BN6_NAVI_ROUTINES called and its +0x18 waited for, 8 0x1E frames, 0xC MegaMan stepped in and
                                             0x1E frames), to: */
#define BN6_CHIP_NAVI_SPAWN   0x080E2C6Cu /* ... its spawner (r3 the subfamily; for subfamily 0, Roll's, the other side's trap tested first for AntiRecv, 0x080E2C6E-0x080E2C82) */
#define BN6_T4_CHIP_NAVI      0x10        /* ... its type */
#define BN6_CHIP_NAVI_OWN     0x0C        /* ... its step (+9) while its own states run (0x10 after them; 0, 4 and 8 its turn's wait and name) */
#define BN6_CHIP_NAVI_BUSY    0x18        /* ... its +0x18: the byte the Navi sets to 1 as he is spawned and clears when he is done (r7) */
#define BN6_CHIP_NAVI_SUB     0x19        /* ... its +0x19: the chip's subfamily, its routine of BN6_NAVI_ROUTINES (the spawn's r3, +0x3C) */
#define BN6_CHIP_NAVI_IN      0x080E2C38u /* ... its last state (+0xA 0xC): unless its subfamily is 0 or 0x17, MegaMan stepped in
                                             (BN6_CHIP_NAVI_STEP, at 0x080E2C4E), then 0x1E frames from BN6_CHIP_NAVI_IN_WAIT */
#define BN6_CHIP_NAVI_IN_REF  0x080E2B90u /* ... the word of its states' table (0x080E2B84, four) that names that state */
#define BN6_CHIP_NAVI_OUT     0x080E2B94u /* ... its first state (+0xA 0): MegaMan stepped out (unless its subfamily is 0x17) and 0x1E frames
                                             counted into +0x20, the next state set as the count goes under 0 */
#define BN6_CHIP_NAVI_OUT_REF 0x080E2B84u /* ... the first word of its states' table, which names that state */
#define BN6_CHIP_NAVI_AFTER   0x080E2C1Au /* ... its third (+0xA 8), after the Navi is done: 0x1E frames, then its last */
#define BN6_CHIP_NAVI_AFTER_REF 0x080E2B8Cu /* ... the third word of its states' table, which names that state */
#define BN6_CHIP_NAVI_SUB_WORD 0x3C       /* ... its +0x3C: the spawn's r3, the subfamily as a word, which its spawner copies to +0x19 */
#define BN6_CHIP_NAVI_IN_WAIT 0x080E2C52u /* ... the state after its step's call: movs r0,#0x1e into +0x20, its lr still pushed */
#define BN6_CHIP_NAVI_STEP    0x080E266Eu /* MegaMan stepped out (r1 1) or in (r1 0) for a Navi chip: r0 his object; the first kind's 0x2D
                                             (0x080C27C2), which knows his forms */

/* The DS Megas on Gregar's existing routines, docs/rom/chips-code.md */
#define BN6_OTENKO_ENTRY     0x080E8A14u
#define BN6_OTENKO_SPAWN     0x080DCB36u
#define BN6_OTENKO_BOOST     0x080DCA50u
#define BN6_OTENKO_SPRITE    0x080DCB60u /* struct1, Gregar points at list 3's placeholder */
#define BN6_OTENKO_LIFE      0x080DCB68u /* its timer, 1,800 ticks */
#define BN6_GUNDEL_INIT      0x080EEE54u /* GunDelEX startup, family 0x37 */
#define BN6_GUNDEL_SHOTS     0x080EEEF8u /* GunDelEX shot table, followed by its four durations */
#define BN6_GUNDEL_TIMES     0x080EEF08u /* GunDelEX durations, one byte each */

#define BN6_BODY_ADD          0x08011420u /* r0 the Navi, r1 the form, r2 1. Adds its decoration at +0x50 */
#define BN6_BODY_IDENTIFY     0x0800F29Cu /* the type and number by the player's +0x28 for BN6_BODY_REMOVE */
#define BN6_BODY_REMOVE       0x08011044u /* release the decoration by type and number */
#define BN6_BODY_STAT         0x08013774u /* r1 a stat of the side of r5, read as a byte */
#define BN6_CHIP_MOVEMENT              0x0800E6E8u /* WindMan checks movement here */
#define BN6_OBSTACLE_THROW             0x0800F6ACu /* throw a field object towards r2,r3 with power r6 */
#define BN6_BLIND_MARK_TABLE           0x080E1C28u /* blindness marker animation table */
#define BN6_BLIND_MARK_SPRITE          0x083AB724u /* blindness marker sprite */
#define BN6_BODY_SPRITE       0x0800FC9Eu /* list and number by Navi and form */
#define BN6_BODY_HIDE         0x080E268Eu /* hide the body’s owner */
#define BN6_BODY_RESTORE      0x080E2718u /* show its owner again */
#define BN6_HP_BUG_PERIODS_REF 0x080102A0u /* the HP bug's ldr r1 at 0x0801024C */
#define BN6_HP_BUG_PERIODS     0x080102A4u /* eight frame counts indexed by NaviStats +0x18 */
#define BN6_BODY_ALT_PALETTE 0x0800FD44u /* its flash's second palette by Navi, 1 for MegaMan */
#endif
