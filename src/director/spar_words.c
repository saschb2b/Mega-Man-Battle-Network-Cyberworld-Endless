/* The sparring HeelNavi's words (spar_words.h): tough, a cackle, a box a
 * beat. The series are named by the Battlers' colours, as a run meets
 * them on the net. */
#include "spar_words.h"

#include <stdio.h>

#include "bn6.h"
#include "script_kit.h"
#include "spar_state.h"

int ta_spar(TextArchive *t, int flag, bool first) {
	int i = ta_script(t);
	bool open = true;
	ta_pages(t, first ? "Heh heh... A BtlrCard,huh?|I used to sell those.|Now I spar. No zenny,no prizes." : "Heh heh... Back to practice?",
		FACE_HEEL, &open);
	ta_flag_set(t, flag);
	ta_end(t);
	return i;
}

const char *spar_says(int say, int round, int rounds) {
	static char s[96];
	switch (say) {
	case SPAR_SAY_WON: snprintf(s, sizeof s, "Heh! Not bad,kid!|Round %d's up next.", round + 1); break;
	case SPAR_SAY_SERIES: snprintf(s, sizeof s, "Whoa! All %d rounds!?|Now go win it for zenny!", rounds); break;
	case SPAR_SAY_LOST: snprintf(s, sizeof s, "Heh heh heh! My viruses win!|Try another team!"); break;
	case SPAR_SAY_DRAW: snprintf(s, sizeof s, "Time up! A draw!|A real Battler keeps the pot!"); break;
	default: snprintf(s, sizeof s, "Heh heh... Pick one!|No zenny,no prizes."); break;
	}
	return s;
}

const char *spar_title(void) { return "VIRUS BATTLER"; }

const char *spar_label(void) { return "HEELNAVI"; }

const char *spar_page(int k, int rounds) {
	static const char *const colour[BN6_VB_BATTLERS] = { "Red", "Blue", "Orange", "Yellow", "Gold" };
	static char s[40];
	snprintf(s, sizeof s, "%s Battler,%d rounds", colour[k >= 0 && k < BN6_VB_BATTLERS ? k : 0], rounds);
	return s;
}

const char *spar_mark(int result) {
	return result == BN6_RESULT_WON ? "WON" : result == BN6_RESULT_LOST ? "LOST" : result == BN6_RESULT_DRAW ? "DRAW" : "";
}
