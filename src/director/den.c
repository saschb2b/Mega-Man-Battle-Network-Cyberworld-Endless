/* A visit to the den. A call joins the folder only on confirmation. */
#include "den.h"

#include <stdio.h>
#include "audio.h"
#include "bn6.h"
#include "bn6_fields.h"
#include "btlr_card.h"
#include "gamecall.h"
#include "director.h"
#include "director_folder.h"
#include "director_hold.h"
#include "director_home.h"
#include "director_state.h"
#include "emu.h"
#include "flags.h"
#include "lanhp.h"
#include "save.h"
#include "talk.h"

Den den;

void home_den_visit(void) {
	den_music_leave();
	den = (Den){ 0 };
	flag_clear(LANHP_DEN_FLAG);
	den_walk_begin();
}

/* A real trip home only. Rebuilding the town on CONTINUE skips this. */
void partner_home(void) {
	den.recovery.hp = partner_rest();
	partner_equip();
}

/* One chime for the team. A trip back only rests partners. On an act
 * clear BN6 counts up MegaMan's HP in green from the field's old total. */
void home_recover(void) {
	uint16_t max = emu_read16(BN6_NAVI_MAX_HP);
	bool heal = D.home_beaten && emu_read16(BN6_NAVI_HP) < max;
	if (heal) {
		uint8_t bytes[] = { (uint8_t)max, (uint8_t)(max >> 8) };
		emu_write(BN6_NAVI_HP, bytes, sizeof bytes);
	}
	if (heal || (den.recovery.hp.ai && !den.recovery.ticks)) audio_sfx(SFX_RECOVER);
	D.home_beaten = NULL;   /* the archive can ask for another save this visit */
}

static void show_family(int ai) {
	const PartnerTrip *t = &partner_run()->family[ai];
	den.ai = ai;
	den.place = partner_place();
	den.code = t->forms ? t->code : profile.partner_code % 26;
	den.joined = den.play = 0;
	anim_play(&den.pet, sprite_get(SPR_VIRUS, ai), 0);
}

void home_den_frame(void) {
	if (den.game || den.up) return;
	den.visible = false;
	if (!D.town || !on_map() || talk_busy() || emu_read8(BN6_CHATBOX)) return;
	/* A beam lands on the ring. Let BN6 finish walking him off it. */
	if (home_in_den()) {
		if (hp_den_pad(bn6_player_x(), bn6_player_y(), true) && !bn6_held()) emu_warp_link(LANHP_DEN_WARP);
		den_walk_frame();
		return;
	}
	if (!home_in_hp() || lanhp_den_number() < 0) return;
	if (!flag_get(LANHP_DEN_FLAG) && !hp_den_pad(bn6_player_x(), bn6_player_y(), false)) return;
	if (bn6_held()) return;
	flag_clear(LANHP_DEN_FLAG);
	den_walk_begin();
	emu_warp_link(LANHP_DEN_WARP);
}

uint32_t home_den_keys(uint32_t keys, bool a, bool l, bool r) {
	if (talk_busy() || bn6_held()) return keys;
	int near = den_nearest();
	bool play = (keys & KEY_SELECT) && !(den.was & KEY_SELECT);
	den.was = keys;
	if (r) emu_warp_link(LANHP_DEN_WARP);
	else if (play && den_near_game()) { den_game_open(near); return 0; }
	else if (a && den.cabinet) den_music_open(true);
	else if (a && den.bank) den_pond_play();
	else if (a && near) {
		PartnerTrip *t = &partner_run()->family[near];
		if (t->visits < UINT8_MAX) ++t->visits;
		den_toss_or_pat(near);
		audio_sfx(SFX_SELECT);
	} else if (a) {
		den_whistle();
		audio_sfx(SFX_CONFIRM);
	} else if (l) {
		int ai = near ? near : partner_run()->active;
		if (den.dancer) ai = den.dancer;
		if (!partner_open(ai)) ai = partner_next(0, 1, false);
		if (!ai) return 0;
		show_family(ai);
		den.action = DEN_TEAM;
		den.ticks = 0;
		den.was = ~0u;
		den.up = true;
		return 0;
	}
	return keys & ~(KEY_A | KEY_L | KEY_R | KEY_SELECT);
}

bool director_den_shown(void) { return den.up || den.concert || den.game; }

static void play(void) {
	if (den_game_name(den.ai)) { den_game_open(den.ai); return; }
	PartnerTrip *t = &partner_run()->family[den.ai];
	if (t->visits < UINT8_MAX) ++t->visits;
	den_walk_play(den.ai);
	partner_care(den.ai, CARE_PET);
	den.play = 100;
	den.joined = 0;
	audio_sfx(SFX_SELECT);
}

static void choose(void) {
	partner_choose(den.ai, den.code);
	profile.last_partner = (uint8_t)den.ai;
	profile.partner_code = (uint8_t)den.code;
	partner_equip();
	profile_save();
	den_walk_play(den.ai);
	den.place = partner_place();
	den.joined = 1;
	den.editing = false;
	audio_sfx(SFX_CHIP_SELECT);
}

static void act(void) {
	if (den.action == DEN_PLAY) { play(); return; }
	if (den.action == DEN_GROW) { den_grow_open(); return; }
	if (den.action == DEN_STORY) { den.action = DEN_PLAY; audio_sfx(SFX_CANCEL); return; }
	den.place = partner_place();
	den.editing = true;
	den.joined = den.play = 0;
	audio_sfx(SFX_SELECT);
}

static void cancel(void) {
	if (den.editing) { den.editing = false; show_family(den.ai); }
	else { den.up = false; den.release = ~0u; }
	audio_sfx(SFX_CANCEL);
}

static void team_tick(void) {
	if (++den.joined == TEAM_LOCK) audio_sfx(SFX_CHIP_OK);
	if (den.joined >= TEAM_DONE) den.joined = 0;
}

void director_den_keys(uint32_t keys) {
	if (den.game) {
		den_game_keys(keys);
		den.was = keys;
		return;
	}
	if (den.concert) { den_music_tick(keys); return; }
	if (!den.up) return;
	++den.ticks;
	if (den.play) --den.play;
	if (den.joined) team_tick();
	anim_update(&den.pet);
	uint32_t now = keys & ~den.was;
	den.was = keys;
	if (den.ticks < 8) return;
	if (den.page) { den_grow_keys(now); return; }
	int d = now & (KEY_RIGHT | KEY_R) ? 1 : now & (KEY_LEFT | KEY_L) ? -1 : 0;
	if (now & KEY_B) { cancel(); return; }
	if (den.editing) {
		if (d) { den.code = (den.code + d + 26) % 26; audio_sfx(SFX_CURSOR); }
		else if (now & KEY_A) choose();
		return;
	}
	if (d) { show_family(partner_next(den.ai, d, false)); audio_sfx(SFX_CURSOR); }
	else if (now & (KEY_UP | KEY_DOWN)) {
		den.action = (den.action + (now & KEY_UP ? DEN_ACTIONS - 1 : 1)) % DEN_ACTIONS;
		den.play = den.joined = 0;
		audio_sfx(SFX_CURSOR);
	} else if (now & KEY_A) act();
}

uint32_t director_den_after(uint32_t keys) {
	den.release &= keys;
	return keys & ~den.release;
}

void director_den_shut(void) { den_music_leave(); den = (Den){ 0 }; }

void home_den_describe(FILE *f) {
	den_music_describe(f);
	den_arrival_describe(f);
	if (den.up) den_grow_describe(f);
	const PartnerRun *p = partner_run();
	if (home_in_den()) {
		fprintf(f, "garden near %d\n", den_nearest());
		fprintf(f, "habitat %d\n", card_families());
		den_walk_describe(f);
	}
	den_game_describe(f);
	if (den.up) fprintf(f, "den %d action %d code %c edit %d play %d\n", den.ai, den.action, 'A' + den.code, den.editing, !!den.play);
	if (den.up && den.action == DEN_TEAM)
		fprintf(f, "team %s slot %d equipped %d entry %u matches %d\n",
			den.editing ? "preview" : den.joined ? "joined" : "card", den.place.slot,
			den.place.in_use, den.place.entry, partner_matches(den.place.slot, den.code));
	int chip = partner_current();
	if (chip) {
		const PartnerTrip *t = &p->family[p->active];
		fprintf(f, "partner %d chip %d %c hp %d form %s battles %d calls %d finishes %d guardians %d\n",
			p->active, chip, 'A' + t->code, t->hp, partner_rank(t->form), t->battles, t->calls, t->finishes, t->guardians);
	} else fprintf(f, "partner none\n");
}
