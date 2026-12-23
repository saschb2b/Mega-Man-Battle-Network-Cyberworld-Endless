/* other_words.h. MegaMan twice, the same up to one evening: whoever was
 * down there says less, and has counted. */
#include "other_words.h"

#include <stddef.h>
#include <stdio.h>

const char *other_exit_words(bool freed) {
	if (freed) return "@E ...I can move again.|@M Are you OK!?|@E ...Did I hurt you?|@M Nah! ...Well,a little.|@L Come on! We're going home!";
	return "@E Lan! Over here!|@M ...He waited!|@L Come on! We're going home!";
}

const char *other_gate_words(bool freed, int left, int sent) {
	static char words[720];
	int k = snprintf(words, sizeof words, "@E ...It's just like I left it.|");
	if (freed) k += snprintf(words + k, sizeof words - (size_t)k, "@E You didn't send me any HP.|@L ...No.|@E ...I was so angry,Lan.|@E But you came back.|");
	else if (sent) k += snprintf(words + k, sizeof words - (size_t)k, "@E You had %d HP left.|@E You sent me %d.|@M ...You counted?|@E I counted.|", left, sent);
	snprintf(words + k, sizeof words - (size_t)k, "@E ...Lan? Which one of us is yours?|@L Him.|@M You didn't even look!|@L I don't have to!|"
		"@E ...Heh. That's Lan.|@E Go on,then. I'll wait here.|@L What!? You're BOTH coming up!|@M Lan,you've only got one PET!|@L I've got two hands!");
	return words;
}

/* The two of them part where MegaMan fell: one was brought home, and the
 * other got through it, or did not. What he did there he tells as a joke. */
static const char *that_battle(bool helped, bool hand) {
	static char words[240];
	const char *waved = hand ? "He raised his hand,so I waved back." : "It came right up,so I waved.";
	if (helped) snprintf(words, sizeof words, "@E I keep thinking about that battle.|@M The one you won? With MY HP?|@E %s|@E ...It hurt.", waved);
	else snprintf(words, sizeof words, "@M What's the last thing you remember?|@E %s|@E ...It hurt. And then?|@M ...Then I was home.|@E ...Oh.", waved);
	return words;
}

const char *other_call_words(int nth, bool helped, bool hand) {
	static const char *const calls[] = {
		"@L Dad! Mom says dinner's ready!|@D ...Five more minutes!|@E ...Five more minutes!|@M Lan... Now there are two of Dad.",
		"@E Lan? Don't laugh.|@E My battery's dead. I'm on the floor.|@L Didn't Dad notice!?|@E ...He said good morning.",
		"@E Lan. Did you do your homework?|@M I just asked him that!|@L Not BOTH of you!!",
		"@E Does he still talk in his sleep?|@M Every night.|@E ...What about?|@M Curry,mostly.|@L I'm right here,you know!",
		"@E ...It's quiet up here.|@L Is that bad?|@E Down there it never was.",
	};
	if (!nth && helped)
		return "@M Lan,your PET rang. Once.|@L Who was it?|@M ...Me.|@L Then call him back!|@E ...Lan? The coffee here's really bad.|"
			"@L Is that why you called?|@E ...Yeah.|@M He just wanted to hear you,Lan.";
	if (!nth)
		return "@M He hasn't called,Lan.|@L ...Then we'll call him!|@E ...Lan? Is something wrong?|@L Nope! How's the coffee?|"
			"@E ...Bad. Really bad.|@E ...Thanks for calling.";
	if (nth == 1) return that_battle(helped, hand);
	return nth > 1 && nth < 2 + (int)(sizeof calls / sizeof *calls) ? calls[nth - 2] : NULL;
}
