/* A on the picture recalls the moment in
 * MegaMan's words, A again brings back the exact condition. */
#include "emblem_text.h"

#include "achievement_view.h"
#include "bn6_faces.h"
#include "duel_record.h"

/* Each memory and its picture share the same permanent save ID. Pictures
 * come from the chip records, independent of ownership, and no two goals
 * have the same. A friend's goal shows who it was with. */
static const struct { int chip; const char *memory; int face; } entries[AC_IDS] = {
	[AC_GUARD] = { 151, "The gate lit up!|We made it,Lan!" },
	[AC_SHORT] = { 272, "That last jack-out...|Home sure felt good." },
	[AC_DEEP] = { 24, "Layer 13!|Still with me,Lan?" },
	[AC_CYCLE] = { 142, "Another Net down here!?|Let's see how deep!" },
	[AC_SECRET] = { 177, "So that's what was|behind that door..." },
	[AC_THREE] = { 107, "Past threat 2!|How high does it go?" },
	[AC_SIX] = { 31, "Those viruses were|fast! So were you!" },
	[AC_TEN] = { 139, "Threat 10! We did it!|Tell Dad,Lan!" },
	[AC_S] = { 195, "An S! Did you see|our Busting LV,Lan?" },
	[AC_FLASH] = { 57, "I blinked and we were|back in the Net!" },
	[AC_THIN] = { 163, "They ran out of room|to dodge!" },
	[AC_QUICK] = { 173, "That guardian barely|had time to move!" },
	[AC_FULL] = { 161, "Look at my HP,Lan!|All the way up!" },
	[AC_THREAD] = { 85, "One more hit and...|Whew!" },
	[AC_SPRINT] = { 168, "Full HP,and look at|that DeleteTime!" },
	[AC_DRY] = { 189, "We saved the Recovery|chips,Lan!" },
	[AC_ORDER] = { 174, "Our order's in!|Thanks,AsterLand!" },
	[AC_DUEL] = { 73, "Think Chaud wants|another round?" },
	[AC_PROTO] = { 224, "We beat the real|ProtoMan,Lan!" },
	[AC_UNDER] = { 167, "That warp gave me|the creeps..." },
	[AC_GLITCH] = { 36, "Lan? La...n!?|Oh! There you are!" },
	[AC_POT] = { 40, "Good call,Lan!|We kept the pot!" },
	[AC_LAB] = { 150, "How did our folder|feel in there?" },
	[AC_CUP] = { 146, "Hear that,Lan?|They're cheering!" },
	[AC_PAID] = { 104, "Our first job,Lan!|Who needs us next?" },
	[AC_TRADE] = { 12, "Hope that chip wins|his NetBattle!" },
	[AC_VOW] = { 180, "We kept our word!|No patch-ups!" },
	[AC_TOWN] = { 170, "Word gets around fast|in Central Town!" },
	[AC_BOARD] = { 202, "Think he'll call you|kid next time,Lan?" },
	[AC_CLUB] = { 233, "The club's got to|let us join now!" },
	[AC_LAB_JOBS] = { 55, "Think Dad's seen|our readings yet?" },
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
	[AC_STEADY] = { 80, "We had an answer for|every fight!" },
	[AC_NAVI] = { 221, "Good thing we had|our friends along!" },
	[AC_EMBER] = { 20, "Hey,Lan! Is it hot|in the PET too?" },
	[AC_TIDE] = { 181, "That folder made|quite a splash!" },
	[AC_BREAKER] = { 89, "Watch your step!|We cracked a few!" },
	[AC_VARIETY] = { 82, "Five starts,all wins!|Pick another one,Lan!" },
	[AC_ADVANCE] = { 72, "All in one attack!|Did you see that,Lan!?" },
	[AC_SURGE] = { 160, "Hey! I feel better|than when we went in!" },
	[AC_GRIDLOCK] = { 135, "One more step and|they'd be off the Net!" },
	[AC_DARES] = { 196, "That's twice he's lost|a bet to us,Lan!" },
	[AC_CLOCK] = { 144, "We went back twice...|They sure got tough!" },
	[AC_STOCK] = { 2, "Remember our first|folder? It held up!" },
	[AC_TWICE] = { 117, "Lan! We're back here|a THIRD time!?" },
	[AC_ECHO] = { 187, "That was us,Lan...|And he's home now!" },
	[AC_DARK] = { 186, "That power...|Never again,Lan. OK?" },
	[AC_SYNC] = { 191, "I could feel every|move you made,Lan!" },
	[AC_PAYBACK] = { 165, "We owed that Navi one!|Now we're even!" },
	[AC_CROSS] = { 227, "It felt like we were|fighting side by side!" },
	[AC_BEAST] = { 319, "I was still me...|You kept me here,Lan." },
	[AC_WHO] = { 193, "Twelve Navis,Lan!|Who have we missed?" },
	[AC_BASS] = { 301, "He'll be back,Lan.|So will we!" },
	[AC_LIBERATE] = { 304, "Look at the panels,Lan!|All the dark is gone!" },
	[AC_PAR] = { 198, "Two phases to spare!|That was some team!" },
	[AC_RELAY] = { 81, "You slotted that chip|before I even asked!" },
	[AC_PROTOCOL] = { 183, "Dad ran out of tests!|He's making more..." },
	[AC_PARTNER] = { 131, "It came running|the moment you called!" },
	[AC_GROWN] = { 133, "It used to fit on|my helmet,Lan!" },
	[AC_GAMES] = { 50, "Eight games,Lan!|They never get tired!" },
	[AC_TEN_HOME] = { 123, "I counted ten beds!|No,eleven. One's mine!" },
	[AC_FINISH] = { 120, "Did you see its face?|It's so proud,Lan!" },
	[AC_RARE] = { 97, "Look at it shine!|It hardly fits in here!" },
	[AC_TUNES] = { 147, "Now it's stuck in my|head too,Lan!" },
	[AC_DEN] = { 37, "Everybody's home!|...Who's feeding them?" },
	[AC_DINNER] = { 64, "I could hear it sizzle|from in here!" },
	[AC_GUIDE] = { 113, "I know what that Met's|thinking now!" },
	[AC_STD] = { 197, "Every single one,Lan!|Which one was last?" },

	[AC_DUCKS] = { .face = FACE_MAYL, .memory = "All of you made it!|Even that one duck!" },
	[AC_CONFIDE] = { .face = FACE_ROLL, .memory = "They were so glad|you showed up,Lan!" },
	[AC_FIVE] = { .face = FACE_DEX, .memory = "Five friends! We need|a bigger table,Lan!" },
	[AC_PLAYED] = { .face = FACE_GUTS, .memory = "GutsMan wants revenge!|...So does everybody!" },
	[AC_COFFEE] = { .face = FACE_PROG, .memory = "Did I get cocoa on|my helmet?" },
	[AC_CHAIN] = { .face = FACE_CLERK, .memory = "Pop,pop,pop...|Ten times,Lan! TEN!" },
	[AC_COMFORT] = { .face = FACE_YAI, .memory = "We got that Navi back!|Let's go tell them!" },
	[AC_HANDS] = { .face = FACE_LAN, .memory = "Wait... Did we skip|the sink?" },
	[AC_DRILL] = { .face = FACE_GUTS, .memory = "GUTS! BAM! I can still|hear that hammer!" },
	[AC_RESCUE] = { .face = FACE_NAVI_ROSE, .memory = "Almost there! Almost...|We made it,GutsMan!" },
	[AC_DUET] = { .face = FACE_ROLL, .memory = "Hmm,hmm,hmmm...|Oh! Were you listening?" },
	[AC_SIGNS] = { .face = FACE_GLIDE, .memory = "First try! Did you see|Yai's face?" },
	[AC_LIGHT] = { .face = FACE_MICK_NAVI, .memory = "I didn't look,Lan!|...OK,I looked once." },
	[AC_BOXES] = { .face = FACE_NAVI, .memory = "Three for three!|Do we get a receipt?" },
	[AC_KNOWN] = { .face = FACE_TECH, .memory = "They knew my name!|GutsMan was so jealous!" },
	[AC_TWELVE] = { .face = FACE_HEEL, .memory = "Nobody's left down|there,Lan. Nobody!" },
};

int emblem_subject(int id) { return entries[id].chip; }
int emblem_face(int id) { return entries[id].chip ? FACE_NONE : entries[id].face; }

/* CHAT is a memory. The schedule belongs to Dad's Records. */
const char *emblem_memory(int id) {
	if (id != AC_DUEL && id != AC_PROTO) return entries[id].memory;
	DuelRecord record = duel_record();
	if (id == AC_PROTO) return record.wins >= 6 ? "Remember our first|win over ProtoMan?" : entries[id].memory;
	switch (record.last.result) {
	case DUEL_FASTER: return "We beat his time!|Did you see it,Lan?";
	case DUEL_CLEAN: return "We beat his time|again,Lan!";
	case DUEL_HIT: return "I got hit,Lan...|We were so close!";
	case DUEL_SLOW: return "We got them all,but|he was faster...";
	case DUEL_TIED: return "The exact same time!|Can you believe it?";
	case DUEL_DELETED: return "Those viruses...|That was rough,Lan.";
	case DUEL_VICTORY: return "We beat ProtoMan!!|We really did it!";
	case DUEL_STOPPED: return "Thanks for stopping|the battle,Lan.";
	case DUEL_RAN:
	case DUEL_WITHDREW: return "We got away...|You OK,Lan?";
	default: return entries[id].memory;
	}
}
