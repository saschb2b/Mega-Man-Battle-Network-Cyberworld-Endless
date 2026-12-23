/* People of BN5's DS cartridge in BN6's scenes (docs/game/base-camp.md):
 * Dr. Hikari in more poses than BN6 has of him, and portraits with a mood,
 * which no other of the games has. Copied from the player's cartridge into
 * the core's ROM copy as they are asked for. */
#ifndef CW_XPEOPLE_H
#define CW_XPEOPLE_H

/* The list-5 number that shows BN5's Dr. Hikari: BN6's own, whose 25
 * animations his begin with, where the cartridge is not there. */
int xpeople_hikari(void);
/* What he has past those */
enum {
	HIKARI_PANTS = 0x1C,   /* bent over, facing +x, his hands on his knees */
	HIKARI_DOWN = 0x22     /* flat on the floor, his head toward +y */
};

/* The mugshot of `face` (text.h) in the mood a speaker mark gives him, "@D!
 * NO!": '?' troubled, '!' shouting, '~' hurt or worn out, '+' smiling.
 * `face` itself where there is no such portrait. */
int xpeople_face(int face, char mood);
#define XPEOPLE_MOODS "?!~+"

#endif
