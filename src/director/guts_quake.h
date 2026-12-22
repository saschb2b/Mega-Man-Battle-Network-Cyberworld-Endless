/* GutsMan's practice bout. A blow takes one bar of its song: he calls it,
 * the hammer shakes the rocks loose, MegaMan steps left or right and they
 * land beside him. */
#ifndef CW_GUTS_QUAKE_H
#define CW_GUTS_QUAKE_H

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

/* Tournament Bout keeps 140 beats a minute. Count a beat in 360 parts and
 * a frame is 14 of them. A blow's beats are counted from its bar line. */
enum { QUAKE_FRAME = 14, QUAKE_BEAT = 360, QUAKE_BAM = QUAKE_BEAT, QUAKE_STEP = 2 * QUAKE_BEAT,
	QUAKE_CRASH = 3 * QUAKE_BEAT, QUAKE_BAR = 4 * QUAKE_BEAT };
/* A step counts within nine frames of its beat, and is spot on within three */
enum { QUAKE_BLOWS = 5, QUAKE_GRACE = 9 * QUAKE_FRAME, QUAKE_SPOT_ON = 3 * QUAKE_FRAME };
enum QuakeStep { QUAKE_WAIT, QUAKE_DODGE, QUAKE_EARLY, QUAKE_WRONG, QUAKE_LATE };

typedef struct {
	int round, blow, target, safe, lane;   /* columns of MegaMan's side: `target` the one the blow found him in */
	int clock, before, at;                 /* the song's place now and a frame ago, the blow's bar line */
	int tapped, way;                       /* when MegaMan moved, from the bar line, and left -1 or right 1 */
	int struck, over;                      /* frames since a rock found him, and since the last blow */
	unsigned hits, sharp;                  /* a bit a blow: it landed, or he was spot on */
	enum QuakeStep judge;
	bool on, waited, alone;                /* begun, held a frame for the song, given it up */
} GutsQuake;

void guts_quake_start(int round);
void guts_quake_tick(void);
void guts_quake_keys(uint32_t keys, uint32_t press);
int guts_quake_result(void);
const GutsQuake *guts_quake_view(void);
/* Where the blow is, from its bar line. Below 0 its count in. */
int guts_quake_time(void);
/* A rock's height over its panel in pixels at `time`. It strikes from 30
 * up, about MegaMan's height, as BN4's does (BN4_GUTS_ROCK_FALL). */
int guts_quake_height(int time);
enum { QUAKE_ABOVE = 130, QUAKE_HELMET = 30 };
/* The stands' own animation, up on the beat (backdrop_draw's frame) */
int guts_quake_crowd(void);
void guts_quake_draw(int x, int y);
void guts_quake_describe(FILE *f);

#endif
