/* The run's Glitch layer in the generator (net_glitch.h;
 * docs/game/glitch-layer.md): its copy at the Glitch layer's heart, and its
 * data pulled from deeper; its way in is the exit pad's fork of the layer
 * that holds it (docs/game/ways-on.md). */
#include "net_glitch.h"

#include <stdlib.h>
#include <string.h>

#include "net_detours.h"
#include "net_gen.h"
#include "net_landmarks.h"

/* A circuit split open around the copy. Read from the entrance towards
 * the back. A straight walk down its middle, the two stubs out of step,
 * the outer arms reaching back past the copy across a channel of sky. */
static const char *const forked[] = {
	"...#...",
	"...#...",
	"..##...",
	"#..##..",
	"#.###.#",
	"#.###.#",
	"#.###.#",
	"###.###",
};
static const char *const narrow[] = {
	"..#..",
	"..#..",
	"#.#..",
	"#.#.#",
	"#####",
	".###.",
};

/* From the mouth, k steps along the approach and s to its side. Leave
 * a panel of void all around it. Nothing joins except at the mouth. */
static bool room_for(const NetHeart *a) {
	int dx = dir_dx[a->dir], dy = dir_dy[a->dir];
	int r = a->radius;
	for (int k = 1; k <= 2 * r + 3; ++k) {
		int side = k == 1 ? 1 : r + 1;
		for (int s = -side; s <= side; ++s) {
			int x = a->x + k * dx - s * dy, y = a->y + k * dy + s * dx;
			if (!ng_void_cell(x, y) || ng_prop_at_cell(x, y)) return false;
			/* Most of the map is built inside a smaller window. Here
			 * its actual tile budget decides how far it can extend. */
			if (x < 2 || x >= MAP_W - 2 || y < 2 || y >= MAP_H - 2) return false;
		}
	}
	return true;
}

/* Probe the real silhouette against the map budget. Only the successful
 * pick is reserved, including the walk onto it and the void in its arms. */
static void carve(const NetHeart *a, bool build, bool keep) {
	int dx = dir_dx[a->dir], dy = dir_dy[a->dir], r = a->radius;
	const char *const *rows = r == 3 ? forked : narrow;
	for (int k = 1; k <= 2 * r + 2; ++k)
		for (int s = -r; s <= r; ++s) {
			int x = a->x + k * dx - s * dy, y = a->y + k * dy + s * dx;
			if (rows[k - 1][s + r] == '#') layer.cell[y][x] = build ? C_PATH : C_VOID;
			if (keep && (k > 1 || !s)) ng_reserved[y][x] = 1;
		}
}

/* Favour the deepest detour, a walk already lined up with the approach
 * and a view up the screen into the circuit. No new random draws. */
static bool heart_site(int radius, NetHeart *best) {
	int high = -1;
	for (int y = 0; y < MAP_H; ++y)
		for (int x = 0; x < MAP_W; ++x) {
			if (ng_detour[y][x] < 1 || layer.level[y][x] || !ng_cell_free(x, y) || ng_near_stair(x, y)) continue;
			for (int d = 0; d < 4; ++d) {
				int bx = x - dir_dx[d], by = y - dir_dy[d];
				int lined = ng_floor_cell(bx, by) && ng_detour[by][bx] < ng_detour[y][x];
				int score = 4 * ng_detour[y][x] + 3 * lined + (d == DIR_W || d == DIR_N);
				NetHeart a = { x, y, d, radius };
				if (score <= high || !room_for(&a)) continue;
				carve(&a, true, false);
				bool fits = ng_fits(layer.rise);
				carve(&a, false, false);
				if (!fits) continue;
				*best = a;
				high = score;
			}
		}
	return high >= 0;
}

/* The tile picker may mend the rest of the floor. Keep the two channels
 * and the stubs in the silhouette, including on a second look. */
void layer_keep_heart(uint8_t keep[MAP_H][MAP_W]) {
	const NetHeart *a = &layer.heart;
	if (!a->radius) return;
	int dx = dir_dx[a->dir], dy = dir_dy[a->dir];
	for (int k = 1; k <= 2 * a->radius + 2; ++k)
		for (int s = -a->radius; s <= a->radius; ++s)
			if (k > 1 || abs(s) <= 1) keep[a->y + k * dy + s * dx][a->x + k * dx - s * dy] = 1;
}

/* An approach of its own. If the last layout still has no space, keep
 * the copy at the far end of an existing detour or in a spare room. */
void ng_place_copy(const int *order, int n, int *next) {
	NetHeart *a = &layer.heart;
	if (heart_site(3, a) || heart_site(2, a)) {
		carve(a, true, true);
		ng_reserved[a->y][a->x] = 1;
		int k = a->radius + 3;
		ng_add_obj(OBJ_COPY, a->x + k * dir_dx[a->dir], a->y + k * dir_dy[a->dir]);
		ng_measure_detours();
		return;
	}
	static uint8_t taken[MAP_W * MAP_H];
	memset(taken, 0, sizeof taken);
	DetourEnd end;
	int x, y;
	if (ng_detour_end(DETOUR_BLUE, taken, &end) && ng_add_obj(OBJ_COPY, end.x, end.y)) return;
	ng_place(OBJ_COPY, order, n, *next, &x, &y);
	++*next;
}

/* A Glitch layer's data pulled from deeper in the Net, by how far off the
 * way each lies: an act deeper on a detour, two acts at its far end or
 * past a set piece's lock, and the farthest of them two acts deeper on
 * any layout */
void ng_glitch_deep(void) {
	int far = -1, far_d = 0;
	for (int i = 0; i < layer.nobj; ++i) {
		NetObj *o = &layer.obj[i];
		if (o->type != OBJ_MYSTERY) continue;
		int d = ng_detour[(int)o->y][(int)o->x];
		o->deep = d == 0 ? 0 : d > 0 && d < DETOUR_FAR ? 3 : 6;
		if (d > far_d) { far_d = d; far = i; }
	}
	if (far >= 0) layer.obj[far].deep = 6;
}
