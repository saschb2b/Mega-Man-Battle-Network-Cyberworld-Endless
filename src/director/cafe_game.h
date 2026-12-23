/* A short game chosen by the guest who brought it. The field is held
 * from the first look at the playfield until the last reaction has
 * wiped away. */
#ifndef CW_CAFE_GAME_H
#define CW_CAFE_GAME_H

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include "friends.h"

enum { CAFE_BARISTA = FRIEND_COUNT, CAFE_CONVERTER, CAFE_GAMES };
enum { PLAYING, WALK_AWAY, MISSED, DRAWN, WON };
/* The scene wipes in over the cafe and out again. A win stays up for
 * BN4's Fanfare (BN6's rings on into the wipe), any other reaction for
 * about a second. */
enum { WIPE = 14, CHEER = 104, SIGH = 56, SEEN = 20 };
enum { CONTACT = 36, CHASE = 66, REST = 36,
	GUST = 22, SPRAY = 24, PACK = 18, SHELF = 3, BAYS = 5 };

typedef struct {
	bool up, released;
	int who, face, round, result, finish, lane, age, turn, tick;
	int open, close, leave;   /* the wipes' frames, and the result the second one ends on */
	uint32_t was;
	uint64_t seen;            /* the last frame it ran on */
	struct { int tell, route, watch, caught; } tag;
	struct { int at[3], to[3], gone[3]; } patrol;   /* `gone` the tick a Catack went over the edge */
	struct { int col, dx, dy, range, last, step; unsigned fire; } crew;
	struct { int order[SHELF], choice, packed, fold, customer, reach; bool covered; } shop;
} CafeGame;

const CafeGame *cafe_game_view(void);
void cafe_game_start(int who, int round, unsigned beat);
void cafe_game_end(void);
bool cafe_game_playing(void);
int cafe_game_result(void);
int cafe_shop_customer(void);
void cafe_game_describe(FILE *f);
void cafe_scene_end(void);
enum { CLERK_READY = 0, CLERK_STARTLED = 1, CLERK_TOSS = 6, CLERK_BEND = 7, CLERK_REACH = 12 };
void cafe_clerk(int x, int y, int pose, int step);
void cafe_call(int face, int x, int y, int tick);
void cafe_mega(int x, int y, int pose, int step, bool flip);
int cafe_cheer(int t);
void cafe_mega_cheer(int x, int y, int t, bool flip);
void cafe_shadow(int x, int y, int w, int h, int lean);
int cafe_field_palette(int face);
/* ... and of a portrait */
int cafe_face_palette(int face);
void cafe_blob(int x, int y);
void cafe_actor(int face, int pose, int time, int x, int y, int jump);
struct Sprite *cafe_gutsman(void);
/* A scene `open` or, once that is not zero, `close` frames into its wipe:
 * false while none of it shows. Ends with the wipe's own edge. */
bool cafe_wipe_begin(int open, int close);
void cafe_wipe_end(void);
/* Draw inside `r` alone, NULL for the whole scene. A wipe cuts either. */
struct SDL_Rect;
void cafe_clip(const struct SDL_Rect *r);
void cafe_burst(int x, int y, int tick, bool water);
void cafe_caption(int x, int y, const char *s, bool gold);
void cafe_title(int x, int y, const char *s);
void cafe_key(int x, int y, bool lit);
void cafe_action(int x, int y, const char *verb);
bool cafe_can_shift(int at, int dir, int count);
void cafe_panel(int x, int y, int type, int side, int row);
bool tag_course(uint32_t *pixels);
void cafe_heart(int x, int y);
void tag_draw(const CafeGame *g, int x, int y);
void patrol_draw(const CafeGame *g, int x, int y);
void crew_draw(const CafeGame *g, int x, int y);
void shop_draw(const CafeGame *g, int x, int y);
bool crew_clear(const CafeGame *g, int x, int y);
int crew_ray(const CafeGame *g, int *target);
bool crew_crate(int x, int y);
#endif
