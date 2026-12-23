/* reward_pick_text.h. The screen speaks as the PET's own screens do: a
 * name on the band, and the information box in KeyItem's voice, a fact a
 * line (docs/voice/rules.md); what a program does is MegaMan's words of
 * the NaviCust (navicust_words.c), a chip's its card's, BN6's own. */
#include "reward_pick_text.h"

#include <stdio.h>

#include "navicust.h"
#include "reward_pick.h"

const char *reward_pick_title(int kind) {
	static const char *const titles[PICK_KINDS] = {
		"PROGRAM DATA", "CHIP VAULT", "CHIP ORDER", "MEGACHIP VAULT", "SERVER DATA", "GLITCH DATA", "DIVE GIFT", "WORKSHOP", "SYNCHRO DATA", "FRIEND DATA",
	};
	return kind >= 0 && kind < PICK_KINDS ? titles[kind] : "";
}

const char *reward_pick_label(void) { return "INFORMATION"; }

const char *reward_pick_part(int part) { return part == NAVI_PLUS ? "PLUS PART" : part == NAVI_EITHER ? "ANY PART" : "PROG PART"; }

const char *reward_pick_items(void) { return "ITEMS"; }

const char *reward_pick_new(void) { return "NEW"; }

const char *reward_pick_speaker(void) { return "MEGAMAN"; }

const char *reward_pick_roll(void) { return "Reroll all"; }
const char *reward_pick_final(void) { return "Reroll used"; }
const char *reward_pick_support(void) { return "DIVE SUPPORT"; }
const char *reward_pick_question(void) { return "Replace all current gifts?"; }
const char *reward_pick_answer(bool yes) { return yes ? "Yes" : "No"; }
const char *reward_pick_source(bool archived) { return archived ? "FROM THE ARCHIVER" : "ARCHIVE EXTRAS"; }

void reward_pick_odds(char *out, size_t n, int room) {
	if (room <= 20) snprintf(out, n, "HP stays at +%d", room);
	else snprintf(out, n, "50%% +20 HP    50%% +%d HP", room < 60 ? room : 60);
}

void reward_pick_hp_value(char *out, size_t n, int gain) { snprintf(out, n, "+%d HP", gain); }

void reward_pick_hp_info(char *out, size_t n, int gain, int max_hp) {
	snprintf(out, n, "My max HP will go from %d to %d!", max_hp, max_hp + gain);
}

void reward_pick_skip_info(char *out, size_t n, int frags) { snprintf(out, n, "The data breaks into %d BugFrags.", frags); }

const char *reward_pick_purse(void) { return "BUGFRAGS"; }
const char *reward_pick_blocks(void) { return "BLOCKS"; }
const char *reward_pick_compress(void) { return "COMPRESS"; }
const char *reward_pick_working(void) { return "Compressing..."; }

void reward_pick_room_for(char *out, size_t n, const char *program) {
	if (program) snprintf(out, n, "Makes room for %s.", program);
	else snprintf(out, n, "Makes it fit the board.");
}

const char *reward_pick_skip_name(void) { return "BugFrags"; }

const char *reward_pick_hp_name(void) { return "HPMemory"; }
