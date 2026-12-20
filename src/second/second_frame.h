/* The PET's frame (second_frame.c) that every panel of the second screen
 * sits in, and the PET's colours for the panels. */
#ifndef CW_SECOND_FRAME_H
#define CW_SECOND_FRAME_H

#include "pet_look.h"

/* The second screen, launcher and SAVES use the same PET palette. */
#define PET_GREEN     LOOK_GREEN
#define PET_LINE      LOOK_GREEN_HI
#define PET_DARK      LOOK_GREEN_LO
#define PET_CYAN      LOOK_EDGE
#define PET_CYAN_HI   LOOK_EDGE_HI
#define PET_NAVY      LOOK_NAVY
#define PET_SLOT      LOOK_SLOT
#define PET_SLOT_EDGE LOOK_SLOT_EDGE
#define PET_EXIT      LOOK_EXIT
#define PET_GOLD      LOOK_LABEL_GOLD
#define PET_WHITE     LOOK_TEXT
#define PET_DIM       LOOK_SPENT

/* Text in lines no wider than `w` (a '|' breaks one too), at most `most`
 * of them, each SECOND_WRAP long at most: how many it made */
#define SECOND_WRAP   96
#define SECOND_LINE_H 13
int second_wrap(const char *text, int w, char lines[][SECOND_WRAP], int most);
/* ... drawn from (x, y), at most `most` lines (8): the y under them */
int second_wrapped(const char *text, int x, int y, int w, int most, SDL_Color c);
/* A row of the PET's on a slot from (x, y), w wide: `name` in gold, `value` in white */
void second_row(int x, int y, int w, const char *name, const char *value);
#define SECOND_ROW_H 18
/* A dark slot, BN6's for a value, w x h from (x, y) */
void second_slot(int x, int y, int w, int h);
/* BN6's three light stripes after a screen's name, slanting up, from
 * (x, y): SECOND_STRIPES_W wide, SECOND_STRIPES_H tall */
#define SECOND_STRIPES_W 19
#define SECOND_STRIPES_H 12
void second_stripes(int x, int y);
/* The frame in w x h: the header with `title` on its left (`slide` pixels
 * short of its place, as it slides in) and the place on its right, the
 * strip of HP, Zenny and BugFrags under it; the body left for the panel */
SDL_Rect second_frame(int w, int h, const char *title, int slide);
/* ... its body alone, the frame drawn before and left as it was */
SDL_Rect second_frame_body(int w, int h);
/* ... without a run: the header with `title` and `where`, no strip */
SDL_Rect second_frame_rest(int w, int h, const char *title, const char *where);
/* ... its body alone, not drawn (where a panel's taps land) */
SDL_Rect second_frame_rest_body(int w, int h);

#endif
