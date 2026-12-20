/* The player's shortcut into the Navi Log. Only a new press while the
 * notice is visible can open it. Count displayed frames, including
 * at fast forward, and give the last press time to finish. */
#include "emblem_popup.h"

#include "achievement_view.h"
#include "director.h"
#include "emu.h"
#include "gfx.h"
#include "pet_options.h"
#include "platform.h"

static EmblemNotice pop;
static int holding;
static bool tap, hush;
static uint64_t last;

void emblem_popup_close(void) {
	if (pop.count) platform_picture_taps(false);
	pop.count = holding = 0;
	tap = hush = false;
}

void emblem_popup_frame(bool field) {
	if (!field || director_cover() != COVER_NONE) {
		if (pop.count) {
			bool interrupted = holding != 0;
			emblem_popup_close();
			hush = interrupted;
		}
		return;
	}
	if (last == P.frame || holding) return;
	last = P.frame;
	bool visible = pop.count != 0;
	emblem_notice_tick(&pop);
	if (visible != (pop.count != 0)) platform_picture_taps(!visible);
}

enum { LEFT = 4, TOP = CORE_H - EMBLEM_NOTICE_H - 17 };

static int left(void) {
	int d = pop.age < 8 ? 8 - pop.age : pop.age - (EMBLEM_NOTICE_FRAMES - 8);
	return LEFT - (d > 0 ? d * d * 2 : 0);
}

static bool tapped(void) {
	int x, y;
	if (!platform_tap(&x, &y)) return false;
	x -= P.core_x + left();
	y -= P.core_y + TOP;
	return x >= 0 && x < emblem_notice_width(&pop, true) && y >= 0 && y < EMBLEM_NOTICE_H;
}

bool emblem_popup_input(void) {
	tap = false;
	hush = hush && btn_held(BTN_START);
	if (!pop.count) return false;
	if (!tapped()) {
		if (!holding && !btn_pressed(BTN_START)) return false;
		if (!btn_held(BTN_START)) {
			holding = 0;
			tap = true;
			return false;
		}
		if (pop.age < 8 || pop.age > EMBLEM_NOTICE_FRAMES - 8) pop.age = 8;
		if (++holding < EMBLEM_HOLD) return false;
	}
	pet_navi_log_open(&pop);
	emblem_popup_close();
	return true;
}

uint32_t emblem_popup_keys(uint32_t keys) {
	if (holding || hush) return keys & ~(uint32_t)KEY_START;
	return tap ? keys | KEY_START : keys;
}

void emblem_popup_draw(void) {
	if (!pop.count || director_cover() != COVER_NONE) return;
	gfx_clip(&(SDL_Rect){ P.core_x, P.core_y, CORE_W, CORE_H });
	emblem_notice_draw(&pop, P.core_x + left(), P.core_y + TOP, holding);
	gfx_clip(NULL);
}

void emblem_popup_describe(FILE *f) {
	fprintf(f, "emblemnotice %s\nemblemage %d\nemblemhold %d\n", pop.count ?
		achievement_row(pop.page, pop.row).name : "off", pop.count ? pop.age : 0, holding);
}
