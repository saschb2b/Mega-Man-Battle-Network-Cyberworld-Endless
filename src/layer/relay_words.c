/* SciLab Link Relay's lines (relay_words.h; docs/game/real-op.md,
 * docs/voice/rules.md). Its Mr.Prog runs SciLab's Real Operation test in
 * ALL CAPITALS; Dad checks in the first time a profile meets one. */
#include "relay_words.h"

#include <stdio.h>

#include "script_kit.h"
#include "scripts.h"

int ta_relay(TextArchive *t, int asked, int won, int taken, int lost) {
	int done = ta_say(t, FACE_PROG, "SYNCHRO DATA LOGGED!|GOOD LUCK OUT THERE!");
	int fell = ta_say(t, FACE_PROG, "LINK DROPPED...|RELAY SHUTTING DOWN.");
	int ready = ta_script(t);
	bool rfirst = true;
	ta_pages(t, "YOUR SYNCHRO DATA'S READY!|TAKE ONE!", FACE_PROG, &rfirst);
	ta_flag_set(t, asked);
	ta_end(t);
	int i = ta_script(t);
	ta_if_flag(t, taken, done);
	ta_if_flag(t, won, ready);
	ta_if_flag(t, lost, fell);
	bool first = true;
	ta_pages(t, "HELLO! SCILAB LINK RELAY HERE!", FACE_PROG, &first);
	ta_flag_set(t, asked);
	ta_end(t);
	return i;
}

const char *relay_dad_call(void) {
	return "@D Oh! Lan,you found my Link Relay!|"
		"@L Dad!? What's this Mr.Prog doing here?|"
		"@D Testing a new Real Operation link.|"
		"@D MegaMan fights on his own.|"
		"@D You slot his chips live,Lan!|"
		"@M Leave the dodging to me,Lan!|"
		"@L Alright! Sounds fun!!";
}

const char *relay_terms(int rank, bool again) {
	static const char *const fresh[3] = {
		"SYNC CHECK PROTOCOL READY!|MEGAMAN FIGHTS ON HIS OWN!|LEFT,RIGHT AND A SLOT CHIPS!|B CYCLES ONE. L AND R MOVE HIM!|PASS FOR SYNCHRO DATA AND FULL SYNCHRO!",
		"LIVE FIRE PROTOCOL READY!|A ROGUE NAVI'S ON THE LINE!|ONE TRY! FAIL,AND THE LINK DROPS.|PASS FOR RARE DATA AND FULL SYNCHRO!",
		"FULL SYNCHRO PROTOCOL READY!|OVERCLOCK ON! FASTER GAUGE!|COUNTERS FILL YOUR GAUGE,TOO!|PASS FOR SP DATA AND A FULL HEAL!",
	};
	static const char *const short_t[3] = {
		"THE SYNC CHECK PROTOCOL!|READY TO LINK,MEGAMAN?",
		"THE LIVE FIRE PROTOCOL!|READY TO LINK,MEGAMAN?",
		"THE FULL SYNCHRO PROTOCOL!|READY FOR OVERCLOCK,MEGAMAN?",
	};
	if (rank < 0) rank = 0;
	if (rank > 2) rank = 2;
	return again ? short_t[rank] : fresh[rank];
}

const char *relay_question(void) { return "START REAL-OP\nPROTOCOL?\n"; }

const char *relay_won_words(int rank) {
	static const char *const lines[3] = {
		"SYNCHRO LINK COMPLETE!|TAKE ONE CHIP FROM THE BUFFER!|@M Our sync feels sharper already,Lan!",
		"LIVE FIRE CLEARED!!|TAKE ONE FROM SCILAB'S BUFFER!|@L That was awesome,MegaMan!!",
		"FULL SYNCHRO ACHIEVED!!|DOCTOR HIKARI WILL BE THRILLED!|@L Yeah! We nailed it,MegaMan!!",
	};
	if (rank < 0) rank = 0;
	if (rank > 2) rank = 2;
	return lines[rank];
}

const char *relay_lost_words(bool spared) {
	return spared ? "@L That's enough! Cut the link!|@M Ngh... Sorry,Lan. The link dropped."
		: "@L Let's pull back,MegaMan.|@M Roger,Lan. Link closed.";
}

int ta_relay_take_chip(TextArchive *t, int chip, const char *name, int code, bool full_heal, int taken_flag) {
	int i = ta_script(t);
	bool first = true;
	ta_give_chip(t, chip, code, 1);
	ta_got_chip(t, name, code, &first);
	if (full_heal) ta_bytes(t, ta_full_hp, sizeof ta_full_hp);
	ta_flag_set(t, taken_flag);
	ta_end(t);
	return i;
}

int ta_relay_take_program(TextArchive *t, int program, int color, int taken_flag) {
	int i = ta_script(t);
	uint8_t give[] = { 0xEF, 0x1B, (uint8_t)program, 1, (uint8_t)color };
	ta_bytes(t, give, sizeof give);
	static const uint8_t no_face[] = { 0xF5, 0x01 };
	ta_bytes(t, no_face, sizeof no_face);
	ta_open(t);
	ta_text(t, "MegaMan got:\n\"");
	ta_program_name(t, program);
	ta_text(t, "\"!!");
	ta_wait(t);
	ta_flag_set(t, taken_flag);
	ta_end(t);
	return i;
}
