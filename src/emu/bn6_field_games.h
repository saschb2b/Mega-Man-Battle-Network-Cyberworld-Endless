/* The games BN6 Cybeast Gregar (USA) plays on the overworld, part of
 * bn6.h's addresses: the EvilSpirits with their SoulWeapons, the Judge
 * Tree's law, and the classes of ChargeMan, ElecMan, EraseMan and SlashMan
 * (docs/rom/field-games.md). Each is a call in a map's enter script, a call
 * its continuous script makes every frame, and map objects of its own.
 * EraseMan's lookouts, SlashMan's vegetables, Robot Control's fire and
 * ElecMan's blackout are on a run's layers (src/layer/lookouts.c,
 * kitchen.c, firestorm.c, blackout.c);
 * docs/game/field-games.md says what the others are for and
 * docs/multirom/doodads.md what else stands unused. A routine is written
 * as the map scripts hold it, its Thumb bit set. */
#ifndef CW_BN6_FIELD_GAMES_H
#define CW_BN6_FIELD_GAMES_H

/* The map script commands that start them (BN6_MS_INIT_EFFECT is the third, bn6_map.h) */
#define BN6_MS_CALL           0x25        /* map script: a routine (u32) called with a word (u32) */
#define BN6_MS_CUTSCENE       0x26        /* map script: a cutscene (u32) started with a word (u32) */
#define BN6_MS_SET_FLAG       0x1F        /* map script: 0xFF, an event flag (u16) set */
#define BN6_MS_CLEAR_FLAG     0x20        /* map script: 0xFF, an event flag (u16) cleared */
#define BN6_MS_UNLESS_FLAG    0x05        /* map script: 0xFF, an event flag (u16) that is clear: on from there (u32) */
#define BN6_MS_GOTO           0x01        /* map script: on from there (u32) */
#define BN6_MS_COUNTER        0x3B        /* map script: a counter over the map (u8: 0 the SoulWeapons', 1 Mr. Weather's rainbow), its state (BN6_SPIRITS_STATE) empty; kept from map to map and over a battle */
#define BN6_MS_COUNTER_OFF    0x3C        /* map script: ... and away, its state empty */
/* ... and a cutscene's, for a scene of ours in one's place (bn6f cutscene_script.inc) */
#define BN6_CS_END            0x00        /* cutscene: over */
#define BN6_CS_PAUSE          0x02        /* cutscene: 0xFF, frames (u8) */
#define BN6_CS_BOX_SHUT       0x04        /* cutscene: 0x80, held until the chat box is shut */
#define BN6_CS_FADED          0x07        /* cutscene: held until the fade is done */
#define BN6_CS_IF_FLAG        0x17        /* cutscene: 0xFF, an event flag (u16) that is set: on from there (u32) */
#define BN6_CS_FADE           0x27        /* cutscene: 0xFF, the fade (0x0C to black, 0x08 from it), its speed */
#define BN6_CS_SET_FLAG       0x29        /* cutscene: 0xFF, an event flag (u16) set */
#define BN6_CS_CLEAR_FLAG     0x2A        /* cutscene: 0xFF, an event flag (u16) cleared */
#define BN6_CS_SAY            0x3A        /* cutscene: 0xFF, a script (u8) of its text archive in the chat box */
#define BN6_CS_TEXTS          0x3E        /* cutscene: its text archive (u32) */
#define BN6_CS_PLAYER         0x3F        /* cutscene: MegaMan held (0) or let go (4), through the walls (0x1C) or not (0x18) */
#define BN6_CS_THINGS         0x49        /* cutscene: 0x40, the map objects its own calls stood are freed (BN6_GAZE_BLINK's burst, and the lookout with it) */
#define BN6_CS_OBJECTS        0x4A        /* cutscene: the map's NPCs away (5) or stood anew (3) */
#define BN6_CS_CALL           0x4B        /* cutscene: a routine (u32) called each frame until it returns 0 */
#define BN6_CS_SOUND          0x4D        /* cutscene: a sound (u16) */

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
#define BN6_FLAG_SPIRITS_ARMED 0x0686     /* + the floor: MegaMan has the SoulWeapons there, read with a fresh list, and their HUD */
#define BN6_FLAG_SPIRITS_ASKED 0x0742     /* A was pressed at nothing, 0x0743 a frame later: BN6_SPIRITS_CHECK opens the aim in the next one */
#define BN6_SPIRITS_OFFSETS   0x08143D80u /* two signed bytes a floor, x and y: added to a place in the world before it is counted in tiles */
#define BN6_SPIRITS_TALK      0x08143B38u /* a byte a floor: the talk L gives while they are out (GameState +0x15) */
#define BN6_SPIRITS_SCENE_AT  0x08143BE0u /* a strike's scene, 0x0808A6F0, as BN6_SPIRITS_CHECK names it: its texts, BN6_SPIRITS_AIM and, his HP gone, MegaMan back at the floor's start */
#define BN6_SPIRITS_AIM       0x0808A745u /* the scene's call (BN6_CS_CALL) from the aim to the last word: lines 0, 2 to 5, 7, 8, 0xC to 0xE and 0x11 of its texts */
#define BN6_SPIRITS_AIMS      0x0C        /* ... its step (BN6_CUTSCENE +0) while the aim is MegaMan's */
#define BN6_SPIRITS_LINES     0x12        /* the scripts it may ask for: 0 no strikes left, 2 + the weapon its question, 7 one is beaten, 8 a bite, 0xC all are gone, 0xD out of strikes, 0x11 the BugFrags the rest turned into */
#define BN6_SPIRITS_PANS      0x0808ABDCu /* a camera script a floor, played once all are gone: a look at the way they held */
#define BN6_SPIRITS_PAN_BACK  0x0808A626u /* ... the one that brings the camera back on MegaMan */
#define BN6_SPIRITS_LEAST_HP  0x0814417Eu /* movs r4, #0 in a bite (0x0814416E): MegaMan's HP where it takes more than he has */
#define BN6_SPIRITS_PAY       (BN6_CUTSCENE + 0x80) /* u32: the BugFrags line 0x11 gives, the strikes left; in the scene's own state from BN6_FLAG_SPIRITS_UP's clearing on, none said where it is 0 */
#define BN6_SPIRITS_SONG      0x21        /* the song BN6_SPIRITS_ENTER has the map play while they are out */
#define BN6_SPIRITS_WALLS     0x90        /* a wall's value + the spirit's place: off while event 0x1650 + the place is set, which BN6_SPIRITS_ENTER sets and clears for those that stand */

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

/* ElecMan's class: the dark, a circle of light round MegaMan, HeelNavis on
 * their rounds with a lantern in hand, cyberbatteries and floor switches */
#define BN6_BLACKOUT_ENTER    0x08144BE1u /* BN6_MS_CALL in Sky Area 1's and 2's enter scripts: the class' batteries, patrols and switches, random battles off, the dark on */
#define BN6_BLACKOUT_CHECK    0x08144CC1u /* ... and in their continuous scripts */
#define BN6_BLACKOUT_AFRESH   0x08144C10u /* ... its bl to the patrols put back at their starts, those beaten too, as MegaMan comes from another map */
#define BN6_BLACKOUT_FRAME    0x0804DAE5u /* the dark alone, as the map's effect: BN6_MS_INIT_EFFECT's frame routine */
#define BN6_BLACKOUT_END      0x0804DB01u /* ... and its end routine */
#define BN6_BLACKOUT_ON       0x08144F02u /* the class's own call for it, by the enter call and as a switch is let go, */
#define BN6_BLACKOUT_OFF      0x08144F1Eu /* ... and the lights on again, as one is stepped on: push first, each */
#define BN6_BLACKOUT_LIGHT    0x02001018u /* u8: how wide the light is, 1 to 5, drawn anew as it changes */
#define BN6_BLACKOUT_HUD      3           /* BN6_COOK_KIND while the class runs: its HUD in the top right corner, a bulb and a cell for each size of the light (0x08144FCC), */
#define BN6_BLACKOUT_HUD_OFF  0x0200101Bu /* ... u8: 1 hides it */
#define BN6_BLACKOUT_MAPS     0x08144D78u /* its two maps, a halfword each (the group, the number << 8), 0 ends: another map's here makes that map one */
#define BN6_BLACKOUT_BATTERIES 0x0814484Cu /* a pointer a map to its cyberbatteries (list 7's BN6_BATTERY_SPRITE), 8 bytes each: its place in the list, FF, s16 x, y, z; */
                                          /* ... FF and how many the power takes end it: 3 and 5 */
#define BN6_BLACKOUT_SWITCHES 0x08144854u /* a pointer a map to its floor switches (BN6_SWITCH_SPRITE), 0x14 bytes each as a map's own objects: 05, BN6_SWITCH_OBJECT, 0, 0, x, y, z (16.16), 0; FF ends: three each */
#define BN6_BLACKOUT_PATROLS  0x0814485Cu /* a pointer a map to its patrols' pointers, each a round (BN6_ROUND_*), 0 ends: 11 and 10 HeelNavis */
#define BN6_BLACKOUT_EXITS    0x08144E30u /* a pointer a map to the ways out the enter call shuts, 8 bytes each, a 0 byte ends */
#define BN6_BATTERY_SPRITE    0x74        /* compressed, as the switch's is: the map loads both */
#define BN6_SWITCH_SPRITE     0x73
#define BN6_SWITCH_SOUND      0xD4        /* ... its click, on and off */
#define BN6_SWITCH_OBJECT     0x23        /* pressed while MegaMan, at its height, is from 2 before to 16 past its x and from 16 before to 2 past its y (0x080AAE96) */
#define BN6_FLAG_BLACKOUT_NEW 0x0B00      /* set, the enter call begins the class afresh: the light at 5, every patrol at the start of his round */
#define BN6_FLAG_BLACKOUT_DONE 0x0B06     /* set, it leaves the first map alone but for the light */
#define BN6_FLAG_BATTERY      0x0B08      /* + its place in the list: taken (the first map's eight) */
#define BN6_FLAG_PATROL       0x0B18      /* + his place in the list: he has met MegaMan and walks no more (the first map's sixteen, the second's from 0x0B28) */
/* A patrol's round: under 256 bytes, his place in it a byte */
#define BN6_ROUND_WAY         0x00        /* ... the way he turns to (0 world +x, 1 +y, 2 -x, 3 -y), frames an 8 units, how many 8s; BN6_ROUND_WALK then walks it */
#define BN6_ROUND_WALK        0x04
#define BN6_ROUND_WAIT        0x08        /* ... frames he stands */
#define BN6_ROUND_AGAIN       0x0C        /* ... from the start */
#define BN6_ROUND_BEGIN       0x14        /* ... s16 x, y, z and the way (u16): his place at once */
#define BN6_PATROL_STATE      0x020011B0u /* the patrols as they stand, BN6_PATROL_BYTES each: +0 his place in his round, +2 the way he looks, 16.16 from +8 on x, y and z */
#define BN6_PATROL_BYTES      0x24
#define BN6_PATROL_HELD       0x07        /* ... +7, as +6, no routine of his reads or writes: ours */
#define BN6_PATROL_STANDS_AT  0x080AAC2Au /* in his test for what makes him stand and meet nobody (a box, a scene, a talk, a fade), his state in r6: the talk's bl, its flags read by the bne after it */
#define BN6_PATROL_SCENE_AT   0x080AAC14u /* the scene that starts as he and MegaMan are within 8 units each way at one height (BN6's 0x08090BD4), as his handler (0x21) names it */

/* EraseMan's class: HeelNavis that look about, and fight whom they see */
#define BN6_GAZE_ENTER        0x0814579Du /* BN6_MS_CALL in Undernet 1's and 2's enter scripts */
#define BN6_GAZE_CHECK        0x0814585Du /* ... in their continuous scripts, the first of two */
#define BN6_GAZE_SEEN         0x081458F1u /* ... the second */
#define BN6_GAZE_OBJECT       0x24        /* the map-object handler that sweeps a tile's bracket about its HeelNavi */
#define BN6_GAZE_MAPS         0x08145984u /* its two maps, a halfword each (the group, the number << 8), 0 ends: another map's here makes that map one */
#define BN6_GAZE_LISTS        0x0814534Cu /* a pointer a map to its lookouts' pointers, 0 ends: eight each */
#define BN6_GAZE_RECORD       0x40        /* a lookout's record: +0 tile (x, y: the world's / 32 + 128), +2 the way he looks first, */
#define BN6_GAZE_FIRST_WAIT   0x04        /* ... u16: frames before he first turns */
#define BN6_GAZE_WAYS         0x08        /* ... then 14 bytes a way he looks (0 world +x, 1 +y, 2 -x, 3 -y): a weight each for the way he turns to next, */
#define BN6_GAZE_WAY          14          /* ... u16 frames before he turns on from it, one for each such way, and at +12 the tiles he sees (0 none; BN6's 1 to 4) */
#define BN6_GAZE_OFFSETS      0x08145B58u /* how far a map's floor lies off the world's 32s, x and y a signed byte each, a pair a map */
#define BN6_GAZE_EXITS        0x08145A30u /* a pointer a map to the ways out the enter call shuts, 8 bytes each, a 0 byte ends */
#define BN6_GAZE_SPRITE       0x080AAF26u /* the instruction that names his sprite, list 6's: movs r2, #0x43 */
#define BN6_GAZE_SEEN_AT1     0x080AB0E0u /* the scene his look starts after 20 frames on MegaMan, as the handler's two words name it: */
#define BN6_GAZE_SEEN_AT2     0x080AB330u /* ... (BN6's 0x08094748: he turns, a mark over him, his shout, the battle) */
#define BN6_GAZE_TOUCHED_AT1  0x080AB07Cu /* the scene a touch starts, as its two words name it: */
#define BN6_GAZE_TOUCHED_AT2  0x080AB0E4u /* ... (BN6's 0x080947B7: EraseMan has deleted him) */
#define BN6_GAZE_TOUCH_TEST   0x080AB038u /* the handler's test of who overlaps him: movs r1, #1; tst r0, r1; beq past the touch, r0 the kinds that do: 1 */
                                          /* ... the spot 8 ahead of MegaMan as A is pressed (BN6's), 0x10000 MegaMan himself (docs/rom/field-games.md) */
#define BN6_GAZE_TURN         0x08094871u /* a scene's call (BN6_CS_CALL): MegaMan turns to the lookout the scene was started with */
#define BN6_GAZE_MARK         0x080948E1u /* ... a mark over that lookout (list 7's BN6_GAZE_MARK_SPRITE, compressed: the map loads it), its sound, his place in the list kept (u32 past the toolkit's 0x40, at +0x34) */
#define BN6_GAZE_MARK_SPRITE  0x7C        /* "!!" in a yellow burst, one animation of 4 frames */
#define BN6_GAZE_MARK_SOUND   0xA5        /* ... the sound it comes with */
#define BN6_GAZE_BLINK        0x080948ADu /* ... he blinks out, a burst over him */
#define BN6_GAZE_STATE        0x02000000u /* the lookouts as they stand, BN6_GAZE_STANDS bytes each: +0 the way he looks in its low two bits, 0x40 MegaMan in it; */
#define BN6_GAZE_STANDS       6
#define BN6_GAZE_COUNT        2           /* ... u8: MegaMan's frames in his look, in a row: at 20 his scene starts, kept at 19 then */
#define BN6_GAZE_SEES         19          /* ... as it stands while that scene runs */
#define BN6_FLAG_GAZE_GONE    0x0D08      /* + his place in the list: he stands no more (the first map's 16) */
#define BN6_FLAG_GAZE_DONE    0x0D04      /* set, the enter call leaves the first map alone */
#define BN6_FLAG_GAZE_BATTLE  0x0D06      /* set by BN6's own scene: the enter call settles the battle it started */

/* SlashMan's class: a vegetable cut by the keys on the band, before the
 * time is up. Its maps are three, and with a map comes the vegetable, the
 * keys and the clock: 8C:10 the cabbage, UP to LEFT and 5 seconds, 92:0 the
 * carrot, A and B with them and 4, 92:1 the radish, L and R too and 3. */
#define BN6_COOK_ENTER        0x08144415u /* BN6_MS_CALL in the enter scripts of Green Area 1 and 2 and of the comp 8C:10 */
#define BN6_COOK_MAPS         0x081444D8u /* its three maps, a halfword each (the group, the number << 8), 0 ends: another map's here makes that map one */
#define BN6_COOK_PLACES       0x0814433Cu /* a pointer a map to its vegetables (list 7's BN6_COOK_SPRITE), 8 bytes each: its place in the list, */
                                          /* ... the side MegaMan cuts it from (1 the panel at world +x of it, 3 +y, 5 -x, 7 -y), s16 x, y, z; FF and how many there are end it */
#define BN6_COOK_GOALS        0x08144704u /* the grams a map asks for, a word each: 80, 120, 160 */
#define BN6_COOK_TIMES        0x08144354u /* a pointer a map to three counts of frames (u32): what the clock starts from, then two under it */
#define BN6_COOK_EXITS        0x0814462Cu /* a pointer a map to the ways out the enter call shuts, 8 bytes each, a 0 byte ends */
#define BN6_COOK_AFRESH       0x0814444Au /* the enter call's bl to the grams and vegetables begun afresh, as MegaMan comes from another map */
#define BN6_COOK_SCENE_AT     0x080A99CCu /* the scene an A in front of one starts, as the handler (0x15) names it (BN6's 0x0808CFC0) */
#define BN6_COOK_GAME         0x0808D15Du /* the scene's call (BN6_CS_CALL) that plays the game through: script 0 of its text archive before the clock starts, 10 to 12 and 15 after */
#define BN6_COOK_STATE        0x02001010u /* the map's own game and its HUD, 0x48 bytes (0x08003A64 starts one): 1 while it runs, which one, */
#define BN6_COOK_STATE_BYTES  0x48        /* ... 1 kept over a map's change, 1 as its HUD is to be drawn anew; the rest its own */
#define BN6_COOK_KIND         0x02001011u /* which one of them runs: the vegetables' BN6_COOK_HUD, the light's 3 */
#define BN6_COOK_HUD          1           /* the grams of the goal in the top right corner (0x081447E2; none once BN6_FLAG_COOK_DONE is set) */
#define BN6_COOK_CLOCK        0x02001020u /* u32: frames left of the one being cut */
#define BN6_COOK_GAUGE        0x081207A6u /* the HUD's object's bl to the map's place, which picks the goal it shows, 80, 120 or 160 g (its icon comes from another) */
#define BN6_COOK_GRAMS        0x02001024u /* u32: grams cut on the map so far, 5 a key and 10 for all six in time */
#define BN6_COOK_KEYS         0x02001028u /* the six keys asked, a byte each: 0 A, 1 B, 2 L, 3 R, 4 UP, 5 RIGHT, 6 DOWN, 7 LEFT */
#define BN6_COOK_CUT          0x02001038u /* ... and pressed so far, 0xFF none yet */
#define BN6_COOK_SPRITE       0x5B        /* list 7's: the three vegetables, four stages of going bad each */
#define BN6_COOK_PIECES       0x61        /* ... what flies off one at a cut, two animations a vegetable */
#define BN6_COOK_5G           0x6D        /* ... the grams over it, 1g and 5g: compressed as the others are, so the map loads all three */
#define BN6_COOK_RING         8           /* its body's radius on the map (the handler's literal at 0x080A9988) */
#define BN6_FLAG_COOK_DONE    0x0995      /* + the map's place: its grams are in, the enter call leaves it alone */
#define BN6_FLAG_COOK_GONE    0x0998      /* + 16 a map's place + the vegetable's: cut, or gone bad */

/* HeatMan's class: Kettles that stand on the floor, each an NPC who asks */
#define BN6_KETTLE_SPRITE     0x4C        /* list 7's, compressed: a Kettle on its flame, animation 3 */
#define BN6_KETTLE_BATTLE     0x0809A5F0u /* cutscene: the battle its Yes starts, the word 0x01FF0049 */
#define BN6_FLAG_KETTLE_ASKED 0x063B      /* set by the Yes, the map's continuous script starts the battle */
#define BN6_FLAG_KETTLE_WON   0x0659      /* set by the win: he stands no more */

/* Robot Control Comp's firestorm: the floor reddens, embers fly the way the
 * fire will, five rows of flames cross the floor from that side, round
 * where MegaMan stood, and stop at a steel cube. Its tables go by the
 * map's number in group 0x80, 0 to 2. */
#define BN6_STORM_ENTER       0x08084CFDu /* BN6_MS_CALL in a floor's enter script: its steel cubes (handler 4) */
#define BN6_STORM_CUBES       0x08084D0Cu /* ... its instruction with how many a floor has: movs r6, #0xb */
#define BN6_STORM_RESUME      0x08084E85u /* ... on the way back into one mid-storm */
#define BN6_STORM_CHECK       0x08084D2Du /* ... in its continuous script: a storm begins on a trigger tile, once each */
#define BN6_STORM_COURSE      0x08084EB1u /* ... its course while BN6_FLAG_STORM stands; it waits while a scene or a box runs */
#define BN6_STORM_BURNT       0x08084DC4u /* cutscene, the continuous script's while BN6_FLAG_STORM_HIT stands: his head on fire, his HP, the storm's end */
#define BN6_STORM_BURN_MOST   0x08085374u /* ... its two instructions with the HP it takes: cmp r0, #0xa, MegaMan left with 1 at so many or less, */
#define BN6_STORM_BURN        0x0808537Cu /* ... and movs r2, #0xa */
#define BN6_STORM_COOLS_FLOOR 0x08085138u /* the colours the floor is given as a storm ends (u32), a pulse with no end; */
#define BN6_STORM_COOLS_REST  0x0808513Cu /* ... and the sprites */
#define BN6_STORM_FADES_FLOOR 0x081429ECu /* the same back to their own and over, the floor's */
#define BN6_STORM_FADES_REST  0x08142A24u /* ... and the sprites' */
#define BN6_STORM_CUBE_PLACES 0x080A69C4u /* a pointer a number to its cubes' places, s16 x and y: a cube's middle is 8 less and 8 more */
#define BN6_STORM_STOP_PLACES 0x080A6BF4u /* ... the same for what stops a flame, 8 less and 8 more against its object: 12 along and 32 across, 24 where it flies to -y, */
#define BN6_STORM_STOP_COUNTS 0x080A6C00u /* ... and how many, a byte a number: two at the least, 1 is a flame that waits */
#define BN6_STORM_TOUCH       0x080A6C24u /* a flame's test of MegaMan, r5 its object: any flame has him, off the floor trigger 0xC0 + the storm's way */
#define BN6_STORM_FLAME       5           /* the map-object handler of a flame: +5 it is on the screen, +0xC and +0x10 x and y (16.16), 16 less and 16 more than its middle */
#define BN6_STORM_CUBE_SPRITE 0x0C        /* list 7's, compressed as the flame's is */
#define BN6_STORM_FIRE_SPRITE 0x0B        /* ... and the flame's */
#define BN6_STORM_STATE       0x02013960u /* its state, kept over a battle at 0x02000AC0: +0 its part, 1 the embers, 2 and 3 the fire, 4 and 5 the end; */
#define BN6_STORM_STATE_BYTES 0x20        /* ... its size */
#define BN6_STORM_WAY         0x02013965u /* ... the way it flies (0 world +x, 1 +y, 2 -x, 3 -y), */
#define BN6_STORM_WARNS       0x0201396Bu /* ... the frames of embers before the fire, */
#define BN6_STORM_COOLING     0x02013972u /* ... those left of the end, */
#define BN6_STORM_LEFT        0x02013974u /* ... those left of the part it is in (u16), */
#define BN6_STORM_WARNING     0x02013976u /* ... and those left before the fire (u16) */
#define BN6_FLAG_STORM        0x04E9      /* a storm is on */
#define BN6_FLAG_STORM_HIT    0x04EA      /* a flame has MegaMan */
#define BN6_FLAG_STORM_OVER   0x04EB      /* it ends now */
#define BN6_FLAG_STORM_DONE   0x04F2      /* + a trigger of the second floor's nine: its storm has been */
/* ... its embers, over the floor's second tile layer (BG2, the net's own on a layer): */
#define BN6_EMBERS_FRAME      0x0804CE1Cu /* the map effect's routine, push first, */
#define BN6_EMBERS_END        0x0804CE38u /* ... and its end's */
#define BN6_EMBERS_COLOURS    0x086998C8u /* its 16 colours, */
#define BN6_EMBERS_TILES      0x086998E8u /* ... six 4-bit tiles, the first empty, */
#define BN6_EMBERS_LOOKS      0x0804CF78u /* ... and a pointer to each of its eight looks, ten frames each: 32 by 32 screen entries, tiles from 0x260 on */

/* The Aquarium Comp's escort: a lost FishPrgm follows, sharks (handler 7) carry it off */
#define BN6_ESCORT_ENTER      0x08087EB9u /* BN6_MS_CALL in a floor's enter script */
#define BN6_ESCORT_CHECK      0x08087F69u /* ... in its continuous script */
#define BN6_FLAG_ESCORT       0x05F2      /* one is following */

/* Mr. Weather Comp's storm: rain, seven colours to gather, a typhoon */
#define BN6_WEATHER_ENTER     0x08091585u /* BN6_MS_CALL in a floor's enter script */
#define BN6_WEATHER_CHECK     0x080915C5u /* ... in its continuous script */

/* What overlaps what on the map: everything that can be met adds itself each frame */
#define BN6_OVERLAPS          0x020081D0u /* 0x14 bytes each, 0x20 at most: s16 x, y, z, u8 radius, height; +8 what it is, +0xC what it meets, */
#define BN6_OVERLAPS_COUNT    0x0200AC18u /* ... +0x10 where the kinds it met are written (docs/rom/field-games.md has the kinds) */
#define BN6_OVERLAPS_ADD      0x080037ACu /* adds one: r0-r2 its place (16.16), r3 radius and height << 8, r4-r6 the rest; dropped once 0x20 are in (src/emu/map_bodies.c) */

/* A map object of BN6's own handlers: 0x08004724 their table, 0x2F of them */
#define BN6_OW_HANDLERS       0x08004724u

#endif
