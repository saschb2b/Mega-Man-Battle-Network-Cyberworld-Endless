/* The other end of the line after a rebuild. */
#include "director_echo.h"

#include "director_state.h"
#include "group_arc.h"
#include "home_words.h"
#include "run.h"

static const char both[] = "@M ...Both of us?|@L Both of you!!";

const char *echo_core_call(void) {
	static char words[256];
	snprintf(words, sizeof words, "@D Lan! A signal from the core!|@L Ready,MegaMan?|"
		"@M Ready,Lan!|@M ...Ready,Lan!|@L Let's go home!|%s", both);
	return words;
}

/* Return the part heard over the other line. Everything after it is
 * live, including anything the area adds to the end of the call. */
const char *echo_arrival(int beat, const char *front, const char *ground) {
	if (beat == ARC_ALONE) {
		bool again = run.depth > CYCLE_LAYERS * 2;
		snprintf(D.beat, sizeof D.beat,
			"%s|@D He's after %s! That leaves you %s!|%s",
			again ? "@M ...Which two,Lan?" : "@L ...I didn't say that.|@M ...Me neither.|@L That was us back home!|@L W-Wait! Another MegaMan!?",
			ground, front, again ? "@L I'll try the Mystery Data again!" :
			"@M Lan! Your voice is in that green Mystery Data!|@L Don't let it break!");
		return again ? both : home_rebuild_words;
	}
	if (beat == ARC_PAIR) {
		if (D.echo.signal == ECHO_GROUND) snprintf(D.beat, sizeof D.beat, "@L He heard us!!|@M Here comes %s!", ground);
		else snprintf(D.beat, sizeof D.beat, "@M Lan,here comes %s!", front);
	} else if (run.depth == CYCLE_LAYERS + 3) {
		snprintf(D.beat, sizeof D.beat, "@L ...Yeah.|@L I'll come get you. I promise.");
		return "@M ...Lan?|@L Yeah?|@M When you jack out...|@M Can I go home,too?";
	}
	return NULL;
}

const char *echo_received(const char *front, const char *ground) {
	static char words[256];
	const char *reply = run.depth == CYCLE_LAYERS + 1
		? "@M Ready,Lan!|@L How long have you been waiting!?|@M ...Since you went home."
		: "@M I hear you,Lan!";
	snprintf(words, sizeof words, "%s|@M We've got %s,Lan!|@M Switch,and we'll face %s!",
		reply, front, ground);
	return words;
}

const char *echo_question(void) { return "Ask him to switch?\n"; }

const char *echo_lost(void) { return "@M ...Ready,La...|@L MegaMan!?|@M I'm here,Lan..."; }
