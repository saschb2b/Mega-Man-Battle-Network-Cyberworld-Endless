/* The stop of ChargeMan's train in a layer's exit room (run.h's
 * run_train_at; docs/game/field-games.md, The train): his departure board
 * past the room's back edge, as the originals stand their signs, and he
 * before it, so the train is seen before the pad asks. In a small room
 * with ways in on both its back edges he stays away, and the board stands
 * alone. */
#include "net_station.h"

#include <stdlib.h>
#include <string.h>

#include "net_gen.h"
#include "net_landmarks.h"
#include "run.h"

#define OFF_PAD 2   /* the panels a walk from him to the pad takes: on most, a pad's own platform three panels a side, he has a corner */

int ng_station_npcs(int depth, int kind) { return kind == LAYER_NORMAL && run_train_due(depth) ? 2 : 0; }

/* Panel `u` of room m's back edge, its -x side's (faces FACES_X, towards
 * +x) or its -y side's, `out` panels past it */
static void past_edge(const Room *m, int faces, int u, int out, int *x, int *y) {
	*x = faces == FACES_X ? m->x - out : u;
	*y = faces == FACES_X ? u : m->y - out;
}

/* Whether his board has its place past the edge there, void with none of
 * the area's props on it: 2 with the void all round it, as deep as the
 * originals leave it behind their signs, 1 with floor or a prop close by,
 * 0 none */
static int board_fits(const Room *m, int faces, int u) {
	int fits = 2;
	for (int out = 1; out <= 2; ++out)
		for (int a = -1; a <= 1; ++a) {
			int x, y;
			past_edge(m, faces, u + a, out, &x, &y);
			if (ng_void_cell(x, y) && !ng_prop_at_cell(x, y)) continue;
			if (out == 1 && !a) return 0;
			fits = 1;
		}
	return fits;
}

/* ... and he before it: off the way and its mouths, apart from anyone else
 * to talk to, off what a set piece or the area's game needs (`keep`) */
static bool he_fits(int x, int y, uint8_t keep[MAP_H][MAP_W]) {
	return !keep[y][x] && !ng_hushed[y][x] && ng_cell_free(x, y) && !layer_on_way(x, y) && !ng_beside_narrow(x, y) && !ng_by_walkway(x, y) &&
		!ng_near_talker(x, y) && !ng_cuts_way(x, y);
}

void ng_place_station(int depth, int kind) {
	int npcs = ng_station_npcs(depth, kind);
	if (!npcs || !run_train_at(depth) || ng_npcs_for(npcs) < npcs) return;
	static uint8_t keep[MAP_H][MAP_W];
	memset(keep, 0, sizeof keep);
	layer_keep_game(keep);
	const Room *m = &layer.rooms[layer.exit_room];
	int best = 0, at_x = 0, at_y = 0, param = 0;
	for (int faces = FACES_X; faces <= FACES_Y; ++faces) {
		int from = faces == FACES_X ? m->y : m->x, to = from + (faces == FACES_X ? m->h : m->w);
		for (int u = from; u < to; ++u) {
			int x, y;
			past_edge(m, faces, u, 0, &x, &y);
			int far = abs(x - m->ax) + abs(y - m->ay), fits = board_fits(m, faces, u);
			if (far < OFF_PAD || !fits || !ng_floor_cell(x, y) || layer.level[y][x]) continue;
			/* (he before all, then nothing of a game's to hide the board, then the board well clear, then the pad close by) */
			bool he = he_fits(x, y, keep);
			int good = (4 * he + 2 * !keep[y][x] + fits) * (MAP_W + MAP_H) - far;
			if (good <= best) continue;
			best = good;
			at_x = x;
			at_y = y;
			param = faces | (he ? 0 : TRAIN_BOARD_ALONE);
		}
	}
	NetObj *o = best ? ng_add_obj(OBJ_TRAIN, at_x, at_y) : NULL;
	if (!o) return;
	o->param = param;
	o->solid = !(param & TRAIN_BOARD_ALONE);
}
