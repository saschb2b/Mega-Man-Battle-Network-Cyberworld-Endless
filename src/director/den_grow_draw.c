/* A goal per row. The same information page explains the highlighted
 * goal, the spare under the cursor and the final handoff. */
#include "den.h"

#include "chips.h"
#include "data.h"
#include "pet_look.h"
#include "platform.h"
#include "save.h"
#include "second_art.h"
#include "text.h"
#include "xchips_text.h"

static void meter(int x, int y, int have, int need) {
	int step = 48 / need;
	for (int k = 0; k < need; ++k) {
		int u = x + step * k;
		fill_rect(u, y, step - 1, 7, LOOK_NAVY_LO);
		if (k < have) {
			fill_rect(u, y, step - 1, 6, LOOK_GOLD);
			fill_rect(u, y, step - 1, 1, LOOK_PAGE);
		}
	}
}

static void portrait(int x, int y) {
	char name[32];
	int form = partner_form_now(den.ai);
	enemy_name(partner_id(den.ai, PET_V1), name, sizeof name);
	SDL_Rect f = look_window(x, y, 89, 88, 14, false);
	look_text(x + 44, y + 3, name, LOOK_TEXT, LOOK_EDGE_LO, TEXT_CENTER);
	gfx_clip(&f);
	int h = den.fed % 16;
	den_pet_portrait(x + 44, y + 46 - h * (16 - h) / 14, 41, virus_palette(den.ai, form), 255);
	gfx_clip(NULL);
	look_text(x + 44, y + 71, partner_rank(form), LOOK_GOLD, LOOK_SHADE, TEXT_CENTER);
}

/* a form of its own already: what it brings on a dive, and to take it up again where another is in use */
static void learned(int x, int y) {
	char line[32];
	int ai = den.ai, f = den.goal;
	PartnerBlow blow = partner_blow(ai, f);
	snprintf(line, sizeof line, "%d HP   %dMB", partner_max(ai, f), partner_mb(f));
	look_text(x, y + 4, line, LOOK_TEXT, LOOK_PANEL_SHADE, TEXT_CENTER);
	if (blow.power) {
		snprintf(line, sizeof line, "Power %d", blow.power);
		look_text(x, y + 36, xchips_text_reach(blow.reach), LOOK_TEXT, LOOK_PANEL_SHADE, TEXT_CENTER);
	} else xchips_text_call(line, sizeof line, ai, f);
	look_text(x, y + 20, line, LOOK_TEXT, LOOK_PANEL_SHADE, TEXT_CENTER);
	bool now = partner_form_now(ai) == f;
	if (!now) look_cursor(x - 51, y + 54);
	look_text(x, y + 52, now ? "Earned" : "Use form", now ? LOOK_GOLD : LOOK_TEXT, LOOK_PANEL_SHADE, TEXT_CENTER);
}

static void goals(int x, int y) {
	const PartnerGrowth *g = &profile.growth[den.ai];
	int f = den.goal;
	bool ready = partner_ready(den.ai, f), seen = partner_learned(den.ai, f);
	portrait(x, y);
	x += 92;
	look_panel(x, y, 134, 88);
	look_pill(x + 3, y + 3, 128);
	if (partner_target(den.ai, PET_V3)) {
		look_arrow(x + 11, y + 7, false);
		look_arrow(x + 116, y + 7, true);
	}
	look_text(x + 67, y + 4, partner_rank(f), LOOK_TEXT, LOOK_EDGE_LO, TEXT_CENTER);
	if (seen) { learned(x + 67, y + 17); return; }
	static const char *const labels[] = { "Care", "Chips", "Feat", "Evolve" };
	for (int k = 0; k < GROW_ROWS; ++k) {
		int v = y + 21 + 16 * k;
		if (den.row == k) look_cursor(x + 5, v + 2);
		SDL_Color c = k == GROW_CHANGE && !ready ? LOOK_DIM : den.row == k ? LOOK_GOLD : LOOK_TEXT;
		look_text(x + 19, v, labels[k], c, LOOK_PANEL_SHADE, TEXT_LEFT);
	}
	meter(x + 77, y + 24, partner_care_count(den.ai), CARE_NEEDED);
	meter(x + 77, y + 40, g->food, partner_food(f));
	bool done = (g->feats & (1u << f)) != 0;
	look_text(x + 125, y + 53, done ? "Done" : "--", done ? LOOK_GOLD : LOOK_TEXT, LOOK_PANEL_SHADE, TEXT_RIGHT);
	if (ready) look_tag(x + 78, y + 72, 47, 8, "READY", LOOK_BAND);
}

static void pack(int x, int y) {
	const DenSpare *s = den_spare(den.pick);
	int need = partner_food(den.goal);
	int count = profile.growth[den.ai].food;
	look_panel(x, y, 75, 88);
	if (s) {
		fill_rect(x + 8, y + 6, 58, 50, LOOK_CARD_DARK);
		second_chip_art(s->id, x + 9, y + 7, 1);
		char line[32];
		int gain = s->id == den_favorite(den.ai) && need - count > 1 ? 2 : 1;
		snprintf(line, sizeof line, "%d/%d +%d", count, need, gain);
		look_text(x + 37, y + 58, line, LOOK_GOLD, LOOK_PANEL_SHADE, TEXT_CENTER);
	} else den_pet_portrait(x + 37, y + 39, 43, virus_palette(den.ai, partner_form_now(den.ai)), 255);
	meter(x + 14, y + 74, count, need);
	x += 78;
	SDL_Rect r = look_window(x, y, 148, 88, 0, den.food > 5);
	if (!s) { look_text(x + 74, y + 38, "No spares", LOOK_TEXT, LOOK_SHADE, TEXT_CENTER); return; }
	int first = den.pick > 4 ? den.pick - 4 : 0;
	for (int k = 0; k < 5 && k + first < den.food; ++k) {
		char name[32], code[10];
		const DenSpare *spare = den_spare(k + first);
		chips_name(spare->id, name, sizeof name);
		snprintf(code, sizeof code, "%c %2u", spare->code == 26 ? '*' : 'A' + spare->code, spare->count);
		int v = y + 6 + k * 16;
		bool on = k + first == den.pick;
		if (on) look_cursor(x + 5, v + 2);
		SDL_Color c = on ? LOOK_GOLD : LOOK_TEXT;
		look_text(x + 18, v, name, c, LOOK_SHADE, TEXT_LEFT);
		look_text(r.x + r.w - 3, v, code, c, LOOK_SHADE, TEXT_RIGHT);
	}
	if (den.food > 5) look_scroll(r, den.pick, first, 5, den.food);
}

void den_grow_draw(int x, int y) {
	char line[128];
	bool bag = den.page != DEN_GOALS;
	look_screen(x, y, CORE_W, CORE_H, bag ? "FEED SPARE CHIPS" : "GROWTH");
	if (bag) pack(x + 7, y + 17);
	else goals(x + 7, y + 17);
	const char *tag = den_goal_note(line, sizeof line);
	den_info(x + 7, y + 108, tag, line);
}
