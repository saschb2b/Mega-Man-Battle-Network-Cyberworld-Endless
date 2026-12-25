/* director_home.h's bed: a nap in the middle of a run's day, asked for
 * where BN6 has MegaMan say that it's too early to sleep. It costs nothing
 * and changes nothing: the hours go by the acts (home_hour). */
#include "director_home.h"

#include "bn6_fields.h"
#include "bn6_map.h"
#include "camp.h"
#include "dream_words.h"
#include "emu.h"
#include "flags.h"
#include "home_places.h"
#include "talk.h"

#define NAP_FLAG 0x1470   /* Yes to it: read as the box closes, and cleared */

static bool asked;

bool home_bed_check(void) {
	if (!camp_story_dreams() || !home_places_bed(emu_read8(BN6_MAP_GROUP), emu_read8(BN6_MAP_NUMBER), bn6_player_x(), bn6_player_y(),
		emu_read8(BN6_PLAYER_FACING) & 7)) return false;
	/* (on the story's first morning, and the one it has stopped on, he has been out of it for a minute) */
	if (camp_morning()) return talk_start(bed_just_up, FACE_MEGAMAN);
	flag_clear(NAP_FLAG);
	return asked = talk_ask(bed_words(home_hour()), FACE_MEGAMAN, bed_question, NAP_FLAG);
}

bool home_bed_frame(void) {
	if (!asked || talk_busy()) return false;
	asked = false;
	if (!flag_get(NAP_FLAG)) return false;
	flag_clear(NAP_FLAG);
	camp_nap();
	return true;
}
