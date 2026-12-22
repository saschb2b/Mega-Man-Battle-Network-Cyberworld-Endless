/* The Battle Lab's builder's picture (lab.h), in BN6's PET look
 * (docs/engine/ui.md), laid over BN6's own battle of the set, held with
 * its field up: the field, MegaMan and the foes are the game's, not
 * drawn here. The pages as Options' tabs, the page's list in a window,
 * what the cursor's item is in SubChip's flat panel, BATTLE! as
 * NaviCust's RUN!, the panel under the cursor in EQUIP's corners.
 * Drawing changes nothing. */
#include "lab.h"

#include <stdio.h>
#include <string.h>

#include "battle_data.h"
#include "bn6.h"
#include "bn6_panels.h"
#include "data.h"
#include "director.h"
#include "gfx.h"
#include "lab_navis.h"
#include "lab_stage.h"
#include "lab_state.h"
#include "lab_text.h"
#include "pet_look.h"
#include "platform.h"
#include "save.h"

/* where it draws, over BN6's own battle held with its field up (lab_battle.h):
 * the pages' tabs across the top; then, on FOES, STAGE and SETS, a panel
 * over MegaMan's side as BN6's Custom screen stands (the list, what the
 * cursor's item is, the button), the foes' side and all that stands on it
 * left clear; on FIELD a strip under the tabs alone, so that all eighteen
 * panels show. The panels are BN6's, at its places on the screen. */
#define BAND_H 18
#define PANEL_W 40           /* a battle panel on BN6's screen: its width, its rows' height, its first row's top */
#define PANEL_H 24
#define FIELD_TOP 72
#define SIDE_W 119           /* the panel over MegaMan's side */
#define WIN_X 3
#define WIN_Y (BAND_H + 3)
#define WIN_W (SIDE_W - 6)
#define ROW_H 14
#define WIN_H(rows) (2 * LOOK_FRAME + 2 + (rows) * ROW_H)
#define INFO_H (2 * LOOK_LINE + 4)
#define GO_H 16
#define COUNT_W 32
#define FIELD_WIN_W 128      /* ... its row's window, the button and the count after it */
#define STRIP_H 51           /* FIELD's strip under the tabs: its one row, its line of information */

/* a foe's name in its version (a Navi's with LAB_NAVI in it) */
static void foe_name(int family, int version, char *out, size_t n) {
	out[0] = 0;
	if (version & LAB_NAVI) { lab_navi_name(family, version & ~LAB_NAVI, out, n); return; }
	int id = enemy_id(0, family, version);
	if (id >= 0) enemy_name(id, out, n);
}

static int row_version(const LabRow *r) { return r->version | (r->navi ? LAB_NAVI : 0); }

/* ... of the panel under the cursor: the foe on it, the one lifted over it, or its kind */
static void info_field(char *s, size_t n, const LabRow *r) {
	char name[ROM_NAME] = "";
	int foe = lab_foe_at(LS.col, LS.line);
	if (foe >= 0) foe_name(LS.set.foes[foe].family, LS.set.foes[foe].version, name, sizeof name);
	if (LS.lifted && foe < 0 && r && !r->navi && lab_set_navi()) lab_info_alone(s, n);
	else if (LS.lifted && foe < 0 && r) {
		foe_name(r->family, row_version(r), name, sizeof name);
		lab_info_lifted(s, n, name, r->navi ? 0 : LS.set.nfoes, LAB_FOES);
	} else lab_info_panel(s, n, lab_panel_name(LS.set.panels[LS.line * LAB_COLS + LS.col]), name);
}

/* Two fixed columns keep the figures still as the version changes. */
static void stat_draw(int center, int y, const char *label, int value) {
	char digits[12];
	snprintf(digits, sizeof digits, "%d", value);
	look_caps(center - look_caps_width(label) / 2, y + 4, label, LOOK_EDGE_HI, LOOK_PANEL_SHADE);
	look_text(center, y + 13, digits, LOOK_PAGE, LOOK_PANEL_SHADE, TEXT_CENTER);
}

static void stats_draw(const LabRow *r, int x, int y, int w) {
	int hp = 0, damage = 0;
	if (r->navi) hp = lab_navi_hp(r->family, r->version);
	else enemy_stats(enemy_id(0, r->family, r->version), &hp, &damage);
	look_panel(x, y, w, INFO_H);
	fill_rect(x + w / 2, y + 4, 1, INFO_H - 8, LOOK_GREEN);
	stat_draw(x + w / 4, y, lab_hp, hp);
	stat_draw(x + 3 * w / 4, y, r->navi ? lab_wins : lab_deleted, r->count);
}

static void info_text(char *s, size_t n) {
	s[0] = 0;
	const LabRow *r = LS.nroster ? &LS.roster[LS.row[LAB_PAGE_FOES]] : NULL;
	if (LS.at == LAB_AT_GO) {
		/* (the last battle's end while the set in hand is the one fought; else the set's best as it is kept) */
		const LabSaved *k = &profile.lab_sets[profile.lab_slot % LAB_SETS];
		bool kept = !memcmp(&k->set, &LS.set, sizeof LS.set);
		if (!LS.set.nfoes) lab_info_empty(s, n);
		else if (LS.last.end != LAB_NONE && !memcmp(&LS.fought, &LS.set, sizeof LS.set)) lab_info_result(s, n, &LS.last);
		else lab_info_set(s, n, LS.set.nfoes, kept ? k->bust : 0, kept ? k->frames : 0, kept ? k->hp_lost : 0);
	} else if (LS.at == LAB_AT_FIELD) info_field(s, n, r);
	else if (LS.page == LAB_PAGE_SETS) {
		const LabSaved *k = &profile.lab_sets[LS.row[LAB_PAGE_SETS] % LAB_SETS];
		lab_info_set(s, n, k->set.nfoes, k->bust, k->frames, k->hp_lost);
	} else if (LS.page == LAB_PAGE_STAGE) {
		/* (the row's value in full: an area's or a song's name is wider than its row) */
		char v[64];
		if (LS.row[LAB_PAGE_STAGE] == LAB_ROW_FOLDER) {
			if (profile.lab_folder_on && profile.lab_realop_on && (profile.realop_open || LS.all)) lab_info_op_folder(s, n);
			else lab_info_folder(s, n, profile.lab_folder_on);
			return;
		}
		if (LS.row[LAB_PAGE_STAGE] == LAB_ROW_REALOP) { lab_info_realop(s, n, profile.lab_realop_on); return; }
		if (LS.row[LAB_PAGE_STAGE]) lab_stage_song_name(LS.set.song, v, sizeof v);
		else lab_stage_area_name(LS.set.area, v, sizeof v);
		lab_info_value(s, n, v);
	} else if (LS.page == LAB_PAGE_FOES && r) lab_info_gauge(s, n, r->count, DATA_COMPLETE);
	else if (LS.page == LAB_PAGE_FIELD) lab_info_value(s, n, lab_preset_hint);
}

/* "Leave the Lab?" in the panel `r`, Yes and No after it (under it where
 * it has two lines), BN6's green triangle before the one chosen */
static void ask_draw(SDL_Rect r, int lines) {
	int x = r.x + 1, y = r.y;
	look_text(x, y, lab_ask_leave, LOOK_PAGE, LOOK_PANEL_SHADE, TEXT_LEFT);
	if (lines > 1) { x += 8; y += LOOK_LINE; }
	else x += look_text_width(lab_ask_leave) + 8;
	for (int k = 0; k < 2; ++k) {
		const char *w = k ? lab_no : lab_yes;
		if ((k == 0) == LS.yes) look_choice(x, y - 1);
		look_text(x + LOOK_CHOICE_W + 3, y, w, LOOK_PAGE, LOOK_PANEL_SHADE, TEXT_LEFT);
		x += LOOK_CHOICE_W + 3 + look_text_width(w) + 8;
	}
}

/* what the cursor's item is, in SubChip's flat panel: `lines` of it; or the question */
static void info_draw(int x, int y, int w, int lines) {
	int h = lines * LOOK_LINE + 4;
	if (LS.asking) {
		ask_draw(look_panel(x, y, w, h), lines);
		return;
	}
	if (LS.at == LAB_AT_LIST && LS.page == LAB_PAGE_FOES && LS.nroster) {
		const LabRow *r = &LS.roster[LS.row[LAB_PAGE_FOES]];
		if (r->versions) { stats_draw(r, x, y, w); return; }
	}
	char s[96];
	info_text(s, sizeof s);
	/* (a line's break in the words, '|', is a space where the box has one line) */
	for (char *c = s; lines == 1 && *c; ++c)
		if (*c == '|') *c = ' ';
	SDL_Rect r = look_panel(x, y, w, h);
	int offset = lines == 2 && look_wrapped_lines(s, r.w - 4) == 1 ? LOOK_LINE / 2 : 0;
	look_wrapped(s, r.x + 2, r.y + offset, r.w - 4, lines, LOOK_PAGE, LOOK_PANEL_SHADE);
}

/* Keep the version in its own column. Only a choice gets arrows,
 * and moving the cursor never shortens a name. */
static int version_draw(SDL_Rect f, int y, const LabRow *r, bool focus) {
	char count[12];
	lab_count_words(count, sizeof count, r->count, DATA_COMPLETE);
	const char *v = !r->versions ? count : r->navi ? lab_navi_version_word(r->family, r->version) : lab_version_word(r->version);
	bool turns = (r->versions & (r->versions - 1)) != 0;
	bool rare = !r->navi && r->version >= 4;
	int width = rare ? look_caps_width(v) : look_title_width(v);
	int w = width > 13 ? width + 2 : 15;
	int x = f.x + f.w - 5 - w;
	look_tag(x, y + 1, w, 11, "", LOOK_NAVY_LO);
	SDL_Color color = !r->versions ? LOOK_DIM : focus ? LOOK_GOLD : LOOK_EDGE_HI;
	if (rare) look_caps(x + 1, y + 4, v, color, LOOK_NAVY_LO);
	else look_title(x + (w - width) / 2, y + 3, v, color);
	if (focus && turns) {
		look_pointer(x - 2, y + 1, 3, true, LOOK_ORANGE);
		look_pointer(x + w + 1, y + 1, 3, false, LOOK_ORANGE);
	}
	return x - (turns ? 5 : 1);
}

static void foe_draw(SDL_Rect f, int i, int y, bool focus) {
	const LabRow *r = &LS.roster[i];
	char name[ROM_NAME];
	foe_name(r->family, row_version(r), name, sizeof name);
	int x = f.x + 12, room = version_draw(f, y, r, focus) - x;
	/* The chat font's EX and SP marks would repeat the version.
	 * A long Rare name can use the family's name beside its Rare tag. */
	if (r->navi) {
		const char *v = lab_navi_version_word(r->family, r->version);
		if (!strcmp(v, "EX") || !strcmp(v, "SP")) name[strcspn(name, "\3\4")] = 0;
	}
	if (!r->navi && r->version >= 4 && look_text_width(name) > room) foe_name(r->family, 0, name, sizeof name);
	SDL_Color ink = r->versions ? LOOK_TEXT : LOOK_DIM;
	if (look_text_width(name) <= room) look_text(x, y, name, ink, LOOK_SHADE, TEXT_LEFT);
	else if (look_caps_width(name) <= room) look_caps(x, y + 4, name, ink, LOOK_SHADE);
	else look_note(x, y + 4, name, ink);
}

static void set_draw(SDL_Rect f, int i, int y) {
	bool mine = i == profile.lab_slot % LAB_SETS;
	int foes = mine ? LS.set.nfoes : profile.lab_sets[i].set.nfoes;
	char name[24], value[24];
	lab_set_words(name, sizeof name, i);
	lab_set_value(value, sizeof value, foes);
	look_text(f.x + 12, y, name, mine ? LOOK_GOLD : LOOK_TEXT, LOOK_SHADE, TEXT_LEFT);
	look_text(f.x + f.w - 4, y, value, foes ? LOOK_EDGE_HI : LOOK_DIM, LOOK_SHADE, TEXT_RIGHT);
}

/* STAGE keeps long values in the information panel, below the list. */
static void option_draw(SDL_Rect f, int i, int y, bool focus) {
	const char *label = i == LAB_ROW_FOLDER ? lab_row_folder : i ? lab_row_song : lab_row_area;
	const char *value = NULL;
	char preset[24];
	if (LS.page == LAB_PAGE_FIELD) {
		label = lab_row_preset;
		lab_preset_words(preset, sizeof preset, LS.preset);
		value = LS.preset ? preset : lab_plain_field;
	} else if (i == LAB_ROW_REALOP) {
		label = lab_row_realop;
		value = profile.lab_realop_on ? "On" : "Off";
	}
	look_text(f.x + 12, y, label, LOOK_TEXT, LOOK_SHADE, TEXT_LEFT);
	int right = f.x + f.w - 7;
	SDL_Color ink = i == LAB_ROW_REALOP && profile.lab_realop_on ? LOOK_GOLD : LOOK_EDGE_HI;
	if (value) look_text(right, y, value, ink, LOOK_SHADE, TEXT_RIGHT);
	if (focus) {
		int left = value ? right - look_text_width(value) : right - 2;
		look_pointer(left - 2, y + 1, 4, true, LOOK_ORANGE);
		look_pointer(right + 1, y + 1, 4, false, LOOK_ORANGE);
	}
}

static void row_draw(SDL_Rect f, int i, int y, bool under) {
	bool focus = under && LS.at == LAB_AT_LIST && !LS.asking;
	if (LS.page == LAB_PAGE_FOES) foe_draw(f, i, y, focus);
	else if (LS.page == LAB_PAGE_SETS) set_draw(f, i, y);
	else option_draw(f, i, y, focus);
	if (focus) look_cursor(f.x + 1, y + 1);
}

/* the page's list in a window at (x, y), `shown` rows of it; its height */
static int list_draw(int x, int y, int w, int shown) {
	SDL_Rect win = { x, y, w, WIN_H(shown) };
	int rows = lab_rows();
	/* (the scroll bar in its track, as Options' and the Jukebox's: without one its mark stood alone on the frame) */
	SDL_Rect f = look_window(win.x, win.y, win.w, win.h, 0, rows > shown);
	int at = LS.row[LS.page], top = LS.page == LAB_PAGE_FOES ? LS.top : at >= shown ? at - shown + 1 : 0;
	int pitch = LS.page == LAB_PAGE_STAGE || LS.page == LAB_PAGE_SETS ? (f.h - 2) / rows : ROW_H;
	int first = f.y + 1 + (pitch - ROW_H) / 2;
	for (int i = top; i < rows && i < top + shown; ++i) row_draw(f, i, first + (i - top) * pitch, i == at);
	if (rows > shown) look_scroll(win, 0, top, shown, rows);
	return win.h;
}

/* The count sits in the PET's navy pill. A Navi takes the field alone. */
static void go_draw(int x, int y, int w) {
	int bx = x + LOOK_CHOICE_W + 2, cx = x + w - COUNT_W, bw = cx - bx - 4;
	int tx = bx + (bw - look_title_width(lab_go)) / 2;
	look_button(bx, y, bw, GO_H);
	look_title(tx + 1, y + 5, lab_go, rgba(41, 132, 148, 255));
	look_title(tx, y + 4, lab_go, LOOK_PAGE);
	if (!LS.asking && LS.at == LAB_AT_GO) look_choice(x, y + 1);
	char count[8];
	lab_count_words(count, sizeof count, LS.set.nfoes, lab_set_navi() ? 1 : LAB_FOES);
	SDL_Color edge = rgba(173, 255, 189, 255);
	look_tag(cx, y + 1, COUNT_W, 14, "", edge);
	look_tag(cx + 1, y + 2, COUNT_W - 2, 12, "", LOOK_NAVY);
	look_title(cx + (COUNT_W - look_title_width(count)) / 2, y + 5, count, edge);
}

void director_draw_lab(void) {
	if (!LS.up) return;
	int x0 = P.core_x, y0 = P.core_y;
	fill_rect(x0, y0, CORE_W, BAND_H, LOOK_BAND);
	look_tabs(x0 + 3, y0 + 2, CORE_W - 6, LAB_PAGES, LS.page, lab_tabs);
	if (LS.page == LAB_PAGE_FIELD) {
		/* (all eighteen panels in sight: the page's one row and its line in a strip under the tabs) */
		fill_rect(x0, y0 + BAND_H, CORE_W, STRIP_H, LOOK_GREEN);
		fill_rect(x0, y0 + BAND_H + STRIP_H, CORE_W, 1, LOOK_GREEN_LO);
		int h = list_draw(x0 + WIN_X, y0 + WIN_Y, FIELD_WIN_W, 1);
		go_draw(x0 + WIN_X + FIELD_WIN_W + 2, y0 + WIN_Y + (h - GO_H) / 2, CORE_W - 2 * WIN_X - FIELD_WIN_W - 2);
		info_draw(x0 + WIN_X, y0 + WIN_Y + h + 2, CORE_W - 6, 1);
	} else {
		fill_rect(x0, y0 + BAND_H, SIDE_W, CORE_H - BAND_H, LOOK_GREEN);
		fill_rect(x0 + SIDE_W, y0 + BAND_H, 2, CORE_H - BAND_H, LOOK_METAL);
		fill_rect(x0 + SIDE_W + 2, y0 + BAND_H, 1, CORE_H - BAND_H, LOOK_METAL_LO);
		int h = list_draw(x0 + WIN_X, y0 + WIN_Y, WIN_W, LAB_ROWS_SHOWN);
		info_draw(x0 + WIN_X, y0 + WIN_Y + h + 3, WIN_W, 2);
		go_draw(x0 + WIN_X, y0 + WIN_Y + h + 3 + INFO_H + 4, WIN_W);
	}
	/* (the panel under the cursor, BN6's own, in EQUIP's corners) */
	if (!LS.asking && LS.at == LAB_AT_FIELD) look_corners(x0 + LS.col * PANEL_W, y0 + FIELD_TOP + LS.line * PANEL_H, PANEL_W, PANEL_H);
}
