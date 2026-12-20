/* Red Sun's Net maps. Read the rims as strips of a single plate.
 * The layout and the floor tests still use the full set of maps. */
#include "bn4_net.h"

#include <stdlib.h>
#include <string.h>

#include "bn4.h"
#include "rom.h"
#include "tiles_parts.h"

enum { BLACK_EARTH, UNDERNET, GOLD_COUNTRY, GREEN_COUNTRY, WHITE_COUNTRY, BLUE_TOWN };
typedef struct { uint16_t tile[16][28]; } Plate;
typedef struct { uint16_t tile[8][12]; } Joint;
enum { ELBOW, TOP, FOOT, STRAIGHT, END_NW, END_SW, FORK_NE, FORK_SE, NJOINTS };
struct Bn4Net {
	int kind;
	Plate room, ring, upper;
	Joint joint[NJOINTS];
	uint16_t side[16], high[16];
};

enum Face { FROM_LEFT, FROM_RIGHT, GOLD_DECK, EYE, TEAL, TILED };

/* The maps' own colours and tiles, in a box around a plate centre.
 * Read the half clear of cables and paths, reflected on the other
 * side. Keep the eye on its own plane whole. The two tiled country
 * maps need a length of clean upper rim continued past a stair. */
static void plate(Plate *p, const AreaSrc *src, int cx, int cy, enum Face face) {
	/* The raised plate has a cable on its lower right. */
	int plane = face == EYE || face == GOLD_DECK;
	int margin = face == TEAL ? 16 : 0;
	if (cx < 112 || cy < 56 + margin || cx + 112 + 2 * margin > src->tw * 8
	    || cy + 72 + margin > src->th * 8 || plane >= src->layers) return;
	for (int y = -7; y < 9; ++y)
		for (int x = -14; x < 14; ++x) {
			bool left = face == FROM_LEFT || (face == GOLD_DECK && y >= 0);
			bool mirror = face != EYE && (left ? x >= 0 : x < 0);
			int i = mirror ? -x - 1 : x, j = y;
			/* The teal rim encloses four panels. Leave out the central
			 * half of each axis, including its warp tile. */
			if (face == TEAL) {
				if (i >= 2 * abs(j + (j < 0))) i += 4;
				else j += j < 0 ? -2 : 2;
			}
			if (face == TILED && y >= -5 && y <= -2 && i >= 2 * (y + 6)) {
				i -= 2 * (y + 6);
				j = -6;
			}
			int at = (cy / 8 + j) * src->tw + cx / 8 + i;
			uint16_t e = src->tile[plane][at];
			if (e & 0x3FF) p->tile[y + 7][x + 14] = mirror ? e ^ 0x400 : e;
		}
}

/* The green rings and Town's blue ones join paths of the same pale
 * colour. Follow one clean cross section of each all the way round
 * the platform, with the usual half-tile step at the edge. */
static void ribbon(uint16_t *side, const AreaSrc *src, int cx, int cy, int slope, int extra) {
	if (cx < 8 || cy < 32 + 8 * extra || cx + 8 > src->tw * 8 || cy + 32 + 8 * extra > src->th * 8) return;
	for (int i = 0; i < 16; ++i) {
		/* The green deck is a tile wider on either side. Use both
		 * edges without widening its projection on the layer. */
		int row = cy / 8 + i / 2 - 4 + (i < 8 ? -extra : extra);
		uint16_t e = src->tile[0][row * src->tw + cx / 8 - ((i & 1) == (slope > 0))];
		side[i] = e && slope > 0 ? e ^ 0x400 : e;
	}
}

/* One bend or connector with a short length of its approaches. */
static void joint(Joint *j, const AreaSrc *src, int cx, int cy) {
	if (cx < 48 || cy < 32 || cx + 48 > src->tw * 8 || cy + 32 > src->th * 8) return;
	for (int y = 0; y < 8; ++y)
		for (int x = 0; x < 12; ++x)
			j->tile[y][x] = src->tile[0][(cy / 8 + y - 4) * src->tw + cx / 8 + x - 6];
}

/* The elbow provides the two arms on the left of each fork.
 * Reflect one of the end caps to make the single arm on the right. */
static void fork_joint(Joint *fork, const Joint *elbow, const Joint *end) {
	*fork = *elbow;
	for (int y = 0; y < 8; ++y)
		for (int x = 6; x < 12; ++x) {
			uint16_t e = end->tile[y][11 - x];
			fork->tile[y][x] = e ? e ^ 0x400 : 0;
		}
}

static int net_kind(const AreaSrc *area) {
	if (area->rom != 1 + XROM_BN4_RED_SUN_US) return -1;
	if (area->group == BN4_GROUP_UNDERNET && area->number == BN4_MAP_BLACK_EARTH + 1) return BLACK_EARTH;
	if (area->group == BN4_GROUP_UNDERNET && area->number == 3) return UNDERNET;
	if (area->group == BN4_GROUP_TOWN && area->number == 3) return BLUE_TOWN;
	if (area->group == BN4_GROUP_COUNTRIES) {
		if (!area->number) return GOLD_COUNTRY;
		if (area->number == 1) return GREEN_COUNTRY;
		if (area->number == 3) return WHITE_COUNTRY;
	}
	return -1;
}

/* Pixel centres on the main map's tile grid, before its mirror and
 * the alternate maps are added. No indices depend on another sheet. */
Bn4Net *bn4_net_learn(const AreaSrc *src) {
	int kind = net_kind(src);
	if (kind < 0) return NULL;
	Bn4Net *p = calloc(1, sizeof *p);
	if (!p) return NULL;
	p->kind = kind;
	if (kind == BLACK_EARTH) {
		plate(&p->room, src, 272, 768, FROM_LEFT);
		plate(&p->upper, src, 1072, 320, TEAL);
		joint(&p->joint[ELBOW], src, 1168, 512);
		joint(&p->joint[TOP], src, 624, 304);
		joint(&p->joint[FOOT], src, 688, 816);
	}
	if (kind == UNDERNET) {
		plate(&p->room, src, 1024, 720, FROM_RIGHT);
		joint(&p->joint[ELBOW], src, 544, 320);
		joint(&p->joint[FOOT], src, 320, 432);
		/* Two steel hubs with opposite approaches. The lower hub meets a
		 * second connector on its right. Close it with the upper one's rim. */
		joint(&p->joint[END_NW], src, 800, 448);
		joint(&p->joint[END_SW], src, 800, 576);
		for (int y = 0; y < 8; ++y)
			for (int x = 6; x < 12; ++x)
				p->joint[END_SW].tile[y][x] = p->joint[END_NW].tile[y][x];
		fork_joint(&p->joint[FORK_NE], &p->joint[ELBOW], &p->joint[END_NW]);
		fork_joint(&p->joint[FORK_SE], &p->joint[ELBOW], &p->joint[END_SW]);
		/* The upward bend meets a second joint. Turn the elbow's bare
		 * shoulder above the pin, its connected shoulder below it. */
		for (int y = 0; y < 8; ++y)
			for (int x = 0; x < 12; ++x) {
				bool mirror = (y < 4) == (x < 6);
				uint16_t e = p->joint[ELBOW].tile[y][mirror ? 11 - x : x];
				p->joint[TOP].tile[y][x] = mirror && e ? e ^ 0x400 : e;
			}
		plate(&p->ring, src, 256, 176, EYE);
		plate(&p->upper, src, 960, 432, GOLD_DECK);
	}
	if (kind == GOLD_COUNTRY) {
		ribbon(p->side, src, 672, 272, 1, 0);
		ribbon(p->high, src, 832, 352, 1, 1);
		joint(&p->joint[STRAIGHT], src, 640, 192);
		plate(&p->room, src, 544, 784, TILED);
		plate(&p->ring, src, 960, 736, FROM_RIGHT);
	}
	if (kind == WHITE_COUNTRY) {
		ribbon(p->side, src, 352, 768, 1, 0);
		ribbon(p->high, src, 816, 296, 1, 0);
		joint(&p->joint[STRAIGHT], src, 384, 784);
		plate(&p->room, src, 448, 368, TILED);
		plate(&p->ring, src, 192, 656, FROM_LEFT);
	}
	if (kind == GREEN_COUNTRY) {
		ribbon(p->side, src, 624, 304, -1, 0);
		joint(&p->joint[STRAIGHT], src, 512, 616);
		joint(&p->joint[ELBOW], src, 768, 552);
		joint(&p->joint[TOP], src, 576, 456);
		joint(&p->joint[FOOT], src, 576, 648);
		plate(&p->ring, src, 576, 232, FROM_RIGHT);
	}
	if (kind == BLUE_TOWN) {
		ribbon(p->side, src, 656, 216, 1, 0);
		joint(&p->joint[STRAIGHT], src, 224, 192);
		joint(&p->joint[ELBOW], src, 992, 384);
		joint(&p->joint[FOOT], src, 736, 512);
		plate(&p->ring, src, 928, 256, FROM_RIGHT);
	}
	return p;
}

typedef struct {
	const Bn4Net *art;
	const TileGrid *g;
	TileFloor level;
	uint16_t *map;
	int width;
	uint8_t *cells;
} Paint;

enum { TRACK = 1, ROOM = 2, ISLAND = 3 };

static int cell(const Paint *p, int a, int b) {
	a += p->width / 2;
	b += p->width / 2;
	if (a < 0 || a >= p->width || b < 0 || b >= p->width) return 0;
	return p->cells[b * p->width + a];
}

static bool on(const Paint *p, int a, int b) {
	return cell(p, a, b) != 0;
}

static bool block(const Paint *p, int a, int b) {
	return cell(p, a, b) >= ROOM;
}

/* A steel rim needs two panels across. The countries' tiled platforms
 * need three, leaving the raised and the winding roads their own colour. */
static void platforms(const Paint *p, TileFloor floor) {
	int w = p->width, size = p->art->side[8] ? 3 : 2;
	for (int b = 0; b < w; ++b)
		for (int a = 0; a < w; ++a)
			if (TILE_MATERIAL(floor(a - w / 2, b - w / 2, NULL))) p->cells[b * w + a] = TRACK;
	for (int b = 0; b <= w - size; ++b)
		for (int a = 0; a <= w - size; ++a) {
			uint8_t *start = &p->cells[b * w + a];
			if (!*start) continue;
			int n = 0;
			for (int y = 0; y < size; ++y)
				for (int x = 0; x < size; ++x) n += start[y * w + x] != 0;
			if (n == size * size)
				for (int y = 0; y < size; ++y) memset(start + y * w, ROOM, size);
		}
}

/* Set the small islands apart from the longer green slabs. A one-wide
 * approach does not belong to the rim. */
static void islands(const Paint *p) {
	int w = p->width;
	for (int b = 2; b < w - 2; ++b)
		for (int a = 2; a < w - 2; ++a) {
			uint8_t *c = &p->cells[b * w + a];
			if (*c != ROOM) continue;
			bool small = true;
			for (int d = -1; d <= 1; ++d) {
				if (c[d * w - 2] >= ROOM || c[d * w + 2] >= ROOM || c[d - 2 * w] >= ROOM || c[d + 2 * w] >= ROOM) small = false;
				for (int j = -1; j <= 1; ++j) if (c[d * w + j] != ROOM) small = false;
			}
			if (small) for (int d = -1; d <= 1; ++d) memset(c + d * w - 1, ISLAND, 3);
		}
}

static int edge(const Paint *p, int a, int b, int da, int db) {
	if (!block(p, a - da, b - db)) return -1;
	return !block(p, a + da, b + db);
}

/* Box offsets in world coordinates relative to the centre panel.
 * Keep one copy of each corner. Repeat just the centre along a long
 * edge, including the teeth below it. */
static uint16_t at_plate(const Plate *room, int a, int b) {
	int u = a + b, v = (b - a) / 2;
	if (u < -112 || u >= 112 || v < -56 || v >= 72) return 0;
	return room->tile[(v + 56) / 8][(u + 112) / 8];
}

/* An edge tile may be centred just beyond the floor, especially
 * under a corner. Find the nearest part of the platform it belongs to. */
static bool closest(const Paint *p, int *a, int *b, int *dx, int *dy) {
	if (block(p, *a, *b)) return true;
	int ax = *dx < 0 ? -1 : 1, by = *dy < 0 ? -1 : 1;
	bool x = block(p, *a + ax, *b), y = block(p, *a, *b + by);
	if (!x && !y && !block(p, *a + ax, *b + by)) return false;
	if (x && y) {
		if (abs(*dx) > abs(*dy)) y = false; else x = false;
	}
	if (!y) { *a += ax; *dx -= ax * 32; }
	if (!x) { *b += by; *dy -= by * 32; }
	return true;
}

/* The same projected height test the floor picker uses. */
static bool raised(const Paint *p, int a, int b) {
	const bool upper = true;
	return p->level && p->level(a, b, &upper) != TILE_VOID;
}

static const uint16_t *strip(const Paint *p, int a, int b) {
	return p->art->high[8] && raised(p, a, b) ? p->art->high : p->art->side;
}

/* At an inside corner the rim follows the nearer of the two ends of
 * the void. At an outside corner both sides must reach the tile. */
static uint16_t band(const Paint *p, int a, int b, int dx, int dy) {
	int da = dx > 0 ? 1 : -1, db = dy > 0 ? 1 : -1;
	bool x = on(p, a + da, b), y = on(p, a, b + db);
	bool mirror = abs(dx) > abs(dy);
	int d;
	if (on(p, a, b)) {
		if (x && y && on(p, a + da, b + db)) return strip(p, a, b)[8];
		if (x && y) mirror = !mirror;
		else if (x != y) mirror = y;
		d = mirror ? -dx : dy;
	} else {
		if (!x && !y) {
			if (!on(p, a + da, b + db)) return 0;
			if (da == db) return 0;
			mirror = !mirror;
		} else if (x != y) mirror = x;
		d = mirror ? da * 32 - dx : dy - db * 32;
		if (mirror || !y) a += da;
		if (!mirror || !x) b += db;
	}
	if (d < -22 || d > 30) return 0;
	uint16_t e = strip(p, a, b)[(d + 32) / 4];
	return mirror && e ? e ^ 0x400 : e;
}

enum { NE = 1, SE = 2, SW = 4, NW = 8 };

static bool clear_sides(const Paint *p, int a, int b) {
	for (int x = -1; x <= 1; x += 2)
		for (int y = -1; y <= 1; y += 2)
			if (on(p, a + x, b + y)) return false;
	return true;
}

static int steel_joint(int arms, bool *mirror) {
	int n = tl_popcount64(arms);
	if (n == 1) {
		*mirror = arms == NE || arms == SE;
		return arms == NE || arms == NW ? END_NW : END_SW;
	}
	if (n != 3) return -1;
	int missing = (NE | SE | NW | SW) ^ arms;
	*mirror = missing == NW || missing == SW;
	return missing == NW || missing == NE ? FORK_SE : FORK_NE;
}

static int part(const Paint *p, int a, int b, bool *mirror) {
	if (cell(p, a, b) != TRACK || raised(p, a, b)) return -1;
	int arms = (on(p, a + 1, b) ? NE : 0) | (on(p, a, b + 1) ? SE : 0)
	         | (on(p, a - 1, b) ? SW : 0) | (on(p, a, b - 1) ? NW : 0);
	if (p->art->kind == UNDERNET) {
		int joint = steel_joint(arms, mirror);
		if (joint >= 0) return joint;
	}
	*mirror = arms == (NE | SE) || arms == (NE | SW);
	if (arms == (SW | NW) && !on(p, a - 1, b - 1)) return ELBOW;
	if (arms == (NE | SE) && !on(p, a + 1, b + 1)) return ELBOW;
	if (arms == (SE | SW) && !on(p, a - 1, b + 1)) return TOP;
	if (arms == (NW | NE) && !on(p, a + 1, b - 1)) return FOOT;
	/* The countries and Town punctuate long straights with a seam.
	 * Space these a few panels apart, away from junctions. */
	if ((arms == (NW | SE) || arms == (NE | SW)) && !((a + b) & 3) && clear_sides(p, a, b)) return STRAIGHT;
	return -1;
}

static bool in_joint(int k, int u, int v, bool steel) {
	if (abs(u) > 44 || abs(v) > 28) return false;
	if (steel) return true;
	/* On the pale roads only the inside of a turn curves. The
	 * walkable outside corner still needs its whole top. */
	if (k == ELBOW) return u <= -12 && abs(v) <= 12;
	if (k == FOOT) return v <= -4 && abs(u) <= 28;
	if (k == TOP) return v >= 12 && abs(u) <= 28;
	return abs(u / 2 + v) <= 22 && abs(u / 2 - v) <= 22;
}

/* The teeth at the back and front of a neighbouring path can
 * reach just beyond its panel. Keep them clear of the caps and forks. */
static bool in_steel_joint(const Paint *p, int k, int a, int b, int u, int v) {
	if (v <= -12 && cell(p, a + 1, b - 1) == TRACK) return false;
	if (v >= 20 && cell(p, a - 1, b + 1) == TRACK) return false;
	/* Keep the fork between the three approaches, even when one
	 * of them runs straight into the teeth of a plate. */
	if (k >= FORK_NE) return abs(u) <= 28 && abs(v) <= 20;
	int side = u > 0 ? 1 : -1;
	return abs(u) <= 28 || !on(p, a + side, b + side);
}

/* Place a whole bend at the turn. Its shoulders stop at the adjacent
 * panel's centre. Never lend a joint to the middle of a broad road. */
static void joins(const Paint *p, int a, int b, int dx, int dy, int pos) {
	for (int i = 0; i < 4; ++i) {
		int da = i & 1 ? (dx > 0 ? 1 : -1) : 0, db = i & 2 ? (dy > 0 ? 1 : -1) : 0;
		bool mirror;
		int k = part(p, a + da, b + db, &mirror);
		if (k < 0 || !p->art->joint[k].tile[4][6]) continue;
		int u = dx + dy - 32 * (da + db), v = (dy - dx) / 2 + 16 * (da - db);
		if (k >= END_NW && ((i && on(p, a, b)) || !in_steel_joint(p, k, a + da, b + db, u, v))) continue;
		if (mirror) u = -u;
		/* The left shoulder of the green seam includes another branch. */
		if (p->art->kind == GREEN_COUNTRY && k == STRAIGHT && u < 0) continue;
		if (!in_joint(k, u, v, !p->art->side[8])) continue;
		uint16_t e = p->art->joint[k].tile[(v + 32) / 8][(u + 48) / 8];
		p->map[pos] = mirror && e ? e ^ 0x400 : e;
		p->map[pos + p->g->tw * p->g->th] = 0;
		return;
	}
}

static uint16_t platform_tile(const Paint *p, int a, int b, int dx, int dy) {
	if (!closest(p, &a, &b, &dx, &dy)) return 0;
	if (p->art->high[8] && raised(p, a, b)) return 0;
	int sx = edge(p, a, b, 1, 0), sy = edge(p, a, b, 0, 1);
	int da = dx > 0 ? 1 : -1, db = dy > 0 ? 1 : -1;
	if (sx != da && sy != db && !block(p, a + da, b + db)) {
		if (abs(dx) < abs(dy)) sx = da;
		else sy = db;
	}
	int ax = sx * 32 + dx, by = sy * 32 + dy;
	/* The middle of the gold and white plates is plain. At a join
	 * between two repeats, sample inside the diamond, clear of its lines. */
	if (p->art->side[8] && !sx && !sy) {
		if (abs(dx) >= 10 && !edge(p, a + da, b, 1, 0)) ax -= da * 16;
		if (abs(dy) >= 10 && !edge(p, a, b + db, 0, 1)) by -= db * 16;
	}
	bool upper = cell(p, a, b) == ISLAND || (p->art->kind == UNDERNET && raised(p, a, b));
	return at_plate(upper ? &p->art->upper : &p->art->room, ax, by);
}

static void paint_tile(const Paint *p, int tx, int ty) {
	const TileGrid *g = p->g;
	int u = tx * 8 + 4 - g->tw * 4 - g->ex - g->ey, v = ty * 8 - g->th * 4 - (g->ey - g->ex) / 2;
	/* The gold plates sit four pixels higher on the tile grid. */
	if (p->art->kind == GOLD_COUNTRY) v += 4;
	int x = u / 2 - v, y = u / 2 + v;
	int a = tl_floordiv(x, 32), b = tl_floordiv(y, 32);
	int dx = x - 32 * a - 16, dy = y - 32 * b - 16;
	int pos = ty * g->tw + tx, front = pos + g->tw * g->th;
	bool path = cell(p, a, b) == TRACK
	         || (abs(dx) >= 10 && cell(p, a + (dx > 0 ? 1 : -1), b) == TRACK)
	         || (abs(dy) >= 10 && cell(p, a, b + (dy > 0 ? 1 : -1)) == TRACK);
	if (p->art->side[8]) {
		p->map[pos] = band(p, a, b, dx, dy);
		p->map[front] = 0;
	}
	if (!block(p, a, b)) joins(p, a, b, dx, dy, pos);
	if (p->art->kind == GREEN_COUNTRY || p->art->kind == BLUE_TOWN) return;
	uint16_t e = platform_tile(p, a, b, dx, dy);
	/* A tile reaches six world units either side of its centre.
	 * Keep the path on the back plane under a plate's teeth. */
	if (!e) return;
	if (path) {
		p->map[front] = e;
	} else {
		p->map[pos] = e;
		p->map[front] = 0;
	}
}

static void ring(const Paint *p, int a, int b, int ha, int hb) {
	const TileGrid *g = p->g;
	int cx = g->tw * 4 + g->ex + g->ey + 32 * (a + b + 1);
	int cy = g->th * 4 + (g->ey - g->ex) / 2 + 16 * (b - a) + 4;
	cx += (ha + hb) * 16;
	cy += (hb - ha) * 8;
	int radius = p->art->kind == UNDERNET ? 10 : 9;
	for (int j = -5; j < 6; ++j)
		for (int i = -radius; i < radius; ++i) {
			int u = abs(8 * i + 4) - 4, v = 8 * (abs(j) - 1);
			if (p->art->kind != UNDERNET && u * u + 4 * v * v > 72 * 72) continue;
			int tx = cx / 8 + i, ty = cy / 8 + j;
			if (tx < 0 || tx >= g->tw || ty < 0 || ty >= g->th) continue;
			uint16_t e = p->art->ring.tile[j + 7][i + 14];
			if (!e) continue;
			int at = ty * g->tw + tx;
			p->map[at + g->tw * g->th] = e;
		}
}

/* A ring sits in the middle of a broad platform, including one
 * between panels on an even width. Ignore the one-wide exits. */
static int centre(const Paint *p, int a, int b, int da, int db) {
	int lo = 1, hi = 1;
	while (block(p, a - lo * da, b - lo * db)) ++lo;
	while (block(p, a + hi * da, b + hi * db)) ++hi;
	return lo < 2 || hi < lo || hi > lo + 1 ? -1 : hi - lo;
}

static void hub(const Paint *p, int a, int b) {
	int ha = centre(p, a, b, 1, 0), hb = centre(p, a, b, 0, 1);
	if (ha < 0 || hb < 0 || raised(p, a, b)) return;
	int range = p->art->kind == GREEN_COUNTRY || p->art->kind == BLUE_TOWN ? 1 : 2;
	for (int i = -range; i <= range + ha; ++i)
		for (int j = -range; j <= range + hb; ++j)
			if (!on(p, a + i, b + j)) return;
	ring(p, a, b, ha, hb);
}

void bn4_net_draw(const Bn4Net *art, const TileGrid *g, TileFloor floor, TileFloor level, uint16_t *map) {
	if (!art) return;
	/* The projected half-width on either axis is (4*tw + 8*th) / 64
	 * panels. Leave room for the map origin, faces and neighbours. */
	int w = (g->tw + 2 * g->th) / 8 + 14;
	Paint p = { art, g, level, map, w, calloc((size_t)w * w, 1) };
	if (!p.cells) return;
	platforms(&p, floor);
	if (art->kind == BLACK_EARTH) islands(&p);
	for (int ty = 0; ty < g->th; ++ty)
		for (int tx = 0; tx < g->tw; ++tx) paint_tile(&p, tx, ty);
	if (art->kind != BLACK_EARTH) {
		for (int b = -w / 2; b < w - w / 2; ++b)
			for (int a = -w / 2; a < w - w / 2; ++a)
				if (block(&p, a, b)) hub(&p, a, b);
	}
	free(p.cells);
}
