/* Each host has its own challenge. The meadow and emulated game
 * underneath are held while playing. */
#ifndef CW_DEN_GAME_H
#define CW_DEN_GAME_H

#include "den.h"

enum {
	DIG = 1, RALLY = 23, MANOR = 12, CASTLE = 4, SCHOOL = 2,
	GARDEN_GAMES = 2, DEN_GAMES = 5,
	INTRO = 64, WIPE = 14, AGAIN = 46,
	BEAT = 32, PERIOD = 64, GRACE = 9, SWINGS = 6, RARE_DEPTH = 24,
	RALLY_TIME = 18 * 60, LANE = 31, CHANNEL = 108, MUZZLE = 172,
	WICKS = 8, GUARDS = 10, NOTES = 7, CHANCES = 2,
	WIDE = 1, LONG_CUT = 2
};
enum { ECHO_READY, ECHO_WATCH, ECHO_REPLY, ECHO_MISS, ECHO_DONE };

typedef struct {
	int age, travel, splash;
	bool pair, broken;
} DenCrystal;

typedef struct {
	int col, row, moves, par, cast;
	unsigned lights;
} DenManor;

typedef struct {
	Anim blade;
	int wave, tick, limit, cut, swing, gain;
	int gem[4];  /* centre, north, south, east */
} DenCastle;

typedef struct {
	Anim fish[4];
	int tune[NOTES], length, index, mode, age, lives, flash, last;
} DenSchool;

typedef struct {
	Anim host, gem;
	int ai, time, phase, hits, close, finish, points, chain;
	bool started, record;
	/* Dig. One tap commits a swing. */
	int swings, rest, error, gain, dust;
	bool tapped;
	/* Rally. Each lane keeps moving while another is under fire. */
	DenCrystal row[3];
	int lane, glide, elapsed, next, wave, shot, flight, round;
	union {
		DenManor manor;
		DenCastle castle;
		DenSchool school;
	};
} DenGame;

int den_host(int index);
int den_host_index(int ai);
int den_game_best(int ai);
int den_window_count(const DenGame *g);
void den_story_start(DenGame *g);
bool den_story_play(DenGame *g, uint32_t now);
void den_story_picture(const DenGame *g, int x, int y);
void den_story_describe(const DenGame *g, FILE *f);

bool den_game_fire(const DenGame *g);
bool den_game_move(const DenGame *g, int dir);
int den_game_multiplier(const DenGame *g);
bool den_game_window(const DenGame *g);
void den_game_picture(const DenGame *g, int x, int y);
#endif
