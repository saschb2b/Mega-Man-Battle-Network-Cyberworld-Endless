/* director_leave.h. A layer takes a computer 50 to 150 ms to make, and a
 * handheld far longer. Made as MegaMan stepped on the pad, it held the
 * picture for that long, and the music with it, before he so much as
 * jacked out: a player's "it lags a tiny bit exploring", who had put it
 * down to the layout being made, and was right (docs/engine/frame-pacing.md).
 *
 * The pads' warp ends in a sub-mode of BN6's own that waits for its fade
 * and then for a count of frames (BN6_WARP_WAIT, 0 by a pad) before it
 * reads where the warp leads. The count is held up until the screen has
 * shown the black, the layer is made there and warp 1 pointed at it, and
 * the count let go. */
#include "director_leave.h"

#include "audio.h"
#include "bn6.h"
#include "bn6_map.h"
#include "boss.h"
#include "cinema.h"
#include "crosstalk.h"
#include "director_folder.h"
#include "director_home.h"
#include "director_layer.h"
#include "director_state.h"
#include "director_way.h"
#include "emu.h"
#include "emu_sound.h"
#include "gamecall.h"
#include "gfx.h"
#include "lanhp.h"
#include "platform.h"
#include "story_words.h"
#include "talk.h"

enum { LEAVE_NONE, LEAVE_PAD, LEAVE_GATE, LEAVE_SIDE, LEAVE_HOME };

#define BLACK_SHOWN 2   /* frames from BN6's fade done to the black on the screen: its picture is a frame behind its fade, and shown at the frame's end; one more with smooth motion, which mixes in the frame before */
#define WARP_HOLD 8     /* what the count is held at: BN6 plays sounds as it passes 41 and 158 (its own long waits') */

static struct {
	int how;          /* LEAVE_*: the way out taken, its layer not made yet */
	int to;           /* ... the side layer (ALT_*), or the ROUTE panel's way */
	int frames;       /* ... and the frames since */
	uint64_t black;   /* the platform's frame the screen has shown the black by, 0 not black yet */
	bool unwatched;   /* nobody looks: the game run on at a quit */
} W;

void leave_forget(void) {
	W.how = LEAVE_NONE;
	W.frames = 0;
	W.black = 0;
}

void leave_unwatched(bool on) { W.unwatched = on; }

void leave_describe(FILE *f) {
	const char *way = leave_homeward() ? "home" : W.how ? "fade" : D.warping || D.portal_taken ? "made" : "no";
	fprintf(f, "leaving %s\nfade %d%%\npadlight %s\n", way, emu_read16(BN6_FADE_LEVEL) * 100 / 0x100, leave_light_is());
}

bool leave_homeward(void) { return W.how == LEAVE_PAD && (home_due() || run.side_kind == LAYER_BACK); }

/* The warp begins: nothing of the engine's over it */
static void begin(int how, int to) {
	leave_forget();
	leave_light(how == LEAVE_PAD || how == LEAVE_SIDE);
	W.how = how;
	W.to = to;
	D.warping = !D.town;
	D.arrow_pending = false;
	cinema_arrow(0, 0);
	talk_reset();
}

void leave_by_gate(void) {
	begin(LEAVE_GATE, 0);
	emu_warp_out();
}

void leave_to_side(int side) {
	begin(LEAVE_SIDE, side);
	emu_warp_out();
}

/* (every way leaves by the pink pad) */
void leave_home(int k) {
	begin(LEAVE_HOME, k);
	lanhp_take(0);
}

/* ---- the layer made ---- */

/* Named in the black where making it takes long: a second on a New 3DS,
 * seconds more where a new area's maps are learned (a player there: "felt
 * like it froze"). By what the last took; a computer's never does. */
#define SLOW_MS 300

static void building_word(void) {
	if (layer_make_ms() < SLOW_MS || W.unwatched) return;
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
static void make_next(void) {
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

/* The Secret Area's, the run's own layer after it none deeper; or a side
 * layer at the depth of the act's second, this layer left for good, its
 * exit leading to the guardian's (docs/game/ways-on.md) */
static void make_side(int how, int side) {
	if (how == LEAVE_GATE) run.side_kind = LAYER_SECRET;
	else {
		run_left();
		run.depth++;
		if (side == ALT_CROSSTALK) crosstalk_enter();
		else run.side_kind = side == ALT_GLITCH ? LAYER_GLITCH : LAYER_UNDERNET;
	}
	note_folder_codes();
	home_jobs_layer_left();
	D.warping = D.checkpoint = next_layer();
}

/* The game's sound played out while its core stood: two frames of it at
 * once, its warp still waiting, so the next is heard without a gap */
static void sound_refill(void) {
	for (int i = 0; i < 2; ++i) {
		emu_write32(BN6_WARP_WAIT, WARP_HOLD);
		emu_frame_as(0, EMU_FRAME_UNSHOWN);
	}
}

/* BN6's warp waits in the dark: the layer made once the screen has shown
 * the black, then BN6 goes on. */
static void make_due(void) {
	if (!W.how) return;
	++W.frames;
	if (emu_read8(BN6_WARP_PENDING) != 1 || emu_read8(BN6_GAMESTATE) != BN6_SUB_WARP || emu_read8(BN6_FADE_ACTIVE) == 1) return;
	if (!W.black) W.black = P.frame + BLACK_SHOWN + P.blend;
	if (!W.unwatched && P.frame < W.black) {
		emu_write32(BN6_WARP_WAIT, WARP_HOLD);
		return;
	}
	int how = W.how, to = W.to, frames = W.frames;
	leave_forget();
	/* (BN6 stands still meanwhile, and its music with it: the engine plays
	 * the song on, on the sound's thread) */
	emu_sound_stands(true);
	music_fast_held();
	music_carry_still();
	if (how == LEAVE_PAD) make_next();
	else if (how == LEAVE_HOME) home_fork_make(to);
	else make_side(how, to);
	/* (a layer's frames count from the step that left the last one: the
	 * arrival's call, its checkpoint and a board's opening wait by them,
	 * and begin as MegaMan does. From the making on, Chaud called him
	 * back from his first steps) */
	D.frame = frames;
	music_carry_resume();
	if (!W.unwatched) sound_refill();
	emu_sound_stands(false);
	emu_write32(BN6_WARP_WAIT, 0);
}

/* ---- the frame ---- */

bool leave_frame(void) {
	int pending = emu_read8(BN6_WARP_PENDING);
	if (D.warping) {
		make_due();
		/* (a warp over with its layer not made leads nowhere new) */
		bool over = pending == 0 && on_map();
		if (over && (W.how || (emu_read8(BN6_MAP_GROUP) == D.group && emu_read8(BN6_MAP_NUMBER) == D.number))) {
			leave_forget();
			D.warping = false;
		}
		return !over || D.warping;
	}
	if (pending != 1 || emu_read8(BN6_WARP_INDEX) != 1) return false;
	/* the short net's Nest fallen: the run is won (on threat 10, its first
	 * guardian's exit leads down to the second's, docs/game/meta/) */
	if (boss_beaten() && run.biome == BIOME_NEST && run_short_last(run.depth)) { win_run(); return true; }
	if (boss_beaten()) clear_card();
	begin(LEAVE_PAD, 0);
	return true;
}

void leave_home_frame(void) { make_due(); }
