/* Robot Control's fire in the director's hands (area_parts.h,
 * firestorm.h): a storm where MegaMan comes near a cube it hasn't been at
 * yet. It is as long a stop as a battle, and the walk to the next one
 * begins anew after it. */
#include "area_game_words.h"
#include "area_parts.h"
#include "cross_tricks.h"
#include "director_crew.h"
#include "director_state.h"
#include "firestorm.h"
#include "flags.h"
#include "talk.h"

static bool burning;   /* one was on in the last frame */

void area_storm_begin(void) {
	burning = false;
	firestorm_begin();
}

void area_storm_update(void) {
	bool on = firestorm_on();
	if (on) firestorm_update();
	else if (burning) director_crew_steps_reset();
	burning = on;
	area_embers_update();
	int i = on || !area_free() ? -1 : firestorm_near();
	if (i < 0) return;
	/* (he may have walked here under the map, and sees it come) */
	D.map_open = D.map_shown = false;
	/* (what he feels first, on an act's first layer: the floor does the rest) */
	if (!flag_get(FIRESTORM_SAID_FLAG) && talk_start(firestorm_words(run.layer_seed, cross_trick(GAME_FIRESTORM)), FACE_MEGAMAN)) {
		flag_set(FIRESTORM_SAID_FLAG);
		return;
	}
	firestorm_start(i);
}
