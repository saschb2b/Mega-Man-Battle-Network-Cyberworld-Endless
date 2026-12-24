/* SciLab's keynote told of (docs/game/keynote.md, Its mail): once a first
 * run is over, MegaMan is out on the Net after the title and nothing else
 * goes on there, the PET rings, he says whose mail it is, and the Data
 * Capsule offers it. A player who has not seen the show then hears of it
 * from the capsule alone at the next starts, OFFERS times in all. */
#include <stdlib.h>
#include <string.h>

#include "boss.h"
#include "camp.h"
#include "cinema.h"
#include "director.h"
#include "director_echo.h"
#include "director_gate.h"
#include "director_hold.h"
#include "director_home.h"
#include "director_state.h"
#include "encounter.h"
#include "game.h"
#include "keynote_mail.h"
#include "keynote_show.h"
#include "keynote_words.h"
#include "liberation.h"
#include "pet_text.h"
#include "save.h"
#include "talk.h"

#define OFFERS 3
#define CALM 40   /* frames nothing goes on for before it is told */

static struct {
	bool due, said;   /* to be told since the title; MegaMan has said it */
	int calm;
} N;

/* BN6's own box as a mail comes: the PET rings (ts_call_p_e_t_effect), no key heard until it is done */
static bool say(void) {
	static const uint8_t rings[] = { 0xF5, 0x01, 0xE8, 0x00, 0xFD, 0x03, 0xF3, 0x00, 0xFC, 0x03, 0x00, 0x02 },
		rung[] = { 0xEE, 0x00, 0x3E, 0x00, 0xFC, 0x03, 0x00, 0x01, 0xFD, 0x02, 0xF3, 0x01 };
	static TextArchive a;
	bool first = false;
	ta_begin(&a);
	ta_script(&a);
	ta_bytes(&a, rings, sizeof rings);
	ta_text(&a, keynote_rings);
	ta_bytes(&a, rung, sizeof rung);
	ta_pages(&a, keynote_mailed, FACE_MEGAMAN, &first);
	ta_end(&a);
	return talk_archive(&a, 0);
}

/* MegaMan out on the Net, what he says there said and nothing else of the run's waiting for its turn */
static bool his_turn(void) {
	if (D.town) return home_in_hp() && (D.home ? D.intro_said : D.hp_said);
	return !lib_on() && !D.beat[0] && !D.mail_due && !D.reward_due && !D.copy_due && !D.fragment_due && !D.duel_call_due &&
		!boss_cinematic() && !boss_fighting() && !echo_pending() && !emu_battle_forcing();
}

/* (another scenario's game: the keys it presses are no answer to MegaMan, tools/scenarios.py) */
static bool hushed(void) {
	const char *how = getenv("CYBERWORLD_KEYNOTE");
	return how && !strcmp(how, "off");
}

/* The mail comes from here on, to whom it is for */
static void mail_comes(void) {
	N.due = !save_slot_weekly() && !keynote_seen() && keynote_offered() < OFFERS && !hushed();
	N.said = false;
	N.calm = 0;
}

/* Dad on a stage in good spirits: not in a profile's first run, which the
 * night of the blackout begins, nor on any start that tells a scene (the
 * owner's call, docs/game/base-camp.md) */
static bool its_time(void) { return profile.runs > 0 && !camp_story_opened(); }

void director_keynote_news(bool field) {
	bool seen = keynote_seen(), mine = !save_slot_weekly();
	if (emu_from_title) {
		emu_from_title = N.due = false;
		if (its_time()) mail_comes();
	}
	if (mine && on_map() && (seen || N.said || keynote_offered())) pet_mail_film(seen);
	if (!N.due || seen) { N.due = false; return; }
	bool calm = field && his_turn() && hold_save_ok() && cinema_input_mode() == CINEMA_FREE && !home_gate_visiting();
	N.calm = calm ? N.calm + 1 : 0;
	if (N.calm < CALM) return;
	N.calm = 0;
	if (!N.said && !keynote_offered()) { N.said = say(); return; }
	N.due = false;
	keynote_offer(!N.said);
}

void director_keynote_describe(FILE *f) {
	fprintf(f, "keynotemail told %d seen %d %s\n", keynote_offered(), keynote_seen(), N.due ? "due" : keynote_offers() ? "offered" : "quiet");
	keynote_show_describe(f);
}

void director_dev_keynote(const char *at) {
	/* (its mail, as after the title of a later run) */
	if (!strcmp(at, "mail")) mail_comes();
	else keynote_open_at(at);
}
