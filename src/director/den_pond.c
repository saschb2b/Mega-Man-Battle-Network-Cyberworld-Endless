/* A toy left on the water brings a resident to the bank next act.
 * The invitation is a second entrance to its game. */
#include "den.h"

#include <stdlib.h>
#include "audio.h"
#include "bn6.h"
#include "bn6_families.h"
#include "director_home.h"
#include "den_game.h"
#include "pet_look.h"
#include "save.h"

void den_pond_home(void) {
	if (!profile.pond) return;
	int away = partner_run()->active;
	int first = den_host_index(profile.host);
	/* Start just after the last guest. Leave the travelling partner
	 * with MegaMan unless it is the only resident who can play. */
	int host = 0;
	for (int i = 1; i <= DEN_GAMES; ++i) {
		int ai = den_host((first + i) % DEN_GAMES);
		if (partner_open(ai)) {
			host = ai;
			if (ai != away) break;
		}
	}
	if (!host) return;
	profile.host = (uint8_t)host;
	profile.pond = 2;
	profile_save();
}

void den_pond_frame(int u, int v) {
	den.bank = u >= -72 && u <= 48 && v >= -52 && v <= -7;
	if (den.float_time) --den.float_time;
	if (den.news) --den.news;
	den.phase = (den.phase + 1) % 64;
}

void den_pond_play(void) {
	if (profile.pond == 2 && partner_open(profile.host) && den_game_name(profile.host)) {
		den_game_open(profile.host);
		return;
	}
	den_stop_play();
	den.news = 200;
	den.phase = 0;
	den.float_time = 34;
	if (!profile.pond) {
		profile.pond = 1;
		profile_save();
	}
	audio_sfx(SFX_THROW);
}

void den_pond_draw(int u, int v, const Anim *toy, const Anim *glint) {
	int x = u - 8, y = v - 50;
	int dy = abs(den.phase - 32) / 8;
	if (profile.pond) {
		int a = den.float_time;
		anim_draw(toy, x - 8 - a, y - dy + a - a * (34 - a) / 11, false, 0, FX_HALF);
	} else if (!glint->done) anim_draw(glint, x - 20, y, false, 0, 0);
	if (profile.keepsakes & 1) {
		bool rare = profile.dig_best >= RARE_DEPTH;
		anim_draw(toy, x - 42, y - 9 + dy, false, 0, rare ? 0 : FX_HALF);
		if (rare && !glint->done) anim_draw(glint, x - 38, y - 17 + dy, false, 0, 0);
	}
	if (profile.keepsakes & 2) anim_draw(toy, x + 44, y - 9 + dy, false, 0, FX_HALF);
	if (profile.keepsakes & 4)
		sprite_draw_frame(sprite_get(SPR_OBJECT, BN6_FLAME_SPRITE), 0, den.phase / 4 % 4, x + 12, y - 9 + dy, false, 0, FX_HALF);
	if (profile.keepsakes & 8)
		sprite_draw_frame(sprite_get(SPR_VIRUS, CASTLE), BN6_BLADE_IDLE, den.phase / 7 % 4, x - 35, y + 9 - dy, false, 0, FX_HALF);
	if (profile.keepsakes & 16)
		sprite_draw_frame(sprite_get(SPR_VIRUS, SCHOOL), BN6_FISH_SIGHT, den.phase / 5 % 2, x + 27, y - 2 - dy, false, 0, FX_HALF);
	den_trip_keepsakes(x, y, dy);
}

void den_pond_hints(int x, int y) {
	if (den.concert || den.game) return;
	const char *line = den_pond_status();
	if (!line) return;
	int width = look_text_width(line) + 18;
	look_box(x + 120 - width / 2, y + 118, width, 21, LOOK_NAVY);
	look_text(x + 120, y + 122, line, LOOK_PAGE, LOOK_NAVY_LO, TEXT_CENTER);
}
