/* The way home (docs/game/friend-duties/the-way-home.md), shared by its
 * parts: Yai's map of a layer (duty_glide_map.c), who walks it and how
 * (duty_glide_walk.c), the round (duty_glide.c), its picture
 * (duty_glide_draw.c) and what is said (duty_glide_words.c). The map and
 * the walk know neither the game nor the screen. */
#ifndef CW_DUTY_GLIDE_H
#define CW_DUTY_GLIDE_H

#include <stdbool.h>
#include <stdint.h>

#include "net.h"
#include "patrol_crew.h"

/* ---- the map: lanes of floor between the spots where they meet ---- */

enum { GLIDE_SPOTS = 40, GLIDE_LANES = 56, GLIDE_WAYS = 6, GLIDE_CELLS = 1600 };

/* A way is a lane and the end it is entered by: 2 * lane, one more from
 * its far end. `way ^ 1` leads back along it. */
typedef struct {
	uint8_t x, y;                /* its panel */
	uint8_t ways;                /* how many lanes leave it: one a dead end, three a fork */
	uint8_t way[GLIDE_WAYS];     /* clockwise */
	int8_t dx[GLIDE_WAYS], dy[GLIDE_WAYS];   /* where each heads, on the grid */
	int8_t turn[GLIDE_WAYS][GLIDE_WAYS];     /* in by one, out by another: 0 straight on, 100 a half turn, to the right above 0 */
} GlideSpot;

typedef struct { uint8_t end[2]; uint16_t at, len; } GlideLane;   /* its panels, both spots' among them */

typedef struct {
	GlideSpot spot[GLIDE_SPOTS];
	GlideLane lane[GLIDE_LANES];
	uint16_t cell[GLIDE_CELLS];   /* y * MAP_W + x */
	int spots, lanes, cells, home;
	uint8_t floor[MAP_H][MAP_W];  /* what she draws: 1 floor, 2 raised */
	int left, right, top, foot;   /* how far it reaches: x - y and x + y */
} GlideMap;

/* The layer's floor as far as a walk from its arrival goes, nothing
 * locked away or secret on it. False where it is too plain or too much. */
bool glide_map_read(GlideMap *m);
/* One of yesterday's instead, for a layer with nowhere to get lost */
bool glide_map_old(GlideMap *m, unsigned which);
static inline int glide_from(const GlideMap *m, int way) { return m->lane[way >> 1].end[way & 1]; }
static inline int glide_to(const GlideMap *m, int way) { return m->lane[way >> 1].end[!(way & 1)]; }
static inline int glide_len(const GlideMap *m, int way) { return m->lane[way >> 1].len - 1; }
/* Panel `k` of the way on, 0 the spot it leaves */
static inline int glide_cell(const GlideMap *m, int way, int k) {
	const GlideLane *l = &m->lane[way >> 1];
	return m->cell[l->at + (way & 1 ? l->len - 1 - k : k)];
}

/* ---- the walk: who they are is what they do at a fork ---- */

enum { STRAIGHT_ON, ALWAYS_RIGHT, ALWAYS_LEFT, UPSIDE_DOWN, SHINY, EVERY_SECOND, TIRED, SLEEPY, DELIVERY, CONTRARY, TOUR, HABITS };
enum { GLIDE_STEPS = 60, GLIDE_SIGNS = 3 };
/* NOT_ALL: home without everybody, or before he had been where he was to go */
enum { GOT_HOME, NOT_ALL, DEAD_END, IN_CIRCLES, SAT_DOWN };
/* What happens where a way ends */
enum { NOTHING, TOOK_SIGN, TOOK_WRONG, PASSED_SIGN, NO_SIGN, FOUND_IT, LOST_ONE, ARRIVED, BUMPED, BEEN_HERE, SITS };

typedef struct {
	int8_t sign[GLIDE_SPOTS];     /* the way each spot's sign points, an index of its ways, -1 none */
	uint64_t shiny;               /* the dead ends with something for them there, a bit a spot */
	int start, habit, far;        /* `far`: the panels a tired one walks */
} GlidePuzzle;

typedef struct {
	uint8_t way[GLIDE_STEPS];     /* the ways taken one after the other */
	uint8_t then[GLIDE_STEPS];    /* and what happens at the end of each */
	int n, end, lost;
	int doubt;                    /* how often their habit alone had no clear answer */
} GlideRoute;

void glide_walk(const GlideMap *m, const GlidePuzzle *p, GlideRoute *r);
/* The fewest signs that bring them home, more than `most` where none do.
 * `at` and `way`, where asked for: the first of them */
int glide_least(const GlideMap *m, GlidePuzzle *p, int most, int *at, int *way);
/* Panels from a spot to home, and the way to take there, an index */
int glide_far(const GlideMap *m, int spot, int *way);
/* A start and `signs` for this habit on that map, the best there is for
 * `seed`: how good a round it makes, 0 nothing to solve, below GLIDE_GOOD
 * one that anybody's first idea solves */
enum { GLIDE_GOOD = 150 };
int glide_deal(const GlideMap *m, GlidePuzzle *p, int habit, uint32_t seed, int *signs);

/* The nearest of `stops` (a bit a spot) in that direction on the screen,
 * -1 where there is none */
int glide_next(const GlideMap *m, uint64_t stops, int from, int right, int down);

/* ---- the round (duty_glide.c) ---- */

enum { GLIDE_PATH = 700, GLIDE_CROWD = 6, GLIDE_WALKS = 3, GLIDE_GROUPS = 12 };
enum { PLANNING, WALKING, STUCK, COMING_BACK, ALL_HOME, GIVEN_UP };
/* A sign on its way from Glide's hands, and back */
enum { FLIGHT = 16, SEND_OFF = 26, WARN_T = 110 };
/* 256ths of a panel between two of them; Yai's marks on the map at the end */
enum { GLIDE_GAP = 2 * 256, MARK_FROM = 60, MARK_EACH = 9, MARK_BACK = 44, GLIDE_MARKS = 12 };
/* GutsMan beams in after a third walk, and out again with all of them */
enum { GUTS_COMES = 34, GUTS_GOES = 108 };

typedef struct {
	GlideMap map;
	GlidePuzzle puzzle;
	GlideRoute route;
	bool real;                    /* it is this layer's map */
	int group, crowd;             /* who they are (duty_glide_words.c), how many */
	int signs, left;              /* they have, and still in his hands */
	int phase, age, tick;
	int cursor, was, moved;       /* the spot under it, the one before, frames since */
	int walks, walk;              /* finished, and the one that brought everybody home */
	struct { int spot, age; bool up; } fly;
	int turned;                   /* frames since a sign was turned */
	int warned, leaving;          /* frames since Glide showed what he has left, since B asked */
	int hint;                     /* a fork Yai points at, -1 */
	uint16_t cell[GLIDE_PATH];    /* the way they take, panel by panel */
	int panels, ends[GLIDE_STEPS];   /* its length, and where each of its ways ends */
	int at, step, pause, event;   /* how far the first one is, 256 a panel; the way he is on; standing there, and why */
	int speed, quiet;             /* 256ths a frame; frames since the last event */
	int in, came;                 /* counted at home, and frames since the last */
	int empty;                    /* frames since he had none left to give */
	bool hurry;
	struct { uint16_t cell; uint8_t colour; } mark[GLIDE_MARKS];   /* this layer's Mystery Data, for the end */
	int marks;
	uint64_t trod[MAP_H];         /* the panels of the last walk */
} GlideRound;

const GlideRound *glide_round(void);
/* How long they cheer: her marks one by one, and back to them */
int glide_cheers(const GlideRound *g);
/* Where walker `i` is on the way, 256 a panel */
int glide_walker(const GlideRound *g, int i);
/* Their number `i` stays where he is, at that fork */
bool glide_left(const GlideRound *g, int i);
void glide_draw(int x, int y);
void glide_shut(void);
/* A sign on its post, its foot at (x, y), pointing along (dx, dy) of the grid, as tall as a Navi's shoulder */
void glide_post(int x, int y, int dx, int dy);

/* ---- what is said (duty_glide_words.c) ---- */

typedef struct {
	int habit, crowd;
	uint8_t face[GLIDE_CROWD], pal[GLIDE_CROWD];   /* on the map, and the field palette */
	const char *lost, *thanks;                     /* Yai about them, and once they are home */
	const char *habit_line, *fork, *sign, *stuck, *home;
} GlideGroup;
const GlideGroup *glide_group(int n);
const char *glide_yai(const GlideRound *g);
const char *glide_says(const GlideRound *g);
const char *glide_guts(void);
/* Beside them on the layer: the question (`again` once he has heard it),
 * how it went (`back` after a CONTINUE), good-bye. At the cafe, in town */
const char *glide_ask(bool again, int group);
const char *glide_tell(int how, bool back);
const char *glide_bye(int how);
const char *glide_news(void);
const char *glide_town(void);

/* ---- afterwards (duty_glide_after.c) ---- */

/* What they keep of a round that is over, for the rest of this act */
void glide_keep(const GlideRound *g);
/* The group they had last, -1 none, and the walk it got home on, 0 the first */
int glide_last(void);
int glide_last_walk(void);
/* ... and it was on yesterday's map, with no sign on the layer */
bool glide_last_old(void);
/* Yai has marked this layer's Mystery Data on MegaMan's map, and knows
 * what is in it */
bool glide_marked(void);
bool glide_opened(void);
/* The player's own signs on the layer's floor and whoever got home beside
 * Glide: where they are, and those from one row of the picture to another */
void glide_place(const Patrol *p);
void glide_behind(const Patrol *p, int x, int y, int from, int to);
void glide_after_describe(FILE *f);

#endif
