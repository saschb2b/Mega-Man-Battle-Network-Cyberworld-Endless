/* Battle Network 4: Red Sun (USA)'s Navis of the other build derived last (SparkMan, BurnerMan) and Bass, past BN4's
 * seats (docs/rom/bn4.md, SparkMan, BurnerMan and Bass derived; docs/multirom/bn4-navis.md), apart from bn4_navis.h, which
 * bn4.h includes before it. */
#ifndef CW_BN4_NAVIS_OTHER_H
#define CW_BN4_NAVIS_OTHER_H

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
