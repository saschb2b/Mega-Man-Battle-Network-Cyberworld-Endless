/* A confirmed gift spends only an unequipped Standard chip. The PET
 * can move copies between visits, so check the Pack again at the handoff. */
#include "den.h"

#include "audio.h"
#include "bn6.h"
#include "chip_pool.h"
#include "chips.h"
#include "data.h"
#include "director_folder.h"
#include "director_save.h"
#include "director_state.h"
#include "emu.h"
#include "gamecall.h"
#include "pack_spares.h"
#include "save.h"

static DenSpare spares[4 * CHIPS_IDS];

const DenSpare *den_spare(int i) { return i >= 0 && i < den.food ? spares + i : NULL; }

bool den_edible(int id) { return id > 0 && chip_standard(id) && chip_pool_tier(id) >= 0; }

int den_favorite(int ai) {
	int current = partner_form_now(ai);
	for (int k = 0; k < PARTNER_FORMS; ++k) {
		int id = chips_call_drop(ai, (current + k) % PARTNER_FORMS);
		if (den_edible(id)) return id;
	}
	return 0;
}

static void list_pack(void) {
	den.food = 0;
	int favorite = den_favorite(den.ai);
	for (int i = 0; i < CHIPS_IDS; ++i) {
		if (i == favorite) continue;
		int id = i ? i : favorite;
		if (!id || !chip_standard(id)) continue;
		const uint8_t *rec = chips_record(id);
		for (int k = 0; k < 4; ++k) {
			uint8_t code = rec[BN6_CHIP_CODES + k];
			if (code > CHIP_CODE_STAR) continue;
			int n = pack_spare((unsigned)id, code);
			if (n > 0 && den_edible(id)) spares[den.food++] = (DenSpare){ (uint16_t)id, code, (uint8_t)n };
		}
	}
	if (den.pick >= den.food) den.pick = den.food ? den.food - 1 : 0;
}

/* Save the Pack and its new call at this very spot, including if the
 * player quits while the reveal is still running. */
static void keep(void) {
	if (D.home && D.active) {
		D.checkpoint_here = true;
		save_checkpoint();
		D.checkpoint_here = false;
	}
	profile_save();
}

int den_goal(int ai) {
	int first = 0;
	for (int f = PET_V2; f < PARTNER_FORMS; ++f) {
		if (!partner_target(ai, f) || partner_learned(ai, f)) continue;
		if (partner_ready(ai, f)) return f;
		if (!first || (profile.growth[ai].feats & (1u << f))) first = f;
	}
	return first ? first : partner_form_now(ai);
}

static void select_goal(int form) {
	den.goal = form;
	den.row = partner_ready(den.ai, form) || partner_learned(den.ai, form) ? GROW_CHANGE : GROW_CARE;
	den.fed = 0;
}

/* Another form, on the row it was looked at from: the branches' feats, and what each is worth, side by side. */
static void browse(int form) {
	int row = partner_learned(den.ai, den.goal) ? GROW_CARE : den.row;
	select_goal(form);
	if (den.row == GROW_CARE) den.row = row;
}

void den_grow_open(void) {
	den.page = DEN_GOALS;
	select_goal(den_goal(den.ai));
	audio_sfx(SFX_SELECT);
}

static void give(void) {
	const DenSpare *s = den_spare(den.pick);
	PartnerGrowth *g = &profile.growth[den.ai];
	int left = partner_food(den.goal) - g->food;
	den.page = DEN_PACK;
	if (!s || left <= 0 || !den_edible(s->id) || pack_spare(s->id, s->code) != s->count ||
	    !game_call_ret(BN6_TAKE_CHIPS, s->id, s->code, 1, NULL) || pack_spare(s->id, s->code) != s->count - 1) {
		list_pack();
		audio_sfx(SFX_ERROR);
		return;
	}
	int gain = s->id == den_favorite(den.ai) && left > 1 ? 2 : 1;
	g->food += (uint8_t)gain;
	den.fed = 32;
	keep();
	audio_sfx(SFX_RECOVER);
	if (gain == left) {
		den.page = DEN_GOALS;
		den.row = partner_ready(den.ai, den.goal) ? GROW_CHANGE :
			partner_care_count(den.ai) < CARE_NEEDED ? GROW_CARE : GROW_FEAT;
	} else list_pack();
}

static void choose_food(uint32_t now, int d) {
	if (den.page == DEN_GIVE) {
		if (now & KEY_A) give();
		return;
	}
	if (!den.food) return;
	if (d) {
		int step = now & (KEY_L | KEY_R | KEY_LEFT | KEY_RIGHT) ? 5 : 1;
		if (step >= den.food) step = 1;
		den.pick = (den.pick + step * d + den.food) % den.food;
		audio_sfx(SFX_CURSOR);
	} else if (now & KEY_A) {
		den.page = DEN_GIVE;
		audio_sfx(SFX_SELECT);
	}
}

static void change(void) {
	bool known = partner_learned(den.ai, den.goal);
	den.from = partner_form_now(den.ai);
	if (!partner_change(den.ai, den.goal)) { audio_sfx(SFX_ERROR); return; }
	if (partner_run()->active == den.ai) partner_equip();
	keep();
	den_walk_play(den.ai);
	den.page = known ? DEN_CARD : DEN_TRANSFORM;
	den.scene = den.shine = 0;
	audio_sfx(known ? SFX_CONFIRM : SFX_CHARGE_START);
}

static void goal_action(void) {
	switch (den.row) {
	case GROW_CARE:
		den_walk_play(den.ai);
		partner_care(den.ai, CARE_PET);
		den.page = DEN_CARD;
		den.up = false;
		den.release = ~0u;
		audio_sfx(SFX_SELECT);
		return;
	case GROW_FOOD:
		if (profile.growth[den.ai].food >= partner_food(den.goal)) break;
		den.pick = 0;
		list_pack();
		den.page = DEN_PACK;
		audio_sfx(SFX_SELECT);
		return;
	case GROW_CHANGE: change(); return;
	}
	audio_sfx(SFX_ERROR);
}

void den_grow_keys(uint32_t now) {
	if (den.page == DEN_TRANSFORM) { den_evolve_keys(now); return; }
	if (den.fed) --den.fed;
	if (now & KEY_B) {
		den.page = den.page == DEN_GIVE ? DEN_PACK : den.page == DEN_PACK ? DEN_GOALS : DEN_CARD;
		audio_sfx(SFX_CANCEL);
		return;
	}
	int d = now & (KEY_RIGHT | KEY_R | KEY_DOWN) ? 1 : now & (KEY_LEFT | KEY_L | KEY_UP) ? -1 : 0;
	if (den.page != DEN_GOALS) { choose_food(now, d); return; }
	if (now & (KEY_LEFT | KEY_RIGHT | KEY_L | KEY_R)) {
		int f = den.goal;
		for (int i = 0; i < PARTNER_FORMS; ++i) {
			f = (f + d + PARTNER_FORMS) % PARTNER_FORMS;
			if (partner_target(den.ai, f)) { browse(f); break; }
		}
		audio_sfx(SFX_CURSOR);
	} else if (d && !partner_learned(den.ai, den.goal)) {
		den.row = (den.row + d + GROW_ROWS) % GROW_ROWS;
		audio_sfx(SFX_CURSOR);
	} else if (now & KEY_A) goal_action();
}

void den_grow_describe(FILE *f) {
	const PartnerGrowth *g = &profile.growth[den.ai];
	fprintf(f, "growth %d care %u food %u feats %u rare %u page %d goal %s row %d scene %d\n",
		den.ai, g->care, g->food, g->feats, g->rare, den.page, partner_rank(den.goal), den.row, den.scene);
	const DenSpare *s = den_spare(den.pick);
	if (den.page == DEN_PACK || den.page == DEN_GIVE)
		fprintf(f, "feed %d of %d id %d code %d left %d favorite %d\n", den.pick, den.food,
			s ? s->id : 0, s ? s->code : 0, s ? s->count : 0, den_favorite(den.ai));
}
