/* The green stretch between two cyan junctions alternates two panels.
 * Its fork crosses the boundary between them. Keep the two ends from
 * the map too, including the transition back to cyan in either phase.
 * See docs/world/level-design/side-pieces.md, SciLab Area. */
#include "circuit.h"

#include <stdlib.h>

#include "rom.h"
#include "tiles_parts.h"

enum { ENTRY, PLAIN, WIRE, EXIT_PLAIN, EXIT_WIRE, PARTS };
typedef struct {
	int8_t along, across;
	uint16_t e;
	uint64_t mask;
} StripTile;

#define STRIP_TILES 24   /* 32 along the run by 48 across, including the face */
struct Circuit { StripTile part[PARTS][STRIP_TILES]; };

static bool scilab(const AreaSrc *a) {
	return a->rom == 1 + XROM_BN5_DS_US && a->group == 0x90 && a->number >= 4 && a->number <= 6;
}

/* The gap between the fork and the rail is part of the picture. Keep
 * that sample in its class so voids.c recognises the original outline.
 * The prongs alone never qualify. */
bool circuit_socket(const AreaSrc *a, int tx, int ty) {
	if (!scilab(a) || tx < 1 || tx + 1 >= a->tw) return false;
	const uint16_t *p = a->tile[0] + ty * a->tw + tx;
	int d = (*p & 0x400) ? -1 : 1;
	int join = p[-d] & 0x3FF;
	return (*p & 0x3FF) == 0x16 && (p[d] & 0x3FF) == 0x17 &&
		(join == 0x15 || join == 0x44 || join == 0x86);
}

/* Cut eight pixels before the panel boundary to take the whole wire
 * with the panel it stands on. Coordinates are on room 5's source grid. */
static bool cut(const AreaSrc *a, int A, int B, StripTile *out) {
	int x = area_px(a->tw, a->ex + 16 + 32 * A, a->ey + 16 + 32 * B);
	int y = area_py(a->th, a->ex + 16 + 32 * A, a->ey + 16 + 32 * B);
	int n = 0;
	for (int ty = y / 8 - 3; ty <= y / 8 + 3; ++ty)
		for (int tx = x / 8 - 6; tx <= x / 8 + 5; ++tx) {
			int u = tx * 8 + 4 - x, v = ty * 8 + 4 - y;
			int along = u / 2 - v, across = u / 2 + v;
			if (along < -24 || along >= 8 || across < -20 || across >= 28) continue;
			if (tx < 0 || ty < 0 || tx >= a->tw || ty >= a->th || n == STRIP_TILES) return false;
			uint16_t px[64];
			uint64_t mask = tl_drawn(a, true, tx, ty, px);
			out[n++] = (StripTile){ along, across, a->tile[0][ty * a->tw + tx], mask };
		}
	return n == STRIP_TILES;
}

/* The outer tile and both halves of the fork are in one row. */
static bool connected(const AreaSrc *a, int A, int B) {
	int tx = (area_px(a->tw, a->ex + 16 + 32 * A, a->ey + 16 + 32 * B) - 36) / 8;
	int ty = area_py(a->th, a->ex + 16 + 32 * A, a->ey + 16 + 32 * B) / 8;
	if (tx < 0 || tx + 3 >= a->tw || ty < 0 || ty >= a->th) return false;
	const uint16_t *p = a->tile[0] + ty * a->tw + tx;
	return (p[0] & 0xFFF) == 0x14 && (p[1] & 0xFFF) == 0x15 && circuit_socket(a, tx + 2, ty);
}

Circuit *circuit_learn(const AreaSrc *a) {
	if (!scilab(a) || a->number != 5) return NULL;
	static const int centre[PARTS][2] = {
		[ENTRY] = { -9, 3 }, [PLAIN] = { 0, 3 }, [WIRE] = { -1, 3 },
		[EXIT_PLAIN] = { 2, 3 }, [EXIT_WIRE] = { 5, -3 }
	};
	Circuit *c = malloc(sizeof *c);
	if (!c) return NULL;
	for (int i = 0; i < PARTS; ++i)
		if (!cut(a, centre[i][0], centre[i][1], c->part[i]) ||
			((i == WIRE || i == EXIT_WIRE) && !connected(a, centre[i][0], centre[i][1]))) {
			free(c);
			return NULL;
		}
	return c;
}

typedef struct {
	const TileGrid *g;
	TileFloor floor;
	const void *ctx;
	TilePick *pick;
	uint16_t *map;
	int da, db;
} RunView;

static bool straight(const RunView *r, int a, int b) {
	int da = r->da, db = r->db;
	return r->floor(a, b, r->ctx) == TILE_B &&
		r->floor(a + da, b + db, r->ctx) == TILE_B && r->floor(a - da, b - db, r->ctx) == TILE_B &&
		!r->floor(a + db, b + da, r->ctx) && !r->floor(a - db, b - da, r->ctx);
}

static uint64_t mirror(uint64_t m) {
	uint64_t r = 0;
	for (int i = 0; i < 8; ++i) r |= ((m >> i) & 0x0101010101010101ull) << (7 - i);
	return r;
}

/* Check the entire run before writing either plane. In particular the
 * tile behind a wire must be clear of the face of the next circuit. */
static bool strip(const RunView *r, int x, int y, int part, bool write) {
	const TileGrid *g = r->g;
	for (int k = 0; k < STRIP_TILES; ++k) {
		StripTile t = g->circuit->part[part][k];
		if (part == ENTRY && t.along < -16) continue;
		int u = (r->da + r->db) * (t.along + t.across);
		int px = x + u, py = y + (t.across - t.along) / 2;
		if (px < 0 || py < 0 || px >= g->tw * 8 || py >= g->th * 8) return false;
		int i = py / 8 * g->tw + px / 8;
		if (!write) {
			if (t.across < -16 && t.along < -16 && r->pick[i].mask) return false;
			continue;
		}
		uint16_t e = t.mask ? t.e ^ (r->db ? 0x400 : 0) : 0;
		r->pick[i] = (TilePick){ e, 0, e ? e : SEAM_VOID, r->db ? mirror(t.mask) : t.mask, NULL };
		r->map[i] = e;
		r->map[i + g->tw * g->th] = 0;
	}
	return true;
}

static void fit_run(const RunView *r, int a, int b) {
	if (!straight(r, a, b) || straight(r, a - r->da, b - r->db)) return;
	int len = 1;
	while (straight(r, a + r->da * len, b + r->db * len)) ++len;
	if (len < 2) return;
	const TileGrid *g = r->g;
	int x = area_px(g->tw, g->ex + 16 + 32 * a, g->ey + 16 + 32 * b);
	int y = area_py(g->th, g->ex + 16 + 32 * a, g->ey + 16 + 32 * b);
	for (int pass = 0; pass < 2; ++pass)
		for (int j = 0; j < len; ++j) {
			int part = j & 1 ? PLAIN : WIRE;
			if (!j) part = ENTRY;
			if (j == len - 1) part = j & 1 ? EXIT_PLAIN : EXIT_WIRE;
			if (!strip(r, x + (r->da + r->db) * 32 * j, y - 16 * j, part, pass)) return;
		}
}

void circuit_fit(const TileGrid *g, TileFloor floor, const void *ctx, TilePick *pick, uint16_t *map) {
	RunView right = { g, floor, ctx, pick, map, 1, 0 }, left = { g, floor, ctx, pick, map, 0, -1 };
	for (int ty = 0; ty < g->th; ++ty)
		for (int tx = 0; tx < g->tw; ++tx) {
			int a, b, phase;
			tile_class(g, tx, ty, &phase, &a, &b);
			if (phase != 4 * 8 + 4 || floor(a, b, ctx) != TILE_B) continue;
			fit_run(&right, a, b);
			fit_run(&left, a, b);
		}
}
