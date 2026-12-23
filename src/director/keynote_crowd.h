/* The hall's people as one (keynote_cast.h's CAST_HALL and up): what a
 * keynote's crowd does, each of them in their own time (docs/game/
 * keynote.md). */
#ifndef CW_KEYNOTE_CROWD_H
#define CW_KEYNOTE_CROWD_H

#include <stdbool.h>

typedef enum {
	CROWD_SITS,        /* still, their faces to the stage */
	CROWD_CHATS,       /* before it begins: with each other */
	CROWD_CHEERS,      /* up and down for a moment, then they sit */
	CROWD_WILD,        /* ... for as long as it lasts */
	CROWD_DANCES,      /* to the song's beat */
	CROWD_GASPS,       /* a start, all at once */
	CROWD_LOOKS_BACK,  /* at whoever sits in the last row */
	CROWD_LOOKS_UP,    /* at the picture's top */
	CROWD_FACES_US,    /* at whoever watches */
	CROWD_LEAVES,      /* down the aisle and out of the picture */
	CROWD_RETURNS      /* and back, a lot faster */
} CrowdMood;

void crowd_mood(CrowdMood m);
/* Before each cast_frame */
void crowd_frame(void);
/* Whether somebody is still on the way out, or in */
bool crowd_walks(void);

#endif
