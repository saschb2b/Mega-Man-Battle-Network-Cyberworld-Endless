/* Synthetic source maps, without ROM data. */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "aquarium.h"
#include "bn4.h"
#include "bn4_net.h"
#include "circuit.h"
#include "decor.h"
#include "debug.h"
#include "judge_tree.h"
#include "legal.h"
#include "netmap_parts.h"
#include "panels.h"
#include "props.h"
#include "rim_runs.h"
#include "rom.h"
#include "stairs.h"
#include "tilemap.h"
#include "tiles_learn.h"
#include "tiles_parts.h"

/* A five-panel plate with a one-panel approach. */
static int net_plate(int a, int b, const void *ctx) {
	if (abs(a) <= 2 && abs(b) <= 2) return TILE_A;
	return a > 2 && a < 7 && !b ? TILE_B : TILE_VOID;
}

static void test_bn4_net(void) {
	enum { W = 160, H = 120, N = W * H };
	static uint16_t src[2][N], map[2 * N];
	for (int i = 0; i < N; ++i) {
		src[0][i] = 11;
		src[1][i] = 22;
	}
	/* The raised roads in the countries come from the first plane. */
	src[0][(352 / 8 + 1) * W + 832 / 8] = 33;
	src[0][296 / 8 * W + 816 / 8] = 33;
	AreaSrc s = { .rom = 1 + XROM_BN4_RED_SUN_US, .tw = W, .th = H, .layers = 2, .tile = { src[0], src[1] } };
	static const int looks[][4] = {
		{ BN4_GROUP_UNDERNET, BN4_MAP_BLACK_EARTH + 1, 4, 12 },
		{ BN4_GROUP_COUNTRIES, 0, 12, 12 }, { BN4_GROUP_COUNTRIES, 1, 20, 12 },
		{ BN4_GROUP_COUNTRIES, 3, 12, 20 }, { BN4_GROUP_UNDERNET, 3, 12, 20 },
		{ BN4_GROUP_TOWN, 3, 20, 12 }
	};
	for (size_t i = 0; i < sizeof looks / sizeof *looks; ++i) {
		s.group = looks[i][0];
		s.number = looks[i][1];
		TileGrid g = { W, H, looks[i][2], looks[i][3] };
		Bn4Net *art = bn4_net_learn(&s);
		assert(art);
		memset(map, 0, sizeof map);
		bn4_net_draw(art, &g, net_plate, NULL, map);
		int cx = W * 4 + g.ex + g.ey + 32, cy = H * 4 + (g.ey - g.ex) / 2 + 4;
		int at = cy / 8 * W + cx / 8;
		assert((map[at] & 1023) == 11);
		/* Black Earth has no disc. The eye is on the other plane. */
		assert((map[N + at] & 1023) == (i == 0 ? 0 : i == 4 ? 22 : 11));
		assert(!map[0] && !map[N]);
		if (i == 1 || i == 3 || i == 4) {
			memset(map, 0, sizeof map);
			bn4_net_draw(art, &g, net_plate, net_plate, map);
			assert((map[at] & 1023) == (i == 4 ? 22 : 33) && !map[N + at]);
		}
		free(art);
	}
	s.rom = 0;
	assert(!bn4_net_learn(&s));
	s.rom = 1 + XROM_BN4_RED_SUN_US;
	s.group = BN4_GROUP_COUNTRIES;
	s.number = 2;
	assert(!bn4_net_learn(&s));
}

#define RIM_T 160

/* A circuit stops one panel short of an octagon. Its face reaches into
 * the gap from above, where the octagon used to cut it off (#1176).
 * The other three sides are bare (#1187). */
static int stop_floor(int A, int B, const void *ctx) {
	if (abs(A + 6) <= 1 && abs(B) <= 1) return TILE_A | TILE_PAD;
	if ((!B && abs(A) <= 2) || (A == 6 && abs(B) <= 2)) return TILE_B;
	return TILE_VOID;
}

static int stop_tile(int A, int B, int u, int v) {
	int x = RIM_T * 4 + 80 + 32 * (A + B) + u;
	int y = RIM_T * 4 + 4 + 16 * (B - A) + v;
	return y / 8 * RIM_T + x / 8;
}

static void test_stops(void) {
	enum { N = RIM_T * RIM_T };
	static uint16_t map[2 * N], index[32 * 32];
	static uint8_t keep[N];
	TileGrid g = { .tw = RIM_T, .th = RIM_T, .ex = 20, .ey = 28 };
	/* Every source slot lends the same distinguishable pair. */
	TilePanel panel = { 0 };
	PanelTile tile = { .e0 = 11, .e1 = 12 };
	TilePanels p = { .n = 1, .panel = &panel, .tile = &tile, .grid = index,
		.grid_a0 = -16, .grid_b0 = -16, .grid_w = 32, .grid_h = 32 };
	for (int i = 0; i < 2 * N; ++i) map[i] = 77;
	int saved = stop_tile(2, 0, -4, 0);
	keep[saved] = 1;
	rim_ends(map, &g, stop_floor, keep, &p, NULL);
	assert(map[saved] == 77 && map[N + saved] == 77);
	assert(map[stop_tile(0, 0, 4, 0)] == 77);
	assert(map[stop_tile(2, 0, 4, 0)] == 11);
	assert(map[stop_tile(6, 2, 4, 0)] == 11);
	assert(map[stop_tile(6, -2, -4, 0)] == (11 ^ 0x400));
	int lip = stop_tile(-2, 0, -36, 8);
	assert(map[lip] == (11 ^ 0x400) && map[N + lip] == (12 ^ 0x400));
	assert(map[stop_tile(-6, 2, -28, 0)] == 11);
	assert(map[stop_tile(-8, 0, 28, 0)] == (11 ^ 0x400));
	assert(map[stop_tile(-6, 2, 4, 0)] == 0);
	assert(map[stop_tile(-6, 0, 4, 0)] == 77);
}

/* A cut-corner pod with an east entrance, and a compact neighbour.
 * The two faces meet a panel short of the bounding square's tip. */
static int hub_floor(int a, int b, const void *ctx) {
	if (abs(a) <= 2 && abs(b) <= 2 && abs(a) + abs(b) <= 3) return TILE_A | TILE_PAD;
	if (abs(a + 6) <= 1 && abs(b) <= 1) return TILE_A | TILE_PAD;
	return a == 3 && !b ? TILE_B : TILE_VOID;
}

static void test_hub_rim(void) {
	enum { N = RIM_T * RIM_T };
	static uint16_t map[2 * N];
	static uint8_t keep[N];
	TileGrid g = { .tw = RIM_T, .th = RIM_T, .ex = 20, .ey = 28 };
	HubRim rim = { { 1, 2, 3, 4, 5, 6, 7, 8, 9 }, { 11, 12, 13, 14, 15, 16, 17 } };
	for (int i = 0; i < 2 * N; ++i) map[i] = 77;
	int saved = stop_tile(0, 0, -60, 48);
	keep[saved] = 1;
	rim_ends(map, &g, hub_floor, keep, NULL, &rim);
	assert(map[saved] == 77 && map[N + saved] == 77);
	assert(map[stop_tile(0, 0, -76, 40)] == 14);
	assert(map[stop_tile(0, 0, 76, 40)] == (14 ^ 0x400));
	assert(map[stop_tile(0, 0, -76, -40)] == 1);
	assert(map[stop_tile(0, 0, 76, -40)] == 77);   /* mouth */
	assert(map[stop_tile(0, 0, 4, 0)] == 77);
	assert(map[stop_tile(-6, 0, -44, 24)] == 77);
	assert(map[stop_tile(0, 0, 4, 48)] == 14);
	int tip = stop_tile(0, 0, 4, 64);
	assert(!map[tip] && !map[N + tip]);
}

/* Oran's large rooms' straight lower rims (issue #1173): the void panels
 * under a side four panels long or more take the tiles of the middle half
 * of the one under its last panel before the bottom corner, half a
 * panel's step at a time; nothing else changes, not a 3 x 3 hub, not a
 * side with a mouth, not where a walkway passes the lender (whose art
 * its tiles hold), not a tile set whole over the picks. */
typedef struct { int mouth, by; } RimWorld;
static int rim_floor(int A, int B, const void *ctx) {
	const RimWorld *w = ctx;
	if (A >= 0 && A < 5 && B >= 0 && B < 5) return TILE_A | TILE_PAD;     /* a 5 x 5 room */
	if (A >= 10 && A < 13 && B >= 0 && B < 3) return TILE_A | TILE_PAD;   /* a compact hub */
	if (w->mouth && A == -1 && B == 2) return TILE_B;                     /* a walkway at the lower left side's middle */
	if (w->by && A == -3 && B >= 3) return TILE_B;                        /* a walkway passing two panels below its corner */
	return TILE_VOID;
}
static const TileGrid rim_grid = { .tw = RIM_T, .th = RIM_T };
static void rim_panel(int tx, int ty, int *A, int *B, int *along) {
	int phase;
	tile_class(&rim_grid, tx, ty, &phase, A, B);
	*along = phase % 8 * 4;
}
/* Whether any tile under the room's lower left side changed. */
static bool rim_left_changed(const uint16_t *map, const uint16_t *was) {
	for (int ty = 0; ty < RIM_T; ++ty)
		for (int tx = 0; tx < RIM_T; ++tx) {
			int A, B, along;
			rim_panel(tx, ty, &A, &B, &along);
			if (A == -1 && map[(size_t)ty * RIM_T + tx] != was[(size_t)ty * RIM_T + tx]) return true;
		}
	return false;
}
static void test_rim_runs(void) {
	static uint16_t map[2 * RIM_T * RIM_T], was[2 * RIM_T * RIM_T];
	static uint8_t keep[RIM_T * RIM_T];
	const size_t cells = (size_t)RIM_T * RIM_T;
	for (size_t i = 0; i < cells; ++i) { map[i] = (uint16_t)i; map[cells + i] = (uint16_t)(i ^ 0x5555); }
	memcpy(was, map, sizeof map);
	RimWorld w = { 0, 0 };
	int n = rim_runs_continue(map, &rim_grid, rim_floor, &w, NULL);
	assert(n > 0);
	bool lent = true, still = true, hub = true;
	int under = 0, right = 0;
	for (int ty = 0; ty < RIM_T; ++ty)
		for (int tx = 0; tx < RIM_T; ++tx) {
			size_t i = (size_t)ty * RIM_T + tx;
			int A, B, along;
			rim_panel(tx, ty, &A, &B, &along);
			if (map[i] == was[i]) {
				if (A == -1 && B >= 1 && B <= 3) lent = false;   /* (every tile under the side's middles is lent) */
				continue;
			}
			/* lent from the void under the side's last panel, its middle half,
			 * a whole number of half panels along the side, both planes */
			int sx = map[i] % RIM_T, sy = map[i] / RIM_T, sa, sb, sal;
			rim_panel(sx, sy, &sa, &sb, &sal);
			if (A == -1 && B >= 1 && B <= 4) {
				++under;
				lent &= sa == -1 && sb == 4 && sal >= 8 && sal < 24 && sx - tx == 2 * (sy - ty) && sy > ty && map[cells + i] == was[cells + (size_t)sy * RIM_T + sx];
				still &= B < 4 || along < 8;   /* (the lending panel's own middle stays) */
			} else if (B == 5 && A >= 0 && A <= 3) {
				++right;
				lent &= sb == 5 && sa == 0 && tx - sx == 2 * (sy - ty) && sy > ty;
				lent &= map[cells + i] == was[cells + (size_t)sy * RIM_T + sx];
			} else still = false;
			if (A >= 9 && A <= 13 && B >= -1 && B <= 3) hub = false;
		}
	assert(under > 0 && right > 0 && lent);
	assert(still);
	assert(hub);
	/* a mouth on the side, or a walkway passing near the lender: left as laid */
	for (int k = 0; k < 2; ++k) {
		memcpy(map, was, sizeof map);
		w = (RimWorld){ k == 0, k == 1 };
		rim_runs_continue(map, &rim_grid, rim_floor, &w, NULL);
		assert(!rim_left_changed(map, was));
	}
	/* what is set whole over the picks neither changes nor lends */
	memcpy(map, was, sizeof map);
	w = (RimWorld){ 0, 0 };
	memset(keep, 1, sizeof keep);
	assert(rim_runs_continue(map, &rim_grid, rim_floor, &w, keep) == 0 && !memcmp(map, was, sizeof map));
}

/* A plate centre only once, with the other map supplying the rays.
 * Neither a corner cut off the octagon nor the walkway is in the stamp. */
static void test_arena_star(void) {
	enum { N = RIM_T * RIM_T };
	static uint16_t map[2 * N], index[9];
	static uint8_t marks[N];
	TileGrid g = { .tw = RIM_T, .th = RIM_T, .ex = 20, .ey = 28 };
	TilePanel panel = { .shape = PANEL_SHAPE(0x10, 0x1EF, 0) };
	PanelTile centre = { .e0 = 11, .e1 = 12, .mask = UINT64_MAX }, ray = { .e0 = 21, .e1 = 22, .mask = UINT64_MAX };
	TilePanels lead = { .n = 1, .panel = &panel, .tile = &centre, .grid = index,
		.grid_a0 = -1, .grid_b0 = -1, .grid_w = 3, .grid_h = 3 }, plain = lead;
	plain.tile = &ray;
	/* A repeated centre takes the plain plate, leaving the rim and
	 * the whole centre of the next panel alone. */
	rim_star(map, &g, &plain, &plain, marks, (RimArena){ 0, 0, 1 });
	assert(map[stop_tile(0, 0, 4, 0)] == 21 && map[stop_tile(0, 0, 4, 0) + N] == 22);
	assert(!marks[stop_tile(0, 0, 36, 16)] && !marks[stop_tile(0, 0, 60, 0)]);
	for (int radius = 2; radius <= 3; ++radius) {
		memset(map, 0, sizeof map);
		memset(marks, 0, sizeof marks);
		rim_star(map, &g, &lead, &plain, marks, (RimArena){ 0, 0, radius });
		int mid = stop_tile(0, 0, 4, 0), side = stop_tile(0, 0, 76, 0);
		assert(map[mid] == 11 && map[mid + N] == 12 && marks[mid]);
		assert(map[side] == 21 && map[side + N] == 22 && marks[side]);
		assert(!map[stop_tile(0, 0, 140, 0)] && !map[stop_tile(0, 0, 4, 72)]);
		assert(map[stop_tile(0, 0, 84, 40)] == (radius == 3 ? 21 : 0));
	}
	memset(marks, 0, sizeof marks);
	plain.n = 0;
	rim_star(map, &g, &lead, &plain, marks, (RimArena){ 0, 0, 2 });
	assert(!marks[stop_tile(0, 0, 4, 0)]);
}

/* The four projecting sides, with and without a connecting path. */
static void pad_sides(void) {
	PadSides s = { 0 };
	for (int d = 0; d < 4; ++d) {
		int x = d == 0 || d == 3 ? 44 : -44, y = d < 2 ? 20 : -20;
		s.tile[d][0][2][3] = 7;
		s.tile[d][1][2][3] = 9;
		assert(props_pad_side(&s, 1u << d, x, y) == 9);
		assert(props_pad_side(&s, 15u ^ (1u << d), x, y) == 7);
	}
	memset(&s, 1, sizeof s);
	assert(!props_pad_side(&s, 15, 4, 4));
	assert(!props_pad_side(&s, 15, 76, 4));
	assert(!props_pad_side(&s, 15, 52, 36));
	assert(!props_pad_side(NULL, 15, 44, 20));
}

/* A half tile on the front plane above a solid, different floor. */
static void crossing(void) {
	uint8_t rear[64], pixels[64], mask[64];
	uint16_t back = 7, top = 9;
	AreaSrc a = { .tw = 1, .th = 1, .layers = 2, .tile = { &back, &top },
		.idx = pixels, .idx0 = rear, .front = mask, .colors = { 0, 0xFF080000, 0xFF100000 }, .gba = { 0, 1, 2 } };
	for (int i = 0; i < 64; ++i) {
		mask[i] = i < 32;
		rear[i] = 1;
		pixels[i] = 1 + mask[i];
	}
	AreaSrc view;
	tl_plane_begin(&a, &view);
	assert(view.layers == 1 && view.tile[0] == &back && !view.tile[1] && view.idx == rear);
	tl_plane_end(&a);
	a.level = 64;
	tl_plane_begin(&a, &view);
	assert(view.layers == 1 && view.tile[0] == &top && !view.tile[1] && view.idx == view.idx0);
	for (int i = 0; i < 64; ++i) assert(view.idx[i] == (i < 32 ? 2 : 0));
	tl_plane_end(&a);
	for (int i = 0; i < 64; ++i) assert(mask[i] == (i < 32) && rear[i] == 1 && pixels[i] == 1 + mask[i]);

	uint16_t colours[64];
	TileCand t = { .px = colours };
	TileStyle style = { 0 };
	uint64_t half = UINT32_MAX;
	assert(!tl_read_tile(&a, &style, 0, 0, half, ~half, &t));
	style.glass_edges = true;
	assert(tl_read_tile(&a, &style, 0, 0, half, ~half, &t));
	assert(t.e0 == top && !t.e1 && t.mask == half && t.px[0] == 2 && !t.px[32]);
	assert(tl_read_tile(&a, &style, 0, 0, UINT64_MAX, 0, &t));
	assert(t.e0 == back && !t.e1);
	memset(rear, 0, 32);
	assert(tl_read_tile(&a, &style, 0, 0, UINT64_MAX, 0, &t));
	assert(t.e0 == back && t.e1 == top);
	a.level = 0;
	assert(!tl_read_tile(&a, &style, 0, 0, half, ~half, &t));
}

static void ramp(bool up_x, bool split, bool toy) {
	static uint8_t front[256 * 256], pixels[256 * 256];
	static uint16_t back[32 * 32], top[32 * 32];
	CoordCell cells[24];
	AreaSrc a = { .tw = 32, .th = 32, .layers = 2, .tile = { back, top },
		.idx = pixels, .front = front, .sec = { NULL, cells }, .nsec = { 0, 24 } };
	for (int i = 0; i < 8; ++i)
		for (int j = 0; j < 3; ++j) {
			int x = up_x ? 52 - i * 8 : j * 8, y = up_x ? j * 8 : i * 8;
			cells[i * 3 + j] = (CoordCell){ x, y, 0, 1, 32 - i * 4, up_x ? 0x13 : 0x14 };
		}
	for (int i = 0; i < 256 * 256; ++i) pixels[i] = front[i] = 1;
	for (int i = 0; i < 32 * 32; ++i) { back[i] = 1; top[i] = 2; }
	int y0 = up_x ? 80 : 96;
	/* One corner of the tread, and a piece of scenery directly below it. */
	int x0 = up_x ? 27 : 16;
	top[y0 / 8 * 32 + x0] = 3;
	top[(y0 / 8 + 4) * 32 + x0] = 4;
	/* The outer corners on ToyRobo's two rails. */
	top[(y0 / 8 + 2) * 32 + x0] = 5;
	top[y0 / 8 * 32 + x0 + (up_x ? -7 : 7)] = 6;
	if (toy) { a.rom = 1 + XROM_BN4_RED_SUN_US; a.group = BN4_GROUP_TOY; }
	if (split) front[(y0 + 4) * 256 + (up_x ? 196 : 156)] = 0;
	StairKit kit = { 0 };
	stairs_learn(&a, 0, 0, kit, false);
	const StairTemplate *t = &kit[up_x ? STAIR_UP_NY : STAIR_UP_NX][STAIR_NARROW];
	assert(t->ok && t->front == !split);
	bool corner = false, near_rail = false, far_rail = false;
	for (int i = 0; i < t->ntiles; ++i) {
		const StairTile *tile = &t->tiles[i];
		assert(tile->e0 == (split ? 1 : 0));
		if (!split) assert(tile->e1 != 4);
		if (tile->e1 == 3) corner = true;
		if (tile->e1 == 5) near_rail = true;
		if (tile->e1 == 6) far_rail = true;
	}
	assert(corner);
	if (!split) assert(near_rail == toy && far_rail == toy);
	stairs_free(kit);
}

/* The last step is on the back plane with a crossing farther up. */
static void park_flight(bool up_x) {
	static uint8_t front[512 * 512];
	static uint16_t rear[64 * 64], top[64 * 64];
	CoordCell cells[48];
	AreaSrc a = { .rom = 1 + XROM_BN4_RED_SUN_US, .group = BN4_GROUP_PARK, .number = 2,
		.tw = 64, .th = 64, .layers = 2, .tile = { rear, top },
		.idx = front, .front = front, .sec = { NULL, cells }, .nsec = { 0, 48 } };
	for (int i = 0; i < 16; ++i)
		for (int j = 0; j < 3; ++j) {
			int x = up_x ? 116 - i * 8 : j * 8, y = up_x ? j * 8 : i * 8;
			cells[i * 3 + j] = (CoordCell){ x, y, 0, 1, 64 - i * 4, up_x ? 0x13 : 0x14 };
		}
	memset(front, 1, sizeof front);
	for (int i = 0; i < 64 * 64; ++i) { rear[i] = 4; top[i] = 2; }
	int x = 256 + 16 + (up_x ? 20 : 108), y = (up_x ? 144 : 192) + 100;
	front[y * 512 + x] = 0;
	top[y / 8 * 64 + x / 8] = 0;
	rear[y / 8 * 64 + x / 8] = 3;
	StairKit kit = { 0 };
	stairs_learn(&a, 0, 0, kit, false);
	const StairTemplate *t = &kit[up_x ? STAIR_UP_NY : STAIR_UP_NX][STAIR_NARROW];
	assert(t->ok && t->front);
	int feet = 0;
	for (int i = 0; i < t->ntiles; ++i) {
		assert(!t->tiles[i].e0 && t->tiles[i].e1 != 4);
		feet += t->tiles[i].e1 == 3;
	}
	assert(feet == 1);
	stairs_free(kit);
}

/* A 48-unit flight between two rails fits the two-panel way only
 * centred. The landing, every tread and the two rails must agree. */
static void test_inset_stair(void) {
	static uint16_t back[64 * 64], top[64 * 64];
	CoordCell cells[101], walls[32];
	AreaSrc a = { .rom = 1 + XROM_BN5_DS_US, .group = 0x90, .number = 2,
		.ex = 4, .ey = 4, .tw = 64, .th = 64, .layers = 2,
		.tile = { back, top }, .sec = { walls, cells }, .nsec = { 32, 100 } };
	for (int i = 0; i < 64 * 64; ++i) back[i] = 1;
	for (int i = 0; i < 16; ++i) {
		for (int j = 0; j < 5; ++j)
			cells[i * 5 + j] = (CoordCell){ i * 8, 8 + j * 8, 0, 1, (i + 1) * 4, 0x13 };
		walls[2 * i] = (CoordCell){ i * 8, 0, 0, 0, 144, 4 };
		walls[2 * i + 1] = (CoordCell){ i * 8, 48, 0, 0, 144, 3 };
	}
	for (int i = 16; i < 20; ++i)
		for (int j = 0; j < 5; ++j) cells[i * 5 + j] = (CoordCell){ i * 8, 8 + j * 8, 0, 0, 64, 0x11 };
	StairKit kit = { 0 };
	StairTemplate *t = &kit[STAIR_UP_NY][STAIR_WIDE];
	stairs_learn(&a, 4, 12, kit, false);
	assert(t->ok && t->rise == 64 && t->nramp == 80 && t->nwalls == 32 && t->ntiles);
	assert(t->walls[0].y == 4 && t->walls[1].y == 52 && t->ramp[0].y == 12);
	for (int i = 0; i < t->ntiles; ++i) assert(!(t->tiles[i].px & 7) && !((t->tiles[i].py + 4) & 7));
	stairs_free(kit);
	stairs_learn(&a, 4, 4, kit, false);   /* other tile phase */
	assert(!t->ok);
	cells[100] = (CoordCell){ -8, 16, 0, 0, 16, 0x11 };
	++a.nsec[1];
	stairs_learn(&a, 4, 12, kit, false);
	assert(!t->ok);
	a.nsec[1] = 99;
	stairs_learn(&a, 4, 12, kit, false);
	assert(!t->ok);
	++a.nsec[1];
	cells[10].height = 8;
	stairs_learn(&a, 4, 12, kit, false);
	assert(!t->ok);
	cells[10].height = 12;
	walls[0] = walls[2];   /* right count, one rail interrupted */
	stairs_learn(&a, 4, 12, kit, false);
	assert(!t->ok);
	walls[0].x = 0;
	memset(back, 0, sizeof back);
	stairs_learn(&a, 4, 12, kit, false);
	assert(!t->ok);
}

static int platform(int a, int b, const void *ctx) { return TILE_A; }

/* The Judge Tree's grid with (1, 1)'s top at tile (40, 40). */
void netmap_world(int x, int y, int *wx, int *wy) {
	*wx = 32 * (1 - y) - 12;
	*wy = 32 * (x - 1) + 12;
}

bool emu_debug_on(void) { return false; }

/* ToyRobo's two planes on a straight way and a pink spur. */
const NetLayout *nm_cur;

int nm_kind(int x, int y) {
	if (x < 0 || y < 0 || x >= nm_cur->gw || y >= nm_cur->gh) return K_VOID;
	return nm_cur->cell[y * nm_cur->gw + x] ? K_FLOOR : K_VOID;
}

bool nm_walkway(int x, int y) {
	return !nm_cur->pad[y * nm_cur->gw + x];
}

bool area_src_opaque(int rom, int group, int number, uint64_t out[1024]) {
	assert(rom == 1 + XROM_BN4_RED_SUN_US && group == BN4_GROUP_TOY && number == 0);
	memset(out, 0xff, 1024 * sizeof *out);
	return true;
}

static int toy_centre(int w, int x, int y) {
	return (w / 2 + 2 * (x + y - 1)) * w + w / 2 + 4 * (x - y);
}

static void test_toyrobo(void) {
	enum { W = 96, N = W * W, G = 9 };
	static uint16_t back[154 * 112], front[154 * 112], map[2 * N];
	AreaSrc a = { .rom = 1 + XROM_BN4_RED_SUN_US, .group = BN4_GROUP_TOY, .number = 3,
		.layers = 2, .tw = 154, .th = 110, .tile = { back, front } };
	uint8_t cell[G * G] = { 0 }, pad[G * G] = { 0 }, way[G * G] = { 0 };
	NetLayout lay = { .gw = G, .gh = G, .cell = cell, .pad = pad, .way = way };
	for (int k = 2; k <= 6; k += 4)
		for (int y = k - 1; y <= k + 1; ++y)
			for (int x = k - 1; x <= k + 1; ++x) pad[y * G + x] = cell[y * G + x] = 1;
	for (int x = 2; x <= 7; ++x) way[2 * G + x] = cell[2 * G + x] = 1;
	for (int y = 3; y < 6; ++y) cell[y * G + 6] = 1;
	nm_cur = &lay;
	ToyRobo *kit = NULL;
	toyrobo_learn(&kit, &a);
	assert(!kit);   /* Dracky shares the group. */
	for (int i = 0; i < 3; ++i) {
		a.number = i;
		a.tw = i ? 152 : 154;
		a.th = i == 0 ? 110 : i == 1 ? 108 : 112;
		for (int j = 0; j < a.tw * a.th; ++j) {
			back[j] = 11 + i * 10;
			front[j] = 12 + i * 10;
		}
		/* Distinguish the straight pink face from the rounded end. */
		if (!i) back[192 / 8 * a.tw + 408 / 8] = 15;
		assert(!toyrobo_draw(kit, map, W, W, false));
		toyrobo_learn(&kit, &a);
	}
	assert(toyrobo_draw(kit, map, W, W, false));
	assert((map[N + toy_centre(W, 2, 2) - W] & 0x3FF) == 12);   /* through station */
	assert((map[N + toy_centre(W, 2, 2)] & 0x3FF) == 22);   /* lower ramp */
	assert((map[N + toy_centre(W, 5, 2)] & 0x3FF) == 12);   /* track */
	/* The thin lower lip crosses a tile one diagonal farther out. */
	int lip = N + toy_centre(W, 5, 2) + 2 * W - 4;
	assert((map[lip] & 0x3FF) == 12 && !map[lip - 1]);
	assert((map[N + toy_centre(W, 6, 6)] & 0x3FF) == 11);   /* side station */
	assert((map[toy_centre(W, 6, 4)] & 0x3FF) == 15 && !map[N + toy_centre(W, 6, 4)]);
	/* A wide approach or a larger room cannot leave a framed
	 * square in the middle of a second floor. */
	cell[5 * G + 4] = 1;
	memset(map, 0, sizeof map);
	assert(toyrobo_draw(kit, map, W, W, false));
	assert(!map[N + toy_centre(W, 6, 6)] && map[toy_centre(W, 6, 6)]);
	assert(!map[N + toy_centre(W, 6, 4)]);
	assert((map[N + toy_centre(W, 2, 2)] & 0x3FF) == 22);
	free(kit);
	nm_cur = NULL;
}

static void judge_tree(void) {
	enum { W = 80, N = W * W };
	uint16_t front[32 * 24] = { 0 }, map[2 * N] = { 0 };
	AreaSrc a = { .tw = 32, .th = 24, .layers = 2, .tile = { NULL, front } };
	/* A synthetic band of the right extent, with distinct corners and a
	 * walkway beyond the blank row under it. */
	for (int y = 1; y <= 20; ++y)
		for (int x = 1; x <= 19; ++x) front[y * 32 + x] = 1;
	for (int x = 23; x <= 27; ++x) front[20 * 32 + x] = 0x5402;
	front[22 * 32 + 1] = 9;
	front[21 * 32 + 1] = 3;
	assert(!judge_tree_learn(&a));
	front[21 * 32 + 1] = 0;
	JudgeTree *tree = judge_tree_learn(&a);
	assert(tree);
	uint8_t cell[25] = { 0 };
	NetLayout lay = { .gw = 5, .gh = 5, .cell = cell };
	cell[6] = cell[7] = cell[8] = C_PATH;
	int first = 27 * W + 40, last = first + 19 * W + 26;
	for (int plane = 0; plane < 2; ++plane) {
		map[plane * N + last] = 4;
		assert(!judge_tree_place(tree, &lay, map, W, W));
		for (int i = 0; i < 2 * N; ++i) assert(map[i] == (i == plane * N + last ? 4 : 0));
		map[plane * N + last] = 0;
	}
	assert(judge_tree_place(tree, &lay, map, W, W));
	assert(map[N + first] == 1 && map[N + last] == 0x5402);
	memset(map, 0, sizeof map);
	cell[7] = cell[8] = C_VOID;
	cell[11] = cell[16] = C_PATH;
	assert(judge_tree_place(tree, &lay, map, W, W));
	assert(map[N + first - 1] == 0x401 && map[N + first + 19 * W - 27] == 0x5002);
	free(tree);
}

/* Two tiles share a back entry. Only one of their fronts meets the
 * neighbour as in the source. Never trade away coverage for the join. */
static void join(bool hole, bool cut) {
	uint8_t pixels[128], left[2];
	uint16_t entries[] = { 1, 2 }, map[4];
	for (int i = 0; i < 128; ++i) pixels[i] = i % 16 < 8 ? 1 : 2;
	AreaSrc src = { .tw = 2, .th = 1, .idx = pixels, .idx0 = pixels,
		.tile = { entries }, .colors = { 0, 0xFF080000, 0xFF100000 }, .gba = { 0, 1, 2 } };
	TileSeams seams = { 0 };
	seams_add(&seams, &src, false);
	TileGrid grid = { .tw = 2, .th = 1 };
	uint16_t colours[3][64];
	TileCand pair[3] = { 0 };
	TileClass cls[2];
	TileBook book = { .cand = pair, .n = 3, .cls = cls, .ncls = 2 };
	for (int i = 0; i < 3; ++i) {
		int phase, a, b;
		tile_class(&grid, i == 2, 0, &phase, &a, &b);
		TileCand *c = &pair[i];
		c->px = colours[i];
		c->key = KEY(phase, 0x1FF, 0);
		c->e0 = i == 2 ? 2 : 1;
		c->e1 = i + 3;
		c->count = 3 - i;
		c->mask = i == 1 && hole ? ~(0xFull << 26) : ~0ull;
		for (int j = 0; j < 64; ++j) c->px[j] = c->e0;
		if (!i) {
			for (int j = 1; j < 7; ++j) c->px[j * 8 + 7] = 3;
			/* The replacement must leave the opposite side alone
			 * when the source has no example of that edge. */
			if (cut) c->px[8] = 3;
		}
		tiles_sides(c->px, c->mask, c->side);
	}
	qsort(pair, 3, sizeof *pair, tl_cmp_count);
	int n = 0;
	for (int i = 0; i < 3; ++i)
		if (!i || pair[i - 1].key != pair[i].key) cls[n++] = (TileClass){ pair[i].key, i };
	assert(n == 2);
	tl_find_plain(&book);
	tilemap_pick(&book, 1, &seams, &grid, platform, NULL, map, left);
	assert(map[0] == 1 && map[1] == 2 && map[2] == (hole || cut ? 3 : 4) && map[3] == 5);
	seams_free(&seams);
}

/* Only the inner half of each side faces the centre of a square.
 * Both halves have to fit before either can replace the old panel. */
static void inset(void) {
	TilePanel side[2] = { 0 };
	PanelTile tile = { .mask = UINT64_MAX, .e0 = 1 };
	TilePanels p = { .panel = side, .n = 2, .tile = &tile, .ntile = 1 };
	memset(p.slot, -1, sizeof p.slot);
	uint16_t on[PANEL_TILES] = { 0 }, index[PANEL_TILES];
	for (int i = 0; i < PANEL_TILES; ++i) p.slot[i * 4] = (int8_t)i;
	side[0].shape = PANEL_SHAPE(0x08, 0x10, 0x18);
	side[1].shape = PANEL_SHAPE(0x20, 0x10, 0x30);
	assert(panels_inset(&p, 0x1FF, 0x28, on, index));
	for (int i = 0; i < PANEL_TILES; ++i) assert(index[i] == (i >= PANEL_TILES / 2));
	side[1].tile[15] = PANEL_NO_TILE;
	assert(!panels_inset(&p, 0x1FF, 0x28, on, index));
	side[1].tile[15] = 0;
	tile.e1 = 2;
	assert(!panels_inset(&p, 0x1FF, 0x28, on, index));
	tile.e1 = 0;
	tile.mask ^= 1;
	assert(!panels_inset(&p, 0x1FF, 0x28, on, index));
}

/* Town 3 has one centre per square. Losing a diagonal at a step
 * leaves that centre intact. Only two open sides take the arrow. */
static void town_frame(void) {
	TilePanel source[] = {
		{ .shape = PANEL_SHAPE(0x100, 0x0B0, 0x1B0) },
		{ .shape = PANEL_SHAPE(0x080, 0x178, 0x1F8) },
		{ .shape = PANEL_SHAPE(0x010, 0x1EF, 0x1FF) },
	};
	TilePanels p = { .panel = source, .n = 3 };
	uint16_t on[PANEL_TILES] = { 0 }, index[PANEL_TILES];
	const unsigned pads[] = { 0x0B0, 0x0B8, 0x1FE };
	for (int i = 0; i < 3; ++i) {
		assert(panels_inset(&p, pads[i], i == 2 ? 0x10 : 0x80, on, index));
		for (int j = 0; j < PANEL_TILES; ++j) assert(index[j] == i);
	}
	/* The two adjacent centres at (688, 336) in #1161. */
	assert(panels_inset(&p, 0x1FF, 0x12, on, index));
	for (int j = 0; j < PANEL_TILES; ++j) assert(index[j] == 2);
	assert(!panels_inset(&p, 0x10, 0x10, on, index));
}

/* A lone diamond centred at (160,128), left and right corners at 128
 * and 192. Only a platform's rim takes the clamps and corner pins. */
static int diamond(int a, int b, const void *ctx) {
	return a || b ? TILE_VOID : *(const int *)ctx;
}

static bool allowed(const TileGrid *g, int material, int x, int y) {
	uint64_t must, never, deep;
	tl_expect(&(TileSpot){ g, x / 8, y / 8, diamond, &material, material }, &must, &never, &deep);
	return !(never >> ((y % 8) * 8 + x % 8) & 1);
}

static void undernet(void) {
	TileGrid g = { .tw = 32, .th = 32, .face = 9, .hang = 10 };
	assert(!allowed(&g, TILE_A, 144, 117));
	assert(!allowed(&g, TILE_A, 121, 131));
	g.undernet = true;
	assert(allowed(&g, TILE_A, 144, 117));
	assert(!allowed(&g, TILE_A, 144, 116));
	assert(allowed(&g, TILE_A, 121, 131));
	assert(allowed(&g, TILE_A, 198, 131));
	assert(!allowed(&g, TILE_A, 119, 131));
	assert(!allowed(&g, TILE_B, 144, 117));
	assert(!allowed(&g, TILE_B, 121, 131));
}

static void solid_rim(void) {
	uint8_t pixels[64];
	uint64_t art = UINT64_MAX;
	memset(pixels, 1, sizeof pixels);
	AreaSrc a = { .tw = 1, .th = 1, .idx = pixels, .idx0 = pixels, .colors = { 0, 0xFF080000, 0xFF100000 }, .gba = { 0, 1, 2 } };
	Src src = { .a = &a, .styles = TILES_BRANCHES, .art = &art };
	TileGrid grid = { .tw = 1, .th = 1 };
	assert(!tl_filler(&src, &grid, 0, 0, true));
	assert(tl_filler(&src, &grid, 0, 0, false));
	src.styles |= TILES_PADS_ALONE;
	assert(tl_filler(&src, &grid, 0, 0, true));
	src.styles = TILES_ONE_WIDE;
	assert(tl_filler(&src, &grid, 0, 0, true));
	src.styles = TILES_BRANCHES;
	art &= ~(UINT64_C(1) << 63);
	assert(tl_filler(&src, &grid, 0, 0, true));
	src.art = NULL;
	assert(tl_filler(&src, &grid, 0, 0, true));
	pixels[63] = 2;
	assert(!tl_filler(&src, &grid, 0, 0, true));
}

/* A straight approach, a spur or a fork at the top of a framed pad.
 * Reflect the same floor to reach its other upper edge. */
typedef struct { bool mirror, spur, fork, joint, bend, own_walk; int gap; } Approach;

static int pad_floor(int a, int b, const void *ctx) {
	const Approach *road = ctx;
	int x = road->mirror ? -b : a, y = road->mirror ? -a : b;
	if (x >= -2 && x <= 0 && abs(y) <= 1) return TILE_A | TILE_PAD | TILE_APART;
	if (x == 1 && (!y || (road->fork && y == 1))) return TILE_B;
	if (road->gap && x == road->gap + 1 && !y) return TILE_A | TILE_PAD | TILE_APART;
	return x == 2 && (!y || (road->bend && y == 1)) && !road->spur ? TILE_B : TILE_VOID;
}

static void mouth(Approach road, unsigned rules, int want) {
	enum { W = 32, H = 24 };
	TileGrid grid = { .tw = W, .th = H, .apart = true, .plain_ends = true, .square_pads = !road.joint,
		.rules = rules };
	int x = road.mirror ? 16 : 24, y = 10, phase, a, b;
	tile_class(&grid, x, y, &phase, &a, &b);
	assert(a == !road.mirror && b == -road.mirror);
	/* The same phase on the walkway (capped or straight) and one
	 * panel in. The room shows sky at the former, floor at the latter. */
	unsigned end = 0x10 | (road.spur || road.gap == 1 ? 0 : road.mirror ? 2 : 32) | (road.fork ? (road.mirror ? 8 : 128) : 0);
	if (road.bend) end |= road.mirror ? 1 : 256;
	TileCand pair[] = {
		{ .key = KEY(phase, 0, end), .e0 = 1, .mask = ~0ull },
		{ .key = KEY(phase, 0, end | (road.mirror ? 128 : 8)), .e0 = 2, .mask = ~0ull },
		{ .key = KEY(phase, road.mirror ? 0x1C0 : 0x49, 0) },
		{ .key = KEY(phase, road.mirror ? 0x1F8 : 0xDB, 0), .e0 = 3, .pad = true, .mask = ~0ull }
	};
	TileClass cls[4];
	for (int i = 0; i < 4; ++i) cls[i] = (TileClass){ pair[i].key, i };
	TileBook book = { .cand = pair, .n = 4, .cls = cls, .ncls = 4 };
	TileCand walk[] = { pair[0], pair[1] };
	walk[0].e0 = 4;
	walk[1].e0 = 5;
	TileBook paths = { .cand = walk, .n = 2, .cls = cls, .ncls = 2 };
	if (road.own_walk) { grid.walks = &paths; grid.nwalks = 1; }
	TileSeams seams = { 0 };
	uint16_t map[2 * W * H];
	uint8_t left[W * H];
	tilemap_pick(&book, 1, &seams, &grid, pad_floor, &road, map, left);
	int i = y * W + x;
	assert(map[i] == want);
	assert(!map[W * H + i]);
	/* No walkway face should lift this floor in front of the warp. */
	int inside = 12 * W + 20;
	assert(map[inside] == 3 && !map[W * H + inside]);
}

/* Only a pair will fit, a panel apart on the diagonal. Blocking just the
 * last square on the other plane must reject the entire row. */
static void aquarium(int dy, bool blocked) {
	enum { W = 14, H = 16, N = W * H };
	uint16_t map[2 * N] = { 0 }, expected[2 * N], back[16], front[16];
	for (int i = 0; i < 16; ++i) { back[i] = i + 2; front[i] = 18 - i; }
	DecorBook book = { .n = 1, .piece = { { 4, 4, back, front } } };
	for (int i = 0; i < N; ++i) map[i] = 1;
	for (int k = 0; k < 2; ++k)
		for (int y = -1; y <= 4; ++y)
			for (int x = -1; x <= 4; ++x)
				map[(6 + k * dy + y) * W + 3 + k * 4 + x] = 0;
	if (blocked) map[N + (6 + dy) * W + 10] = 1;
	memcpy(expected, map, sizeof map);
	if (!blocked)
		for (int k = 0; k < 2; ++k)
			for (int i = 0; i < 16; ++i) {
				int at = (6 + k * dy + i / 4) * W + 3 + k * 4 + i % 4;
				expected[at] = back[i];
				expected[N + at] = front[i];
			}
	assert(aquarium_rows(&book, map, W, H, 5) == (blocked ? 0 : 2));
	assert(!memcmp(map, expected, sizeof map));
}

/* Either end of a five-panel run can be shortened. Only one of the
 * two resulting outlines occurs in the source. */
enum { WIDTH = 9, MID = 4 * WIDTH + 4 };

static bool run_clean(int x, int y, void *ctx) {
	const uint8_t *cell = ctx;
	return x != 4 || y != 4 || !cell[MID - 2] || !cell[MID + 2];
}

static bool run_outline(int x, int y, void *ctx) {
	if (x != 4 || y != 4) return false;
	const uint8_t *cell = ctx;
	uint32_t keys[] = { TILE_SHAPE(0, 0x38, 0), TILE_OUTLINE | (15u << 10) };
	TileBook book = { .shapes = keys, .nshapes = 2 };
	uint32_t shape = TILE_OUTLINE;
	for (int k = 0; k < 5; ++k)
		if (cell[MID + k - 2]) shape |= 1u << (10 + k);
	return tiles_shape_seen(&book, 1, shape);
}

static void spacing(void) {
	uint8_t cell[WIDTH * WIDTH] = { 0 }, locked[WIDTH * WIDTH];
	memset(locked, 1, sizeof locked);
	memset(cell + MID - 2, 1, 5);
	locked[MID - 2] = locked[MID + 2] = 0;
	LegalGrid grid = { WIDTH, WIDTH, cell, locked, run_clean, cell, NULL };
	LegalStats st = legal_fix(&grid, 1);
	assert(st.edits == 1 && !st.left && !cell[MID - 2] && cell[MID + 2]);
	cell[MID - 2] = 1;
	grid.outline = run_outline;
	st = legal_fix(&grid, 1);
	assert(st.edits == 1 && !st.left && cell[MID - 2] && !cell[MID + 2]);
	cell[MID + 2] = locked[MID + 2] = 1;
	st = legal_fix(&grid, 1);
	assert(st.edits == 1 && !st.left && !cell[MID - 2] && cell[MID + 2]);
	cell[MID - 2] = locked[MID - 2] = 1;
	st = legal_fix(&grid, 1);
	assert(!st.edits && st.left == 1);
}

/* A wall with a light already in its tiles needs the whole spring, or
 * nothing where a piece of either plane is in the way. */
static void springs(void) {
	enum { W = 180, H = 106, TW = 6, TH = 6, N = TW * TH };
	static uint16_t source[W * H];
	AreaSrc a = { .group = 0x80, .number = 1, .tw = W, .th = H, .tile = { source } };
	DecorBook b = { 0 };
	uint16_t map[2 * N] = { 0 };
	for (int k = 0; k < 10; ++k)
		source[(61 + k / 2) * W + 101 + k % 2] = (uint16_t)(k + 1);
	decor_learn_robot(&a, &b);
	int start = TW + 2;
	for (int k = 0; k < 4; ++k) map[start + (k / 2) * TW + k % 2] = (uint16_t)(k + 1);
	for (int plane = 0; plane < 2; ++plane) {
		int last = plane * N + start + 4 * TW + 1;
		map[last] = 123;
		assert(decor_place(&b, map, TW, TH, 1) == 0);
		assert(map[last] == 123 && !map[start + TW * 2]);
		map[last] = 0;
	}
	assert(decor_place(&b, map, TW, TH - 1, 1) == 0);
	map[N + start] = 0x400;   /* tile zero flipped in front of the light */
	assert(decor_place(&b, map, TW, TH, 1) == 1);
	for (int k = 0; k < 10; ++k) assert(map[start + (k / 2) * TW + k % 2] == k + 1);
	decor_free(&b);
}

/* Where a lower walkway blocks the spring, the blank face replaces
 * just the cap. A neighbouring face with another palette stays put. */
static void blocked_spring(void) {
	enum { W = 180, H = 106, TW = 6, TH = 6, N = TW * TH };
	static uint16_t source[W * H];
	AreaSrc a = { .group = 0x80, .number = 1, .tw = W, .th = H, .tile = { source } };
	DecorBook b = { 0 };
	uint16_t map[2 * N] = { 0 };
	int start = TW + 2;
	for (int k = 0; k < 8; ++k)
		source[(66 + k / 2) * W + 88 + k % 2] = (uint16_t)(k + 1);
	for (int k = 0; k < 6; ++k)
		source[(81 + k / 2) * W + 56 + k % 2] = (uint16_t)(k + 11);
	decor_learn_robot(&a, &b);
	for (int k = 0; k < 4; ++k) map[start + (k / 2) * TW + k % 2] = (uint16_t)(k + 1);
	map[start + 3 * TW] = 100;
	map[start] |= 0x1000;
	assert(!decor_place(&b, map, TW, TH, 3));
	assert(map[start] == 0x1001);
	map[start] = 1;
	assert(!decor_place(&b, map, TW, TH, 3));
	assert(map[start + 3 * TW] == 100);
	for (int k = 0; k < 4; ++k) assert(map[start + (k / 2) * TW + k % 2] == k + 13);
	decor_free(&b);
}

static void robot_row(void) {
	uint16_t source[11 * 8] = { 0 };
	AreaSrc a = { .tw = 11, .th = 8, .tile = { source } };
	DecorBook b = { .n = 1 };
	DecorPiece *p = &b.piece[0];
	p->w = 3;
	p->h = 4;
	p->e0 = calloc(12, sizeof *p->e0);
	p->e1 = calloc(12, sizeof *p->e1);
	for (int k = 0; k < 12; ++k) {
		p->e0[k] = (uint16_t)(k + 1);
		p->e1[k] = 0x400;
		for (int i = 0; i < 3; ++i) source[(2 * i + k / 3) * 11 + 4 * i + k % 3] = p->e0[k];
	}
	source[87] = 0;
	decor_learn_robot(&a, &b);
	assert(b.n == 1);
	source[87] = 12;
	decor_learn_robot(&a, &b);
	decor_learn_robot(&a, &b);
	assert(b.n == 2 && b.rows == 1 && b.piece[1].row);
	assert(b.piece[1].w == 11 && b.piece[1].h == 8);
	assert(!memcmp(source, b.piece[1].e0, sizeof source));
	/* First and last robots straddle the opening, with no floor beside
	 * the middle one. A loose robot can fit, a whole row cannot. */
	enum { W = 13, H = 12 };
	uint16_t map[2 * W * H] = { 0 };
	map[2] = map[4 * W + 10] = 100;
	DecorBook only = { .piece = { b.piece[1] }, .rows = 1, .n = 1 };
	assert(!decor_place(&only, map, W, H, 3));
	map[2 * W + 6] = 100;
	assert(decor_place(&only, map, W, H, 3) == 1);
	assert(map[4 * W + 10] == 100);  /* the floor beside the last figure */
	map[4 * W + 10] = 0;
	for (int j = 0; j < 8; ++j)
		assert(!memcmp(map + (j + 3) * W + 1, source + j * 11, 11 * sizeof *map));
	decor_free(&b);
}

static int wire_floor(int a, int b, const void *ctx) {
	bool flip = *(const bool *)ctx;
	int along = flip ? -b : a;
	return !(flip ? a : b) && along >= -1 && along <= 3 ? TILE_B : TILE_VOID;
}

/* A three-panel straight between two ends. A tile already behind the
 * rim belongs to the circuit above. The whole run must then stay put. */
static void test_wire(bool flip) {
	enum { W = 144, H = 88, N = W * H };
	static uint16_t source[N];
	static uint8_t pixels[64 * N];
	static TilePick pick[N], was[N];
	AreaSrc a = { .rom = 1 + XROM_BN5_DS_US, .group = 0x90, .number = 5, .tw = W, .th = H,
		.ex = 20, .ey = 12, .tile = { source }, .idx0 = pixels };
	a.colors[1] = 0xFFFFFFFFu;
	a.gba[1] = 0x7FFF;
	memset(pixels, 1, sizeof pixels);
	for (int k = 0; k < 4; ++k) source[27 * W + 83 + k] = source[51 * W + 83 + k] = 0x14 + k;
	Circuit *c = circuit_learn(&a);
	assert(c);
	TileGrid g = { .tw = W, .th = H, .ex = 20, .ey = 12, .circuit = c };
	int d = flip ? -1 : 1, wire = (H / 2 - 5) * W + W / 2 + 8 + (flip ? -4 : 3);
	memset(pick, 0, sizeof pick);
	for (int i = 0; i < N; ++i) pick[i].e0 = pick[i].e1 = 99;
	pick[wire].mask = 1;
	memcpy(was, pick, sizeof pick);
	circuit_fit(&g, wire_floor, &flip, pick);
	assert(!memcmp(was, pick, sizeof pick));
	pick[wire].mask = 0;
	circuit_fit(&g, wire_floor, &flip, pick);
	for (int k = 0; k < 3; ++k) {
		assert(pick[wire + k * d].e0 == (flip ? 0x414 : 0x14) + k);
		assert(!pick[wire + k * d].e1);
	}
	free(c);
	source[27 * W + 84] = 0;
	assert(!circuit_learn(&a));
}

void test_plateau(void);
int main(void) {
	test_wire(false);
	test_wire(true);
	undernet();
	springs();
	blocked_spring();
	robot_row();
	solid_rim();
	mouth((Approach){ .own_walk = true, .gap = 1 }, LAY_ROOMS_OVER, 5);
	mouth((Approach){ .own_walk = true, .spur = true }, LAY_ROOMS_OVER, 4);
	aquarium(-2, false);
	aquarium(2, false);
	aquarium(2, true);
	spacing();
	unsigned whole = LAY_ROOMS_OVER | LAY_PADS_WHOLE;
	mouth((Approach){ 0 }, whole, 2);
	mouth((Approach){ .mirror = true }, whole, 2);
	mouth((Approach){ .spur = true }, whole, 1);
	mouth((Approach){ .fork = true }, whole, 1);
	mouth((Approach){ .mirror = true, .fork = true }, whole, 1);
	mouth((Approach){ .joint = true }, whole, 1);
	mouth((Approach){ .bend = true }, whole, 1);
	mouth((Approach){ .gap = 1 }, whole, 1);
	mouth((Approach){ .gap = 1 }, LAY_ROOMS_OVER, 2);
	mouth((Approach){ .gap = 2 }, LAY_ROOMS_OVER, 2);
	mouth((Approach){ .gap = 2, .bend = true }, LAY_ROOMS_OVER, 1);
	mouth((Approach){ .gap = 1 }, 0, 1);
	mouth((Approach){ 0 }, LAY_ROOMS_OVER, 1);
	/* A solid top hides the face above, an open column must match it. */
	TileGrid grid = { .tw = 32, .th = 24, .face = 24 };
	assert(tl_visible(&grid, 24, 10, 0x1FF) == 0x10);
	assert(tl_visible(&grid, 24, 10, 0) & 0x20);
	inset();
	town_frame();
	pad_sides();
	test_rim_runs();
	test_stops();
	test_bn4_net();
	test_hub_rim();
	test_plateau();
	test_arena_star();
	crossing();
	judge_tree();
	test_toyrobo();
	park_flight(false);
	park_flight(true);
	ramp(false, false, false);
	ramp(true, false, false);
	ramp(false, true, false);
	ramp(false, false, true);
	ramp(true, false, true);
	test_inset_stair();
	join(false, false);
	join(true, false);
	join(false, true);
	puts("layer art: projected and split ramps, visible edges, Undernet rims, framed walkway ends, spacing and Aquarium rows");
	return 0;
}
