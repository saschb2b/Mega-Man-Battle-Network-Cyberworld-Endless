/* The boxes of words a liberation's board draws itself, laid out from
 * their words (liberation_boxes.c): each box sized by its lines in the
 * letters it draws them in, so no line meets its frame at any words it
 * holds, and a check of every box at the longest words it can hold
 * (docs/game/liberation/building/polish.md, The boxes). Positions are the
 * GBA picture's. */
#ifndef CW_LIBERATION_BOXES_H
#define CW_LIBERATION_BOXES_H

#include <SDL.h>
#include <stdbool.h>
#include <stdio.h>

#include "pet_look.h"

/* Where the boxes stand: BN5's look's stakes under BN5's HP box (16 high)
 * at the left, its frame's 5 clear rows from 11; the PET look's menu 6 in
 * from the right, its band's top at 34, the stakes under it */
#define LIB_STAKES_X   4
#define LIB_STAKES_Y   11
#define LIB_MENU_RIGHT 6
#define LIB_MENU_Y     34
#define LIB_MENU_GAP   2

/* The Navi in play's head: BN6's camera holds him at the picture's middle,
 * his helmet's top on this row (measured in the board's captures), which
 * a box above him stays clear of */
#define LIB_NAVI_TOP 53

#define LIB_BOX_WORDS 6
typedef struct {
	SDL_Rect box;    /* the frame's outside */
	SDL_Rect field;  /* ... the field inside it, where words go */
	int n;
	SDL_Rect words[LIB_BOX_WORDS];  /* each piece of words' cell, as it is drawn */
} LibBox;

/* Adds to `b` a piece of words `w` x `h` from (x, y) */
void lib_box_words(LibBox *b, int x, int y, int w, int h);
/* Whether every piece of `b`'s words stands in its field `mx` columns and
 * `my` rows clear of its edge, and the box in the picture */
bool lib_box_fits(const LibBox *b, int mx, int my);

/* The stakes box: the stakes' line `a`, the first turn's `b` and the
 * Surrounded line `c` (lib_stakes_words, lib_surrounded_words), in BN5's
 * window (`bn5`) or the PET's box; its left edge at x (`left`) or its
 * right, its top at y */
void lib_stakes_box(const char *a, const char *b, const char *c, bool bn5, int x, int y, bool left, LibBox *o);
/* ... drawn with the stakes of the command under the cursor (nothing where
 * it stakes nothing) */
void lib_stakes_draw(bool bn5, int x, int y, bool left);

/* The PET look's command menu: its band and window, `label` (what MegaMan
 * faces) in small capitals over its `n` lines, its right edge at `right`,
 * its band's top at y; o->box the band and window together */
void lib_menu_box(const char *label, const char *const *lines, int n, int right, int y, LibBox *o);
/* ... where its lines start, under the label, and their cursor's x */
#define LIB_MENU_CURSOR_X 1
#define LIB_MENU_LINES_X  (LIB_MENU_CURSOR_X + LOOK_CURSOR_W + 3)
/* The PET look's corner: `phase` and `par` on its first row, `op` and
 * `pips` Order Points' pips on its second, its right edge at `right` */
void lib_corner_box(const char *phase, const char *par, const char *op, int pips, int right, int y, LibBox *o);
#define LIB_PIP_STEP 6

/* (state) Every box at the longest words it can hold: "boxes ok", or the
 * first that does not fit and its words */
void lib_boxes_describe(FILE *f);

#endif
