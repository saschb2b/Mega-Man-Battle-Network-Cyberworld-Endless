/* The small yellow light of the story's, wherever it is seen from near by
 * (docs/game/unknown-caller.md): on the pad MegaMan has left by
 * (leave_light.c), and in its frame on the page where it was told what to
 * do, and out of it (camp_terminal.c). On
 * the lab's display it is a few pixels of that machine's (camp_paint.c). */
#ifndef CW_SMALL_LIGHT_H
#define CW_SMALL_LIGHT_H

#include "gfx.h"

/* A disc of `r` pixels about (x, y) of the window */
void small_light_disc(int x, int y, int r, SDL_Color c);
/* ... and the light there, `lit` of 256 */
void small_light(int x, int y, int lit);
/* Where it was, `ago` steps back of its way: 1 the last */
void small_light_trail(int x, int y, int ago);

#endif
