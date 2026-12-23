/* The run's extras in a state's words (director_describe;
 * docs/devtools/scenarios.md, The extras): each part's own lines, called
 * here so that the state's file names them in one, and the side layer's,
 * which no part owns. They only read. */
#include "director_layer.h"

#include <stdio.h>

#include "boss.h"
#include "director_battler.h"
#include "director_dark.h"
#include "director_state.h"
#include "patrol.h"
#include "director_way.h"
#include "glitch.h"
#include "net.h"
#include "link_relay.h"
#include "run.h"
#include "tourney.h"

/* The side layer MegaMan is on and the ways off the run's own this layer
 * holds, in a state's words (director_describe; tests/scenarios' extras):
 * `sidelayer none`, undernet, secret, back or glitch; the Undernet's dark
 * warp and the golden gate, here or none */
static void side_describe(FILE *f) {
	static const char *const sides[] = { "none", "undernet", "secret", "back", "glitch", "crosstalk" };
	/* (the Undernet's detour: the exit pad's fork, docs/game/ways-on.md) */
	bool warp = fork_exit_side() == ALT_UNDERNET, gate = false;
	for (int i = 0; i < layer.nobj; ++i) gate |= layer.obj[i].type == OBJ_SECRET_GATE;
	fprintf(f, "sidelayer %s\ndarkwarp %s\ngoldgate %s\n", run.side_kind >= 0 && run.side_kind <= LAYER_CROSSTALK ? sides[run.side_kind] : "?",
		warp ? "here" : "none", gate ? "here" : "none");
}

void extras_describe(FILE *f) {
	side_describe(f);
	glitch_describe(f);
	echo_describe(f);
	patrol_describe(f);
	area_game_describe(f);
	crosstalk_describe(f);
	tourney_describe(f);
	relay_describe(f);
	battler_describe(f);
	dark_describe(f);
}
