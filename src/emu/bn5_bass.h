/* BN5's Bass (AI 19, ids 0x16D-0x172: V1, V2, V3, SP, DS, BassXX) moved into
 * BN6's engine (docs/multirom/navis.md, Bass; docs/rom/navis.md, BN5's Bass):
 * what his moved code's proof rests on beyond the generator's own reads,
 * named for the differential's rules (tests/xdiff/legit) and the generator's
 * (tools/xnavirecipe.py, tools/bn5_navi_twins.py). None of it run: the recipe
 * (src/emu/xnavi_bn5.c) copies the code. */
#ifndef CW_BN5_BASS_H
#define CW_BN5_BASS_H

/* The body and its cape share the same battle sprite (docs/rom/navis.md). */
enum { BN5_BASS_SPRITE = 0x13, BN5_BASS_CAPE = 16 };

#define BN5_BASS_INIT         0x08101F30u /* his spawn's end (table 7): spawns his cape, then, his version 5 (BassXX) alone, a
                                             barrier of kind 0xA (0x080174D2, BN6_BARRIER_SET's twin) and his aura */
#define BN5_BASS_CAPE_WORD    0x08101F60u /* the word his init loads into r4 for his cape's spawn (0x080C399E: the first kind's
                                             0x57): list 2's 0x13, his battle sprite (+4 list x 4, +5 number), animation 0, 0x10 */
#define BN5_BASS_CAPE_LOAD    0x080C38ACu /* the cape's init's load of the sprite its spawn handed it ([r5+4], [r5+5]) */
#define BN5_BASS_SHADOWS      0x080C0418u /* the first kind's 0x29 spawned, his afterimages as he appears (four, from his states
                                             0x081025BA-0x081025E0); its init loads list 2's 0x13 (movs r2,#0x13 at 0x080C032A) */
#define BN5_BASS_SPRITE_TABLE 0x080D6B34u /* the third kind's 0x82's sprites, four bytes an entry (list x 4, number, animation, a
                                             byte) by its kind (0x080D6B04): 5:0x8, 5:0x19, 2:0x13, 2:0x13 */
#define BN5_BASS_RING_EFFECTS 0x08102E88u /* two effects by his ring's kind (AttackVars +0xD, 0 or 1; 0x08102E4E), 0x69 and 0x6A,
                                             his own battle sprite's animations 0x22 and 0x23; the hit words beside, 0x08102E80 */
#define BN5_BASS_AFTERIMAGE   0x080D48C8u /* the third kind's 0x73's spawn of the swords' afterimage (BN5_AFTERIMAGE_SPAWN): its
                                             word list 4's 0x4F (movs r1,#0x4F at 0x080D48B6, adds r4,#0x10 at 0x080D48BC), BN6's
                                             4:0x0D of the same bytes */
#define BN5_BASS_SPAWN_73     0x080D4738u /* the third kind's 0x73 spawned at a panel (r6 its +0x2C), from 0x08102806: BN6's twin
                                             (0x080DEE04) spawns its own 0xC1, so BN5's body is copied (tools/bn5_navi_twins.py) */
#define BN5_BASS_BARRIER_END  0x08102EA4u /* his barrier's HP zeroed: strh at the collision data's +0x1C (BN6's +0x1A) */

#endif
