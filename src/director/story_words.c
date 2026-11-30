/* The run's story beats (docs/voice/rules.md): what MegaMan, Lan and Dad say on
 * arriving somewhere new, and the cards an act begins and ends with. */
#include "story_words.h"

#include <stdio.h>
#include <string.h>

#include "boss.h"
#include "bracket.h"
#include "cinema.h"
#include "data.h"
#include "director_layer.h"
#include "director_state.h"
#include "fork_panel_text.h"
#include "gfx.h"
#include "guardians.h"
#include "liberation.h"
#include "liberation_words.h"
#include "loot.h"
#include "meta.h"
#include "nets_words.h"
#include "powers.h"
#include "rivals.h"
#include "save.h"
#include "weekly.h"

/* The net's version: the Nest rebuilds it, one stronger, each time its
 * guardian falls (1 for the first cycle). */
static int net_version(void) { return (run.depth - 1) / CYCLE_LAYERS + 1; }

/* Whether the act MegaMan is in came by a special route's way (its fork's
 * third, or the Nest's second: docs/game/liberation/special-routes.md) */
static bool by_route(void) {
	return run.side_kind == LAYER_NORMAL && run.route_way && run.route_way == (run.depth - 1) % CYCLE_LAYERS / 3 + 1;
}

/* The arrival's words begun: the Nest shakes, and the older net's word is
 * said for the profile. */
void beat_said(void) {
	if (run.biome == BIOME_NEST) cinema_shake(30, 3);
	D.beat[0] = 0;
	if (D.beat_ours) { profile.navis_ours_told = profile.native_taught = 1; profile_save(); }
	if (D.beat_native) { profile.native_taught = 1; profile_save(); }
	if (D.beat_deep) { profile.deep_taught = 1; profile_save(); }
	if (D.beat_first) { profile.heard |= HEARD_FIRST_DIVE; profile_save(); }
}

/* Arriving where super boss `navi` waits (docs/game/bosses/super-bosses.md),
 * in his `version`: before a first battle MegaMan senses him, never names
 * him (docs/game/meta/what-megaman-knows.md); the Cybeast a growl the beast in
 * him answers, Bass a dark signal he has felt somewhere before */
static const char *super_arrival(int navi, int version, bool known) {
	if (navi == SUPER_CYBEAST)
		return known ? "@M The bottom again,Lan...|@B GRRRRR...|@M The Cybeast's back. I can feel it.|@L Then we beat it again!"
			: "@M Lan... This is the bottom of the Net.|@B Grrrr...|@M That growl... The beast in me is answering!|"
			  "@L Whatever's down here,we're ready!";
	if (!known)
		return "@M Whoa... So this is the Secret Area.|@M There's a signal in here... Pure darkness.|@M I've felt it before... But where?|"
			"@L *gulp* Stay sharp,MegaMan!";
	if (version == SUPER_BASS_BX) return "@M Bass is here,Lan...|@M But his signal... It's like the Cybeast's!|@L What!? How!?";
	return "@M He's here,Lan. Bass.|@M I can feel him waiting.|@L Then let's show him how strong we got!";
}

/* The super boss waiting on this layer where one does (docs/game/bosses/super-bosses.md,
 * Super bosses): the endless Nest's Cybeast, the Secret Area's Bass; 0 for
 * none */
static int super_here(void) {
	int navi = run.side_kind == LAYER_SECRET && layer.boss_layer ? run.boss_order[BIOME_SECRET]
		: run.side_kind == LAYER_NORMAL && run.biome == BIOME_NEST && !run_short_nest(run.depth) ? run_guardian(BIOME_NEST) : 0;
	return super_boss(navi) ? navi : 0;
}

/* Arriving in the Nest where no super boss waits: the short net's (on
 * threat 10 its first of two, said before it, and the second below it,
 * docs/game/meta/), the endless net's by a special route (its second
 * guardian, not the Cybeast), or the Nest's own words */
static const char *nest_arrival(void) {
	if (run_short_nest(run.depth) && !run_short_last(run.depth))
		return "@M Lan... This is it. The Nest.|@M Something down here is copying everything...|@B Grrrr...|"
			"@M And it's not alone. A second guardian waits below!|@L Then we beat them both,MegaMan!";
	if (run_short_nest(run.depth) && run.depth > SHORT_LAYERS)
		return "@M Below the Nest... The second guardian's here,Lan.|@B Grrrr...|@L The last one,MegaMan! Let's finish this!";
	if (by_route())
		return "@M Lan... Our route led all the way down.|@M The Nest. But that signal isn't the beast's...|"
			"@L Then whoever's down here,we take 'em on!";
	return "@M Lan... This is it. The Nest.|@M Something down here is copying everything...|@B Grrrr...|"
		"@L Hang on,MegaMan! Whatever it is,we'll find it!";
}

/* The first layer's words, `area` its area's name: the first dive's once a
 * profile, as they play (a run's end had counted them, and a profile's
 * second run, its first not yet counted, heard them again, session 77);
 * where an older net's copy is the profile's first, MegaMan does not know
 * the place before he finds it old ("It looks just like End Area!" came
 * before "This Net's a copy of an older one!", session 77) */
static void first_dive(const char *area) {
	bool news = nets_older_news();
	if ((profile.heard & HEARD_FIRST_DIVE) && news)
		snprintf(D.beat, sizeof D.beat, "@M Another dive,Lan!|@L Alright! Let's find the exit pad!");
	else if (profile.heard & HEARD_FIRST_DIVE)
		snprintf(D.beat, sizeof D.beat, "@M %s this time,Lan!|@L Alright! Let's find the exit pad!", area);
	else if (news)
		snprintf(D.beat, sizeof D.beat, "@M Whoa... So this is the Endless Net.|@M It's all copied data,Lan.|@L Dad was right... Let's find the exit pad!");
	else
		snprintf(D.beat, sizeof D.beat, "@M Whoa... It looks just like %s!|@M But it's all copied data,Lan.|@L Dad was right... Let's find the exit pad!", area);
	D.beat_first = !(profile.heard & HEARD_FIRST_DIVE);
}

/* What MegaMan and Lan (and Dad) say on arriving somewhere new: the first
 * layer, a new cycle, the Undernet, the Graveyard, the Nest, the side
 * layers; where a super boss waits, what MegaMan senses of him. Empty for
 * the rest. */
void arrival_words(void) {
	const char *area = guardian_area_in_text(run.biome, LAYER_NORMAL);
	/* (the week's dive's first layer once its words were said this week: none of them again, issue #779) */
	bool heard_this_week = run.depth == 1 && run.side_kind == LAYER_NORMAL && weekly_intro_shown();
	bool first_of_act = run.side_kind == LAYER_NORMAL && layer_in_act(run.depth) == 0;
	int super = super_here();
	D.beat[0] = 0;
	D.beat_first = false;
	if (super)
		snprintf(D.beat, sizeof D.beat, "%s", super_arrival(super, super_form(super, run.depth), guardian_known(super)));
	else if (run.side_kind == LAYER_UNDERNET)
		snprintf(D.beat, sizeof D.beat, "@M A copy of the Undernet...|@M The viruses in here are no joke,Lan.|@L Stay sharp! The exit pad leads back,right?|"
			"@M Right. Back to the main path!");
	/* (the run's Glitch layer: docs/game/glitch-layer.md) */
	else if (run.side_kind == LAYER_GLITCH)
		snprintf(D.beat, sizeof D.beat, "@M Lan... Everything here just flickered.|@L Huh? It looks normal to me...|@L Let's look around. Carefully.");
	else if (run.side_kind == LAYER_SECRET)
		snprintf(D.beat, sizeof D.beat, "@M Whoa... So this is the Secret Area.|@M Something strong is in here. I can feel it...|@L *gulp* Let's go,MegaMan!");
	/* (a trip back from home, docs/world/home/: an area already won) */
	else if (run.side_kind == LAYER_BACK)
		snprintf(D.beat, sizeof D.beat, "@M We're back in %s,Lan!|@M It feels easier now...|@L 'Cause we got stronger! Let's stock up!", area);
	else if (run.depth == 1) {
		/* (the week's dive: its first layer's words and the act's card once a week, not every dive; issue #779) */
		if (heard_this_week) D.area_card = false;
		else first_dive(area);
		weekly_intro_mark();
	}
	else if (first_of_act && (run.depth - 1) % CYCLE_LAYERS == 0)
		snprintf(D.beat, sizeof D.beat, "@D Lan,it's Dad! The Endless Net just rebuilt itself!|@D Same areas,but stronger data. It's Net V%d now.|"
			"@L Stronger,huh? Bring it on!", net_version());
	else if (run.biome == BIOME_NEST)
		snprintf(D.beat, sizeof D.beat, "%s", nest_arrival());
	else if (first_of_act && run.biome == BIOME_UNDERNET)
		snprintf(D.beat, sizeof D.beat, "@M Even the Undernet got copied...|@L Then stay sharp,MegaMan!");
	else if (first_of_act && run.biome == BIOME_GRAVEYARD)
		snprintf(D.beat, sizeof D.beat, "@M So much deleted data...|@L Creepy... Is the bottom close?|@M I think so,Lan.");
	/* (a new act's other areas: none, where they are and whose copy waits
	 * at its end the act card's, just before; the main path's words cut,
	 * one channel a fact: docs/game/core-loop.md) */
	if (!heard_this_week) nets_arrival_words();
	/* (the area's battlefields, on its first layer: a playtester froze on
	 * the Aquarium's ice, 140 to 80 HP, and nothing had said so; a
	 * homepage's conveyor carried another off the row he stepped into,
	 * every time. Said on arriving, where L's first words carried it,
	 * among ten boxes, session 77) */
	bool icy = run.biome == BIOME_AQUARIUM_COMP, belts = run.biome == BIOME_HOMEPAGE;
	size_t k = strlen(D.beat);
	if (first_of_act && (icy || belts) && k < sizeof D.beat)
		snprintf(D.beat + k, sizeof D.beat - k, "%s%s", k ? "|" : "",
			icy ? "@M Brr... The battlefields here are icy,Lan." : "@M The battlefields here have conveyors and ice!");
}

/* What the act's card says beside its number: the act's signature family
 * (docs/game/progression/encounter-groups.md, the design's sixth point: the
 * one line the card gives it, where "Nets meet" stood); where the act has
 * no arc, an older net's area named as one (docs/multirom/one-net.md, the
 * telegraph) */
static const char *nets_card(int biome) {
	int signature = loot_arc_signature(run.depth, biome);
	if (signature >= 0) {
		static char line[40];
		char name[24];
		enemy_name(signature, name, sizeof name);
		snprintf(line, sizeof line, " - %s signal", name);
		return line;
	}
	return D.territory_native ? " - Older Net" : "";
}

/* The act card's line under the area's name, its motto, and its colour;
 * an act whose way holds a dark layer says so in the motto's place, in
 * Nebula's purple (docs/game/liberation/), and an act a special route led to
 * says that, in a liberated panel's green */
static const char *card_motto(int biome, SDL_Color *accent) {
	/* (a risked layer taken at the act's fork: the card answers its row on
	 * the ROUTE screen, the same words in a list's light green, so what
	 * the row promised is the first thing the layer says:
	 * docs/game/ways-on.md, The way taken) */
	if (run.side_kind == LAYER_UNDERNET || run.side_kind == LAYER_GLITCH) {
		*accent = rgba(173, 255, 189, 255);
		return run.side_kind == LAYER_GLITCH ? fork_text_glitch() : fork_text_undernet();
	}
	if (by_route()) {
		*accent = rgba(136, 224, 152, 255);
		return "By the route found in the dark";
	}
	/* (the dark layer is the act's second: past it the card says the
	 * area's motto, a playtester's drop-in on an act's last layer read of
	 * a dark layer it never saw, session 77) */
	bool dark = lib_layer_dark_at(run.depth, run.side_kind);
	*accent = dark ? rgba(184, 120, 248, 255) : rgba(120, 200, 248, 255);
	return dark ? lib_card_line : guardian_area_motto(biome);
}

/* A Navi as the act's card names him: by name where MegaMan has met him in
 * any run, with his version's mark where they have battled, "???" where
 * he has not, and where only a Navi on the net named the final, his name
 * and a "?" */
static void card_navi(char *out, size_t n, int navi, int version, bool heard) {
	static const char *const marks[3] = { "", " EX", " SP" }, *const older[4] = { "", " V2", " V3", " SP" };
	const char *mark = guardian_moved(navi) ? older[version < 0 || version > 3 ? 0 : version] : marks[version < 0 || version > 2 ? 0 : version];
	bool known = guardian_known(navi), met = guardian_met(navi);
	if (!met && !heard) snprintf(out, n, "???");
	else snprintf(out, n, "%s%s%s", guardian(navi)->name, known ? mark : "", met ? "" : "?");
}

const char *bracket_round_label(int round) {
	static const char *const labels[3] = { "Round 1", "Round 2", "The final" };
	return labels[round < 0 ? 0 : round > 2 ? 2 : round];
}

/* MegaMan at an arena's door that offers the tournament: what it is in
 * kind, never who is in it (the act's card names them): three NetBattles
 * with no patch-up between, a Navi chip a win, the guardian its final, and
 * that he can be fought alone. Said by him as the layer's other risks are
 * (a race's, a dark warp's), the cursor on No. */
const char *bracket_ask_words(const char *final) {
	static char words[240];
	snprintf(words, sizeof words, "@M Lan! A tournament's on here!|@M Three NetBattles in a row. No patch-ups!|@M And a Navi chip for every win!|"
		"@M %s%s the final. Or we just fight him.", final ? final : "The guardian", "'s");
	return words;
}

const char *bracket_question(void) { return "Enter the\ntournament?\n"; }

/* The tournament on the act's card (docs/game/tournament.md, The card).
 * Offered and not yet answered: the guardian's line as in any act, and
 * under it the two Navis of its rounds. Entered at the arena's door (a
 * CONTINUE from it): the bracket in the guardian's place, its rounds in
 * order and the final last. Declined, or none offered: nothing. Whether
 * the card grows a line */
static bool bracket_card(int biome, char *ahead, size_t n, char *more, size_t m) {
	RunBracket b;
	more[0] = 0;
	/* (a CONTINUE by a final already deleted: the card says so, as a guardian's) */
	if (run.side_kind != LAYER_NORMAL || (D.objs.guardian.navi && boss_beaten()) || !bracket_of(run.depth, run_guardian(biome), &b)) return false;
	int answer = boss_bracket_answer();
	if (D.objs.guardian.navi && !answer) return false;
	char one[20], two[20], last[32];
	card_navi(one, sizeof one, b.navi[0], b.version[0], false);
	card_navi(two, sizeof two, b.navi[1], b.version[1], false);
	card_navi(last, sizeof last, b.navi[2], b.version[2], guardian_heard());
	if (answer > 0) {
		snprintf(ahead, n, "1: %s   2: %s", one, two);
		snprintf(more, m, "Final: %s", last);
		return true;
	}
	/* (by name alone, no version's mark: two long names with theirs ran past the card's width) */
	card_navi(one, sizeof one, b.navi[0], -1, false);
	card_navi(two, sizeof two, b.navi[1], -1, false);
	snprintf(more, m, "Tournament: %s, %s", one, two);
	return true;
}

void area_card(void) {
	char act[48];
	int biome = run.biome, act_no = ((run.depth - 1) % CYCLE_LAYERS) / 3 + 1;
	/* (the Undernet's layer and the Glitch layer stand in the act's second
	 * layer's place since issue #922, no warp of their own on a floor:
	 * their card is the act's, as "Through a dark warp" was no longer) */
	if (run.side_kind == LAYER_SECRET) snprintf(act, sizeof act, "Beyond the sealed gate");
	else if (run.side_kind == LAYER_BACK) snprintf(act, sizeof act, "A trip back");
	else if (biome == BIOME_NEST && run_short_nest(run.depth) && run.depth > SHORT_LAYERS) snprintf(act, sizeof act, "Below the Nest");
	else if (biome == BIOME_NEST && net_version() > 1) snprintf(act, sizeof act, "The bottom of Net V%d", net_version());
	else if (biome == BIOME_NEST) snprintf(act, sizeof act, "The bottom of the Net");
	else if (net_version() > 1) snprintf(act, sizeof act, "Net V%d - Act %d", net_version(), act_no);
	else snprintf(act, sizeof act, "Act %d", act_no);
	/* the guardian ahead, from the start, so the folder can be set for it
	 * (as Slay the Spire shows each act's boss), where MegaMan has met him
	 * (his title card at the arena the reveal: a CONTINUE from its door said
	 * "???" or "SlashMan?" after it, session 77), with a "?" where only a
	 * Navi on the net has named him (a playtester's card said "???" after a
	 * CONTINUE past the rumor, session 63): else "???", as nothing yet says
	 * who (docs/game/meta/what-megaman-knows.md, what MegaMan knows; his
	 * element alone gave SpoutMan away) */
	char ahead[48] = "";
	if (run.side_kind == LAYER_NORMAL || (run.side_kind == LAYER_SECRET && layer.boss_layer)) {
		int navi = run.side_kind == LAYER_NORMAL ? run_guardian(biome) : run.boss_order[biome];
		bool heard = run.side_kind == LAYER_NORMAL && guardian_heard(), met = guardian_met(navi);
		snprintf(ahead, sizeof ahead, "Guardian: %s%s", met || heard ? guardian(navi)->name : "???", !met && heard ? "?" : "");
	}
	/* (a CONTINUE by a guardian already deleted: it said he waited) */
	if (D.objs.guardian.navi && boss_beaten())
		snprintf(ahead, sizeof ahead, "%s deleted", guardian(D.objs.guardian.navi)->name);
	/* (a trip back: what it has cost, docs/world/home/) */
	if (run.side_kind == LAYER_BACK) snprintf(ahead, sizeof ahead, "The Net's clock: %d", run.clock);
	size_t k = strlen(act);
	snprintf(act + k, sizeof act - k, "%s", nets_card(biome));
	SDL_Color accent;
	const char *motto = card_motto(biome, &accent);
	/* (a tournament offered: its rounds' Navis under the guardian; entered: its bracket in his place) */
	char final[64];
	bool bracket = bracket_card(biome, ahead, sizeof ahead, final, sizeof final);
	cinema_card(act, guardian_area_name(biome), motto, ahead[0] ? ahead : NULL, accent, 200 + 40 * bracket);
	cinema_card_more(final);
}

/* Leaving an area past its beaten guardian. */
void clear_card(void) {
	char who[48], stats[48];
	int secs = D.act_frames / 60;
	snprintf(who, sizeof who, "%s deleted", D.act_guardian ? D.act_guardian : "Guardian");
	snprintf(stats, sizeof stats, "Viruses %d   Time %d:%02d", run.viruses_deleted - D.act_viruses, secs / 60, secs % 60);
	/* (an act continued from a checkpoint has no whole count) */
	cinema_card(guardian_area_name(run.biome), "AREA CLEAR", who, D.act_resumed ? NULL : stats, rgba(248, 208, 88, 255), 220);
}

/* The short net won and its exit open: its end said on the map, before
 * the pad (the win went from the pad straight to the title's summary),
 * the arrival's growl answered, Dad's voice, and the endless net's hook (a
 * playtester's first win ended on two lines). */
const char *final_words(void) {
	return "@M That was the Nest's last guardian,Lan...|@M The whole Net's gone quiet.|"
		"@B Grrrr......|"
		"@M ...Almost. Something deeper down is still awake.|@M The Nest was only its den...|"
		"@D Lan,MegaMan,it's Dad! I watched it all. You did it!|"
		"@D Whatever's growling down there,we'll be ready.|@D Now jack out and come home,you two.|"
		"@L We did it!! The exit's open. Let's jack out!";
}

/* Dad's mail with guardian `navi`'s battle data, said once the arrival's
 * card and words are done, or a guardian's data taken: one box, E-Mail
 * BN6's own */
const char *mail_words(int navi) {
	static char words[160];
	snprintf(words, sizeof words, "@M Lan,mail from Dad! Our battle data on %s!", guardian(navi)->name);
	return words;
}

/* Chaud's call once the Secret Area's guardian is done: after ProtoMan's
 * copy (and at its first clear, the signal that brings Bass there); after
 * Bass, who he is (docs/game/bosses/super-bosses.md) */
const char *secret_call_words(void) {
	if (run.boss_order[BIOME_SECRET] == SUPER_BASS)
		return rival(SUPER_BASS)->megaman_won == 1
			? "@C Lan,it's Chaud.|@C That was Bass. The real one.|@C Officials have chased him for years.|"
			  "@M He's hunting the Net's strongest copies...|@L Then we'll be the ones to stop him!"
			: "@C Bass again,Lan?|@C ...Hmph. Not bad.|@C Stay on your guard.";
	if (profile.marks & MARK_SECRET)
		return "@C Lan,it's Chaud.|@C That wasn't ProtoMan. He's been in my PET all day.|@C You beat a copy. Watch yourself.|"
			"@M The Nest can even copy ProtoMan...|@L Then we'd better stay on guard!";
	return "@C Lan,it's Chaud.|@C That wasn't ProtoMan. He's been in my PET all day.|@C You beat a copy. Watch yourself.|"
		"@C And Lan... Officials picked up another signal down there.|@C Not a copy's. Something real.|@M Something... real?";
}

/* Dad's call once the Cybeast's data is taken: it is deleted, and the Net
 * rebuilds itself (docs/game/bosses/super-bosses.md); where its fall gave the
 * run BeastOut, the CybeastButton unlocked (powers_den_text, issue #109) */
const char *den_call_words(void) {
	static char words[640];
	const char *call = rival(SUPER_CYBEAST)->megaman_won == 1
		? "@D Lan,MegaMan! You did it!|@D It's deleted... But the Net!|@D It's rebuilding itself!|@M It copied our battle too,Lan.|"
		  "@M Next time,it'll be stronger.|@L Then so will we!"
		: "@D Well done,you two!|@D The Net's rebuilding again...|@L We'll be ready for it!";
	const char *beast = powers_den_text(run.depth);
	snprintf(words, sizeof words, "%s%s%s", call, beast ? "|" : "", beast ? beast : "");
	return words;
}
