/* How a partner responds to a visit. */
#include "den.h"

#include <stdio.h>

static const char *den_reaction(int ai, int visits) {
	if (ai == 1) {
		static const char *const met[] = {
			"It hides under its hat.|One eye peeks out...",
			"Tap,tap...|It taps your hand back!",
			"It tips its hat.|There's room for two!"
		};
		return met[(visits + 2) % 3];
	}
	if (ai == 23) {
		static const char *const gun[] = {
			"It turns to follow you.|Left... Right... Left!",
			"Click,click,click!|It keeps time with you.",
			"It leans against you.|Its barrel feels warm."
		};
		return gun[(visits + 2) % 3];
	}
	static const char *const more[] = {
		"A race to the edge!|You almost had it!",
		"It curls up beside you.|Just a little longer...",
		"It nudges your hand.|One more round?",
		"It scampers over to you.|It knows your step!"
	};
	return more[(ai + visits) % 4];
}

static void partner_goal(const PartnerTrip *t, char *out, size_t n) {
	switch (t->form) {
	case PET_V1: snprintf(out, n, "V2  %d/%d battles|A   Play together", t->battles, PARTNER_V2_BATTLES); break;
	case PET_V2: snprintf(out, n, "V3  %d/%d battles|Rare  %d/%d finishes", t->battles, PARTNER_V3_BATTLES, t->branch, PARTNER_RARE_FINISHES); break;
	case PET_V3: snprintf(out, n, "SP  Finish a Guardian"); break;
	case PET_RARE: snprintf(out, n, "Rare2  %d/%d finishes", t->branch, PARTNER_RARE_FINISHES); break;
	default: snprintf(out, n, "Top form reached!"); break;
	}
}

static void journal(char *out, size_t n, const PartnerHistory *h) {
	if (!h->runs) { snprintf(out, n, "First trip together!|Gold marks this form."); return; }
	const char *end = h->end == PET_WON ? "Cleared" : h->end == PET_LEFT ? "Retired" : "Deleted";
	snprintf(out, n, "%u runs %u calls %u KOs|%u bosses  %s %s", h->runs, h->calls, h->finishes, h->guardians, partner_rank(h->last_form), end);
}

const char *den_note(char *line, size_t n, const PartnerTrip *t, const PartnerHistory *h) {
	const char *title = "NEXT FORM";
	if (den.action == DEN_STORY) { journal(line, n, h); title = "DEN RECORD"; }
	else if (den.play) { snprintf(line, n, "%s", den_reaction(den.ai, t->visits)); title = "PLAY TIME"; }
	else if (den.joined) {
		snprintf(line, n, "You're a team!|Call it to your row.");
		title = "PARTNER CHIP";
	} else if (den.editing) {
		snprintf(line, n, "Left/Right   Code %c|A   Team up      B   Cancel", den.code + 'A');
		title = "PICK A CODE";
	} else if (den.action == DEN_TEAM) {
		snprintf(line, n, "One Mega slot. 4 sec.|A   Pick a chip code.");
		title = "PARTNER CHIP";
	} else partner_goal(t, line, n);
	return title;
}
