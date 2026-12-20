/* BN4 Comp floors (docs/world/level-design/comp-floors.md). Read whole
 * motifs on the original's panel grid, then dress the finished layout.
 * The coordinates here are panel numbers in the atlas's source views. */
#include "comp.h"

#include <stdlib.h>
#include <string.h>

#include "bn4.h"
#include "netmap_parts.h"
#include "voids.h"

/* Grid directions in screen order. Opposite sides differ by 3. */
enum { NW, NE, SW, SE };
static const int dx[] = { -1, 0, 0, 1 }, dy[] = { 0, -1, 1, 0 };

enum {
	PLAIN, DASH, RIB, LIGHT, HUB, RED, BLUE, GOLD, GREEN, CAP, TURN, INSET,
	FRAME, CYAN = FRAME + 9, COUNT = CYAN + 9
};

/* A panel is eight tiles across and four high. Keep a row behind
 * and two below too, for the spine of a path and the lip of a room. */
typedef struct { uint16_t tile[7][8]; } Sample;
struct CompArt {
	int group;
	Sample piece[COUNT];
	bool ready, invalid;
	uint64_t openwork[];   /* ElecTower alone */
};

/* The light behind a truss shines through it. Keep just the pixels
 * the original itself leaves clear inside its walls, by tile number
 * in the tile's unflipped orientation. No empty tile earns a hole. */
static void mesh(CompArt *art, const AreaSrc *a, int tx, int ty, uint16_t e) {
	if (!(e & 0x3FF)) return;
	for (int y = 0; y < 8; ++y)
		for (int x = 0; x < 8; ++x) {
			int px = tx * 8 + x, py = ty * 8 + y;
			if (a->idx[py * a->tw * 8 + px]) continue;
			int u = px / 2 - a->tw * 2, v = py - a->th * 4;
			if (area_src_walled_floor(a, u - v, u + v) != 1) continue;
			int bit = 8 * (e & 0x800 ? 7 - y : y) + (e & 0x400 ? 7 - x : x);
			art->openwork[e & 0x3FF] |= 1ull << bit;
		}
}

const uint64_t *comp_openwork(const CompArt *art) {
	return art && art->group == BN4_GROUP_TOWER ? art->openwork : NULL;
}

static void cut(CompArt *art, int key, const AreaSrc *a, int A, int B) {
	int x = area_px(a->tw, a->ex + 16 + 32 * A, a->ey + 16 + 32 * B) / 8;
	int y = (area_py(a->th, a->ex + 16 + 32 * A, a->ey + 16 + 32 * B) + 4) / 8;
	int plane = a->group == BN4_GROUP_TOWER || a->group == BN4_GROUP_METEOR || key >= CYAN;
	/* Dracky's cyan pads stand 64 pixels above the ground. */
	if (key >= CYAN) y -= 8;
	if (x < 4 || x + 4 > a->tw || y < 3 || y + 4 > a->th || plane >= a->layers) {
		art->invalid = true;
		return;
	}
	for (int i = 0; i < 7; ++i)
		for (int j = 0; j < 8; ++j) {
			int tx = x + j - 4, ty = y + i - 3;
			uint16_t e = a->tile[plane][ty * a->tw + tx];
			art->piece[key].tile[i][j] = e;
			if (art->group == BN4_GROUP_TOWER) mesh(art, a, tx, ty, e);
		}
}

/* Top corner of a rectangle, then its sides and other corners. */
static void frame(CompArt *art, const AreaSrc *a, int key, int A, int B, int length) {
	for (int j = 0; j < 3; ++j)
		for (int i = 0; i < 3; ++i)
			cut(art, key + j * 3 + i, a, A - (j == 2 ? length - 1 : j), B + i);
}

static void meteor(CompArt *art, const AreaSrc *a) {
	frame(art, a, FRAME, 1, 9, 3);
	cut(art, FRAME + 3, a, 5, 2);
	/* A ribbed pair between plain connectors. */
	cut(art, PLAIN, a, 0, -5);
	cut(art, RIB, a, 0, 5);
	cut(art, DASH, a, 0, 6);
}

static void tower(CompArt *art, const AreaSrc *a) {
	frame(art, a, FRAME, -8, -3, 5);
	/* Take two clean side runs from the plate beside the console. */
	cut(art, FRAME + 1, a, -9, 3);
	cut(art, FRAME + 3, a, -10, -3);
	cut(art, FRAME + 5, a, -10, -1);
	cut(art, FRAME + 7, a, -11, 3);
	/* The red square on that plate runs into the bottom corner.
	 * Continue its bare mesh up to the rim. */
	for (int j = 3; j < 5; ++j) art->piece[FRAME + 8].tile[1][j] = art->piece[FRAME + 4].tile[3][j];
	cut(art, INSET, a, 0, -2);
	cut(art, HUB, a, -7, -5);
	cut(art, PLAIN, a, -7, -7);
	cut(art, RED, a, -4, -4);
	cut(art, DASH, a, 4, -6);
	cut(art, TURN, a, -7, -9);
	cut(art, CAP, a, -4, -6);
}

/* Remove the centre jewel from the adjoining edge pieces as well.
 * It will go back whole, centred even on a larger or even-sized pad. */
static void free_centre(Sample *pad) {
	const Sample *centre = &pad[4];
	int first = centre->tile[1][2] & 0x3FF, last = centre->tile[4][3] & 0x3FF;
	for (int i = 0; i < 9; ++i) {
		if (i == 4) continue;
		for (int r = 0; r < 7; ++r)
			for (int j = 0; j < 8; ++j) {
				uint16_t *e = &pad[i].tile[r][j];
				int id = *e & 0x3FF;
				if (id >= first && id <= last) *e = centre->tile[0][2];
			}
	}
}

static void dracky(CompArt *art, const AreaSrc *a) {
	frame(art, a, FRAME, 11, -12, 3);
	frame(art, a, CYAN, -1, -6, 3);
	/* A path enters each pad. Take the unbroken rims from another
	 * pad in the same colour, or from the opposite side. */
	cut(art, FRAME + 7, a, 12, -7);
	for (int i = 0; i < 7; ++i)
		for (int j = 0; j < 8; ++j)
			art->piece[CYAN + 1].tile[i][j] = art->piece[CYAN + 3].tile[i][7 - j] ^ 0x400;
	free_centre(art->piece + FRAME);
	free_centre(art->piece + CYAN);
	cut(art, CAP, a, 0, -16);
	cut(art, PLAIN, a, 5, -12);
	cut(art, RIB, a, 5, -13);
	cut(art, DASH, a, 5, -11);
}

static void panel(CompArt *art, const AreaSrc *a) {
	cut(art, GOLD, a, 3, -4);
	cut(art, FRAME, a, 4, -6);
	cut(art, FRAME + 8, a, -5, 3);
	cut(art, GREEN, a, 0, -2);
}

/* Both Meteor palettes use the same strips. The Panel groups share
 * the same two maps, including the green circuit of 8C:7. */
void comp_more(CompArt *art, const AreaSrc *a) {
	if (!art) return;
	if (a->group == BN4_GROUP_METEOR && !a->number) {
		art->ready = true;
		meteor(art, a);
	}
	if (a->group == BN4_GROUP_COMP && a->number == 7) {
		art->ready = true;
		cut(art, PLAIN, a, -6, -4);
		cut(art, RED, a, -11, -2);
		cut(art, BLUE, a, 10, -2);
	}
}

CompArt *comp_learn(const AreaSrc *a) {
	if (a->rom != 1 + XROM_BN4_RED_SUN_US) return NULL;
	int group = a->group;
	if (group != BN4_GROUP_TOWER && group != BN4_GROUP_METEOR && !(group == BN4_GROUP_TOY && a->number == 3)
		&& (group < BN4_GROUP_COMP || group > BN4_GROUP_COMP + 2)) return NULL;
	size_t extra = group == BN4_GROUP_TOWER ? VOID_TILES * sizeof(uint64_t) : 0;
	CompArt *art = calloc(1, sizeof *art + extra);
	if (!art) return NULL;
	art->group = group;
	art->ready = true;
	if (group == BN4_GROUP_TOWER) tower(art, a);
	else if (group == BN4_GROUP_TOY) dracky(art, a);
	else if (group == BN4_GROUP_METEOR) {
		art->ready = !a->number;
		if (art->ready) meteor(art, a);
	} else {
		panel(art, a);
		art->ready = false;
	}
	return art;
}

static bool on(int x, int y) {
	return x >= 0 && y >= 0 && x < nm_cur->gw && y < nm_cur->gh && nm_cur->cell[y * nm_cur->gw + x];
}

static bool room(int x, int y) { return on(x, y) && !nm_walkway(x, y); }

static int span(int x, int y, int dir) {
	int n = 0;
	while (room(x += dx[dir], y += dy[dir])) ++n;
	return n;
}

typedef struct { int l, r, u, d; } Reach;

static Reach reach(int x, int y) {
	return (Reach){ span(x, y, NW), span(x, y, SE), span(x, y, NE), span(x, y, SW) };
}

static int band(int left, int right) { return !left ? 0 : !right ? 2 : 1; }

/* An isolated 3 by 3. Check all four sides so an L or a notch
 * doesn't turn just part of a magenta floor cyan. */
static bool small_pad(int x, int y, Reach p) {
	if (p.l + p.r != 2 || p.u + p.d != 2) return false;
	x -= p.l; y -= p.u;
	for (int i = 0; i < 3; ++i) {
		if (room(x - 1, y + i) || room(x + 3, y + i) || room(x + i, y - 1) || room(x + i, y + 3)) return false;
		for (int j = 0; j < 3; ++j)
			if (!room(x + i, y + j)) return false;
	}
	return true;
}

typedef struct {
	int role;
	bool flip;
} Face;

/* On these maps a single narrow run has its own direction. Bends,
 * branches and blind ends have a flat socket instead. */
static Face path(const CompArt *art, int x, int y) {
	bool a = on(x - 1, y), b = on(x, y - 1), c = on(x, y + 1), d = on(x + 1, y);
	bool straight = a == d && b == c && a != b;
	int at = y * nm_cur->gw + x;
	if (art->group == BN4_GROUP_TOWER) {
		bool live = nm_cur->way && nm_cur->way[at];
		return (Face){ straight ? (live ? RED : PLAIN) : (live ? DASH : HUB), b && c };
	}
	if (art->group == BN4_GROUP_METEOR) {
		int n = 0;
		if (straight) {
			while (a ? on(--x, y) : on(x, --y)) ++n;
		}
		return (Face){ !straight ? HUB : n % 4 < 2 ? PLAIN : n % 4 == 2 ? RIB : DASH, b && c };
	}
	if (art->group == BN4_GROUP_TOY)
		return (Face){ !straight ? DASH : (x + y) % 2 ? PLAIN : RIB, b && c };
	return (Face){ PLAIN, b && c };
}

static int button(int group, Reach p) {
	if (!p.l || !p.r || !p.u || !p.d) return GOLD;
	if (p.l == p.r && p.u == p.d) return group == BN4_GROUP_COMP + 1 ? BLUE : RED;
	if (group == BN4_GROUP_COMP || p.l == 1 || p.r == 1 || p.u == 1 || p.d == 1) return GREEN;
	return GOLD;
}

static Face floor_at(const CompArt *art, int x, int y) {
	if (!room(x, y)) return path(art, x, y);
	if (art->group == BN4_GROUP_METEOR) return (Face){ (x + y) % 2 ? LIGHT : HUB };
	Reach p = reach(x, y);
	if (art->group >= BN4_GROUP_COMP) return (Face){ button(art->group, p) };
	int role = FRAME + 3 * band(p.u, p.d) + band(p.l, p.r);
	if (art->group == BN4_GROUP_TOY && small_pad(x, y, p)) role += CYAN - FRAME;
	if (art->group == BN4_GROUP_TOWER && role == FRAME + 2) return (Face){ FRAME + 6, true };
	return (Face){ role };
}

static Face edge_of(const CompArt *art, Face f, int dir, bool open) {
	if (art->group == BN4_GROUP_TOWER && open) {
		if (f.role == HUB && dir < 2) return (Face){ TURN, dir == NE };
		if (f.role == DASH && dir >= 2) return (Face){ CAP, dir == SE };
	}
	if (art->group >= BN4_GROUP_COMP) {
		if (f.role == GOLD && open) return (Face){ dir < 2 ? FRAME : FRAME + 8 };
		if (f.role == PLAIN) return open ? (Face){ PLAIN, dir == NW || dir == SE } : (Face){ GREEN };
	} else if (art->group == BN4_GROUP_METEOR) {
		static const int light[] = { 3, 1, 7, 5 };
		if (f.role == LIGHT) return (Face){ FRAME + light[open ? dir : 3 - dir] };
		if (f.role == HUB) return (Face){ FRAME + (open ? (dir < 2 ? 0 : 8) : 4) };
	} else if (art->group == BN4_GROUP_TOY && f.role == DASH && open && dir < 2) return (Face){ CAP };
	return f;
}

static int lip_of(const CompArt *art, int role, int dir) {
	int lip = dir < 2 ? 0 : 1;
	if (art->group == BN4_GROUP_METEOR) return lip + (role == RIB || role == DASH);
	return art->group >= BN4_GROUP_COMP || role >= FRAME ? 2 * lip : lip;
}

/* Half of a diagonal boundary is on either of the panels it joins.
 * With open space beyond it take the whole edge, including its lip. */
static void wedge(const CompArt *art, uint16_t *dst, int w, Face f, int dir, bool open) {
	int sx = (dir & 1) ? 1 : -1, sy = dir < 2 ? -1 : 1;
	int rx = sx > 0 ? 0 : -1, ry = sy > 0 ? 0 : -1;
	int lip = lip_of(art, f.role, dir);
	f = edge_of(art, f, dir, open);
	const Sample *s = &art->piece[f.role];
	for (int col = 0; col < 4; ++col) {
		int edge = col < 2 ? 1 : 0;
		int x = rx + col * sx, source = f.flip ? 3 - x : 4 + x;
		int end = open ? edge + lip : edge - (col & 1);
		for (int row = 0; row <= end; ++row) {
			int y = ry + row * sy;
			uint16_t e = s->tile[3 + y][source];
			if (art->group == BN4_GROUP_TOY && (f.role == FRAME + 4 || f.role == CYAN + 4)) e = s->tile[0][2];
			if (e & 0x3FF) dst[y * w + x] = e ^ (f.flip ? 0x400 : 0);
		}
	}
}

static uint16_t *centre(const TileGrid *g, uint16_t *map, int x, int y) {
	int a, b;
	nm_grid_to_panel(x, y, &a, &b);
	int tx = area_px(g->tw, g->ex + 16 + a * 32, g->ey + 16 + b * 32) / 8;
	int ty = (area_py(g->th, g->ex + 16 + a * 32, g->ey + 16 + b * 32) + 4) / 8;
	if (tx < 4 || ty < 3 || tx + 4 > g->tw || ty + 4 > g->th) return NULL;
	return map + ty * g->tw + tx;
}

static void jewels(const CompArt *art, const TileGrid *g, uint16_t *map) {
	for (int y = 0; y < nm_cur->gh; ++y)
		for (int x = 0; x < nm_cur->gw; ++x) {
			if (!room(x, y)) continue;
			Reach p = reach(x, y);
			if (!p.l || !p.u || p.l != (p.l + p.r) / 2 || p.u != (p.u + p.d) / 2) continue;
			uint16_t *dst = centre(g, map, x, y);
			if (!dst || !room(x + p.r - p.l, y + p.d - p.u)) continue;
			dst += (p.r - p.l - p.d + p.u) * 2 + (p.r - p.l + p.d - p.u) * g->tw;
			bool truss = art->group == BN4_GROUP_TOWER;
			if (truss && (p.l + p.r < 3 || p.u + p.d < 3)) continue;
			const Sample *s = &art->piece[truss ? INSET : small_pad(x, y, p) ? CYAN + 4 : FRAME + 4];
			for (int i = 1; i <= 4; ++i) {
				int half = i == 1 || i == 4 ? 2 : 4;
				for (int j = -half; j < half; ++j)
					dst[(i - 3) * g->tw + j] = s->tile[i][j + 4];
			}
		}
}

bool comp_draw(const CompArt *art, const TileGrid *g, uint16_t *map) {
	if (!art || art->invalid || !art->ready || nm_cur->rise || nm_cur->nstairs) return false;
	for (int y = 0; y < nm_cur->gh; ++y)
		for (int x = 0; x < nm_cur->gw; ++x) {
			if (!on(x, y)) continue;
			uint16_t *dst = centre(g, map, x, y);
			if (!dst) {
				memset(map, 0, (size_t)g->tw * g->th * sizeof *map);
				return false;
			}
			Face face = floor_at(art, x, y);
			for (int dir = 0; dir < 4; ++dir)
				wedge(art, dst, g->tw, face, dir, !on(x + dx[dir], y + dy[dir]));
		}
	if (art->group == BN4_GROUP_TOY || art->group == BN4_GROUP_TOWER) jewels(art, g, map);
	return true;
}
