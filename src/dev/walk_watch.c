/* The wiggles of a headless run's walk, counted (walk_watch.h). */
#include "walk_watch.h"

#include "bn6.h"
#include "bn6_fields.h"
#include "debug.h"
#include "emu.h"
#include "game.h"
#include "platform.h"

enum { STANDS = 0, WALKS = 4, RUNS = 8, QUICK = 12 };   /* BN6_PLAYER_STATE's; frames */

static struct {
	int way, before;       /* the way he walks, the one before it, -1 none yet */
	int kept, stood;       /* frames he has kept this one, and stood since his last step */
	int wiggles;
	unsigned long long last;
} W = { -1, -1, 0, 0, 0, 0 };

static void wiggle(const char *how, int frames) {
	++W.wiggles;
	W.last = P.frame;
	if (emu_debug_on())
		fprintf(stderr, "wiggle %d at frame %llu: %s after %d frames, at %d %d facing %d\n", W.wiggles, W.last, how, frames, bn6_player_x(), bn6_player_y(), W.way);
}

/* (MegaMan on the net's map or Lan on a town's: a battle leaves his object as it was) */
static bool on_foot(void) {
	return P.headless && scene_current() == &scene_emu && emu_ready() && emu_read8(emu_read32(BN6_TOOLKIT)) == BN6_MODE_GAME &&
		emu_read8(BN6_GAMESTATE) == BN6_SUB_MAP;
}

void walk_watch_frame(void) {
	if (!on_foot()) return;
	int state = emu_read8(BN6_PLAYER_STATE), way = emu_read8(BN6_PLAYER_FACING) & 7;
	++W.kept;
	if (state != WALKS && state != RUNS) {
		/* (a talk, a conveyor, a battle: not a stop of the pad's) */
		W.stood = state == STANDS ? W.stood + 1 : QUICK;
		return;
	}
	if (way != W.way) {
		if (way == W.before && W.kept < QUICK) wiggle("turned back", W.kept);
		W.before = W.way;
		W.way = way;
		W.kept = 0;
	} else if (W.stood && W.stood < QUICK) wiggle("on from a stop", W.stood);
	W.stood = 0;
}

int walk_wiggles(void) { return W.wiggles; }

void walk_watch_describe(FILE *f) {
	fprintf(f, "wiggles %d\n", W.wiggles);
	if (W.wiggles) fprintf(f, "wiggled %llu\n", W.last);
}
