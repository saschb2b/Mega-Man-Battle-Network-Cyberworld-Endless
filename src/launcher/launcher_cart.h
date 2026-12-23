/* The three games as what they were sold on (launcher_cart.c): BN6 and BN4
 * Game Boy Advance cartridges, BN5 a DS card, with their own titles on the
 * labels (launcher_label.h), and the open spots they go in. */
#ifndef CW_LAUNCHER_CART_H
#define CW_LAUNCHER_CART_H

#include <SDL.h>
#include <stdbool.h>

/* A slot's sizes, in canvas pixels, a cartridge's: compact where three
 * stand side by side on a small screen, small, large where there is room */
enum { CART_COMPACT, CART_SMALL, CART_LARGE, CART_SIZES };
#define CART_COMPACT_W 70
#define CART_COMPACT_H 43
int cart_w(int size);
int cart_h(int size);

/* Where slot `slot`'s (launcher_text.h's SLOT_*) stands in its room `r`:
 * a cartridge fills it, a card, narrower, is in its middle */
SDL_Rect cart_place(int slot, SDL_Rect r, int size);
/* Slot `slot`'s at `r` (cart_place's); `flash` (0-255) a white over its
 * label, just in */
void cart_draw(int slot, SDL_Rect r, int size, int flash);
/* Its open spot: a recess in its shape, the outline in dashes marching by
 * `phase`, gold where the cursor is (`lit`) */
void cart_spot(int slot, SDL_Rect r, int phase, bool lit);

#endif
