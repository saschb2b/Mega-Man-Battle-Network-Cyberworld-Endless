/* The other end of the line after a rebuild. */
#include "director_echo.h"

#include "director_state.h"
#include "group_arc.h"
#include "run.h"

void echo_arrival(int beat, const char *front, const char *ground) {
	if (beat == ARC_ALONE && run.depth > CYCLE_LAYERS * 2) {
		snprintf(D.beat, sizeof D.beat,
			"@L MegaMan!|@M Yeah,Lan?|@M Yeah,Lan?|@L ...It's him again!|"
			"@D Net V%d! He's after %s! That leaves you %s!|@L I'll try the Mystery Data again!",
			(run.depth - 1) / CYCLE_LAYERS + 1, ground, front);
	} else if (beat == ARC_ALONE) {
		snprintf(D.beat, sizeof D.beat,
			"@D Lan! The Net's rebuilt itself! It's Net V%d!|@L MegaMan!? How'd you get over there!?|"
			"@M Lan,I'm right here!|@D I can see both paths! He's after %s!|@D That leaves you %s!|"
			"@L My signal's in that Mystery Data!|@M Keep it safe,Lan! We can get through to him!",
			(run.depth - 1) / CYCLE_LAYERS + 1, ground, front);
	} else if (beat == ARC_PAIR) {
		if (D.echo.signal == ECHO_GROUND) snprintf(D.beat, sizeof D.beat, "@L He heard us!!|@M Here comes %s!", ground);
		else snprintf(D.beat, sizeof D.beat, "@M Lan,here comes %s!", front);
	} else if (run.depth == CYCLE_LAYERS + 3) {
		snprintf(D.beat, sizeof D.beat, "@M Lan...? Can you hear me...?|@L I hear you,MegaMan!|@M ...Lan,that wasn't me.");
	}
}

const char *echo_received(const char *front, const char *ground) {
	static char words[256];
	snprintf(words, sizeof words, "@L I got through!!|@M We've got %s,Lan!|@M Switch,and we'll face %s!",
		front, ground);
	return words;
}

const char *echo_question(void) { return "Ask him to switch?\n"; }

const char *echo_lost(void) { return "@L I lost him...|@M He's still going that way,Lan."; }
