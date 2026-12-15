/* A living portrait, the two paths and the last trip on BN's PET. */
#include "den.h"

#include <stdio.h>
#include "data.h"
#include "director.h"
#include "pet_look.h"
#include "platform.h"
#include "save.h"
#include "text.h"

static int hop(void) {
	if (den.play <= 60) return 0;
	int t = (100 - den.play) % 20;
	return t * (20 - t) / 10;
}

static void portrait(int x, int y, const PartnerTrip *t) {
	/* Both faces come out of the ROM. A little give and take as they
	 * play, then back to the same spot. */
	int h = hop();
	if (den.play) {
		Sprite *me = sprite_get(SPR_BATTLE, 0);
		sprite_draw_frame(me, 0, 0, x - 19, y - h / 3, false, 0, 0);
	}
	anim_draw(&den.pet, x + (den.play ? 16 : 0) - h / 2, y - h, false, t->form, 0);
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

static void card(int x, int y, const PartnerTrip *t, const PartnerHistory *h) {
	char name[32], line[64];
	enemy_name(partner_id(den.ai, PET_V1), name, sizeof name);
	bool active = den.ai == partner_run()->active;
	look_window(x, y, 226, 72, 12, false);
	look_arrow(x + 5, y + 5, false);
	look_arrow(x + 213, y + 5, true);
	snprintf(line, sizeof line, "%s  %s%s", name, partner_rank(t->form), active ? "   PARTNER" : "");
	look_text(x + 113, y + 3, line, active ? LOOK_GOLD : LOOK_TEXT, LOOK_EDGE_LO, TEXT_CENTER);
	portrait(x + 42, y + 65, t);
	if (den.action == DEN_STORY) {
		look_caps(x + 84, y + 21, "FORMS REACHED", LOOK_TEXT, LOOK_SHADE);
		tree(x + 84, y + 33, h->forms | t->forms | 1, t->form);
		return;
	}
	int max = partner_max(den.ai, t->form);
	snprintf(line, sizeof line, "HP %d/%d    %dMB", t->forms ? t->hp : max, max, partner_mb(t->form));
	look_text(x + 84, y + 21, line, LOOK_TEXT, LOOK_SHADE, TEXT_LEFT);
	snprintf(line, sizeof line, "%d battles   %d KOs", t->battles, t->finishes);
	look_text(x + 84, y + 35, line, LOOK_TEXT, LOOK_SHADE, TEXT_LEFT);
	snprintf(line, sizeof line, "Call   %c   %s", den.code + 'A', active ? "Ready" : "In den");
	look_text(x + 84, y + 49, line, LOOK_GOLD, LOOK_SHADE, TEXT_LEFT);
}

static void actions(int x, int y) {
	static const char *const row[] = { "Play", "Team up", "Record" };
	for (int k = 0; k < DEN_ACTIONS; ++k) {
		int l = x + 76 * k;
		if (den.action == k) { look_button(l, y, 73, 15); look_cursor(l + 4, y + 2); }
		else look_pill(l, y + 1, 73);
		look_text(l + 41, y + 1, row[k], LOOK_TEXT, LOOK_SHADE, TEXT_CENTER);
	}
}

static void journal(char *out, size_t n, const PartnerHistory *h) {
	if (!h->runs) { snprintf(out, n, "First trip together!|Gold marks this form."); return; }
	const char *end = h->end == PET_WON ? "Cleared" : h->end == PET_LEFT ? "Retired" : "Deleted";
	snprintf(out, n, "%u runs %u calls %u KOs|%u bosses  %s %s", h->runs, h->calls, h->finishes, h->guardians, partner_rank(h->last_form), end);
}

static void note(int x, int y, const PartnerTrip *t, const PartnerHistory *h) {
	char line[128];
	const char *title = "NEXT FORM";
	if (den.action == DEN_STORY) { journal(line, sizeof line, h); title = "DEN RECORD"; }
	else if (den.play) { snprintf(line, sizeof line, "%s", den_reaction(den.ai, t->visits)); title = "PLAY TIME"; }
	else if (den.joined) {
		snprintf(line, sizeof line, "You're a team!|Call it to your row.");
		title = "PARTNER CHIP";
	} else if (den.editing) {
		snprintf(line, sizeof line, "Left/Right   Code %c|A   Team up      B   Cancel", den.code + 'A');
		title = "PICK A CODE";
	} else if (den.action == DEN_TEAM) {
		snprintf(line, sizeof line, "One Mega slot. 4 sec.|A   Pick a chip code.");
		title = "PARTNER CHIP";
	} else partner_goal(t, line, sizeof line);
	SDL_Rect f = look_info(x, y, 226, 44, title);
	look_wrapped(line, f.x + 4, f.y + 2, f.w - 8, 2, LOOK_INK, LOOK_INK_SHADE);
}

void director_draw_den(void) {
	int x = P.core_x, y = P.core_y;
	if (den.flash) {
		anim_draw(&den.pet, x + 120, y + 75, false, partner_run()->family[den.ai].form, den.flash % 14 >= 9 ? FX_FLASH : 0);
	}
	if (!den.up) { den_walk_draw(); return; }
	const PartnerTrip *t = &partner_run()->family[den.ai];
	const PartnerHistory *h = &profile.den[den.ai];
	look_screen(x, y, CORE_W, CORE_H, "VIRUS DEN");
	look_hint(x + 156, y + 5, "L R", "FAMILY");
	card(x + 7, y + 17, t, h);
	actions(x + 7, y + 91);
	note(x + 7, y + 110, t, h);
	look_fade_in(x, y, CORE_W, CORE_H, den.ticks);
}
