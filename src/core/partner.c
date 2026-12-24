/* Care and achievements follow a family. Only its present health, calls
 * and the placement of its chip belong to the run. */
#include "partner.h"

#include "data.h"
#include "save.h"

bool partner_card(void) { return (profile.btlr_card & (BTLR_CARD_HELD | BTLR_CARD_LENT)) == BTLR_CARD_HELD; }

bool partner_open(int ai) { return partner_family(ai) && partner_card() && (profile.btlr_data >> ai & 1); }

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
		t->form = (uint8_t)partner_home_form(ai);
		t->hp = (uint16_t)partner_max(ai, t->form);
		t->forms = (uint8_t)(1u << t->form);
	}
	p->active = (uint8_t)ai;
	t->code = (uint8_t)code;
}

PartnerRecovery partner_rest(void) {
	PartnerRun *p = partner_run();
	PartnerRecovery healed = { 0 };
	for (int ai = 1; ai <= PARTNER_FAMILIES; ++ai) {
		PartnerTrip *t = &p->family[ai];
		if (!t->forms) continue;
		int full = partner_max(ai, t->form);
		if (t->hp < full && (!healed.ai || ai == p->active))
			healed = (PartnerRecovery){ ai, t->hp, full };
		t->hp = (uint16_t)full;
	}
	/* A warp may have taken the field before the post-battle conversation. */
	if (healed.ai) p->notice &= (uint8_t)~PET_HURT;
	return healed;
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

/* Before permanent growth, the diary already recorded a family's best.
 * A player who learned both branches may choose either for the next run. */
int partner_home_form(int ai) {
	if (!partner_family(ai)) return PET_V1;
	int pick = profile.growth[ai].selected;
	if (pick && pick < PARTNER_FORMS && (profile.den[ai].forms & (1u << pick))) return pick;
	return highest(profile.den[ai].high, PET_V1);
}

int partner_form_now(int ai) {
	const PartnerTrip *t = &partner_run()->family[ai];
	return t->forms ? t->form : partner_home_form(ai);
}

bool partner_learned(int ai, int form) {
	if (!partner_family(ai) || form < 0 || form >= PARTNER_FORMS) return false;
	unsigned seen = profile.den[ai].forms | partner_run()->family[ai].forms | 1u;
	return (seen & (1u << form)) != 0;
}

/* Keep both branches open. At the fork and beyond, changing back to a
 * learned form costs nothing and consumes none of the next form's food. */
bool partner_target(int ai, int form) {
	static const int base[] = { PET_V1, PET_V1, PET_V2, PET_V3, PET_V2, PET_RARE };
	return partner_open(ai) && form > PET_V1 && form < PARTNER_FORMS && partner_learned(ai, base[form]);
}

int partner_food(int form) {
	static const int need[] = { 0, 4, 6, 8, 6, 8 };
	return form > PET_V1 && form < PARTNER_FORMS ? need[form] : 0;
}

int partner_care_count(int ai) {
	unsigned care = profile.growth[ai].care;
	int n = 0;
	for (; care; care >>= 1) n += (int)(care & 1);
	return n;
}

void partner_care(int ai, unsigned activity) {
	if (!partner_open(ai)) return;
	PartnerGrowth *g = &profile.growth[ai];
	if (g->care & activity) return;
	g->care |= (uint8_t)activity;
	profile_save();
}

bool partner_ready(int ai, int form) {
	if (!partner_target(ai, form) || partner_learned(ai, form)) return false;
	const PartnerGrowth *g = &profile.growth[ai];
	return partner_care_count(ai) >= CARE_NEEDED && g->food >= partner_food(form) && (g->feats & (1u << form));
}

bool partner_change(int ai, int form) {
	if (!partner_target(ai, form) || form == partner_form_now(ai)) return false;
	PartnerGrowth *g = &profile.growth[ai];
	PartnerHistory *h = &profile.den[ai];
	PartnerTrip *t = &partner_run()->family[ai];
	if (!partner_learned(ai, form)) {
		if (!partner_ready(ai, form)) return false;
		g->food -= (uint8_t)partner_food(form);
		g->care = 0;
	}
	g->selected = (uint8_t)form;
	h->forms |= (uint8_t)(t->forms | 1u | (1u << form));
	h->high = (uint8_t)highest(highest(h->high, t->form), form);
	if (t->forms) {
		t->form = (uint8_t)form;
		t->forms |= (uint8_t)(1u << form);
		t->hp = (uint16_t)partner_max(ai, form);
	}
	return true;
}

/* Only a victory can earn a feat. A surviving call against a Guardian
 * gives a slow or defensive family its first way forward. True where one
 * is new. */
static bool feats(int ai, const PartnerTrip *t, int finishes, int result) {
	if (!(result & FEAT_WIN)) return false;
	PartnerGrowth *g = &profile.growth[ai];
	unsigned badges = g->feats;
	int rare = g->rare;
	bool boss = (result & FEAT_BOSS) && t->hp;
	if (t->form == PET_V1) {
		if (finishes || boss) badges |= 1u << PET_V2;
	} else {
		if (boss && t->hp == partner_max(ai, t->form)) badges |= 1u << PET_V3;
		rare += finishes;
		if (rare >= RARE_FINISHES) { rare = RARE_FINISHES; badges |= 1u << PET_RARE; }
		if (t->form == PET_V3 && (result & FEAT_LAST)) badges |= 1u << PET_SP;
		if (t->form == PET_RARE && finishes >= 2) badges |= 1u << PET_RARE2;
	}
	bool more = badges != g->feats;
	if (!more && rare == g->rare) return false;
	g->feats = (uint8_t)badges;
	g->rare = (uint8_t)rare;
	profile_save();
	return more;
}

static uint16_t count(int n) { return n > UINT16_MAX ? UINT16_MAX : (uint16_t)n; }

void partner_battle(int chip, int hp, int calls, int finishes, int result) {
	if (!calls || !chip || chip != partner_current()) return;
	PartnerRun *p = partner_run();
	PartnerTrip *t = &p->family[p->active];
	t->battles = count(t->battles + 1);
	t->calls = count(t->calls + calls);
	t->finishes = count(t->finishes + finishes);
	t->guardians = count(t->guardians + !!(result & FEAT_LAST));
	achievement_earn(AC_PARTNER);
	if (result & FEAT_LAST) achievement_earn(AC_FINISH);
	int max = partner_max(p->active, t->form);
	t->hp = (uint16_t)(hp < 0 ? 0 : hp > max ? max : hp);
	if (feats(p->active, t, finishes, result)) p->notice |= PET_PROUD;
	if (!t->hp) p->notice |= PET_HURT;
}
