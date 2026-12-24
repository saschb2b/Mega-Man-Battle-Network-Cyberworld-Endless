/* An act's fork at its first layer's exit pad, as the ROUTE panel offers
 * it (director_fork.c opens it; docs/game/ways-on.md): the act's second
 * layer as it is, the risked layer in its place, and where it stops here
 * ChargeMan's train past both, each row's name, what it holds or gives up,
 * and MegaMan's read of it. */
#include "director_way.h"

#include <stdio.h>
#include <string.h>

#include "data.h"
#include "debug.h"
#include "director_layer.h"
#include "director_state.h"
#include "emu.h"
#include "fork_panel.h"
#include "fork_panel_text.h"
#include "fork_words.h"
#include "glitch_words.h"
#include "guardians.h"
#include "net.h"
#include "pacing.h"
#include "run.h"
#include "scripts.h"

/* the act's second layer's name, as the PET names places: its area and its number in the act */
static void second_name(char *out, size_t n) {
	snprintf(out, n, "%s 2", guardian_area_in_text(layer_biome_at(run.depth + 1, LAYER_NORMAL), LAYER_NORMAL));
	if (out[0] >= 'a' && out[0] <= 'z') out[0] = (char)(out[0] - 'a' + 'A');
}

/* The act's second layer as it is: what its place in the act holds for
 * sure and its strongest call, MegaMan's read of it */
static void way_line(ForkWay *w) {
	memset(w, 0, sizeof *w);
	w->kind = WAY_LINE;
	/* (as it is: not its dark layer, whatever was taken or forced, fork_holds) */
	int biome = layer_biome_at(run.depth + 1, LAYER_NORMAL);
	unsigned holds = layer_holds(run_layer_seed(run.depth + 1, LAYER_NORMAL), run.depth + 1, biome, LAYER_NORMAL);
	second_name(w->name, sizeof w->name);
	fork_text_middle(w->fact, sizeof w->fact, holds);
	snprintf(w->read, sizeof w->read, "%s", fork_words(holds, false, FORK_PAD));
	w->steps = 2;
}

/* The risked layer in its place: the Undernet's by its name, a dark layer,
 * the Glitch layer's by none; what each is and pays, what it gives up
 * (the dealer, and the heal unless its own roll has one), and what MegaMan says */
static void way_side(ForkWay *w, int side) {
	memset(w, 0, sizeof *w);
	w->alt = true;
	w->steps = 2;
	w->side_ink = INK_COST;
	unsigned holds = 0;
	if (side == ALT_UNDERNET) holds = fork_holds(run.depth + 1, LAYER_UNDERNET);
	if (side == ALT_GLITCH) holds = fork_holds(run.depth + 1, LAYER_GLITCH);
	snprintf(w->side, sizeof w->side, "%s", fork_text_stake(holds));
	if (side == ALT_CROSSTALK) {
		w->kind = WAY_CROSSTALK;
		snprintf(w->name, sizeof w->name, "%s", fork_text_radio());
		snprintf(w->fact, sizeof w->fact, "%s", fork_text_air());
		snprintf(w->read, sizeof w->read, "%s", fork_radio_words());
		return;
	}
	if (side == ALT_GLITCH) {
		w->kind = WAY_GLITCH;
		snprintf(w->name, sizeof w->name, "%s", fork_text_unknown());
		snprintf(w->fact, sizeof w->fact, "%s", fork_text_glitch());
		snprintf(w->read, sizeof w->read, "%s", glitch_way_words());
		return;
	}
	if (side == ALT_DARK) {
		w->kind = WAY_DARK;
		snprintf(w->name, sizeof w->name, "%s", fork_text_dark_name());
		snprintf(w->fact, sizeof w->fact, "%s", fork_text_dark());
		snprintf(w->read, sizeof w->read, "%s", fork_words(0, true, FORK_PAD));
		return;
	}
	w->kind = WAY_UNDERNET;
	const char *name = guardian_area_in_text(BIOME_UNDERNET, LAYER_UNDERNET);
	snprintf(w->name, sizeof w->name, "%s", !strncmp(name, "the ", 4) ? name + 4 : name);
	bool server = (holds & HOLDS_SERVER) != 0;
	snprintf(w->fact, sizeof w->fact, "%s", fork_text_undernet());
	snprintf(w->read, sizeof w->read, "%s", undernet_way_words(run.biome == BIOME_UNDERNET, server));
}

/* The train: a ride in the second layer's place, on to the guardian's. It
 * gives up all the second layer has, as a risked layer does. */
static void way_train(ForkWay *w) {
	memset(w, 0, sizeof *w);
	w->kind = WAY_TRAIN;
	w->alt = true;
	w->steps = 1;
	w->side_ink = INK_COST;
	snprintf(w->name, sizeof w->name, "%s", fork_text_train());
	snprintf(w->side, sizeof w->side, "%s", fork_text_stake(0));
	snprintf(w->fact, sizeof w->fact, "%s", fork_text_ride());
	snprintf(w->read, sizeof w->read, "%s", fork_train_words());
}

void fork_offer_open(int side, bool train) {
	ForkOffer o;
	memset(&o, 0, sizeof o);
	o.n = train ? 3 : 2;
	way_line(&o.w[0]);
	way_side(&o.w[1], side);
	if (train) way_train(&o.w[2]);
	/* (the act's guardian past either: known where MegaMan has met him) */
	int g = run_layer_guardian();
	for (int i = 0; i < o.n; ++i) {
		o.w[i].known = g && guardian_known(g);
		o.w[i].boss_chip = (uint16_t)(g && !guardian_moved(g) && navi_chip(g, 0) > 0 ? navi_chip(g, 0) : 0);
	}
	fork_panel_open(&o);
	if (emu_debug_on()) fprintf(stderr, "fork: the exit pad's panel, %s or %s%s%s\n", o.w[0].name, o.w[1].name, train ? " or " : "", o.w[2].name);
}
