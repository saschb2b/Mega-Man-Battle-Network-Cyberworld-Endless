/* The story's calls between two dives (docs/game/unknown-caller.md): each
 * once a profile, at Lan's HP, as MegaMan is on his way back into the Net.
 * What is said is call_words.c's. */
#include "director_home.h"

#include <stddef.h>

#include "bn6_expression.h"
#include "bn6_fields.h"
#include "call_words.h"
#include "director_save.h"
#include "director_state.h"
#include "gamecall.h"
#include "lanhp.h"
#include "talk.h"

enum { ON_HIS_WAY = 24 };   /* world units from the pink pad: three of its tiles */

/* The call that is due, and what the profile notes once it is made */
static const char *due(int *note) {
	bool gift = camp_story_noted(NOTE_GIFT);
	if (camp_story_noted(NOTE_THANKED) || !(gift || camp_story_noted(NOTE_PATCHED))) return NULL;
	*note = NOTE_THANKED;
	return call_thanks_words(gift);
}

void home_calls_frame(void) {
	if (!home_in_hp() || !D.home || !D.home_saved || D.home_back || !camp_story_on() || !talk_due_now()) return;
	int note = 0;
	const char *words = due(&note);
	if (!words || lanhp_portal_near(bn6_player_x(), bn6_player_y(), ON_HIS_WAY) != 0) return;
	if (!talk_start(words, FACE_MEGAMAN)) return;
	game_call_then_update(BN6_PLAY_SOUND, BN6_SOUND_MAIL, 0);
	camp_story_note(note);
}
