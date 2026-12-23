/* Lan's HP's pink pad on the ROUTE panel (director_home.h;
 * docs/game/ways-on.md): every way on is chosen there, and every way back
 * on a page of its own beside them, where each stood at a portal of its
 * own before issue #922, the pink pad's taken unasked and the others a
 * walk off the corridor. A way a row: its area as the PET names it, its
 * guardian as MegaMan knows him (docs/game/meta/what-megaman-knows.md),
 * the game it plays (docs/game/field-games.md) or what its first layer
 * holds, and his read through the link, the words he said at its portal
 * (home_words.c). The fork asks which area and guardian and nothing else:
 * the act's dark layer is chosen inside the act (director_fork.c). A way
 * back's row says its trip and its price on the Net's clock
 * (docs/world/home/going-back.md), and its A is the trip: the panel is the
 * question the link asked. No link square is lit. */
#include "director_home.h"

#include <stdio.h>
#include <string.h>

#include "data.h"
#include "debug.h"
#include "director_layer.h"
#include "director_state.h"
#include "fork_panel.h"
#include "fork_panel_text.h"
#include "guardians.h"
#include "legend.h"
#include "home_words.h"
#include "lanhp.h"
#include "net.h"
#include "net_games.h"
#include "pacing.h"
#include "save.h"
#include "super_boss.h"

/* the ways back's portals, after the ways on's (director_home.c's HOME_WAYS) */
#define BACK_FIRST 3

bool home_forks(void) {
	int n = 1;
	bool sealed = false;
	home_ways(&n, &sealed);
	return n > 1 || home_lit_back();
}

static void area_name(ForkWay *f, int biome) {
	snprintf(f->name, sizeof f->name, "%s", guardian_area_in_text(biome, LAYER_NORMAL));
	if (f->name[0] >= 'a' && f->name[0] <= 'z') f->name[0] = (char)(f->name[0] - 'a' + 'A');
	f->short_name = guardian_area_short(biome);
}

static unsigned way_holds(const RunWay *w) { return fork_holds_in(run.depth, LAYER_NORMAL, w->biome); }

/* (`shared`: what every way on holds, which says nothing of the choice) */
static void way_on(ForkWay *f, const RunWay *w, bool dark_way, unsigned shared) {
	memset(f, 0, sizeof *f);
	f->kind = w->legend ? WAY_LEGEND : w->route ? WAY_SPECIAL : WAY_LINE;
	area_name(f, w->biome);
	f->known = w->meets && guardian_known(w->meets);
	const char *who = f->known ? guardian(w->meets)->name : NULL;
	f->boss_chip = (uint16_t)(f->known && !guardian_moved(w->meets) && navi_chip(w->meets, 0) > 0 ? navi_chip(w->meets, 0) : 0);
	/* (his signal in the slot where MegaMan cannot name him, as his read tells them apart: home_words.c) */
	f->signal = w->meets == SUPER_CYBEAST ? SIGNAL_BEAST : dark_way || w->legend ? SIGNAL_DARK : SIGNAL_NAVI;
	/* (beside the name, behind the slot's diamond: his name, or NEW) */
	fork_text_guardian(f->side, sizeof f->side, who);
	f->side_ink = f->known ? INK_PLAIN : INK_NEW;
	f->side_guardian = true;
	unsigned holds = way_holds(w);
	/* (the game its second layer plays in full, whatever the first has room for) */
	fork_text_first(f->fact, sizeof f->fact, layer_game(run.depth + 1, w->biome, LAYER_NORMAL), holds & ~shared);
	snprintf(f->read, sizeof f->read, "%s", home_port_words(w->biome, w->meets, dark_way, false, w->route, holds));
	/* (the older Net's legend's way: the same area, its guardian's place his; under its name what waits, the warning in
	 * MegaMan's read, docs/game/bosses/legends.md) */
	if (w->legend) {
		snprintf(f->fact, sizeof f->fact, "%s", legend_fact());
		f->fact_ink = INK_COST;
		snprintf(f->read, sizeof f->read, "%s", legend_read(w->meets, f->known));
	}
	/* (the Nest is its act's one layer) */
	f->steps = (uint8_t)(w->biome == BIOME_NEST ? 1 : 3);
}

/* a way back: the area won it goes to, and its price */
static void way_back(ForkWay *f, int portal) {
	int biome = home_older(portal);
	memset(f, 0, sizeof *f);
	f->kind = WAY_BACK;
	f->page = FORK_PAGE_BACK;
	area_name(f, biome);
	/* (as a risked layer's row: what it holds under the name, its price in gold beside it) */
	snprintf(f->fact, sizeof f->fact, "%s", fork_text_back(home_back_holds(portal)));
	fork_text_back_price(f->side, sizeof f->side, home_next_clock());
	f->side_ink = INK_COST;
	f->side_guardian = f->known = true;
	snprintf(f->read, sizeof f->read, "%s", home_back_portal_words(biome, profile.back_taught, run.clock));
}

/* the panel's rows as they were offered: a way on's place in home_ways, or a way back's portal */
static int row_way[FORK_WAYS], rows;

/* a row no A takes, after the ways on: what it is, what would open it, MegaMan's read */
static void shut_row(ForkOffer *o, int kind, const char *name, const char *side, const char *read) {
	ForkWay *f = &o->w[o->n];
	row_way[o->n++] = -1;
	memset(f, 0, sizeof *f);
	f->kind = (uint8_t)kind;
	snprintf(f->name, sizeof f->name, "%s", name);
	snprintf(f->side, sizeof f->side, "%s", side);
	snprintf(f->read, sizeof f->read, "%s", read);
}

static void fork_open(void) {
	int n = 1;
	bool sealed = false;
	const RunWay *w = home_ways(&n, &sealed);
	ForkOffer o;
	memset(&o, 0, sizeof o);
	rows = 0;
	unsigned shared = n > 1 ? way_holds(&w[0]) : 0u;
	for (int k = 1; k < n; ++k) shared &= way_holds(&w[k]);
	for (int k = 0; k < n && o.n < FORK_MOST; ++k) {
		row_way[o.n] = k;
		way_on(&o.w[o.n++], &w[k], k == 2 && w[k].biome == BIOME_UNDERNET, shared);
	}
	/* (a row no A takes, one at most: the dark way while the Secret Area
	 * stands uncleared, else the route a dark layer's board kept) */
	if (sealed && o.n < FORK_MOST) shut_row(&o, WAY_SEALED, fork_text_sealed(), fork_text_sealed_side(), home_port_words(0, 0, true, true, false, 0));
	else if ((run.dark_taken & RUN_ROUTE_MISSED) && o.n < FORK_MOST) shut_row(&o, WAY_MISSED, fork_text_unknown(), fork_text_missed_side(), home_missed_words());
	for (int k = BACK_FIRST; k < LANHP_PORTALS && o.n < FORK_WAYS; ++k) {
		if (home_older(k) < 0) continue;
		row_way[o.n] = k;
		way_back(&o.w[o.n++], k);
	}
	rows = o.n;
	/* (rows that differ: a game every way on plays goes as well) */
	bool same = n > 1;
	for (int k = 1; k < n && k < o.n; ++k) same &= !strcmp(o.w[k].fact, o.w[0].fact);
	for (int k = 0; same && k < n && k < o.n; ++k) o.w[k].fact[0] = 0;
	fork_text_back_note(o.note[FORK_PAGE_BACK], sizeof o.note[0], home_next_clock());
	fork_panel_open(&o);
	if (emu_debug_on()) fprintf(stderr, "home: the pink pad's panel, %d ways on%s, %d rows\n", n, sealed ? " and the sealed dark way" : "", rows);
}

/* MegaMan leaves by the way of row `row`, its layer made on his way out */
static bool fork_take(int row) {
	if (row < 0 || row >= rows || row_way[row] < 0) return false;
	int k = row_way[row];
	if (k >= BACK_FIRST && home_older(k) < 0) return false;
	leave_home(k);
	return true;
}

void home_fork_make(int k) {
	if (k < BACK_FIRST) {
		if (!home_take_way(k)) return;
	} else {
		if (!home_go_back(k)) return;
		if (!profile.back_taught) { profile.back_taught = 1; profile_save(); }
	}
	/* (every way leaves by the pink pad: its warp to the layer built) */
	lanhp_portal(0, D.group, D.number, D.start_x, D.start_y, D.start_face);
}

int home_fork_frame(bool on_pad, bool may_open) {
	static bool asked;
	int row;
	if (fork_panel_taken(&row)) return row >= 0 && fork_take(row) ? HOME_FORK_TOOK : HOME_FORK_HOLDS;
	/* (B: asked again once he has left the pad and stepped on anew) */
	if (!on_pad) { asked = false; return HOME_FORK_IDLE; }
	if (!asked && may_open) {
		asked = true;
		fork_open();
	}
	return HOME_FORK_HOLDS;
}
