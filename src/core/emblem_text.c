/* A on the picture recalls the moment in
 * MegaMan's words, A again brings back the exact condition. */
#include "emblem_text.h"

#include <stdio.h>

#include "achievement_view.h"
#include "duel_record.h"

/* Each memory and its chip picture share the same permanent save ID.
 * Pictures come from the chip records, independent of ownership. */
static const struct { int chip; const char *memory; } entries[AC_COUNT] = {
	[AC_GUARD] = { 151, "The gate lit up!|We made it,Lan!" },
	[AC_SHORT] = { 272, "That last jack-out...|Home sure felt good." },
	[AC_DEEP] = { 208, "Layer 13!|Still with me,Lan?" },
	[AC_CYCLE] = { 142, "Another Net down here!?|Let's see how deep!" },
	[AC_SECRET] = { 177, "So that's what was|behind that door..." },
	[AC_THREE] = { 107, "Past threat 2!|How high does it go?" },
	[AC_SIX] = { 30, "Those viruses were|fast! So were you!" },
	[AC_TEN] = { 139, "Threat 10! We did it!|Tell Dad,Lan!" },
	[AC_S] = { 195, "An S! Did you see|our Busting LV,Lan?" },
	[AC_FLASH] = { 34, "I blinked and we were|back in the Net!" },
	[AC_THIN] = { 163, "They ran out of room|to dodge!" },
	[AC_QUICK] = { 8, "That guardian barely|had time to move!" },
	[AC_FULL] = { 161, "Look at my HP,Lan!|All the way up!" },
	[AC_THREAD] = { 85, "One more hit and...|Whew!" },
	[AC_SPRINT] = { 168, "Full HP,and look at|that DeleteTime!" },
	[AC_DRY] = { 189, "We saved the Recovery|chips,Lan!" },
	[AC_ORDER] = { 174, "Our order's in!|Thanks,AsterLand!" },
	[AC_DUEL] = { 73, NULL },
	[AC_PROTO] = { 224, NULL },
	[AC_UNDER] = { 167, "That warp gave me|the creeps..." },
	[AC_GLITCH] = { 36, "Lan? La...n!?|Oh! There you are!" },
	[AC_POT] = { 40, "Good call,Lan!|We kept the pot!" },
	[AC_LAB] = { 176, "How did our folder|feel in there?" },
	[AC_CUP] = { 266, "Hear that,Lan?|They're cheering!" },
	[AC_PAID] = { 146, "Our first job,Lan!|Who needs us next?" },
	[AC_TRADE] = { 76, "Hope that chip wins|his NetBattle!" },
	[AC_VOW] = { 180, "We kept our word!|No patch-ups!" },
	[AC_TOWN] = { 166, "Word gets around fast|in Central Town!" },
	[AC_BOARD] = { 202, "Think he'll call you|kid next time,Lan?" },
	[AC_CLUB] = { 233, "The club's got to|let us join now!" },
	[AC_LAB_JOBS] = { 143, "Think Dad's seen|our readings yet?" },
	[AC_DOZEN] = { 138, "Twelve kinds of jobs!|When did we sleep?" },
	[AC_SHELF] = { 9, "Fifty chips already!|Which is your favorite?" },
	[AC_LIBRARY] = { 254, "Look how far we have|to scroll now!" },
	[AC_SPINS] = { 126, "All six colors!|Let's try the NaviCust!" },
	[AC_PROGRAMS] = { 175, "How do we fit all|those programs in?" },
	[AC_CODES] = { 176, "Hey,that one fits now!|Nice work,Lan!" },
	[AC_SONGS] = { 148, "Which one should we|play back home?" },
	[AC_ARCHIVE] = { 190, "Twenty on file!|Thanks,Dad!" },
	[AC_COLORS] = { 194, "Which color suits me|best,Lan?" },
	[AC_STANDARD] = { 1, "Our first folder can|still go all the way!" },
	[AC_BLADE] = { 71, "Nice and close!|Just right for a Sword!" },
	[AC_STORM] = { 30, "Thunder sure got|their attention!" },
	[AC_ZCANON] = { 162, "The Cannons lined up|just right,Lan!" },
	[AC_BUSTING] = { 5, "You kept those chips|coming,Lan!" },
	[AC_LEAN] = { 4, "That hand was quick|to pick!" },
	[AC_STEADY] = { 158, "We had an answer for|every fight!" },
	[AC_NAVI] = { 224, "Good thing we had|our friends along!" },
	[AC_EMBER] = { 20, "Hey,Lan! Is it hot|in the PET too?" },
	[AC_TIDE] = { 181, "That folder made|quite a splash!" },
	[AC_BREAKER] = { 163, "Watch your step!|We cracked a few!" },
	[AC_VARIETY] = { 82, "Five starts,all wins!|Pick another one,Lan!" },
	[AC_ADVANCE] = { 73, "All in one attack!|Did you see that,Lan!?" },
	[AC_SURGE] = { 161, "Hey! I feel better|than when we went in!" },
	[AC_GRIDLOCK] = { 167, "One more step and|they'd be off the Net!" },
	[AC_DARES] = { 182, "That's twice he's lost|a bet to us,Lan!" },
	[AC_CLOCK] = { 174, "We went back twice...|They sure got tough!" },
	[AC_STOCK] = { 1, "Remember our first|folder? It held up!" },
	[AC_TWICE] = { 151, "Lan! We're back here|a THIRD time!?" },
};

int emblem_subject(int id) { return entries[id].chip; }

/* Both of the rival's Emblems remain useful after earning them. The
 * next challenge always follows the shared score, even on an old save. */
const char *emblem_memory(int id) {
	if (id != AC_DUEL && id != AC_PROTO) return entries[id].memory;
	DuelRecord record = duel_record();
	static char words[96];
	if (id == AC_PROTO) {
		snprintf(words, sizeof words, "NetBattles won  %d|Next up  %s", record.wins / 3, duel_next(record.wins));
		return words;
	}
	const char *last;
	switch (record.last.result) {
	case DUEL_FASTER: last = "We beat his time!"; break;
	case DUEL_CLEAN: last = "Not a scratch,Lan!"; break;
	case DUEL_HIT: last = "We got hit,Lan..."; break;
	case DUEL_SLOW: last = "He was faster,Lan."; break;
	case DUEL_TIED: last = "We tied,Lan!"; break;
	case DUEL_DELETED: last = "Those viruses..."; break;
	case DUEL_VICTORY: last = "We beat ProtoMan!!"; break;
	case DUEL_STOPPED: last = "You saved me,Lan."; break;
	case DUEL_RAN:
	case DUEL_WITHDREW: last = "We got away..."; break;
	default: last = "Chaud called again?"; break;
	}
	snprintf(words, sizeof words, "%s|%s", last, record.wins % 3 == 2 ? "It's a NetBattle next!" :
		record.wins % 3 == 1 ? "No hits next time!" : "Let's race again!");
	return words;
}
