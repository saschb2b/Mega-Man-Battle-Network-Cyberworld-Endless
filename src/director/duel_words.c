/* Chaud's calls (docs/game/rival.md). What stuck with him about
 * the last duel? */
#include "duel_words.h"

#include <stdio.h>

#include "camp.h"
#include "director_duel.h"
#include "director_state.h"
#include "pacing.h"
#include "save.h"

static const char *challenge(void) {
	switch (profile.duel_last.result) {
	case DUEL_FASTER: return "You had the speed,Lan.";
	case DUEL_CLEAN: return "You met my terms,Lan.";
	case DUEL_HIT: return "That hit cost you the race,Lan.";
	case DUEL_TIED: return "Same time down to the last digit...|@C Let's settle it,Lan.";
	case DUEL_SLOW: return "Still chasing us,Lan?";
	case DUEL_RAN: return "Planning to stick around this time,Lan?";
	case DUEL_DELETED: return "MegaMan's all right,Lan?|@L You bet! We're back for a rematch!";
	case DUEL_VICTORY: return "ProtoMan's been training since you beat him.|@C How about you,Lan?";
	case DUEL_STOPPED: return "That was close,Lan.|@C Still want that rematch?";
	case DUEL_WITHDREW: return "You pulled out last time,Lan.|@C ProtoMan's still waiting.";
	default: return "Lan,it's Chaud.";
	}
}

/* Somebody's father was home for breakfast (docs/game/unknown-caller.md),
 * and Chaud has heard of it: once, at the end of what he rings about */
static bool heard_of_breakfast(void) { return story_told(CAMP_BREAKFAST) && !story_noted(NOTE_LUCKY); }
void duel_called(void) { if (heard_of_breakfast()) camp_story_note(NOTE_LUCKY); }

static const char *call_words(void) {
	static char call[400];
	if (layer_objs_duel_later)
		return pacing_act(run.depth) == 0
			? "@C Lan,it's Chaud.|@C Get past the next two guardians.|@C ProtoMan will be waiting.|@L We'll be there!"
			: "@C One more guardian,Lan.|@C Then it's our NetBattle.|@L Just you wait,Chaud!";
	const char *opening = !duel_called_before()
		? "Lan. It's Chaud.|@L Huh!? Chaud!?|@C I hear you're diving the Endless Net.|@C The Nest makes copies.|@C This is the real ProtoMan."
		: !profile.duel_won && !profile.duel_lost ? "Lan,it's Chaud again." : challenge();
	char test[128];
	if (layer_objs_duel_rung == 2) snprintf(test, sizeof test, "Face ProtoMan in a NetBattle.");
	else {
		char time[16];
		duel_clock(time, (uint32_t)layer_objs_duel_frames);
		snprintf(test, sizeof test, "ProtoMan cleared a squad here in %s.|@C %s", time,
			layer_objs_duel_rung ? "Beat that without taking a hit." : "Think MegaMan's faster?");
	}
	const char *stake = !rival_clearance() ? "|@C Win and I'll clear you for Chip Orders."
		: layer_objs_duel_rung == 2 && rival_clearance() == 1 ? "|@C Win and I'll clear you for the vaults."
		: layer_objs_official_level > rival_clearance() ? "|@C The vault waits till you beat ProtoMan himself." : "";
	snprintf(call, sizeof call, "@C %s|@C %s%s|@L %s", opening, test, stake,
		layer_objs_duel_rung == 2 ? "Finally!" : "Hey,MegaMan! Hear that!?");
	return call;
}

const char *duel_call_words(void) {
	static char both[520];
	snprintf(both, sizeof both, "%s%s", call_words(), heard_of_breakfast() ? "|@C ...He came home for breakfast?|@L Yeah! He burned the eggs!|@C ...Lucky you." : "");
	return both;
}

/* A rematch can answer the particular loss. A tied clock still belongs
 * to the defender. Only a race won on time can be lost to a hit. */
static const char *reaction(int previous) {
	switch (profile.duel_last.result) {
	case DUEL_STOPPED: return "@C You stopped it just in time.|@L MegaMan! You OK!?|@M ...Yeah. Thanks,Lan.";
	case DUEL_WITHDREW: return "@C You ran,Lan?|@L We're not through yet,Chaud!";
	case DUEL_RAN: return "@C Running away,Lan?|@L Grr... Next time,Chaud!";
	case DUEL_TIED: return "@L A tie!?|@C You had to beat it,Lan.";
	case DUEL_HIT: return "@C Fast enough. But you took a hit.|@L Aw,man! We were so close!";
	case DUEL_SLOW: return "@C Too slow,Lan.|@L Next time,Chaud!";
	case DUEL_VICTORY:
		if (previous == DUEL_STOPPED) return "@L Didn't have to stop it this time!|@C ...No. You beat us fair and square.";
		return profile.duel_won == 3 ? "@C ...Jack out,ProtoMan.|@C You beat him,Lan."
			: "@C Hmph. We trained for that,too...|@L Good battle,ProtoMan!";
	case DUEL_CLEAN: return previous == DUEL_HIT ? "@C You made it look easy this time.|@L How's THAT,Chaud!?"
		: "@C Fast and clean,Lan.|@L We did it,MegaMan!";
	default:
		if (previous == DUEL_TIED) return "@C ...That settles it.|@L We got him,MegaMan!";
		if (profile.duel_won == 1 && profile.duel_lost) return "@L We finally beat his time!!|@C ...Not bad,Lan.";
		if (profile.duel_won == profile.duel_lost) return "@L We're even,Chaud!|@C Hmph. For now.";
		return "@C ...Not bad,Lan.|@L Yes!!";
	}
}

void verdict_words(char *out, size_t size, int previous, bool promoted) {
	const char *next = "";
	switch (profile.duel_last.result) {
	case DUEL_FASTER:
		next = promoted ? "|@C You've earned my first clearance.|@C And the TagChip system,Lan.|@C Next time,don't take a hit."
			: "|@C Next time,without a scratch.";
		break;
	case DUEL_CLEAN:
		next = rival_clearance() < 2 ? "|@C Enough races. Face ProtoMan for my full clearance."
			: "|@C ProtoMan wants another NetBattle.";
		break;
	case DUEL_VICTORY:
		next = promoted ? "|@C My full clearance,Lan. The vaults are yours.|@L Alright!!"
			: "|@C We'll race again,Lan.";
		break;
	}
	snprintf(out, size, "%s%s", reaction(previous), next);
}
