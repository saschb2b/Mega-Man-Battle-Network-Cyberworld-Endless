/* A living portrait, the two paths and the last trip on BN's PET. */
#include "den.h"

#include <stdio.h>
#include "album.h"
#include "den_game.h"
#include "den_habitat.h"
#include "controls_prompt.h"
#include "data.h"
#include "director.h"
#include "jukebox.h"
#include "jukebox_draw.h"
#include "pet_look.h"
#include "platform.h"
#include "save.h"
#include "text.h"

static int hop(void) {
	if (den.play <= 60) return 0;
	int t = (100 - den.play) % 20;
	return t * (20 - t) / 10;
}

void den_pet_portrait(int x, int y, int size, int pal, int alpha) {
	virus_portrait(&den.pet, den.ai, den.ticks, (SDL_Point){ x, y }, size, pal, alpha);
}

static void portrait(int x, int y, const PartnerTrip *t) {
	/* Both faces come out of the ROM. A little give and take as they
	 * play, then back to the same spot. */
	int h = hop();
	if (den.play) {
		Sprite *me = sprite_get(SPR_BATTLE, 0);
		sprite_draw_frame(me, 0, 0, x - 19, y - h / 3, false, 0, 0);
	}
	den_pet_portrait(x + (den.play ? 14 : 0) - h / 2, y - 18 - h, den.play ? 33 : 44, virus_palette(den.ai, t->form), 255);
}

static void tree(int x, int y, unsigned seen, int form) {
	static const int dx[] = { 0, 23, 50, 93, 50, 93 };
	static const int dy[] = { 8, 8, 0, 0, 16, 16 };
	fill_rect(x + 16, y + 13, 6, 1, LOOK_SHADE);
	fill_rect(x + 44, y + 5, 1, 17, LOOK_SHADE);
	for (int k = 0; k < 2; ++k) {
		fill_rect(x + 44, y + 5 + k * 16, 4, 1, LOOK_SHADE);
		fill_rect(x + 82, y + 5 + k * 16, 9, 1, LOOK_SHADE);
	}
	for (int f = PET_V1; f < PARTNER_FORMS; ++f) {
		SDL_Color c = f == form ? LOOK_GOLD : seen & (1u << f) ? LOOK_TEXT : LOOK_DIM;
		look_text(x + dx[f], y + dy[f], partner_rank(f), c, LOOK_EDGE_LO, TEXT_LEFT);
	}
}

static void details(int x, int y, const PartnerTrip *t, bool active) {
	char line[40];
	int max = partner_max(den.ai, t->form);
	snprintf(line, sizeof line, "%d/%d", t->forms ? t->hp : max, max);
	look_caps(x, y, "HP", LOOK_GOLD, LOOK_SHADE);
	look_text(x, y + 7, line, LOOK_TEXT, LOOK_SHADE, TEXT_LEFT);
	snprintf(line, sizeof line, "%c   %dMB", run_all_star() ? '*' : den.code + 'A', partner_mb(t->form));
	look_caps(x, y + 28, active ? den_destination() : den_land_name(den_native(den.ai)), LOOK_GOLD, LOOK_SHADE);
	look_text(x, y + 36, line, LOOK_TEXT, LOOK_SHADE, TEXT_LEFT);
}

static void last_dance(int x, int y, const PartnerTrip *t) {
	const JukeSong *s = album_saved(profile.danced[den.ai - 1]);
	if (s) {
		int left = x - (look_text_width(s->title) + 10) / 2;
		jukebox_note(left, y + 3, LOOK_GOLD);
		look_text(left + 10, y, s->title, LOOK_TEXT, LOOK_SHADE, TEXT_LEFT);
		return;
	}
	char line[40];
	snprintf(line, sizeof line, "%u fight%s  %u KOs", t->battles, t->battles == 1 ? "" : "s", t->finishes);
	look_text(x, y, line, LOOK_TEXT, LOOK_SHADE, TEXT_CENTER);
}

static void card(int x, int y, const PartnerTrip *t, const PartnerHistory *h) {
	char name[32], line[64];
	enemy_name(partner_id(den.ai, PET_V1), name, sizeof name);
	bool active = den.ai == partner_run()->active;
	SDL_Rect f = look_window(x, y, 155, 88, 14, false);
	look_arrow(x + 5, y + 5, false);
	look_arrow(x + 142, y + 5, true);
	snprintf(line, sizeof line, "%s %s", name, partner_rank(t->form));
	look_text(x + 77, y + 3, line, LOOK_PAGE, LOOK_EDGE_LO, TEXT_CENTER);
	if (den.action == DEN_STORY) {
		look_caps(x + 12, y + 24, "FORMS", LOOK_GOLD, LOOK_SHADE);
		look_caps(x + 75, y + 24, den_mood(den.ai), LOOK_TEXT, LOOK_SHADE);
		tree(x + 11, y + 35, h->forms | t->forms | 1, t->form);
		last_dance(x + 77, y + 66, t);
		return;
	}
	gfx_clip(&f);
	portrait(x + 38, y + 70, t);
	details(x + 71, y + 25, t, active);
	gfx_clip(NULL);
}

static void actions(int x, int y) {
	static const char *const row[] = { "Play", "Team", "Diary", "Grow" };
	look_panel(x, y, 68, 88);
	for (int k = 0; k < DEN_ACTIONS; ++k) {
		int top = y + 7 + k * 20;
		bool on = den.action == k;
		bool ready = k == DEN_GROW && partner_ready(den.ai, den_goal(den.ai));
		if (on) look_cursor(x + 4, top + 2);
		const char *label = k == DEN_PLAY && !den_game_name(den.ai) ? "Pet" : row[k];
		look_text(x + 17, top, label, on || ready ? LOOK_GOLD : LOOK_TEXT, LOOK_PANEL_SHADE, TEXT_LEFT);
		if (ready) look_caps(x + 57, top + 3, "!", LOOK_GOLD, LOOK_PANEL_SHADE);
	}
}

void den_info(int x, int y, const char *title, const char *line) {
	SDL_Rect f = look_info(x, y, 226, 46, "INFORMATION");
	int w = look_caps_width(title) + 10;
	look_tag(x + 223 - w, y + 1, w, 7, title, LOOK_BAND);
	fill_rect(f.x + 1, f.y + 1, f.w - 2, f.h - 1, LOOK_PAGE);
	control_info(line, f.x + 6, f.y + 4, f.w - 12, 2);
}

void den_screen(int x, int y, const char *title) {
	enum { AFTER = 8, STRIPES = 40 };   /* the gap past the title, and what the band's stripes keep */
	look_screen(x, y, CORE_W, CORE_H, title);
	const char *tag = den_lasts();
	int at = 16 + look_title_width(title) + AFTER, end = tag ? at + look_caps_width(tag) : 0;
	if (!tag || end > CORE_W - STRIPES) return;
	look_band_space(x, y, CORE_W, title, end);
	look_caps(x + at, y + 6, tag, LOOK_WEEK, LOOK_GREEN_LO);
}

void director_draw_den(void) {
	if (jukebox_shown()) return;
	den_arrival_draw();
	int x = P.core_x, y = P.core_y;
	if (den.game) { den_game_draw(x, y); return; }
	if (!den.up) { den_walk_draw(); return; }
	if (den.page == DEN_TRANSFORM) { den_evolve_draw(x, y); return; }
	if (den.page) { den_grow_draw(x, y); return; }
	if (den.editing || den.joined) { den_team_draw(x, y); return; }
	PartnerTrip shown = partner_run()->family[den.ai];
	shown.form = (uint8_t)partner_form_now(den.ai);
	const PartnerTrip *t = &shown;
	const PartnerHistory *h = &profile.den[den.ai];
	den_screen(x, y, "VIRUS DEN");
	card(x + 7, y + 17, t, h);
	actions(x + 165, y + 17);
	char line[128];
	const char *title = den_note(line, sizeof line, t, h);
	den_info(x + 7, y + 108, title, line);
	look_fade_in(x, y, CORE_W, CORE_H, den.ticks);
}
