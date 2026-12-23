/* The other end of the line after a rebuild. In the story it is one
 * MegaMan who remembers (other_mega.h), until he is home. From then on
 * whoever calls down there says word for word what he did, a face of its
 * own over it, and he hears it up at the lab (docs/game/both-of-them.md). */
#include "director_echo.h"

#include <string.h>

#include "boss_stage.h"
#include "camp.h"
#include "cinema.h"
#include "director_state.h"
#include "gfx.h"
#include "group_arc.h"
#include "home_words.h"
#include "run.h"

static const char both[] = "@E ...Both of us?|@L Both of you!!";

/* Whether they know by now who that is (docs/game/unknown-caller.md), and
 * what they call it since */
static bool known(void) { return camp_story_told(CAMP_DOOR); }
static bool named(void) { return camp_story_noted(NOTE_NAMED); }

/* His words, out of the other mouth where it has them */
static const char *said_by(bool stranger, const char *words) {
	static char its[300];
	if (!stranger) return words;
	snprintf(its, sizeof its, "%s", words);
	for (char *p = its; (p = strstr(p, "@E")) != NULL; ++p) p[1] = 'V';
	return its;
}

const char *echo_core_call(void) {
	static char words[256];
	snprintf(words, sizeof words, "@D Lan! A signal from the core!|@L Ready,MegaMan?|@M Ready,Lan!|%s%s",
		!other_voice() ? "@E ...Ready,Lan!|@L Let's go home!|" : known() ? "@V ...Ready,Lan!|@E It wants to come,too.|@L Then let's go home!" : "@V ...Ready,Lan!|@E ...That wasn't me,Lan.|@L ...Let's go home!",
		other_voice() ? "" : both);
	return words;
}

/* What a rebuild plays back of the last call, and the two over it */
static const char *alone(const char *ground) {
	bool voice = other_voice(), again = run.depth > CYCLE_LAYERS * 2 || (voice && known());
	const char *who = again ? !voice ? "@E ...Which two,Lan?" : known() ? "@E It's playing me again." : "@E ...It's still copying me." :
		"@L ...I didn't say that.|@M ...Me neither.|@L That was us back home!|@M Lan,that Navi... It's me!";
	snprintf(D.beat, sizeof D.beat, "%s%s|@M %s's heading right for %s!|@M Hey! Watch out!!|%s%s", who, voice && !again ? "|@E ...And I'm up here." : "",
		voice ? "It" : "He", ground, again ? "" : voice ? "@L It can't hear us!|" : "@L He can't hear us!|",
		again ? "@L I'll try the Mystery Data again!" : "@L My signal's in that green Mystery Data!|@M Hang on! I'll protect it!");
	return !again ? home_rebuild_words : voice ? "@M Ready,Lan!|@V ...Ready,Lan!" : both;
}

/* Return the recorded part of the call. The rest happens here. */
const char *echo_arrival(int beat, const char *front, const char *ground) {
	bool voice = other_voice();
	if (beat == ARC_ALONE) return alone(ground);
	if (beat == ARC_PAIR) {
		char words[120];
		if (D.echo.signal == ECHO_GROUND) snprintf(words, sizeof words, "@E Leave %s to me!|@M OK! I've got %s!", front, ground);
		else if (D.echo.signal == ECHO_LOST) snprintf(words, sizeof words, "@M %s!?|@M That's what %s was trying to tell me!", front, voice ? "it" : "he");
		else snprintf(words, sizeof words, "@M Lan,here comes %s!", front);
		snprintf(D.beat, sizeof D.beat, "%s", said_by(voice, words));
	} else if (run.depth == ECHO_PROMISE) {
		/* (nobody down there was ever told where home is) */
		snprintf(D.beat, sizeof D.beat, "%s", voice && known() ? "@L Any time!" : voice ? "@E ...Don't answer it,Lan.|@L ...Where's home?|@V ......|@M It's gone,Lan." :
			"@L ...Yeah.|@L I'll come get you. I promise.");
		return voice ? "@V ...Lan?|@L ...Yeah?|@V When you jack out...|@V Can I go home,too?" :
			"@E ...Lan?|@L Yeah?|@E When you jack out...|@E Can I go home,too?";
	}
	return NULL;
}

const char *echo_received(const char *front, const char *ground) {
	static char words[480];
	char split[280];
	bool voice = other_voice();
	if (run.depth > CYCLE_LAYERS + 1) {
		snprintf(split, sizeof split, "@E I hear you,Lan! I'll get %s!|@M Then %s is mine!", front, ground);
		snprintf(words, sizeof words, "%s", said_by(voice, split));
		return words;
	}
	const char *reply = voice && known() ? rescue_saved() ? "@V ...It's you!|@V You're the one who sent me that HP!|@E It never forgets,Lan."
			: "@V Ready,Lan!|@L How long have you been waiting!?|@V ...Since you went home."
		: rescue_saved() ? voice ? "@V ...It's you!|@V You're the one who sent me that HP!|@E ...That's my voice,Lan."
			: "@E ...It's you!|@E You're the one who sent me that HP!"
		: voice ? "@V Ready,Lan!|@E ...That's my voice,Lan.|@L How long have you been waiting!?|@V ...Since you went home."
			: "@E Ready,Lan!|@L How long have you been waiting!?|@E ...Since you went home.";
	snprintf(split, sizeof split, "@M Watch out!!|@E Watch out!!|@M ...You're copying me!|"
		"@E No! I can see %s on YOUR path!|@M ...You were warning me?|"
		"@E Well,you warned me!|@M ...Heh. Let's split up!|@M I'll stop %s for you!", front, ground);
	snprintf(words, sizeof words, "%s|%s", reply, said_by(voice, split));
	return words;
}

const char *echo_lost(void) {
	if (other_voice() && known()) return named() ? "@V ...Watch ou...|@M Huh...?|@M ...Unknown saw something,Lan." : "@V ...Watch ou...|@M Huh...?|@M ...It saw something,Lan.";
	return other_voice() ? "@V ...Watch ou...|@M Huh...?|@M What'd it see,Lan?" : "@E ...Watch ou...|@M Huh...?|@M What'd he see,Lan?";
}

/* The first call tells them what it is, and where. Later they know him,
 * and where MegaMan fell to him last time, he is what he calls out
 * against. With him at the lab it is the same call again, and Lan's to
 * answer. */
const char *rescue_offer(const char *foe, int hp) {
	static char words[560];
	char warning[80];
	if (other_waits() && other_turned())
		return "@E ...Lan? I can't stop it!|@M You! You're the one who beat us!|@E My arm... It's moving by itself!|@M Quick! Send him some of my HP!";
	if (hp) snprintf(warning, sizeof warning, "@E Lan! I've only got %d HP left!", hp);
	else snprintf(warning, sizeof warning, "@E Lan! I can't take another hit!");
	const char *reply = other_voice() && known() ? "@M I'm not THAT dramatic!" : other_voice() ? camp_story_voice() ? "@M It says UNKNOWN again...|@E ...Still not me." : "@L It's him!|@E ...Lan? I'm at the lab.|@L Then who's calling!?|@M ...It just says UNKNOWN."
		: other_waits() && other_called() ? "@M It's him again,Lan!|@M Quick! Send him some of my HP!"
		: "@M ...Lan,I remember this battle.|@M This is where we lost.|"
			"@L The Net copied that battle!?|@M Wait! He hasn't taken that last hit yet!|@M Quick! Send him some of my HP!";
	char call[160];
	snprintf(call, sizeof call, "%s%s%s%s", foe[0] ? "@E Here comes " : "", foe, foe[0] ? "!!|" : "", warning);
	snprintf(words, sizeof words, "%s%s|%s", other_voice() && named() ? "@M Lan! It says UNKNOWN!|@L Pick up,pick up!|" : "", said_by(other_voice(), call), reply);
	return words;
}

const char *rescue_question(int hp, int amount) {
	static char words[72];
	snprintf(words, sizeof words, "Send %s %d HP?\n%d HP to %d HP\n", other_voice() ? "it" : "him", amount, hp, hp - amount);
	return words;
}

const char *rescue_response(int call, int loan, int gift) {
	static char words[160];
	bool voice = D.echo.stranger;
	if (voice && known() && call == CALL_BREAK) return "@V ...Lan? Can you hear me?|@E ...I said that,too.|@L Its data's breaking up!|@M ...It's going back down.";
	if (voice && known() && call == CALL_SEND) return named() ? "@V ...Huh? I'm still here!|@V Lan! We did it!!|@L You did it,Unknown!" : "@V ...Huh? I'm still here!|@V Lan! We did it!!|@L You did it!";
	if (call == CALL_BREAK) return voice ? "@V ...Lan? Can you hear me?|@E ...I said that,too.|@L Its data's breaking up!|@M The core's pulling it in!" :
		"@E ...Lan? Can you hear me?|@M ...No!!|@L His data's breaking up!|@M The core's pulling him in!";
	if (call == CALL_SEND) return voice ? "@V ...Huh? I'm still here!|@V Lan! We did it!!|@L Who ARE you!?|@V ......" :
		other_waits() ? "@E ...Huh? I'm still here!|@E Lan! We did it!!|@L Wait for us at the exit!|@L We're taking you home!" :
		"@E ...Huh? I'm still here!|@E Lan! We did it!!|@M ...Go on! Keep going!";
	if (call == CALL_STEP) return voice ? "@V Lan! There's more Net up ahead!|@M ...It made it!" : "@E Lan! There's more Net up ahead!|@M ...He made it!";
	snprintf(words, sizeof words, voice ? "@V ...My turn!|@M %d HP!? I only sent you %d!|@V Heh! I've gotten stronger,too!|@E ...It learns fast." :
		"@E ...My turn!|@M %d HP!? I only sent you %d!|@E Heh! I've gotten stronger,too!|@E ...You got me this far.", gift, loan);
	return words;
}

void ambush_title(int depth) {
	char top[40];
	snprintf(top, sizeof top, "Signal from Layer %d", depth);
	cinema_title(top, "DarkMegaMan", D.echo.stranger ? known() ? "Just saying hello" : "But he's home..." : "Not quite himself", rgba(202, 105, 255, 255), 128, true);
}

const char *ambush_words(bool final, const char *host) {
	bool voice = D.echo.stranger;
	if (voice && known()) return final ? "@V ...Lan?|@L Loud and clear!|@V ...You heard me this time." : "@V ...Lan? Can you hear me?|@M It's waving again,Lan!|@V It's my turn to go home.";
	if (final) return voice ? "@V ...Lan?|@L ...Who are you?|@V ...You heard me this time." : "@E ...Lan?|@L I'm right here,MegaMan!|@E ...You heard me this time.";
	/* (it never says a word it has not heard, and got no body from anyone) */
	if (voice) return "@V ...Lan? Can you hear me?|@M You're not him!|@V ...Lan?|@M Stay away from Lan!|@V It's my turn to go home.";
	static char words[320];
	snprintf(words, sizeof words, "@E ...Lan? Can you hear me?|@M You...! I saw you get deleted!|@E ...I was gone. Then I wasn't.|%s%s%s@E It's my turn to go home.",
		host ? "@M ...In " : "", host ? host : "", host ? "'s place!?|" : "");
	return words;
}
