/* What leaving a layer does to the run, and the next one made
 * (director_next.h): in the black of BN6's warp, which director_leave.c
 * holds for it. */
#include "director_next.h"

#include "boss.h"
#include "crosstalk.h"
#include "director_folder.h"
#include "director_home.h"
#include "director_layer.h"
#include "director_state.h"
#include "director_way.h"
#include "emu.h"
#include "gfx.h"
#include "platform.h"

/* Named in the black where making it takes long: a second on a New 3DS,
 * seconds more where a new area's maps are learned (a player there: "felt
 * like it froze"). By what the last took; a computer's never does. */
#define SLOW_MS 300

static bool unwatched;   /* nobody looks: the game run on at a quit */
void next_unwatched(bool on) { unwatched = on; }

static void building_word(void) {
	if (layer_make_ms() < SLOW_MS || unwatched) return;
	static const char *word = "Building the next layer...";
	int w = text_width(word) + 12, y = P.core_y + EMU_H - 38;
	platform_draw_over();
	fill_rect(P.core_x + (EMU_W - w) / 2, y, w, 16, rgba(0, 16, 40, 200));
	text_draw(P.core_x + EMU_W / 2, y + 4, word, WHITE, TEXT_CENTER);
	platform_present_now();
}

static bool next_layer(void) {
	building_word();
	return new_layer();
}

/* What the run keeps as MegaMan leaves a layer by its exit: past the short
 * net's first Nest guardian the second's (threat 10); past the endless
 * net's, the net rebuilt (the next arrival says so; counted with the next
 * checkpoint, which a CONTINUE cannot undo) and its den the Cybeast's
 * again; a dark layer's special route found, kept for its fork's third way
 * (docs/game/liberation/special-routes.md) */
static void run_left(void) {
	if (boss_beaten() && run.biome == BIOME_NEST && run_short_nest(run.depth)) run.boss_order[BIOME_NEST] = (uint8_t)run_nest_second();
	if (boss_beaten() && run.biome == BIOME_NEST && !run_short_nest(run.depth)) {
		D.nest_cleared = true;
		run_nest_rebuilt();
	}
	if (run.side_kind == LAYER_NORMAL && lib_route_found()) run_route_keep(run.depth);
	/* (the act's dark layer left: its choice spent; a route its board kept is marked for the fork at home) */
	if (run.side_kind == LAYER_NORMAL && layer_in_act(run.depth) == 1) run.dark_taken = lib_route_hidden() ? RUN_ROUTE_MISSED : 0;
	camp_story_left();
	runlog_layer_left(D.battles, D.objs.guardian.navi);
}

/* The exit pad's: the layer after this one, a side layer's one area deeper
 * too. Behind an act's last (docs/world/home/), and behind a trip back's,
 * whose exit leads home again, the run's own layer made for it, it waits
 * while warp 1 leads home. */
void next_by_pad(void) {
	run_left();
	bool home = home_due(), back = run.side_kind == LAYER_BACK;
	const char *beaten = D.act_guardian;
	home_jobs_layer_left();
	run.depth = back ? run.home_depth : run.depth + 1;
	run.home_depth = 0;
	run.side_kind = LAYER_NORMAL;
	note_folder_codes();
	D.warping = next_layer();
	if (!D.warping) return;
	if ((home && home_begin(beaten)) || (back && home_return())) D.warping = false;
	else D.checkpoint = true;
}

/* The Secret Area's, the run's own layer after it none deeper */
void next_by_gate(void) {
	run.side_kind = LAYER_SECRET;
	note_folder_codes();
	home_jobs_layer_left();
	D.warping = D.checkpoint = next_layer();
}

/* A side layer at the depth of the act's second, this layer left for good,
 * its exit leading to the guardian's (docs/game/ways-on.md) */
void next_by_side(int side) {
	run_left();
	run.depth++;
	if (side == ALT_CROSSTALK) crosstalk_enter();
	else run.side_kind = side == ALT_GLITCH ? LAYER_GLITCH : LAYER_UNDERNET;
	note_folder_codes();
	home_jobs_layer_left();
	D.warping = D.checkpoint = next_layer();
}

/* The train's: past the act's second layer to its guardian's, or the
 * second as it is, thrown off on it with no face left green */
void next_by_train(int faces) {
	run_left();
	runlog_ride(faces);
	home_jobs_layer_left();
	run.depth += faces ? 2 : 1;
	note_folder_codes();
	D.warping = D.checkpoint = next_layer();
}
