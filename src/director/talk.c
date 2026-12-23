/* Conversations the director starts: Lan and MegaMan over the PET, Dad's
 * and Chaud's calls. Each is built when it is due into one slot of the
 * free ROM space and run by the game's chat box; the player's keys only
 * page it until it closes. */
#include "talk.h"

#include <stdio.h>

#include "bn6.h"
#include "cinema.h"
#include "debug.h"
#include "director_save.h"
#include "emu.h"
#include "flags.h"
#include "gamecall.h"
#include "layer_objs.h"
#include "place_lines.h"
#include "script_kit.h"
#include "text.h"

#define TALK_AT   FREE_TALK               /* one archive, rewritten for each conversation */
#define TALK_SIZE 0x2000

static struct {
	bool running, seen, refused;
	int t;
	int voice, next;   /* (the picture's box, and the one its script has just run) */
} K;

/* whether a talk may begin: none under way, no chat box of the game's, none refused */
static bool can_begin(void) { return !K.running && !K.refused && !emu_read8(BN6_CHATBOX); }

void talk_refuse(bool on) { K.refused = on; }
bool talk_refused(void) { return K.refused; }

/* The player held for the talk as the game holds him for a dialogue no NPC
 * starts (bn6f owPlayer_lockPlayerForNonNPCDialogue_809E0B0 and its unlock):
 * else the A that pages the text also talks to an NPC he faces, whose chat
 * takes over the box and leaves the NPC unable to talk again. */
static void hold(bool on) {
	emu_write8(BN6_DIALOGUE_LOCK, on ? 1 : 0);
	if (on) { flag_set(BN6_FLAG_DIALOGUE_1718); flag_clear(BN6_FLAG_PLAYER_CAN_MOVE); }
	else { flag_set(BN6_FLAG_PLAYER_CAN_MOVE); flag_clear(BN6_FLAG_DIALOGUE_1719); }
}

static void begin(uint32_t archive, int script) {
	/* (the run as it stood before it, for a quit with it open) */
	director_before_talk();
	hold(true);
	/* (with the frame's own update, or MegaMan and the HP box blink) */
	game_call_then_update(BN6_CHAT_RUN_SCRIPT, archive, (uint32_t)script);
	cinema_input(CINEMA_TALK);
	K.running = true;
	K.seen = false;
	K.t = 0;
}

bool talk_start(const char *boxes, int face) {
	if (!can_begin()) return false;
	static TextArchive a;
	static uint8_t bytes[TEXT_ARCHIVE_MAX];
	ta_begin(&a);
	if (boxes == place_tv) {
		/* The dialogue already holds Lan. Change his standing pose on
		 * the page break, then restore it when the question closes. */
		static const uint8_t turn[] = { BN6_TEXT_PLAYER, 1, 4 };
		static const uint8_t back[] = { BN6_TEXT_PLAYER, 4 };
		bool first = true;
		ta_script(&a);
		ta_pages(&a, boxes, face, &first);
		ta_bytes(&a, turn, sizeof turn);
		ta_pages(&a, place_tv_viewer, face, &first);
		ta_bytes(&a, back, sizeof back);
		ta_end(&a);
	} else ta_talk(&a, boxes, face);
	int n = ta_build(&a, bytes);
	if (emu_debug_on()) fprintf(stderr, "talk: %d bytes%s: %s\n", n, a.full ? ", FULL" : "", boxes);
	if (n > TALK_SIZE) return false;
	emu_write(TALK_AT, bytes, (size_t)n);
	begin(TALK_AT, 0);
	return true;
}

bool talk_ask(const char *boxes, int face, const char *question, int yes_flag) {
	if (!can_begin()) return false;
	static TextArchive a;
	static uint8_t bytes[TEXT_ARCHIVE_MAX];
	ta_begin(&a);
	int no = ta_closing(&a), i = ta_script(&a);
	bool first = true;
	/* (none: the question opens the box itself) */
	if (*boxes) ta_pages(&a, boxes, face, &first);
	/* (the cursor on No, as a vow's patch-up asks) */
	ta_ask_in(&a, face, question, no, !first, true);
	ta_flag_set(&a, yes_flag);
	ta_end(&a);
	int n = ta_build(&a, bytes);
	if (n > TALK_SIZE) return false;
	emu_write(TALK_AT, bytes, (size_t)n);
	begin(TALK_AT, i);
	return true;
}

bool talk_archive(const TextArchive *a, int script) {
	if (!can_begin()) return false;
	static uint8_t bytes[TEXT_ARCHIVE_MAX];
	int n = ta_build(a, bytes);
	if (n > TALK_SIZE) return false;
	emu_write(TALK_AT, bytes, (size_t)n);
	begin(TALK_AT, script);
	return true;
}

bool talk_script(uint32_t archive, int script) {
	if (!can_begin() || !archive || script < 0) return false;
	begin(archive, script);
	return true;
}

void talk_update(void) {
	if (!K.running) return;
	bool open = emu_read8(BN6_CHATBOX) != 0;
	if (open) K.seen = true;
	/* read to its end; a box never shown: a minute on, the keys come back. A box
	 * shown and still open is BN6's to hold MegaMan for as long as it waits (a
	 * question's, a minute on, let him walk off the counter, issue #928) */
	if (K.seen ? !open : ++K.t > 60 * 60) {
		K.running = false;
		hold(false);
		/* (unless a guardian's staging has taken the keys meanwhile) */
		if (cinema_input_mode() == CINEMA_TALK) cinema_input(CINEMA_FREE);
	}
}

int talk_cursor(void) { return emu_read8(BN6_CHATBOX) && emu_read8(BN6_CHATBOX_OPTIONS) >= 2 ? emu_read8(BN6_CHATBOX_CURSOR) : -1; }

void talk_describe(FILE *f) {
	if (talk_cursor() >= 0) fprintf(f, "choice %d/%d\n", talk_cursor() + 1, emu_read8(BN6_CHATBOX_OPTIONS));
}

bool talk_busy(void) { return K.running; }

int talk_voice(void) { return K.voice; }

void talk_see(void) {
	enum { SCRIPT_END = 0xE6 };   /* (ta_end) */
	K.voice = K.next;
	bool open = emu_read8(BN6_CHATBOX) != 0;
	int voice = flag_get(LAYER_VOICE_FACE_FLAG) ? 'V' : flag_get(LAYER_ECHO_FACE_FLAG) ? 'E' : 0;
	/* (all said, and the last page stands a few frames more, till BN6 closes the box on it) */
	if (open && !voice && emu_read8(emu_read32(BN6_CHATBOX_SCRIPT_AT)) == SCRIPT_END) return;
	K.next = open ? voice : 0;
}

void talk_reset(void) {
	if (K.running && cinema_input_mode() == CINEMA_TALK) cinema_input(CINEMA_FREE);
	if (K.running) hold(false);
	K.running = false;
}
