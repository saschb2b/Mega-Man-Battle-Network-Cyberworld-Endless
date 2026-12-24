/* Options: the game's settings, a PET panel of our own (BN6 has no
 * options screen to drive: bn6f searched for config, options and stereo).
 * Opened from the title's menu (OPTIONS; SELECT there too), the PET's in
 * a run (its Comm row made Options: pet_options.h) and the touch
 * controls' menu, over whatever runs, which waits under it
 * (frame_loop.c).
 * Its lines open a section each: Controls (the controls screen,
 * controls.h; not on the 3DS, whose buttons are the console's own), Display
 * (the fullscreen window, the scale and smooth motion, where the system
 * has them: display.h), Audio (the music's and the effects' levels:
 * sound_heard.h; the output, speakers, headphones or mono, and the sound,
 * gba, soft or mgba: sound_filter.h),
 * each kept in settings.ini at once, and Statistics where the build can
 * send them (their question,
 * analytics_ask.h); Done closes it. It is the overlay's root: the
 * statistics' question at the first start shows in its place, and the
 * controls screen over it, each passed its frame, picture, Back and taps
 * from here. */
#ifndef CW_OPTIONS_H
#define CW_OPTIONS_H

#include <SDL.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

#include "sound_filter.h"

void options_open(void);
/* ... on the update's line, after Hide on the title (options_news.h) */
void options_open_update(void);
/* The statistics' question, once: the first start where the build can
 * send (analytics_ask_offer), in Options' place */
void options_first_start(void);
bool options_shown(void);
/* ... which, in a word ("options-audio", "controls"), NULL where none */
const char *options_screen(void);
/* Options in a headless run's state, a line each: on a page the line under
 * the cursor (`line` fullscreen, scale, smooth, colour, blend, lcd3x,
 * depth, music, effects, output, sound, bn5music, vibration, triggers, update,
 * controls, touch, fast, statistics, updates) and its value as the page
 * shows it (`value`, "-" for a line that opens a screen), START's question
 * (`defaults` yes or no, the answer under its cursor); and the lines of
 * what shows over it: the controls screen's (controls_describe), the
 * statistics' (analytics_ask_describe), the update's (news_box_describe).
 * Reads only. */
void options_describe(FILE *f);
/* Its frame (in the scene's place) and its picture over the canvas (after
 * the scene's: drawing changes nothing). */
void options_update(void);
void options_draw(void);
/* Escape or a phone's Back: its own back (true), else nothing of it. */
bool options_back(void);
/* A finger while it is shown (SDL_FINGERDOWN or UP), at canvas pixel (x, y). */
void options_finger(uint32_t type, SDL_FingerID id, int x, int y);
/* Options, its questions and the statistics' question answer the touch
 * controls' buttons too, as they answer keys: their fingers go to them
 * (touch_takes), the rest to the screen's taps. The controls screen, which
 * moves the buttons, takes every finger. */
bool options_takes_buttons(void);
/* A question of a part above this one (another device's for the ROMs,
 * src/launcher/launcher_ask.c): over everything, Options too, whatever
 * runs; its frame, picture, Back and taps passed it from here */
typedef struct {
	const char *screen;   /* its word (options_screen) */
	bool (*shown)(void);
	void (*update)(void);
	void (*draw)(void);
	void (*back)(void);
	void (*tap)(int x, int y);   /* (canvas pixels from the picture's corner) */
} OptionsQuestion;
void options_question_set(const OptionsQuestion *q);
/* It alone is up: nothing of Options' own under it */
bool options_question_only(void);
/* The sound set and kept in settings.ini; `tell_page` tells the browser
 * player's menu (its Sound button) as well. */
void options_sound_keep(SoundFilter f, bool tell_page);
/* (options_bn5.c) BN5's songs from its GBA version (`gba`, bn5_gba.h) or
 * from Double Team DS, kept there too: false where the first can't be */
bool options_bn5_keep(bool gba);

#endif
