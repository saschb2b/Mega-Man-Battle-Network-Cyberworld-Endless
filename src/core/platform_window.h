/* The window's own parts: its icon, its display's refresh, and its pixels
 * where SDL has no GPU to draw them with (the PS5's and the PS4's SDL, a
 * headless run).
 *
 * There SDL's software renderer draws the canvas onto the window's surface,
 * and at 1080p only its plain copy fits in a frame: one that turns the
 * pixels' order (the PS5 keeps its window in ABGR, the canvas is ARGB; 30
 * frames a second in 0.27.0), multiplies (lcd3x: some 15 a second, and the
 * game at under half its pace), blends (depth lighting's world under the
 * canvas) or smooths (Fill, Stretch) goes a pixel at a time. So SDL draws
 * no more than the canvas's own size, 57,600 pixels, into a copy in the
 * window's order, and platform_paint.c takes that to the window. The canvas
 * itself keeps its order, which every sprite and letter drawn on it has
 * (platform.c). */
#ifndef CW_PLATFORM_WINDOW_H
#define CW_PLATFORM_WINDOW_H

#include <stdbool.h>
#include <SDL.h>

#include "platform.h"

/* The desktops' window its icon, the application's (app_icon.h) */
void platform_window_icon(SDL_Window *win);

/* The window moved, came back or changed: platform_refresh asks again which
 * display it is on, and how often that refreshes */
void platform_refresh_forget(void);

/* At each layout of the canvas (P.w by P.h): finds once whether the window
 * is to be painted here, and makes the canvas-sized copy where it is */
void platform_window_layout(void);

/* Where it is, true: the renderer now draws into the copy. The frame drawn
 * there, platform_window_paint takes it to the window: the canvas at `dst`,
 * scaled as P.fill says, black round it and `under` (NULL: none) where it
 * is clear, through lcd3x with `grid`. The window is the renderer's target
 * after. */
bool platform_window_target(void);
void platform_window_paint(const SDL_Rect *dst, const PlatformPicture *under, bool grid);

#endif
