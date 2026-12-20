/* One screen after a Guardian, or whenever the player checks the desk.
 * Rebuild lists only at entry and when the inventory changes. */
#include "archive_screen.h"

#include <stdlib.h>
#include <string.h>
#include "archive.h"
#include "archive_folder.h"
#include "audio.h"
#include "bn6.h"
#include "bn6_chips.h"
#include "chips.h"
#include "director.h"
#include "director_folder.h"
#include "director_save.h"
#include "director_state.h"
#include "meta.h"
#include "pack_spares.h"
#include "platform.h"

static ArchiveScreen S;

/* File the chips closest to completion first, keeping a partner's meal
 * below all the ordinary spares. Each ready row is an exact offer. */
static int nearest(const void *p, const void *q) {
	const FileRow *a = p, *b = q;
	int pin = S.tab == FILE_NEED ? profile.archive_target : S.tab == FILE_DONE ? S.finished : 0;
	if ((a->id == pin) != (b->id == pin)) return a->id == pin ? -1 : 1;
	if (a->held != b->held) return a->held ? 1 : -1;
	if ((a->have == 0) != (b->have == 0)) return a->have ? -1 : 1;
	int d = (a->total - a->have) - (b->total - b->have);
	if (d) return d;
	return a->id == b->id ? a->code - b->code : a->id - b->id;
}

static void add(int page, FileRow row) {
	if (page == S.tab) S.rows[S.n++] = row;
}

static void list(void) {
	S.n = S.codes = S.kinds = 0;
	for (int id = 1; id < CHIPS_IDS; ++id) {
		if (!archive_takes(id)) continue;
		int n = archive_codes(id), left = archive_left(id);
		FileRow r = { .id = (uint16_t)id, .total = (uint8_t)n, .have = (uint8_t)(n - left) };
		S.codes += r.have;
		S.kinds += !left;
		unsigned choices = S.pack.give[id] | S.pack.hold[id];
		if (!choices && !r.have && !meta_library_has(id) && !(id < BN6_FLAG_LIBRARY_IDS && flag_get(BN6_FLAG_LIBRARY + id))) continue;
		add(left ? FILE_NEED : FILE_DONE, r);
		for (int k = 0; k < 4; ++k) {
			if (!(choices & (1u << k))) continue;
			r.code = chips_record(id)[BN6_CHIP_CODES + k];
			r.held = (S.pack.hold[id] >> k) & 1;
			add(FILE_READY, r);
		}
	}
	qsort(S.rows, S.n, sizeof *S.rows, nearest);
	if (S.tab == FILE_MENU) S.n = FILE_ACTIONS;
	if (S.item >= S.n) S.item = S.n - 1;
	if (S.first > S.n - FILE_ROWS) S.first = S.n > FILE_ROWS ? S.n - FILE_ROWS : 0;
}

static void refresh(void) {
	S.pack = *archive_refresh();
	list();
}

static void arena_open(void) {
	S.arena = true;
	S.action = 0;
	if (!archive_folder_current(&S.draft)) archive_folder_preset(FOLDER_STANDARD, &S.draft);
	S.invalid = -1;
	S.preset = S.draft.preset;
}

void director_archive_online(void) {
	memset(&S, 0, sizeof S);
	S.online = S.up = true;
	arena_open();
	audio_sfx(SFX_SELECT);
}

static int finish_target(void) {
	int id = profile.archive_target;
	if (!id || !archive_done(id)) return 0;
	profile.archive_target = 0;
	return id;
}

void archive_screen_open(ArchiveReport report) {
	memset(&S, 0, sizeof S);
	S.report = report;
	S.finished = finish_target();
	if (S.finished) {
		S.tab = FILE_DONE;
		profile_save();
	}
	S.up = true;
	refresh();
	if (!S.n && (report.sent || profile.archive_target)) {
		S.tab = FILE_NEED;
		S.item = 0;
		list();
	}
	if (!S.n) {
		S.tab = FILE_MENU;
		S.item = FILE_AUTO;
		list();
	}
	audio_sfx(SFX_SELECT);
}

bool director_archive_shown(void) { return S.up; }

void director_archive_close(void) {
	if (S.editing) archive_folder_cancel();
	S.up = S.editing = false;
}

static void submit(void) {
	ArchiveReport report = { 0 };
	if (S.confirm == FILE_ALL) report = archive_collect(S.pack.count);
	else {
		FileRow r = S.rows[S.item];
		ArchiveBatch now;
		archive_plan(&now);
		int slot = archive_slot(r.id, r.code);
		unsigned bits = r.held ? now.hold[r.id] : now.give[r.id];
		if (slot >= 0 && (bits & (1u << slot))) {
			int result = archive_take_one(r.id, r.code);
			report.sent = result != ARCHIVE_NONE;
			report.filled = result == ARCHIVE_KIND;
			report.name[0] = r.id;
			report.kinds = (uint16_t)archive_kinds();
		}
	}
	if (report.sent) {
		S.finished = finish_target();
		profile_save();
		D.home_saved = false;
		home_saves();
	}
	S.report = report;
	refresh();
	S.notice = report.sent ? 1 : 2;
	audio_sfx(report.sent ? SFX_GOT : SFX_ERROR);
}

static void back(void) {
	if (!S.arena || S.online) director_archive_close();
	else { S.arena = false; S.action = 0; S.notice = 0; }
	audio_sfx(SFX_CANCEL);
}

static void ask(int what) {
	S.confirm = what;
	S.yes = false;
	audio_sfx(SFX_SELECT);
}

static void confirm(void) {
	if (btn_pressed(BTN_B)) { S.confirm = FILE_NONE; audio_sfx(SFX_CANCEL); return; }
	if (btn_pressed(BTN_LEFT | BTN_RIGHT | BTN_UP | BTN_DOWN)) { S.yes = !S.yes; audio_sfx(SFX_CURSOR); }
	if (!btn_pressed(BTN_A)) return;
	if (!S.yes) audio_sfx(SFX_CANCEL);
	else if (S.confirm == FILE_DISCARD) back();
	else if (S.confirm == FILE_REPLACE) {
		if (archive_folder_preset(S.preset, &S.draft)) {
			profile.arena = S.draft;
			profile_save();
			S.invalid = -1;
			S.notice = 3;
		}
	} else submit();
	S.confirm = FILE_NONE;
}

static void arena_keys(void) {
	if (btn_pressed(BTN_B)) {
		if (S.invalid >= 0) ask(FILE_DISCARD);
		else back();
		return;
	}
	if (btn_pressed(BTN_UP | BTN_DOWN)) { S.notice = 0; S.action ^= 1; audio_sfx(SFX_CURSOR); }
	if (S.action && btn_pressed(BTN_LEFT | BTN_RIGHT)) {
		S.notice = 0;
		int d = btn_pressed(BTN_LEFT) ? -1 : 1;
		do S.preset = (S.preset + d + FOLDER_COUNT) % FOLDER_COUNT; while (!meta_folder_open(S.preset));
		audio_sfx(SFX_CURSOR);
	}
	if (!btn_pressed(BTN_A)) return;
	if (S.action) ask(FILE_REPLACE);
	else {
		S.editing = archive_folder_edit(&S.draft);
		if (!S.editing) S.notice = 2;
	}
}

static void edited(void) {
	S.editing = false;
	if (!S.draft.chips[0]) { arena_open(); S.notice = 2; return; }
	S.invalid = archive_folder_check(&S.draft, true);
	if (S.invalid >= 0) { audio_sfx(SFX_ERROR); return; }
	profile.arena = S.draft;
	profile_save();
	S.notice = 3;
	audio_sfx(SFX_CONFIRM);
}

static void page(int tab) {
	S.tab = tab;
	S.item = S.first = 0;
	list();
}

static void browse(void) {
	if (btn_pressed(BTN_L | BTN_R)) {
		page((S.tab + (btn_pressed(BTN_L) ? FILE_TABS - 1 : 1)) % FILE_TABS);
	} else if (S.n && btn_repeat(BTN_UP | BTN_DOWN)) {
		S.item = (S.item + (btn_repeat(BTN_UP) ? S.n - 1 : 1)) % S.n;
	} else if (S.n && btn_repeat(BTN_LEFT | BTN_RIGHT)) {
		S.item += btn_repeat(BTN_LEFT) ? -FILE_ROWS : FILE_ROWS;
		if (S.item < 0) S.item = 0;
		if (S.item >= S.n) S.item = S.n - 1;
	} else return;
	S.notice = 0;
	S.finished = 0;
	S.report = (ArchiveReport){ 0 };
	if (S.item >= 0 && S.item < S.first) S.first = S.item;
	if (S.item >= S.first + FILE_ROWS) S.first = S.item + 1 - FILE_ROWS;
	audio_sfx(SFX_CURSOR);
}

static void desk_keys(void) {
	if (btn_pressed(BTN_B)) { back(); return; }
	browse();
	if (btn_pressed(BTN_START) && S.pack.count) { ask(FILE_ALL); return; }
	if (!btn_pressed(BTN_A)) return;
	if (S.tab == FILE_READY && S.n) ask(S.rows[S.item].held ? FILE_MEAL : FILE_ONE);
	else if (S.tab == FILE_NEED && S.n) {
		uint16_t id = S.rows[S.item].id;
		profile.archive_target = profile.archive_target == id ? 0 : id;
		profile_save();
		audio_sfx(SFX_CONFIRM);
	} else if (S.tab != FILE_MENU) {
		page(FILE_MENU);
		S.report = (ArchiveReport){ 0 };
		audio_sfx(SFX_SELECT);
	} else if (S.item == FILE_AUTO) {
		profile.archive_manual = !profile.archive_manual;
		profile_save();
		audio_sfx(SFX_CONFIRM);
		S.report = (ArchiveReport){ 0 };
		S.notice = 0;
	} else if (S.item == FILE_ARENA) { S.notice = 0; arena_open(); }
	else if (S.pack.count) ask(FILE_ALL);
	else audio_sfx(SFX_ERROR);
}

void director_archive_update(uint32_t keys) {
	if (S.editing) {
		if (archive_folder_frame(keys, &S.draft)) edited();
	} else if (S.confirm) confirm();
	else if (S.arena) arena_keys();
	else desk_keys();
}

void director_archive_draw(void) {
	if (S.up && !S.editing) archive_screen_draw(&S, P.core_x, P.core_y);
}

void director_archive_describe(FILE *f) {
	if (!S.up) return;
	const char *page = S.editing ? (archive_folder_seen() ? "editing" : "opening") : S.arena ? "arena" :
		S.tab == FILE_READY ? "ready" : S.tab == FILE_NEED ? "need" : S.tab == FILE_DONE ? "done" : "menu";
	fprintf(f, "terminal %s rows %d item %d action %d confirm %d yes %d codes %d complete %d notice %d finished %d\n",
		page, S.n, S.item, S.action, S.confirm, S.yes, S.codes, S.kinds, S.notice, S.finished);
	if (S.arena) fprintf(f, "archivefolder preset %d first %04x invalid %d saved %04x third %04x\n",
		S.preset, S.draft.chips[0], S.invalid, profile.arena.chips[0], profile.arena.chips[2]);
}
