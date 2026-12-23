/* call_words.h. Nobody says what is going on here either: his father
 * stops for a moment, and then he is kind. */
#include "call_words.h"

#include <stdio.h>

const char *call_thanks_words(bool gift) {
	return gift ? "@L Thanks for the Mr.Prog,Dad!|@D+ The Archiver? Sure!|@L No,the one with the GIFT! On layer 1!|@D? ......|@D+ ...You're welcome."
		: "@L Thanks for the Mr.Prog,Dad!|@D+ The Archiver? Sure!|@L No,the one who patched us up!|@D? ......|@D+ ...You're welcome.";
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

/* (camp_words.c's SAY_NOT_MY_LOG: the sunny ones on top) */
const char *bottom_page_words(bool beast) {
	return beast ? "@M The bottom again,Lan...|@B GRRRRR...|@L Why's the beast always at the bottom?|@E It puts the nice ones first.|@M ...And that's where I keep it."
		: "@M Lan... The Nest again.|@B Grrrr...|@L What growls down there?|@M ...The page I keep at the bottom.";
}
