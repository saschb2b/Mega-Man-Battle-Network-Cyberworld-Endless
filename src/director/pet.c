/* The PET's Save as the run's, and its Options (docs/game/pet.md). */
#include "pet.h"

#include <stdio.h>

#include "bn6.h"
#include "cafe_radio.h"
#include "capsule.h"
#include "den.h"
#include "director.h"
#include "emu.h"
#include "jukebox.h"
#include "library.h"
#include "online_visit.h"
#include "pet_menu.h"
#include "pet_options.h"
#include "pet_screens.h"
#include "pet_text.h"
#include "platform.h"
#include "rom.h"
#include "run_music.h"
#include "square_pet.h"
#include "subchip_text.h"
#include "talk.h"

/* A Save under way: the PET closing, then the checkpoint. */
static int saving;

/* The frames from the PET closed after a Save until its box is up, A kept
 * from the map: the checkpoint waits for MegaMan free, and an A meant for
 * a box took the Guardian Data he faced (session 78); at most a second */
#define SAVE_BOX_WAIT 60
static int box_wait;

/* The PET's input handler (its state 4, run each frame the menu takes
 * input), hooked: A on Save, disabled in a run, and on Comm, the run's
 * Options (pet_options.h), and on Library, the run's own over the entries
 * (library.h), is taken from the game (its bit in the keys just pressed
 * cleared) and left in the menu's spare byte for the engine, so the
 * handler sees no A there. */
static HookAct pet_input(HookRegs *r, void *user) {
	(void)r;
	(void)user;
	uint8_t at = hook_read8(BN6_PET_CURSOR);
	if (at != BN6_PET_ENTRY_SAVE && at != BN6_PET_ENTRY_LIBRARY && !(at == BN6_PET_ENTRY_COMM && pet_options_here())) return HOOK_CONTINUE;
	if (hook_read8(BN6_PET_HOLD)) return HOOK_CONTINUE;
	uint16_t keys = hook_read16(BN6_KEYS_PRESSED);
	if (!(keys & KEY_A)) return HOOK_CONTINUE;
	hook_write16(BN6_KEYS_PRESSED, (uint16_t)(keys & ~KEY_A));
	hook_write8(BN6_PET_MENU_TAKEN, at);
	return HOOK_CONTINUE;
}

static uint32_t rom32(uint32_t at) {
	uint32_t o = at - 0x08000000u;
	return (uint32_t)R.data[o] | (uint32_t)R.data[o + 1] << 8 | (uint32_t)R.data[o + 2] << 16 | (uint32_t)R.data[o + 3] << 24;
}

void pet_install(void) {
	/* (only where the game is the one we read: its input handler's
	 * pointer in the PET's state table, the grey's store) */
	if (rom32(BN6_PET_INPUT_PTR) == BN6_PET_INPUT) emu_hook(BN6_PET_INPUT, pet_input, NULL);
	/* Save lit: the grey's store to Save's colour (0x03001B58) made a
	 * no-op */
	uint32_t grey = BN6_PET_GREY_SAVE - 0x08000000u;
	if (R.data[grey - 4] == 0xE2 && R.data[grey - 3] == 0x69 && R.data[grey] == 0x11 && R.data[grey + 1] == 0x80) {
		static const uint8_t nop[] = { 0xC0, 0x46 };
		emu_write(BN6_PET_GREY_SAVE, nop, sizeof nop);
	}
	/* Comm made Options and lit, else greyed as BN6 has it without a link */
	pet_options_install();
	pet_menu_install();
	subchip_install();
}

void pet_update(void) {
	/* (what the menu's picture reads of the game, read here, after the
	 * game's frame: a read as the frame is drawn waits for the next one,
	 * issue #897) */
	pet_menu_see();
	/* at home, where a layer's refresh (director.c) never runs: the
	 * profile's key items wherever the game's state lacks them (a NEW
	 * GAME's, the week's dive's or an older checkpoint's). */
	if ((director_in_town() || director_in_hp()) && emu_read8(emu_read32(BN6_TOOLKIT)) == BN6_MODE_GAME && !pet_text_items_held())
		pet_text_items();
	pet_options_update();
	const char *note = pet_screens_update(online_visit_away());
	if (note) square_pet_say(note);
	/* (A on Library: the Library opens over the PET's menu, the game held under it) */
	if (emu_read8(BN6_PET_MENU_TAKEN) == BN6_PET_ENTRY_LIBRARY) {
		emu_write8(BN6_PET_MENU_TAKEN, 0);
		/* (the chips the game gave since the run's last save first: one to id
		 * 511 waits in BN6's own flags for it, and the page opened before then
		 * left a chip just found out of its count, while one past 511, told at
		 * once, was in: tests/scenarios/xrom_library.py) */
		library_from_game();
		library_open();
	}
	if (emu_read8(BN6_PET_MENU_TAKEN) == BN6_PET_ENTRY_SAVE) {
		emu_write8(BN6_PET_MENU_TAKEN, 0);
		saving = 1;
	}
	/* a Save: the PET closed, then the checkpoint on the map, as a
	 * layer's arrival takes one (it waits for MegaMan free to move) */
	if (saving && !(emu_read8(BN6_PET_MENU_OPEN) & 1)) {
		saving = 0;
		/* (in the Net Square the run was saved at the gate, and a note says so: square_pet.h) */
		if (online_visit_away()) square_pet_saved();
		else if (director_save_here()) box_wait = SAVE_BOX_WAIT;
	}
	/* the checkpoint taken: the PET's box says so, and takes the next A,
	 * as BN6's own Save ends on its words (HandleSaveMenu8132B88, bn6f) */
	if (director_pet_saved() && !talk_start(pet_saved_text(), FACE_NONE)) capsule_saved();
}

int pet_key_item(void) {
	if (emu_read8(emu_read32(BN6_TOOLKIT)) != BN6_MODE_SUBMENU) return -1;
	uint32_t m = emu_read32(BN6_TOOLKIT + BN6_TOOLKIT_SUBMENU);
	if (m < BN6_EWRAM || m >= BN6_EWRAM_END || emu_read8(m) != BN6_SUBMENU_KEYITEM) return -1;
	if (emu_read8(m + BN6_SUBMENU_STATE) != 4 || emu_read8(m + BN6_SUBMENU_STEP) != 4) return -1;
	unsigned count = emu_read16(m + BN6_KEYITEM_COUNT);
	unsigned at = (emu_read16(m + BN6_KEYITEM_SCROLL) + emu_read16(m + BN6_KEYITEM_ROW)) * 2u + emu_read8(m + BN6_KEYITEM_COLUMN);
	if (!count || at >= count || at >= 0x6F) return -1;
	return emu_read8(BN6_KEYITEM_LIST + 2 * at);
}

/* The Jukebox's frame: what it plays is the run's as it opens and as it
 * closes, and the cafe's radio waits meanwhile */
static bool jukebox_holds(void) {
	static bool up;
	if (jukebox_shown() && !up) {
		cafe_radio_break(true);
		run_music_opened();
	}
	up = jukebox_shown();
	bool holds = jukebox_update();
	if (up && !jukebox_shown()) {
		run_music_closed();
		cafe_radio_break(false);
	}
	return holds;
}

bool pet_holds(void) {
	bool juke = jukebox_holds(), lib = library_update(), forms = pet_screens_holds();
	const JukeSong *song = jukebox_take();
	if (song && !cafe_radio_request(song)) den_music_start(song);
	return juke || lib || forms;
}

bool pet_second_follows(void) { return library_shown() || pet_screens_second(); }

bool pet_plays_music(void) { return jukebox_shown() || den.concert || den.theme || cafe_radio_holds_music() || run_music_heard(); }

void pet_held(void) {
	run_music_held();
	capsule_held();
}

void pet_away(void) {
	run_music_rest();
	capsule_away();
}

void pet_leave(void) {
	capsule_leave();
	cafe_radio_leave();
	jukebox_shut();
	run_music_leave();
	library_shut();
	pet_screens_leave();
}

void pet_draw(void) {
	uint64_t t = frame_part_begin();
	jukebox_draw();
	frame_part_end("jukebox", t);
	t = frame_part_begin();
	library_draw();
	frame_part_end("library", t);
	t = frame_part_begin();
	pet_screens_draw();
	frame_part_end("forms", t);
}

unsigned pet_frame_how(void) { return !online_visit_away() && pet_menu_unshown() ? EMU_FRAME_UNSHOWN : 0; }

uint32_t pet_keys(uint32_t keys) {
	keys = pet_options_keys(keys);
	/* (the PET's menu: ours over BN6's, but in the Net Square, where the menu is BN6's own) */
	if (!online_visit_away()) keys = pet_menu_keys(keys);
	/* (A on the Jukebox: it opens over the KeyItem screen, the game held under it, scene_emu.c) */
	if (!saving && (keys & KEY_A) && btn_pressed(BTN_A) && !jukebox_shown() && pet_key_item() == PET_ITEM_JUKEBOX) {
		den_music_open(false);
		return keys & ~(uint32_t)KEY_A;
	}
	if (box_wait > 0 && (talk_busy() || --box_wait == 0)) box_wait = 0;
	if (box_wait > 0) return keys & ~(uint32_t)KEY_A;
	if (!saving) return keys;
	/* (B, pressed and let go, till the PET has closed) */
	++saving;
	return (saving / 6) % 2 ? KEY_B : 0;
}
