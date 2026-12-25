/* Lan's mother at home, and his father the night he is there: when they
 * speak, and of what (docs/world/home/mom.md). Where she is and what she
 * is at is mom.c's, her words mom_words.c's. Nobody has to talk to her,
 * and she gives nothing for it. */
#include "director_home.h"

#include <stdio.h>
#include <string.h>

#include "bn6_fields.h"
#include "director_hold.h"
#include "director_state.h"
#include "flags.h"
#include "guardians.h"
#include "home_places.h"
#include "house_tape.h"
#include "keynote_mail.h"
#include "lan_house.h"
#include "lanhp.h"
#include "mom.h"
#include "mom_words.h"
#include "npc.h"
#include "save.h"
#include "script_kit.h"
#include "talk.h"
#include "town.h"
#include "town_words.h"

enum { CALLS = 70, SPEAKS = 64 };               /* frames he is free upstairs till she calls, downstairs till she speaks; */
enum { CLOSE = 72, FACE_TO_FACE = 26 };         /* ... from how near, and on her way to him */
enum { RUNNING = 8, RUNS = 360 };               /* BN6_PLAYER_STATE as he runs; frames of it she puts up with */
enum { EARSHOT = 48 };                          /* from further off than this she hears the fridge rather than sees him at it */

typedef enum { NOTHING, FRIDGE, PAN } Hers;

/* An act's visit home, which Lan back from an older area goes on with */
static struct {
	uint32_t seed;
	int depth;
	int asked, mind;                              /* how often she was asked, and how much of what was on her mind is said */
	uint8_t chore[MOM_CHORES], walking, late, husband;
	bool called, dinner, fridge, pan;             /* said already: up the stairs, at the table, at her things */
	bool recorded;                                /* the TV goes on playing the keynote */
} V;
static int upstairs, downstairs, ran;             /* frames he is free there; and has run about */
static Hers reads;                                /* what BN6 has him look at */
static bool read_out, told_off;                   /* its words are up; she has told him not to run, once a session */

static bool dreamt;                               /* the house is that morning's once more, for as long as Lan dreams of it */

/* The hour in the house: the run's, but for the morning he has made breakfast */
static int hour(void) { return dreamt || town_call == TOWN_CALL_FED ? MOM_BREAKFAST : home_hour(); }
/* ... and whether they are all at the table tonight */
static bool dinner(void) { return mom_husband_home() && hour() == MOM_NIGHT; }

/* Her husband's keynote watched and not yet talked over */
static bool news(void) { return keynote_seen() && !(profile.mom & MOM_TOLD); }

/* It is on till Lan has heard of it and leaves; and in the evenings from then on, while she waits for him */
bool home_mom_records(void) {
	return keynote_seen() && house_tape_kept() && (V.recorded || !(profile.mom & MOM_TOLD) || hour() == MOM_EVENING);
}

void home_mom_visit(void) {
	if (V.seed != run.seed || V.depth != run.depth) {
		memset(&V, 0, sizeof V);
		V.seed = run.seed;
		V.depth = run.depth;
	}
	upstairs = downstairs = ran = 0;
	reads = NOTHING;
	dreamt = false;
	mom_day(hour(), news());
}

void home_mom_dreamt(bool on) {
	int x, y;
	dreamt = on;
	mom_day(hour(), news());
	lanhp_arrival(&x, &y);
	lan_house_install(LANHP_GROUP, LANHP_NUMBER, x, y);
}

static MomKnows knows(void) {
	int biome, navi = town_news_guardian(&biome);
	return (MomKnows){ .hour = hour(), .runs = (int)profile.runs, .won = profile.last_won != 0, .december = run_season() == SEASON_DECEMBER,
		.guardian = navi ? guardian(navi)->name : NULL, .beaten = run.bosses_beaten,
		.seen = keynote_seen(), .mailed = keynote_offered() > 0, .recorded = V.recorded, .call = town_call,
		.five = other_home() && !(profile.mom & MOM_FIVE), .copies = story_told(CAMP_ALBUM) && !(profile.mom & MOM_COPIES),
		.rang = story_told(CAMP_RISES) && !(profile.mom & MOM_RANG), .letter = story_told(CAMP_DREW) && !(profile.mom & MOM_LETTER), .moved = story_told(CAMP_DREW),
		.six = story_told(CAMP_BREAKFAST) && !(profile.mom & MOM_SIX),
		.nap = camp_story_dreams() && hour() != MOM_BREAKFAST && !camp_morning() && !(profile.mom & MOM_NAP) };
}

static bool say(const char *words) { return talk_start(words, FACE_MOM); }

bool home_speak_up(const char *words, int face, int way) {
	static TextArchive t;
	const uint8_t turns[] = { BN6_TEXT_PLAYER, 1, (uint8_t)way };
	bool first = true;
	ta_begin(&t);
	ta_script(&t);
	ta_bytes(&t, turns, sizeof turns);
	ta_pages(&t, words, face, &first);
	ta_end(&t);
	if (!talk_archive(&t, 0)) return false;
	emu_write8(BN6_PLAYER_FACING, (uint8_t)way);
	return true;
}

/* Unasked, in the house: he turns to her */
static bool speak_up(const char *words) { return home_speak_up(words, FACE_MOM, mom_towards(bn6_player_x(), bn6_player_y())); }

static void once(int bit) {
	if ((profile.mom & bit) == bit) return;
	profile.mom |= (uint8_t)bit;
	profile_save();
}

static bool tell(void) {
	if (!speak_up(mom_keynote)) return false;
	V.recorded = house_tape_kept();
	once(MOM_TOLD);
	mom_day(hour(), false);
	return true;
}

/* Asked: her news first, or the table's; else what is on her mind and what she is at, by turns */
static void answer(bool husband) {
	MomKnows m = knows();
	if (!husband && news()) { tell(); return; }
	if (husband && !dinner()) { say(mom_breakfast_words(V.husband++)); return; }
	if (dinner()) {
		if (!V.dinner) {
			V.dinner = say(mom_dinner_words(&m, !(profile.mom & MOM_DINED)));
			if (V.dinner) once(m.five ? MOM_DINED | MOM_FIVE : m.six ? MOM_DINED | MOM_SIX : MOM_DINED);
		} else if (husband) say(mom_husband_words(V.husband++));
		else say(mom_late_words(V.late++));
		return;
	}
	bool walks;
	MomChore at = mom_chore(&walks);
	/* (on her way to the front door, where she may meet him, it is that first and foremost) */
	bool door = walks && (at == MOM_DOOR || at == MOM_SHOES);
	const char *mind = V.asked++ % 2 || door ? NULL : mom_mind(&m, V.mind);
	if (mind && say(mind)) {
		static const struct { const char *said; int bit; } marks[] = { { mom_copies, MOM_COPIES }, { mom_rang, MOM_RANG }, { mom_letter, MOM_LETTER }, { mom_nap, MOM_NAP } };
		for (size_t i = 0; i < sizeof marks / sizeof *marks; ++i) if (mind == marks[i].said) once(marks[i].bit);
		++V.mind;
	} else if (mind) return;
	else if (walks && !door) say(mom_walking_words(V.walking++));
	else say(mom_chore_words(&m, at, V.chore[at]++));
}

/* ---- unasked ---- */

static int far_off(void) {
	int x, y;
	mom_place(&x, &y);
	x -= bn6_player_x();
	y -= bn6_player_y();
	return x * x + y * y;
}

static int near_enough(void) {
	bool walks;
	mom_chore(&walks);
	return walks ? FACE_TO_FACE * FACE_TO_FACE : CLOSE * CLOSE;
}

/* Up the stairs, once a visit */
static void call(void) {
	if (V.called || ++upstairs < CALLS || !(D.home || D.intro_said)) return;
	if (news()) V.called = say(mom_calls);
	else if (dinner() && !V.dinner) V.called = say(mom_dinner_calls);
}

/* What BN6 told him of her fridge or her pan is read: she has heard him at it */
static bool heard_him(void) {
	Hers at = read_out ? reads : NOTHING;
	if (!read_out) return false;
	reads = NOTHING;
	read_out = false;
	if (at == FRIDGE && !V.fridge && far_off() > EARSHOT * EARSHOT) return V.fridge = speak_up(mom_fridge);
	if (at == PAN && !V.pan) return V.pan = speak_up(mom_pan);
	return false;
}

static bool runs_about(void) {
	ran += emu_read8(BN6_PLAYER_STATE) == RUNNING;
	if (told_off || ran < RUNS) return false;
	return told_off = speak_up(mom_running);
}

const char *home_mom_reads(const char *says) {
	reads = NOTHING;
	read_out = false;
	if (home_places_at(emu_read8(BN6_MAP_GROUP), emu_read8(BN6_MAP_NUMBER)) != HOME_PLACE_HOUSE) return says;
	/* (the one thing in the house that answers itself: its TV, place_lines.h) */
	if (says) return home_mom_records() ? mom_recording : says;
	int x, y;
	npc_probe(emu_read8(BN6_PLAYER_FACING) & 7, &x, &y);
	x += bn6_player_x();
	y += bn6_player_y();
	/* (the cells of BN6's own checks, docs/rom/world.md) */
	if (x >= 80 && x < 104 && y >= -80 && y < -48) reads = FRIDGE;
	else if (x >= 80 && x < 88 && y >= -104 && y < -80) reads = PAN;
	return NULL;
}

/* ---- each frame ---- */

static bool free_field(void) {
	return on_map() && !talk_busy() && !emu_read8(BN6_CHATBOX) && !emu_read8(BN6_WARP_PENDING) && !bn6_held() && !talk_refused();
}

static void in_the_house(bool may_speak) {
	if (reads && emu_read8(BN6_CHATBOX)) read_out = true;
	if (!free_field()) return;
	++downstairs;
	bool him = flag_get(DAD_FLAG);
	if (him || flag_get(MOM_FLAG)) {
		flag_clear(MOM_FLAG);
		flag_clear(DAD_FLAG);
		reads = NOTHING;
		answer(him);
	} else if (!may_speak || heard_him() || runs_about()) return;
	else if (news() && downstairs > SPEAKS && far_off() < near_enough()) tell();
}

void home_mom_frame(void) {
	int at = home_places_at(emu_read8(BN6_MAP_GROUP), emu_read8(BN6_MAP_NUMBER));
	/* (nobody speaks up in the week's dive, which runs against the others' clocks) */
	bool may_speak = !save_slot_weekly();
	if (at != HOME_PLACE_HOUSE) {
		mom_away();
		mom_day(hour(), news());
		downstairs = ran = 0;
		if (at != HOME_PLACE_ROOM) upstairs = 0;
		else if (may_speak && free_field()) call();
		return;
	}
	upstairs = 0;
	if (!on_map()) return;
	in_the_house(may_speak);
	mom_frame(talk_busy());
}

void home_mom_describe(FILE *f) {
	static const char *const names[MOM_CHORES] = { "sink", "window", "plant", "tv", "fridge", "shoes", "picture", "stove", "counter", "door", "dinner", "watching" };
	if (home_places_at(emu_read8(BN6_MAP_GROUP), emu_read8(BN6_MAP_NUMBER)) != HOME_PLACE_HOUSE) return;
	int x, y;
	bool walks;
	MomChore at = mom_chore(&walks);
	mom_place(&x, &y);
	fprintf(f, "mom %s %s at %d %d\nmomasked %d told %d dined %d\n", names[at], walks ? "walks" : "busy", x, y, V.asked,
		(profile.mom & MOM_TOLD) != 0, (profile.mom & MOM_DINED) != 0);
	fprintf(f, "momfive %d\nmomheard %d\ndad %s\ntv %s\n", (profile.mom & MOM_FIVE) != 0, profile.mom & (MOM_COPIES | MOM_RANG | MOM_LETTER | MOM_SIX | MOM_NAP), mom_husband_home() ? "home" : "out", home_mom_records() ? "keynote" : "opening");
}
