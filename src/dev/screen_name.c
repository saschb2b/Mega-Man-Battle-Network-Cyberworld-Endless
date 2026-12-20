/* The screen a player is on, in a word: a headless run's state says it, so
 * an agent reads where a batch of input left the game without a picture
 * (tools/cw.py, docs/devtools/agents-tools.md). */
#include "screen_name.h"

#include "arena_bn4.h"
#include "devtools.h"
#include "director.h"
#include "game.h"
#include "jukebox.h"
#include "forms_screen.h"
#include "library.h"
#include "looks_screen.h"
#include "netpass_screen.h"
#include "online_describe.h"
#include "options.h"
#include "saves.h"
#include "saves_cloud.h"
#include "second.h"

void online_screen_describe(FILE *f) {
#ifndef __PSP__
	online_describe(f);
#endif
}

const char *screen_name(void) {
	if (devtools_open()) return "devmenu";
	const char *o = options_screen();
	if (o) return o;
	/* (SAVES and the ROMs screen are scenes of their own: their names) */
	if (scene_current() != &scene_emu) return scene_current() ? scene_current()->name : "none";
	if (director_pick_shown()) return "reward-pick";
	if (director_fork_shown()) return "route";
	if (director_duel_shown()) return "duel";
	if (director_requests_shown()) return "requests";
	if (director_den_shown()) return "den";
	if (director_archive_shown()) return "archive";
	if (director_spar_shown()) return "spar";
	if (jukebox_shown()) return "jukebox";
	if (library_shown()) return "library";
	if (forms_screen_shown()) return "forms";
	if (looks_screen_shown()) return "looks";
	if (netpass_screen_shown()) return "netpass";
	return second_screen_word();
}

/* (Options and what shows over it, SAVES, the ROMs: each its own lines
 * where it is up, docs/devtools/scenarios.md, The screens' lines) */
void screens_describe(FILE *f) {
	director_archive_describe(f);
	options_describe(f);
	saves_describe(f);
	saves_cloud_describe(f);
	launcher_describe(f);
#ifndef __PSP__
	if (dev.arena_bn4 && scene_current() == &scene_arena) arena_scene_describe(f);
#endif
}
