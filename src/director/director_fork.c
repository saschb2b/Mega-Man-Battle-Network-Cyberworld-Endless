/* A layer's fork at its exit pad (director_way.h; docs/game/ways-on.md).
 * Every act from the second forks once inside it, at its first layer's
 * exit pad: the act's second layer as it is (its Net Dealer, its heal, the
 * NaviCust vendor), or a risked layer in its place, one an act: the run's
 * Glitch layer where this is its act, else a dark layer where the act
 * offers one, else the Undernet's. The pad's warp is held off, MegaMan
 * standing on it opens the ROUTE panel (fork_panel.h), and its row is the
 * way taken; either way's exit leads to the act's guardian's layer.
 * Before issue #922 the Undernet's and the Glitch layer were a second pad
 * at a detour's end and a layer more, which the players who keep to the
 * way never met, and the dark layer stood behind one way of the act's
 * fork by a coin of the seed. */
#include "director_way.h"

#include <stdio.h>
#include <string.h>

#include "battle_floor.h"
#include "bn6.h"
#include "bn6_fields.h"
#include "boss.h"
#include "cinema.h"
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
#include "liberation.h"
#include "net.h"
#include "pacing.h"
#include "pad_art.h"
#include "run.h"
#include "runlog.h"
#include "scripts.h"
#include "talk.h"

/* The risked layer this layer's exit pad leads to beside the act's second
 * (ALT_UNDERNET, ALT_GLITCH, ALT_DARK), ALT_NONE for none: rolled
 * once a layer (FORK_UNROLLED as it begins) from the run alone */
static int fork_side(void) {
	if (D.fork_side != FORK_UNROLLED) return D.fork_side;
	D.fork_side = ALT_NONE;
	int p = (run.depth - 1) % CYCLE_LAYERS;
	/* (an act's first layer, from the second act, on the run's own way; the Nest is its act's one layer) */
	if (run.side_kind != LAYER_NORMAL || p < 3 || p >= 18 || p % 3 || layer.boss_layer || layer.dark) return D.fork_side;
	D.fork_side = run_glitch_at(run.depth) ? ALT_GLITCH : lib_dark_offered(p / 3) ? ALT_DARK : ALT_UNDERNET;
	return D.fork_side;
}

int fork_exit_side(void) { return fork_side(); }

bool fork_exit_held(void) { return fork_side() != ALT_NONE && !D.fork_open; }

/* MegaMan on the exit pad: BN6's trigger cells round its middle
 * (coords.c, PAD_REACH) or its art as drawn (pad_art.h) */
#define PAD_CELLS 26
static bool on_exit_pad(void) {
	int x = bn6_player_x(), y = bn6_player_y(), dx = x - D.objs.exit_x, dy = y - D.objs.exit_y;
	PadArt art = { D.objs.exit_x, D.objs.exit_y, PAD_RING_ACROSS, PAD_RING_DOWN };
	return dx * dx + dy * dy <= PAD_CELLS * PAD_CELLS || pad_art_on(&art, x, y, 0);
}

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
	w->mark = -1;
}

/* The risked layer in its place: the Undernet's by its name, a dark layer,
 * the Glitch layer's by none; what each is and pays, what every one gives
 * up (the act's second layer's dealer and heal), and what MegaMan says */
static void way_side(ForkWay *w, int side) {
	memset(w, 0, sizeof *w);
	w->alt = true;
	w->mark = -1;
	w->steps = 2;
	w->side_ink = INK_COST;
	snprintf(w->side, sizeof w->side, "%s", fork_text_stake());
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
	bool server = (fork_holds(run.depth + 1, LAYER_UNDERNET) & HOLDS_SERVER) != 0;
	snprintf(w->fact, sizeof w->fact, "%s", fork_text_undernet());
	snprintf(w->read, sizeof w->read, "%s", undernet_way_words(run.biome == BIOME_UNDERNET, server));
}

static void open_panel(void) {
	ForkOffer o;
	memset(&o, 0, sizeof o);
	o.n = 2;
	way_line(&o.w[0]);
	way_side(&o.w[1], D.fork_side);
	/* (the act's guardian past either: known where MegaMan has met him) */
	int g = run_layer_guardian();
	o.w[0].known = o.w[1].known = g && guardian_known(g);
	o.w[0].boss_chip = o.w[1].boss_chip = (uint16_t)(g && !guardian_moved(g) && navi_chip(g, 0) > 0 ? navi_chip(g, 0) : 0);
	fork_panel_open(&o);
	if (emu_debug_on()) fprintf(stderr, "fork: the exit pad's panel, %s or %s\n", o.w[0].name, o.w[1].name);
}

int fork_layer_frame(int *side) {
	if (fork_side() == ALT_NONE || D.fork_open) return FORK_NONE;
	int row;
	if (fork_panel_taken(&row)) {
		if (row == 0) { D.fork_open = true; return FORK_LINE; }
		if (row == 1) { *side = D.fork_side; D.fork_open = true; return FORK_SIDE; }
		/* (B: asked again once he has left the pad and stepped on anew) */
		return FORK_NONE;
	}
	if (!on_exit_pad()) { D.fork_asked = false; return FORK_NONE; }
	if (D.fork_asked || fork_panel_up()) return FORK_NONE;
	/* (standing, walking or running onto it, as BN6's own pad takes him; not in a talk or on a conveyor) */
	if (emu_read8(BN6_PLAYER_STATE) > 8 || D.warping || emu_read8(BN6_WARP_PENDING) || emu_read8(BN6_CHATBOX) || talk_busy() || cinema_busy() ||
		boss_cinematic()) return FORK_NONE;
	/* (the layer's battle, owed before its exit, first: battle_floor.h) */
	if (floor_at_exit() || floor_owed()) return FORK_NONE;
	D.fork_asked = true;
	runlog_fork_shown((uint32_t)run.depth << 8 | 0x80u);
	open_panel();
	return FORK_NONE;
}
