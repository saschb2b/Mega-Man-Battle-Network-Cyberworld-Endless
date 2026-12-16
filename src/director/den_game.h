/* Each host has its own challenge. The meadow and emulated game
 * underneath are held while playing. */
#ifndef CW_DEN_GAME_H
#define CW_DEN_GAME_H

#include "den.h"

enum {
	DIG = 1, RALLY = 23, MANOR = 12, CASTLE = 4, SCHOOL = 2,
	PINBALL = 27, LUNCH = 11, BOUNCE = 6,
	GARDEN_GAMES = 2, TRIP_FIRST = 5, DEN_GAMES = 8,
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

/* Judge Tree. Geometry is shared by the table and the drawing. */
enum {
	PIN_BALLS = 3, PIN_COURTS = 4, PETALS = 4, PIN_LEFT = 36, PIN_RIGHT = 204, PIN_TOP = 25,
	PIN_RISE = 116, PIN_SLOPE = PIN_RISE + 96, PIN_HINGE = 65, PIN_AXIS = PIN_RISE + 121,
	PIN_RADIUS = 9, PIN_BUD = 10, PIN_POST = 12, PIN_SHOOT = PIN_AXIS - 3,
	PIN_FLIP = 5, PIN_LOST = 42, PIN_BLOOM = 60
};
enum { PIN_SERVE, PIN_CURL, PIN_FREE, PIN_DRAIN, PIN_GATE };
typedef struct { float x, y; } DenPinPoint;
typedef struct {
	DenPinPoint pos, speed, anchor, trail[5];
	float scroll;
	int mode, tick, balls, lit, gates, still, aim, flip[2], flash[PETALS], kick[2];
	bool returned;
} DenPinball;

enum { DISHES = 5, COOK = 180, SERVE = 42, HEAT = 120, FLARE = 8 };
typedef struct {
	int order[DISHES], dish, tick, heat, flame, good, grade[DISHES];
} DenLunch;

enum { HOP_READY, HOP_LIFT, HOP_FLY, HOP_HIT, HOP_MISS };
enum { FLOATS = 12, HOP_AIR = 60, HOP_LAND = 23, HOP_DIVE = 45, TANK_LEFT = 36, TANK_RIGHT = 204 };
typedef struct {
	int mode, x, dx, target, center, sway, radius, tick, from, course[FLOATS], gain, lives;
} DenBounce;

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
		DenPinball pin;
		DenLunch lunch;
		DenBounce bounce;
	};
} DenGame;

int den_host(int index);
int den_host_index(int ai);
int den_game_best(int ai);
int den_window_count(const DenGame *g);
void den_story_start(DenGame *g);
bool den_story_play(DenGame *g, uint32_t now, uint32_t held);
void den_pin_start(DenGame *g);
bool den_pin_play(DenGame *g, uint32_t now, uint32_t held);
DenPinPoint den_pin_tip(int side, int lift);
DenPinPoint den_pin_post(int side);
DenPinPoint den_pin_flower(const DenGame *g, int index);
void den_pin_picture(const DenGame *g, int x, int y);
void den_trip_start(DenGame *g);
bool den_trip_play(DenGame *g, uint32_t now, uint32_t held);
void den_trip_describe(const DenGame *g, FILE *f);
void den_trip_picture(const DenGame *g, int x, int y);
void den_trip_keepsakes(int x, int y, int dy);
bool den_stoke(const DenGame *g);
extern const int den_grade_time[4];
int den_heat_target(int order);
int den_heat_band(const DenGame *g);
bool den_steer(const DenGame *g, int dir);
void den_story_picture(const DenGame *g, int x, int y);
void den_story_describe(const DenGame *g, FILE *f);

bool den_game_fire(const DenGame *g);
bool den_game_move(const DenGame *g, int dir);
int den_game_multiplier(const DenGame *g);
bool den_game_window(const DenGame *g);
void den_game_picture(const DenGame *g, int x, int y);
#endif
