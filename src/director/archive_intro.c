/* Follow the walk from the blue ring to Mr.Prog's desk, then return to
 * MegaMan. The script holds the player across both moves. Each starts
 * when its preceding box closes, however quickly the player reads. */
#include "director_home.h"

#include "archive_screen.h"
#include "camera.h"
#include "flags.h"
#include "home_words.h"
#include "hp_garden.h"
#include "script_kit.h"
#include "talk.h"

enum { PAN = 36 };
static bool greeting;
static int progress;

bool home_archive_greet(bool taught) {
	static TextArchive a;
	static const uint8_t close[] = { 0xE8, 0x01 };        /* ts_msg_close */
	static const uint8_t move[] = { 0xEE, 0, PAN, 0 };    /* ts_wait */
	ta_begin(&a);
	int script = ta_script(&a);
	if (!taught) {
		ta_page(&a, FACE_MEGAMAN, home_spot_keeper, true);
		ta_bytes(&a, close, sizeof close);
		ta_clear(&a);
	}
	ta_flag_set(&a, ARCHIVE_HEARD_FLAG);
	ta_bytes(&a, move, sizeof move);
	ta_page(&a, FACE_PROG, home_keeper_words(profile.archive_manual), true);
	ta_bytes(&a, close, sizeof close);
	ta_clear(&a);
	ta_flag_clear(&a, ARCHIVE_HEARD_FLAG);
	ta_bytes(&a, move, sizeof move);
	if (!taught) ta_page(&a, FACE_MEGAMAN, home_ready, true);
	ta_end(&a);
	greeting = talk_archive(&a, script);
	return greeting;
}

bool home_archive_tells(void) {
	bool asks = camp_story_noted(NOTE_GIFT) && camp_story_noted(NOTE_THANKED), knows = camp_story_noted(NOTE_FILED);
	int note = knows ? NOTE_FETCHED : NOTE_FILED;
	if (!camp_story_on() || !(knows ? camp_story_told(CAMP_DREW) : asks) || camp_story_noted(note)) return false;
	if (!talk_start(knows ? home_fetched_words : home_filed_words, FACE_PROG)) return false;
	camp_story_note(note);
	return true;
}

void home_archive_end_pan(void) {
	if (!greeting) return;
	camera_focus(0, 0, 0);
	flag_clear(ARCHIVE_HEARD_FLAG);
	progress = 0;
	greeting = false;
}

bool home_archive_pan(void) {
	if (!greeting) return false;
	if (!home_in_hp() || !talk_busy()) { home_archive_end_pan(); return true; }
	if (flag_get(ARCHIVE_HEARD_FLAG)) {
		if (progress < PAN) ++progress;
	} else if (progress) --progress;
	/* Ease both ends. Leave both the keeper and terminal above the box. */
	int t = progress * 256 / PAN;
	int weight = t * t * (768 - 2 * t) / 65536;
	camera_focus(HP_FILE_X - 3, HP_FILE_Y + 21, weight);
	return true;
}
