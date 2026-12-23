/* The PET's RUNS page. One glance compares the checkpoints. The selected
 * row's details and the guarded removal share the information page. */
#include "title_runs.h"

#include <time.h>

#include "controls_prompt.h"
#include "guardians.h"
#include "meta.h"
#include "pet_panel.h"
#include "pixfont.h"
#include "rom.h"

#define LEFT 7
#define WIDTH (CORE_W - 2 * LEFT)
#define RIGHT 222

static void label(int x, int y, const char *s, SDL_Color c) {
	pixfont_draw(x, y, s, c, LOOK_NAVY_LO, PIXFONT_LEFT, 1);
}

static void right(int x, int y, const char *s, SDL_Color c) {
	pixfont_draw(x + RIGHT, y, s, c, LOOK_NAVY_LO, PIXFONT_RIGHT, 1);
}

static void highlight(int x, int y, int h) {
	fill_rect(x + 12, y, WIDTH - 10, h, rgba(16, 110, 134, 255));
	fill_rect(x + 12, y, WIDTH - 10, 1, LOOK_EDGE);
	fill_rect(x + 12, y + h - 1, WIDTH - 10, 1, LOOK_EDGE);
	look_cursor(x + 14, y + h / 2 - 4);
}

static const char *mode(const SavedRun *s) { return s->run.mode == RUN_SHORT ? "Short" : "Endless"; }

static void layer(int x, int y, int depth) {
	char text[32];
	snprintf(text, sizeof text, "Layer %d", depth);
	if (pixfont_width(text, 1) > 66) snprintf(text, sizeof text, "L%d", depth);
	right(x, y, text, LOOK_TEXT);
}

static void identity(int x, int y, const SavedRun *s, int slot, bool on) {
	char text[32];
	snprintf(text, sizeof text, "%02d", slot + 1);
	label(x + 26, y, text, on ? LOOK_PANEL_GOLD : LOOK_EDGE_HI);
	if (!s->readable) {
		label(x + 44, y, "Unavailable", LOOK_PANEL_GOLD);
		return;
	}
	label(x + 44, y, mode(s), LOOK_TEXT);
	label(x + 97, y, meta_folder(s->run.folder)->name, LOOK_TEXT);
	layer(x, y, s->run.depth);
}

static void rows(const TitleRuns *l, int x, int y) {
	char text[32];
	fill_rect(x + 12, y + 23, WIDTH - 10, 14, LOOK_NAVY_LO);
	label(x + 26, y + 26, "#", LOOK_EDGE_HI);
	label(x + 44, y + 26, "NET", LOOK_EDGE_HI);
	label(x + 97, y + 26, "START FOLDER", LOOK_EDGE_HI);
	snprintf(text, sizeof text, "%d/%d SAVED", l->count, PERSONAL_RUNS);
	right(x, y + 26, text, LOOK_GREEN_HI);
	int h = title_runs_height(l);
	for (int i = 0; i < l->rows; ++i) {
		int top = y + RUNS_ROW_Y + i * h;
		int line = top + (h - 8) / 2;
		if (i == l->at) highlight(x, top, h);
		else if (i & 1) fill_rect(x + 12, top, WIDTH - 10, h, rgba(12, 73, 97, 255));
		int slot = l->order[i];
		if (slot == RUNS_DIVE) {
			label(x + 44, line, "Weekly", LOOK_PANEL_GOLD);
			label(x + 97, line, meta_folder(FOLDER_STANDARD)->name, LOOK_TEXT);
			layer(x, line, l->dive);
		} else if (i >= l->count) {
			label(x + 28, line, "+", LOOK_PANEL_GOLD);
			label(x + 44, line, "New run", LOOK_GREEN_HI);
			snprintf(text, sizeof text, "%d free", PERSONAL_RUNS - l->count);
			right(x, line, text, LOOK_EDGE_HI);
		} else identity(x, line, &l->slots[slot], slot, i == l->at);
	}
}

static void actions(const TitleRuns *l, int x, int y, const SavedRun *s) {
	fill_rect(x + 12, y + 23, WIDTH - 10, 14, LOOK_NAVY_LO);
	identity(x, y + 26, s, l->order[l->at], true);
	highlight(x, y + RUNS_ROW_Y + l->action * 26 + 2, 22);
	label(x + 28, y + RUNS_ROW_Y + 9, "Back to runs", LOOK_TEXT);
	label(x + 28, y + RUNS_ROW_Y + 35, s->readable ? "Abandon run" : "Remove unreadable run", LOOK_PANEL_GOLD);
}

static void ask(const TitleRuns *l, const SavedRun *s, int x, int y) {
	char text[80];
	if (s->readable) snprintf(text, sizeof text, "Abandon %s at Layer %d?", mode(s), s->run.depth);
	else snprintf(text, sizeof text, "Remove unreadable run %02d?", l->order[l->at] + 1);
	pixfont_draw(x + 20, y + 117, text, LOOK_INK, LOOK_INK_SHADE, PIXFONT_LEFT, 1);
	pixfont_draw(x + 20, y + 128, "This permanently erases the run.", LOOK_INK, LOOK_INK_SHADE, PIXFONT_LEFT, 1);
	pixfont_draw(x + 83, y + RUNS_ANSWER_Y, "Yes", LOOK_INK, LOOK_INK_SHADE, PIXFONT_LEFT, 1);
	pixfont_draw(x + 148, y + RUNS_ANSWER_Y, "No", LOOK_INK, LOOK_INK_SHADE, PIXFONT_LEFT, 1);
	look_choice(x + (l->yes ? 70 : 135), y + RUNS_ANSWER_Y - 2);
}

static const char *note(const TitleRuns *l, const SavedRun *s) {
	if (l->page == RUNS_MANAGE) return l->action ? "Erase just this run.|Keep other runs and unlocks." : "Keep this run.|Return to the list.";
	if (l->notice == RUNS_ERROR) return "Could not change this slot.|Check your save storage.|Then try again.";
	if (l->notice == RUNS_FULL) return "All three slots are in use.|Resume a run, or use Manage|to free a slot.";
	if (l->notice == RUNS_REMOVED) return "Slot freed.|Your unlocks stay with you.";
	if (!s) return NULL;
	if (!s->occupied) return l->count ? "Start fresh in a free slot.|Your other runs stay saved." : "Start a run.|It appears at the first save.";
	if (!s->readable) return "Could not load this run.|Its slot stays reserved.|Other runs are still playable.";
	return NULL;
}

static void details(const TitleRuns *l, const SavedRun *s, SDL_Rect page) {
	int x = page.x + 6, y = page.y + 2;
	const char *message = note(l, s);
	if (message) {
		control_info(message, x, y - 1, page.w - 12, 3);
		return;
	}
	if (!s) {   /* (the dive: as small as a run's own two lines, the date under them) */
		pixfont_draw(x, y, "Apart from your own runs", LOOK_INK, LOOK_INK_SHADE, PIXFONT_LEFT, 1);
		pixfont_draw(x, y + 12, "Resume even when offline", LOOK_INK, LOOK_INK_SHADE, PIXFONT_LEFT, 1);
		return;
	}
	const NetAreaDef *a = net_area_def(s->area);
	const char *area = s->home ? "Home" : a && a->short_name ? a->short_name : guardian_area_original_short(s->run.biome);
	unsigned minutes = s->frames / 3600u;
	char text[80];
	char time[24];
	if (!s->frames) snprintf(time, sizeof time, "--:--");
	else if (minutes) snprintf(time, sizeof time, "%u:%02u", minutes / 60, minutes % 60);
	else snprintf(time, sizeof time, "%u sec", (unsigned)((s->frames + 59) / 60));
	snprintf(text, sizeof text, "%s    /    Threat %d    /    %s", area, s->run.threat, time);
	pixfont_draw(x, y, text, LOOK_INK, LOOK_INK_SHADE, PIXFONT_LEFT, 1);
	pixfont_draw(x, y + 12, s->place ? s->place : "From the last save", LOOK_INK, LOOK_INK_SHADE, PIXFONT_LEFT, 1);
}

static void date_line(const TitleRuns *l, const SavedRun *s, SDL_Rect page) {
	time_t stamp = (time_t)(s ? s->played_at : l->dive_played_at);
	bool file = s ? s->file_date : l->dive_file_date;
	struct tm *date = stamp > 0 ? localtime(&stamp) : NULL;
	char when[24], text[48];
	if (date && strftime(when, sizeof when, "%Y-%m-%d %H:%M", date))
		snprintf(text, sizeof text, "%s  %s", file ? "File date" : "Last played", when);
	else snprintf(text, sizeof text, "Last played  Unknown");
	pixfont_draw(page.x + 6, page.y + 26, text, LOOK_GREEN_LO, LOOK_INK_SHADE, PIXFONT_LEFT, 1);
}

static const char *heading(const TitleRuns *l, const SavedRun *s, char out[48]) {
	if (l->page == RUNS_ASK) return "CONFIRM";
	if (s && s->typed) {
		snprintf(out, 48, "SEED %08X  NO RECORDS", (unsigned)s->run.seed);
		return out;
	}
	if ((!s || s->readable) && l->order[l->at] == l->resume) return "CONTINUE";
	return "INFORMATION";
}

void title_runs_draw(const TitleRuns *l, int x, int y) {
	int slot = l->order[l->at];
	const SavedRun *s = slot == RUNS_DIVE ? NULL : &l->slots[slot];
	pet_panel_draw(x, y, l->page == RUNS_LIST ? "RUNS" : "MANAGE RUN");
	look_window(x + LEFT, y + 18, WIDTH, 84, 0, false);
	if (l->page == RUNS_LIST) rows(l, x, y);
	else if (s) actions(l, x, y, s);
	char title[48];
	SDL_Rect page = look_info(x + LEFT, y + RUNS_INFO_Y, WIDTH, 49, heading(l, s, title));
	fill_rect(page.x + 1, page.y + 1, page.w - 2, page.h - 1, LOOK_PAGE);
	if (l->page == RUNS_LIST && s && s->occupied)
		control_tag(x + LEFT + WIDTH - 3, y + RUNS_INFO_Y + 1, BTN_START, "MANAGE");
	if (s && l->page == RUNS_ASK) ask(l, s, x, y);
	else {
		details(l, s, page);
		if (l->page == RUNS_LIST && l->notice == RUNS_INFO && (!s || s->readable)) date_line(l, s, page);
	}
	look_fade_in(x, y, CORE_W, CORE_H, l->frame);
}
