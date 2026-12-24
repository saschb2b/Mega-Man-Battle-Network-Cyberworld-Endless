/* The EvilSpirits' words (spirits_words.h). BN6 asks before every strike
 * and cheers after it; five strikes are five decisions, and the aim shows
 * them. */
#include "spirits_words.h"

#include "bn6_field_games.h"
#include "script_kit.h"

/* The BugFrags the scene has counted, given and told: ts_check_give_bug_frags
 * and ts_print_buffer03 of the count */
static void pay(TextArchive *t) {
	static const uint8_t give[] = { 0xEF, 0x12, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, count[] = { 0xFA, 0x03, 0x00, 0x03 };
	ta_script(t);
	ta_page(t, FACE_NONE, "The spirits broke up\ninto BugFrags!!", true);
	ta_clear(t);
	ta_bytes(t, give, sizeof give);
	ta_text(t, "MegaMan got:\n");
	ta_bytes(t, count, sizeof count);
	ta_text(t, " BugFrags!!");
	ta_wait(t);
	ta_end(t);
}

void ta_spirits(TextArchive *t) {
	for (int i = 0; i < BN6_SPIRITS_LINES; ++i) {
		if (i == 8) ta_say(t, FACE_LAN, "Watch out!!");
		else if (i == 0xC) ta_talk(t, "@M They're gone,Lan!|@L Alright! It's quiet again!", FACE_MEGAMAN);
		else if (i == 0xD) ta_talk(t, "@M That was my last strike...|@L Let's get out of here!", FACE_MEGAMAN);
		else if (i == 0x11) pay(t);
		else { ta_script(t); ta_end(t); }
	}
}
