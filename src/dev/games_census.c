/* The areas' games as runs meet them (docs/game/field-games.md): over runs
 * of many seeds, each layer that plays its area's game built as the game
 * builds it, how many of the game's pieces it placed, how far apart they
 * stand and how much of the way to the exit they hold. The first layers
 * are drawn in letters, to see where the pieces went. */
#include "games_census.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "director_steps.h"
#include "net.h"
#include "net_blackout.h"
#include "net_gen.h"
#include "net_games.h"
#include "net_station.h"
#include "net_spirits.h"
#include "netmap.h"
#include "rom.h"
#include "run.h"

#define DRAWN 12   /* layers drawn for each game */

/* A game's layers: how many, by the pieces placed, the panels of the way
 * and those under a piece's eyes, the least panels between two pieces;
 * and the layers of its areas that have none of it */
typedef struct { int layers, by_pieces[GAME_SPOTS + 1], way, held, apart[32], pieces, off, cut, without; } Tally;
static Tally tallies[GAME_KINDS][2];   /* (on the way, on a risked layer) */
static int drawn[GAME_KINDS];
static int power[3][3];   /* Sky's dark layers by the batteries and the switches they have */

/* a panel of a piece's over the map's letters: whether the way is on it */
static int mark(char m[MAP_H][MAP_W], int x, int y) {
	bool way = ng_way_band[y][x] == 2;
	m[y][x] = way ? 'X' : 'x';
	return way;
}

/* the panels a piece sees, or walks over, marked so */
static int held(char m[MAP_H][MAP_W], const GameSpot *p, int kind) {
	static const int step[4][2] = { { 1, 0 }, { 0, 1 }, { -1, 0 }, { 0, -1 } };
	int n = 0;
	if (kind == GAME_BLACKOUT) {
		uint8_t at[ROUND_PANELS][2];
		for (int k = p->what == SKY_ROUND ? layer_round_panels(p, at) : 0; k-- > 0;) n += mark(m, at[k][0], at[k][1]);
		return n;
	}
	for (int k = 1; k <= p->reach[p->dir & 3] && p->reach[p->dir & 3] != GAME_BLIND; ++k) {
		n += mark(m, p->x + step[p->dir & 3][0] * k, p->y + step[p->dir & 3][1] * k);
	}
	return n;
}

static void draw(FILE *out, char m[MAP_H][MAP_W]) {
	int x0 = MAP_W, y0 = MAP_H, x1 = 0, y1 = 0;
	for (int y = 0; y < MAP_H; ++y)
		for (int x = 0; x < MAP_W; ++x) {
			if (m[y][x] == ' ') continue;
			if (x < x0) x0 = x;
			if (x > x1) x1 = x;
			if (y < y0) y0 = y;
			if (y > y1) y1 = y;
		}
	for (int y = y0; y <= y1; ++y) fprintf(out, "  %.*s\n", x1 - x0 + 1, &m[y][x0]);
}

/* a piece's letter: a spirit's by its level and the way it looks (red ones
 * rrrr, strong ones ESWN), Sky's by what it is, any other's its number */
static char letter(const LayerGame *g, int i) {
	const GameSpot *p = &g->spot[i];
	if (g->kind == GAME_SPIRITS) return p->what < 2 ? 'r' : "ESWN"[p->dir & 3];
	return g->kind != GAME_BLACKOUT || p->what == SKY_ROUND ? (char)('1' + i) : p->what == SKY_BATTERY ? 'B' : 'L';
}

/* The spirits' fields as two players leave them: one who always takes the
 * strike that takes the most off, and one who goes the way they were made,
 * on the floor the map's build left of it */
static struct { int fields, cleared, bites, way, walked; } played[2];

/* Whether MegaMan gets from the arrival to (x, y) past the spirits of `level` */
static bool gets_to(int x, int y, const uint8_t level[GAME_SPOTS]) {
	static uint8_t shut[MAP_H][MAP_W];
	static int queue[MAP_W * MAP_H];
	for (int v = 0; v < MAP_H; ++v)
		for (int u = 0; u < MAP_W; ++u) shut[v][u] = !ng_floor_cell(u, v);
	for (int i = 0; i < layer.game.n; ++i) if (level[i]) shut[layer.game.spot[i].y][layer.game.spot[i].x] = 1;
	int n = 0;
	queue[n++] = (int)layer.obj[0].y * MAP_W + (int)layer.obj[0].x;
	for (int i = 0; i < n; ++i)
		for (int d = 0; d < 4; ++d) {
			int u = queue[i] % MAP_W + dir_dx[d], v = queue[i] / MAP_W + dir_dy[d];
			if (u < 0 || v < 0 || u >= MAP_W || v >= MAP_H || shut[v][u]) continue;
			if (u == x && v == y) return true;
			shut[v][u] = 1;
			queue[n++] = v * MAP_W + u;
		}
	return false;
}

static void play_field(int full) {
	uint8_t level[GAME_SPOTS];
	const SoulStrike *way;
	int n = layer_soul_way(&way), bites = 0, left = 0;
	for (int i = 0; i < layer.game.n; ++i) level[i] = layer.game.spot[i].what;
	bool walked = true;
	for (int i = 0; i < n; ++i) {
		walked = walked && gets_to(way[i].x, way[i].y, level);
		bites += layer_soul_strike(&way[i], level);
	}
	played[full].walked += walked;
	for (int i = 0; i < layer.game.n; ++i) left += level[i];
	played[full].way += !bites && !left;
	played[full].cleared += !layer_soul_rash(&bites);
	played[full].bites += bites;
	++played[full].fields;
}

/* The strikes a field was made from, in words, and the panels they come
 * from in their numbers on the map */
static void draw_strikes(FILE *out, char m[MAP_H][MAP_W]) {
	static const char *const weapon[] = { "knife", "sword", "axe", "gun" };
	const SoulStrike *way;
	int n = layer_soul_way(&way);
	for (int i = 0; i < n; ++i) {
		char *at = &m[way[i].y][way[i].x];
		if (*at == '.' || *at == '+') *at = (char)('1' + i);
		fprintf(out, "%s%s %c", i ? ", " : "\n", weapon[way[i].weapon], "ESWN"[way[i].dir]);
	}
}

static void count(FILE *out, uint32_t seed, int depth, int side) {
	static char m[MAP_H][MAP_W];
	const LayerGame *g = &layer.game;
	if (!g->kind) return;
	Tally *t = &tallies[g->kind][side != LAYER_NORMAL];
	++t->layers;
	++t->by_pieces[g->n];
	int has[4] = { 0 };
	for (int i = 0; i < g->n; ++i) ++has[g->spot[i].what & 3];
	if (g->kind == GAME_BLACKOUT && g->level) ++power[has[SKY_BATTERY]][has[SKY_SWITCH]];
	if (g->kind == GAME_SPIRITS) play_field(g->level > 0);
	for (int y = 0; y < MAP_H; ++y)
		for (int x = 0; x < MAP_W; ++x) {
			bool way = ng_floor_cell(x, y) && ng_way_band[y][x] == 2;
			m[y][x] = way ? '+' : ng_floor_cell(x, y) ? '.' : layer.cell[y][x] ? '#' : ' ';
			t->way += way;
		}
	int least = 31;
	for (int i = 0; i < g->n; ++i) {
		t->held += held(m, &g->spot[i], g->kind);
		for (int k = 0; k < i; ++k) {
			int d = abs(g->spot[i].x - g->spot[k].x) + abs(g->spot[i].y - g->spot[k].y);
			if (d < least) least = d;
		}
	}
	++t->apart[least];
	if (drawn[g->kind]++ >= DRAWN) return;
	for (int i = 0; i < layer.nobj; ++i) {
		int k = layer.obj[i].type;
		m[(int)layer.obj[i].y][(int)layer.obj[i].x] = k == OBJ_MYSTERY ? 'm' : k == OBJ_EXIT ? 'E' : i == 0 ? 'S' : 'o';
	}
	for (int i = 0; i < g->n; ++i) m[g->spot[i].y][g->spot[i].x] = letter(g, i);
	draw_strikes(out, m);
	fprintf(out, "\n%s, seed %08x depth %d%s: %d pieces\n", layer_game_name(g->kind), (unsigned)seed, depth, side ? " risked" : "", g->n);
	draw(out, m);
}

/* (what the area's tiles left of a layer's pieces: those off the floor,
 * and the looks cut shorter, as the map's build settled them) */
static void left(const LayerGame *made, int side) {
	Tally *t = &tallies[made->kind][side != LAYER_NORMAL];
	for (int i = 0; i < made->n; ++i) {
		const GameSpot *was = &made->spot[i], *is = &layer.game.spot[i];
		++t->pieces;
		/* (a cube is no floor itself: the panel behind it is) */
		bool cube = made->kind == GAME_FIRESTORM;
		uint8_t at[ROUND_PANELS][2];
		bool off = cube ? layer.cell[is->y][is->x] != C_SOLID || !ng_floor_cell(is->x + dir_dx[is->dir & 3], is->y + dir_dy[is->dir & 3]) : !ng_floor_cell(is->x, is->y);
		for (int k = made->kind == GAME_BLACKOUT && is->what == SKY_ROUND ? layer_round_panels(is, at) : 0; k-- > 0;) off |= !ng_floor_cell(at[k][0], at[k][1]);
		t->off += off;
		t->cut += memcmp(was->reach, is->reach, sizeof was->reach) != 0;
	}
}

/* ChargeMan's stops (net_station.c), by the area: how many exits have his
 * train, how many of them no place for him, and what the map's build left
 * of the others: he off the floor, or floor under his board */
static struct { int exits, alone, without, off; } stops[NET_AREAS + XAREAS_MAX];

static void count_stop(FILE *out, uint32_t seed, int depth, int side, int tiles) {
	if (!ng_station_npcs(depth, side)) return;
	const NetObj *he = NULL;
	for (int i = 0; i < layer.nobj; ++i) if (layer.obj[i].type == OBJ_TRAIN) he = &layer.obj[i];
	++stops[tiles].exits;
	stops[tiles].without += !he;
	stops[tiles].alone += he && !he->solid;
	const Room *m = &layer.rooms[layer.exit_room];
	if (!he) fprintf(out, "no stop: seed %08x depth %d area %d, exit room %dx%d, %d NPCs\n", (unsigned)seed, depth, tiles, m->w, m->h, layer_npcs());
	else stops[tiles].off += !ng_floor_cell((int)he->x, (int)he->y) || !ng_void_cell((int)he->x - ((he->param & 1) == FACES_X), (int)he->y - ((he->param & 1) == FACES_Y));
}

static void one_layer(FILE *out, uint32_t seed, int depth, int side, int net) {
	run_new(seed);
	run.mode = (uint8_t)net;
	int biome = side == LAYER_UNDERNET ? BIOME_UNDERNET : director_debug_biome >= 0 ? director_debug_biome : biome_for_depth(depth), game = layer_game(depth, biome, side);
	if (!game && !ng_station_npcs(depth, side)) return;
	run.depth = depth;
	run.biome = biome;
	run.side_kind = side;
	LayerKit kit;
	int tiles = run_dress(biome);
	uint32_t layer_seed = run_layer_seed(depth, side);
	netmap_kit(tiles, &kit);
	layer_generate(layer_seed, depth, biome, side, &kit);
	LayerGame made = layer.game;
	if (game) tallies[game][side != LAYER_NORMAL].without += !made.kind;
	if (!netmap_build_layer(tiles, layer_seed)) { fprintf(out, "seed %08x depth %d: no map\n", (unsigned)seed, depth); return; }
	count_stop(out, seed, depth, side, tiles);
	if (!game) return;
	left(&made, side);
	count(out, seed, depth, side);
}

/* What the areas' own games counted: Sky's dark layers, the spirits' fields */
static void report_own(FILE *out) {
	for (int b = 0; b < 3; ++b)
		for (int s = 0; s < 3; ++s)
			if (power[b][s]) fprintf(out, "in the dark, %d batteries and %d switches: %d layers\n", b, s, power[b][s]);
	for (int i = 0; i < 2; ++i)
		if (played[i].fields) fprintf(out, "%s fields: %d, the way they were made clears %d and has its floor on %d, the biggest strike each time %d, bitten for %.1f levels\n", i ? "full" : "gentle",
				played[i].fields, played[i].way, played[i].walked, played[i].cleared, (double)played[i].bites / played[i].fields);
}

int games_census_run(const char *dir, int runs) {
	char path[600];
	snprintf(path, sizeof path, "%s/games.txt", dir);
	FILE *out = fopen(path, "w");
	if (!out) { fprintf(stderr, "games: cannot write %s\n", path); return 1; }
	if (runs < 1) runs = 1;
	/* (--net-biome N: act 2's layers of that area and no others) */
	bool alone = director_debug_biome >= 0;
	int first = alone ? 4 : 1, last = alone ? 5 : CYCLE_LAYERS;
	for (int s = 1; s <= runs; ++s) {
		uint32_t seed = (uint32_t)s * 2654435761u;
		for (int depth = first; depth <= last; ++depth) {
			one_layer(out, seed, depth, LAYER_NORMAL, RUN_ENDLESS);
			if (layer_in_act(depth) == 1 && !alone) one_layer(out, seed, depth, LAYER_UNDERNET, RUN_ENDLESS);
		}
		/* (what comes up above a Nest, in the short net and in the endless one) */
		for (int k = 0; k < 2; ++k) {
			one_layer(out, seed, SHORT_LAYERS - 3 + k, LAYER_NORMAL, RUN_SHORT);
			if (alone) one_layer(out, seed, CYCLE_LAYERS - 3 + k, LAYER_NORMAL, RUN_ENDLESS);
		}
	}
	fprintf(out, "\nthe areas' games over %d runs, depths %d-%d\n", runs, first, last);
	int off = 0;
	for (int k = 1; k < GAME_KINDS; ++k)
		for (int side = 0; side < 2; ++side) {
			const Tally *t = &tallies[k][side];
			if (!t->layers) continue;
			fprintf(out, "%s%s: %d layers, %d without; of the way held %.1f%%; pieces", layer_game_name(k), side ? ", risked" : "", t->layers, t->without, t->way ? 100.0 * t->held / t->way : 0);
			for (int n = 0; n <= GAME_SPOTS; ++n) if (t->by_pieces[n]) fprintf(out, " %d:%d", n, t->by_pieces[n]);
			fprintf(out, "; least apart");
			for (int d = 0; d < 32; ++d) if (t->apart[d]) fprintf(out, " %d:%d", d, t->apart[d]);
			fprintf(out, "; %d pieces, %d off the floor, %d looks cut\n", t->pieces, t->off, t->cut);
			off += t->off;
		}
	report_own(out);
	for (int a = 0; a < NET_AREAS + XAREAS_MAX; ++a)
		if (stops[a].exits) fprintf(out, "the train's stops, area %d: %d exits, %d his board alone, %d without a place, %d changed by the map's build\n", a, stops[a].exits, stops[a].alone, stops[a].without, stops[a].off);
	fclose(out);
	printf("the areas' games in %s%s\n", path, off ? ", a piece stands off the floor" : "");
	return off > 0;
}
