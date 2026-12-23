/* Text scripts of the layer objects' chats: the parts every chat is built
 * of (a question, a choice, a flag, a jump, a chip given and its "got"),
 * on the text archives of text.c, and the speaker marks the chat box draws.
 * The chats themselves: service_words.c (the services), reward_words.c (the
 * rewards, gates and gifts), lock_words.c (the set pieces' locks),
 * vendor_words.c (the NaviCust vendor). */
#include "scripts.h"

#include <stdio.h>
#include <string.h>

#include "bn6.h"
#include "emu.h"
#include "rom.h"
#include "script_kit.h"

/* Scripts for the layers' services and choices, on the game's own text
 * commands (bn6f text_script_commands.inc). Who speaks each box is its
 * face: Dr. Hikari's Mr. Progs (in capitals, as the game's own talk),
 * the Net Dealers, MegaMan asking Lan; what MegaMan gets is told the
 * game's way, without a face. */

void chat_marks_install(void) {
	static const char pairs[5][2] = { { 'R', 'V' }, { 'B', 'X' }, { 'E', 'X' }, { 'S', 'P' }, { 'F', 'Z' } };
	uint32_t font = BN6_CHAT_FONT - 0x08000000u, widths = BN6_CHAT_FONT_WIDTHS - 0x08000000u;
	/* (the font where it should be: an 'E' of 8 pixels, its top row full) */
	if (R.data[widths + 0x0F] != 8 || R.data[font + 0x0F * 0x60] != 0x11) return;
	for (int m = 0; m < 5; ++m) {
		int a = 0x0B + pairs[m][0] - 'A', b = 0x0B + pairs[m][1] - 'A';
		int wa = R.data[widths + (uint32_t)a], wb = R.data[widths + (uint32_t)b];
		uint8_t g[0x60] = { 0 };
		for (int y = 0; y < 12; ++y)
			for (int x = 0; x < 16; ++x) {
				int code = x < wa ? a : b, sx = x < wa ? x : x - wa;
				if (sx >= (x < wa ? wa : wb)) continue;
				uint8_t v = R.data[font + (uint32_t)code * 0x60 + (uint32_t)(y * 8 + sx / 2)];
				int ci = sx & 1 ? v >> 4 : v & 15;
				g[y * 8 + x / 2] |= (uint8_t)(x & 1 ? ci << 4 : ci);
			}
		emu_write(BN6_CHAT_FONT + (uint32_t)(0x40 + m) * 0x60, g, sizeof g);
		emu_write8(BN6_CHAT_FONT_WIDTHS + (uint32_t)(0x40 + m), (uint8_t)(wa + wb > 16 ? 16 : wa + wb));
	}
}

/* A Yes/No choice after `question`, asked with `face` as the game's
 * shopkeepers ask it: two options, then select (Yes continues, No and B
 * jump to `no`); in the box a page before it opened, with `after`. A risky
 * one (a fight, a warp away) starts on No: a playtester's A pressed through
 * a strong virus signal's words took it on at Yes, and cost him 150 HP.
 * `pause` frames pass between the question and its options (ts_wait, which
 * no key cuts short): no choice is up to take a press in them. */
static void ask(TextArchive *t, int face, const char *question, int no, bool after, bool risky, int pause) {
	static const uint8_t horizontal[] = { 0xF7, 0x07, 0x0B };        /* ts_position_option_horizontal */
	static const uint8_t yes_opt[] = { 0xEB, 0x00, 0x11, 0x00 };     /* ts_option: left/right to No */
	static const uint8_t no_opt[] = { 0xEB, 0x00, 0x00, 0x11 };
	static const uint8_t space[] = { 0xEC, 0x00, 0x01 };
	uint8_t select[] = { 0xED, 0x06, (uint8_t)(risky ? 1 : 0), 0xFF, (uint8_t)no, 0xFF };   /* (ts_select: its length, the option it starts on) */
	uint8_t wait[] = { 0xEE, 0x00, (uint8_t)pause, (uint8_t)(pause >> 8) };   /* ts_wait */
	if (face >= 0) ta_mugshot(t, face);
	if (after) ta_clear(t); else ta_open(t);
	ta_text(t, question);
	if (pause > 0) ta_bytes(t, wait, sizeof wait);
	ta_bytes(t, horizontal, sizeof horizontal);
	ta_bytes(t, yes_opt, sizeof yes_opt);
	ta_bytes(t, space, sizeof space);
	ta_text(t, " Yes ");
	ta_bytes(t, no_opt, sizeof no_opt);
	ta_bytes(t, space, sizeof space);
	ta_text(t, " No ");
	ta_bytes(t, select, sizeof select);
}

void ta_ask_in(TextArchive *t, int face, const char *question, int no, bool after, bool risky) { ask(t, face, question, no, after, risky, 0); }

/* A choice whose Yes costs (a DarkChip's max HP): on No, as BN6's own are
 * ("MegaMan, jack out?", the "ARE YOU READY?" of a strength test: bn6f
 * CompText87388A8, CompText875F424, ts_select 0x81), and its options
 * ASK_PAUSE frames after its question, so that an A pressed through the
 * words before it takes nothing: kai5's, paging the last box, and kai7's,
 * 80 frames into the question, each took a DarkChip at Yes (session 77).
 * With the question's typing and the choice's own fifth of a second
 * (director_keys.c's A_GUARD) an A counts about a second and a half after
 * the question shows, as a reward pick's (PICK_SEEN). */
#define ASK_PAUSE 66
void ta_ask_costly(TextArchive *t, int face, const char *question, int no) { ask(t, face, question, no, true, true, ASK_PAUSE); }

void ta_ask(TextArchive *t, int face, const char *question, int no) { ta_ask_in(t, face, question, no, false, false); }

void ta_flag_set(TextArchive *t, int flag) {
	uint8_t b[] = { 0xEA, 0x00, (uint8_t)flag, (uint8_t)(flag >> 8) };
	ta_bytes(t, b, sizeof b);
}

void ta_if_flag(TextArchive *t, int flag, int to) {
	uint8_t check[] = { 0xEF, 0x00, (uint8_t)flag, (uint8_t)(flag >> 8), (uint8_t)to, 0xFF };
	ta_bytes(t, check, sizeof check);
}

void ta_if_told(TextArchive *t, ScriptsChoice c, int later) {
	if (c.told >= 0) ta_if_flag(t, c.told, later);
}

void ta_told(TextArchive *t, ScriptsChoice c) {
	if (c.told >= 0) ta_flag_set(t, c.told);
}

int ta_say_flag(TextArchive *t, int face, const char *s, int flag, int next) {
	int i = ta_script(t);
	if (flag >= 0) ta_flag_set(t, flag);
	bool first = true;
	ta_pages(t, s, face, &first);
	if (next >= 0) ta_clear(t);
	ta_end_or(t, next);
	return i;
}

/* closes the box: the answer No */
int ta_closing(TextArchive *t) {
	int i = ta_script(t);
	ta_end(t);
	return i;
}

const uint8_t ta_full_hp[] = { 0xFC, 0x03, 0x13, 0x00 };  /* ts_call_set_full_h_p */

/* ts_item_give_chip: `count` of chip `id` with code index `code` (A=0, *=26) */
void ta_give_chip(TextArchive *t, int id, int code, int count) {
	uint8_t b[] = { 0xF4, 0x10, (uint8_t)id, (uint8_t)(id >> 8), (uint8_t)code, (uint8_t)count };
	ta_bytes(t, b, sizeof b);
}

/* ts_check_give_zenny (BN5's over par gives its Zennys by the same EF 0E) */
void ta_give_zenny(TextArchive *t, int zenny) {
	uint8_t b[] = { 0xEF, 0x0E, (uint8_t)zenny, (uint8_t)(zenny >> 8), (uint8_t)(zenny >> 16), (uint8_t)(zenny >> 24), 0xFF, 0xFF, 0xFF };
	ta_bytes(t, b, sizeof b);
}

/* ts_check_take_zenny: `zenny` taken where MegaMan has it, on in script
 * `paid`; else on in `broke` */
void ta_take_zenny(TextArchive *t, int zenny, int paid, int broke) {
	uint8_t b[] = { 0xEF, 0x0F, (uint8_t)zenny, (uint8_t)(zenny >> 8), (uint8_t)(zenny >> 16), (uint8_t)(zenny >> 24), (uint8_t)paid, (uint8_t)broke,
		(uint8_t)broke };
	ta_bytes(t, b, sizeof b);
}

/* ts_item_give HPMemory, with its jingle */
void ta_give_hp_memory(TextArchive *t, int count) {
	uint8_t b[] = { 0xF4, 0x00, SCRIPTS_HP_MEMORY, (uint8_t)count };
	ta_bytes(t, b, sizeof b);
}

/* What MegaMan got, as the game says it: `MegaMan got:` then the thing in
 * quotes. */
void ta_got(TextArchive *t, const char *thing, bool *first) {
	char line[64];
	snprintf(line, sizeof line, "MegaMan got:\n\"%s\"!!", thing);
	ta_page(t, FACE_NONE, line, *first);
	*first = false;
}

void ta_got_hp(TextArchive *t, int count, bool *first) {
	char thing[32];
	if (count > 1) snprintf(thing, sizeof thing, "%d HPMemory", count);
	else snprintf(thing, sizeof thing, "HPMemory");
	ta_got(t, thing, first);
}

void ta_got_chip(TextArchive *t, const char *chip, int code, bool *first) {
	char thing[40];
	snprintf(thing, sizeof thing, "%s %c", chip, code == 26 ? '*' : 'A' + code);
	ta_got(t, thing, first);
}

/* ts_jump: on in script `to` (the way on, after a branch of the draft) */
void ta_jump(TextArchive *t, int to) {
	uint8_t b[] = { 0xF0, 0x00, (uint8_t)to };
	ta_bytes(t, b, sizeof b);
}

/* BN6's choice (ts_select) among the `n` options just written in a
 * column: the box cleared, a script for each option, and B its own
 * (0xA0), which reads none of them but goes on past the choice (bn6f
 * chatbox_ED_select): here to `b`, the script B means. (Once written with
 * B's script among the options', its press ran past the choice to the
 * talk's end: a Guardian Data's B gave no BugFrags nor marked its reward
 * taken, and it gave its HPMemory and chip again at every talk, issue 16) */
void ta_choose_at(TextArchive *t, const int *scripts, int n, int b, int row) {
	/* The low bits choose the starting option, as in ask(). */
	uint8_t select[6] = { 0xED, (uint8_t)(3 + n), (uint8_t)(0xA0 | row) };
	for (int k = 0; k < n; ++k) select[3 + k] = (uint8_t)scripts[k];
	ta_bytes(t, select, 3 + n);
	ta_jump(t, b);
}

void ta_choose(TextArchive *t, const int *scripts, int n, int b) {
	ta_choose_at(t, scripts, n, b, 0);
}

/* Options in a column, the cursor's up and down going round (ta_choose
 * after them). */
void ta_options(TextArchive *t, const char *const *labels, int n) {
	static const uint8_t space[] = { 0xEC, 0x00, 0x01 };
	for (int k = 0; k < n; ++k) {
		int up = (k + n - 1) % n, down = (k + 1) % n;
		uint8_t opt[] = { 0xEB, 0x00, (uint8_t)(k * 0x11), (uint8_t)(up << 4 | down) };
		ta_bytes(t, opt, sizeof opt);
		ta_bytes(t, space, sizeof space);
		ta_text(t, labels[k]);
		if (k + 1 < n) ta_text(t, "\n");
	}
}

/* A script's end: the way on's question next, where there is one (`next`
 * its script), else the chat's end. */
void ta_end_or(TextArchive *t, int next) {
	if (next >= 0) ta_jump(t, next);
	else ta_end(t);
}

/* ts_print_navi_cust_program5: the program's name, printed by the game */
/* A NaviCust program's name: the shop data's (and EF 1B's) program id
 * counts in fours (the game adds 0x90 to make an item id), its name
 * archive by one; a direct FA takes the name's index (bn6f chatbox_8041FB4:
 * a buffered value goes (value - 0x90) >> 2). The id itself read past the
 * 75 names for most programs and printed garbage into the gift's menu. */
static void ta_program_name(TextArchive *t, int program) {
	uint8_t b[] = { 0xFA, 0x00, (uint8_t)(program >> 2), 0x05 };
	ta_bytes(t, b, sizeof b);
}

void ta_got_program(TextArchive *t, int program, int color, bool *first) {
	uint8_t give[] = { 0xEF, 0x1B, (uint8_t)program, 1, (uint8_t)color };   /* ts_item_give_navi_cust_program */
	static const uint8_t no_face[] = { 0xF5, 0x01 };   /* (the options kept their speaker's) */
	ta_bytes(t, give, sizeof give);
	ta_bytes(t, no_face, sizeof no_face);
	if (*first) ta_open(t);
	else ta_clear(t);
	*first = false;
	ta_text(t, "MegaMan got:\n\"");
	ta_program_name(t, program);
	ta_text(t, "\"!!");
	ta_wait(t);
}

void ta_flag_clear(TextArchive *t, int flag) {
	uint8_t b[] = { 0xEA, 0x01, (uint8_t)flag, (uint8_t)(flag >> 8) };
	ta_bytes(t, b, sizeof b);
}

int ta_sound(TextArchive *t, int sound) {
	int i = ta_script(t);
	uint8_t play[] = { 0xFD, 0x00, (uint8_t)sound, (uint8_t)(sound >> 8) };   /* ts_sound_play00 */
	ta_bytes(t, play, sizeof play);
	ta_end(t);
	return i;
}

int ta_music_fade(TextArchive *t, int sixteenths) {
	int i = ta_script(t);
	/* ts_sound_fade_out on the music's slot, 0x1F, as BN6's own scenes
	 * fade it */
	uint8_t fade[] = { 0xFD, 0x05, 0x1F, (uint8_t)sixteenths };
	ta_bytes(t, fade, sizeof fade);
	ta_end(t);
	return i;
}
