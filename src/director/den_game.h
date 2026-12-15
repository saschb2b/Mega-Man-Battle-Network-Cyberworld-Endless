/* Each host has its own challenge. The meadow and emulated game
 * underneath are held while either game is running. */
#ifndef CW_DEN_GAME_H
#define CW_DEN_GAME_H

#include "den.h"

enum {
	DIG = 1, RALLY = 23, INTRO = 64, WIPE = 14, AGAIN = 46,
	BEAT = 32, PERIOD = 64, GRACE = 9, SWINGS = 6, RARE_DEPTH = 24,
	RALLY_TIME = 18 * 60, LANE = 31, CHANNEL = 108, MUZZLE = 172
};

typedef struct {
	int age, travel, splash;
	bool pair, broken;
} DenCrystal;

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
} DenGame;

bool den_game_fire(const DenGame *g);
bool den_game_move(const DenGame *g, int dir);
int den_game_multiplier(const DenGame *g);
bool den_game_window(const DenGame *g);
void den_game_picture(const DenGame *g, int x, int y);
#endif
