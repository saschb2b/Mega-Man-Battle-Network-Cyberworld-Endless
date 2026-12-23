/* The capsule's state, shared by its course (capsule.c), the player it opens
 * to (capsule_player.c) and its picture (capsule_draw.c). */
#ifndef CW_CAPSULE_STATE_H
#define CW_CAPSULE_STATE_H

#include "capsule.h"

enum { CAPSULE_NONE, CAPSULE_REST, CAPSULE_TELLS, CAPSULE_OPENED };

#define CAPSULE_REST_W 28   /* the song's note and its level, */
#define CAPSULE_LINE_H 15   /* ... and a line of news, as tall */
#define CAPSULE_OPEN_H 58
#define CAPSULE_BARS 3
#define CAPSULE_BAR_MOST 7
#define CAPSULE_COMES 6     /* frames its contents take to come up, */
#define CAPSULE_LATE 3      /* ... this many after the box has begun to move, */
#define CAPSULE_GOES 4      /* ... and to go */
#define CAPSULE_TITLE 170   /* the song's title told */

typedef struct { float at, v; } CapsuleSpring;

typedef struct {
	uint64_t frame;        /* the platform's frame it was last counted at: drawn on that one alone */
	bool field, quiet;     /* MegaMan is free: its button works; ... and nothing else is told: news come */
	int show, was, t;      /* what it shows, what it showed before, and for how many frames */
	int go;                /* frames left of it going, while the box takes the next one's shape */
	CapsuleSpring x, y, half, h;   /* the box: its middle, its top, half its width, its height */
	SDL_Rect grown;        /* the box once grown to what it shows, on the picture: its contents' place */
	int title;             /* frames left of the song's title, */
	bool told;             /* ... which waits for a free map */
	uint8_t bar[CAPSULE_BARS];     /* the song's level, in pixels */
	int dim;               /* the picture round the open capsule, darker */
	uint32_t hush;         /* the game's keys held since it closed */
	CapsuleNews now;        /* the news it shows */
} Capsule;
extern Capsule cap;

/* the box now, on the picture */
SDL_Rect capsule_box(void);
/* the width of the song's line, its title told or its note and level alone */
int capsule_song_width(bool title);

/* One frame of the way its box takes to `to`, a little past it and back */
void capsule_spring(CapsuleSpring *s, float to);

/* ---- its parts, as they are told to look (capsule_draw.c) ---- */

/* The box: a dark edge on any ground, a line in its news' colour, and its
 * own dark ground, each round within the last; and that ground over what it
 * holds, less as this comes up, 0-255 */
void capsule_shape(SDL_Rect r, SDL_Color rim);
void capsule_veil(SDL_Rect r, int up);
/* The song's note at its left end and its level at its right, wherever
 * they are; `open` 256ths of the way from its line to the player */
typedef struct { uint8_t bar[CAPSULE_BARS]; int open, alpha; bool on; } CapsuleMarks;
void capsule_marks(SDL_Rect box, const CapsuleMarks *m);
/* capsule_alert_draw's, in a box `w` wide */
void capsule_alert_words(int x, int y, int w, const char *heading, const char *name, const char *verb);

/* ---- the player (capsule_player.c) ---- */

/* Its face: a song's title, frames since it came on (CAPSULE_SLIDE: in its
 * place) and from which side, its game (-1 none), gold words beside that
 * (NULL none), and its buttons: the one in focus and the one lit (-1 none) */
#define CAPSULE_SLIDE 8
enum { CAPSULE_MODE, CAPSULE_BACK, CAPSULE_PLAY, CAPSULE_NEXT, CAPSULE_LIST, CAPSULE_BUTTONS };
typedef struct { const char *name, *under; int slide, way, game, at, lit, mode; bool songs, heard; } CapsuleFace;
void capsule_face_draw(int x, int y, const CapsuleFace *f);

/* Opened by its button (the focus on one of its own) or by a tap */
void capsule_player_open(bool key);
/* Its frame: false once it is left */
bool capsule_player_keys(void);
/* Closed: what was tried is quiet again, what was chosen kept; true where
 * the Jukebox has opened in its place */
bool capsule_player_close(void);
/* ... its contents from the grown box's corner */
void capsule_player_draw(int x, int y);
void capsule_player_describe(FILE *f);

#endif
