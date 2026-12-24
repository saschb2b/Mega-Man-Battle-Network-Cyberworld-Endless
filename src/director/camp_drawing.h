/* What the small light draws on the lab's great display (camp_stage.h's
 * WALL_DRAWS; docs/game/unknown.md, What it drew): the night it all began
 * once more, as it saw it, in lines of its own. The strokes are made a
 * picture a frame, before any of them shows. */
#ifndef CW_CAMP_DRAWING_H
#define CW_CAMP_DRAWING_H

#include <stdbool.h>
#include <stdint.h>

/* CB_ROWS on that wall: the picture it is at, the ones before it done; and
 * once they are, what the light does about the corner that is empty */
enum CampDrawn {
	DRAWN_NONE,
	DRAWN_US,      /* the crew at their work, and somebody who is not there */
	DRAWN_HOUSE,   /* where it went to look for him */
	DRAWN_DOOR,    /* itself at the lab's, with a whole area on its back */
	DRAWN_SHUT,    /* ... and the door is shut: all of it at once but one line */
	DRAWN_LOOKS,   /* it goes up to where nothing is drawn, */
	DRAWN_AWAY     /* ... and as far away from there as the glass goes */
};

bool camp_drawing_make(void);
void camp_drawing_drop(void);
/* The wall painted as camp_screen_paint's, or the picture it is at as
 * large as the game's; and whether it puts its pen down now. */
void camp_drawing_paint(uint32_t *to, bool large);
bool camp_drawing_strokes(void);
/* For a headless run's state: how much of that picture is there, in hundredths */
int camp_drawing_done(void);

#endif
