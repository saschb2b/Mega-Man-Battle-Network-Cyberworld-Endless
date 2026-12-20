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
	PLAIN = 1, DASH, RIB, LIGHT, HUB, RED, BLUE, GOLD, GREEN, CAP, TURN, INSET, SPINE_START, SPINE_END, SPINE_SHORT,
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
	/* A socket to either side. The end of a run has the last
	 * half of a spine and the tongue that slides under a socket. */
	cut(art, PLAIN, a, -8, 2);
	cut(art, SPINE_SHORT, a, -8, 5);
	cut(art, SPINE_START, a, 0, 4);
	/* This end has open space under its lip. The other end beside
	 * a switch brings a strip of orange into the void. */
	cut(art, SPINE_END, a, 0, 7);
	cut(art, RIB, a, 0, 5);
	cut(art, DASH, a, 0, 6);
}

static void tower(CompArt *art, const AreaSrc *a) {
	frame(art, a, FRAME, -8, -3, 5);
	/* Take the clean stretches of rim from the two lower plates. */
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
	/* Two wires enter the exposed shoulder. Continue the clean
	 * silver edge of the truss across their tips. */
	art->piece[TURN].tile[1][2] = art->piece[PLAIN].tile[1][5] ^ 0x400;
	art->piece[TURN].tile[2][0] = art->piece[PLAIN].tile[2][7] ^ 0x400;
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
				if (id >= first && id <= last) *e = centre->tile[1][0];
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
	/* A single tile of the corner diamond reaches into each side. */
	art->piece[FRAME + 3].tile[4][3] = art->piece[FRAME + 4].tile[1][0];
	art->piece[FRAME + 7].tile[1][3] = art->piece[FRAME + 4].tile[1][0];
	free_centre(art->piece + FRAME);
	free_centre(art->piece + CYAN);
	cut(art, CAP, a, 0, -16);
	cut(art, HUB, a, 8, -7);
	cut(art, PLAIN, a, 5, -12);
	cut(art, RIB, a, 5, -13);
	cut(art, DASH, a, 5, -11);
}

static void panel(CompArt *art, const AreaSrc *a) {
	cut(art, GOLD, a, 3, -4);
	cut(art, FRAME, a, 4, -6);
	cut(art, FRAME + 8, a, -5, 3);
	cut(art, FRAME + 6, a, -5, -6);
	cut(art, GREEN, a, 0, -2);
	/* Both left edges of this green panel meet gold. */
	cut(art, INSET, a, -2, -3);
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

typedef struct { int x, y, w, h; } Block;

typedef struct {
	uint8_t role;
	uint8_t w, h;   /* at the top corner alone */
} Mark;

static bool available(const Mark *plan, int x, int y) {
	return on(x, y) && !plan[y * nm_cur->gw + x].role;
}

/* Find the biggest unframed rectangle. Give the broadest platform
 * first choice so a long strip through it cannot cut it in half. */
static Block largest(const Mark *plan, int min) {
	Block best = {0};
	int score = 0;
	for (int y = 0; y <= nm_cur->gh - min; ++y)
		for (int x = 0; x <= nm_cur->gw - min; ++x) {
			if (!available(plan, x, y)) continue;
			int w = nm_cur->gw - x;
			for (int h = 1; h <= nm_cur->gh - y && w >= min; ++h) {
				int i = 0;
				while (i < w && available(plan, x + i, y + h - 1)) ++i;
				w = i;
				if (w < min || h < min) continue;
				int size = w * h + (w < h ? w : h) * nm_cur->gw * nm_cur->gh;
				if (size <= score) continue;
				score = size;
				best = (Block){ x, y, w, h };
			}
		}
	return best;
}

static int band(int i, int n) { return !i ? 0 : i == n - 1 ? 2 : 1; }

static int button(int group, int w, int h, int i, int j) {
	if (!i || !j || i == w - 1 || j == h - 1) return GOLD;
	if (w == 3 && h == 3) return group == BN4_GROUP_COMP + 1 ? BLUE : RED;
	if (group == BN4_GROUP_COMP) return GREEN;
	if (group == BN4_GROUP_COMP + 2) {
		/* The long green cross on the big gold field. */
		bool across = abs(2 * j + 1 - h) <= 1;
		bool along = abs(2 * i + 1 - w) <= 1;
		return across || along ? GREEN : GOLD;
	}
	return i == 1 || j == 1 || i == w - 2 || j == h - 2 ? GREEN : GOLD;
}

static void platforms(const CompArt *art, Mark *plan) {
	if (art->group == BN4_GROUP_METEOR) return;
	for (;;) {
		Block b = largest(plan, art->group == BN4_GROUP_TOY ? 3 : 2);
		if (!b.w) break;
		Mark *top = &plan[b.y * nm_cur->gw + b.x];
		top->w = b.w;
		top->h = b.h;
		int first = art->group == BN4_GROUP_TOY && b.w == 3 && b.h == 3 ? CYAN : FRAME;
		for (int j = 0; j < b.h; ++j)
			for (int i = 0; i < b.w; ++i)
				top[j * nm_cur->gw + i].role = art->group >= BN4_GROUP_COMP ? button(art->group, b.w, b.h, i, j)
					: first + band(i, b.w) + 3 * band(j, b.h);
	}
}

typedef struct {
	int role;
	bool flip;
} Face;

/* Number of straight panels from here to the next joint or room. */
static int run_length(int x, int y, int dir) {
	int n = 0;
	for (;;) {
		x += dx[dir];
		y += dy[dir];
		if (!on(x, y) || !on(x + dx[dir], y + dy[dir])) break;
		if (on(x + dy[dir], y + dx[dir]) || on(x - dy[dir], y - dx[dir])) break;
		++n;
	}
	return n;
}

static int spine(int x, int y, bool flip) {
	int i = run_length(x, y, flip ? NE : NW);
	int tail = run_length(x, y, flip ? SW : SE);
	if (!i) return tail ? SPINE_START : PLAIN;
	if (!tail) return i == 1 ? SPINE_SHORT : SPINE_END;
	return tail % 2 ? DASH : RIB;
}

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
	if (art->group == BN4_GROUP_METEOR) return (Face){ straight ? spine(x, y, b) : HUB, b };
	if (art->group == BN4_GROUP_TOY) {
		if (!nm_walkway(x, y)) return (Face){ HUB };
		return (Face){ !straight ? DASH : (x + y) % 2 ? PLAIN : RIB, b && c };
	}
	return (Face){ comp_inlays(art) ? GOLD : GREEN };
}

static Face floor_at(const CompArt *art, const Mark *plan, int x, int y) {
	if (art->group == BN4_GROUP_METEOR && !nm_walkway(x, y)) return (Face){ (x + y) % 2 ? LIGHT : HUB };
	int role = plan[y * nm_cur->gw + x].role;
	if (!role) return path(art, x, y);
	if (art->group == BN4_GROUP_TOWER && role == FRAME + 2) return (Face){ FRAME + 6, true };
	if (art->group == BN4_GROUP_TOY && role == FRAME + 1) return (Face){ FRAME + 3, true };
	if (art->group == BN4_GROUP_TOY && role == FRAME + 5) return (Face){ FRAME + 7, true };
	if (role == CYAN + 2) return (Face){ CYAN + 6, true };
	return (Face){ role };
}

static Face dracky_edge(Face f, int dir, bool open) {
	if (f.role == CYAN && dir == NE) f.flip = true;
	if (f.role == DASH && open && dir < 2) return (Face){ CAP };
	if (f.role == HUB) return open ? (Face){ PLAIN, dir == NW || dir == SE } : (Face){ HUB, dir == NE || dir == SW };
	return f;
}

static Face edge_of(const CompArt *art, Face f, int dir, bool open) {
	if (art->group == BN4_GROUP_TOY) return dracky_edge(f, dir, open);
	if (art->group == BN4_GROUP_TOWER) {
		if (!open && f.role == DASH && dir < 2) return (Face){ CAP, dir == NW };
		if (!open) return f;
		if (f.role == HUB && dir < 2) return (Face){ TURN, dir == NE };
		if (f.role == DASH && dir >= 2) return (Face){ CAP, dir == SE };
	}
	if (art->group >= BN4_GROUP_COMP) {
		if (f.role == GOLD && open) return (Face){ dir < 2 ? FRAME : FRAME + 8 };
		if (f.role == GREEN && open) return (Face){ PLAIN, dir == NW || dir == SE };
	} else if (art->group == BN4_GROUP_METEOR) {
		static const int light[] = { 3, 1, 7, 5 };
		if (f.role == LIGHT) return (Face){ FRAME + light[open ? dir : 3 - dir] };
		if (f.role == HUB) return (Face){ FRAME + (open ? (dir < 2 ? 0 : 8) : 4) };
	}
	return f;
}

static int lip_of(const CompArt *art, int role, int dir) {
	int lip = dir < 2 ? 0 : 1;
	if (art->group == BN4_GROUP_METEOR) return lip + (role == RIB || role == DASH || role == SPINE_END || role == SPINE_SHORT);
	return art->group >= BN4_GROUP_COMP || role >= FRAME ? 2 * lip : lip;
}

enum { SHARED, OUTSIDE, WHOLE, INSIDE };

/* Where two frames touch, keep the back pad's lower rim whole. */
static int dracky_join(int here, int next, int dir) {
	if (here < FRAME) return next >= FRAME ? WHOLE : SHARED;
	if (next < FRAME) return INSIDE;
	int band_next = (next - FRAME) % 9;
	int pos = (dir == NW || dir == SE) ? band_next % 3 : band_next / 3;
	if (dir < 2 && pos == 2) return INSIDE;
	if (dir >= 2 && pos == 0) return WHOLE;
	return SHARED;
}

/* At a change of colour the two halves of the diagonal must come
 * from the same join. Take them both with the coloured panel. */
static int join(const CompArt *art, const Mark *plan, Face *f, int dir, int x, int y) {
	if (!on(x, y)) {
		int other = dir ^ 2;
		if (art->group >= BN4_GROUP_COMP && f->role == GOLD && !on(x - dx[dir] + dx[other], y - dy[dir] + dy[other]))
			*f = (Face){ FRAME + 6, dir == NE || dir == SE };
		return OUTSIDE;
	}
	if (art->group == BN4_GROUP_TOY) return dracky_join(f->role, plan[y * nm_cur->gw + x].role, dir);
	if (art->group < BN4_GROUP_COMP) return SHARED;
	int next = floor_at(art, plan, x, y).role;
	if (next == f->role) return SHARED;
	if (f->role == GREEN && next == GOLD) {
		*f = (Face){ INSET, dir == NE || dir == SE };
		return WHOLE;
	}
	return f->role == BLUE || f->role == RED ? WHOLE : INSIDE;
}

/* The outside of a steel plate has transparent corners. Where
 * another plate or truss touches it, use a solid steel join. */
static uint16_t steel_join(const CompArt *art, Face f, int dir, uint16_t e) {
	if (f.role < FRAME || dir >= 2) return e;
	bool left = (dir == NW) != f.flip;
	int pos = f.role - FRAME;
	if (left ? pos % 3 != 0 : pos >= 3) return e;
	return art->piece[FRAME + 3].tile[1][4] ^ (left ? 0x400 : 0);
}

/* Half of a diagonal boundary is on either of the panels it joins.
 * With open space beyond it take the whole edge, including its lip. */
static void wedge(const CompArt *art, uint16_t *dst, const TileGrid *g, Face f, int dir, int side) {
	int w = g->tw;
	int sx = (dir & 1) ? 1 : -1, sy = dir < 2 ? -1 : 1;
	int rx = sx > 0 ? 0 : -1, ry = sy > 0 ? 0 : -1;
	int lip = lip_of(art, f.role, dir);
	bool open = side == OUTSIDE;
	f = edge_of(art, f, dir, open);
	const Sample *s = &art->piece[f.role];
	for (int col = 0; col < 4; ++col) {
		int edge = col < 2 ? 1 : 0;
		int x = rx + col * sx, source = f.flip ? 3 - x : 4 + x;
		int end = open ? edge + lip : edge - (side == SHARED ? (col & 1) : side == INSIDE);
		for (int row = 0; row <= end; ++row) {
			int y = ry + row * sy;
			uint16_t e = s->tile[3 + y][source];
			if (art->group == BN4_GROUP_TOY && (f.role == FRAME + 4 || f.role == CYAN + 4)) e = s->tile[1][0];
			if (art->group == BN4_GROUP_TOWER && side == SHARED && row == edge) e = steel_join(art, f, dir, e);
			if (!(e & 0x3FF)) continue;
			/* A foreground corner can overlap the hanging face of
			 * the previous platform. Keep that wall behind it. */
			int at = y * w + x;
			if (open && dir < 2 && dst[at] && (art->group == BN4_GROUP_TOY || art->group == BN4_GROUP_TOWER)) at += w * g->th;
			dst[at] = e ^ (f.flip ? 0x400 : 0);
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

/* Keep one complete centre even when the meeting point falls
 * halfway between panels. */
static void jewel(const CompArt *art, const TileGrid *g, uint16_t *map, int x, int y, Mark m) {
	bool truss = art->group == BN4_GROUP_TOWER;
	if (truss && (m.w < 4 || m.h < 4)) return;
	uint16_t *dst = centre(g, map, x + (m.w - 1) / 2, y + (m.h - 1) / 2);
	if (!dst) return;
	int right = !(m.w % 2), left = !(m.h % 2);
	dst += (right - left) * 2 + (right + left) * g->tw;
	const Sample *s = &art->piece[truss ? INSET : m.role + 4];
	for (int i = 1; i <= 4; ++i) {
		int half = i == 1 || i == 4 ? 2 : 4;
		for (int j = -half; j < half; ++j)
			dst[(i - 3) * g->tw + j] = s->tile[i][j + 4];
	}
}

bool comp_inlays(const CompArt *art) {
	return art && art->group == BN4_GROUP_COMP + 2;
}

bool comp_draw(const CompArt *art, const TileGrid *g, uint16_t *map) {
	if (!art || art->invalid || !art->ready || nm_cur->rise || nm_cur->nstairs) return false;
	Mark *plan = calloc((size_t)nm_cur->gw * nm_cur->gh, sizeof *plan);
	if (!plan) return false;
	platforms(art, plan);
	for (int y = 0; y < nm_cur->gh; ++y)
		for (int x = 0; x < nm_cur->gw; ++x) {
			if (!on(x, y)) continue;
			uint16_t *dst = centre(g, map, x, y);
			if (!dst) {
				free(plan);
				if (!comp_inlays(art)) memset(map, 0, (size_t)g->tw * g->th * 2 * sizeof *map);
				return false;
			}
			/* Two gold rims meeting above a gap. The picker can
			 * borrow the green circuit's join here. Take the two
			 * ends of the gold field's bottom panel instead. */
			if (comp_inlays(art) && on(x + 1, y) && on(x, y + 1) && !on(x + 1, y + 1)) {
				dst[2 * g->tw - 1] = art->piece[FRAME + 8].tile[3][7];
				dst[2 * g->tw] = art->piece[FRAME + 8].tile[3][0];
			}
			Face face = floor_at(art, plan, x, y);
			for (int dir = 0; dir < 4; ++dir) {
				Face piece = face;
				int side = join(art, plan, &piece, dir, x + dx[dir], y + dy[dir]);
				if (side == OUTSIDE && comp_inlays(art)) continue;
				wedge(art, dst, g, piece, dir, side);
			}
		}
	if (art->group == BN4_GROUP_TOY || art->group == BN4_GROUP_TOWER)
		for (int i = 0; i < nm_cur->gw * nm_cur->gh; ++i)
			if (plan[i].w) jewel(art, g, map, i % nm_cur->gw, i / nm_cur->gw, plan[i]);
	free(plan);
	return true;
}
