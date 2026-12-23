/* Yai draws the layer (duty_glide.h): its floor worn down to one line of
 * panels, the bumps left out, and what is left told as lanes and the spots
 * where they meet. */
#include "duty_glide.h"

#include <math.h>
#include <string.h>

enum { RAW_SPOTS = 200, RAW_LANES = 240, RAW_CELLS = 6000 };
enum { STUB = 4 };                      /* a dead end shorter than this is a bump, not a lane */

static uint8_t on[MAP_H][MAP_W];        /* the floor, and then what is left of it */
static uint8_t deep[MAP_H][MAP_W];      /* how many panels from the edge, 1 on it */
static bool old;                        /* one of yesterday's, not this layer */

/* While it is drawn: spots with a panel each, lanes with their panels */
static struct {
	uint16_t spot[RAW_SPOTS];
	uint8_t many[RAW_SPOTS];              /* lanes that leave it */
	struct { uint8_t a, b; uint16_t at, len; } lane[RAW_LANES];   /* len 0: rubbed out */
	uint16_t cell[RAW_CELLS];
	int spots, lanes, cells, home;
	bool full;
} R;

static bool in(int x, int y) { return x >= 0 && y >= 0 && x < MAP_W && y < MAP_H; }
static bool lit(int x, int y) { return in(x, y) && on[y][x]; }
static int xof(int c) { return c % MAP_W; }
static int yof(int c) { return c / MAP_W; }
static const int step[4][2] = { { 1, 0 }, { 0, 1 }, { -1, 0 }, { 0, -1 } };

/* ---- the floor ---- */

/* Nobody lost gets through a lock, and an arrow lane carries one way only */
static bool shut(int x, int y) {
	for (int i = 0; i < layer.nblocks; ++i)
		if (layer.block[i].x == x && layer.block[i].y == y) return true;
	return layer_lane_dir(x, y) >= 0;
}

static int flood(int from) {
	static uint16_t queue[MAP_W * MAP_H];
	int n = 0;
	memset(on, 0, sizeof on);
	on[yof(from)][xof(from)] = 1;
	queue[n++] = (uint16_t)from;
	for (int k = 0; k < n; ++k)
		for (int d = 0; d < 4; ++d) {
			int x = xof(queue[k]) + step[d][0], y = yof(queue[k]) + step[d][1];
			if (!in(x, y) || on[y][x] || layer.cell[y][x] != C_PATH || shut(x, y)) continue;
			on[y][x] = 1;
			queue[n++] = (uint16_t)(y * MAP_W + x);
		}
	return n;
}

static void measure(void) {
	memset(deep, 0, sizeof deep);
	for (int ring = 1, more = 1; more; ++ring) {
		more = 0;
		for (int y = 0; y < MAP_H; ++y)
			for (int x = 0; x < MAP_W; ++x) {
				if (!on[y][x] || deep[y][x]) continue;
				bool edge = false;
				for (int k = 0; k < 9; ++k) {
					int u = x + k % 3 - 1, v = y + k / 3 - 1;
					edge |= !lit(u, v) || (deep[v][u] && deep[v][u] < ring);
				}
				if (edge) deep[y][x] = (uint8_t)ring;
				else more = 1;
			}
	}
}

/* ---- worn down to a line ---- */

static int beside(int x, int y) {
	int n = 0;
	for (int d = 0; d < 4; ++d) n += lit(x + step[d][0], y + step[d][1]);
	return n;
}

/* Whether the ones beside (x, y) still reach each other round it */
static bool spare(int x, int y) {
	static const int ring[8][2] = { { 1, 0 }, { 1, 1 }, { 0, 1 }, { -1, 1 }, { -1, 0 }, { -1, -1 }, { 0, -1 }, { 1, -1 } };
	int runs = 0, all = 0;
	for (int k = 0; k < 8; ++k) all += lit(x + ring[k][0], y + ring[k][1]);
	if (all == 8) return false;
	for (int k = 0; k < 8; k += 2) {
		bool here = lit(x + ring[k][0], y + ring[k][1]);
		bool next = lit(x + ring[k + 1][0], y + ring[k + 1][1]) && lit(x + ring[(k + 2) % 8][0], y + ring[(k + 2) % 8][1]);
		runs += here && !next;
	}
	return runs == 1;
}

/* The arrival and the middle of every room are somewhere to go, however
 * close to the way they lie */
static bool kept(int x, int y, int home) {
	for (int i = 0; !old && i < layer.nrooms; ++i)
		if (layer.rooms[i].x + layer.rooms[i].w / 2 == x && layer.rooms[i].y + layer.rooms[i].h / 2 == y) return true;
	return y * MAP_W + x == home;
}

/* From the edge in, so the line runs down the middle */
static void wear(int home) {
	for (int ring = 1; ring < MAP_W / 2; ++ring)
		for (int more = 1; more;) {
			more = 0;
			for (int y = 0; y < MAP_H; ++y)
				for (int x = 0; x < MAP_W; ++x) {
					if (!on[y][x] || deep[y][x] > ring || beside(x, y) < 2 || !spare(x, y) || kept(x, y, home)) continue;
					on[y][x] = 0;
					more = 1;
				}
		}
}

/* ---- lanes and spots ---- */

static int spot_at(int cell) {
	for (int i = 0; i < R.spots; ++i)
		if (R.spot[i] == cell) return i;
	return -1;
}

static int depth_at(int spot) { return deep[yof(R.spot[spot])][xof(R.spot[spot])]; }

static void add_cell(int c) {
	if (R.cells < RAW_CELLS) R.cell[R.cells++] = (uint16_t)c;
	else R.full = true;
}

/* From spot `a` through panel `next` to the spot at its end. Each lane is
 * found from both of its ends and kept once. */
static void trace(int a, int next) {
	int from = R.spot[a], at = R.cells, c = next, before = from;
	add_cell(from);
	while (spot_at(c) < 0 && !R.full) {
		add_cell(c);
		int go = -1;
		for (int d = 0; d < 4; ++d) {
			int x = xof(c) + step[d][0], y = yof(c) + step[d][1];
			if (lit(x, y) && y * MAP_W + x != before) go = y * MAP_W + x;
		}
		before = c;
		if (go < 0) { R.full = true; break; }
		c = go;
	}
	add_cell(c);
	int b = spot_at(c), len = R.cells - at;
	bool again = b < a || (b == a && R.cell[at + 1] > R.cell[at + len - 2]);
	if (again || R.full || R.lanes == RAW_LANES) {
		R.full |= !again;
		R.cells = at;
		return;
	}
	R.lane[R.lanes].a = (uint8_t)a;
	R.lane[R.lanes].b = (uint8_t)b;
	R.lane[R.lanes].at = (uint16_t)at;
	R.lane[R.lanes].len = (uint16_t)len;
	++R.lanes;
	++R.many[a];
	++R.many[b];
}

static void draw_lanes(int home) {
	memset(&R, 0, sizeof R);
	for (int y = 0; y < MAP_H; ++y)
		for (int x = 0; x < MAP_W; ++x) {
			int c = y * MAP_W + x;
			if (!on[y][x] || (beside(x, y) == 2 && c != home)) continue;
			if (R.spots == RAW_SPOTS) { R.full = true; return; }
			if (c == home) R.home = R.spots;
			R.spot[R.spots++] = (uint16_t)c;
		}
	for (int i = 0; i < R.spots; ++i)
		for (int d = 0; d < 4; ++d) {
			int x = xof(R.spot[i]) + step[d][0], y = yof(R.spot[i]) + step[d][1];
			if (lit(x, y)) trace(i, y * MAP_W + x);
		}
}

static void rub_out(int l) {
	--R.many[R.lane[l].a];
	--R.many[R.lane[l].b];
	R.lane[l].len = 0;
}

/* Lane l's panels from its end at `spot` on, or toward it */
static void copy_lane(int l, int spot, bool toward, bool whole) {
	int n = R.lane[l].len, at = R.lane[l].at;
	bool back = (R.lane[l].a != spot) != toward;
	for (int k = whole ? 0 : 1; k < n; ++k) add_cell(R.cell[at + (back ? n - 1 - k : k)]);
}

/* Lanes l and m meet at `spot`: one lane from l's far end to m's */
static void join(int l, int m, int spot) {
	int at = R.cells;
	int a = R.lane[l].a == spot ? R.lane[l].b : R.lane[l].a, b = R.lane[m].a == spot ? R.lane[m].b : R.lane[m].a;
	copy_lane(l, spot, true, true);
	copy_lane(m, spot, false, false);
	if (R.full) return;
	R.lane[l].a = (uint8_t)a;
	R.lane[l].b = (uint8_t)b;
	R.lane[l].at = (uint16_t)at;
	R.lane[l].len = (uint16_t)(R.cells - at);
}

/* The two lanes of a spot that is no fork any more */
static bool smooth(void) {
	for (int s = 0; s < R.spots; ++s) {
		if (R.many[s] != 2 || s == R.home) continue;
		int found[2] = { -1, -1 }, n = 0;
		for (int l = 0; l < R.lanes && n < 2; ++l)
			if (R.lane[l].len && (R.lane[l].a == s) != (R.lane[l].b == s)) found[n++] = l;
		if (n < 2) continue;                /* (a ring by itself) */
		join(found[0], found[1], s);
		R.lane[found[1]].len = 0;
		R.many[s] = 0;
		return !R.full;
	}
	return false;
}

/* A bump on a platform or a lane: too short to be a way somewhere */
static bool trim(void) {
	for (int l = 0; l < R.lanes; ++l) {
		if (!R.lane[l].len) continue;
		int a = R.lane[l].a, b = R.lane[l].b, n = R.lane[l].len - 1;
		if (a == b && n < 3 * STUB) { rub_out(l); return true; }
		int tip = R.many[a] == 1 ? a : R.many[b] == 1 ? b : -1;
		if (tip < 0 || tip == R.home || a == b) continue;
		int root = tip == a ? b : a;
		if (n + 1 - depth_at(root) >= (depth_at(tip) > 1 ? STUB - 1 : STUB)) continue;
		rub_out(l);
		return true;
	}
	return false;
}

/* Two forks on one platform are one. The lanes of the one that goes run on
 * to the one that stays. */
static bool merge(void) {
	for (int l = 0; l < R.lanes; ++l) {
		int a = R.lane[l].a, b = R.lane[l].b, n = R.lane[l].len - 1;
		if (n < 0 || a == b || (R.many[a] < 3 && a != R.home) || (R.many[b] < 3 && b != R.home)) continue;
		int most = depth_at(a) > depth_at(b) ? depth_at(a) : depth_at(b);
		if (n > (most > 1 ? most + 1 : 2)) continue;
		int stay = b == R.home || (a != R.home && depth_at(b) > depth_at(a)) ? b : a, go = stay == a ? b : a;
		for (int m = 0; m < R.lanes; ++m) {
			if (m == l || !R.lane[m].len) continue;
			for (int twice = 0; twice < 2 && (R.lane[m].a == go || R.lane[m].b == go); ++twice) {
				join(m, l, go);
				if (R.full) return false;
				++R.many[stay];
				--R.many[go];
			}
		}
		rub_out(l);
		return true;
	}
	return false;
}

/* ---- the finished map ---- */

static int sgn(int v) { return (v > 0) - (v < 0); }

/* Clockwise on the screen as on the grid */
static int turn_of(int dx, int dy) {
	int ax = dx < 0 ? -dx : dx, ay = dy < 0 ? -dy : dy, q = 256 * ay / (ax + ay ? ax + ay : 1);
	return sgn(dx) >= 0 ? (dy >= 0 ? q : 1024 - q) % 1024 : dy >= 0 ? 512 - q : 512 + q;
}

static void add_way(GlideMap *m, int s, int way) {
	GlideSpot *p = &m->spot[s];
	int k = deep[p->y][p->x] + 2, n = glide_len(m, way), c = glide_cell(m, way, k < n ? k : n);
	int dx = xof(c) - p->x, dy = yof(c) - p->y, at = p->ways++;
	for (; at > 0 && turn_of(p->dx[at - 1], p->dy[at - 1]) > turn_of(dx, dy); --at) {
		p->way[at] = p->way[at - 1];
		p->dx[at] = p->dx[at - 1];
		p->dy[at] = p->dy[at - 1];
	}
	p->way[at] = (uint8_t)way;
	p->dx[at] = (int8_t)dx;
	p->dy[at] = (int8_t)dy;
}

/* How far to turn from way `in` backwards into way `out` */
static void turns(GlideSpot *s) {
	for (int in = 0; in < s->ways; ++in)
		for (int out = 0; out < s->ways; ++out) {
			float ax = (float)-s->dx[in], ay = (float)-s->dy[in], bx = s->dx[out], by = s->dy[out];
			s->turn[in][out] = (int8_t)lroundf(atan2f(ax * by - ay * bx, ax * bx + ay * by) * 100 / 3.14159f);
		}
}

static bool finish(GlideMap *m) {
	static uint8_t now[RAW_SPOTS];
	for (int s = 0; s < R.spots; ++s) {
		if (!R.many[s]) continue;
		if (m->spots == GLIDE_SPOTS || R.many[s] > GLIDE_WAYS) return false;
		if (s == R.home) m->home = m->spots;
		now[s] = (uint8_t)m->spots;
		m->spot[m->spots++] = (GlideSpot){ .x = (uint8_t)xof(R.spot[s]), .y = (uint8_t)yof(R.spot[s]) };
	}
	for (int l = 0; l < R.lanes; ++l) {
		int n = R.lane[l].len;
		if (!n) continue;
		if (m->lanes == GLIDE_LANES || m->cells + n > GLIDE_CELLS) return false;
		GlideLane *to = &m->lane[m->lanes++];
		*to = (GlideLane){ { now[R.lane[l].a], now[R.lane[l].b] }, (uint16_t)m->cells, (uint16_t)n };
		memcpy(&m->cell[m->cells], &R.cell[R.lane[l].at], (size_t)n * sizeof *m->cell);
		m->cells += n;
	}
	for (int l = 0; l < m->lanes; ++l)
		for (int e = 0; e < 2; ++e) add_way(m, m->lane[l].end[e], 2 * l + e);
	for (int s = 0; s < m->spots; ++s) turns(&m->spot[s]);
	return m->spots > 1;
}

/* A dead end is the middle of the pad out there, not the bump past it */
static void draw_back(void) {
	for (int l = 0; l < R.lanes; ++l) {
		if (!R.lane[l].len) continue;
		int a = R.lane[l].a, b = R.lane[l].b, tip = R.many[b] == 1 && b != R.home ? b : R.many[a] == 1 && a != R.home ? a : -1;
		if (tip < 0) continue;
		int at = R.lane[l].at, n = R.lane[l].len, best = 0;
		for (int k = 1; k < STUB && k < n - STUB; ++k) {
			int c = R.cell[tip == b ? at + n - 1 - k : at + k], d = R.cell[tip == b ? at + n - 1 - best : at + best];
			if (deep[yof(c)][xof(c)] > deep[yof(d)][xof(d)]) best = k;
		}
		if (tip == a) R.lane[l].at = (uint16_t)(at + best);
		R.lane[l].len = (uint16_t)(n - best);
		R.spot[tip] = R.cell[tip == b ? at + n - 1 - best : at + best];
	}
}

/* `on` is the floor as it is drawn */
static bool draw_map(GlideMap *m, int home) {
	memset(m, 0, sizeof *m);
	m->left = m->top = MAP_W + MAP_H;
	m->right = m->foot = -MAP_H;
	for (int y = 0; y < MAP_H; ++y)
		for (int x = 0; x < MAP_W; ++x) {
			if (!on[y][x]) continue;
			m->floor[y][x] = !old && layer.level[y][x] ? 2 : 1;
			if (x - y < m->left) m->left = x - y;
			if (x - y > m->right) m->right = x - y;
			if (x + y < m->top) m->top = x + y;
			if (x + y > m->foot) m->foot = x + y;
		}
	measure();
	wear(home);
	draw_lanes(home);
	while (!R.full && (smooth() || trim() || merge())) {}
	draw_back();
	return !R.full && finish(m);
}

bool glide_map_read(GlideMap *m) {
	int home = -1;
	for (int i = 0; i < layer.nobj; ++i)
		if (layer.obj[i].type == OBJ_WARP_IN) home = (int)layer.obj[i].y * MAP_W + (int)layer.obj[i].x;
	old = false;
	return home >= 0 && flood(home) >= STUB && draw_map(m, home);
}

/* Two panels a letter either way, H the way in */
enum { OLD_MAPS = 3, OLD_ROWS = 13 };
static const char *const yesterday[OLD_MAPS][OLD_ROWS] = {
	{
		"##.....###",
		"##.....###",
		".#......#.",
		".#..##..#.",
		".########.",
		"....##..#.",
		".....#..#.",
		".##..#..##",
		".#####..##",
		".##..#....",
		".....#....",
		"....HH....",
		"....HH....",
	},
	{
		"....##....",
		"....##....",
		".....#....",
		".#########",
		".#...#..##",
		".#...#....",
		"###..#..##",
		"##########",
		"##...#..##",
		".....#....",
		"..####....",
		"..#.......",
		"..HH......",
	},
	{
		"##......##",
		"##......##",
		".#......#.",
		".########.",
		".#...#..#.",
		".#...#..#.",
		"##...#..#.",
		"##..##..##",
		".#..#####.",
		".####.....",
		".#........",
		"HH....##..",
		"HH.#####..",
	},
};

bool glide_map_old(GlideMap *m, unsigned which) {
	int home = -1;
	old = true;
	memset(on, 0, sizeof on);
	for (int y = 0; y < 2 * OLD_ROWS; ++y)
		for (int x = 0; x < 20; ++x) {
			char c = yesterday[which % OLD_MAPS][y / 2][x / 2];
			on[y + 1][x + 1] = c != '.';
			if (c == 'H' && home < 0) home = (y + 2) * MAP_W + x + 2;
		}
	return draw_map(m, home);
}

int glide_next(const GlideMap *m, uint64_t stops, int from, int right, int down) {
	int best = -1, least = 0, x = m->spot[from].x, y = m->spot[from].y;
	for (int i = 0; i < m->spots; ++i) {
		int dx = m->spot[i].x - x, dy = m->spot[i].y - y, u = dx - dy, v = dx + dy;
		int along = u * right + v * down, across = right ? v : u;
		if (across < 0) across = -across;
		if (i == from || !(stops >> i & 1) || along <= 0) continue;
		int cost = across <= along ? along + across : 200 + along + 3 * across;
		if (best < 0 || cost < least) { best = i; least = cost; }
	}
	return best;
}
