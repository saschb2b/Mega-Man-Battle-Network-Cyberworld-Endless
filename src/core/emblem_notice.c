/* Records' own notice of an Emblem, in a little matching chip socket: its
 * SELECT prompt stands on the information strip. In the field the capsule
 * tells one (src/director/emblem_news.h). */
#include "navi_log.h"

#include "achievement_view.h"
#include "audio.h"
#include "pet_panel.h"
#include "emblem_art.h"

void emblem_notice_tick(EmblemNotice *n) {
	if (n->count) {
		if (++n->age >= EMBLEM_NOTICE_FRAMES) n->count = 0;
		return;
	}
	n->count = achievement_notice(&n->page, &n->row);
	if (n->count) {
		n->age = 0;
		audio_sfx(SFX_GOT);
	}
}

static void label(char *s, size_t size, const EmblemNotice *n) {
	if (n->count > 1) snprintf(s, size, "%d EMBLEMS", n->count);
	else snprintf(s, size, "%s EMBLEM", achievement_grade(achievement_row(n->page, n->row).grade));
}

void emblem_notice_draw(const EmblemNotice *n, SDL_Rect in) {
	AchievementRow r = achievement_row(n->page, n->row);
	char title[20];
	label(title, sizeof title, n);
	int top = look_caps_width(title), name = look_text_width(r.name);
	int w = 35 + (top > name ? top : name), x = in.x + (in.w - w) / 2, y = in.y + (in.h - EMBLEM_NOTICE_H) / 2;
	for (int i = 0; i < EMBLEM_NOTICE_H; ++i) {
		int d = SDL_abs(i - 13), cut = d > 9 ? d - 9 : 0;
		fill_rect(x + cut, y + i, w - 2 * cut, 1, LOOK_CARD_DARK);
		if (d < 13) fill_rect(x + cut + 1, y + i, w - 2 * cut - 2, 1, LOOK_EDGE);
		if (d < 12) fill_rect(x + cut + 2, y + i, w - 2 * cut - 4, 1, i < 13 ? LOOK_NAVY_LO : LOOK_PANEL_SHADE);
	}
	emblem_slot(x + 3, y + 2, r, false, n->age);
	look_caps(x + 30, y + 5, title, LOOK_PANEL_GOLD, LOOK_CARD_DARK);
	look_text(x + 30, y + 13, r.name, LOOK_TEXT, LOOK_CARD_DARK, TEXT_LEFT);
	if (n->age >= 8 && n->age < 26) {
		int t = 4 - (n->age - 8) / 5;
		fill_rect(x + 24 - t, y + 3, 2 * t + 1, 1, LOOK_TEXT);
		fill_rect(x + 24, y + 3 - t, 1, 2 * t + 1, LOOK_TEXT);
	}
}
