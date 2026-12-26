/* The launcher (game.h's scene_launcher, issue #97). One slot each for
 * Gregar, Double Team DS and either US BN4 edition. The first empty slot
 * gets the cursor until all are ready. The title can reopen the screen.
 * The ROMs come from the system's own chooser (pick.h), a file dropped on the
 * window, or the places the game looks; on a phone the folder chosen may
 * hold the saves a reinstall left there (mirror.h), which SAVES compares
 * with this device's (src/saves/). Another device on the network that
 * shares its ROMs is a third way in, one press (launcher_share.h); with
 * every ROM in, the same screen shares this device's. Its layout and
 * picture are launcher_draw.c's, its words launcher_text.c's. */
#include "launcher_state.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "compat.h"
#include "audio.h"
#include "bn5_gba.h"
#include "game.h"
#include "gfx.h"
#include "launcher_ask.h"
#include "launcher_roms.h"
#include "launcher_saves.h"
#include "launcher_share.h"
#include "mirror.h"
#include "pick.h"
#include "platform.h"
#include "rivals.h"
#include "rom.h"
#include "save.h"

#define LOOK_FRAMES 180   /* a ROM put in by hand looked for every three seconds */
#define IN_TURN 9         /* frames between two cartridges falling in */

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
	L.note_asks = false;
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
	unsigned missing = roms_missing();
	for (int s = 0; s < SLOTS; ++s)
		if (missing & (1u << s)) return s;
	return FOCUS_PLAY;
}

void launcher_cursor_note(char *out, size_t n, int *kind) {
	*kind = NOTE_INFO;
	/* (a copy either way, and its question, stand whatever the cursor is on) */
	if (copy_busy()) { copy_note(out, n); return; }
	if (share_sending()) { share_note(out, n); return; }
	if (L.note[0] && L.note_focus == L.focus) {
		snprintf(out, n, "%s", L.note);
		*kind = L.note_kind;
		return;
	}
	int slot = L.focus == FOCUS_PLAY ? launcher_target() : L.focus;
	if (slot == FOCUS_COPY) copy_note(out, n);
	else if (slot == FOCUS_ALT && !roms_missing()) share_note(out, n);
	else if (slot == FOCUS_ALT) note_alt(L.kinds, out, n);
	else if (slot == FOCUS_PLAY) note_play(L.from_title, out, n);
	else if (roms_have(slot)) note_slot_ready(slot, out, n);
	else if (L.near_miss[slot][0]) {
		snprintf(out, n, "%s", L.near_miss[slot]);
		*kind = NOTE_BAD;
	} else note_slot_empty(slot, L.kinds, slot == SLOT_BN5 && L.near_miss[NEAR_GBA][0], out, n);
}

/* ---- what comes in ---- */

/* A look nobody asked for comes every three seconds, so it speaks up only
 * for a ROM that came in: what it refuses waits on its own slot's spot
 * (launcher_cursor_note). Said wherever the cursor was, it stood on every
 * cartridge in turn. */
static void report(RomScan *scan, bool automatic) {
	char msg[700];
	int kind = roms_result(scan, L.rom_dir, msg, sizeof msg);
	unsigned in = roms_loaded();
	if (scan->copy_failed) L.copy_failed = true;
	if (in != scan->before) L.focus = launcher_target();
	else if (automatic) return;
	if (*msg) say(msg, kind);
	else if (!automatic) say(launcher_word(!L.kinds ? W_RESCAN : in ? W_NO_MATCH : W_NO_FILES), NOTE_BAD);
	if (!automatic) sound(*msg && kind != NOTE_BAD ? SFX_CONFIRM : SFX_ERROR);
}

/* A phone's picker copies files before returning. Read them even if the
 * player brought only BN4 or BN5. Keep the provider's recovery advice. */
static void reload(bool automatic, const PickResult *reply) {
	RomScan scan = { .before = roms_loaded() };
	char msg[512] = "";
	if (!reply && (L.kinds & PICK_FILES) && L.folder[0]) pick_look(msg, sizeof msg);
	roms_reload(L.rom_dir, use_defaults, &scan);
	memcpy(L.near_miss, scan.near_miss, sizeof L.near_miss);
	L.looked_at = L.t;
	const char *said = reply ? reply->text : msg;
	bool gba = reply && roms_picked_gba(&scan);
	if (reply && reply->status == 2) {
		scan.rejected = 1;
		snprintf(scan.problem, sizeof scan.problem, "%.*s", (int)sizeof scan.problem - 1, said);
	}
	if (*said && !gba && scan.before == roms_loaded()) {
		/* (a phone's look at its folder: on the missing ROM's spot too, or on the button that adds it) */
		bool here = L.focus == FOCUS_PLAY || L.focus == launcher_target();
		if (!automatic || (here && !L.note[0])) say(said, NOTE_BAD);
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
		RomScan scan = { .before = roms_loaded() };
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
	RomScan scan = { .before = roms_loaded() };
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

/* ---- between devices ---- */

/* The search, and a copy on its way: each ROM into its slot as it lands,
 * the cursor on PLAY with the last */
static void copying(void) {
	char msg[256];
	CopyNews news = copy_tick(msg, sizeof msg);
	bool offer = copy_view()->state == COPY_OFFERED;
	if (news == COPY_LANDED) {
		RomScan scan = { .before = roms_loaded() };
		roms_reload(L.rom_dir, false, &scan);
		if (!roms_missing()) {
			L.focus = FOCUS_PLAY;
			note_added(roms_loaded() & ~L.copy_before, 0, roms_loaded(), msg, sizeof msg);
			say(msg, NOTE_GOOD);
		}
	} else if (news == COPY_ENDED && *msg) say(msg, NOTE_BAD);
	/* (the quickest way in takes the cursor, unless the player has it) */
	if (offer && !L.offered && !L.touched) L.focus = FOCUS_COPY;
	L.offered |= offer;
	if (!offer && !copy_busy() && L.focus == FOCUS_COPY) {
		L.focus = launcher_target();
		/* (why the copy ended goes with the cursor) */
		if (L.note_focus == FOCUS_COPY) L.note_focus = L.focus;
	}
}

/* A copy of this device's ROMs over: said */
static void sent(void) {
	bool whole;
	char msg[256];
	if (share_news(msg, sizeof msg, &whole)) say(msg, whole ? NOTE_GOOD : NOTE_BAD);
}

static void copy_pressed(void) {
	L.note[0] = 0;
	if (copy_busy()) {
		copy_cancel();
		sound(SFX_CANCEL);
		return;
	}
	L.copy_before = roms_loaded();
	bool begun = copy_start(L.rom_dir);
	sound(begun ? SFX_SELECT : SFX_ERROR);
}

/* (several that came at once go in one after another) */
static void fills(void) {
	for (int s = 0, at = L.t; s < SLOTS; ++s) {
		if (L.had[s] || !roms_have(s)) continue;
		L.had[s] = true;
		L.filled_at[s] = at;
		at += IN_TURN;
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

/* A on BN5's cartridge, in already: its GBA version's music, for the player
 * who looks for it. Nothing else on this screen speaks of it
 * (docs/multirom/music.md). Whether A was pressed a second time, for the
 * chooser */
static bool gba_wanted(void) {
	char put[700], dir[600];
	bool here = bn5_gba_there(), can = (L.kinds & (PICK_FILE | PICK_FILES)) != 0;
	if (!here && can && L.note[0] && L.note_asks) return true;
	shown_path(L.rom_dir, dir, sizeof dir);
	note_gba_put(dir, put, sizeof put);
	say(here ? launcher_word(W_GBA_HERE) : can ? launcher_word(W_GBA_ASK) : put, NOTE_INFO);
	L.note_asks = !here && can;
	sound(SFX_SELECT);
	return false;
}

/* The chooser a slot opens: files for BN5's GBA version, whatever a phone's
 * cartridges ask for */
static int chooser_for(int slot) {
	if (slot == FOCUS_ALT) return L.kinds & PICK_FILES ? PICK_FILES : PICK_FOLDER;
	if (roms_have(slot) && L.kinds & PICK_FILES) return PICK_FILES;
	return L.kinds & PICK_FILE ? PICK_FILE : PICK_FOLDER;
}

static void activate(int what) {
	if (pick_busy()) return;
	if (what == FOCUS_COPY) { copy_pressed(); return; }
	if (copy_busy()) return;
	if (what == FOCUS_ALT && !roms_missing()) {
		L.note[0] = 0;
		share_turn(!share_on());
		sound(SFX_SELECT);
		return;
	}
	int slot = what == FOCUS_PLAY ? launcher_target() : what;
	if (slot == FOCUS_PLAY) { leave_for_game(); return; }
	if (slot < 0 || (slot < SLOTS && roms_have(slot) && !(slot == SLOT_BN5 && gba_wanted()))) return;
	int kind = chooser_for(slot);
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
 * buttons (the copy's a row of its own, then the first over the second
 * button and the rest over PLAY), or (held upright) all in one column */
static int next_in_column(int from, int step, bool copy, bool alt) {
	int at = from + step;
	if (at == FOCUS_COPY && !copy) at += step;
	return at < 0 || at >= FOCUSES || (at == FOCUS_ALT && !alt) ? -1 : at;
}

static int next_to_cart(int from, int dx, int dy, bool copy, bool alt) {
	if (dx) return from + dx >= 0 && from + dx < SLOTS ? from + dx : -1;
	if (dy < 0) return -1;
	return copy ? FOCUS_COPY : from == 0 && alt ? FOCUS_ALT : FOCUS_PLAY;
}

static int next_to_button(int from, int dx, int dy, bool copy, bool alt) {
	if (from == FOCUS_COPY) return dy > 0 ? FOCUS_PLAY : dy < 0 ? SLOTS / 2 : -1;
	if (dy < 0) return copy ? FOCUS_COPY : from == FOCUS_ALT ? 0 : SLOTS - 1;
	if (from == FOCUS_ALT) return dx > 0 ? FOCUS_PLAY : -1;
	return dx < 0 && alt ? FOCUS_ALT : -1;
}

static int neighbour(int from, int dx, int dy, const LauncherLayout *lay) {
	bool alt = lay->alt.w > 0, copy = lay->copy.w > 0;
	if (lay->upright) return next_in_column(from, dx + dy, copy, alt);
	return from < SLOTS ? next_to_cart(from, dx, dy, copy, alt) : next_to_button(from, dx, dy, copy, alt);
}

static int hit(const LauncherLayout *lay, int x, int y) {
	SDL_Point p = { x, y };
	for (int s = 0; s < SLOTS; ++s) {
		SDL_Rect r = lay->cart[s];
		r.h = lay->caption[s].y + lay->caption[s].h - r.y;
		if (r.w && (SDL_PointInRect(&p, &r) || SDL_PointInRect(&p, &lay->caption[s]))) return s;
	}
	if (lay->copy.w && SDL_PointInRect(&p, &lay->copy)) return FOCUS_COPY;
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
	if (over >= 0 && over != L.pointed) { L.touched = true; move(over); }
	L.pointed = over;
	if (!platform_tap(&x, &y)) return;
	int h = hit(lay, x, y);
	if (h < 0) return;
	L.touched = true;
	move(h);
	activate(h);
}

/* B, and a phone's Back: a copy cancelled, or away to the title */
static bool back(void) {
	if (pick_busy()) return false;
	if (copy_busy()) copy_pressed();
	else if (L.from_title) leave_for_game();
	else return false;
	return true;
}

static void keys(const LauncherLayout *lay) {
	int dx = btn_repeat(BTN_LEFT) ? -1 : btn_repeat(BTN_RIGHT) ? 1 : 0, dy = btn_repeat(BTN_UP) ? -1 : btn_repeat(BTN_DOWN) ? 1 : 0;
	L.touched |= dx || dy || btn_pressed(BTN_A);
	if (lay->rows && dx && L.focus >= FOCUS_PLAY && lay->alt.w) move(dx < 0 ? FOCUS_ALT : FOCUS_PLAY);
	else if (dx || dy) move(neighbour(L.focus, dx, dy, lay));
	if (btn_pressed(BTN_A)) activate(L.focus);
	else if (btn_pressed(BTN_START) && launcher_target() == FOCUS_PLAY && !pick_busy()) leave_for_game();
	else if (btn_pressed(BTN_B)) back();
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
	/* (a copy that ended before the screen came up is no news of its) */
	char old[256];
	bool whole;
	share_news(old, sizeof old, &whole);
	if (!L.note[0]) L.focus = launcher_target();
	if (!pick_folder(L.folder, sizeof L.folder)) L.folder[0] = 0;
	/* (BN5's GBA version, put in the ROM folder by hand since: looked for
	 * now, so that a phone's picker is told by what it adds) */
	bn5_gba_look();
	bn5_gba_there();
	saves_line();
}

static void leave(void) {
	copy_cancel();
	platform_own_taps(false);
	platform_on_back(NULL);
}

static void update(void) {
	++L.t;
	bool dialog = pick_busy();
	if (dialog) picked();
	if (dropped()) return;
	launcher_saves.tick();
	copying();
	sent();
	if (!dialog && !copy_busy() && L.t - L.looked_at >= LOOK_FRAMES && roms_missing()) reload(true, NULL);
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
	static const char *const names[FOCUSES] = { [SLOT_BN6] = "bn6", [SLOT_BN5] = "bn5", [SLOT_BN4] = "bn4", [FOCUS_COPY] = "copy", [FOCUS_ALT] = "alt", [FOCUS_PLAY] = "play" };
	static const char *const kinds[] = { [NOTE_INFO] = "info", [NOTE_GOOD] = "good", [NOTE_BAD] = "bad" };
	fprintf(f, "roms");
	for (int s = 0; s < SLOTS; ++s) if (roms_have(s)) fprintf(f, " %s", names[s]);
	fprintf(f, "%s\n", roms_loaded() ? "" : " none");
	share_describe(f);
	launcher_ask_describe(f);
	if (scene_current() != &scene_launcher) return;
	fprintf(f, "cartridges");
	for (int s = 0; s < SLOTS; ++s) fprintf(f, " %s", names[s]);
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
	if (mode != LAUNCHER_OPEN && !roms_missing() && !L.copy_failed && roms_visited()) return false;
	L.begin = begin;
	if (R.data) gfx_init();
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
