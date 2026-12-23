/* Battle Network 4: Red Sun (USA)'s map objects, and the mirror that is one of
 * them (docs/rom/bn4.md, The map objects). Read for docs/multirom/doodads.md:
 * nothing of a run uses them yet. Apart from bn4.h, which includes
 * bn4_tournament.h, which includes this. */
#ifndef CW_BN4_OBJECTS_H
#define CW_BN4_OBJECTS_H

#define BN4_SPRITES_7     0x08027E80u /* sprite list 7, the map objects' (110), a pointer each, bit 31 LZ77 */
#define BN4_OW_OBJECTS    0x080AE050u /* handler 0's objects, 12 bytes an id (74): sprite list x 4, sprite, animation, +10 the flag that shows it */
#define BN4_OW_OBJECTS_6  0x080AEA00u /* handler 6's, 16 bytes an id (74), the flag at +8 */
#define BN4_SPAWNERS_TOWN 0x08029CACu /* a routine a map group from 0, its first literal a list a map of 20-byte records (type, handler, x, y, z, id) */
#define BN4_SPAWNERS_NET  0x08029E68u /* ... from group 0x80 */

/* The Mirror of the Heart (94:7, sprite 0x69) */
#define BN4_MIRROR_TALK   0x08777E08u /* its text (LZ77): what it says, twelve readings of a heart, the question, a Yes and a No */
#define BN4_MIRROR_SCENE  0x0809D638u /* the cutscene its map script (0x08083465) starts once a Yes has set BN4_FLAG_MIRROR */
#define BN4_MIRROR_BATTLE 0xAF        /* the story battle in it, an index into BN4_STORY_BATTLES: one foe of kind 4 */
#define BN4_FLAG_MIRROR   0x0C1A      /* "Will you confront the darkness?" answered Yes */

#endif
