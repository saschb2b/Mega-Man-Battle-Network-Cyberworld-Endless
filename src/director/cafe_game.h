/* A short game chosen by the guest who brought it. The field is held
 * from the first look at the playfield until the last reaction. */
#ifndef CW_CAFE_GAME_H
#define CW_CAFE_GAME_H

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include "friends.h"

enum { PLAYING, WALK_AWAY, MISSED, DRAWN, WON };
enum { CONTACT = 36, CHASE = 66, REST = 36, QUAKE = 78, SLAM = 32, HIT = 65, WAVES = 5,
	GUST = 22, SPRAY = 24, PACK = 18, SHELF = 3, CROSSINGS = 3, BAYS = 5 };

typedef struct {
	bool up, released;
	int who, face, round, result, finish, lane, age, turn, tick;
	uint32_t was;
	struct { int tell, route, watch, caught; } tag;
	struct { int safe, strikes, step; bool hit; } quake;
	struct { int at[3], to[3]; } patrol;
	struct { int col, dx, dy, range, last, step; unsigned fire; } crew;
	struct { int order[SHELF], choice, packed; bool covered; } shop;
} CafeGame;

const CafeGame *cafe_game_view(void);
void cafe_game_start(int who, int round, unsigned beat);
void cafe_game_end(void);
bool cafe_game_playing(void);
int cafe_game_result(void);
void cafe_game_describe(FILE *f);
void cafe_scene_end(void);
void cafe_call(int face, int x, int y, int tick);
void cafe_mega(int x, int y, int pose, int step, bool flip);
void cafe_actor(int face, int pose, int time, int x, int y, int jump);
void cafe_burst(int x, int y, int tick, bool water);
void cafe_caption(int x, int y, const char *s, bool gold);
void cafe_title(int x, int y, const char *s);
void cafe_controls(int x, int y, const char *s);
void cafe_panel(int x, int y, int type, int side, int row);
void tag_draw(const CafeGame *g, int x, int y);
void quake_draw(const CafeGame *g, int x, int y);
void patrol_draw(const CafeGame *g, int x, int y);
void crew_draw(const CafeGame *g, int x, int y);
void shop_draw(const CafeGame *g, int x, int y);
int crew_ray(const CafeGame *g, int *target);
bool crew_crate(int x, int y);
#endif
