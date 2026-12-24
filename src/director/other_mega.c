/* other_mega.h. */
#include "other_mega.h"

#include <stdint.h>

#include "camp.h"
#include "director.h"
#include "other_words.h"
#include "run.h"
#include "save.h"

int director_dev_other;

enum { A_NAVI = 0x100 };   /* the first foe that is one (BN6_T1_NAME_ID) */

int other_home(void) { return director_dev_other ? director_dev_other : profile.other_home; }

bool other_waits(void) { return !other_home() && camp_story_on() && camp_story_told(CAMP_CALLING); }
bool other_voice(void) { return other_home() && camp_story_on(); }

void other_lent(int left, int sent) {
	profile.other_left = (uint16_t)left;
	profile.other_sent = (uint16_t)sent;
	profile_save();
}

void other_numbers(int *left, int *sent) {
	*left = profile.other_left;
	*sent = profile.other_sent;
}

bool other_called(void) { return profile.other_left != 0; }

/* (the profile saved with the run's record, director_end.c) */
void other_fell(bool to_him) { profile.other_dark = to_him; }
bool other_turned(void) { return profile.other_dark != 0; }

/* A run by its seed, never 0 */
static uint16_t this_run(void) { return (uint16_t)((run.seed ^ run.seed >> 16) | 1); }

void other_came(int how) {
	if (profile.other_home) return;
	profile.other_home = (uint8_t)how;
	profile.other_rang = this_run();
	if (profile_loss().foe >= A_NAVI) camp_story_note(NOTE_HAND);
	profile_save();
}

bool other_at_the_gate(void) { return other_home() && camp_story_on() && !camp_story_told(CAMP_HE_IS_HOME); }

const char *other_rings(void) {
	if (!other_home() || !camp_story_on() || !camp_story_told(CAMP_HE_IS_HOME) || profile.other_rang == this_run()) return NULL;
	return other_call_words(profile.other_calls, other_home() == OTHER_HELPED, camp_story_noted(NOTE_HAND));
}

void other_rang(void) {
	camp_story_visit();
	if (profile.other_calls < UINT8_MAX) ++profile.other_calls;
	profile.other_rang = this_run();
	profile_save();
}
