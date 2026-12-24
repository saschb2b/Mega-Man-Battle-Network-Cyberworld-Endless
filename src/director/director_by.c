/* The "by" dev step (docs/devtools/scenarios.md, What stands on a layer):
 * MegaMan put beside something on the layer, facing it, as a player walks
 * up to it, so a test's A is the player's A at the thing itself and no
 * test holds a coordinate; and the way he faces, for the pad's AHEAD. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "area_game.h"
#include "blackout.h"
#include "bn6_fields.h"
#include "director.h"
#include "director_dev.h"
#include "director_state.h"
#include "patrol.h"
#include "emu.h"
#include "net_shapes.h"
#include "net_spirits.h"
#include "netmap.h"
#include "scripts.h"
#include "spirits.h"
#include "train.h"

/* The "by NAME" step's panel: the layer's first object of a --talk's kind
 * (a trader of either kind as --talk tells them), its exit or return pad,
 * a Mystery Data by its colour (green, blue, purple, red) or by the key item
 * it holds (scrtdata, regup; rich: one that holds an HPMemory below
 * BN6's cap, director_hp_cap.c; program: a NaviCust program), a number after a kind or a colour for a
 * later one ("npc2", "blue3"), or a set piece's (block: a lock;
 * teller: the Navi who knows its P-Code; hinter: the one who hints at an
 * invisible path; teleport: a pair's first pad; gap, lane, path: the
 * floor a Rush gap, an arrow lane or an invisible path leaves from;
 * arena: the guardian's way in, two panels short of it), or a piece of
 * its area's game (by_game); false for none */
static int by_along;   /* the way a piece leaves the panel (DIR_*), -1 none */
static int by_from;    /* the side of it MegaMan is put on where he can be (DIR_*) */

/* ... an object of the layer's: the `nth` of `name`'s kind or colour */
static bool by_object(const char *name, int nth, int *x, int *y) {
	int type = !strcmp(name, "exit") ? OBJ_EXIT : !strcmp(name, "return") ? OBJ_RETURN : director_dev_kind(name);
	for (int i = 0; i < layer.nobj; ++i) {
		const NetObj *o = &layer.obj[i];
		const char *colour = o->param == 1 || o->param == 2 ? "blue" : o->param ? "purple" : "green";
		if (o->type == OBJ_MYSTERY)
			for (int k = 0; k < D.objs.nmd; ++k)
				if (D.objs.md_obj[k] == i && D.objs.md_colour[k] == MYSTERY_RED) colour = "red";
		if ((o->type == OBJ_MYSTERY ? strcmp(name, colour) != 0 : o->type != type) || --nth > 0) continue;
		*x = (int)o->x; *y = (int)o->y;
		return true;
	}
	return false;
}

static bool by_data(int k, int *x, int *y) {
	const NetObj *o = &layer.obj[D.objs.md_obj[k]];
	*x = (int)o->x; *y = (int)o->y;
	return true;
}

/* ... the Mystery Data that holds a ScrtData, the layer's RegUp, or the
 * run's rare find of colours (ColrData): a key item's, kind 4; or the
 * Undernet's NaviCust program */
static bool by_find(const char *name, int *x, int *y) {
	for (int k = 0; k < D.objs.nmd; ++k) {
		unsigned item = D.objs.md_find[k] >> 16 == 4 ? D.objs.md_find[k] & 0xFFFFu : 0;
		bool regup = item >= SCRIPTS_REG_UP1 && item <= SCRIPTS_REG_UP1 + 2;
		if (D.objs.md_find[k] >> 16 == MD_KIND_PROGRAM && !strcmp(name, "program")) return by_data(k, x, y);
		const char *what = D.objs.md_rich[k][0] ? "rich" : item == SCRIPTS_SECRET_DATA ? "scrtdata" : item == SCRIPTS_COLOR_DATA ? "colrdata" : regup ? "regup" : "";
		if (*what && !strcmp(name, what)) return by_data(k, x, y);
	}
	return false;
}

/* ... a set piece's: a lock, its teller or a path's hinter, a teleport's
 * pad, the floor a gap, a lane or a path leaves from (MegaMan facing along it) */
static bool by_piece(const char *name, int *x, int *y) {
	if (!strcmp(name, "patrol")) return patrol_panel(x, y);
	int who = !strcmp(name, "teller") ? layer.teller : !strcmp(name, "hinter") ? layer.hinter : 0;
	if (who) { *x = (int)layer.obj[who - 1].x; *y = (int)layer.obj[who - 1].y; return true; }
	if (!strcmp(name, "block") && layer.nblocks) { *x = layer.block[0].x; *y = layer.block[0].y; return true; }
	if (!strcmp(name, "teleport") && layer.nteleports) { *x = layer.teleport_x[0]; *y = layer.teleport_y[0]; return true; }
	const NetGap *g = !strcmp(name, "gap") && layer.ngaps ? &layer.gap[0] : !strcmp(name, "path") && layer.npaths ? &layer.path[0] : NULL;
	if (g) { *x = g->x; *y = g->y; by_along = g->dir; return true; }
	if (!strcmp(name, "lane") && layer.nlanes) { *x = layer.lane[0].x; *y = layer.lane[0].y; by_along = layer.lane[0].dir; return true; }
	/* (arena: on its way in, two panels short of its mouth, facing in;
	 * its mouth the first panel on the bridge's line, as arena_walk's) */
	if (!strcmp(name, "arena") && layer.arena >= 0) {
		const Room *a = &layer.rooms[layer.arena];
		int d = layer.arena_dir;
		*x = a->ax - dir_dx[d] * (a->w / 2 + 2);
		*y = a->ay - dir_dy[d] * (a->h / 2 + 2);
		by_along = d;
		return true;
	}
	return false;
}

/* ... a haunted net's (net_spirits.h): one of its spirits, or the panel the
 * nth of the strikes its field was made from is struck from, facing it */
static bool by_spirits(const char *name, int nth, int *x, int *y) {
	const SoulStrike *way;
	if (!strcmp(name, "strike") && nth <= layer_soul_way(&way)) {
		*x = way[nth - 1].x;
		*y = way[nth - 1].y;
		by_along = way[nth - 1].dir;
		return true;
	}
	return !strcmp(name, "spirit") && nth <= layer.game.n && spirits_stands(nth - 1, x, y);
}

/* ... one of its area's game's (net_games.h): a lookout, from behind him,
 * or the second panel of the line he keeps (watched); a vegetable, from
 * the side it is cut from; a steel cube, from where its fire comes, or the
 * panel behind it (lee); a Navi on his round where he is by now, from
 * behind him (walker), or a panel of it (watched too), a battery, a switch */
static bool by_game(const char *name, int nth, int *x, int *y) {
	static const struct { const char *name; int game, from, what; } pieces[] = {
		{ "lookout", GAME_LOOKOUTS, 2, 0 }, { "watched", GAME_LOOKOUTS, 2, 0 }, { "vegetable", GAME_KITCHEN, 0, 0 },
		{ "cube", GAME_FIRESTORM, 2, 0 }, { "lee", GAME_FIRESTORM, 2, 0 },
		{ "walker", GAME_BLACKOUT, 2, SKY_ROUND }, { "watched", GAME_BLACKOUT, 2, SKY_ROUND },
		{ "battery", GAME_BLACKOUT, 0, SKY_BATTERY }, { "switch", GAME_BLACKOUT, 0, SKY_SWITCH },
	};
	if (layer.game.kind == GAME_SPIRITS) return by_spirits(name, nth, x, y);
	size_t k = 0;
	while (k < sizeof pieces / sizeof *pieces && (strcmp(name, pieces[k].name) != 0 || layer.game.kind != pieces[k].game)) ++k;
	if (k == sizeof pieces / sizeof *pieces) return false;
	int i = 0;
	while (i < layer.game.n && (layer.game.spot[i].what != pieces[k].what || --nth > 0)) ++i;
	if (i == layer.game.n) return false;
	const GameSpot *p = &layer.game.spot[i];
	int dir = p->dir;
	if (!strcmp(name, "walker")) {
		if (!blackout_patrol(i, x, y, &dir)) return false;
		by_from = (dir + 2) % 4;
		return true;
	}
	bool lee = !strcmp(name, "lee"), line = lee || !strcmp(name, "watched");
	int far = !line ? 0 : pieces[k].game == GAME_LOOKOUTS && p->reach[dir] > 1 ? 2 : 1;
	*x = p->x + dir_dx[dir] * far;
	*y = p->y + dir_dy[dir] * far;
	by_along = line ? dir : -1;
	by_from = (dir + pieces[k].from) % 4;
	return true;
}

static bool by_panel(const char *word, int *x, int *y) {
	/* ("npc2": the layer's second) */
	char name[16];
	snprintf(name, sizeof name, "%s", word);
	size_t len = strcspn(name, "0123456789");
	int nth = name[len] ? atoi(name + len) : 1;
	name[len] = 0;
	by_along = -1;
	by_from = 0;
	return by_object(name, nth, x, y) || by_find(name, x, y) || by_piece(name, x, y) || by_game(name, nth, x, y);
}

/* whether one of the layer's spirits hovers over panel (x, y) */
static bool by_haunted(int x, int y) {
	for (int i = 0, sx, sy; i < layer.game.n; ++i)
		if (spirits_stands(i, &sx, &sy) && sx == x && sy == y) return true;
	return false;
}

/* whether panel (x, y) is floor no object stands on */
static bool by_free(int x, int y) {
	if (x < 0 || y < 0 || x >= MAP_W || y >= MAP_H || layer.cell[y][x] != C_PATH || by_haunted(x, y)) return false;
	for (int i = 0; i < layer.nobj; ++i)
		if ((int)layer.obj[i].x == x && (int)layer.obj[i].y == y) return false;
	return true;
}

/* The floor MegaMan walks to from where he stands, past no lock: a lock's
 * near side, not its pocket's */
static uint8_t by_reach[MAP_H][MAP_W];

static void by_walk(void) {
	static int16_t queue[MAP_W * MAP_H];
	int n = 0, cx, cy;
	memset(by_reach, 0, sizeof by_reach);
	if (!netmap_panel(bn6_player_x(), bn6_player_y(), &cx, &cy)) return;
	for (int k = 0; k < layer.nblocks; ++k) by_reach[layer.block[k].y][layer.block[k].x] = 2;
	by_reach[cy][cx] = 1;
	queue[n++] = (int16_t)(cy * MAP_W + cx);
	for (int i = 0; i < n; ++i)
		for (int k = 0; k < 4; ++k) {
			int x = queue[i] % MAP_W + dir_dx[k], y = queue[i] / MAP_W + dir_dy[k];
			if (x < 0 || y < 0 || x >= MAP_W || y >= MAP_H || layer.cell[y][x] != C_PATH || by_reach[y][x] || by_haunted(x, y)) continue;
			by_reach[y][x] = 1;
			queue[n++] = (int16_t)(y * MAP_W + x);
		}
}

/* whether MegaMan talks to panel (x, y) from the panel d steps off it on
 * side k: free floor of its height, the panels between free floor too (or,
 * d of 2, a keeper's counter); `walked`: floor he walks to alone */
static bool by_side(int x, int y, int k, int d, bool walked) {
	int px = x + dir_dx[k] * d, py = y + dir_dy[k] * d, mx = x + dir_dx[k], my = y + dir_dy[k];
	if (!by_free(px, py) || layer.level[py][px] != layer.level[y][x] || (walked && by_reach[py][px] != 1)) return false;
	for (int j = 1; j < d; ++j)
		if (!by_free(x + dir_dx[k] * j, y + dir_dy[k] * j) && (d != 2 || layer.cell[my][mx] != C_PROPPED)) return false;
	return true;
}

int director_dev_facing(void) { return emu_read8(BN6_PLAYER_FACING) & 7; }

unsigned director_dev_asked(void) {
	int ask = area_game_asks();
	return ask >= 0 ? 1u << ask : train_asks();
}

bool director_dev_by(const char *name) {
	int x, y, wx, wy;
	if (!director_on_map()) return false;
	/* (a pad is stepped on: MegaMan on it; the rest are talked to from the
	 * nearest floor beside them he walks to, else any: a prize's island) */
	static const char *const pads[] = { "exit", "return", "teleport", "gap", "lane", "path", "arena" };
	bool pad = !strncmp(name, "watched", 7) || !strncmp(name, "lee", 3) || !strncmp(name, "strike", 6);
	for (unsigned i = 0; i < sizeof pads / sizeof *pads; ++i) pad |= !strcmp(name, pads[i]);
	/* ("exitside": two panels off the pad, clear of its zone, not on it) */
	char of[16];
	snprintf(of, sizeof of, "%s", name);
	size_t len = strlen(of);
	bool side = len > 4 && !strcmp(of + len - 4, "side");
	if (side) { of[len - 4] = 0; name = of; }
	if (!by_panel(name, &x, &y)) { printf("by: no %s on this layer\n", name); return false; }
	by_walk();
	for (int pass = pad ? 4 : 0; pass < 5; ++pass)
		for (int j = 0; j < 4; ++j) {
			int k = (by_from + j) % 4, d = pass == 4 ? 0 : 1 + pass % 2 + side;
			if (d && !by_side(x, y, k, d, pass < 2)) continue;
			/* (facing it: the grid's +x lies down-right on the screen, +y down-left) */
			static const int face[4] = { 7, 1, 3, 5 };
			netmap_world(x + dir_dx[k] * d, y + dir_dy[k] * d, &wx, &wy);
			if (d && !strcmp(name, "patrol")) patrol_beside(&wx, &wy);
			director_dev_place(wx, wy, d ? face[k] : by_along >= 0 ? face[(by_along + 2) % 4] : -1);
			/* (on a raised room's floor, at its height) */
			emu_write32(BN6_PLAYER_Z, (uint32_t)(layer.level[y][x] ? netmap_rise() : 0) << 16);
			return true;
		}
	printf("by: no free floor by the layer's %s\n", name);
	return false;
}
