/* fork_words.h. MegaMan's read of the next layer at a fork, as BN6's
 * MegaMan reads a signal ("A strong Navi's signal..."): what he senses, never
 * a place he has not seen (docs/voice/rules.md; Hades' doors, which show the
 * kind of reward behind them). He says it straight, the call alone: the
 * ROUTE panel's row names where the way leads (docs/game/ways-on.md), and
 * an opener before the call ("Where this pad leads...", "Out there...")
 * was no way he talks (the owner, 29 November 2026: docs/voice/rules.md,
 * Directions from the owner). */
#include "fork_words.h"

#include <stdio.h>

#include "cross_tricks.h"
#include "net.h"
#include "net_games.h"

/* At home the area and guardian already have a box each. Leave room
 * for one more sound. At the exit, let him pick out two. */
#define EXIT_ALONE (HOLDS_GUARDIAN | HOLDS_DEALER)
/* (`mine`: how he starts where a Cross of his has a trick for the area's game) */
static const struct { unsigned holds; const char *line, *mine; int game; } calls[] = {
	{ HOLDS_GUARDIAN, "Whoa! What a strong Navi signal!" },
	{ HOLDS_TOURNEY, "Lan,hear that crowd cheering!?" },
	{ HOLDS_RELAY, "Hey! Is that Dad's relay?" },
	{ HOLDS_SERVER, "That signal's from a virus!?" },
	{ HOLDS_LOOKOUTS, "Lan... I feel eyes on us!", "Eyes on us...", GAME_LOOKOUTS },
	{ HOLDS_KITCHEN, "Sniff,sniff... Fresh veggies!?", "Fresh veggies!", GAME_KITCHEN },
	{ HOLDS_FIRE, "Ouch! This pad's hot,Lan!", "This pad's hot!", GAME_FIRESTORM },
	{ HOLDS_BLACKOUT, "It's pitch-black in there,Lan!", "It's pitch-black!", GAME_BLACKOUT },
	{ HOLDS_PATROLS, "Footsteps... There's a patrol!" },
	{ HOLDS_SPIRITS, "Brr... I feel something evil,Lan!" },
	{ HOLDS_PROGRAMS, "Huh? Programs for sale?" },
	{ HOLDS_TRADER, "Ka-chunk! A Chip Trader?" },
	{ HOLDS_BUGTRADER, "Who's asking for BugFrags?" },
	{ HOLDS_DEALER, "Is that a Net Dealer I hear?" },
};

const char *fork_words(unsigned holds, bool dark, int where) {
	static char words[200];
	bool pad = where == FORK_PAD;
	if (dark) return pad ? "@M Lan!? It just went dark!|@M This feeling... Nebula!?" : NULL;
	int k = 0, left = pad ? 2 : 1;
	for (size_t i = 0; i < sizeof calls / sizeof *calls && left; ++i) {
		if (!(holds & calls[i].holds) || (!pad && (calls[i].holds & EXIT_ALONE))) continue;
		const char *cross = cross_trick(calls[i].game), *next = k ? "|" : "";
		k += cross ? snprintf(words + k, sizeof words - (size_t)k, "%s@M %s %s time!", next, calls[i].mine, cross) :
			snprintf(words + k, sizeof words - (size_t)k, "%s@M %s", next, calls[i].line);
		--left;
	}
	if (k) return words;
	return pad ? "@M It's quiet,Lan." : NULL;
}

const char *fork_train_words(void) {
	static char words[120];
	const char *cross = cross_trick(TRICK_TRAIN);
	if (!cross) return "@M That whistle... ChargeMan's train!|@M Wait,we get to drive it!?";
	snprintf(words, sizeof words, "@M ChargeMan's train! %s time!", cross);
	return words;
}

const char *fork_radio_words(void) {
	return "Lan...? Did you just call me?";
}

const char *fork_radio_read(int row) {
	if (row == 0) return "Hey,even my echo's got an echo!";
	if (row == 1) return "This one keeps cutting in and out...";
	return "It's faint... Can you hear it too,Lan?";
}

const char *fork_radio_gate(void) {
	return "SHHH! I NEED TO HEAR BOTH RELAYS!";
}

const char *fork_radio_clear(int relay, int mask) {
	if (mask == 3) return "@M Lan! Both signals are heading the same way!";
	return relay ? "@M Only the blue line's buzzing now!" :
		"@M Only the pink line's buzzing now!";
}
