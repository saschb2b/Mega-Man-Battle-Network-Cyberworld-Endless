/* The two paths, by battles where the call succeeded or by finishing
 * blows since branching. No strength comes out of the den into a run. */
#include "partner.h"

#include <stdio.h>

#include "data.h"
#include "save.h"

enum { SECOND = 2, THIRD = 5, RARE_STEP = 2 };

bool partner_open(int ai) {
	return partner_family(ai) && (profile.btlr_card & BTLR_CARD_HELD) && (profile.btlr_data >> ai & 1);
}

int partner_next(int ai, int dir, bool none) {
	for (int i = 0; i <= PARTNER_FAMILIES; ++i) {
		ai = (ai + dir + PARTNER_FAMILIES + 1) % (PARTNER_FAMILIES + 1);
		if ((!ai && none) || partner_open(ai)) return ai;
	}
	return 0;
}

int partner_max(int ai, int form) {
	int hp = 0, power = 0;
	if (partner_family(ai) && form >= 0 && form < PARTNER_FORMS) enemy_stats(partner_id(ai, form), &hp, &power);
	return hp;
}

int partner_current(void) {
	const PartnerRun *p = partner_run();
	return partner_open(p->active) ? partner_chip(p->active, p->family[p->active].form) : 0;
}

static int highest(int a, int b) {
	static const int tier[] = { 1, 2, 3, 4, 3, 4 };
	if (a < 0 || a >= PARTNER_FORMS) return b;
	return b >= 0 && b < PARTNER_FORMS && tier[b] >= tier[a] ? b : a;
}

int partner_best(int ai) {
	return highest(profile.den[ai].high, partner_run()->family[ai].form);
}

void partner_choose(int ai, int code) {
	if (!partner_open(ai) || code < 0 || code > 25) return;
	PartnerRun *p = partner_run();
	PartnerTrip *t = &p->family[ai];
	if (!t->forms) {
		t->hp = (uint16_t)partner_max(ai, PET_V1);
		t->forms = 1;
	}
	p->active = (uint8_t)ai;
	t->code = (uint8_t)code;
}

void partner_rest(void) {
	for (int ai = 1; ai <= PARTNER_FAMILIES; ++ai) {
		PartnerTrip *t = &partner_run()->family[ai];
		if (t->forms) t->hp = (uint16_t)partner_max(ai, t->form);
	}
}

void partner_record(const PartnerRun *p, int end) {
	for (int ai = 1; ai <= PARTNER_FAMILIES; ++ai) {
		const PartnerTrip *t = &p->family[ai];
		if (!t->forms) continue;
		PartnerHistory *h = &profile.den[ai];
		++h->runs;
		h->calls += t->calls;
		h->finishes += t->finishes;
		h->guardians += t->guardians;
		h->last_calls = t->calls;
		h->last_finishes = t->finishes;
		h->forms |= t->forms;
		h->high = (uint8_t)highest(h->high, t->form);
		h->last_form = t->form;
		h->end = (uint8_t)end;
	}
}

static int advance(const PartnerTrip *t, bool guardian) {
	switch (t->form) {
	case PET_V1: return t->battles >= SECOND ? PET_V2 : PET_V1;
	case PET_V2: return t->branch >= RARE_STEP ? PET_RARE : t->battles >= THIRD ? PET_V3 : PET_V2;
	case PET_V3: return guardian ? PET_SP : PET_V3;
	case PET_RARE: return t->branch >= RARE_STEP ? PET_RARE2 : PET_RARE;
	default: return t->form;
	}
}

static uint16_t count(int n) { return n > UINT16_MAX ? UINT16_MAX : (uint16_t)n; }

void partner_battle(int chip, int hp, int calls, int finishes, bool guardian) {
	if (!calls || !chip || chip != partner_current()) return;
	PartnerRun *p = partner_run();
	PartnerTrip *t = &p->family[p->active];
	t->battles = count(t->battles + 1);
	t->calls = count(t->calls + calls);
	t->finishes = count(t->finishes + finishes);
	t->branch = count(t->branch + finishes);
	t->guardians = count(t->guardians + guardian);
	int form = advance(t, guardian);
	int max = partner_max(p->active, form);
	if (form != t->form) {
		if (hp) hp += max - partner_max(p->active, t->form);
		t->branch = 0;
		t->form = (uint8_t)form;
		t->forms |= (uint8_t)(1u << form);
		p->notice = PET_GROWN;
	}
	t->hp = (uint16_t)(hp < 0 ? 0 : hp > max ? max : hp);
	if (!t->hp) p->notice = PET_HURT;
}

const char *partner_rank(int form) {
	static const char *const names[] = { "V1", "V2", "V3", "SP", "Rare", "Rare2" };
	return form >= 0 && form < PARTNER_FORMS ? names[form] : "";
}

void partner_goal(const PartnerTrip *t, char *out, size_t n) {
	switch (t->form) {
	case PET_V1: snprintf(out, n, "V2  %d/%d battles|A   Play together", t->battles, SECOND); break;
	case PET_V2: snprintf(out, n, "V3  %d/%d battles|Rare  %d/%d finishes", t->battles, THIRD, t->branch, RARE_STEP); break;
	case PET_V3: snprintf(out, n, "SP  Finish a Guardian"); break;
	case PET_RARE: snprintf(out, n, "Rare2  %d/%d finishes", t->branch, RARE_STEP); break;
	default: snprintf(out, n, "Top form reached!"); break;
	}
}
