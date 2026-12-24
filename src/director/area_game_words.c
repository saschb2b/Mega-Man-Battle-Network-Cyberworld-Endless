/* The layers' games' words (area_game_words.h). A HeelNavi on watch talks
 * tough, one box, and the battle is on. */
#include "area_game_words.h"

#include <stdio.h>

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

const char *lookout_arrival(int act, const char *cross) {
	static char words[200];
	const char *there = act ? "@M Even the Undernet got copied...|@M Lan,somebody's keeping watch in here!" :
		"@M A copy of the Undernet...|@M Those Navis are on the lookout,Lan.";
	if (cross) snprintf(words, sizeof words, "%s|@L %s can get rid of 'em!|@M Then get me close and hit A,Lan!", there, cross);
	else snprintf(words, sizeof words, "%s|%s", there, act ? "@L Then let's stay out of sight!" : "@L Then we sneak past!|@M Or up behind 'em!");
	return words;
}

const char *firestorm_words(uint32_t seed, const char *cross) {
	static char mine[160];
	if (cross) {
		if (seed >> 7 & 1) snprintf(mine, sizeof mine, "@M Lan! The floor's heating up!|@L Let it burn! You've got %s!", cross);
		else snprintf(mine, sizeof mine, "@M Is it getting hot in here...?|@L Not for %s! Walk right through!", cross);
		return mine;
	}
	static const char *const words[] = {
		"@M Lan! The floor's heating up!|@L Quick! Behind that steel cube!",
		"@M Is it getting hot in here...?|@L MegaMan! Get behind the cube!",
		"@M Sparks! A fire's coming,Lan!|@L Put that steel cube in its way!",
	};
	return words[(seed >> 7) % (sizeof words / sizeof *words)];
}

const char *patrol_arrival(void) { return "@M HeelNavis on patrol,Lan!|@L Get behind 'em,MegaMan!"; }

const char *power_out_words(uint32_t seed, const char *cross) {
	static char mine[160];
	static const char *const dark[] = { "@M Lan! The lights went out!", "@M Whoa! I can't see a thing!", "@M Lan!? It's pitch-black in here!" };
	static const char *const find[] = { "@L Find some cyberbatteries!", "@L Look around for cyberbatteries!", "@L Then we need cyberbatteries!" };
	int k = (int)((seed >> 7) % 3);
	if (cross) snprintf(mine, sizeof mine, "%s|@L Not for %s! Light it up!", dark[k], cross);
	else snprintf(mine, sizeof mine, "%s|%s", dark[k], find[k]);
	return mine;
}

const char *power_back_words(uint32_t seed) {
	return seed >> 7 & 1 ? "@M The power's back on!|@L Alright! Nice work,MegaMan!" : "@M I can see again,Lan!|@L Alright! Lights on,let's go!";
}

const char *spirits_near_words(uint32_t seed, bool strong) {
	static const char *const first[] = {
		"@M EvilSpirits!? Down here,too!?|@L Good thing I kept your SoulWeapons!",
		"@M Lan! Something woke the EvilSpirits!|@L Then it's time for SoulWeapons!",
	};
	static const char *const tough[] = {
		"@M Some of these are tough,Lan!|@L Then strike 'em from behind!",
		"@M That one isn't red... It's a tough one!|@L Get behind it,MegaMan!",
	};
	return (strong ? tough : first)[seed >> 7 & 1];
}
