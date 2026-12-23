/* The Undernet's lookouts in the director's hands (area_parts.h,
 * lookouts.h): when one may see MegaMan, and the battle his look or
 * MegaMan's touch begins. */
#include "area_game_words.h"
#include "area_parts.h"
#include "bn6.h"
#include "bn6_panels.h"
#include "bn6_pet.h"
#include "director_hold.h"
#include "director_state.h"
#include "emu.h"
#include "flags.h"
#include "liberation_field.h"
#include "lookouts.h"
#include "talk.h"

/* On even ground where he saw MegaMan first, with a column of theirs where
 * MegaMan got to him unseen (BN5's fields, liberation_field.h) */
static void lookout_fight(bool jumped) {
	Encounter e = D.rolled[emu_encounter_slot()];
	if (jumped) lib_field_apply(&e, BN6_SIDES_WIDE);
	lookouts_over();
	area_battle(&e, jumped ? "ambush" : "lookout");
}

static bool sneaking(void) { return emu_read32(emu_read32(BN6_TOOLKIT + BN6_TOOLKIT_STEPS) + BN6_STEPS_SNEAK) != 0; }

void area_lookouts_update(void) {
	bool touched;
	if (sneaking() || !area_free()) lookouts_blind();
	if (!lookouts_call(&touched) || !hold_save_ok()) return;
	/* (the first on a layer has something to say; after him the mark over
	 * a lookout says it) */
	if (!touched && !flag_get(LOOKOUT_SHOUT_FLAG) && talk_start(lookout_shout(run.layer_seed), FACE_HEEL)) {
		flag_set(LOOKOUT_SHOUT_FLAG);
		return;
	}
	lookout_fight(touched);
}
