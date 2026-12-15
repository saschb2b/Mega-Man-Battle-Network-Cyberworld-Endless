/* A call chip entering the folder. The garden and the chip stay in
 * the same places through the transfer. No input is held for it.
 * See docs/game/virus-partner.md, Choosing a partner. */
#include "den.h"

#include "bn6_expression.h"
#include "chips.h"
#include "data.h"
#include "pet_look.h"
#include "platform.h"
#include "save.h"
#include "second_art.h"
#include "text.h"

enum { CARD_W = 72, CARD_H = 86, FLIGHT = 8, FACE = 36 };

static void chip(int x, int y, int id) {
	int t = den.joined;
	look_card(x, y, CARD_W, CARD_H);
	fill_rect(x + 7, y + 5, 58, 50, LOOK_CARD_DARK);
	second_chip_art(id, x + 8, y + 6, 1);
	/* This is the icon used in the hand, and the letter is chip data.
	 * The arrows flank that letter only while it can change. */
	second_chip_icon(id, x + 7, y + 57);
	fill_rect(x + 26, y + 57, 40, 16, LOOK_CARD_DARK);
	char code[2] = { (char)(run_all_star() && t ? '*' : 'A' + den.code), 0 };
	look_text(x + 46, y + 59, code, LOOK_GOLD, LOOK_CARD_DARK, TEXT_CENTER);
	if (!t) {
		look_arrow(x + 28, y + 61, false);
		look_arrow(x + 56, y + 61, true);
	}
	if (t >= TEAM_LOCK && t < TEAM_LAND) {
		int d = t - TEAM_LOCK;
		fill_rect(x + 8, y + 6, 56, 48, rgba(210, 255, 255, 230 - d * 13));
		fill_rect(x + 8, y + 6 + d * 46 / (TEAM_LAND - TEAM_LOCK), 56, 2, LOOK_PAGE);
	}
	if (t >= TEAM_LOCK && den.place.in_use) look_corners(x - 1, y - 1, CARD_W + 2, CARD_H + 2);
}

static void pair(SDL_Rect r, int pal, int tick) {
	int x = r.x + r.w / 2, y = r.y + r.h / 2;
	den_scan(r, tick + TEAM_LAND);
	sprite_draw_frame(sprite_get(SPR_BATTLE, 0), 0, 0, x - 25, y + 15, false, 0, 0);
	if (tick < 0) return;
	int d = tick < 14 ? tick : 14;
	int size = 14 + 19 * d / 14;
	int v = y + 3 - d * (14 - d) / 8;
	anim_portrait(&den.pet, x + 23, v, size, pal, 255);
	if (tick < 14) anim_portrait(&den.pet, x + 23, v, size, SPRITE_WHITE, (14 - d) * 18);
	Sprite *star = sprite_get(SPR_HIT, BN6_FX_SPARKLE);
	if (tick / 2 < sprite_frame_count(star, 8))
		sprite_draw_frame(star, 8, tick / 2, x + 44, y - 4, false, 0, FX_HALF);
}

/* The resident lifts from the grass, shrinks to a bright point and
 * crosses the gap to the same picture the Custom screen will show. */
static void send(int x, int y, int dest, int pal) {
	int t = den.joined;
	int d = t < FLIGHT ? 0 : t - FLIGHT;
	int span = TEAM_LOCK - FLIGHT;
	int u = x + d * (dest - x) / span;
	int v = y - t * (TEAM_LOCK - t) / 10 - d;
	int size = FACE - d * (FACE - 6) / span;
	if (d) {
		for (int k = 1; k < 4; ++k)
			fill_rect(u - k * 7, v - 4 + k * 2, 5, 2, rgba(165, 255, 255, 245 - k * 44));
	}
	anim_portrait(&den.pet, u, v, size, pal, 255);
	if (t) anim_portrait(&den.pet, u, v, size, SPRITE_WHITE, 255 * t / TEAM_LOCK);
}

static void readout(int x, int y, int w, int form) {
	char info[40];
	if (den.editing && run_all_star()) snprintf(info, sizeof info, "All * this run");
	else if (den.editing && den.place.slot >= 0) {
		int n = partner_matches(den.place.slot, den.code);
		snprintf(info, sizeof info, "%d other %c chip%s", n, den.code + 'A', n == 1 ? "" : "s");
	} else {
		int id = partner_chip(den.ai, form);
		char name[32] = "";
		chips_name(id, name, sizeof name);
		snprintf(info, sizeof info, "%s  %c", name, run_all_star() ? '*' : 'A' + den.code);
	}
	fill_rect(x, y, w, 16, LOOK_NAVY_LO);
	look_text(x + w / 2, y + 2, info, LOOK_TEXT, LOOK_NAVY_LO, TEXT_CENTER);
}

void den_team_draw(int x, int y) {
	int form = partner_form_now(den.ai), pal = virus_palette(den.ai, form);
	char name[32], line[128];
	enemy_name(partner_id(den.ai, PET_V1), name, sizeof name);
	look_screen(x, y, CORE_W, CORE_H, "VIRUS PET CHIP");
	snprintf(line, sizeof line, "MEGA   %dMB", partner_mb(form));
	fill_rect(x + 226 - look_caps_width(line), y + 3, look_caps_width(line) + 8, 9, LOOK_BAND);
	look_caps(x + 230 - look_caps_width(line), y + 5, line, LOOK_GOLD, LOOK_BAND);
	SDL_Rect r = look_window(x + 7, y + 17, 146, 88, 14, false);
	snprintf(line, sizeof line, "%s  %s", name, partner_rank(form));
	look_text(x + 80, y + 20, line, LOOK_PAGE, LOOK_EDGE_LO, TEXT_CENTER);
	r.h -= 16;
	gfx_clip(&r);
	if (den.joined >= TEAM_LOCK && den.place.in_use) pair(r, pal, den.joined - TEAM_LAND);
	else den_garden_view((SDL_Rect){ 57, 36, r.w, r.h }, r, false);
	gfx_clip(NULL);
	chip(x + 160, y + 18, partner_chip(den.ai, form));
	if (den.joined < TEAM_LOCK) send(x + 80, r.y + 26, x + 196, pal);
	else if (!den.place.in_use) anim_portrait(&den.pet, x + 80, r.y + 26, FACE, pal, 255);
	readout(r.x, r.y + r.h, r.w, form);
	den_team_note(line, sizeof line);
	den_info(x + 7, y + 108, den_destination(), line);
}
