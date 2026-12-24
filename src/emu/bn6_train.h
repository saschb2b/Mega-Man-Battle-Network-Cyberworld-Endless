/* ChargeMan's train in BN6 Cybeast Gregar (USA), part of bn6.h's addresses
 * (docs/rom/field-games.md): the scenes that start and end it, the ride's
 * own state and the bytes its course is written in. The ride is a main
 * mode of its own beside the map: it clears the screen, the chat box and
 * the objects as it begins, takes its sky from the map MegaMan left
 * (BN6_TRAIN_SKIES), and enters the next map as it ends. Falzar has none.
 * src/layer/train.c runs it with a course and words of ours. */
#ifndef CW_BN6_TRAIN_H
#define CW_BN6_TRAIN_H

/* The scenes round it (BN6_MS_CUTSCENE in a map's script) */
#define BN6_TRAIN_UNDERNET    0x080940F4u /* the departure from Undernet 2, the whole ride with it */
#define BN6_TRAIN_SKY         0x08094298u /* the departure from Sky Area 2 */
#define BN6_TRAIN_CENTRAL     0x0809443Cu /* the departure from Central Area 3 */
#define BN6_TRAIN_FAILED      0x08094684u /* back at the station once four passengers are angry */

/* The ride: three tracks, UP and DOWN; A held BN6_TRAIN_FULL frames and let go rams what is in the way */
#define BN6_MODE_TRAIN        0x50        /* BN6_TOOLKIT: the ride (0x0804A362); 0x0804A348 begins it, its state zeroed and its line from r0 */
#define BN6_TRAIN             0x02011810u /* its state, u8: the line, 0 to 2, by which it picks its words, its course and its length */
#define BN6_TRAIN_BYTES       0x48        /* ... all of it */
#define BN6_TRAIN_STEP        (BN6_TRAIN + 0x01) /* u8: 0 set up, 4 the ride, 8 the last fade and the next map */
#define BN6_TRAIN_PART        (BN6_TRAIN + 0x02) /* u8, while step 4: 0 and 4 the words before it, 8 it is driven, 0xC every face red, 0x10 arrived, 0x14 its last words */
#define BN6_TRAIN_FLAGS       (BN6_TRAIN + 0x03) /* u8: */
#define BN6_TRAIN_RAMS        0x01        /* BN6_TRAIN_FLAGS: the engine runs red, nothing stops it */
#define BN6_TRAIN_ARRIVED     0x20        /* BN6_TRAIN_FLAGS: past the GOAL, what is left it drives by itself */
#define BN6_TRAIN_OVER        0x40        /* BN6_TRAIN_FLAGS: over, arrived or not */
#define BN6_TRAIN_DEAF        0x78        /* BN6_TRAIN_FLAGS: any of these and it takes no key: changing tracks (8), struck (0x10), or either of the two above */
#define BN6_TRAIN_TRACK       (BN6_TRAIN + 0x06) /* u8: the engine's track, 0 the upper, 1 the middle it starts on, 2 the lower */
#define BN6_TRAIN_ANGRY       (BN6_TRAIN + 0x07) /* u8: angry passengers, one more for each left behind and each boulder struck without a charge; BN6_TRAIN_FACES stop the ride */
#define BN6_TRAIN_FACES       4           /* ... the passengers aboard, faces in the corner */
#define BN6_TRAIN_WAY         (BN6_TRAIN + 0x0C) /* u32, 24.8: the pixels gone */
#define BN6_TRAIN_SPEED       (BN6_TRAIN + 0x18) /* u32, 24.8: the pixels a frame, */
#define BN6_TRAIN_RAM_SPEED   (BN6_TRAIN + 0x20) /* u32: ... and while it rams, else 0 */
#define BN6_TRAIN_CHARGE      (BN6_TRAIN + 0x44) /* u32: the frames A is held, BN6_TRAIN_FULL at most */
#define BN6_TRAIN_FULL        80          /* ... where the engine glows, as each of these compares it (u8, cmp's own byte): */
#define BN6_TRAIN_FULL_LET_GO 0x0804A900u /* ... A let go, */
#define BN6_TRAIN_FULL_HELD   0x0804A942u /* ... A held, the count's end, */
#define BN6_TRAIN_FULL_GLOWS  0x0804AC68u /* ... and the glow */
#define BN6_TRAIN_PIECES      0x02008450u /* what is on the tracks, BN6_TRAIN_PIECE_BYTES each: +0 bit 0 in use, +1 its kind, +4 BN6_COURSE_BOULDER and on, +5 its track, */
#define BN6_TRAIN_PIECE_KIND  0x3E        /* ... +1 of a piece of the course's; the engine is the first of all, smoke and signs are others */
#define BN6_TRAIN_PIECE_BYTES 0x58        /* ... one's size; +9 a Mettaur's step (0 it stands, and on), +0x10 u32 the frames left of it, +0x14 the track it came from, +0x2C s16 its x */
#define BN6_TRAIN_PIECES_MOST 15          /* ... how many: the first five are the train's own, one more than all never comes up */
#define BN6_TRAIN_SONG        0x23        /* the song it starts */
#define BN6_TRAIN_SKIES       0x0808245Cu /* a pointer a map group from 0x80 on, 0 none: a byte a map, the battle background it runs under (0x0808243C reads it; a battle that names none has the same) */

/* Step 0 (0x0804A388), as it sets its picture up */
#define BN6_TRAIN_OPENS       0x0804A3BCu /* u8, movs' own byte: the fade its picture comes up with, 0x28 out of white, */
#define BN6_TRAIN_FROM_BLACK  0x08        /* ... and this out of black, as in BN6_CS_FADE */
#define BN6_TRAIN_SETS_BAR    0x0804A3DAu /* the HUD's state (0x02035280) made anew and the bar of its way put up, up to */
#define BN6_TRAIN_SETS_SKY    0x0804A3E8u /* ... the sky, unpacked at 0x02034A00: a map wider than the screen's 32 tiles runs over the HUD's state, up to */
#define BN6_TRAIN_SETS_SONG   0x0804A3F8u /* ... BN6_TRAIN_SONG */

/* What it reads by its line */
#define BN6_TRAIN_TEXTS       0x0804A958u /* its text archive's address: script 5 + the line before it, 0xA + the line arrived, 0xF + the line given up */
#define BN6_TRAIN_BEFORE      5           /* ... those scripts for line 0: before the ride, */
#define BN6_TRAIN_AFTER       0xA         /* ... at its end, */
#define BN6_TRAIN_GIVEN_UP    0xF         /* ... and with every face red */
#define BN6_TRAIN_COURSES     0x0804AC98u /* a pointer a line to its course (BN6_COURSE_*) */
#define BN6_TRAIN_LENGTHS     0x0804A8ECu /* u32 a line: the tiles its bar counts, START to BN6_COURSE_ARRIVE */
#define BN6_TRAIN_LEAVES      0x0804A462u /* beq in the last fade (0x0804A45C): not black yet, on; the next map's number and its entering after it */

/* The departure board of its stations, a map object (sprite list 7) */
#define BN6_TRAIN_BOARD       0x95        /* its sprite: */
#define BN6_TRAIN_BOARD_X     0           /* ... animation, its face down-right on the screen, */
#define BN6_TRAIN_BOARD_Y     1           /* ... down-left */

/* A course, a byte a command and what it takes: nothing waits but the two that say so */
#define BN6_COURSE_END        0x00        /* over */
#define BN6_COURSE_ARRIVE     0x04        /* BN6_TRAIN_ARRIVED */
#define BN6_COURSE_TILES      0x08        /* u8: waits so many tiles of 40 pixels */
#define BN6_COURSE_UNTIL      0x0C        /* u16: waits until the engine is at that speed */
#define BN6_COURSE_SPEED      0x10        /* u16 its speed, 8.8 pixels a frame, u16 what it gains a frame until then */
#define BN6_COURSE_PIECE      0x14        /* u8 what (BN6_COURSE_BOULDER and on), u8 its track: comes up at the right edge */
#define BN6_COURSE_DARK       0x18        /* into the tunnel: the palettes go dark */
#define BN6_COURSE_LIGHT      0x1C        /* ... and out of it */
#define BN6_COURSE_GOAL       0x24        /* the GOAL sign comes up */
#define BN6_COURSE_BOULDER    0           /* BN6_COURSE_PIECE: a boulder, */
#define BN6_COURSE_PASSENGER  1           /* ... a Mr. Prog waiting, */
#define BN6_COURSE_METTAUR    2           /* ... a Mettaur hopping from track to track and back, every 40 frames */

#endif
