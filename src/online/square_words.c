#include "square_words.h"

#include <stdio.h>
#include <string.h>

const char *const square_keeper_options[2] = { "Next channel", "Last channel" };

const char *square_look_option(void) { return "Look around"; }

const char *square_strip_hint(void) { return "Lan,press SELECT\nand I'll strike a\npose or say hi!"; }

const char *square_greeter_stamp_words(bool every) {
	if (!every) return "WHOA! YOUR NETPASS\nHAS ROOM FOR THE\nTRADE STAMP NOW!|HOLD STILL! STAMP!";
	return "WHOA! YOUR NETPASS\nHAS ROOM FOR EVERY\nSTAMP NOW!|HOLD STILL!\nSTAMP,STAMP,STAMP!";
}

const char *square_greeter_grew_words(bool trades) {
	if (trades) return "OH! THE ARENA AND\nDEEPNET STAMPS\nNEED MORE NOW!|MORE THAN THIS PET\nHAS ROOM FOR! SORRY!|YOUR TRADE STAMP\nSTAYS! HAVE A LOOK!";
	return "OH! YOUR NETPASS\nGOT A NEW SLOT!|ARENA,TRADE AND\nDEEPNET STAY SHUT\nTILL IT'S FILLED!|HAVE A LOOK!";
}

const char *square_battle_mode(int k) {
	static const char *const modes[] = { "Run Battle", "Archive Battle", "Arena Folder" };
	return modes[k];
}

const char *square_more(void) { return "More..."; }

const char *square_quiet_option(bool quiet) { return quiet ? "Let them talk" : "Quiet please"; }

const char *square_back(void) { return "Back"; }

const char *square_home_question(void) { return "Head home,Lan?\n"; }

/* the names in `mask` (bit k name k), joined as MegaMan says a list */
static void names(char *out, size_t n, unsigned mask, const char *const *all, int count) {
	int total = 0, said = 0;
	for (int k = 0; k < count; ++k) total += mask >> k & 1;
	out[0] = 0;
	for (int k = 0; k < count; ++k) {
		if (!(mask >> k & 1)) continue;
		size_t used = strlen(out);
		snprintf(out + used, n - used, "%s%s", said ? (said + 1 == total ? " and " : ",") : "", all[k]);
		++said;
	}
}

const char *square_card_facts(const OnlineProfile *card) {
	static const char *const crosses[] = { "Heat", "Elec", "Slash", "Erase", "Charge" };
	static const char *const souls[] = { "Colonel", "Shadow", "Number", "Tomahawk", "Knight", "Toad" };
	static char s[320];
	s[0] = 0;
	if (!card || !card->max_hp) return s;
	int n = snprintf(s, sizeof s, "HP %u of %u.\nAct %u,layer %u!", card->hp, card->max_hp, card->act, card->depth);
	char list[120];
	if (card->crosses) {
		names(list, sizeof list, card->crosses, crosses, 5);
		n += snprintf(s + n, sizeof s - (size_t)n, "|Whoa! He has %s\nCross!", list);
	}
	if (card->souls) {
		names(list, sizeof list, card->souls, souls, 6);
		snprintf(s + n, sizeof s - (size_t)n, "|And %sSoul!", list);
	}
	return s;
}

const char *square_peer_words(const char *name, const OnlineProfile *card, bool pass_full, bool arena) {
	static char s[400];
	int n = snprintf(s, sizeof s, "That's %s's\nMegaMan!", name);
	const char *facts = square_card_facts(card);
	if (!facts[0]) return s;
	n += snprintf(s + n, sizeof s - (size_t)n, "|%s", facts);
	/* (why Battle and trades are not offered with him: his NetPass, in stamps) */
	if (!pass_full) snprintf(s + n, sizeof s - (size_t)n, "|His NetPass has\njust the Square\nstamp.");
	/* (a full pass of a PET with room for one game more: it trades, and Battle is not offered) */
	else if (!arena) snprintf(s + n, sizeof s - (size_t)n, "|His NetPass has\nno Arena stamp.");
	return s;
}

const char *square_peer_option(int k, bool muted) {
	static const char *const options[SQUARE_PEER_OPTIONS] = { "Wave", "Mute", "Block" };
	return k == 1 && muted ? "Unmute" : options[k];
}

const char *square_blocked_words(const char *name) {
	static char s[80];
	snprintf(s, sizeof s, "OK. We won't see\n%s again.", name);
	return s;
}

const char *square_keeper_words(unsigned channel, unsigned channels, unsigned navis) {
	static char s[160];
	if (navis == 1) snprintf(s, sizeof s, "WELCOME TO THE\nNET SQUARE!|THIS IS CHANNEL %u\nOF %u. ONE NAVI HERE!", channel, channels);
	else snprintf(s, sizeof s, "WELCOME TO THE\nNET SQUARE!|THIS IS CHANNEL %u\nOF %u. %u NAVIS HERE!", channel, channels, navis);
	return s;
}

const char *square_keeper_moving(void) { return "OFF YOU GO!"; }
