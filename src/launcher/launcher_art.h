/* The launcher's small pictures (launcher_art.c), drawn here in the colours
 * of Gregar's PET (pet_look.h, tools/site_art.py): the plus of an open
 * spot, the cursor, the buttons and the small plates with a word. */
#ifndef CW_LAUNCHER_ART_H
#define CW_LAUNCHER_ART_H

#include <SDL.h>
#include <stdbool.h>

/* A plus 9 x 9 round (cx, cy) */
void art_plus(int cx, int cy, SDL_Color c);
/* The cursor's frame round `r`, its light coming and going with `t` */
void art_cursor(SDL_Rect r, int t);
/* A button: PLAY's gold plate (`gold`) or a slot; `lit` the cursor's,
 * `off` one that cannot be pressed yet, `icon` a play arrow after its word */
void art_button(SDL_Rect r, const char *label, bool gold, bool lit, bool off, bool icon);
/* A plate with a word on it (READY, NEEDED): `check` a tick before it;
 * its width */
int art_chip_width(const char *word, bool check);
void art_chip(int x, int y, const char *word, SDL_Color fill, SDL_Color ink, bool check);
#define CHIP_H 11

#endif
