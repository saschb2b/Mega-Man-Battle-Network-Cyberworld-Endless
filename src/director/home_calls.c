/* The story's calls between two dives (docs/game/unknown-caller.md): each
 * once a profile, at Lan's HP, as MegaMan is on his way back into the Net; the
 * one about what stood at the lab's door as soon as they are home after that.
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

enum { ON_HIS_WAY = 24, A_BEAT = 45 };   /* world units from the pink pad: three of its tiles; and frames till the one that does not wait for that */

/* The call that is due, and what the profile notes once it is made */
static const char *due(int *note) {
	if (camp_story_told(CAMP_DOOR) && !camp_story_noted(NOTE_SITTER)) {
		*note = NOTE_SITTER;
		return call_sitter_words();
	}
	bool gift = camp_story_noted(NOTE_GIFT);
	if (camp_story_noted(NOTE_THANKED) || !(gift || camp_story_noted(NOTE_PATCHED))) return NULL;
	*note = NOTE_THANKED;
	return call_thanks_words(gift);
}

void home_calls_frame(void) {
	static int quiet;
	if (!home_in_hp() || !D.home || !D.home_saved || D.home_back || !camp_story_on() || !talk_due_now()) { quiet = 0; return; }
	int note = 0;
	const char *words = due(&note);
	if (!words || (note == NOTE_SITTER ? ++quiet < A_BEAT : lanhp_portal_near(bn6_player_x(), bn6_player_y(), ON_HIS_WAY) != 0)) return;
	if (!talk_start(words, FACE_MEGAMAN)) return;
	/* (and nobody else rings on this visit) */
	if (note == NOTE_SITTER) camp_story_visit();
	game_call_then_update(BN6_PLAY_SOUND, BN6_SOUND_MAIL, 0);
	camp_story_note(note);
}
