/* home_words.h. Coming home after an act: MegaMan's relief and Lan's
 * answer, one beat a box (docs/voice/rules.md), by how far the run has come;
 * Lan's HP's portals and what MegaMan says of them. */
#include "home_words.h"

#include <stdio.h>
#include <string.h>

#include "bracket.h"
#include "camp.h"
#include "fork_words.h"
#include "guardians.h"
#include "net.h"
#include "run.h"
#include "save.h"

const char home_rebuild_words[] = "@M Lan... The Net's rebuilding.|@L Then we dive again! Ready,MegaMan?";

const char *home_words(const char *beaten, int ways, bool sealed, bool route) {
	static char words[400];
	/* (whoever went ahead by the exit pad has passed here, and the lab is next) */
	if (camp_story_door()) return "@M ...It's not here,Lan.|@L Then where'd it go?";
	const char *who = beaten ? beaten : "The guardian";
	int act = (run.depth - 1) % CYCLE_LAYERS / 3;   /* (acts cleared in this cycle, the Nest's 0) */
	if (act == 0)
		snprintf(words, sizeof words, "%s", home_rebuild_words);
	else if (run_short_nest(run.depth))
		snprintf(words, sizeof words, "@M Phew... %s's deleted,Lan.|@M The Nest is next.|@L Then we get ready. Together!", who);
	else if (act == 1)
		/* (who fell unsaid: the act's card over the way home names him) */
		/* (on the week's dive, home is a stop on the way: the dive goes on) */
		snprintf(words, sizeof words, "@M Phew! We're home,Lan!|@L %s", save_slot_weekly() ?
			"Nice one! Quick break,then back to the Deep Net!" : "Nice one,MegaMan! Let's catch our breath.");
	else if (act == 2)
		snprintf(words, sizeof words, "@M Whew... %s was tough.|@L But we won! Home sweet home!", who);
	else
		snprintf(words, sizeof words, "@M Home again,Lan!|@L Alright! Let's get set for the next dive!");
	/* (how many ways lead on: the pink pad shows them, docs/game/ways-on.md;
	 * a special route's among them, docs/game/liberation/) */
	size_t k = strlen(words);
	if (route) snprintf(words + k, sizeof words - k, "|@M And Lan... The route we found in the dark!|@M It's open now. Way down,too!");
	else if (ways == 2) snprintf(words + k, sizeof words - k, "|@M Two ways open this time!");
	else if (ways == 3) snprintf(words + k, sizeof words - k, "|@M Three ways open this time!");
	k = strlen(words);
	if (sealed) snprintf(words + k, sizeof words - k, "|@M And something dark,sealed off...");
	k = strlen(words);
	/* (the other MegaMan, whom Lan has promised to bring home) */
	if (camp_story_asks()) snprintf(words + k, sizeof words - k, "|@M ...Where's he going to sleep?|@L Who?|@M ...Me.");
	return words;
}

void home_words_said(void) {
	if (camp_story_asks()) camp_story_asked();
}

const char *home_missed_words(void) { return "@M Lan,remember that barrier?|@M What was behind it...?"; }

/* Just what reaches him through the link. The PET has the area name. */
static const char *area_feel(int biome) {
	if (guardian_area_older(biome)) return "@M Wow... How old is this data!?";
	switch (biome) {
	case BIOME_CENTRAL: return "@M Lan,listen to all those Navis!";
	case BIOME_SEASIDE: return "@M Hear that,Lan? Like waves...";
	case BIOME_SKY: return "@M Whoa! I can feel the wind!";
	case BIOME_GREEN: return "@M Hear those leaves rustle?";
	case BIOME_GRAVEYARD: return "@M Brr... I just got the chills.";
	case BIOME_UNDERNET: return "@M I've got a bad feeling,Lan...";
	case BIOME_SECRET: return "@M Whoa! I can feel its power!";
	case BIOME_NEST: return "@M I can't see the bottom...";
	case BIOME_COMP: return "@M Huh? Was that a bark!?";
	case BIOME_HOMEPAGE: return "@M Lan,hear that? A splash!";
	case BIOME_COMP_B: return "@M What's that humming noise?";
	case BIOME_ROBOT_COMP: return "@M Clank,clank... A robot?";
	case BIOME_AQUARIUM_COMP: return "@M I hear bubbles,Lan!";
	case BIOME_JUDGE_COMP: return "@M Roots? They go so deep...";
	case BIOME_WEATHER_COMP: return "@M Brr! Is it snowing!?";
	case BIOME_COPYBOT_COMP: return "@M Huh? Two signals just alike!";
	case BIOME_ACDC_HP: return "@M Lan,doesn't it feel like home?";
	case BIOME_GREEN_HP: return "@M Mmm... Smells like grass!";
	case BIOME_SKY_HP: return "@M Is that wind whistling?";
	default: return "@M Hmm... I can barely hear it.";
	}
}

const char *home_port_words(int biome, int navi, bool dark, bool sealed, bool route, unsigned holds) {
	static char words[400];
	if (sealed) return "@M There's a barrier,Lan.|@M I can't get through!";
	/* He remembers finding the link. He hasn't seen the other end. */
	const char *feel = route ? "@M The link we found in the dark!" :
		dark ? "@M It's pitch black... Lan,stay close!" : area_feel(biome);
	bool known = navi && guardian_known(navi);
	char signal[64];
	if (navi == SUPER_CYBEAST)
		snprintf(signal, sizeof signal, "%s", known ? "That growl! It's the Cybeast!" : "That growl... Like the beast in me!");
	else if (known) snprintf(signal, sizeof signal, "I know that signal! %s!", guardian(navi)->name);
	else snprintf(signal, sizeof signal, "A Navi! What a strong signal!");
	const char *read = fork_words(holds, false, FORK_PORTAL);
	snprintf(words, sizeof words, "%s|@M %s%s%s", feel, signal, read ? "|" : "", read ? read : "");
	return words;
}

/* how far the Net's clock has run, in MegaMan's words */
static const char *clock_feel(int clock) {
	return clock >= 4 ? "|@M Lan... The Net's copying fast now." : clock >= 2 ? "|@M The Net's been copying a while..." :
		clock == 1 ? "|@M The Net's had a little time to copy." : "";
}

const char *home_hp_status(const char *way, int clock) {
	static char words[200];
	snprintf(words, sizeof words, "@M Lan,the link's %s!%s", way, clock_feel(clock));
	return words;
}

const char *home_back_portal_words(int biome, bool taught, int clock) {
	static char words[200];
	const char *area = guardian_area_in_text(biome, LAYER_NORMAL);
	const char *cost = !taught ? "@M But while we're gone...|@M The guardians get stronger!" :
		clock ? "@M That clock's still ticking..." : "@M That'll start the Net's clock.";
	snprintf(words, sizeof words, "@M Back to %s,Lan?|%s", area, cost);
	return words;
}

const char *home_back_words(int clock) {
	if (clock >= 4) return "@M Home again,Lan...|@M The Net's copying fast now.|@L Then no more stalling! Let's dive!";
	return "@M Home again,Lan!|@M The Net kept copying while we were away...|@L Then we'd better get moving!";
}

const char *home_errands_words(const char *words, bool requests, bool order, const char *aster) {
	static char buf[560];
	/* (a playtester heard only the way home in town, and found the
	 * request board by chance, session 69; then walked round AsterLand
	 * twice to its door, session 70) */
	/* (the three askers in one box: six boxes in all, session 73; their
	 * posts in one place, AsterLand's BBS, since the course check of 26
	 * October 2026) */
	int k = snprintf(buf, sizeof buf, "%s%s%s", words, requests ? "|@M Folks posted requests,Lan!|"
		"@M They're all up on AsterLand's BBS!" : "", order ? "|@M AsterLand can order us a chip,too!" : "");
	if ((requests || order) && aster && k > 0 && (size_t)k < sizeof buf) snprintf(buf + k, sizeof buf - (size_t)k, "|@M AsterLand's door is %s!", aster);
	return buf;
}

const char *home_aster_words(const char *words) {
	static char buf[320];
	/* (a playtester never found the Order Service's clerk on two visits,
	 * and L named only the way out, session 70) */
	snprintf(buf, sizeof buf, "@M Chips to order at the counter's right,Lan!|@M SubChips at its left!|%s", words);
	return buf;
}

const char *home_door_words(const char *words, const char *door) {
	static char buf[320];
	/* (seven calls looking for it, session 69) */
	snprintf(buf, sizeof buf, "%s|@M The front door's %s,if we head out!", words, door);
	return buf;
}

const char home_spot_keeper[] = "Lan,look! A new Mr.Prog!";
const char home_ready[] = "The Endless Net's up ahead! Ready,Lan?";

const char *home_keeper_words(bool manual) {
	return manual ? "I'M THE ARCHIVER!\nBRING ME SPARE CHIPS\nFOR DIVE GIFTS!" :
		"I'M THE ARCHIVER!\nI FILE SPARE CHIPS\nFOR DIVE GIFTS!";
}

/* (after Lan has thanked his dad for a gift: home_calls.c) */
const char home_filed_words[] = "I FILE CHIPS FOR DIVE GIFTS!|BUT NOBODY COMES FOR THEM!|@L Then where'd MINE come from?|NOT ONE'S MISSING!";
/* ... and once it has a name, and draws */
const char home_fetched_words[] = "SOMEBODY CAME FOR THEM!|MY LIST SAYS UNKNOWN!|HE SAID THANKS!";

const char *home_hp_words(bool taught) {
	if (taught) return "@M Let's see how far we get this time,Lan!";
	return "@M Our HP,Lan! Home sweet home!|@M The Endless Net's up ahead!|@M Ready,Lan?";
}

/* "A,B AND C" of `n` names into `w` from `k`; the new length */
static size_t name_list(char *w, size_t size, size_t k, const char *const *names, int n) {
	for (int i = 0; i < n && k < size; ++i)
		k += (size_t)snprintf(w + k, size - k, "%s%s", !i ? "" : i == n - 1 ? " AND " : ",", names[i]);
	return k < size ? k : size - 1;
}

const char *home_courier_words(int unlockers, bool rush_food, bool www_id) {
	static char w[160];
	const char *names[3];
	int n = 0;
	if (unlockers) names[n++] = unlockers > 1 ? "UNLOCKERS" : "AN UNLOCKER";
	if (rush_food) names[n++] = "RUSHFOOD";
	if (www_id) names[n++] = "A WWW-ID";
	if (!n) return "";
	size_t k = (size_t)snprintf(w, sizeof w, "ASTERLAND HAS ");
	k = name_list(w, sizeof w, k, names, n);
	snprintf(w + k, sizeof w - k, "!");
	return w;
}

const char *home_snow_words(void) {
	return "@L Brrr! Glad I wore my thermo shorts!|@M What about your knees,Lan?";
}
