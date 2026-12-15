/* How the residents turn the fetch toy into two games. The act is the
 * clock. A missed beat costs nothing. See docs/game/virus-partner.md. */
#include "den.h"

#include <stdlib.h>
#include "audio.h"
#include "emu.h"
#include "director_home.h"
#include "pet_look.h"
#include "platform.h"
#include "save.h"

enum { MET = 1, GUNNER = 23, PERIOD = 64, HIT = 9, PASSES = 3 };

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
	den.phase = (den.phase + 1) % PERIOD;
}

static void leave(void) {
	den.game = false;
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
	den.was = ~0u;
	audio_sfx(SFX_CONFIRM);
}

static bool on_beat(void) { return abs(den.phase - PERIOD / 2) <= HIT; }

void den_pond_keys(uint32_t now) {
	if (now & KEY_B) { leave(); return; }
	if (den.hits == PASSES && !den.smile) { leave(); return; }
	if ((now & KEY_A) && !den.pulse && den.hits < PASSES) {
		if (on_beat()) {
			den.pulse = 24;
			den.misses = 0;
			audio_sfx(profile.host == MET ? SFX_PICKAXE : SFX_BUSTER);
			if (++den.hits == PASSES) {
				den.smile = 100;
				profile.keepsakes |= profile.host == MET ? 1 : 2;
				profile_save();
			}
		} else {
			den.misses = 12;
			audio_sfx(SFX_CURSOR);
		}
	}
	den_walk_frame();
	if (den.smile == 74) audio_sfx(SFX_RECOVER);
}

/* The bank sits at the top of a 240x160 picture. Keep the target over
 * water, between the pads and below the window's top edge. */
static void pass(int x, int y, const Anim *toy, const Anim *glint) {
	int at = den.hits * 25 - 38;
	int d = den.phase - PERIOD / 2;
	int height = 0, dx = 0;
	if (den.pulse) {
		dx = -25 * den.pulse / 24;
		height = den.pulse * (24 - den.pulse) / 10;
	} else if (!den.smile) {
		if (profile.host == MET) height = abs(d) * 2 / 3;
		else dx = (den.hits & 1 ? -d : d) * 2;
		look_arrow(x + at - 17, y - 7, true);
		look_arrow(x + at + 10, y - 7, false);
	}
	anim_draw(toy, x + at + dx, y - height, false, 0, FX_HALF);
	if (den.pulse || den.smile || on_beat())
		anim_draw(glint, x + at, y - 5, false, 0, 0);
}

void den_pond_draw(int u, int v, const Anim *toy, const Anim *glint) {
	int x = u - 8, y = v - 50;
	if (den.game) { pass(x, y, toy, glint); return; }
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
		look_panel(x + 54, y + 2, 182, 13);
		look_hint(x + 60, y + 5, "A", profile.host == MET ? "TAP" : "CATCH");
		look_hint(x + 181, y + 5, "B", "QUIT");
		char score[16];
		snprintf(score, sizeof score, "%d/%d", den.hits, PASSES);
		look_caps(x + 132, y + 6, score, den.misses ? LOOK_ORANGE : on_beat() ? LOOK_GOLD : LOOK_TEXT, LOOK_SHADE);
	}
	const char *line = den_pond_status();
	if (!line) return;
	int width = look_text_width(line) + 18;
	look_box(x + 120 - width / 2, y + 118, width, 21, LOOK_NAVY);
	look_text(x + 120, y + 122, line, LOOK_PAGE, LOOK_NAVY_LO, TEXT_CENTER);
}
