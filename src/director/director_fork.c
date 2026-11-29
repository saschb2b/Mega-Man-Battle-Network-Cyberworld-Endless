/* director_fork.h. A layer whose seed rolled a way off the run's own (the
 * Undernet's detour, the run's Glitch layer: net_services.c) forks at its
 * exit pad: the pad's warp is held off, MegaMan standing on it opens the
 * ROUTE panel (fork_panel.h), and its row is the way taken, the layer's
 * next or the side layer, whose exit leads to that same next. Before
 * issue #922 the side way was a second pad at a detour's end, which the
 * players who keep to the way never met (docs/game/ways-on.md). */
#include "director_way.h"

#include <stdio.h>
#include <string.h>

#include "battle_floor.h"
#include "bn6.h"
#include "bn6_fields.h"
#include "boss.h"
#include "cinema.h"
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
#include "pad_art.h"
#include "run.h"
#include "runlog.h"
#include "scripts.h"
#include "talk.h"

/* The side layer the run's layer MegaMan stands on leads to beside its
 * next, from its seed, rolled once a layer (FORK_UNROLLED as it begins) */
static int fork_side(void) {
	if (D.fork_side != FORK_UNROLLED) return D.fork_side;
	D.fork_side = -1;
	if (run.side_kind != LAYER_NORMAL || layer.boss_layer || layer.dark) return -1;
	unsigned holds = fork_holds(run.depth, LAYER_NORMAL);
	if (holds & FORK_DARK) return -1;
	D.fork_side = holds & HOLDS_GLITCH ? LAYER_GLITCH : holds & HOLDS_UNDERNET ? LAYER_UNDERNET : -1;
	return D.fork_side;
}

int fork_exit_side(void) { return fork_side(); }

bool fork_exit_held(void) { return fork_side() >= 0 && !D.fork_open; }

/* MegaMan on the exit pad: BN6's trigger cells round its middle
 * (coords.c, PAD_REACH) or its art as drawn (pad_art.h) */
#define PAD_CELLS 26
static bool on_exit_pad(void) {
	int x = bn6_player_x(), y = bn6_player_y(), dx = x - D.objs.exit_x, dy = y - D.objs.exit_y;
	PadArt art = { D.objs.exit_x, D.objs.exit_y, PAD_RING_ACROSS, PAD_RING_DOWN };
	return dx * dx + dy * dy <= PAD_CELLS * PAD_CELLS || pad_art_on(&art, x, y, 0);
}

/* The layers from the one after `depth` to its act's guardian's, that one counted */
static int steps_ahead(int depth) { return 2 - (depth - 1) % 3; }

/* The run's own next layer: its area as the PET names it, what it holds,
 * MegaMan's read of it */
static void way_line(ForkWay *w) {
	memset(w, 0, sizeof *w);
	w->kind = WAY_LINE;
	unsigned holds = fork_holds(run.depth + 1, LAYER_NORMAL);
	bool dark = (holds & FORK_DARK) != 0;
	snprintf(w->name, sizeof w->name, "%s %d", guardian_area_in_text(layer_biome_at(run.depth + 1, LAYER_NORMAL), LAYER_NORMAL), (run.depth) % 3 + 1);
	if (w->name[0] >= 'a' && w->name[0] <= 'z') w->name[0] = (char)(w->name[0] - 'a' + 'A');
	fork_text_calls(w->line, FORK_LINES, holds & ~FORK_DARK, dark, false);
	snprintf(w->read, sizeof w->read, "%s", fork_words(holds & ~FORK_DARK, dark, FORK_PAD));
	w->steps = (uint8_t)steps_ahead(run.depth);
	w->mark = (int8_t)(dark ? 0 : -1);
}

/* The side layer: the Undernet's detour by its name, the Glitch layer's
 * by none, what MegaMan says of each */
static void way_side(ForkWay *w, int side) {
	memset(w, 0, sizeof *w);
	w->loop = true;
	w->mark = -1;
	if (side == LAYER_GLITCH) {
		w->kind = WAY_GLITCH;
		snprintf(w->name, sizeof w->name, "%s", fork_text_unknown());
		snprintf(w->line[0], sizeof w->line[0], "%s", fork_text_glitch());
		snprintf(w->read, sizeof w->read, "%s", glitch_way_words());
		return;
	}
	w->kind = WAY_DETOUR;
	const char *name = guardian_area_in_text(BIOME_UNDERNET, LAYER_UNDERNET);
	snprintf(w->name, sizeof w->name, "%s", !strncmp(name, "the ", 4) ? name + 4 : name);
	bool server = (fork_holds(run.depth, LAYER_UNDERNET) & HOLDS_SERVER) != 0;
	for (int i = 0; i < FORK_LINES; ++i) snprintf(w->line[i], sizeof w->line[i], "%s", fork_text_detour(i));
	snprintf(w->read, sizeof w->read, "%s", undernet_way_words(run.biome == BIOME_UNDERNET, server));
}

static void open_panel(void) {
	ForkOffer o;
	memset(&o, 0, sizeof o);
	o.n = 2;
	way_line(&o.w[0]);
	way_side(&o.w[1], D.fork_side);
	fork_panel_open(&o);
	if (emu_debug_on()) fprintf(stderr, "fork: the exit pad's panel, %s beside %s\n", o.w[1].name, o.w[0].name);
}

int fork_layer_frame(int *side) {
	if (fork_side() < 0 || D.fork_open) return FORK_NONE;
	int row;
	if (fork_panel_taken(&row)) {
		if (row == 0) { D.fork_open = true; return FORK_LINE; }
		if (row == 1) { *side = D.fork_side; return FORK_SIDE; }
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
