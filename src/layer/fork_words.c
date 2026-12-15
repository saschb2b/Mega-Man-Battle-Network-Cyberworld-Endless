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
#include <string.h>

#include "net.h"

/* What he can sense, strongest first: a call each (`first`, `too` when it
 * follows another) */
static const struct { unsigned holds; bool portal; const char *first, *too; } calls[] = {
	{ HOLDS_GUARDIAN, false, "A strong Navi's signal!", NULL },   /* (always first) */
	{ HOLDS_TOURNEY, true, "A crowd of Navis' signals!", "A crowd of Navis' signals,too!" },   /* (a tournament: docs/game/tournament.md) */
	{ HOLDS_RELAY, true, "That's Dad's Link Relay!", "Dad's Link Relay's there,too!" },   /* (SciLab Link Relay: docs/game/real-op.md) */
	{ HOLDS_SERVER, true, "A strong virus signal!", "A strong virus signal,too!" },
	{ HOLDS_PROGRAMS, true, "Someone's selling programs!", "Someone's selling programs,too!" },
	{ HOLDS_TRADER | HOLDS_BUGTRADER, true, "A trader's calling out!", "A trader's calling out,too!" },
	{ HOLDS_DEALER, false, "Someone's selling chips!", "Someone's selling chips,too!" },
};

const char *fork_words(unsigned holds, bool dark, int where) {
	static char words[200];
	bool pad = where == FORK_PAD;
	if (dark) return pad ? "@M Lan... It's gone dark!|@M Dark panels,like Nebula's!" : NULL;
	int k = 0, said = 0;
	words[0] = 0;
	for (size_t i = 0; i < sizeof calls / sizeof *calls && said < 2; ++i) {
		if (!(holds & calls[i].holds) || (!pad && !calls[i].portal)) continue;
		k += snprintf(words + k, sizeof words - (size_t)k, "%s@M %s", said ? "|" : "", said ? calls[i].too : calls[i].first);
		++said;
	}
	if (said) return words;
	return pad ? "@M It's quiet,Lan." : NULL;
}

const char *fork_radio_words(void) {
	return "Lan...? Did you just call me?";
}

const char *fork_radio_read(int row, bool paired) {
	if (row == 0) return "Hey,even my echo's got an echo!";
	if (row == 1) return "This one keeps cutting in and out...";
	return paired ? "Lan! Somebody's tapping back!" : "It's faint... Can you hear it too,Lan?";
}

const char *fork_radio_gate(void) {
	return "SHHH! I'M WAITING FOR BOTH RELAYS TO ANSWER... ALL I GET IS STATIC!";
}

const char *fork_radio_clear(int relay, int mask) {
	if (mask == 3) return "@M Lan! Both signals are heading the same way!";
	return relay ? "@M The pink line's clear! That buzzing... It's coming from the blue one!" :
		"@M The blue line's clear! That buzzing... It's coming from the pink one!";
}
