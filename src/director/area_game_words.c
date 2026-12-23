/* The layers' games' words (area_game_words.h). A HeelNavi on watch talks
 * tough, one box, and the battle is on. */
#include "area_game_words.h"

const char *lookout_shout(uint32_t seed) {
	static const char *const shouts[] = {
		"Hey! Who goes there!?",
		"Heh heh heh... I see you,kid!",
		"Hold it right there!",
		"Intruder! Get him!",
		"Nobody sneaks past me!",
		"Heh! Wrong turn,blue boy!",
		"You're not from around here...",
		"Gotcha! Viruses,he's all yours!",
	};
	return shouts[(seed >> 7) % (sizeof shouts / sizeof *shouts)];
}

const char *lookout_arrival(int act) {
	return act ? "@M Even the Undernet got copied...|@M Lan,somebody's keeping watch in here!|@L Then let's stay out of sight!"
		: "@M A copy of the Undernet...|@M Those Navis are on the lookout,Lan.|@L Then we sneak past!|@M Or up behind 'em!";
}

const char *firestorm_words(uint32_t seed) {
	static const char *const words[] = {
		"@M Lan! The floor's heating up!|@L Quick! Behind that steel cube!",
		"@M Is it getting hot in here...?|@L MegaMan! Get behind the cube!",
		"@M Sparks! A fire's coming,Lan!|@L Put that steel cube in its way!",
	};
	return words[(seed >> 7) % (sizeof words / sizeof *words)];
}
