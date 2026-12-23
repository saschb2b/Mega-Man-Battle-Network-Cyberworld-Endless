/* The games BN6 Cybeast Gregar (USA) plays on the overworld, part of
 * bn6.h's addresses: the EvilSpirits with their SoulWeapons, the Judge
 * Tree's law, and the classes of ChargeMan, ElecMan, EraseMan and SlashMan
 * (docs/rom/field-games.md). Each is a call in a map's enter script, a call
 * its continuous script makes every frame, and map objects of its own.
 * Nothing in a run uses them yet: docs/multirom/doodads.md has what else
 * stands unused, docs/game/field-games.md what they could become. A routine
 * is written as the map scripts hold it, its Thumb bit set. */
#ifndef CW_BN6_FIELD_GAMES_H
#define CW_BN6_FIELD_GAMES_H

/* The map script commands that start them (BN6_MS_INIT_EFFECT is the third, bn6_map.h) */
#define BN6_MS_CALL           0x25        /* map script: a routine (u32) called with a word (u32) */
#define BN6_MS_CUTSCENE       0x26        /* map script: a cutscene (u32) started with a word (u32) */

/* EvilSpirits and SoulWeapons: eight floors, Central Area 1-3, Seaside Area 1-3, the Underground's two */
#define BN6_SPIRITS_ENTER     0x08143A39u /* BN6_MS_CALL in a floor's enter script: its spirits, its weapons, their palette and song 0x21 */
#define BN6_SPIRITS_CHECK     0x08143B41u /* BN6_MS_CALL in its continuous script: starts the scenes a strike asks for */
#define BN6_SPIRITS_MAPS      0x08143C20u /* the eight floors, a map's group and number each, 0 ends: another map's pair here makes that map one */
#define BN6_SPIRITS_LISTS     0x08143834u /* a pointer a floor to its spirits, 4 bytes each: tile x and y (world / 32 + 128), facing, level; 00 00 FF FF ends */
#define BN6_SPIRITS_COUNTS    0x08143CC4u /* spirits a floor, a byte each: 7, 11, 12, 13, 14, 16, 20, 20 */
#define BN6_SPIRITS_USES      0x081437BCu /* strikes a floor, 4 bytes each: knife, sword, axe, gun */
#define BN6_SPIRITS_BITE      0x08143748u /* HP a survivor beside MegaMan takes, a byte by its level: 0, 10 red, 20 yellow, 30 blue */
#define BN6_SPIRITS_KNIFE     0x08143F54u /* the tiles a strike takes: rows of x and y (signed bytes) for the facings 0-3, 7F ends; the knife's one ahead */
#define BN6_SPIRITS_SWORD     0x08143F64u /* the sword's rows: the two ahead */
#define BN6_SPIRITS_AXE       0x08143F7Cu /* the axe's: the three across, a tile ahead */
#define BN6_SPIRITS_GUN       0x08143F9Cu /* the gun's: the one three ahead */
#define BN6_SPIRITS_STATE     0x02000780u /* the game's state: */
#define BN6_SPIRITS_WEAPON    (BN6_SPIRITS_STATE + 0x0B) /* u8: the weapon aimed, 0 knife, 1 sword, 2 axe, 3 gun */
#define BN6_SPIRITS_LEFT      (BN6_SPIRITS_STATE + 0x0E) /* u8: spirits still standing */
#define BN6_SPIRITS_USES_LEFT (BN6_SPIRITS_STATE + 0x10) /* u8 a weapon, four: strikes left */
#define BN6_SPIRITS_AIMED     (BN6_SPIRITS_STATE + 0x18) /* the tiles under the aim, x and y a byte each */
#define BN6_SPIRITS_NOW       0x02006670u /* the spirits as they stand, 8 bytes each: +2 level, +3 facing, +4 tile */
#define BN6_FLAG_SPIRIT_GONE  0x0750      /* + 20 a floor + the spirit's place in its list */
#define BN6_FLAG_SPIRITS_NEW  0x0740      /* set before a floor is entered: its list is read afresh */
#define BN6_FLAG_SPIRITS_UP   0x07F0      /* + the floor: its spirits are out; clear, BN6_SPIRITS_ENTER leaves the map alone */

/* The Judge Tree's law: a floor tile stepped off turns to grass, a step on grass is a crime */
#define BN6_LAW_ENTER         0x0808E011u /* BN6_MS_CALL in a room's enter script: its rules begun afresh */
#define BN6_LAW_RETURN        0x0808E07Du /* ... on the way back into a room: its grass drawn again */
#define BN6_LAW_CHECK         0x0808E0B5u /* BN6_MS_CALL in its continuous script: the step just made */
#define BN6_LAW_STATE         0x02000B40u /* the law's state: */
#define BN6_LAW_STEP          (BN6_LAW_STATE + 0x04) /* u8: what the last step was, 0 none, 1 new grass, 2 a crime */
#define BN6_LAW_CRIMES        (BN6_LAW_STATE + 0x06) /* u8: crimes counted, read out at the trial */
#define BN6_LAW_GRASS         (BN6_LAW_STATE + 0x20) /* the tiles gone to grass, a bit each: 30 rows of 32 */

/* ChargeMan's class: the train (BN6_MS_CUTSCENE; three tracks, UP and DOWN; A held 80 frames and let go rams a boulder) */
#define BN6_TRAIN_UNDERNET    0x080940F4u /* the departure from Undernet 2, the whole ride with it */
#define BN6_TRAIN_SKY         0x08094298u /* the departure from Sky Area 2 */
#define BN6_TRAIN_CENTRAL     0x0809443Cu /* the departure from Central Area 3 */
#define BN6_TRAIN_FAILED      0x08094684u /* back at the station once four passengers are angry */
#define BN6_TRAIN_TRACK       0x02011816u /* u8: the engine's track, 0 the upper, 1 the middle it starts on, 2 the lower */
#define BN6_TRAIN_ANGRY       0x02011817u /* u8: angry passengers, one more for each left behind and each boulder struck without a charge; 4 stops the ride */

/* ElecMan's class: the dark, a circle of light round MegaMan */
#define BN6_BLACKOUT_ENTER    0x08144BE1u /* BN6_MS_CALL in Sky Area 1's and 2's enter scripts: the class' cyberbatteries and patrols */
#define BN6_BLACKOUT_CHECK    0x08144CC1u /* ... and in their continuous scripts */
#define BN6_BLACKOUT_FRAME    0x0804DAE5u /* the dark alone, as the map's effect: BN6_MS_INIT_EFFECT's frame routine */
#define BN6_BLACKOUT_END      0x0804DB01u /* ... and its end routine */
#define BN6_BLACKOUT_LIGHT    0x02001018u /* u8: how wide the light is, 1 to 5, drawn anew as it changes */
#define BN6_BLACKOUT_BATTERIES 0x0814484Cu /* a pointer an area to its cyberbatteries (list 7's 0x74), 8 bytes each, FF ends: 3 and 5 */
#define BN6_BLACKOUT_PATROLS  0x0814485Cu /* a pointer an area to its patrols' pointers, 0 ends: 11 and 10 HeelNavis */

/* EraseMan's class: HeelNavis that look about, and fight whom they see */
#define BN6_GAZE_ENTER        0x0814579Du /* BN6_MS_CALL in Undernet 1's and 2's enter scripts */
#define BN6_GAZE_CHECK        0x0814585Du /* ... in their continuous scripts, the first of two */
#define BN6_GAZE_SEEN         0x081458F1u /* ... the second */
#define BN6_GAZE_OBJECT       0x24        /* the map-object handler that sweeps a tile's bracket about its HeelNavi */

/* SlashMan's class: a vegetable cut by the keys on the band, before the time is up */
#define BN6_COOK_ENTER        0x08144415u /* BN6_MS_CALL in the enter scripts of Green Area 1 and 2 and of the comp 8C:10 */
#define BN6_COOK_PLACES       0x0814433Cu /* a pointer a map (8C:10, 92:0, 92:1) to its vegetables (list 7's 0x5B), 8 bytes each, FF ends: 3, 4 and 5 */
#define BN6_COOK_TIMES        0x08144354u /* a pointer a map to three counts of frames (u32): what the clock starts from, then two under it */

#endif
