/* call_words.h. Nobody says what is going on here either: his father
 * stops for a moment, and then he is kind. */
#include "call_words.h"

#include <stdio.h>

const char *call_thanks_words(bool gift) {
	return gift ? "@L Thanks for the Mr.Prog,Dad!|@D+ The Archiver? Sure!|@L No,the one with the GIFT! On layer 1!|@D? ......|@D+ ...You're welcome."
		: "@L Thanks for the Mr.Prog,Dad!|@D+ The Archiver? Sure!|@L No,the one who patched us up!|@D? ......|@D+ ...You're welcome.";
}

const char *call_sitter_words(void) {
	return "@M Dad got me a BABYSITTER!?|@L We're in SIXTH GRADE!!|@D+ ...It was just for one night.|@E It's leaving the Net up. For you.";
}

const char *call_name_words(void) {
	return "@L So what do we call it?|@E Dad never got that far.|@L What's it say on the screen?|@E ...UNKNOWN.|@L Then that's it! Hi,Unknown!|@M Lan,that's not a NAME!|@L It is now!";
}

/* (camp_words.c's SAY_REMEMBERS: "Then I was falling. For a long time.") */
const char *call_caught_words(void) {
	return "@E It drew another one. Me,falling.|@M From that night?|@E There's a floor under me. And one under that.|@E ...It wasn't after me. It was CATCHING me.";
}

const char *call_tomorrow_words(bool first) {
	return first ? "@M See you tomorrow,Unknown!|@V See you tomorrow!" : "@V See you tomorrow!|@M See you tomorrow!";
}

const char *call_your_dad_words(bool again, bool bass) {
	static char w[240];
	snprintf(w, sizeof w, "@V Lan! Wake up! It's your dad!|@L I'M UP!! ...Huh?|%s%s",
		again ? "@M It says UNKNOWN again...|@E ...Still not me." : "@M ...I didn't say that.|@E Me neither. I'm at the lab.|@L Then who's calling!?|@M ...It just says UNKNOWN.",
		bass ? "|@M ...Bass never sounds that happy." : "");
	return w;
}

const char *call_dinner_words(void) {
	return "@V Hi,Dad! Your dinner's getting cold!|@M That's what I said on the phone!|@L Why's it telling US that?|@E ...It's not talking to us.";
}

const char *caller_there_words(int depth) {
	static char w[80];
	snprintf(w, sizeof w, "@M This is layer %d,Lan.|@L ...Is it there?|@M ...I can't see anyone.", depth);
	return w;
}

const char *caller_meets_words(const char *whose, bool again) {
	static char w[180];
	if (again) snprintf(w, sizeof w, "@V Don't scare me like that!|@M ...It sounds glad,Lan.|@M It's raising its hand! Look out!!");
	else snprintf(w, sizeof w, "@M %s!? ...No. That's somebody else.|@V ...Lan? Can you hear me?|@L ...Yeah. We hear you.|@M It's raising its hand! Look out!!", whose);
	return w;
}

/* (its first two boxes are the first of the game: camp_words.c) */
const char *caller_tells_words(int part, bool gift) {
	if (!part) return "@V Go home,Doctor! You promised your boys breakfast.|@V ...Five more minutes.";
	if (part == 1) return gift ? "@F ...That's US,Doctor. BEFORE it came.|@L It TOLD us,Dad! On layer ONE! \"DR.HIKARI SENT ME!\"|@D~ ...I did."
		: "@F ...That's US,Doctor. BEFORE it came.|@L It TOLD us,Dad! \"DR.HIKARI SENT ME!\"|@D~ ...I did.";
	return "@L ...It's waiting for you,Dad.|@D? ...How do you know?|@L ...I do that,too.";
}

const char *call_us_words(void) { return "@M ...It said \"us\",Lan.|@L Us WHO?|@M ...I don't know."; }

const char *call_not_that_words(void) { return "@E Lan? Not that one.|@L Why? What's in there?|@E ...I always walked around it."; }

const char *call_somewhere_words(void) {
	return "@C Lan. You went in there?|@L What IS that thing,Chaud!?|@C What you delete has to go somewhere.|"
		"@M But those Navis are all back the next day!|@C ...Then who's in there?";
}

/* (camp_words.c's SAY_NOT_MY_LOG: the sunny ones on top) */
const char *bottom_page_words(bool beast) {
	return beast ? "@M The bottom again,Lan...|@B GRRRRR...|@L Why's the beast always at the bottom?|@E It puts the nice ones first.|@M ...And that's where I keep it."
		: "@M Lan... The Nest again.|@B Grrrr...|@L What growls down there?|@M ...The page I keep at the bottom.";
}
