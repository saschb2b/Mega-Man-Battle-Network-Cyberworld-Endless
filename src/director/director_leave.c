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
#include "director_home.h"
#include "director_next.h"
#include "director_state.h"
#include "emu.h"
#include "emu_sound.h"
#include "gamecall.h"
#include "lanhp.h"
#include "platform.h"
#include "story_words.h"
#include "talk.h"
#include "train.h"

enum { LEAVE_NONE, LEAVE_PAD, LEAVE_GATE, LEAVE_SIDE, LEAVE_HOME, LEAVE_TRAIN };
enum { RIDE_NONE, RIDE_ON, RIDE_OVER };

#define BLACK_SHOWN 2   /* frames from BN6's fade done to the black on the screen: its picture is a frame behind its fade, and shown at the frame's end; one more with smooth motion, which mixes in the frame before */
#define WARP_HOLD 8     /* what the count is held at: BN6 plays sounds as it passes 41 and 158 (its own long waits') */

static struct {
	int how;          /* LEAVE_*: the way out taken, its layer not made yet */
	int to;           /* ... the side layer (ALT_*), or the ROUTE panel's way */
	int frames;       /* ... and the frames since, a ride's not counted */
	int ride;         /* LEAVE_TRAIN: RIDE_* */
	uint64_t black;   /* the platform's frame the screen has shown the black by, 0 not black yet */
	bool unwatched;   /* nobody looks: the game run on at a quit */
} W;

void leave_forget(void) {
	W.how = LEAVE_NONE;
	W.frames = 0;
	W.ride = RIDE_NONE;
	W.black = 0;
}

void leave_unwatched(bool on) {
	W.unwatched = on;
	next_unwatched(on);
}

void leave_describe(FILE *f) {
	const char *way = leave_homeward() ? "home" : W.ride == RIDE_ON ? "ride" : W.how ? "fade" : D.warping || D.portal_taken ? "made" : "no";
	fprintf(f, "leaving %s\nfade %d%%\npadlight %s\n", way, emu_read16(BN6_FADE_LEVEL) * 100 / 0x100, leave_light_is());
}

bool leave_homeward(void) { return W.how == LEAVE_PAD && (home_due() || run.side_kind == LAYER_BACK); }

bool leave_rides(void) { return W.how == LEAVE_TRAIN && W.ride != RIDE_OVER; }

/* The warp begins: nothing of the engine's over it */
static void begin(int how, int to) {
	leave_forget();
	leave_light(how == LEAVE_PAD || how == LEAVE_SIDE || how == LEAVE_TRAIN);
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

void leave_by_train(void) {
	begin(LEAVE_TRAIN, 0);
	emu_warp_out();
}

/* (every way leaves by the pink pad) */
void leave_home(int k) {
	begin(LEAVE_HOME, k);
	lanhp_take(0);
}

/* The game's sound played out while its core stood: two frames of it at
 * once, its warp still waiting, so the next is heard without a gap */
static void sound_refill(void) {
	for (int i = 0; i < 2; ++i) {
		emu_write32(BN6_WARP_WAIT, WARP_HOLD);
		emu_frame_as(0, EMU_FRAME_UNSHOWN);
	}
}

/* The train runs between the pad's black and the layer's making: boarded
 * once the screen has shown the one, over in a last black of its own, which
 * the screen shows too. True while it runs. */
static bool riding(void) {
	if (W.ride == RIDE_ON && !train_rides()) W.ride = RIDE_OVER;
	return W.ride == RIDE_ON;
}

static bool boards(void) {
	if (W.how != LEAVE_TRAIN || W.ride) return false;
	emu_write32(BN6_WARP_WAIT, WARP_HOLD);
	/* (the small light has dropped after him first, as at every pad) */
	if (leave_light_shows() && !W.unwatched) return true;
	W.ride = RIDE_ON;
	W.black = 0;
	train_board();
	return true;
}

/* BN6's warp waits in the dark: the layer made once the screen has shown
 * the black, then BN6 goes on. */
static void make_due(void) {
	if (!W.how || riding()) return;
	++W.frames;
	if (emu_read8(BN6_WARP_PENDING) != 1 || emu_read8(BN6_GAMESTATE) != BN6_SUB_WARP || emu_read8(BN6_FADE_ACTIVE) == 1) return;
	if (!W.black) W.black = P.frame + BLACK_SHOWN + P.blend;
	if (!W.unwatched && P.frame < W.black) {
		emu_write32(BN6_WARP_WAIT, WARP_HOLD);
		return;
	}
	if (boards()) return;
	int how = W.how, to = W.to, frames = W.frames;
	leave_forget();
	/* (BN6 stands still meanwhile, and its music with it: the engine plays
	 * the song on, on the sound's thread) */
	emu_sound_stands(true);
	music_fast_held();
	music_carry_still();
	if (how == LEAVE_PAD) next_by_pad();
	else if (how == LEAVE_GATE) next_by_gate();
	else if (how == LEAVE_SIDE) next_by_side(to);
	else if (how == LEAVE_HOME) home_fork_make(to);
	else {
		next_by_train(train_faces());
		train_alight();
	}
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
