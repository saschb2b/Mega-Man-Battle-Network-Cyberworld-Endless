/* A short game with one resident. Its clock only runs while the
 * meadow and the emulated game underneath are both held. */
#ifndef CW_DEN_GAME_H
#define CW_DEN_GAME_H

#include "den.h"

enum {
	DIG = 1, RALLY = 23, BEAT = 32, PERIOD = 64, GRACE = 9,
	GOAL = 3, INTRO = 64, WIPE = 14, PRIZE = 26, AGAIN = 46, RETURN = 30, LANE = 31
};

typedef struct {
	Anim host, gem;
	int ai, time, phase, hits, close, won, hit, miss;
	int lane, target, glide, travel;
	bool mirrored;
} DenGame;

bool den_game_move(const DenGame *g, int dir);
bool den_game_window(const DenGame *g);
void den_game_picture(const DenGame *g, int x, int y);
#endif
