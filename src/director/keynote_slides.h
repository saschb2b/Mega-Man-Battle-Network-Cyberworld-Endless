/* What the screen over SciLab's stage shows while its keynote plays
 * (docs/game/keynote.md): pictures set from the player's own cartridge,
 * drawn in memory and handed to the hall's screen (src/map/hall_map.h). */
#ifndef CW_KEYNOTE_SLIDES_H
#define CW_KEYNOTE_SLIDES_H

#include <stdbool.h>

typedef enum {
	SLIDE_NONE,
	SLIDE_PET, SLIDE_BLUER,          /* the new PET, and what is new about it */
	SLIDE_FAST, SLIDE_MAP,           /* the hall itself, everybody in it a mark that moves with them; */
	SLIDE_WHO,                       /* ... and one in the last row */
	SLIDE_COLOURS, SLIDE_DEN,
	SLIDE_THOUSAND, SLIDE_COUNTED, SLIDE_EMBLEMS, SLIDE_SQUARE, SLIDE_SMALL, SLIDE_JACK,
	SLIDE_NIGHT, SLIDE_THING, SLIDE_CAPSULE, SLIDE_PRICE, SLIDE_FREE,
	SLIDE_COUNT
} Slide;

/* The slides' memory, some 110 KB, held only while the keynote plays: false
 * where there is none, no slide drawn then */
bool slides_open(void);
void slides_close(void);
/* Slide `s`, `t` frames after it came up, onto the hall's screen */
void slide_draw(Slide s, int t);
/* The PET itself, 16 x 19 from (x, y), wherever is drawn: its mail's news */
void keynote_pet(int x, int y);

#endif
