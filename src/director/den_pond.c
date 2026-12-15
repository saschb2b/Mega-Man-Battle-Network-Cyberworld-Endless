/* How the residents turn the fetch toy into two games. The act is the
 * clock. A missed beat costs nothing. See docs/game/virus-partner.md. */
#include "den.h"

#include <stdlib.h>
#include "audio.h"
#include "bn6_families.h"
#include "controls_prompt.h"
#include "emu.h"
#include "director_home.h"
#include "pet_look.h"
#include "platform.h"
#include "save.h"

enum { MET = 1, GUNNER = 23, HIT = 9, PASSES = 3 };

/* Called for a Guardian's return only. Keep the last host on a visit
 * back from a side trip or CONTINUE. */
void den_pond_home(void) {
	if (!profile.pond || !partner_open(MET) || !partner_open(GUNNER)) return;
	int away = partner_run()->active;
	bool gun = away == MET || (away != GUNNER && profile.host == MET);
	profile.host = gun ? GUNNER : MET;
	profile.pond = 2;
	profile_save();
}

void den_pond_frame(int u, int v) {
	den.bank = u >= -72 && u <= 48 && v <= -7;
	if (den.float_time) --den.float_time;
	if (den.news) --den.news;
	if (den.misses) --den.misses;
	if (den.pulse) --den.pulse;
	if (den.smile) --den.smile;
	if (++den.phase >= POND_PERIOD) den.phase = 0;
}

static void leave(void) {
	den.game = false;
	den.phase = 0;
	den.release = ~0u;
	den.misses = den.pulse = den.smile = den.news = 0;
}

void den_pond_play(void) {
	den_stop_play();
	den.news = 200;
	den.phase = 0;
	if (profile.pond < 2) {
		den.float_time = 34;
		if (!profile.pond) {
			profile.pond = 1;
			profile_save();
		}
		audio_sfx(SFX_THROW);
		return;
	}
	den.hits = den.misses = den.pulse = 0;
	den.game = true;
	den.phase = -POND_LEAD;
	den_pond_seats();
	den.was = ~0u;
	audio_sfx(SFX_CONFIRM);
}

static bool on_beat(void) { return abs(den.phase - POND_BEAT) <= HIT; }

void den_pond_keys(uint32_t now) {
	if (now & KEY_B) { leave(); return; }
	if (den.hits == PASSES && !den.smile) { leave(); return; }
	if ((now & KEY_A) && !den.pulse && den.hits < PASSES) {
		if (on_beat()) {
			den.pulse = 24;
			den.misses = 0;
			audio_sfx(SFX_SELECT);
			if (++den.hits == PASSES) {
				den.smile = 100;
				partner_care(profile.host, CARE_POND);
				profile.keepsakes |= profile.host == MET ? 1 : 2;
				profile_save();
			}
		} else {
			den.misses = 12;
			audio_sfx(SFX_CURSOR);
		}
	}
	den_walk_frame();
	if (den.phase == POND_BEAT && (!den.smile || den.smile > 80))
		audio_sfx(profile.host == MET ? SFX_PICKAXE : SFX_BUSTER);
	if (den.smile == 74) audio_sfx(SFX_RECOVER);
}

/* Use the sprite's own durations. The pick reaches the toy 36 ticks
 * into the swing, so start it four ticks before each new beat. */
void den_pond_pose(Anim *pose) {
	int t = den.phase;
	int windup = POND_BEAT - BN6_MET_IMPACT;
	if (profile.host == MET) {
		if (!den.smile && (t == windup || t == POND_PERIOD + windup))
			anim_play(pose, pose->spr, BN6_MET_SWING);
		else if (pose->done && pose->anim) anim_play(pose, pose->spr, 0);
	} else {
		if (!den.smile && t == POND_BEAT - 24) anim_play(pose, pose->spr, BN6_GUN_AIM);
		if (t == POND_BEAT && pose->anim == BN6_GUN_AIM) anim_play(pose, pose->spr, BN6_GUN_BURST);
		if (t == POND_BEAT + 14 && pose->anim == BN6_GUN_BURST) anim_play(pose, pose->spr, BN6_GUN_REST);
		if (pose->anim == BN6_GUN_REST && pose->done) anim_play(pose, pose->spr, 0);
	}
}

/* Keep the toy in flight even on a miss. Mettaur bounces it off
 * the head of the pick. Gunner sends it skimming across the water. */
static void pass(int u, int v, const Anim *toy, const Anim *glint) {
	bool met = profile.host == MET;
	int dir = den.facing, d = den.phase - POND_BEAT;
	int x = u + den.shore + dir * (met ? 24 : 19);
	int y = v - (met ? 22 : 36);
	int bx = u - 16, by = v - 50;
	int age = den.smile ? 100 - den.smile : 0;
	int a = den.phase < 0 ? 32 : abs(d);
	int arc = 1024 - (32 - a) * (32 - a);
	int height = met ? 40 : 13;
	int tx = x + dir * (met ? arc * 12 / 1024 : a * 2);
	int ty = y - height * arc / 1024;
	if (den.phase < 0) {
		int t = den.phase + POND_LEAD;
		tx = bx + (tx - bx) * t / POND_LEAD;
		ty = by + (ty - by) * t / POND_LEAD - t * (POND_LEAD - t) / 90;
	} else if (age > 14) {
		/* Ease the final toss back to its spot on the water. */
		int t = age - 14;
		if (t > 24) t = 24;
		tx += (bx - tx) * t / 24;
		ty += (by - ty) * t / 24;
	}
	if (!den.smile && den.phase >= -10) {
		bool lit = on_beat() && !den.pulse;
		int w = control_key_width(BTN_A);
		int k = x - w / 2;
		if (dir > 0 && w > 26) k -= (w - 26) / 2;
		if (dir < 0 && w > 26) k += (w - 26) / 2;
		control_key(k, v - 14 - (lit ? 2 : 0), BTN_A, lit);
		look_arrow(k - 10, v - 12, true);
		look_arrow(k + w + 3, v - 12, false);
	}
	if ((!den.smile || age < 22) && (den.pulse || (d >= 0 && d < 12)) && !glint->done)
		anim_draw(glint, x, y - 5, false, 0, 0);
	/* A bright rim keeps the tiny blue toy legible over the pond. */
	if (den.phase > -40 && age < 35) {
		anim_draw(toy, tx - 1, ty, false, SPRITE_WHITE, FX_HALF);
		anim_draw(toy, tx + 1, ty, false, SPRITE_WHITE, FX_HALF);
		anim_draw(toy, tx, ty - 1, false, SPRITE_WHITE, FX_HALF);
		anim_draw(toy, tx, ty + 1, false, SPRITE_WHITE, FX_HALF);
	}
	anim_draw(toy, tx, ty, false, 0, FX_HALF);
}

void den_pond_draw(int u, int v, const Anim *toy, const Anim *glint) {
	int x = u - 8, y = v - 50;
	if (den.game) { pass(u, v, toy, glint); return; }
	if (!profile.pond) {
		if (!glint->done) anim_draw(glint, x - 20, y, false, 0, 0);
		return;
	}
	int a = den.float_time;
	int dy = abs(den.phase - 32) / 8;
	anim_draw(toy, x - 8 - a, y - dy + a - a * (34 - a) / 11, false, 0, FX_HALF);
	if (profile.keepsakes & 1) anim_draw(toy, x - 42, y - 9 + dy, false, 0, FX_HALF);
	if (profile.keepsakes & 2) anim_draw(toy, x + 44, y - 9 + dy, false, 0, FX_HALF);
}

void den_pond_hints(int x, int y) {
	if (den.concert) return;
	if (den.game) {
		int w = control_hint_width(BTN_B, "QUIT") + 43;
		int u = x + 238 - w;
		look_panel(u, y + 2, w, 16);
		control_hint(u + 37, y + 4, BTN_B, "QUIT");
		char score[16];
		snprintf(score, sizeof score, "%d/%d", den.hits, PASSES);
		look_caps(u + 9, y + 7, score, den.misses ? LOOK_ORANGE : on_beat() ? LOOK_GOLD : LOOK_TEXT, LOOK_PANEL_SHADE);
	}
	const char *line = den_pond_status();
	if (!line) return;
	int width = look_text_width(line) + 18;
	look_box(x + 120 - width / 2, y + 118, width, 21, LOOK_NAVY);
	look_text(x + 120, y + 122, line, LOOK_PAGE, LOOK_NAVY_LO, TEXT_CENTER);
}
