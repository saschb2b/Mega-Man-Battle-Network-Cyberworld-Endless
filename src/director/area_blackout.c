/* Sky's rounds and its dark in the director's hands (area_parts.h,
 * blackout.h): the power that goes out as MegaMan can first walk, what is
 * said of it, and the battle a HeelNavi on his round begins, which in the
 * dark costs MegaMan some of his light. */
#include "area_game_words.h"
#include "area_parts.h"
#include "audio.h"
#include "blackout.h"
#include "bn6_field_games.h"
#include "cross_tricks.h"
#include "director_hold.h"
#include "director_state.h"
#include "flags.h"
#include "net_games.h"
#include "rom.h"
#include "talk.h"

#define WORDS_AFTER 70   /* frames from the power's change to what is said of it */

/* The switch's click at each turn the light takes as the power goes or
 * comes, and then a word about it, once a layer */
static void power_update(void) {
	int since = area_dark_since();
	if (since < WORDS_AFTER) {
		if (area_dark_turns(since)) audio_sfx_from(SLOT_BN6, BN6_SWITCH_SOUND);
		return;
	}
	bool back = blackout_power() == BLACKOUT_BACK;
	int said = back ? BLACKOUT_THANKS_FLAG : BLACKOUT_SAID_FLAG;
	if (blackout_power() == BLACKOUT_ON || flag_get(said) || !area_free()) return;
	if (talk_start(back ? power_back_words(run.layer_seed) : power_out_words(run.layer_seed, cross_trick(GAME_BLACKOUT)), FACE_MEGAMAN)) flag_set(said);
}

void area_blackout_update(void) {
	blackout_update();
	blackout_hold(!area_free());
	if (blackout_due() && area_free()) blackout_out();
	power_update();
	bool behind;
	if (!blackout_met(&behind) || !hold_save_ok()) return;
	if (!behind && area_shout(BLACKOUT_SHOUT_FLAG)) return;
	blackout_over();
	if (!behind && blackout_dark()) blackout_dim();
	area_meeting(behind, "patrol");
}
