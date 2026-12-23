/* keynote_crowd.h. */
#include "keynote_crowd.h"

#include <stdint.h>
#include <stdlib.h>

#include "hall_map.h"
#include "keynote_cast.h"

enum { CHEER = 84, BEAT = 27 };              /* frames a cheer lasts, and between two hops of the dance */
enum { WAVES = 29 };                         /* a HeelNavi with both arms up (+ facing) */
enum { AISLE = 12, DOOR = 230, STROLL = 20, RUSH = 56 };   /* where they leave: down the runner, this far off its middle, to there; 16ths a frame */

static struct { CrowdMood mood; int t; } C;

/* Somebody's own number for the `n`-th time, 0 to 255: the same each time the show plays */
static int own(int who, int n) {
	uint32_t v = (uint32_t)(who * 167 + n * 61 + 13) * 2654435761u;
	return (int)(v >> 21 & 255);
}

static bool seated(int who) { return !cast_walks(who); }

static void face_stage(int who) { cast_turn(who, cast_seat_facing(who)); }

/* The way to another of them, as a facing: the picture's own directions (hall_map.h) */
static int towards(int who, int whom) {
	CastPlace a = cast_place(who), b = cast_place(whom);
	int u = (b.x + b.y) - (a.x + a.y), v = ((b.y - b.x) - (a.y - a.x)) / 2;
	if (abs(u) > 3 * abs(v)) return u > 0 ? 2 : 6;
	if (3 * abs(u) < abs(v)) return v > 0 ? 4 : 0;
	return v > 0 ? (u > 0 ? 3 : 5) : u > 0 ? 1 : 7;
}

/* ---- out and in ---- */

static void leave(int who) {
	CastPlace seat = cast_seat(who);
	bool right = cast_seat_facing(who) == 7;
	int along = right ? -seat.x : seat.y, deep = right ? -seat.y : seat.x;   /* (the left wing's own way: its rows run along y, `deep` off the stage) */
	int end = -deep - AISLE;                                               /* where its row meets the aisle */
	CastPlace legs[2] = { { (int16_t)deep, (int16_t)(end > along ? end : along), 0 } };
	int down = (DOOR - (legs[0].y - deep) / 2);
	legs[1] = (CastPlace){ (int16_t)(deep - down), (int16_t)(legs[0].y + down), 0 };
	for (int i = 0; right && i < 2; ++i) legs[i] = (CastPlace){ (int16_t)-legs[i].y, (int16_t)-legs[i].x, 0 };
	cast_walk(who, legs, 2, STROLL + own(who, 1) / 40);
}

static void come_back(int who) {
	CastPlace seat = cast_seat(who), at = cast_place(who);
	bool right = cast_seat_facing(who) == 7;
	CastPlace legs[2] = { right ? (CastPlace){ (int16_t)(at.x + (seat.y - at.y) * -1), seat.y, 0 } : (CastPlace){ seat.x, (int16_t)(at.y - (seat.x - at.x)), 0 }, seat };
	cast_walk(who, legs, 2, RUSH + own(who, 2) / 24);
}

/* ---- the moods ---- */

void crowd_mood(CrowdMood m) {
	C.mood = m;
	C.t = 0;
	for (int i = CAST_HALL; i < CAST_COUNT; ++i) {
		if (m == CROWD_LEAVES) leave(i);
		else if (m == CROWD_RETURNS) come_back(i);
		else if (m == CROWD_GASPS && seated(i)) cast_hop(i, 9, 1, own(i, 3) >> 6);
		else if (m == CROWD_LOOKS_UP && seated(i)) cast_turn(i, 0);
		else if (m == CROWD_FACES_US && seated(i)) cast_turn(i, 4);
		else if (m == CROWD_LOOKS_BACK && seated(i) && i != CAST_WILY) cast_turn(i, towards(i, CAST_WILY));
		else if (seated(i)) face_stage(i);
	}
}

/* Up and down, each in their own time; a HeelNavi waves */
static void cheer(int who) {
	int each = 17 + (own(who, 4) & 7), at = (C.t + own(who, 5)) % each;
	if (!at) cast_hop(who, 5 + (own(who, C.t / each) & 3), 1, 0);
	if (who == CAST_HEEL) cast_pose(who, WAVES + cast_seat_facing(who));
}

static void chat(int who) {
	int turn = (C.t + own(who, 6)) / 64, at = (C.t + own(who, 6)) % 64;
	if (at) return;
	cast_turn(who, own(who, turn) & 1 ? (own(who, turn) & 2 ? 2 : 6) : cast_seat_facing(who));
	if (own(who, turn) > 190) cast_hop(who, 4, 1, 12);
}

/* One half of them on a beat, the other on the next, and a turn to the side now and then */
static void dance(int who) {
	int beat = C.t / BEAT;
	if (C.t % BEAT || seated(who) == false) return;
	if ((beat ^ who) & 1) cast_hop(who, 6, 1, 0);
	cast_turn(who, (beat / 4) & 1 ? (beat & 1 ? 2 : 6) : cast_seat_facing(who));
	if (who == CAST_HEEL) cast_pose(who, WAVES + 2 * (beat & 3));
}

void crowd_frame(void) {
	for (int i = CAST_HALL; i < CAST_COUNT; ++i) {
		if (!seated(i)) continue;
		if (C.mood == CROWD_CHATS) chat(i);
		if (C.mood == CROWD_DANCES) dance(i);
		if (C.mood == CROWD_CHEERS || C.mood == CROWD_WILD) cheer(i);
		if (C.mood == CROWD_RETURNS) face_stage(i);
	}
	if (++C.t == CHEER && C.mood == CROWD_CHEERS) crowd_mood(CROWD_SITS);
}

bool crowd_walks(void) {
	for (int i = CAST_HALL; i < CAST_COUNT; ++i) if (cast_walks(i)) return true;
	return false;
}
