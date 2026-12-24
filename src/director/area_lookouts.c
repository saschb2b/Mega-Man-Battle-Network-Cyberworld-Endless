/* The Undernet's lookouts in the director's hands (area_parts.h,
 * lookouts.h): when one may see MegaMan, and the battle his look or
 * MegaMan's touch begins. Sky's Navis on their rounds begin theirs the
 * same way (area_blackout.c). */
#include "area_game_words.h"
#include "area_parts.h"
#include "bn6_fields.h"
#include "bn6_panels.h"
#include "director_hold.h"
#include "director_state.h"
#include "emu.h"
#include "flags.h"
#include "liberation_field.h"
#include "lookouts.h"
#include "talk.h"

bool area_shout(int flag) {
	if (flag_get(flag) || !talk_start(lookout_shout(run.layer_seed), FACE_HEEL)) return false;
	flag_set(flag);
	return true;
}

void area_meeting(bool jumped, const char *seen) {
	Encounter e = D.rolled[emu_encounter_slot()];
	if (jumped) lib_field_apply(&e, BN6_SIDES_WIDE);
	area_battle(&e, jumped ? "ambush" : seen);
}

void area_lookouts_update(void) {
	bool touched;
	if (bn6_sneaking() || !area_free()) lookouts_blind();
	if (!lookouts_call(&touched) || !hold_save_ok()) return;
	if (!touched && area_shout(LOOKOUT_SHOUT_FLAG)) return;
	lookouts_over();
	area_meeting(touched, "lookout");
}
