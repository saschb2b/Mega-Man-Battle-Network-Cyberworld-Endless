/* The controls screen (issue #37): which of the controller's buttons, and
 * on a desktop or in a browser which keys, are the GBA's A, B, L, R, START
 * and SELECT, with presets for A and B. Opened from Options (options.h:
 * the title's menu, the PET's, the touch controls' menu), over whatever
 * runs, which waits under it, its frame, picture, Back and taps passed on
 * from there. It reads the pads' own buttons (pads_menu_*), never the map
 * it edits, takes taps on its rows, and puts a new map in play only once
 * that map's A was pressed to keep it, so no choice made on it can leave a
 * player unable to work it. */
#ifndef CW_CONTROLS_H
#define CW_CONTROLS_H

#include <stdio.h>
#include <SDL.h>
#include <stdbool.h>
#include <stdint.h>

void controls_open(void);
bool controls_shown(void);
/* Its frame (in the scene's place) and its picture over the canvas (after
 * the scene's: drawing changes nothing). */
void controls_update(void);
void controls_draw(void);
/* The controls screen in a headless run's state where it is up, a line
 * each: its tab (`device` controller or keyboard), the row under the
 * cursor (`button` preset, dpad, a, b, l, r, start, select, fast, or the
 * bottom line's setall, defaults, done), its slot (`slot` main or also)
 * and what is on it (`bound`, "-" none), the box over the rows (`asking`
 * none, slot, dpad, all, or keep for "press the new A"), and the word just
 * said (`said`). Reads only. */
void controls_describe(FILE *f);
/* Escape or a phone's Back: its own back (true), else nothing of it. */
bool controls_back(void);
/* A finger while it is open (SDL_FINGERDOWN or UP), at canvas pixel (x, y). */
void controls_finger(uint32_t type, SDL_FingerID id, int x, int y);
/* A note centred at (cx, y), in two lines at most, broken after the most
 * words that fit (Options' too); whether it took two */
bool controls_note_draw(int cx, int y, const char *s, SDL_Color c);
/* The words for the button a GBA button (BTN_*) is on, on the device used
 * last: "R" on a keyboard, "Minus" on a Nintendo pad, "SELECT" by touch. */
const char *controls_word(uint32_t bit);
/* The same name and its device style together, for the matching glyph. */
const char *controls_binding(uint32_t bit, int *device);
/* The keyboard alone: no controller in, no touch controls shown (the
 * title then names ENTER for START) */
bool controls_keyboard_only(void);

#endif
