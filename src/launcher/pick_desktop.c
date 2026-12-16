/* Desktop file and folder dialogs run on their own thread. The ROMs
 * screen takes the resulting paths together, one per pick_done call.
 * Steam's big screen has no chooser a pad can work. */
#include "pick.h"

#ifdef CW_DESKTOP
#include <SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "backup.h"
#include "desktop.h"
#include "game.h"
#include "pick_saves.h"
#include "pick_text.h"

static SDL_Thread *thread;
static SDL_atomic_t state;   /* 0 open, 1 a file chosen, -1 none */
static char chosen[32768], *next_path;
static int chosen_slot, chosen_kind;

static int choose(void *user) {
	(void)user;
	bool ok;
	if (chosen_kind == PICK_FOLDER) {
		char start[1024];
		if (!desktop_saves_default(start, sizeof start)) snprintf(start, sizeof start, "%s", g_data_dir);
		ok = desktop_choose_path(2, pick_text_rom_folder(), start, chosen, sizeof chosen);
	} else ok = desktop_choose_rom(chosen_slot, chosen, sizeof chosen);
	SDL_AtomicSet(&state, ok && chosen[0] ? 1 : -1);
	return 0;
}

unsigned pick_kinds(void) {
	static int can = -1;
	if (can < 0) can = !desktop_big_screen() && desktop_can_choose();
	return can ? PICK_FILE | PICK_FOLDER : 0;
}

bool pick_open(int kind, int slot) {
	if (thread || !(kind & (int)pick_kinds())) return false;
	chosen_slot = slot;
	chosen_kind = kind;
	chosen[0] = 0;
	SDL_AtomicSet(&state, 0);
	thread = SDL_CreateThread(choose, "rom-chooser", NULL);
	return thread != NULL;
}

bool pick_busy(void) { return thread != NULL; }

bool pick_done(PickResult *r) {
	if (thread && SDL_AtomicGet(&state)) {
		SDL_WaitThread(thread, NULL);
		thread = NULL;
		next_path = chosen;
	}
	if (!next_path) return false;
	memset(r, 0, sizeof *r);
	r->status = SDL_AtomicGet(&state);
	r->path = true;
	char *path = next_path;
	next_path = strchr(path, '\n');
	if (next_path) *next_path++ = 0;
	if (strlen(path) >= sizeof r->text) r->status = -2;
	else memcpy(r->text, path, strlen(path) + 1);
	return true;
}

int pick_look(char *msg, size_t n) {
	(void)msg;
	(void)n;
	return -1;
}

bool pick_folder(char *name, size_t n) {
	(void)name;
	(void)n;
	return false;
}

/* ---- SAVES' choosers: on a thread of their own, as the ROM's ---- */

static SDL_Thread *save_thread;
static SDL_atomic_t save_state;   /* 0 open, 1 done, -1 cancelled, -2 failed */
static int save_kind;
static char save_from[1024], save_start[1024], save_chosen[1024], save_title[64];

static int choose_saves(void *user) {
	(void)user;
	int status = desktop_choose_path(save_kind, save_title, save_start, save_chosen, sizeof save_chosen) ? 1 : -1;
	/* (an export's bytes copied where the player chose, read from the
	 * data folder's file SAVES wrote) */
	if (status == 1 && save_kind == 1) {
		size_t n = 0;
		uint8_t *b = backup_read_file(save_from, &n);
		status = b && backup_write_file(save_chosen, b, n) ? 1 : -2;
		free(b);
		if (status < 0) snprintf(save_chosen, sizeof save_chosen, "%s", pick_text_not_written());
	}
	SDL_AtomicSet(&save_state, status);
	return 0;
}

static bool dialogs(void) { return !desktop_big_screen() && desktop_can_choose(); }

/* (no dialog: the place's own file, read or written at once) */
static void at_once(int kind, const char *from) {
	char place[1024];
	bool have = pick_saves_place(place, sizeof place);
	snprintf(save_chosen, sizeof save_chosen, "%.980s/%s", have ? place : g_data_dir, BACKUP_NAME);
	int status = -2;
	if (kind == 0) {
		FILE *f = fopen(save_chosen, "rb");
		if (f) fclose(f);
		status = f ? 1 : -2;
		if (!f) pick_text_none_found(have ? place : g_data_dir, save_chosen, sizeof save_chosen);
	} else if (kind == 1) {
		size_t n = 0;
		uint8_t *b = backup_read_file(from, &n);
		status = b && pick_saves_put(b, n) ? 1 : -2;
		free(b);
		if (status < 0) snprintf(save_chosen, sizeof save_chosen, "%s", pick_text_not_written());
	}
	save_kind = kind;
	SDL_AtomicSet(&save_state, status);
}

static bool saves_dialog_open(int kind, const char *from) {
	if (thread || save_thread || SDL_AtomicGet(&save_state)) return false;
	if (!dialogs()) {
		if (kind == 2) return false;
		at_once(kind, from);
		return true;
	}
	save_kind = kind;
	snprintf(save_from, sizeof save_from, "%s", from ? from : "");
	snprintf(save_title, sizeof save_title, "%s", pick_text_title(kind));
	if (!pick_saves_place(save_start, sizeof save_start)) snprintf(save_start, sizeof save_start, "%s", g_data_dir);
	save_chosen[0] = 0;
	SDL_AtomicSet(&save_state, 0);
	save_thread = SDL_CreateThread(choose_saves, "saves-chooser", NULL);
	return save_thread != NULL;
}

bool pick_saves_import(void) { return saves_dialog_open(0, NULL); }
bool pick_saves_export(const char *from) { return saves_dialog_open(1, from); }
bool pick_saves_choose_folder(void) { return saves_dialog_open(2, NULL); }
bool pick_saves_busy(void) { return save_thread != NULL || SDL_AtomicGet(&save_state) != 0; }
void pick_saves_cancel(void) {}

bool pick_saves_done(PickResult *r) {
	int status = SDL_AtomicGet(&save_state);
	if (!status) return false;
	if (save_thread) SDL_WaitThread(save_thread, NULL);
	save_thread = NULL;
	SDL_AtomicSet(&save_state, 0);
	memset(r, 0, sizeof *r);
	r->status = status;
	r->path = save_kind == 0 && status == 1;
	snprintf(r->text, sizeof r->text, "%s", save_chosen);
	/* (kept on the game's thread: saves.ini is the game's) */
	if (status == 1 && save_kind == 2 && !saves_folder_keep(save_chosen)) {
		r->status = -2;
		snprintf(r->text, sizeof r->text, "%s", pick_text_folder_not_kept());
	}
	return true;
}
#else
typedef int pick_desktop_unused;
#endif
