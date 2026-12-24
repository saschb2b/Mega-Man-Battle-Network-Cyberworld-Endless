/* A tournament's lines (tourney_words.h; docs/game/tournament.md,
 * docs/voice/rules.md). Its Mr.Prog runs it, in capitals as Mr.Progs
 * speak; he says what it is in kind (three rounds in a row, no patch-up
 * between, one try, what its champion takes), never who is in it: BN4's
 * bracket shows them. */
#include "tourney_words.h"

#include <stdio.h>

#include "rom.h"
#include "script_kit.h"
#include "scripts.h"

int ta_tourney(TextArchive *t, int asked, int won, int lost) {
	int champion = ta_say(t, FACE_PROG, "WHAT A FINAL,CHAMPION!|SEE YOU AT THE NEXT ONE!");
	int fell = ta_say(t, FACE_PROG, "THE TOURNAMENT'S OVER!|TRAIN HARD,MEGAMAN!");
	int i = ta_script(t);
	ta_if_flag(t, won, champion);
	ta_if_flag(t, lost, fell);
	bool first = true;
	ta_pages(t, "WELCOME,NETBATTLER!", FACE_PROG, &first);
	ta_flag_set(t, asked);
	ta_end(t);
	return i;
}

int ta_tourney_fan(TextArchive *t, int k, int face, int won, int lost) {
	bool first = k == 1;
	int cheer = ta_say(t, face, first ? "That was amazing!!|You're the champion!" : "Whoa... What a final!");
	int sorry = ta_say(t, face, first ? "Aw... Good NetBattle,though!" : "Tough luck... You were close!");
	int i = ta_script(t);
	ta_if_flag(t, won, cheer);
	ta_if_flag(t, lost, sorry);
	bool top = true;
	ta_pages(t, first ? "You entering? I'm just watching!" : "Three in a row... I'd never last!", face, &top);
	ta_end(t);
	return i;
}

int ta_tourney_projector(TextArchive *t, int study, int entered) {
	int off = ta_say(t, FACE_MEGAMAN, "It's switched off now.");
	int i = ta_script(t);
	ta_if_flag(t, entered, off);
	bool first = true;
	ta_pages(t, "The tournament's entrants,Lan!", FACE_MEGAMAN, &first);
	ta_flag_set(t, study);
	ta_end(t);
	return i;
}

/* As written on the bracket supplied by this cartridge. */
static const char *tournament_name(int rank) {
	static const char *const names[2][4] = {
		{ "DEN BATTLE", "EAGLE", "RED SUN", "FREE" },
		{ "CITY BATTLE", "HAWK", "BLUE MOON", "FREE" },
	};
	return names[xrom_blue_moon()][rank];
}

const char *tourney_terms(int rank, int chips, const char *back, bool again) {
	static char words[400];
	rank = rank < 0 ? 0 : rank > 3 ? 3 : rank;
	const char *name = tournament_name(rank);
	if (again) {
		snprintf(words, sizeof words, "THE %s TOURNAMENT!|READY NOW,MEGAMAN?", name);
		return words;
	}
	char greeting[96];
	if (!rank) snprintf(greeting, sizeof greeting, "THE %s TOURNAMENT IS ON!", name);
	else if (rank == 1) snprintf(greeting, sizeof greeting, "OUR %s CHAMPION!|THIS IS THE %s TOURNAMENT!", xrom_blue_moon() ? "CITY" : "DEN", name);
	else if (rank == 2) snprintf(greeting, sizeof greeting, "THE %s CHAMPION!|THIS IS THE %s TOURNAMENT!", tournament_name(1), name);
	else snprintf(greeting, sizeof greeting, "THE %s CHAMPION!|THE FREE TOURNAMENT IS OPEN!", tournament_name(2));
	int k = snprintf(words, sizeof words, "%s|THREE ROUNDS IN A ROW,NO PATCH-UPS!|", greeting);
	if (back) k += snprintf(words + k, sizeof words - (size_t)k, "%s IS BACK FOR A REMATCH!|", back);
	snprintf(words + k, sizeof words - (size_t)k, "%s|ONE TRY! LOSE,AND YOU'RE OUT.",
		chips >= 3 ? "THE CHAMPION TAKES ALL THREE NAVI CHIPS!" : chips == 2 ? "THE CHAMPION TAKES TWO NAVI CHIPS!" : "THE CHAMPION TAKES THE FINAL'S NAVI CHIP!");
	return words;
}

const char *tourney_question(void) { return "ENTER THE\nTOURNAMENT?\n"; }

int ta_tourney_prize(TextArchive *t, int rank, const int *chip, const char *const *name, const int *code, int n, int won) {
	char crown[64];
	snprintf(crown, sizeof crown, "MEGAMAN WINS THE %s TOURNAMENT!", tournament_name(rank < 0 ? 0 : rank > 3 ? 3 : rank));
	int i = ta_script(t);
	bool first = true;
	ta_pages(t, crown, FACE_PROG, &first);
	for (int k = 0; k < n; ++k) {
		if (chip[k] <= 0) continue;
		ta_give_chip(t, chip[k], code[k], 1);
		ta_got_chip(t, name[k], code[k], &first);
		ta_got_dark(t, chip[k], name[k], &first);
	}
	ta_bytes(t, ta_full_hp, sizeof ta_full_hp);   /* (the champion patched up, unsaid) */
	ta_pages(t, "@L We won the whole thing,MegaMan!!", FACE_LAN, &first);
	ta_flag_set(t, won);
	ta_end(t);
	return i;
}

const char *tourney_lost_words(bool spared) {
	return spared ? "@L That's enough! I'm stopping it!|@M Ngh... Sorry,Lan. We're out."
		: "@L OK,we're out,MegaMan.|@M Next time,Lan...";
}
