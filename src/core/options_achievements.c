/* Options and the run summary share this viewer. No input or read marks
 * in drawing. Moving off a row acknowledges it, never a whole page. */
#include "options.h"

#include "audio.h"
#include "controls_prompt.h"
#include "options_state.h"
#include "options_text.h"
#include "pet_panel.h"

enum { ROWS = 5, STEP = 13, TOP = 39 };
static struct {
	bool open;
	int page, at, top;
} A;

bool awards_open(void) { return A.open; }

static void focus(int page, int at) {
	A.page = page;
	A.at = at;
	if (at < A.top) A.top = at;
	if (at >= A.top + ROWS) A.top = at - ROWS + 1;
}

void options_achievements(void) {
	if (!achievements_available()) return;
	A.open = true;
	focus(0, 0);
	audio_sfx(SFX_SELECT);
	for (int p = 0; p < achievement_pages(); ++p)
		for (int i = 0; i < achievement_rows(p); ++i)
			if (achievement_row(p, i).fresh) { focus(p, i); return; }
}

void awards_close(void) {
	achievement_read(A.page, A.at);
	A.open = false;
	audio_sfx(SFX_CANCEL);
}

static void move_to(int turn, int row) {
	achievement_read(A.page, A.at);
	int pages = achievement_pages(), page = (A.page + turn + pages) % pages;
	int count = achievement_rows(page);
	focus(page, turn ? 0 : (row + count) % count);
	audio_sfx(SFX_CURSOR);
}

void awards_update(void) {
	if (btn_pressed(BTN_B)) awards_close();
	else if (btn_pressed(BTN_L) || btn_pressed(BTN_LEFT)) move_to(-1, 0);
	else if (btn_pressed(BTN_R) || btn_pressed(BTN_RIGHT)) move_to(1, 0);
	else if (btn_repeat(BTN_UP)) move_to(0, A.at - 1);
	else if (btn_repeat(BTN_DOWN)) move_to(0, A.at + 1);
}

void awards_tap(int x, int y) {
	if (x < 0 || x >= CORE_W || y < 0 || y >= CORE_H) return;
	if (y < 16) awards_close();
	else if (y < TOP) move_to(x < CORE_W / 2 ? -1 : 1, 0);
	else if (y < TOP + ROWS * STEP) {
		int row = (y - TOP) / STEP;
		if (row == 0 && A.top) move_to(0, A.top - 1);
		else if (row == ROWS - 1 && A.top + ROWS < achievement_rows(A.page)) move_to(0, A.top + ROWS);
		else move_to(0, A.top + row);
	}
}

void awards_describe(FILE *f) {
	AchievementRow r = achievement_row(A.page, A.at);
	fprintf(f, "awards %d/%d new %d\ncategory %s\naward %s\nprogress %d/%d\n", achievement_count(false),
		achievement_total(), achievement_count(true), achievement_page(A.page), r.name, r.value, r.target);
}

static void draw_row(int x, int y, int index) {
	AchievementRow r = achievement_row(A.page, index);
	char count[24];
	snprintf(count, sizeof count, "%d/%d", r.value, r.target);
	const char *state = r.fresh ? "NEW" : r.earned ? "DONE" : r.target == 1 ? "-" : count;
	if (A.at == index) {
		fill_rect(x + 13, y, 208, STEP, LOOK_NAVY_LO);
		look_cursor(x + 11, y + 2);
	}
	look_text(x + 24, y, r.name, A.at == index ? LOOK_GOLD : LOOK_TEXT, LOOK_SHADE, TEXT_LEFT);
	look_caps(x + 217 - look_caps_width(state), y + 3, state, r.fresh ? LOOK_GOLD : r.earned ? PET_CYAN : LOOK_TEXT, LOOK_SHADE);
}

void awards_draw(void) {
	int x = P.core_x, y = P.core_y, n = achievement_rows(A.page);
	pet_panel_draw(x, y, options_word(OW_ACHIEVEMENTS));
	char totals[32];
	snprintf(totals, sizeof totals, "%d/%d", achievement_count(false), achievement_total());
	look_caps(x + 226 - look_caps_width(totals), y + 5, totals, LOOK_GOLD, LOOK_GREEN_LO);
	look_arrow(x + 10, y + 22, false);
	look_arrow(x + 221, y + 22, true);
	look_text(x + 24, y + 19, achievement_page(A.page), LOOK_GOLD, LOOK_SHADE, TEXT_LEFT);
	control_shoulders(x + 215, y + 19, "PAGE");
	SDL_Rect box = { x + 7, y + 34, 226, 75 };
	look_window(box.x, box.y, box.w, box.h, 0, true);
	for (int i = 0; i < ROWS; ++i) draw_row(x, y + TOP + STEP * i, A.top + i);
	look_scroll(box, 0, A.top, ROWS, n);
	AchievementRow r = achievement_row(A.page, A.at);
	SDL_Rect info = look_info(x + 7, y + 110, 226, 44, NULL);
	fill_rect(info.x, info.y, info.w, info.h, LOOK_PAGE);
	look_wrapped(r.goal, info.x + 4, info.y + 2, info.w - 8, 3, LOOK_INK, LOOK_INK_SHADE);
}
