/* The Archive shares the Request BBS's native grid, scaled PET lettering
 * and Navigator page. Show code details only for the selected chip. */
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

static void count(int right, int y, const char *s) {
	int w = look_caps_width(s) + 10;
	look_slot(right - w, y + 1, w, 12);
	look_caps(right - w + 5, y + 4, s, LOOK_PANEL_GOLD, LOOK_NAVY_LO);
}

/* Flat tabs keep the bright selection on the chip itself. Leave room
 * at either end for the actual bindings, including longer key names. */
static void tabs(const ArchiveScreen *a, int x, int y) {
	const char *names[] = { "Ready", "Missing", "Done", "Menu" };
	int left = control_key_width(BTN_L), right = control_key_width(BTN_R);
	control_key(x + 9, y + 1, BTN_L, false);
	control_key(x + 231 - right, y + 1, BTN_R, false);
	int room = 222 - left - right;
	int used = 0;
	for (int k = 0; k < FILE_TABS; ++k) used += look_caps_width(names[k]);
	int gap = (room - used) / (FILE_TABS + 1);
	int at = x + 9 + left + gap;
	for (int k = 0; k < FILE_TABS; ++k) {
		int w = look_caps_width(names[k]);
		bool lit = k == a->tab;
		look_caps(at, y + 5, names[k], lit ? LOOK_PANEL_GOLD : LOOK_PAGE, LOOK_GREEN_LO);
		if (lit) look_rule(at - 2, y + 12, w + 4, LOOK_PANEL_GOLD);
		at += w + gap;
	}
}

static void row(const ArchiveScreen *a, int n, int x, int y) {
	char name[ROM_NAME_CODE], value[32];
	bool lit = a->item == n;
	SDL_Color right = lit ? LOOK_PANEL_GOLD : LOOK_EDGE;
	if (a->tab == FILE_MENU) {
		const char *labels[] = { "Auto filing", "Send all" };
		snprintf(name, sizeof name, "%s", labels[n]);
		if (n == FILE_AUTO) snprintf(value, sizeof value, "%s", profile.archive_manual ? "Off" : "On");
		else snprintf(value, sizeof value, "%d spare%s", a->pack.count, a->pack.count == 1 ? "" : "s");
	} else {
		FileRow r = a->rows[n];
		char chip[ROM_NAME];
		chips_name(r.id, chip, sizeof chip);
		if (a->tab == FILE_READY) snprintf(name, sizeof name, "%s %c", chip, letter(r.code));
		else snprintf(name, sizeof name, "%s", chip);
		snprintf(value, sizeof value, "%d/%d", r.have, r.total);
		if (r.held) { snprintf(value, sizeof value, "Food"); right = LOOK_ADJUST; }
	}
	if (lit) {
		fill_rect(x + 12, y, 211, 17, LOOK_NAVY_LO);
		look_cursor(x + 15, y + 4);
	}
	look_text(x + 29, y + 2, name, lit ? LOOK_GOLD : LOOK_TEXT, LOOK_SHADE, TEXT_LEFT);
	if (a->tab == FILE_NEED && a->rows[n].id == profile.archive_target)
		look_caps(x + 135, y + 6, "TRACKED", LOOK_PANEL_GOLD, LOOK_NAVY_LO);
	look_text(x + 215, y + 2, value, right, LOOK_SHADE, TEXT_RIGHT);
}

static void desk(const ArchiveScreen *a, int x, int y) {
	pet_panel_draw(x, y, "Chip Archive");
	char s[48];
	if (a->tab == FILE_MENU) snprintf(s, sizeof s, "%d CODE%s", a->codes, a->codes == 1 ? "" : "S");
	else snprintf(s, sizeof s, "%s", profile.archive_manual ? "AUTO OFF" : "AUTO ON");
	count(x + 232, y, s);
	tabs(a, x, y + 15);
	SDL_Rect win = { x + 7, y + 31, 226, 63 };
	bool scroll = a->n > FILE_ROWS;
	look_window(win.x, win.y, win.w, win.h, 0, scroll);
	if (scroll) look_scroll(win, 0, a->first, FILE_ROWS, a->n);
	if (!a->n) {
		const char *empty[] = { "No new spares to file.", "No missing codes yet.", "No complete chips yet." };
		look_text(x + 120, y + 55, empty[a->tab], LOOK_TEXT, LOOK_SHADE, TEXT_CENTER);
	}
	for (int i = 0; i < FILE_ROWS && i + a->first < a->n; ++i) row(a, i + a->first, x, y + (a->tab == FILE_MENU ? 42 + i * 24 : 37 + i * 18));
}

static SDL_Rect navigator(int x, int y) {
	return look_navigator(x + 6, y + 96, 228, "MR.PROG", FACE_PROG);
}

static void progress(const ArchiveScreen *a, SDL_Rect p) {
	int target = archive_next_step(a->kinds);
	char s[40];
	if (target) {
		int n = archive_pack_of(target);
		snprintf(s, sizeof s, "%d-chip gift", n);
	} else snprintf(s, sizeof s, "3-chip gift ready");
	look_title(p.x + 4, p.y + 5, s, LOOK_NAVY);
	if (target) {
		snprintf(s, sizeof s, "%d/%d DONE", a->kinds, target);
		look_caps(p.x + p.w - look_caps_width(s) - 5, p.y + 6, s, LOOK_NAVY, LOOK_INK_SHADE);
	}
	look_rule(p.x + 4, p.y + 15, p.w - 8, LOOK_INK_SHADE);
	if (a->kinds) look_rule(p.x + 4, p.y + 15, target ? (p.w - 8) * a->kinds / target : p.w - 8, LOOK_GREEN_LO);
}

static void codes(FileRow r, SDL_Rect p) {
	char filed[5] = {0}, need[5] = {0};
	int mask = archive_mask(r.id), m = 0, k = 0;
	const uint8_t *rec = chips_record(r.id);
	for (int i = 0; i < r.total; ++i) {
		char c = letter(rec[BN6_CHIP_CODES + i]);
		if (mask & (1 << i)) filed[m++] = c;
		else need[k++] = c;
	}
	look_text(p.x + 5, p.y + 18, "Filed", LOOK_INK, LOOK_INK_SHADE, TEXT_LEFT);
	look_text_cells(p.x + 66, p.y + 18, m ? filed : "-", LOOK_NAVY, LOOK_INK_SHADE, 12);
	look_text(p.x + 5, p.y + 32, "Need", LOOK_INK, LOOK_INK_SHADE, TEXT_LEFT);
	look_text_cells(p.x + 66, p.y + 32, k ? need : "-", LOOK_NAVY, LOOK_INK_SHADE, 12);
}

static void info(const ArchiveScreen *a, int x, int y) {
	SDL_Rect p = navigator(x, y);
	char s[72];
	if (a->finished || a->report.sent) {
		if (a->finished) {
			char name[ROM_NAME];
			chips_name(a->finished, name, sizeof name);
			snprintf(s, sizeof s, "%s complete!", name);
		} else if (a->report.filled) snprintf(s, sizeof s, "%u filed   %u done", a->report.sent, a->report.filled);
		else snprintf(s, sizeof s, "%u code%s filed!", a->report.sent, a->report.sent == 1 ? "" : "s");
		look_title(p.x + 4, p.y + 5, s, LOOK_NAVY);
		look_rule(p.x + 4, p.y + 15, p.w - 8, LOOK_INK_SHADE);
	} else progress(a, p);
	if (a->notice == 2) snprintf(s, sizeof s, "Pack changed. Check spares again.");
	else if (a->tab == FILE_MENU && a->item == FILE_SEND && a->pack.kept) snprintf(s, sizeof s, "I'll keep %d for your partner.", a->pack.kept);
	else if (a->tab == FILE_MENU && a->item == FILE_SEND) snprintf(s, sizeof s, "One spare per missing code.");
	else if (a->tab == FILE_MENU) snprintf(s, sizeof s, "%s", profile.archive_manual ? "Auto is off. Send spares by hand." : "I'll file spares after each Guardian.");
	else if (!a->n) snprintf(s, sizeof s, "File every code to finish a chip.");
	else if (a->rows[a->item].held) snprintf(s, sizeof s, "Your partner needs this one for food.");
	else {
		codes(a->rows[a->item], p);
		if (a->tab == FILE_NEED)
			control_tag(x + 229, y + 98, BTN_A, profile.archive_target == a->rows[a->item].id ? "UNTRACK" : "TRACK");
		return;
	}
	look_wrapped(s, p.x + 4, p.y + 18, p.w - 8, 2, LOOK_INK, LOOK_INK_SHADE);
}

static void arena(const ArchiveScreen *a, int x, int y) {
	pet_panel_draw(x, y, "Arena Folder");
	count(x + 232, y, "ARCHIVE BATTLE");
	look_window(x + 7, y + 16, 226, 78, 0, false);
	char s[72];
	snprintf(s, sizeof s, "%d HP    BUSTER LV%d    NO FORMS", ARCHIVE_HP, ARCHIVE_BUSTER);
	look_caps(x + 24, y + 25, s, LOOK_EDGE, LOOK_NAVY_LO);
	for (int i = 0; i < 2; ++i) {
		int top = y + 37 + 25 * i;
		bool lit = a->action == i;
		if (lit) {
			fill_rect(x + 12, top, 216, 22, LOOK_NAVY_LO);
			look_cursor(x + 14, top + 6);
		}
		look_text(x + 27, top + 5, i ? "Load preset" : "Edit folder", lit ? LOOK_GOLD : LOOK_TEXT, LOOK_SHADE, TEXT_LEFT);
	}
	const char *status = a->invalid >= 0 ? "NOT SAVED" : a->notice == 3 ? "SAVED" : "READY";
	look_caps(x + 215 - look_caps_width(status), y + 46, status, a->invalid >= 0 ? LOOK_ADJUST : LOOK_PANEL_GOLD, LOOK_NAVY_LO);
	look_text(x + 173, y + 67, meta_folder(a->preset)->name, LOOK_PANEL_GOLD, LOOK_SHADE, TEXT_CENTER);
	if (meta_folders_open() > 1) {
		look_arrow(x + 126, y + 70, false);
		look_arrow(x + 213, y + 70, true);
	}
	if (a->confirm) return;
	SDL_Rect p = navigator(x, y);
	const char *body = "One copy per Library chip. File a code for extra copies.";
	if (a->invalid >= 0) {
		uint16_t e = a->draft.chips[a->invalid];
		char name[ROM_NAME];
		chips_name((int)chip_entry_id(e), name, sizeof name);
		snprintf(s, sizeof s, "File %s %c or swap it out.", name, letter((int)chip_entry_code(e)));
		body = s;
	} else if (a->notice == 2) body = "Couldn't open the editor.";
	else if (a->notice == 3) body = "Your run folder stays the same.";
	else if (a->action) body = "Use this preset as your new Arena Folder.";
	look_wrapped(body, p.x + 4, p.y + 3, p.w - 8, 3, LOOK_INK, LOOK_INK_SHADE);
}

static void question(const ArchiveScreen *a, int x, int y) {
	char s[80];
	if (a->confirm == FILE_ALL) snprintf(s, sizeof s, "Send %d spare%s?", a->pack.count, a->pack.count == 1 ? "" : "s");
	else if (a->confirm == FILE_REPLACE) snprintf(s, sizeof s, "Load %s?", meta_folder(a->preset)->name);
	else if (a->confirm == FILE_DISCARD) snprintf(s, sizeof s, "Discard edits?");
	else {
		FileRow r = a->rows[a->item];
		char name[ROM_NAME];
		chips_name(r.id, name, sizeof name);
		snprintf(s, sizeof s, "Send %s %c?", name, letter(r.code));
	}
	SDL_Rect p = navigator(x, y);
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
