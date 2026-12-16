/* The launcher (game.h's scene_launcher, issue #97): cartridge slots
 * before the game, BN6 Cybeast Gregar's (needed) and one each extra ROM
 * offered (optional: BN5 Double Team DS's and BN4 Red Sun's, rom.h's
 * xrom_offered), each an open spot until
 * its ROM is in, then the cartridge with its label; PLAY the moment BN6
 * is in. A start shows it where it is wanted (no BN6, the first start, an
 * extra ROM gone since the last; --launcher open, Android's ROMs
 * shortcut); the title's R brings it back over the game, to add ROMs. The
 * ROMs come from the system's own chooser (pick.h), a file dropped on the
 * window, or the places the game looks; on a phone the folder chosen may
 * hold the saves a reinstall left there (mirror.h), which SAVES compares
 * with this device's (src/saves/). Its layout and
 * picture are launcher_draw.c's, its words launcher_text.c's. */
#include "launcher_state.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "compat.h"
#include "audio.h"
#include "game.h"
#include "gfx.h"
#include "launcher_roms.h"
#include "launcher_saves.h"
#include "mirror.h"
#include "pick.h"
#include "platform.h"
#include "rivals.h"
#include "rom.h"
#include "save.h"

#define LOOK_FRAMES 180   /* a ROM put in by hand looked for every three seconds */

Launcher L;
static bool use_defaults;
static char start_rom_dir[600];   /* (the start's: --rom-dir's, else the data folder's rom/) */

bool launcher_here(void) {
#if defined(CW_DESKTOP) || defined(CW_IOS) || defined(__ANDROID__)
	return true;
#else
	return false;
#endif
}

/* ---- notes ---- */

static void say(const char *s, int kind) {
	snprintf(L.note, sizeof L.note, "%s", s);
	L.note_kind = kind;
	L.note_focus = L.focus;
}

/* a sound where the game's are up (over the title: there are none before
 * the game's ROM is read and begun) */
static void sound(Sfx s) {
	if (L.from_title) audio_sfx(s);
}

/* A path as a player reads it: the home folder as ~ (a Windows one with \) */
static void shown_path(const char *path, char *out, size_t n) {
	const char *home = getenv("HOME");
	size_t hl = home ? strlen(home) : 0;
	if (hl > 1 && !strncmp(path, home, hl) && path[hl] == '/') snprintf(out, n, "~%s", path + hl);
	else snprintf(out, n, "%s", path);
#ifdef _WIN32
	for (char *c = out; *c; ++c)
		if (*c == '/') *c = '\\';
#endif
}

static void saves_line(void) {
	char path[700];
	if (L.kinds & PICK_FILES) {
		MirrorStatus m;
		mirror_status(&m);
		saves_line_phone(m.place, m.state != MIRROR_OFF, m.state == MIRROR_FAILED, L.saves, sizeof L.saves);
		return;
	}
	snprintf(path, sizeof path, "%s/savedata", g_data_dir);
	char shown[700];
	shown_path(path, shown, sizeof shown);
	saves_line_desktop(shown, L.saves, sizeof L.saves);
}

int launcher_target(void) {
	unsigned missing = ROMS_REQUIRED & ~roms_shown_set(true);
	for (int s = 0; s < SLOTS; ++s)
		if (missing & (1u << s)) return s;
	return FOCUS_PLAY;
}

void launcher_cursor_note(char *out, size_t n, int *kind) {
	*kind = NOTE_INFO;
	if (L.note[0] && L.note_focus == L.focus) {
		snprintf(out, n, "%s", L.note);
		*kind = L.note_kind;
		return;
	}
	int slot = L.focus == FOCUS_PLAY ? launcher_target() : L.focus;
	if (slot == FOCUS_ALT) note_alt(L.kinds, out, n);
	else if (slot == FOCUS_PLAY) {
		unsigned in = roms_shown_set(true);
		note_play(in, roms_shown_set(false) & ~in, L.from_title, out, n);
	} else if (roms_have(slot)) note_slot_ready(slot, out, n);
	else note_slot_empty(slot, L.kinds, out, n);
}

/* ---- what comes in ---- */

static void report(RomScan *scan, bool automatic) {
	char msg[700];
	int kind = roms_result(scan, L.rom_dir, msg, sizeof msg);
	unsigned in = roms_shown_set(true);
	if (scan->copy_failed) L.copy_failed = true;
	if (in != scan->before) L.focus = launcher_target();
	else if (automatic && (L.note[0] || kind != NOTE_BAD)) return;
	if (*msg) say(msg, kind);
	else if (!automatic) say(launcher_word(!L.kinds ? W_RESCAN : in ? W_NO_MATCH : W_NO_FILES), NOTE_BAD);
	if (!automatic) sound(*msg && kind != NOTE_BAD ? SFX_CONFIRM : SFX_ERROR);
}

/* A phone's picker copies files before returning. Read them even if the
 * player brought only BN4 or BN5. Keep the provider's recovery advice. */
static void reload(bool automatic, const PickResult *reply) {
	RomScan scan = { .before = roms_shown_set(true) };
	char msg[512] = "";
	if (!reply && (L.kinds & PICK_FILES) && L.folder[0]) pick_look(msg, sizeof msg);
	roms_reload(L.rom_dir, use_defaults, &scan);
	L.looked_at = L.t;
	const char *said = reply ? reply->text : msg;
	if (reply && reply->status == 2) {
		scan.rejected = 1;
		snprintf(scan.problem, sizeof scan.problem, "%.*s", (int)sizeof scan.problem - 1, said);
	}
	if (*said && scan.before == roms_shown_set(true)) {
		if (!automatic || !L.note[0]) say(said, NOTE_BAD);
	} else report(&scan, automatic);
}

static void picked(void) {
	PickResult r;
	if (!pick_done(&r)) return;
	L.busy_slot = -1;
	/* Ignore the dialog's confirming tap or key on this frame. */
	L.looked_at = L.t;
	if (r.status == -1 || (r.status < 0 && !r.path)) {
		say(r.text[0] && !r.path ? r.text : launcher_word(r.status == -1 ? W_CANCELLED : W_FAILED),
			r.status == -1 ? NOTE_INFO : NOTE_BAD);
		return;
	}
	if (r.path) {
		RomScan scan = { .before = roms_shown_set(true) };
		do {
			if (r.status > 0) roms_take(r.text, &scan);
			else if (!scan.rejected++) snprintf(scan.problem, sizeof scan.problem, "%s", launcher_word(W_FAILED));
		} while (pick_done(&r));
		report(&scan, false);
		return;
	}
	reload(false, &r);
	/* A folder newly chosen may hold a previous installation's saves. */
	char was[sizeof L.folder];
	snprintf(was, sizeof was, "%s", L.folder);
	if (!pick_folder(L.folder, sizeof L.folder)) snprintf(L.folder, sizeof L.folder, "%s", was);
	else if (strcmp(was, L.folder)) mirror_new_folder();
}

static bool save_path(const char *path) {
	size_t n = strlen(path);
	return n > 7 && !SDL_strcasecmp(path + n - 7, ".cwsave");
}

static bool dropped(void) {
	if (pick_busy() || pick_saves_busy() || !platform_drop_peek()) return false;
	char path[1024], save[1024] = "";
	RomScan scan = { .before = roms_shown_set(true) };
	bool any = false;
	while (platform_dropped(path, sizeof path)) {
		cw_path_from_utf8(path, sizeof path);
		if (save_path(path)) snprintf(save, sizeof save, "%s", path);
		else { roms_take(path, &scan); any = true; }
	}
	if (any) report(&scan, false);
	if (save[0]) launcher_saves.import(save);
	return save[0] != 0;
}

/* The title can take ROMs directly. A save by itself stays with SAVES. */
bool launcher_title_drop(void) {
	const char *path = platform_drop_peek();
	if (!path || save_path(path) || pick_busy() || pick_saves_busy() || !launcher_open()) return false;
	dropped();
	return true;
}

static void fills(void) {
	for (int s = 0; s < SLOTS; ++s) {
		if (L.had[s] || !roms_have(s)) continue;
		L.had[s] = true;
		L.filled_at[s] = L.t;
		if (s == SLOT_BN6) gfx_init();
	}
}

/* ---- what the player does ---- */

static void leave_for_game(void) {
	roms_record_write();
	if (L.from_title) {
		sound(SFX_CANCEL);
		scene_set(&scene_title);
		return;
	}
	/* (the game from the ROM chosen: the start's own way on, main.c) */
	if (L.begin) L.begin();
}

static void activate(int what) {
	if (pick_busy()) return;
	int slot = what == FOCUS_PLAY ? launcher_target() : what;
	if (slot == FOCUS_PLAY) { leave_for_game(); return; }
	if (slot < 0 || (slot < SLOTS && roms_have(slot))) return;
	int kind = slot == FOCUS_ALT ? (L.kinds & PICK_FILES ? PICK_FILES : PICK_FOLDER) :
		(L.kinds & PICK_FILE ? PICK_FILE : PICK_FOLDER);
	if (!(L.kinds & kind)) { reload(false, NULL); return; }
	if (pick_open(kind, slot == FOCUS_ALT ? -1 : slot)) {
		L.busy_slot = slot;
		L.note[0] = 0;
		sound(SFX_SELECT);
	} else {
		say(launcher_word(W_FAILED), NOTE_BAD);
		sound(SFX_ERROR);
	}
}

/* The cursor's neighbours: the cartridges shown side by side over the
 * buttons, the first over the second button and the rest over PLAY, or
 * (held upright) all in one column */
static int neighbour(int from, int dx, int dy, bool upright, bool alt) {
	int column[FOCUSES], n = 0, at = -1;
	for (int s = 0; s < SLOTS; ++s)
		if (roms_shown(s)) column[n++] = s;
	int carts = n;
	column[n++] = FOCUS_PLAY;
	column[n++] = FOCUS_ALT;
	for (int i = 0; i < n; ++i)
		if (column[i] == from) at = i;
	int to = -1;
	if (at < 0) return -1;
	if (upright) {
		int step = dx + dy;
		if (at + step >= 0 && at + step < n) to = column[at + step];
	} else if (from < SLOTS) {
		if (dx) to = at + dx >= 0 && at + dx < carts ? column[at + dx] : -1;
		else if (dy > 0) to = at == 0 ? FOCUS_ALT : FOCUS_PLAY;
	} else if (from == FOCUS_ALT) to = dx > 0 ? FOCUS_PLAY : dy < 0 ? column[0] : -1;
	else to = dx < 0 ? FOCUS_ALT : dy < 0 ? column[carts - 1] : -1;
	if (to == FOCUS_ALT && !alt) to = upright ? -1 : from < SLOTS ? FOCUS_PLAY : -1;
	return to;
}

static int hit(const LauncherLayout *lay, int x, int y) {
	SDL_Point p = { x, y };
	for (int s = 0; s < SLOTS; ++s) {
		SDL_Rect r = lay->cart[s];
		r.h = lay->caption[s].y + lay->caption[s].h - r.y;
		if (r.w && (SDL_PointInRect(&p, &r) || SDL_PointInRect(&p, &lay->caption[s]))) return s;
	}
	if (lay->alt.w && SDL_PointInRect(&p, &lay->alt)) return FOCUS_ALT;
	if (SDL_PointInRect(&p, &lay->play)) return FOCUS_PLAY;
	return -1;
}

static void move(int to) {
	if (to < 0 || to == L.focus) return;
	L.focus = to;
	sound(SFX_CURSOR);
}

/* the mouse over a piece puts the cursor on it; a tap or click presses it */
static void pointer(const LauncherLayout *lay) {
	int x, y, over = -1;
	if (platform_pointer(&x, &y)) over = hit(lay, x, y);
	if (over >= 0 && over != L.pointed) move(over);
	L.pointed = over;
	if (!platform_tap(&x, &y)) return;
	int h = hit(lay, x, y);
	if (h < 0) return;
	move(h);
	activate(h);
}

static void keys(const LauncherLayout *lay) {
	int dx = btn_repeat(BTN_LEFT) ? -1 : btn_repeat(BTN_RIGHT) ? 1 : 0, dy = btn_repeat(BTN_UP) ? -1 : btn_repeat(BTN_DOWN) ? 1 : 0;
	if (lay->rows && dx && L.focus >= SLOTS && lay->alt.w) move(dx < 0 ? FOCUS_ALT : FOCUS_PLAY);
	else if (dx || dy) move(neighbour(L.focus, dx, dy, lay->upright, lay->alt.w > 0));
	if (btn_pressed(BTN_A)) activate(L.focus);
	else if (btn_pressed(BTN_START) && launcher_target() == FOCUS_PLAY && !pick_busy()) leave_for_game();
	else if (btn_pressed(BTN_B) && L.from_title && !pick_busy()) leave_for_game();
}

static bool back(void) {
	if (!L.from_title || pick_busy()) return false;
	leave_for_game();
	return true;
}

/* ---- the scene ---- */

static void enter(void) {
	platform_own_taps(true);
	platform_on_back(back);
	/* (no second screen: its PET draws in the game's font) */
	platform_second_screen(NULL, NULL);
	L.t = 0;
	L.kinds = pick_kinds();
	L.busy_slot = -1;
	L.pointed = -1;
	for (int s = 0; s < SLOTS; ++s) {
		L.had[s] = roms_have(s);
		L.filled_at[s] = -1;
	}
	if (!L.note[0]) L.focus = launcher_target();
	if (!pick_folder(L.folder, sizeof L.folder)) L.folder[0] = 0;
	saves_line();
}

static void leave(void) {
	platform_own_taps(false);
	platform_on_back(NULL);
}

static void update(void) {
	++L.t;
	bool dialog = pick_busy();
	if (dialog) picked();
	if (dropped()) return;
	launcher_saves.tick();
	if (!dialog && L.t - L.looked_at >= LOOK_FRAMES && (!R.data || xrom_missing()) &&
		(!L.kinds || !R.data || L.folder[0])) reload(true, NULL);
	fills();
	saves_line();
	if (dialog) return;
	LauncherLayout lay;
	launcher_layout(&lay);
	pointer(&lay);
	keys(&lay);
	if (L.note[0] && L.note_focus != L.focus) L.note[0] = 0;
}

static void draw(void) {
	LauncherLayout lay;
	launcher_layout(&lay);
	launcher_draw_all(&lay);
}

const Scene scene_launcher = { "launcher", enter, update, draw, leave, NULL };

void launcher_describe(FILE *f) {
	static const char *const names[FOCUSES] = { [SLOT_BN6] = "bn6", [SLOT_BN5] = "bn5", [SLOT_BN4] = "bn4", [FOCUS_ALT] = "alt", [FOCUS_PLAY] = "play" };
	static const char *const kinds[] = { [NOTE_INFO] = "info", [NOTE_GOOD] = "good", [NOTE_BAD] = "bad" };
	fprintf(f, "roms");
	for (int s = 0; s < SLOTS; ++s) if (roms_have(s)) fprintf(f, " %s", names[s]);
	fprintf(f, "%s\n", roms_shown_set(true) ? "" : " none");
	if (scene_current() != &scene_launcher) return;
	fprintf(f, "cartridges");
	for (int s = 0; s < SLOTS; ++s) if (roms_shown(s)) fprintf(f, " %s", names[s]);
	char note[1100];
	int kind;
	launcher_cursor_note(note, sizeof note, &kind);
	for (char *c = note; *c; ++c) if (*c == '\n') *c = ' ';
	fprintf(f, "\nromfocus %s\nromnote %s\nromnotekind %s\n", names[L.focus], note, kinds[kind]);
}

/* ---- the ways in ---- */

static void clear(void) {
	memset(&L, 0, sizeof L);
	L.busy_slot = -1;
	L.kinds = pick_kinds();
	L.focus = launcher_target();
	snprintf(L.rom_dir, sizeof L.rom_dir, "%s", start_rom_dir);
}

bool launcher_start(int mode, const char *rom_dir, bool defaults, void (*begin)(void)) {
	if (rom_dir) snprintf(start_rom_dir, sizeof start_rom_dir, "%s", rom_dir);
	else snprintf(start_rom_dir, sizeof start_rom_dir, "%s/rom", g_data_dir);
	use_defaults = defaults;
	/* Turning off the chooser still allows desktop discovery. Explicit
	 * ROM arguments and ordinary headless runs keep their own sources. */
	if (mode == LAUNCHER_OFF && !defaults) return false;
	clear();
	reload(true, NULL);
	if (mode == LAUNCHER_OFF) return false;
	RomRecord now = roms_record_now(), last = roms_record_read();
	unsigned gone = 0;
	bool changed = false;
	for (int s = 0; s < SLOTS; ++s) {
		changed |= roms_shown(s) && last.have[s] != now.have[s];
		if (last.have[s] && !now.have[s]) gone |= 1u << s;
	}
	if (!roms_launcher_wanted(mode == LAUNCHER_OPEN, now, last) && !L.copy_failed) {
		if (changed) roms_record_write();
		return false;
	}
	L.begin = begin;
	if (R.data) gfx_init();
	if (gone && launcher_target() == FOCUS_PLAY && L.note_kind != NOTE_BAD) {
		note_gone(gone, L.note, sizeof L.note);
		L.note_kind = NOTE_BAD;
		for (int s = 0; s < SLOTS; ++s)
			if (gone & (1u << s)) { L.focus = L.note_focus = s; break; }
	}
	scene_set(&scene_launcher);
	return true;
}

bool launcher_open(void) {
	if (!launcher_here() || !R.data) return false;
	clear();
	L.from_title = true;
	if (pick_folder(L.folder, sizeof L.folder) || !platform_drop_peek()) reload(true, NULL);
	scene_set(&scene_launcher);
	return true;
}
