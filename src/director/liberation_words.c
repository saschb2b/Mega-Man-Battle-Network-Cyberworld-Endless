/* What is said and shown on a liberation's board (docs/game/liberation/):
 * Lan and MegaMan knew BN5's Liberation Missions, Nebula's dark areas
 * taken back panel by panel, so they name what they see in its words. */
#include "liberation_words.h"

#include <stdio.h>
#include <string.h>

#include "liberation_state.h"

const char *const lib_card_line = "A layer here has gone dark";

const char *lib_briefing_words(int holes, int par) {
	static char words[320];
	snprintf(words, sizeof words, "@L Whoa! This whole layer's gone dark!|@M Like Nebula's dark areas,Lan!|"
		"@M %s out there... And a Darkloid behind %s.|@L Then let's liberate it! Par's %d phases.",
		holes == 1 ? "A DarkHole" : holes == 2 ? "Two DarkHoles" : holes == 3 ? "Three DarkHoles" : holes == 4 ? "Four DarkHoles" : "Five DarkHoles",
		holes == 1 ? "it" : "them", par);
	return words;
}

const char *lib_battle_words(int fight, bool won, bool one_turn, int panels, int holes_left, bool guardian_back) {
	static char words[200];
	if (!won) return "@M Phew... It's still dark there.";
	if (fight == LIB_FIGHT_DARKLOID) return "";
	if (fight == LIB_FIGHT_HOLE)
		return holes_left ? "@M The DarkHole's closed!" : "@M That's every DarkHole!|@L The Darkloid's open now. Let's go!";
	if (fight == LIB_FIGHT_GUARDIAN)
		return guardian_back ? "@M Got it!|@M ...Its DarkHole will send another." : "@M Got it!";
	if (one_turn && panels > 0) {
		snprintf(words, sizeof words, "@M One turn! %d more panel%s cleared!", panels, panels == 1 ? "" : "s");
		return words;
	}
	return "";
}

const char *lib_item_words(bool heart, int op) {
	static char words[80];
	if (heart) return "@M A heart! That's better.";
	snprintf(words, sizeof words, "@M Order Points! We've got %d now.", op);
	return words;
}

const char *lib_bonus_found_words(void) { return "@M A BonusPanel!"; }

const char *lib_full_words(bool heart) { return heart ? "@M A heart! ...But we're not even hurt." : "@M HP's full already... Oh well!"; }

const char *lib_bonus_words(int slot, int op) {
	static char words[80];
	static const char *const said[5] = {
		"@M Nothing can hit us this phase!",
		"@M HP full! That's better.",
		"",
		"@M A BattleChip!",
		"@M That hits the nearest enemy hard!",
	};
	if (slot == 2) {
		snprintf(words, sizeof words, "@M Five Order Points! We've got %d now.", op);
		return words;
	}
	return said[slot >= 0 && slot < 5 ? slot : 0];
}

const char *lib_key_words(bool sealed) {
	return sealed ? "@M A key! The barrier round that dark spot just opened!" : "@M A key! A BarrierPanel just opened!";
}

const char *lib_trap_words(int hp) {
	static char words[80];
	snprintf(words, sizeof words, "@M Ow! That panel was trapped! %d damage...", hp);
	return words;
}

const char *lib_route_words(void) {
	return "@M Lan,look! A way out of here nobody's used...|@L Another way on? Let's remember it!";
}

const char *lib_rest_words(void) { return "@M Phew... Resting helps."; }

const char *lib_team_words(const char *names) {
	static char words[160];
	if (!names || !names[0]) return "";
	snprintf(words, sizeof words, "@M But we're not alone this time!|@L Yeah! %s came along!", names);
	return words;
}

const char *lib_mate_down_words(const char *name) {
	static char words[120];
	/* (by name, not "him": Meddy is on the team too) */
	snprintf(words, sizeof words, "@M %s!!|@L No... We'll have to go on without %s.", name, name);
	return words;
}

const char *lib_strike_words(int kind, const char *darkloid) {
	/* (the guardians' as BN5's speak theirs: a cry and their attack's name;
	 * the Darkloid's in his own habit of speech, docs/voice/rules.md) */
	static const char *const guardians[4] = { "", "@N Grrrah!! BeastBreath!!", "@N Kyaaah!! HawkAttack!!", "@N Out of my way!! DarkSlash!!" };
	static const struct { const char *name, *line; } darkloids[] = {
		{ "HeatMan", "C'mon!! Feel the heat!" },
		{ "ElecMan", "...tzz. Feel the current." },
		{ "SlashMan", "Slaaash!! Gotcha!" },
		{ "EraseMan", "Hyahaha! You're mine!" },
		{ "ChargeMan", "Choo,choo!! Full steam ahead!" },
		{ "SpoutMan", "G-Go away,drip!" },
		{ "TomahawkMan", "There's a saying... Strike first!" },
		{ "TenguMan", "Hmph! Too slow,grasshopper!" },
		{ "GroundMan", "Whiiir! Dig in!" },
		{ "DustMan", "Gahaha! Into the trash!" },
		{ "BlastMan", "Kwohohoho... Burn!" },
		{ "DiveMan", "Awooga! Torpedoes away!" },
		{ "CircusMan", "Ahoo,hoo,hoo! Showtime!" },
		{ "JudgeMan", "Order! Hear thy sentence!" },
		{ "ElementMan", "PIKIRARA!!|...You are in reach." },
		{ "Colonel", "Stand down. Now!" },
		{ "KnightMan", "Forgive me. I must strike!" },
		{ "ShadowMan", "...Too close." },
		{ "NumberMan", "Your number's up!" },
		{ "ToadMan", "Ribbit! Take this!" },
		{ "ShadeMan", "Kukuku... Let me have a taste of you!" },
		{ "BlizzardMan", "Brrr-hahaha! Snowball!" },
		{ "CloudMan", "Rumble,rumble! Thunder!" },
		{ "CosmoMan", "Feel the weight of the stars!" },
		{ "DarkMega", "...You can't outrun yourself." },
		{ "ProtoMan", "Hmph. You're open." },
	};
	if (kind != UNIT_DARKLOID) return guardians[kind & 3];
	for (size_t i = 0; darkloid && i < sizeof darkloids / sizeof *darkloids; ++i)
		if (!strcmp(darkloids[i].name, darkloid)) return darkloids[i].line;
	return "You're in my reach!";
}

const char *lib_won_words(const char *tally, int tier, int phases, int par) {
	static char words[400];
	/* (BN5's own tally where its ROM is there, read as the board is won, its
	 * boxes MegaMan's; the prize follows it, a chip or over par zenny, as
	 * BN5's tiers) */
	if (tally && tally[0]) {
		snprintf(words, sizeof words, "@M %s", tally);
		return words;
	}
	const char *how = phases <= par - 2 ? "@L Two under par! Way to go!" : phases <= par ? "@L Right on par!" : "@L Over par... But we did it!";
	snprintf(words, sizeof words, "@M The Darkloid's deleted!|@L %d phases...|%s", phases, how);
	return words;
}

const char *lib_exit_words(void) { return "@M The exit's open,Lan!"; }

const char *lib_entrance_words(const char *darkloid) {
	/* (said once, at his first turn, as BN5's Darkloids claim their area:
	 * each in his own habit of speech, docs/voice/rules.md, The guardians) */
	static const struct { const char *name, *line; } darkloids[] = {
		{ "HeatMan", "This whole area's my furnace now! C'mon!" },
		{ "ElecMan", "...tzz. This area runs on my current." },
		{ "SlashMan", "Slaaash! This turf's mine now!" },
		{ "EraseMan", "Hyahaha! This dark is my hunting ground!" },
		{ "ChargeMan", "Choo,choo! All aboard the dark line!" },
		{ "SpoutMan", "Th-This dark is mine,drip! Stay out!" },
		{ "TomahawkMan", "There's a saying... The dark keeps what it takes!" },
		{ "TenguMan", "Hmph! Cross my dark if you can,grasshopper!" },
		{ "GroundMan", "Whiiir! I've dug in deep down here!" },
		{ "DustMan", "Gahaha! This whole place is my dump now!" },
		{ "BlastMan", "Kwohohoho... This area will burn for me." },
		{ "DiveMan", "Awooga! These dark waters are mine!" },
		{ "CircusMan", "Ahoo,hoo,hoo! Welcome to my dark big top!" },
		{ "JudgeMan", "Order! This area is under my rule now!" },
		{ "ElementMan", "PIKIRARA...|...This area belongs to the dark." },
		{ "Colonel", "This area is under my command. Turn back." },
		{ "KnightMan", "I hold this land now. Come,if you dare!" },
		{ "ShadowMan", "...This darkness is mine." },
		{ "NumberMan", "Your odds in my area? Zero point zero!" },
		{ "ToadMan", "Ribbit! This whole swamp of dark is mine!" },
		{ "ProtoMan", "...This dark is under my blade. Turn back." },
		/* (BN5's Darkloids, a habit each from his look: ShadeMan's vampire
		 * chuckle, BlizzardMan's snow, CloudMan's thunder, CosmoMan's
		 * stars) */
		{ "ShadeMan", "Kukuku... This dark is my feeding ground now." },
		{ "BlizzardMan", "Brrr-hahaha! This area's my ski slope now!" },
		{ "CloudMan", "Rumble,rumble! A storm's brewing over my area!" },
		{ "CosmoMan", "The stars have chosen... This area belongs to the dark." },
		/* (DarkMegaMan, MegaMan's own dark given form: few words, cold, MegaMan's voice turned) */
		{ "DarkMega", "...So you came,MegaMan. This dark is mine now." },
	};
	for (size_t i = 0; darkloid && i < sizeof darkloids / sizeof *darkloids; ++i)
		if (!strcmp(darkloids[i].name, darkloid)) return darkloids[i].line;
	return "This area's mine now!";
}

const char *lib_unit_name(int kind) {
	static const char *const names[4] = { "Darkloid", "BigBrute", "TinHawk", "Bladia" };
	return names[kind & 3];
}

const char *lib_command_label(int cmd, int command) {
	static const char *const labels[LIB_CMDS] = { "Liberation", "LongSwrd", "Pass" };
	/* (BN5's own names for its Navis' commands) */
	static const char *const commands[] = {
		[LIB_DO_NONE] = "", [LIB_DO_LONGSWRD] = "LongSwrd", [LIB_DO_SCRENDIV] = "ScrenDiv", [LIB_DO_TOMAHAWK] = "TomahawkSwing",
		[LIB_DO_NUMBER] = "NumberCheck", [LIB_DO_SNEAK] = "SneakAttack", [LIB_DO_MELODY] = "LifeMelody",
		[LIB_DO_NAPALM] = "Napalm", [LIB_DO_WIDESWRD] = "WideSwrd", [LIB_DO_MAGNET] = "MagnetBarrier",
		[LIB_DO_SEARCH] = "PanelSearch", [LIB_DO_BOMB] = "BombLiberation",
	};
	if (cmd == LIB_CMD_LONGSWRD && command >= 0 && command < LIB_DOS) return commands[command];
	return cmd >= 0 && cmd < LIB_CMDS ? labels[cmd] : "";
}

const char *const lib_label_player_phase = "PLAYER PHASE", *const lib_label_enemy_phase = "DARKLOID PHASE",
	*const lib_label_phase = "PHASE", *const lib_label_par = "PAR", *const lib_label_op = "ORDER", *const lib_label_menu = "COMMAND";

const char *lib_faced_label(int kind) {
	switch (kind) {
	case LIB_DARK: case LIB_ITEM: return "Dark panel";
	case LIB_HOLE: return "DarkHole";
	case LIB_RING: return "Darkloid ring";
	case LIB_BONUS: return "BonusPanel";
	case LIB_TRAP: return "Trapped panel";
	case LIB_BAR: return "BarrierPanel";
	case LIB_CLEAN: return "Clean panel";
	default: return "";
	}
}
