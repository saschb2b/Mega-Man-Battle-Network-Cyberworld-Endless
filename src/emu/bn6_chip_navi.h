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

#endif
