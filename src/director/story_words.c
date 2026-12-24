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
#include "guardians.h"
#include "liberation.h"
#include "liberation_words.h"
#include "loot.h"
#include "meta.h"
#include "nets_words.h"
#include "pet_look.h"
#include "powers.h"
#include "rivals.h"
#include "save.h"
#include "super_lines.h"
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
	layer_story_said();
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
/* The stolen voice on the walk. The second call comes back at the stone. */
const char *bass_call_words(int call) { return call == 1 ? "Lan...? Can you hear me?" : "Answer me,Lan..."; }

static const char *super_arrival(int navi, int version, bool known) {
	const char *page = navi == SUPER_CYBEAST && known ? layer_story_bottom(true) : NULL;
	if (page) return page;
	if (navi == SUPER_CYBEAST)
		return known ? "@M The bottom again,Lan...|@B GRRRRR...|@M The Cybeast's back. I can feel it.|@L Then we beat it again!"
			: "@M Lan... This is the bottom of the Net.|@B Grrrr...|@M That growl... The beast in me is answering!|"
			  "@L Whatever's down here,we're ready!";
	if (!known)
		return "@M Whoa... So this is the Secret Area.|@M There's a signal in here... Pure darkness.|@M I've felt it before... But where?|"
			"@L *gulp* Stay sharp,MegaMan!";
	if (version == SUPER_BASS_SP && rival(SUPER_BASS)->megaman_won == 1)
		return "@L MegaMan... When they tried to delete Bass...|@M Yeah?|@L D'you think he called out to Dr.Cossak?|"
			"@M ...|@L ...Did anybody answer?";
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
		return "@M Lan... This is it. The Nest.|@M ...There's nobody here.|@B Grrrr...|"
			"@M And it's not alone. A second guardian waits below!|@L Then we beat them both,MegaMan!";
	if (run_short_nest(run.depth) && run.depth > SHORT_LAYERS)
		return "@M Below the Nest... The second guardian's here,Lan.|@B Grrrr...|@L The last one,MegaMan! Let's finish this!";
	if (by_route())
		return "@M Lan... Our route led all the way down.|@M The Nest. But that signal isn't the beast's...|"
			"@L Then whoever's down here,we take 'em on!";
	const char *page = layer_story_bottom(false);
	return page ? page : "@M Lan... This is it. The Nest.|@M ...There's nobody here.|@B Grrrr...|@L There's SOMEBODY here!!";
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

/* The first layer of the week's dive: whose net this is, before anything on
 * it. A player's first of all hears that their own waits; a later week's,
 * that this one is new (docs/online/weekly-net.md, Telling a dive from a
 * run). The words of a run's first dive stay unsaid for that run. */
static void week_dive(void) {
	snprintf(D.beat, sizeof D.beat, "%s", weekly_intro_first()
		? "@M Whoa... So this is the Deep Net!|@M It's new every week,Lan!|@L Then our own net can wait! Let's find the exit pad!"
		: "@M A whole new Deep Net,Lan!|@L Alright! Let's see how deep we get!");
	D.dive_card = true;
}

/* Arriving where a super boss waits, or on the first layer of the act whose
 * end the older Net's legend the run took waits at (docs/game/bosses/legends.md):
 * what MegaMan senses of him; NULL for neither */
static const char *grand_arrival(bool first_of_act) {
	int super = super_here();
	if (super) return super_arrival(super, super_form(super, run.depth), guardian_known(super));
	int legend = first_of_act ? run_legend_at((run.depth - 1) % CYCLE_LAYERS / 3) : 0;
	return legend ? legend_arrival(legend, guardian_known(legend)) : NULL;
}

static void battlefield_words(void) {
	/* (the area's battlefields, on its first layer: a playtester froze on
	 * the Aquarium's ice, 140 to 80 HP, and nothing had said so; a
	 * homepage's conveyor carried another off the row he stepped into,
	 * every time. Said on arriving, where L's first words carried it,
	 * among ten boxes, session 77) */
	bool icy = run.biome == BIOME_AQUARIUM_COMP, belts = run.biome == BIOME_HOMEPAGE;
	size_t k = strlen(D.beat);
	if ((icy || belts) && k < sizeof D.beat)
		snprintf(D.beat + k, sizeof D.beat - k, "%s%s", k ? "|" : "",
			icy ? "@M Brr... The battlefields here are icy,Lan." : "@M The battlefields here have conveyors and ice!");
}

/* Arriving in the Undernet, its act's first layer or its copy at a fork,
 * watched by its lookouts or not */
static const char *undernet_arrival(void) {
	bool act = run.side_kind == LAYER_NORMAL;
	const char *watched = area_game_arrival(act);
	return watched ? watched : act ? "@M Even the Undernet got copied...|@L Then stay sharp,MegaMan!"
		: "@M A copy of the Undernet...|@M The viruses in here are no joke,Lan.|@L Stay sharp! The exit pad leads back,right?|@M Right. Back to the main path!";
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
	const char *grand = grand_arrival(first_of_act);
	D.beat[0] = 0;
	D.beat_first = false;
	if (grand)
		snprintf(D.beat, sizeof D.beat, "%s", grand);
	else if (run.side_kind == LAYER_UNDERNET)
		snprintf(D.beat, sizeof D.beat, "%s", undernet_arrival());
	else if (run.side_kind == LAYER_CROSSTALK)
		snprintf(D.beat, sizeof D.beat, "@M Lan,I can hear you three times!|@L Three!? Hang on,I'll cut one of the lines!");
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
		else if (weekly_on()) week_dive();
		else first_dive(area);
		weekly_intro_mark();
	}
	else if (echo_signature() >= 0)
		echo_arrival_words();
	else if (first_of_act && (run.depth - 1) % CYCLE_LAYERS == 0)
		snprintf(D.beat, sizeof D.beat, "@D Lan,it's Dad! The Endless Net just rebuilt itself!|@D Same areas,but stronger data. It's Net V%d now.|"
			"@L Stronger,huh? Bring it on!", net_version());
	else if (run.biome == BIOME_NEST)
		snprintf(D.beat, sizeof D.beat, "%s", nest_arrival());
	else if (first_of_act && run.biome == BIOME_UNDERNET)
		snprintf(D.beat, sizeof D.beat, "%s", undernet_arrival());
	/* (Sky's Navis on their rounds, or an older net's place that plays them) */
	else if (first_of_act && area_game_arrival(true))
		snprintf(D.beat, sizeof D.beat, "%s", area_game_arrival(true));
	else if (first_of_act && run.biome == BIOME_GRAVEYARD)
		snprintf(D.beat, sizeof D.beat, "@M So much deleted data...|@L Creepy... Is the bottom close?|@M I think so,Lan.");
	/* (a new act's other areas: none, where they are and whose copy waits
	 * at its end the act card's, just before; the main path's words cut,
	 * one channel a fact: docs/game/core-loop.md) */
	if (!heard_this_week) nets_arrival_words();
	if (first_of_act) battlefield_words();
}

/* What the act's card says beside its number: the act's signature family
 * (docs/game/progression/encounter-groups.md, the design's sixth point: the
 * one line the card gives it, where "Nets meet" stood); where the act has
 * no arc, an older net's area named as one (docs/multirom/one-net.md, the
 * telegraph) */
static const char *nets_card(int biome) {
	int signature = echo_signature();
	if (signature < 0) signature = loot_arc_signature(run.depth, biome);
	if (signature >= 0) {
		static char line[ROM_NAME + 12];
		char name[ROM_NAME];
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
	if (run.side_kind == LAYER_CROSSTALK) {
		*accent = rgba(112, 248, 240, 255);
		return fork_text_air();
	}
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

const char *bracket_round_label(int round) {
	static const char *const labels[3] = { "Round 1", "Round 2", "The final" };
	return labels[round < 0 ? 0 : round > 2 ? 2 : round];
}

/* ... over the area's name: the act, or what the place is to the run */
static void card_top(char *act, size_t n, int biome) {
	int act_no = ((run.depth - 1) % CYCLE_LAYERS) / 3 + 1;
	/* (the Undernet's layer and the Glitch layer stand in the act's second
	 * layer's place since issue #922, no warp of their own on a floor:
	 * their card is the act's, as "Through a dark warp" was no longer) */
	if (run.side_kind == LAYER_SECRET) snprintf(act, n, "Beyond the sealed gate");
	else if (run.side_kind == LAYER_BACK) snprintf(act, n, "A trip back");
	else if (biome == BIOME_NEST && run_short_nest(run.depth) && run.depth > SHORT_LAYERS) snprintf(act, n, "Below the Nest");
	else if (biome == BIOME_NEST && net_version() > 1) snprintf(act, n, "The bottom of Net V%d", net_version());
	/* (as deep as Dad's lab sees from there: camp_words.c; the week's dive is another net) */
	else if (biome == BIOME_NEST) snprintf(act, n, "%s", weekly_on() ? "The bottom of the Deep Net" : run.mode == RUN_SHORT ? "As far as we can see" : "The bottom of the Net");
	else if (net_version() > 1) snprintf(act, n, "Net V%d - Act %d", net_version(), act_no);
	else snprintf(act, n, "Act %d", act_no);
}

/* Who fell to MegaMan on this layer, for the cards: `navi`, or nobody did (boss_caller.c) */
static const char *fallen(const char *navi) { return caller_ahead() ? "Nobody" : navi; }

/* The card's last line into `ahead`, empty for none; true where nothing yet
 * says who waits (the moving signal) */
static bool card_ahead(char *ahead, size_t n, int biome) {
	/* the guardian ahead, from the start, so the folder can be set for it
	 * (as Slay the Spire shows each act's boss), where MegaMan has met him
	 * (his title card at the arena the reveal: a CONTINUE from its door said
	 * "???" or "SlashMan?" after it, session 77), with a "?" where only a
	 * Navi on the net has named him (a playtester's card said "???" after a
	 * CONTINUE past the rumor, session 63): else "???", as nothing yet says
	 * who (docs/game/meta/what-megaman-knows.md, what MegaMan knows; his
	 * element alone gave SpoutMan away) */
	bool signal = false;
	ahead[0] = 0;
	if (run.side_kind == LAYER_NORMAL || (run.side_kind == LAYER_SECRET && layer.boss_layer)) {
		int navi = run.side_kind == LAYER_NORMAL ? run_guardian(biome) : run.boss_order[biome];
		bool heard = run.side_kind == LAYER_NORMAL && guardian_heard(), met = guardian_met(navi);
		signal = !met;
		snprintf(ahead, n, "Guardian: %s%s", met || heard ? guardian(navi)->name : "???", !met && heard ? "?" : "");
	}
	/* (a CONTINUE by a guardian already deleted: it said he waited) */
	if (D.objs.guardian.navi && boss_beaten()) {
		signal = false;
		snprintf(ahead, n, "%s deleted", fallen(guardian(D.objs.guardian.navi)->name));
	}
	/* (a trip back: what it has cost, docs/world/home/) */
	if (run.side_kind == LAYER_BACK) snprintf(ahead, n, "The Net's clock: %d", run.clock);
	return signal;
}

/* The week's dive's name where an act's card has its area, and under it what
 * becomes of what is found; the area and the act's signal over it, the
 * guardian ahead as on every card. A player took a dive for their run, and
 * the viruses on its BtlrCard for lost ones (23 December 2026): the act's
 * card was a run's to the letter. */
static const char dive_name[] = "Weekly Dive", dive_motto[] = "What you find here stays here";

void area_card(void) {
	char act[CINEMA_LINE], ahead[48];
	int biome = run.biome;
	SDL_Color accent;
	const char *motto = card_motto(biome, &accent);
	const char *area = run.side_kind == LAYER_CROSSTALK ? fork_text_radio() : guardian_area_name(biome);
	bool signal = card_ahead(ahead, sizeof ahead, biome);
	if (D.dive_card) {
		snprintf(act, sizeof act, "%s", area);
		area = dive_name;
		motto = dive_motto;
		accent = LOOK_WEEK;
	} else card_top(act, sizeof act, biome);
	size_t k = strlen(act);
	snprintf(act + k, sizeof act - k, "%s", nets_card(biome));
	cinema_card(act, area, motto, ahead[0] ? ahead : NULL, accent, 200, signal);
}

/* Leaving an area past its beaten guardian. */
void clear_card(void) {
	char who[48], stats[48];
	int secs = D.act_frames / 60;
	snprintf(who, sizeof who, "%s deleted", fallen(D.act_guardian ? D.act_guardian : "Guardian"));
	snprintf(stats, sizeof stats, "Viruses %d   Time %d:%02d", run.viruses_deleted - D.act_viruses, secs / 60, secs % 60);
	/* (an act continued from a checkpoint has no whole count) */
	cinema_card(guardian_area_name(run.biome), "AREA CLEAR", who, D.act_resumed ? NULL : stats, rgba(248, 208, 88, 255), 220, false);
}

/* The short net won and its exit open: its end said on the map, before
 * the pad (the win went from the pad straight to the title's summary),
 * the arrival's growl answered, Dad's voice, and the endless net's hook (a
 * playtester's first win ended on two lines). */
const char *final_words(bool ending) {
	/* (the ending has its own growl: here they have won) */
	if (ending) return "@M That was the Nest's last guardian,Lan!|@M The whole Net's gone quiet...|@L We did it!!|"
		"@D Lan,MegaMan! I watched it all!|@D Come home,you two. Dinner's on me.|@L You heard him! Let's jack out!";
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
	if (run.boss_order[BIOME_SECRET] == SUPER_BASS) {
		int wins = rival(SUPER_BASS)->megaman_won;
		if (wins == 1)
			return "@C That was Bass. The real one.|@C Dr.Cossak made him to act on his own.|"
				"@M Then the Elite Corps tried to delete him...|@L That scar...|"
				"@C His Get Ability Program kept him alive.|@C He took his enemies' powers.|"
				"@M But why take my voice...?|@C Ask him.|@C He's back at the golden gate.";
		if (wins == 2) {
			if (!xrom_loaded(XROM_BN5_DS_US))
				return "@C Lan,that file Bass left...|@C He took the lock off himself.|@M I'll hang on to it,Lan.";
			return "@C Lan,that file Bass left...|@C He took the lock off himself.|@M Lan! I can use his power!!|"
				"@N MegaMan got:\nBassCross Gold!!|@N MegaMan got:\nBassCross Silver!!|"
				"@N Choose either in Power at jack-in.|@M Ready,Lan?|@L You bet!!";
		}
		if (bass_promise())
			return "@C Lan,there's still a line open to your PET.|@C It's Bass. Want me to cut it?|"
				"@L ...|@L Leave it open,Chaud.";
		return "@C Bass again,Lan?|@C ...Hmph. Not bad.|@C Stay on your guard.";
	}
	if (profile.marks & MARK_SECRET)
		return "@C Lan,it's Chaud.|@C That wasn't ProtoMan. He's been in my PET all day.|@C You beat a copy. Watch yourself.|"
			"@M The Nest can even copy ProtoMan...|@L Then we'd better stay on guard!";
	return "@C Lan,it's Chaud.|@C ProtoMan's been in my PET all day.|@M Then we fought a copy!?|"
		"@C Wait... A Navi by the golden gate.|@M Another copy!?|@C No. He's on his own.|@C No PET. No operator.";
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
	if (echo_core()) call = echo_core_call();
	const char *beast = powers_den_text(run.depth);
	snprintf(words, sizeof words, "%s%s%s", call, beast ? "|" : "", beast ? beast : "");
	return words;
}
