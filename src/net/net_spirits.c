/* Where the EvilSpirits hover (net_games.h; docs/game/field-games.md, Five
 * strikes). A field is made backwards. The last strike comes first: its
 * panels are filled. Then the one before it, from a panel MegaMan can still
 * walk on from and where nobody left stands beside him. So there is always
 * a way to clear it that costs him nothing, whatever else he tries. */
#include "net_spirits.h"

#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "net.h"
#include "net_gen.h"
#include "net_shapes.h"
#include "net_traffic.h"

#define SPAN   4    /* the panels each way from a field's middle MegaMan strikes from, */
#define HELD   3    /* ... and those it holds a spirit on */
#define PLACES 8    /* the floors tried for one, */
#define TRIES  24   /* ... the fields made on each, the best of them kept, */
#define HARD   60   /* ... worth so much more where the biggest strike each time doesn't clear it */
#define ASIDE  1    /* the steps from the way to its middle, at the least */
#define NEAR   8    /* ... and at the most */

/* The floor as the field uses it: nobody there, MegaMan's to walk on, a
 * spirit's too; and the levels of those that stand */
enum { SHUT, WALKED, HAUNTED };
static uint8_t floor_of[MAP_H][MAP_W], stands[MAP_H][MAP_W];
static SoulStrike way_out[SOUL_STRIKES];
static int strikes;

int layer_soul_way(const SoulStrike **way) {
	*way = way_out;
	return layer.game.kind == GAME_SPIRITS ? strikes : 0;
}

int layer_soul_reach(int weapon, int x, int y, int dir, int at[SOUL_REACH][2]) {
	static const int8_t reach[4][SOUL_REACH][2] = {   /* (panels ahead, and aside) */
		{ { 1, 0 } }, { { 1, 0 }, { 2, 0 } }, { { 1, 0 }, { 1, -1 }, { 1, 1 } }, { { 3, 0 } },
	};
	static const int count[4] = { 1, 2, 3, 1 };
	int dx = dir_dx[dir & 3], dy = dir_dy[dir & 3];
	for (int i = 0; i < count[weapon & 3]; ++i) {
		const int8_t *r = reach[weapon & 3][i];
		at[i][0] = x + dx * r[0] - dy * r[1];
		at[i][1] = y + dy * r[0] + dx * r[1];
	}
	return count[weapon & 3];
}

int layer_soul_strike(const SoulStrike *s, uint8_t level[GAME_SPOTS]) {
	int at[SOUL_REACH][2], n = layer_soul_reach(s->weapon, s->x, s->y, s->dir, at), bites = 0;
	for (int i = 0; i < layer.game.n; ++i) {
		const GameSpot *p = &layer.game.spot[i];
		for (int k = 0; k < n; ++k)
			if (at[k][0] == p->x && at[k][1] == p->y && level[i]) level[i] = p->dir == s->dir ? 0 : (uint8_t)(level[i] - 1);
		if (abs(p->x - s->x) + abs(p->y - s->y) == 1) bites += level[i];
	}
	return bites;
}

static bool inside(int x, int y) { return x > 0 && y > 0 && x < MAP_W - 1 && y < MAP_H - 1; }

/* The spirits beside (x, y) */
static int beside(int x, int y) {
	int n = 0;
	for (int d = 0; d < 4; ++d) n += stands[y + dir_dy[d]][x + dir_dx[d]] != 0;
	return n;
}

static void read_floor(void) {
	for (int y = 0; y < MAP_H; ++y)
		for (int x = 0; x < MAP_W; ++x) {
			floor_of[y][x] = SHUT;
			if (!inside(x, y) || !ng_floor_cell(x, y) || layer.level[y][x]) continue;
			bool taken = false;
			for (int i = 0; i < layer.nobj; ++i) taken |= (int)layer.obj[i].x == x && (int)layer.obj[i].y == y;
			for (int i = 0; i < layer.nstairs; ++i) taken |= stair_covers(&layer.stair[i], x, y);
			if (taken) continue;
			bool open = ng_way_band[y][x] != 2 && !ng_hushed[y][x] && ng_open_panel(x, y, 0);
			floor_of[y][x] = open ? HAUNTED : WALKED;
		}
}

/* The panels MegaMan gets to from (x, y) past those that stand, within the
 * field round (cx, cy) */
typedef struct { bool at[2 * SPAN + 1][2 * SPAN + 1]; } Reached;

static void walk_field(int cx, int cy, int x, int y, Reached *r) {
	int8_t qx[(2 * SPAN + 1) * (2 * SPAN + 1)], qy[(2 * SPAN + 1) * (2 * SPAN + 1)];
	int head = 0, tail = 0;
	memset(r, 0, sizeof *r);
	r->at[y - cy + SPAN][x - cx + SPAN] = true;
	qx[tail] = (int8_t)x;
	qy[tail++] = (int8_t)y;
	while (head < tail) {
		x = qx[head];
		y = qy[head++];
		for (int d = 0; d < 4; ++d) {
			int nx = x + dir_dx[d], ny = y + dir_dy[d];
			if (abs(nx - cx) > SPAN || abs(ny - cy) > SPAN || !inside(nx, ny) || floor_of[ny][nx] == SHUT || stands[ny][nx]) continue;
			if (r->at[ny - cy + SPAN][nx - cx + SPAN]) continue;
			r->at[ny - cy + SPAN][nx - cx + SPAN] = true;
			qx[tail] = (int8_t)nx;
			qy[tail++] = (int8_t)ny;
		}
	}
}

static int levels_of(const uint8_t level[GAME_SPOTS]) {
	int n = 0;
	for (int i = 0; i < layer.game.n; ++i) n += level[i];
	return n;
}

/* The panels round the field, what is on them (a spirit's place in the
 * list, -1 floor, -2 none), and those MegaMan gets to: no floor is cut off
 * by the field, and where one is gone he gets to from beside it */
typedef struct { int x0, y0, x1, y1; int8_t on[MAP_H][MAP_W]; bool to[MAP_H][MAP_W]; } Ground;

static void survey(Ground *g) {
	*g = (Ground){ .x0 = MAP_W, .y0 = MAP_H };
	for (int i = 0; i < layer.game.n; ++i) {
		const GameSpot *p = &layer.game.spot[i];
		if (p->x - SOUL_REACH < g->x0) g->x0 = p->x - SOUL_REACH < 1 ? 1 : p->x - SOUL_REACH;
		if (p->y - SOUL_REACH < g->y0) g->y0 = p->y - SOUL_REACH < 1 ? 1 : p->y - SOUL_REACH;
		if (p->x + SOUL_REACH > g->x1) g->x1 = p->x + SOUL_REACH > MAP_W - 2 ? MAP_W - 2 : p->x + SOUL_REACH;
		if (p->y + SOUL_REACH > g->y1) g->y1 = p->y + SOUL_REACH > MAP_H - 2 ? MAP_H - 2 : p->y + SOUL_REACH;
	}
	for (int y = g->y0; y <= g->y1; ++y)
		for (int x = g->x0; x <= g->x1; ++x) g->on[y][x] = ng_floor_cell(x, y) ? -1 : -2;
	for (int i = 0; i < layer.game.n; ++i) g->on[layer.game.spot[i].y][layer.game.spot[i].x] = (int8_t)i;
}

static void open_up(Ground *g, const uint8_t level[GAME_SPOTS]) {
	for (int y = g->y0; y <= g->y1; ++y)
		for (int x = g->x0; x <= g->x1; ++x) g->to[y][x] = g->on[y][x] == -1;
	for (bool more = true; more;) {
		more = false;
		for (int i = 0; i < layer.game.n; ++i) {
			int x = layer.game.spot[i].x, y = layer.game.spot[i].y;
			if (level[i] || g->to[y][x]) continue;
			for (int d = 0; d < 4; ++d) g->to[y][x] |= g->to[y + dir_dy[d]][x + dir_dx[d]];
			more |= g->to[y][x];
		}
	}
}

/* The strike from a panel of `g` that takes the most off, of those left in
 * `bag`; false where none takes any */
static bool biggest(const Ground *g, const uint8_t bag[4], const uint8_t level[GAME_SPOTS], SoulStrike *out) {
	int most = 0;
	for (int y = g->y0; y <= g->y1; ++y)
		for (int x = g->x0; x <= g->x1; ++x)
			for (int k = 0; g->to[y][x] && k < 16; ++k) {
				SoulStrike s = { (uint8_t)(k & 3), (uint8_t)x, (uint8_t)y, (uint8_t)(k >> 2) };
				if (!bag[s.weapon]) continue;
				uint8_t then[GAME_SPOTS];
				memcpy(then, level, sizeof then);
				layer_soul_strike(&s, then);
				int off = levels_of(level) - levels_of(then);
				if (off <= most) continue;
				most = off;
				*out = s;
			}
	return most > 0;
}

int layer_soul_rash(int *bites) {
	static Ground g;
	uint8_t level[GAME_SPOTS], bag[4];
	SoulStrike s;
	*bites = 0;
	survey(&g);
	for (int i = 0; i < layer.game.n; ++i) level[i] = layer.game.spot[i].what;
	memcpy(bag, layer.game.strikes, sizeof bag);
	for (open_up(&g, level); biggest(&g, bag, level, &s); open_up(&g, level)) {
		*bites += layer_soul_strike(&s, level);
		--bag[s.weapon];
	}
	return levels_of(level);
}

/* What a strike before the ones made is worth, 0 where it can't be: every
 * panel it takes is free for a spirit, better beside others and best where
 * MegaMan has to stand later */
static int worth_of(int cx, int cy, const SoulStrike *s, int made) {
	int at[SOUL_REACH][2], n = layer_soul_reach(s->weapon, s->x, s->y, s->dir, at), worth = 1 + rng_range(0, 5);
	for (int i = 0; i < n; ++i) {
		int x = at[i][0], y = at[i][1];
		if (abs(x - cx) > HELD || abs(y - cy) > HELD || !inside(x, y) || floor_of[y][x] != HAUNTED || stands[y][x]) return 0;
		worth += 2 * beside(x, y) + (abs(x - cx) + abs(y - cy) <= HELD);
		for (int k = SOUL_STRIKES - made; k < SOUL_STRIKES; ++k) worth += way_out[k].x == x && way_out[k].y == y ? 8 : 0;
	}
	return worth;
}

/* The strike with `weapon` that comes before the `made` ones in way_out's
 * tail; its worth, 0 where the floor has no room for it */
static int strike_before(int cx, int cy, int weapon, int made, SoulStrike *out) {
	Reached r;
	int best = 0;
	const SoulStrike *next = made ? &way_out[SOUL_STRIKES - made] : NULL;
	if (next) walk_field(cx, cy, next->x, next->y, &r);
	for (int y = cy - SPAN; y <= cy + SPAN; ++y)
		for (int x = cx - SPAN; x <= cx + SPAN; ++x) {
			if (!inside(x, y) || floor_of[y][x] == SHUT || stands[y][x] || beside(x, y) || (next && !r.at[y - cy + SPAN][x - cx + SPAN])) continue;
			for (int d = 0; d < 4; ++d) {
				SoulStrike s = { (uint8_t)weapon, (uint8_t)x, (uint8_t)y, (uint8_t)d };
				int worth = worth_of(cx, cy, &s, made);
				if (worth <= best) continue;
				best = worth;
				*out = s;
			}
		}
	return best;
}

/* Whether a Mystery Data lies behind them, a spirit on every panel MegaMan
 * comes to it from: one may lie among them, his to open whatever he strikes */
static bool shuts_in(void) {
	for (int i = 1; i < layer.nobj; ++i) {
		int x = (int)layer.obj[i].x, y = (int)layer.obj[i].y, held = 0, open = 0;
		for (int d = 0; d < 4; ++d) {
			int nx = x + dir_dx[d], ny = y + dir_dy[d];
			if (!inside(nx, ny) || ng_walk[ny][nx] < 0 || ng_walk[ny][nx] >= ng_walk[y][x]) continue;
			++*(stands[ny][nx] ? &held : &open);
		}
		if (held && !open) return true;
	}
	return false;
}

/* A field round (cx, cy) from the weapons in `bag`, last strike first, its
 * spirits into layer.game and its strikes into way_out's tail: its worth, 0
 * where there is no room. A big one is worth more where a rash player is
 * left with some of them. */
static int make_field(int cx, int cy, const uint8_t *bag, int n, bool strong) {
	LayerGame *g = &layer.game;
	int worth = 0, bites;
	memset(stands, 0, sizeof stands);
	g->n = 0;
	for (int made = 0; made < n; ++made) {
		SoulStrike s;
		int at[SOUL_REACH][2], w = strike_before(cx, cy, bag[made], made, &s);
		if (!w) return 0;
		worth += w;
		int hits = layer_soul_reach(s.weapon, s.x, s.y, s.dir, at);
		for (int i = 0; i < hits; ++i) {
			/* (a strong one looks away from the strike it falls to) */
			int level = strong && !rng_range(0, 2) ? rng_range(2, 3) : 1;
			stands[at[i][1]][at[i][0]] = (uint8_t)level;
			g->spot[g->n++] = (GameSpot){ (uint8_t)at[i][0], (uint8_t)at[i][1], level > 1 ? s.dir : (uint8_t)rng_range(0, 3), { 0 }, (uint8_t)level };
		}
		way_out[SOUL_STRIKES - 1 - made] = s;
	}
	int xs[GAME_SPOTS], ys[GAME_SPOTS], w = 0, h = 0;
	for (int i = 0; i < g->n; ++i) {
		xs[i] = g->spot[i].x;
		ys[i] = g->spot[i].y;
		for (int k = 0; k < i; ++k) {
			if (abs(xs[k] - xs[i]) > w) w = abs(xs[k] - xs[i]);
			if (abs(ys[k] - ys[i]) > h) h = abs(ys[k] - ys[i]);
		}
	}
	if (shuts_in() || ng_cuts(g->n, xs, ys)) return 0;
	worth += 6 * (w < h ? w : h);   /* (a knot, and no row) */
	return strong && layer_soul_rash(&bites) ? worth + HARD : worth;
}

/* The room round (cx, cy) for a field: the panels it may hold, less the
 * farther along and off the way it lies; 0 where it is no place for one */
static int room_of(int cx, int cy, int16_t off[MAP_H][MAP_W], int least) {
	if (floor_of[cy][cx] != HAUNTED || off[cy][cx] < ASIDE || off[cy][cx] > NEAR) return 0;
	int n = 0;
	for (int y = cy - 2; y <= cy + 2; ++y)
		for (int x = cx - 2; x <= cx + 2; ++x) n += inside(x, y) && floor_of[y][x] == HAUNTED;
	return n < least ? 0 : 200 + 6 * n - ng_walk[cy][cx] / 2 - 3 * off[cy][cx];
}

/* The best place for a field of `least` panels, the ones before it past */
static bool next_place(int16_t off[MAP_H][MAP_W], int least, uint8_t past[MAP_H][MAP_W], int *cx, int *cy) {
	int best = 0;
	for (int y = 1; y < MAP_H - 1; ++y)
		for (int x = 1; x < MAP_W - 1; ++x) {
			int room = past[y][x] ? 0 : room_of(x, y, off, least);
			if (room <= best) continue;
			best = room;
			*cx = x;
			*cy = y;
		}
	if (!best) return false;
	for (int y = *cy - 1; y <= *cy + 1; ++y)
		for (int x = *cx - 1; x <= *cx + 1; ++x) past[y][x] = 1;
	return true;
}

static void shuffle(uint8_t *bag, int n) {
	for (int i = n - 1; i > 0; --i) {
		int k = rng_range(0, i);
		uint8_t t = bag[i];
		bag[i] = bag[k];
		bag[k] = t;
	}
}

/* The best of TRIES fields from the first n of the bag's weapons, wherever
 * the floor has room for one */
static bool place_field(int16_t off[MAP_H][MAP_W], const uint8_t *weapons, int n, bool strong) {
	static uint8_t past[MAP_H][MAP_W];
	static LayerGame field;
	SoulStrike kept[SOUL_STRIKES];
	int cx = 0, cy = 0;
	memset(past, 0, sizeof past);
	memset(layer.game.strikes, 0, sizeof layer.game.strikes);
	for (int i = 0; i < n; ++i) ++layer.game.strikes[weapons[i]];
	++layer.game.strikes[SOUL_KNIFE];   /* (one to spare) */
	for (int place = 0; place < PLACES && next_place(off, 4 + 2 * n, past, &cx, &cy); ++place) {
		int best = 0;
		for (int t = 0; t < TRIES; ++t) {
			uint8_t bag[SOUL_STRIKES];
			memcpy(bag, weapons, (size_t)n);
			shuffle(bag, n);
			int worth = make_field(cx, cy, bag, n, strong);
			if (worth <= best) continue;
			best = worth;
			field = layer.game;
			memcpy(kept, way_out + SOUL_STRIKES - n, sizeof *kept * (size_t)n);
		}
		if (!best) continue;
		layer.game = field;
		memcpy(way_out, kept, sizeof *kept * (size_t)n);
		strikes = n;
		return true;
	}
	layer.game.n = 0;
	return false;
}

void ng_place_spirits(bool strong) {
	static const uint8_t many[SOUL_STRIKES] = { SOUL_AXE, SOUL_SWORD, SOUL_KNIFE, SOUL_SWORD, SOUL_GUN };
	static int16_t off[MAP_H][MAP_W];
	ng_measure_traffic();
	ng_steps_aside(off);
	read_floor();
	for (int n = strong ? SOUL_STRIKES : 3; n > 0 && !place_field(off, many, n, strong); --n) continue;
}
