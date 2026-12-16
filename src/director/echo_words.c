/* The other end of the line after a rebuild. */
#include "director_echo.h"

#include "boss_stage.h"
#include "cinema.h"
#include "director_state.h"
#include "gfx.h"
#include "group_arc.h"
#include "home_words.h"
#include "run.h"

static const char both[] = "@E ...Both of us?|@L Both of you!!";

const char *echo_core_call(void) {
	static char words[256];
	snprintf(words, sizeof words, "@D Lan! A signal from the core!|@L Ready,MegaMan?|"
		"@M Ready,Lan!|@E ...Ready,Lan!|@L Let's go home!|%s", both);
	return words;
}

/* Return the recorded part of the call. The rest happens here. */
const char *echo_arrival(int beat, const char *front, const char *ground) {
	if (beat == ARC_ALONE) {
		bool again = run.depth > CYCLE_LAYERS * 2;
		snprintf(D.beat, sizeof D.beat,
			"%s|@M He's heading right for %s!|@M Hey! Watch out!!|%s",
			again ? "@E ...Which two,Lan?" :
			"@L ...I didn't say that.|@M ...Me neither.|@L That was us back home!|@M Lan,that Navi... It's me!",
			ground, again ? "@L I'll try the Mystery Data again!" :
			"@L He can't hear us!|@L My signal's in that green Mystery Data!|@M Hang on! I'll protect it!");
		return again ? both : home_rebuild_words;
	}
	if (beat == ARC_PAIR) {
		if (D.echo.signal == ECHO_GROUND)
			snprintf(D.beat, sizeof D.beat, "@E Leave %s to me!|@M OK! I've got %s!", front, ground);
		else if (D.echo.signal == ECHO_LOST)
			snprintf(D.beat, sizeof D.beat, "@M %s!?|@M That's what he was trying to tell me!", front);
		else snprintf(D.beat, sizeof D.beat, "@M Lan,here comes %s!", front);
	} else if (run.depth == CYCLE_LAYERS + 3) {
		snprintf(D.beat, sizeof D.beat, "@L ...Yeah.|@L I'll come get you. I promise.");
		return "@E ...Lan?|@L Yeah?|@E When you jack out...|@E Can I go home,too?";
	}
	return NULL;
}

const char *echo_received(const char *front, const char *ground) {
	static char words[400];
	if (run.depth > CYCLE_LAYERS + 1)
		snprintf(words, sizeof words, "@E I hear you,Lan! I'll get %s!|@M Then %s is mine!", front, ground);
	else {
		const char *reply = rescue_saved()
			? "@E ...It's you!|@E You're the one who sent me that HP!"
			: "@E Ready,Lan!|@L How long have you been waiting!?|@E ...Since you went home.";
		snprintf(words, sizeof words,
			"%s|@M Watch out!!|@E Watch out!!|@M ...You're copying me!|"
			"@E No! I can see %s on YOUR path!|@M ...You were warning me?|"
			"@E Well,you warned me!|@M ...Heh. Let's split up!|@M I'll stop %s for you!", reply, front, ground);
	}
	return words;
}

const char *echo_lost(void) { return "@E ...Watch ou...|@M Huh...?|@M What'd he see,Lan?"; }

const char *rescue_offer(const char *foe, int hp) {
	static char words[384];
	char warning[80];
	if (hp) snprintf(warning, sizeof warning, "@E Lan! I've only got %d HP left!", hp);
	else snprintf(warning, sizeof warning, "@E Lan! I can't take another hit!");
	snprintf(words, sizeof words,
		"%s%s%s%s|@M ...Lan,I remember this battle.|@M This is where we lost.|"
		"@L The Net copied that battle!?|@M Wait! He hasn't taken that last hit yet!|"
		"@M Quick! Send him some of my HP!",
		foe[0] ? "@E Here comes " : "", foe, foe[0] ? "!!|" : "", warning);
	return words;
}

const char *rescue_question(int hp, int amount) {
	static char words[72];
	snprintf(words, sizeof words, "Send him %d HP?\n%d HP to %d HP\n", amount, hp, hp - amount);
	return words;
}

const char *rescue_response(int call, int loan, int gift) {
	static char words[144];
	if (call == CALL_BREAK) return "@E ...Lan? Can you hear me?|@M ...No!!|@L His data's breaking up!|@M The core's pulling him in!";
	if (call == CALL_SEND) return "@E ...Huh? I'm still here!|@E Lan! We did it!!|@M ...Go on! Keep going!";
	if (call == CALL_STEP) return "@E Lan! There's more Net up ahead!|@M ...He made it!";
	snprintf(words, sizeof words, "@E ...My turn!|@M %d HP!? I only sent you %d!|"
		"@E Heh! I've gotten stronger,too!|@E ...You got me this far.", gift, loan);
	return words;
}

void ambush_title(int depth) {
	char top[40];
	snprintf(top, sizeof top, "Signal from Layer %d", depth);
	cinema_title(top, "DarkMegaMan", "Taken by the core", rgba(202, 105, 255, 255), 128, true);
}

const char *ambush_words(bool final, const char *host) {
	if (final) return "@E ...Lan?|@L I'm right here,MegaMan!|@E ...You heard me this time.";
	static char words[320];
	snprintf(words, sizeof words,
		"@E ...Lan? Can you hear me?|@M You...! I saw you get deleted!|"
		"@E The core kept what was left of me.|@M ...It sent you back?|"
		"%s%s%s@E It's my turn to go home.",
		host ? "@E It gave me " : "", host ? host : "", host ? "'s body,too!|" : "");
	return words;
}
