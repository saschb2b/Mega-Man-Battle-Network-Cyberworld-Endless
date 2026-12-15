/* How a partner responds to a visit. */
#include "den.h"

#include <stdio.h>
#include "save.h"

static void partner_goal(const PartnerTrip *t, char *out, size_t n) {
	switch (t->form) {
	case PET_V1: snprintf(out, n, "V2  %d/%d battles|A   Play together", t->battles, PARTNER_V2_BATTLES); break;
	case PET_V2: snprintf(out, n, "V3  %d/%d battles|Rare  %d/%d finishes", t->battles, PARTNER_V3_BATTLES, t->branch, PARTNER_RARE_FINISHES); break;
	case PET_V3: snprintf(out, n, "SP  Finish a Guardian"); break;
	case PET_RARE: snprintf(out, n, "Rare2  %d/%d finishes", t->branch, PARTNER_RARE_FINISHES); break;
	default: snprintf(out, n, "Top form reached!"); break;
	}
}

static void journal(char *out, size_t n, const PartnerTrip *t, const PartnerHistory *h) {
	if (!h->runs) {
		snprintf(out, n, "Calls %u    Visits %u|Guardian KOs %u", t->calls, t->visits, t->guardians);
		return;
	}
	const char *end = h->end == PET_WON ? "Cleared" : h->end == PET_LEFT ? "Retired" : "Deleted";
	snprintf(out, n, "%u runs %u calls %u KOs|%u bosses  %s %s", h->runs, h->calls, h->finishes, h->guardians, partner_rank(h->last_form), end);
}

const char *den_note(char *line, size_t n, const PartnerTrip *t, const PartnerHistory *h) {
	const char *title = "NEXT FORM";
	if (den.action == DEN_STORY) { journal(line, n, t, h); title = h->runs ? "DEN RECORD" : "THIS RUN"; }
	else if (den.joined) {
		snprintf(line, n, "Partner set. Code %c|Call time   4 sec.", den.code + 'A');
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

const char *den_mood(int ai) {
	static const char *const traits[] = {
		"BUILDER", "DANCER", "SLEEPY", "CURIOUS", "FRIENDLY"
	};
	return traits[den_trait(ai)];
}

const char *den_pond_label(void) {
	return profile.pond == 2 ? "PLAY" : profile.pond ? "TOSS" : "FLOAT";
}

const char *den_pond_status(void) {
	if (den.game) {
		if (den.smile) return NULL;
		if (den.misses) return NULL;
		return profile.host == 1 ? "A as it lands" : "A between the arrows";
	}
	if (!den.bank || !den.news || profile.pond != 1) return NULL;
	return "After the next Guardian";
}
