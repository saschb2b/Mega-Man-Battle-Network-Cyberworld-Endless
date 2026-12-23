/* The Data Capsule (docs/design/parts/data-capsule.md), "the capsule" in the
 * code: one small box at the picture's top centre that tells what happens
 * and holds what goes on. It is named for what BN6 stuffs a thing worth
 * keeping into, the time capsule under a tree of the Green Area. At rest it
 * is a note and its level while the run's own song plays (run_music.h). It
 * grows by itself for news, a saved run, a new song, an Emblem, a virus come
 * to the Den, one at a time, and shrinks back. Its button (BTN_CAPSULE) or a
 * tap on it does what the news offers, or opens the player over the held
 * game: the focus is the capsule's until B, its button or a tap beside it
 * closes it.
 *
 * A feature that has news posts it with its size and its drawing. The
 * capsule gives it its place, its turn and its time. (MeddySoul's capsules
 * on the Custom screen are src/emu/soulcapsule.h's.) */
#ifndef CW_CAPSULE_H
#define CW_CAPSULE_H

#include <SDL.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

/* A tall news' height, a picture's, and the widest it goes at the picture's
 * centre, clear of MegaMan's HP. An alert with a long name beside a wide key
 * ("BTN 4") goes on to the right from there */
#define CAPSULE_ALERT_H 28
#define CAPSULE_SHOW_H 48
#define CAPSULE_MOST 148
#define CAPSULE_ALERT_MOST 184

/* A line of news: a mark, `label` in gold capitals (the caller's to keep,
 * NULL none), its words, and in gold at its end `value` */
typedef enum { CAPSULE_PLAIN, CAPSULE_CHECK, CAPSULE_WARN, CAPSULE_NOTE } CapsuleMark;
typedef struct {
	CapsuleMark mark;
	const char *label;
	char text[40], value[8];
} CapsuleLine;

typedef struct {
	const char *name;       /* its word on the state's line; one of a name waits at a time */
	int w, h;               /* its size once grown, its rim with it */
	int frames;             /* how long it stays, counted while it shows */
	int read;               /* ... and enough of them: cut short before, it starts over */
	SDL_Color rim;
	void (*draw)(int x, int y, int t);   /* its contents, from the grown box's corner; changes nothing; NULL: `line` */
	void (*tick)(int t);                 /* each frame it shows, from 1: its sounds; NULL none */
	bool (*act)(void);                   /* what its button does, true: a screen of ours is up now; NULL: the player opens */
	void (*done)(void);                  /* it has gone; NULL nothing to do */
	CapsuleLine line;
} CapsuleNews;

/* News, after those that wait; again under a waiting one's name: in its place */
void capsule_post(const CapsuleNews *news);
/* ... a line of it for `frames`, and the run's save, the commonest */
void capsule_say(const char *name, const CapsuleLine *line, int frames);
void capsule_saved(void);
/* (capsule_text.c) ... what every word on a save calls it: "Run saved",
 * and "Dive saved" on the week's dive, a save of its own */
const char *capsule_saved_words(void);
const char *capsule_unsaved_words(void);
/* The news of that name waits or shows; it is taken back */
bool capsule_has(const char *name);
void capsule_drop(const char *name);
/* An alert shows now: wide, where a line leaves the picture's corners free */
bool capsule_alerts(void);
/* A line's picture alone, `t` frames into `frames`, over the picture at
 * (x0, y0), where no capsule runs (the Net Square) */
void capsule_line_draw(int x0, int y0, const CapsuleLine *line, int t, int frames);

/* An alert's parts, from its box's corner: room for an icon 23 x 22 at
 * (CAPSULE_ICON_X, CAPSULE_ICON_Y), a heading in small capitals, a name, and
 * its button over what it does; the width that takes */
#define CAPSULE_ICON_X 6
#define CAPSULE_ICON_Y 3
int capsule_alert_width(const char *heading, const char *name, const char *verb);
void capsule_alert_draw(int x, int y, const char *heading, const char *name, const char *verb);

/* What is drawn next kept inside `r`, a picture in the news; false: none
 * of it shows. NULL: inside the capsule again */
bool capsule_window(const SDL_Rect *r);

/* The run's song has its title told, once the map is clear for it */
void capsule_song(void);

/* After a frame of the game: `field`, the map is free for news. And a
 * frame the game is held under a screen of ours */
void capsule_frame(bool field);
void capsule_held(void);
/* The player's frame: true where the capsule holds the game */
bool capsule_input(void);
/* The game's keys, less those still held from the capsule */
uint32_t capsule_keys(uint32_t keys);
void capsule_draw(void);
/* The Net Square's frames run: lines that waited are news no more after them */
void capsule_away(void);
/* The game's scene left */
void capsule_leave(void);
/* "capsule off|song|news|open NAME|title|- t N w W h H waits N", a line's
 * words on "capsulesays", and open "player at BUTTON mode MODE heard 0|1";
 * reads only (docs/devtools/scenarios.md) */
void capsule_describe(FILE *f);

#endif
