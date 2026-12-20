/* The Archive shares the Request BBS's native grid, scaled PET lettering
 * and Navigator page. The two code columns stay put as the list changes. */
#include "archive_screen.h"

#include <stdio.h>
#include "archive.h"
#include "archive_folder.h"
#include "bn6_chips.h"
#include "chip_entry.h"
#include "chips.h"
#include "controls_prompt.h"
#include "meta.h"
#include "pet_panel.h"
#include "text.h"

static char letter(int code) { return code == 26 ? '*' : (char)('A' + code); }

static void title(int x, int y, const char *s, SDL_Color ink) {
	look_title(x, y, s, ink);
}

static void count(int right, int y, const char *s) {
	int w = look_caps_width(s) + 10;
	look_slot(right - w, y + 1, w, 12);
	look_caps(right - w + 5, y + 4, s, PET_GOLD, LOOK_NAVY_LO);
}

static void button(int x, int y, int w, const char *s, bool active, bool enabled) {
	look_slot(x, y, w, 13);
	if (active) look_corners(x, y, w, 13);
	look_caps(x + (w - look_caps_width(s)) / 2, y + 4, s, !enabled ? PET_DIM : active ? PET_GOLD : LOOK_TEXT, LOOK_NAVY_LO);
}

static void tabs(const ArchiveScreen *a, int x, int y) {
	const char *names[] = { "Ready", "Missing", "Done" };
	int left = control_key_width(BTN_L), right = control_key_width(BTN_R);
	control_key(x + 8, y + 1, BTN_L, false);
	control_key(x + 232 - right, y + 1, BTN_R, false);
	int w = (219 - left - right) / FILE_TABS;
	for (int k = 0; k < FILE_TABS; ++k) {
		int at = x + 10 + left + k * (w + 1);
		bool lit = k == a->tab;
		if (lit) look_button(at, y, w - 1, LOOK_PILL_H - 1);
		else look_pill(at, y, w);
		title(at + (w - look_title_width(names[k])) / 2, y + 4, names[k], lit ? LOOK_PAGE : LOOK_TEXT);
	}
}

static void menu(const ArchiveScreen *a, int x, int y) {
	char s[40];
	int focus = a->item < 0 ? a->action : -1;
	button(x + 7, y, 65, profile.archive_manual ? "AUTO OFF" : "AUTO ON", focus == FILE_AUTO, true);
	snprintf(s, sizeof s, "SEND ALL %d", a->pack.count);
	button(x + 74, y, 77, s, focus == FILE_SEND, a->pack.count > 0);
	button(x + 153, y, 80, "ARENA FOLDER", focus == FILE_ARENA, true);
}

static void row(const ArchiveScreen *a, int n, int x, int y) {
	FileRow r = a->rows[n];
	char name[24], s[24], filed[5] = {0}, need[5] = {0};
	int mask = archive_mask(r.id), m = 0, k = 0;
	const uint8_t *rec = chips_record(r.id);
	chips_name(r.id, name, sizeof name);
	for (int i = 0; i < r.total; ++i) {
		char c = letter(rec[BN6_CHIP_CODES + i]);
		if (mask & (1 << i)) filed[m++] = c;
		else need[k++] = c;
	}
	bool lit = a->item == n;
	if (lit) {
		fill_rect(x + 12, y, 211, 12, LOOK_NAVY_LO);
		look_cursor(x + 13, y + 1);
	}
	look_text(x + 24, y, name, lit ? LOOK_GOLD : LOOK_TEXT, LOOK_SHADE, TEXT_LEFT);
	if (a->tab == FILE_READY) {
		snprintf(s, sizeof s, "%c", letter(r.code));
		look_text(x + 108, y, s, r.held ? PET_ORANGE : PET_GOLD, LOOK_SHADE, TEXT_LEFT);
		if (r.held) look_caps(x + 117, y + 4, "FOOD", PET_ORANGE, LOOK_NAVY_LO);
	} else {
		snprintf(s, sizeof s, "%d/%d", r.have, r.total);
		look_text(x + 106, y, s, PET_CYAN, LOOK_SHADE, TEXT_LEFT);
	}
	look_text_cells(x + 148, y, m ? filed : "-", PET_GOLD, LOOK_SHADE, 8);
	look_text_cells(x + 188, y, k ? need : "-", LOOK_TEXT, LOOK_SHADE, 8);
}

static void desk(const ArchiveScreen *a, int x, int y) {
	pet_panel_draw(x, y, "Chip Archive");
	char s[48];
	snprintf(s, sizeof s, "%d CODE%s   %d DONE", a->codes, a->codes == 1 ? "" : "S", a->kinds);
	count(x + 232, y, s);
	menu(a, x, y + 15);
	tabs(a, x, y + 29);
	SDL_Rect win = { x + 7, y + 43, 226, 52 };
	look_window(win.x, win.y, win.w, win.h, 0, true);
	look_scroll(win, 0, a->first, FILE_ROWS, a->n);
	snprintf(s, sizeof s, "%d %s%s", a->n, a->tab == FILE_READY ? "SPARE" : "CHIP", a->n == 1 ? "" : "S");
	look_caps(x + 24, y + 48, s, PET_CYAN, LOOK_NAVY_LO);
	look_caps(x + 106, y + 48, a->tab == FILE_READY ? "CODE" : "FILED", PET_CYAN, LOOK_NAVY_LO);
	look_caps(x + 149, y + 48, "HAVE", PET_GOLD, LOOK_NAVY_LO);
	look_caps(x + 189, y + 48, "NEED", LOOK_TEXT, LOOK_NAVY_LO);
	if (!a->n) {
		const char *empty[] = { "No new spares to file.", "No missing codes yet.", "No complete chips yet." };
		look_text(x + 120, y + 64, empty[a->tab], LOOK_TEXT, LOOK_SHADE, TEXT_CENTER);
	}
	for (int i = 0; i < FILE_ROWS && i + a->first < a->n; ++i) row(a, i + a->first, x, y + 54 + i * 12);
}

/* Bound controls on the strip leave room for two lines even at 1x. */
static SDL_Rect navigator(int x, int y, const char *verb) {
	SDL_Rect p = look_navigator(x + 6, y + 96, 228, "MR.PROG", FACE_PROG);
	int right = x + 229;
	control_tag(right, y + 97, BTN_B, "BACK");
	right -= control_tag_width(BTN_B, "BACK") + 3;
	if (verb && right - control_tag_width(BTN_A, verb) > x + 57) control_tag(right, y + 97, BTN_A, verb);
	return p;
}

static void progress(const ArchiveScreen *a, SDL_Rect p) {
	int target = archive_next_step(a->kinds);
	char s[40];
	if (target) {
		int n = archive_pack_of(target);
		snprintf(s, sizeof s, "Gift of %d chip%s", n, n == 1 ? "" : "s");
	} else snprintf(s, sizeof s, "3-chip gift ready");
	title(p.x + 4, p.y + 5, s, LOOK_NAVY);
	if (target) {
		snprintf(s, sizeof s, "%d/%d DONE", a->kinds, target);
		look_caps(p.x + p.w - look_caps_width(s) - 5, p.y + 6, s, LOOK_NAVY, LOOK_INK_SHADE);
	}
	look_rule(p.x + 4, p.y + 15, p.w - 8, LOOK_INK_SHADE);
	if (a->kinds) look_rule(p.x + 4, p.y + 15, target ? (p.w - 8) * a->kinds / target : p.w - 8, LOOK_GREEN_LO);
}

static void info(const ArchiveScreen *a, int x, int y) {
	const char *verb = a->tab == FILE_READY ? "SEND" : "MENU";
	if (a->item < 0) verb = a->action == FILE_AUTO ? "TOGGLE" : a->action == FILE_ARENA ? "OPEN" : a->pack.count ? "SEND" : NULL;
	SDL_Rect p = navigator(x, y, verb);
	progress(a, p);
	char s[96];
	if (a->report.sent) {
		if (a->report.filled) snprintf(s, sizeof s, "%u filed! %u more complete.", a->report.sent, a->report.filled);
		else snprintf(s, sizeof s, "%u filed! Get all codes to finish a chip.", a->report.sent);
	} else if (a->notice == 2) snprintf(s, sizeof s, "Pack changed. Check spares again.");
	else if (a->item < 0 && a->action == FILE_ARENA) snprintf(s, sizeof s, "Build a folder for Archive Battles.");
	else if (a->item < 0 && a->action == FILE_SEND && a->pack.kept) snprintf(s, sizeof s, "I'll keep %d for your partner.", a->pack.kept);
	else if (a->item < 0 && a->action == FILE_SEND) snprintf(s, sizeof s, "One spare per missing code.");
	else if (a->item < 0) snprintf(s, sizeof s, "%s", profile.archive_manual ? "Auto is off. Send spares by hand." : "I'll file spares after each Guardian.");
	else if (a->tab == FILE_DONE) snprintf(s, sizeof s, "All codes filed! This chip counts toward gifts.");
	else if (a->tab == FILE_NEED) snprintf(s, sizeof s, "File every code to finish a chip.");
	else if (a->rows[a->item].held) snprintf(s, sizeof s, "Your partner needs this one for food.");
	else snprintf(s, sizeof s, "File a spare for extra copies in PvP.");
	look_wrapped(s, p.x + 4, p.y + 18, p.w - 8, 2, LOOK_INK, LOOK_INK_SHADE);
}

static void arena(const ArchiveScreen *a, int x, int y) {
	pet_panel_draw(x, y, "Arena Folder");
	count(x + 232, y, "ARCHIVE BATTLE");
	look_window(x + 7, y + 16, 226, 78, 0, false);
	char s[72];
	snprintf(s, sizeof s, "%d HP    BUSTER LV%d    NO FORMS", ARCHIVE_HP, ARCHIVE_BUSTER);
	look_caps(x + 24, y + 25, s, PET_CYAN, LOOK_NAVY_LO);
	for (int i = 0; i < 2; ++i) {
		int top = y + 37 + 25 * i;
		bool lit = a->action == i;
		if (lit) {
			fill_rect(x + 12, top, 216, 22, LOOK_NAVY_LO);
			look_cursor(x + 14, top + 6);
		}
		look_text(x + 27, top + 5, i ? "Load preset" : "Edit folder", lit ? LOOK_GOLD : LOOK_TEXT, LOOK_SHADE, TEXT_LEFT);
	}
	look_caps(x + 186, y + 46, "30/30", PET_GOLD, LOOK_NAVY_LO);
	look_text(x + 173, y + 67, meta_folder(a->preset)->name, PET_GOLD, LOOK_SHADE, TEXT_CENTER);
	if (meta_folders_open() > 1) {
		look_arrow(x + 126, y + 70, false);
		look_arrow(x + 213, y + 70, true);
	}
	if (a->confirm) return;
	SDL_Rect p = navigator(x, y, a->action ? "LOAD" : "EDIT");
	const char *heading = "Your PvP folder";
	const char *body = "One per Library chip. File a code for more.";
	if (a->invalid >= 0) {
		uint16_t e = a->draft.chips[a->invalid];
		char name[24];
		chips_name((int)chip_entry_id(e), name, sizeof name);
		snprintf(s, sizeof s, "File %s %c for more copies.", name, letter((int)chip_entry_code(e)));
		heading = "Fix this folder";
		body = s;
	} else if (a->notice == 2) body = "Couldn't open the editor.";
	else if (a->action) body = "Replace this folder. Your run stays the same.";
	else if (a->notice == 3) { heading = "Folder saved!"; body = "Your run keeps its own folder and Pack."; }
	title(p.x + 4, p.y + 5, heading, LOOK_NAVY);
	look_rule(p.x + 4, p.y + 15, p.w - 8, LOOK_INK_SHADE);
	look_wrapped(body, p.x + 4, p.y + 18, p.w - 8, 2, LOOK_INK, LOOK_INK_SHADE);
}

static void question(const ArchiveScreen *a, int x, int y) {
	char s[80];
	if (a->confirm == FILE_ALL) snprintf(s, sizeof s, "Send %d spare%s?", a->pack.count, a->pack.count == 1 ? "" : "s");
	else if (a->confirm == FILE_REPLACE) snprintf(s, sizeof s, "Load %s?", meta_folder(a->preset)->name);
	else if (a->confirm == FILE_DISCARD) snprintf(s, sizeof s, "Discard edits?");
	else {
		FileRow r = a->rows[a->item];
		char name[24];
		chips_name(r.id, name, sizeof name);
		snprintf(s, sizeof s, "Send %s %c?", name, letter(r.code));
	}
	SDL_Rect p = navigator(x, y, "CHOOSE");
	look_text(p.x + 5, p.y + 2, s, LOOK_INK, LOOK_INK_SHADE, TEXT_LEFT);
	const char *sub = a->confirm == FILE_MEAL ? "Partner food!" : a->arena ? "Only your PvP folder." :
		a->pack.kept ? "Partner food stays." : "Folder chips stay.";
	look_text(p.x + 5, p.y + 15, sub, LOOK_INK, LOOK_INK_SHADE, TEXT_LEFT);
	look_text(p.x + 33, p.y + 31, "Yes", LOOK_INK, LOOK_INK_SHADE, TEXT_LEFT);
	look_text(p.x + 110, p.y + 31, "No", LOOK_INK, LOOK_INK_SHADE, TEXT_LEFT);
	look_choice(p.x + (a->yes ? 21 : 98), p.y + 30);
}

void archive_screen_draw(const ArchiveScreen *a, int x, int y) {
	if (a->arena) arena(a, x, y);
	else if (a->up) desk(a, x, y);
	if (a->confirm) question(a, x, y);
	else if (!a->arena) info(a, x, y);
}
