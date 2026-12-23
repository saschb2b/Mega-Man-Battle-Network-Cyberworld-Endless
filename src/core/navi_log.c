/* The Navi Log. Focus and read marks belong to input. The large card
 * shows the subject even before its socket lights up. */
#include "navi_log.h"

#include "achievement_view.h"
#include "audio.h"
#include "controls_prompt.h"
#include "replay_gallery.h"
#include "duel_record.h"
#include "pet_panel.h"
#include "pixfont.h"
#include "emblem_art.h"
#include "emblem_text.h"

enum { GRID_X = 80, GRID_Y = CW_BATTLE_CLIPS ? 40 : 35, GRID_W = 148, STEP = CW_BATTLE_CLIPS ? 24 : 27, WORD_W = 175 };
/* A mark a page on the window's lower edge, the open page's as wide again */
enum { MARKS_Y = 88, MARK = 5, MARK_STEP = 9 };
static struct {
	bool open, memory;
	int page, at, tick, navigator;
} A;

bool navi_log_shown(void) { return A.open; }
static int columns(void) { return (achievement_rows(A.page) + 1) / 2; }
static int row_size(int line) { return line ? achievement_rows(A.page) - columns() : columns(); }
static AchievementRow selected(void) { return achievement_row(A.page, A.at); }

static void focus(int page, int at) {
	A.memory = false;
	A.page = page;
	A.at = at;
	A.tick = 0;
}

static bool find_new(void) {
	for (int p = 0; p < achievement_pages(); ++p)
		for (int i = 0; i < achievement_rows(p); ++i) {
			AchievementRow r = achievement_row(p, i);
			if (r.fresh) { focus(p, i); return true; }
			if (r.pinned) focus(p, i);
		}
	return false;
}

void navi_log_open(int navigator) { navi_log_open_notice(navigator, NULL); }

void navi_log_open_notice(int navigator, const EmblemNotice *notice) {
	A.navigator = navigator;
	A.open = true;
#ifdef CW_DESKTOP
	platform_picture_taps(true);
#endif
	if (notice && notice->count && achievements_available()) {
		focus(notice->page, notice->row);
		audio_sfx(SFX_SELECT);
		return;
	}
	focus(0, 0);
	bool fresh = achievements_available() && find_new();
	audio_sfx(fresh ? SFX_GOT : SFX_SELECT);
}

void navi_log_close(void) {
	if (gallery_back()) return;
	if (gallery_open()) gallery_toggle();
#ifdef CW_DESKTOP
	platform_picture_taps(false);
#endif
	if (achievements_available()) achievement_read(A.page, A.at);
	A.open = false;
	audio_sfx(SFX_CANCEL);
}

static void move_to(int page, int at) {
	achievement_read(A.page, A.at);
	focus(page, at);
	audio_sfx(SFX_CURSOR);
}

static void turn_to(int page) {
	int pages = achievement_pages();
	move_to((page + pages) % pages, 0);
}

/* Where the marks begin, all of them in the middle under the grid */
static int marks_left(void) { return GRID_X + (GRID_W - MARK_STEP * achievement_pages() - MARK + MARK_STEP - MARK) / 2; }

static int mark_at(int x) {
	int at = x - marks_left(), open = MARK_STEP * A.page;
	if (at >= open + MARK_STEP + MARK) at -= MARK;
	else if (at >= open) return A.page;
	return SDL_clamp(at / MARK_STEP, 0, achievement_pages() - 1);
}

static void choose(void) {
	if (!selected().earned) {
		achievement_pin(A.page, A.at);
		audio_sfx(selected().pinned ? SFX_CHIP_SELECT : SFX_CANCEL);
		return;
	}
	achievement_read(A.page, A.at);
	if (A.memory && achievement_count(true)) find_new();
	else A.memory = !A.memory;
	A.tick = 0;
	audio_sfx(A.memory ? SFX_DESC_OPEN : SFX_DESC_CLOSE);
}

static void toggle(void) {
	gallery_toggle();
	audio_sfx(SFX_SELECT);
}

void navi_log_update(void) {
	if (A.tick < 60) ++A.tick;
	if (btn_pressed(BTN_B)) { navi_log_close(); return; }
#ifdef CW_DESKTOP
	int x, y;
	if (platform_tap(&x, &y)) {
		navi_log_tap(x - P.core_x, y - P.core_y);
		return;
	}
#endif
	if (CW_BATTLE_CLIPS && (!gallery_open() || gallery_grid()) && btn_pressed(BTN_SELECT)) {
		toggle();
		return;
	}
	if (gallery_open()) { gallery_update(); return; }
	if (!achievements_available()) return;
	int line = A.at / columns(), base = line * columns(), n = row_size(line), col = A.at - base;
	if (btn_repeat(BTN_L)) turn_to(A.page - 1);
	else if (btn_repeat(BTN_R)) turn_to(A.page + 1);
	else if (btn_repeat(BTN_LEFT)) move_to(A.page, base + (col + n - 1) % n);
	else if (btn_repeat(BTN_RIGHT)) move_to(A.page, base + (col + 1) % n);
	else if (btn_repeat(BTN_UP) || btn_repeat(BTN_DOWN)) {
		int other = 1 - line;
		move_to(A.page, other * columns() + SDL_min(col, row_size(other) - 1));
	} else if (btn_pressed(BTN_A)) choose();
}

/* In the window: its heading turns the page, then the sockets, and on the
 * lower edge the marks */
static void tap_sheet(int x, int y) {
	if (y < GRID_Y) {
		turn_to(A.page + (x < GRID_X + GRID_W / 2 ? -1 : 1));
		return;
	}
	if (y >= GRID_Y + 2 * STEP) {
		if (mark_at(x) != A.page) turn_to(mark_at(x));
		return;
	}
	int line = (y - GRID_Y) / STEP;
	int at = line * columns() + SDL_min(x - GRID_X, GRID_W - 1) * row_size(line) / GRID_W;
	if (at == A.at) choose();
	else move_to(A.page, at);
}

void navi_log_tap(int x, int y) {
	if (x < 0 || x >= CORE_W || y < 0 || y >= CORE_H) return;
	if (gallery_open() && !gallery_grid()) { gallery_tap(x, y); return; }
	if (CW_BATTLE_CLIPS && y >= 15 && y < 31 && x >= GRID_X - LOOK_FRAME) {
		int span = control_toggle_span(GRID_W, BTN_SELECT, gallery_open() ? "EMBLEMS" : "REPLAYS");
		if (gallery_open() ? x < GRID_X + span : x >= GRID_X + GRID_W - span) toggle();
		return;
	}
	if (y < 15) navi_log_close();
	else if (gallery_open()) gallery_tap(x, y);
	else if (!achievements_available()) navi_log_close();
	else if (x >= GRID_X && y < MARKS_Y + 6) tap_sheet(x, y);
	else choose();
}

static bool rival_goal(int id) { return id == AC_DUEL || id == AC_PROTO; }

void navi_log_describe(FILE *f) {
	if (gallery_open()) { gallery_describe(f); return; }
	AchievementRow r = selected();
	int overflow = 0;
	for (int p = 0; p < achievement_pages(); ++p)
		for (int i = 0; i < achievement_rows(p); ++i) {
			AchievementRow item = achievement_row(p, i);
			if (look_wrapped_lines(item.goal, WORD_W) > 2 || !emblem_memory(item.id) ||
				look_wrapped_lines(emblem_memory(item.id), WORD_W) > 2) {
				fprintf(f, "clippedemblem %d %s\n", item.id, item.name);
				++overflow;
			}
		}
	if (rival_goal(r.id)) {
		DuelRecord record = duel_record();
		fprintf(f, "duellog %d-%d %s\n", record.wins, record.losses, duel_next(record.wins));
		if (A.memory) fprintf(f, "duelchat %s\n", emblem_memory(r.id));
	}
	fprintf(f, "grade %s\n", achievement_grade(r.grade));
	fprintf(f, "clippedgoals %d\nmemory %s\n", overflow, A.memory ? "yes" : "no");
	fprintf(f, "awards %d/%d new %d\ncategory %s\naward %s\nprogress %d/%d\npinned %s\n", achievement_count(false),
		achievement_total(), achievement_count(true), achievement_page(A.page), r.name, r.value, r.target, r.pinned ? "yes" : "no");
}

/* Centre the fraction on the same seven rows as the heading. Keep the
 * frame stationary as the earned count goes from one digit to two. */
static void counter(int x, int y, int w, int have, int total) {
	char count[24];
	snprintf(count, sizeof count, "%d / %d", have, total);
	look_box(x, y - 3, w, PIXFONT_CAP + 6, LOOK_NAVY_LO);
	pixfont_draw(x + w / 2, y, count, have == total ? LOOK_PANEL_GOLD : LOOK_TEXT, (SDL_Color){ 0 }, PIXFONT_CENTER, 1);
}

static void log_tabs(int x, int y) {
	bool clips = gallery_open();
	SDL_Rect f = look_window(x + 75, y + 15, 158, clips ? REPLAY_WINDOW_H : 78, CONTROL_TAB_H, false);
	control_toggle(f.x, f.y, f.w, clips, BTN_SELECT, clips ? "REPLAYS" : "EMBLEMS", clips ? "EMBLEMS" : "REPLAYS");
}

/* Dark while a page has goals left, gold once it has none. A page with
 * something unread has its sockets' lamp. */
static void marks(int x, int y) {
	int at = x + marks_left();
	y += MARKS_Y;
	for (int p = 0; p < achievement_pages(); ++p) {
		int w = p == A.page ? 2 * MARK : MARK;
		bool done = achievement_page_count(p, false) == achievement_rows(p);
		if (p != A.page && achievement_page_count(p, true)) {
			fill_rect(at, y - 1, 5, 5, LOOK_NEW_SHADE);
			fill_rect(at + 1, y, 3, 3, LOOK_PANEL_GOLD);
		} else {
			fill_rect(at, y, w, 3, LOOK_NAVY_LO);
			if (done || p == A.page) fill_rect(at + 1, y, w - 2, 2, done ? LOOK_PANEL_GOLD : LOOK_PAGE);
		}
		at += w + MARK_STEP - MARK;
	}
}

static void sheet(int x, int y) {
	int n = columns(), rows = achievement_rows(A.page), have = achievement_page_count(A.page, false);
	int top = y + (CW_BATTLE_CLIPS ? 31 : 20);
	if (!CW_BATTLE_CLIPS) look_window(x + 75, y + 15, 158, 78, 13, false);
	look_arrow(x + 80, top - 1, false);
	look_arrow(x + 220, top - 1, true);
	look_title(x + 94, top, achievement_page(A.page), have == rows ? LOOK_PANEL_GOLD : LOOK_PAGE);
	for (int i = 0; i < rows; ++i) {
		AchievementRow r = achievement_row(A.page, i);
		int cx = GRID_X + (2 * (i % n) + 1) * GRID_W / (2 * row_size(i / n));
		emblem_slot(x + cx - 10, y + GRID_Y + 1 + STEP * (i / n), r, i == A.at, A.tick);
	}
	marks(x, y);
	if (CW_BATTLE_CLIPS) {
		char count[24];
		snprintf(count, sizeof count, "%d / %d", have, rows);
		look_caps(x + 215 - look_caps_width(count), top + 1, count, have == rows ? LOOK_PANEL_GOLD : LOOK_TEXT, LOOK_SHADE);
	} else counter(x + 174, top, 39, have, rows);
}

/* Keep the grade and action at fixed edges. Centre the status in the
 * gap they leave, including the widest combination, STANDARD and UNPIN. */
static void navigator_strip(int x, int y, AchievementRow r) {
	const char *action = r.pinned ? "UNPIN" : "PIN";
	if (r.earned) action = !A.memory ? "CHAT" : achievement_count(true) ? "NEXT" : "GOAL";
	const char *grade = achievement_grade(r.grade);
	const char *status = r.fresh ? "NEW" : r.pinned ? "PINNED" : NULL;
	look_caps(x + 11, y + 2, "NAVIGATOR", LOOK_PAGE, (SDL_Color){ 0 });
	int grade_w = look_caps_width(grade) + 12, action_w = look_caps_width(action) + 12;
	int left = x + 74, right = x + 228 - action_w;
	look_tag(left, y, grade_w, 9, grade, LOOK_NAVY_LO);
	look_tag(right, y, action_w, 9, action, LOOK_BAND);
	if (status) {
		int sx = (left + grade_w + right - look_caps_width(status)) / 2;
		look_caps(sx, y + 2, status, LOOK_NAVY_LO, (SDL_Color){ 0 });
	}
}

static void navigator(int x, int y, AchievementRow r) {
	look_info(x + 6, y + 94, 228, 61, NULL);
	navigator_strip(x, y + 96, r);
	SDL_Rect box = look_navigator_page(x + 6, y + 106, 228, A.navigator);
	const char *words = A.memory ? emblem_memory(r.id) : r.goal;
	look_title(box.x + 4, box.y + 5, r.name, LOOK_NAVY);
	look_rule(box.x + 3, box.y + 15, box.w - 6, LOOK_INK_SHADE);
	if (P.density && r.target > 1 && r.value > 0)
		look_rule(box.x + 3, box.y + 15, (box.w - 6) * r.value / r.target, LOOK_GREEN_LO);
	if (r.target > 1 || rival_goal(r.id)) {
		char progress[24];
		if (rival_goal(r.id)) {
			DuelRecord record = duel_record();
			snprintf(progress, sizeof progress, "%uW %uL", (unsigned)record.wins, (unsigned)record.losses);
		} else snprintf(progress, sizeof progress, "%d / %d", r.value, r.target);
		look_caps(box.x + box.w - look_caps_width(progress) - 5, box.y + 6, progress, LOOK_NAVY, LOOK_INK_SHADE);
	}
	look_wrapped(words, box.x + 3, box.y + 18, WORD_W, 2, LOOK_INK, LOOK_INK_SHADE);
}

void navi_log_draw(void) {
	int x = P.core_x, y = P.core_y;
	pet_panel_draw(x, y, "Navi Log");
	if (CW_BATTLE_CLIPS && (!gallery_open() || gallery_grid())) log_tabs(x, y);
	if (gallery_open()) { gallery_draw(x, y); return; }
	if (!achievements_available()) {
		look_text(x + 154, y + 49, "Emblems stay with", LOOK_TEXT, LOOK_SHADE, TEXT_CENTER);
		look_text(x + 154, y + 63, "personal runs.", LOOK_TEXT, LOOK_SHADE, TEXT_CENTER);
		return;
	}
	counter(x + 78, y + 4, 51, achievement_count(false), achievement_total());
	emblem_card(x + 7, y + 15, selected(), A.tick);
	sheet(x, y);
	navigator(x, y, selected());
}
