/* The window's pixel order, where a software renderer draws into it.
 *
 * SDL's software renderer stretches the canvas onto the window's surface,
 * and where their pixels lie in different orders (the PS5's SDL keeps its
 * window in ABGR, the canvas is ARGB) the stretch runs pixel by pixel
 * through SDL's converting blitter: 22 ms a 6x frame on a desktop's core,
 * so the PS5 showed every other refresh, 30 frames a second (0.27.0). The
 * canvas is turned into the window's order at its own size first (38,400
 * pixels), and that copy stretched: 2 ms. The canvas itself keeps its
 * order, which every sprite and letter drawn on it has (platform.c). */
#ifndef CW_PLATFORM_ORDER_H
#define CW_PLATFORM_ORDER_H

#include <stdbool.h>
#include <SDL.h>

/* At each layout of the canvas (w by h, its pixels `canvas_format`):
 * finds the order once, and makes the canvas-sized copy where it differs */
void platform_order_layout(SDL_Renderer *r, SDL_Window *win, Uint32 canvas_format, int w, int h);

/* The format of a texture stretched onto the window: the window's where a
 * copy is made, else the canvas's */
Uint32 platform_order_format(Uint32 canvas_format);

/* Where a copy is made: the renderer drawing into it (true), and the copy
 * itself, to stretch onto the window (freed with the renderer, as the
 * game ends) */
bool platform_order_target(SDL_Renderer *r);
SDL_Texture *platform_order_copy(void);

#endif
