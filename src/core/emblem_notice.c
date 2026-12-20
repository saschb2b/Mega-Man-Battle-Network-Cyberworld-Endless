/* A little matching chip socket. The field has a hold prompt, Records
 * already has its own SELECT prompt on the information strip. */
#include "navi_log.h"

#include "achievement_view.h"
#include "audio.h"
#include "controls_prompt.h"
#include "pet_panel.h"
#include "emblem_art.h"
#include "touch.h"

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

int emblem_notice_width(const EmblemNotice *n, bool field) {
	char title[20];
	label(title, sizeof title, n);
	int action = touch_shown() ? look_caps_width("TAP") : control_hint_width(BTN_START, "HOLD");
	int top = look_caps_width(title) + (field ? 10 + action : 0);
	int name = look_text_width(achievement_row(n->page, n->row).name);
	return 35 + (top > name ? top : name);
}

void emblem_notice_draw(const EmblemNotice *n, int x, int y, int hold) {
	AchievementRow r = achievement_row(n->page, n->row);
	int w = emblem_notice_width(n, hold >= 0);
	char title[20];
	label(title, sizeof title, n);
	for (int i = 0; i < EMBLEM_NOTICE_H; ++i) {
		int d = SDL_abs(i - 13), cut = d > 9 ? d - 9 : 0;
		fill_rect(x + cut, y + i, w - 2 * cut, 1, LOOK_CARD_DARK);
		if (d < 13) fill_rect(x + cut + 1, y + i, w - 2 * cut - 2, 1, LOOK_EDGE);
		if (d < 12) fill_rect(x + cut + 2, y + i, w - 2 * cut - 4, 1, i < 13 ? LOOK_NAVY_LO : LOOK_PANEL_SHADE);
	}
	emblem_slot(x + 3, y + 2, r, false, n->age);
	look_caps(x + 30, y + 5, title, LOOK_PANEL_GOLD, LOOK_CARD_DARK);
	look_text(x + 30, y + 13, r.name, LOOK_TEXT, LOOK_CARD_DARK, TEXT_LEFT);
	if (hold >= 0 && touch_shown()) {
		look_caps(x + w - 5 - look_caps_width("TAP"), y + 5, "TAP", LOOK_TEXT, LOOK_CARD_DARK);
	} else if (hold >= 0) {
		int k = x + w - control_key_width(BTN_START) - 5;
		look_caps(k - 3 - look_caps_width("HOLD"), y + 5, "HOLD", LOOK_TEXT, LOOK_CARD_DARK);
		control_key(k, y + 1, BTN_START, hold > 0);
	}
	if (hold > 0) fill_rect(x + 4, y + 24, (w - 8) * hold / EMBLEM_HOLD, 2, LOOK_PANEL_GOLD);
	if (n->age >= 8 && n->age < 26) {
		int t = 4 - (n->age - 8) / 5;
		fill_rect(x + 24 - t, y + 3, 2 * t + 1, 1, LOOK_TEXT);
		fill_rect(x + 24, y + 3 - t, 1, 2 * t + 1, LOOK_TEXT);
	}
}
