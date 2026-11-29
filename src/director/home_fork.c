/* The act's fork in Lan's HP on the ROUTE panel (director_home.h;
 * docs/game/ways-on.md): every way on is chosen at the pink pad, where
 * each stood at a portal of its own before issue #922, the pink pad's
 * taken unasked and the others a walk off the corridor. A way a row: its
 * area as the PET names it, its guardian as MegaMan knows him
 * (docs/game/meta/what-megaman-knows.md), what its first layer holds, a
 * dark layer on it marked, and his read through the link, the words he
 * said at its portal (home_words.c). The link squares are the ways back. */
#include "director_home.h"

#include <stdio.h>
#include <string.h>

#include "bracket.h"
#include "debug.h"
#include "director_layer.h"
#include "director_state.h"
#include "fork_panel.h"
#include "fork_panel_text.h"
#include "guardians.h"
#include "home_words.h"
#include "lanhp.h"
#include "net.h"

bool home_forks(void) {
	int n = 1;
	bool sealed = false;
	home_ways(&n, &sealed);
	return n > 1;
}

static void way_on(ForkWay *f, const RunWay *w, bool dark_way, bool bracket) {
	memset(f, 0, sizeof *f);
	f->kind = w->route ? WAY_SPECIAL : w->board ? WAY_DARK : WAY_LINE;
	snprintf(f->name, sizeof f->name, "%s", guardian_area_in_text(w->biome, LAYER_NORMAL));
	if (f->name[0] >= 'a' && f->name[0] <= 'z') f->name[0] = (char)(f->name[0] - 'a' + 'A');
	fork_text_guardian(f->line[0], sizeof f->line[0], w->meets && guardian_known(w->meets) ? guardian(w->meets)->name : NULL, bracket);
	unsigned holds = fork_holds_in(run.depth, LAYER_NORMAL, w->biome);
	fork_text_calls(&f->line[1], 1, holds, w->board, true);
	snprintf(f->read, sizeof f->read, "%s", home_port_words(w->biome, w->meets, dark_way, false, w->board, w->route, holds));
	/* (the Nest is its act's one layer) */
	f->steps = (uint8_t)(w->biome == BIOME_NEST ? 1 : 3);
	f->mark = (int8_t)(w->board ? 1 : -1);
}

static void fork_open(void) {
	int n = 1;
	bool sealed = false;
	const RunWay *w = home_ways(&n, &sealed);
	ForkOffer o;
	memset(&o, 0, sizeof o);
	bool bracket = bracket_here(run.depth);
	for (int k = 0; k < n && o.n < FORK_MOST; ++k) way_on(&o.w[o.n++], &w[k], k == 2 && w[k].biome == BIOME_UNDERNET, bracket);
	/* (the dark way while the Secret Area stands uncleared: a row no A takes) */
	if (sealed && o.n < FORK_MOST) {
		ForkWay *f = &o.w[o.n++];
		memset(f, 0, sizeof *f);
		f->kind = WAY_SEALED;
		f->mark = -1;
		snprintf(f->name, sizeof f->name, "%s", fork_text_unknown());
		snprintf(f->line[0], sizeof f->line[0], "%s", fork_text_sealed());
		snprintf(f->read, sizeof f->read, "%s", home_port_words(0, 0, true, true, false, false, 0));
	}
	fork_panel_open(&o);
	if (emu_debug_on()) fprintf(stderr, "home: the pink pad's panel, %d ways%s\n", n, sealed ? " and the sealed dark way" : "");
}

static bool fork_take(int row) {
	if (!home_take_way(row)) return false;
	/* (every way on leaves by the pink pad: its warp to the layer built) */
	lanhp_portal(0, D.group, D.number, D.start_x, D.start_y, D.start_face);
	lanhp_take(0);
	return true;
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
