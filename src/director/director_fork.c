/* A layer's fork at its exit pad (director_way.h; docs/game/ways-on.md).
 * Every act from the second forks once inside it, at its first layer's
 * exit pad: the act's second layer as it is (its Net Dealer, its heal, the
 * NaviCust vendor), or a risked layer in its place, one an act: the run's
 * Glitch layer where this is its act, else a dark layer where the act
 * offers one, else the Undernet's. The pad's warp is held off, MegaMan
 * standing on it opens the ROUTE panel (fork_panel.h; its rows written in
 * fork_offer.c), and its row is the
 * way taken; either way's exit leads to the act's guardian's layer. Once
 * a cycle ChargeMan's train waits beside them, straight to that layer
 * (train.h).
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
#include "director_state.h"
#include "crosstalk.h"
#include "emu.h"
#include "fork_panel.h"
#include "liberation.h"
#include "net.h"
#include "pad_art.h"
#include "run.h"
#include "runlog.h"
#include "talk.h"
#include "train.h"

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

int fork_layer_frame(int *side) {
	if (fork_side() == ALT_NONE || D.fork_open) return FORK_NONE;
	int row;
	if (fork_panel_taken(&row)) {
		if (row == 0) { D.fork_open = true; return FORK_LINE; }
		if (row == 1 && D.fork_side == ALT_CROSSTALK && !crosstalk_sample()) {
			/* The link went away while the menu was open. Re-offer
			 * both ways without accepting a different one for them. */
			D.fork_side = ALT_UNDERNET;
			fork_offer_open(D.fork_side, train_waits());
			return FORK_NONE;
		}
		if (row > 0) { *side = row == 1 ? D.fork_side : ALT_TRAIN; D.fork_open = true; return FORK_SIDE; }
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
	/* Only sample a radio at a real offer, never on a draw or an exit flag read. */
	if (crosstalk_offer(D.fork_side)) D.fork_side = ALT_CROSSTALK;
	else if (D.fork_side == ALT_CROSSTALK) D.fork_side = ALT_UNDERNET;
	fork_offer_open(D.fork_side, train_waits());
	return FORK_NONE;
}
