/* A tournament on a layer (tourney.h; docs/game/tournament.md). */
#include "tourney.h"

#include "bn6_fields.h"
#include "bn6_sound.h"
#include "boss_rounds.h"
#include "bracket.h"
#include "cinema.h"
#include "debug.h"
#include "director_hold.h"
#include "director_state.h"
#include "emu.h"
#include "encounter.h"
#include "flags.h"
#include "gamecall.h"
#include "guardians.h"
#include "layer_objs.h"
#include "rivals.h"
#include "runlog.h"
#include "talk.h"
#include "tourney_round.h"
#include "tourney_words.h"

#define SONG_STOP   0x63    /* BN6's no song: its PlayMusic stops every song for it (guardian_objs.c) */
#define FREE_MOST   180     /* frames a save or a free MegaMan is waited for before the course goes on all the same */
#define CARD_AFTER  30      /* frames back on the map before a round's card */
#define SCREEN_AFTER 40     /* ... and after a round's battle before BN4's screen */

enum {
	T_NONE,     /* no tournament on this layer */
	T_WAIT,     /* its Mr.Prog stands, not entered */
	T_ASK,      /* his terms and the question */
	T_SAVE,     /* entered: the run saved first, its one save */
	T_SCREEN,   /* BN4's bracket, off the map */
	T_ROUND_IN, /* back on the map: the next round's card */
	T_TITLE,    /* ... showing */
	T_FIGHT,    /* a round's battle */
	T_AFTER,    /* back from it: a beat, then the bracket with the round settled */
	T_PRIZE,    /* its champion's prize */
	T_LOST,     /* Lan's and MegaMan's words, out */
	T_DONE,
};

static struct {
	int state, t;
	RunBracket b;        /* its bracket, drawn as his terms are asked for */
	int round;           /* the round under way (0, 1, 2 the final), 3 all won */
	bool out;            /* a round lost: MegaMan's plate dark on the bracket */
	bool spared;         /* ... to a blow taken short of his deletion (else he left the battle) */
	bool told;           /* his terms said on this layer: a later talk is a box and the question */
	bool counted;        /* ... and counted among the run's choices */
	bool ask_due;        /* his cue came while no talk could begin */
	bool won;            /* won on this layer, its prize given */
	int fought_hp;
} T;

static void to(int state) {
	if (emu_debug_on()) fprintf(stderr, "tournament: state %d -> %d (round %d) at frame %u\n", T.state, state, T.round + 1, (unsigned)D.frame);
	T.state = state;
	T.t = 0;
}

static bool on_layer(void) {
	for (int i = 0; i < layer.nobj; ++i)
		if (layer.obj[i].type == OBJ_TOURNEY) return true;
	return false;
}

static void draw(void) { bracket_draw(run.depth, bracket_rank(), bracket_rematch(), &T.b); }

void tourney_begin_layer(void) {
	bool here = run.side_kind == LAYER_NORMAL && on_layer();
	T.state = here ? T_WAIT : T_NONE;
	T.t = T.round = T.fought_hp = 0;
	T.out = T.spared = T.told = T.counted = T.ask_due = T.won = false;
	if (here) draw();
}

void tourney_resume(void) {
	if (T.state == T_NONE) return;
	draw();
	if (flag_get(LAYER_TOURNEY_WON_FLAG)) { T.won = true; T.round = 3; to(T_DONE); }
	else if (flag_get(LAYER_TOURNEY_LOST_FLAG)) { T.out = true; to(T_DONE); }
	else if (flag_get(LAYER_TOURNEY_IN_FLAG)) to(T_SAVE);
}

/* His terms and the question, the bracket drawn for them */
static bool ask(void) {
	draw();
	int rank = T.b.rank, back = bracket_rematch();
	const char *again = back > 0 && T.b.navi[1] == back ? guardian(back)->name : NULL;
	flag_clear(LAYER_TOURNEY_IN_FLAG);
	if (!talk_ask(tourney_terms(rank, tourney_prize_chips(rank), again, T.told), FACE_PROG, tourney_question(), LAYER_TOURNEY_IN_FLAG)) return false;
	if (!T.counted) runlog_choice(CHOICE_TOURNEY_ASKED);   /* (the run's choices: a tournament's terms heard) */
	T.told = T.counted = true;
	return true;
}

void tourney_asked(void) {
	if (T.state != T_WAIT) return;
	T.ask_due = true;
}

/* MegaMan free on the map, nothing over it */
static bool free_now(void) { return !talk_busy() && !emu_read8(BN6_CHATBOX) && !cinema_busy(); }

static bool music_on(void) { return !(emu_read32(BN6_MUSIC_STATUS) & BN6_MUSIC_STOPPED); }

/* Entered: the Yes counted, and the run saved before its bracket opens */
static void entered(void) {
	flag_set(LAYER_TOURNEY_IN_FLAG);
	runlog_choice(CHOICE_TOURNEY);
	D.checkpoint = true;
	to(T_SAVE);
}

/* BN4's bracket with `won` rounds settled, MegaMan out of it or not */
static void screen(void) {
	cinema_input(CINEMA_HOLD);
	boss_bracket_open(&T.b, T.round, T.out);
	to(T_SCREEN);
}

/* The round's battle (tourney_round.c), the player's again */
static void fight(void) {
	cinema_letterbox(false);
	cinema_input(CINEMA_FREE);
	T.fought_hp = tourney_round_fight(&T.b, T.round);
	to(T_FIGHT);
}

bool tourney_fighting(void) { return T.state == T_FIGHT; }

void tourney_battle_over(bool won, bool spared) {
	if (T.state != T_FIGHT) return;
	tourney_round_record(&T.b, T.round, won);
	if (won) ++T.round;
	else {
		/* (out: kept at once, nothing owed him; one try) */
		T.out = true;
		T.spared = spared;
		flag_set(LAYER_TOURNEY_LOST_FLAG);
		D.checkpoint = true;
	}
	to(T_AFTER);
}

void tourney_update(void) {
	if (T.state == T_NONE || T.state == T_DONE) return;
	++T.t;
	switch (T.state) {
	case T_WAIT:
		/* (dev: entered unasked, for a run the autopilot plays, whose A says No) */
		if (run_debug_bracket_yes && D.frame > 240 && free_now() && !bn6_held()) { draw(); T.counted = true; runlog_choice(CHOICE_TOURNEY_ASKED); entered(); break; }
		if (T.ask_due && ask()) { T.ask_due = false; to(T_ASK); }
		break;
	case T_ASK:
		if (talk_busy() || emu_read8(BN6_CHATBOX)) break;
		if (flag_get(LAYER_TOURNEY_IN_FLAG)) entered();
		else to(T_WAIT);
		break;
	case T_SAVE:
		/* (the run saved of a free MegaMan; a CONTINUE comes back here) */
		if ((D.checkpoint || !free_now() || bn6_held()) && T.t < FREE_MOST) break;
		T.round = 0;
		T.out = false;
		screen();
		break;
	case T_SCREEN:
		if (!boss_bracket_back(T.t)) break;
		if (T.out) to(T_LOST);
		else if (T.round > 2) to(T_PRIZE);
		else to(T_ROUND_IN);
		break;
	case T_ROUND_IN:
		if (T.t == 1) { cinema_letterbox(true); cinema_input(CINEMA_HOLD); }
		/* (the map's theme the map entered again started, hushed) */
		if (T.t < 10 && music_on()) game_call(BN6_PLAY_MUSIC, SONG_STOP, 0);
		if (T.t < CARD_AFTER) break;
		rival_met(T.b.navi[T.round]);
		boss_title(T.b.navi[T.round], T.b.version[T.round], T.round);
		to(T_TITLE);
		break;
	case T_TITLE:
		if (!cinema_busy()) fight();
		break;
	case T_FIGHT: break;
	case T_AFTER:
		if (T.t == 1) { cinema_letterbox(true); cinema_input(CINEMA_HOLD); }
		if (T.t < SCREEN_AFTER) break;
		cinema_letterbox(false);
		screen();
		break;
	case T_PRIZE:
		if (T.t == 1) cinema_input(CINEMA_TALK);
		if (T.t < 20) break;
		if (T.t == 20 && !tourney_prize_talk(&T.b)) { T.t = 19; break; }
		if (talk_busy() || emu_read8(BN6_CHATBOX)) break;
		/* (won: the run's record a rank up, the Navi its final ended on back next time) */
		bracket_record_won(T.b.navi[2]);
		runlog_choice(CHOICE_TOURNEY_WON);
		T.won = true;
		D.checkpoint = true;
		cinema_input(CINEMA_FREE);
		emu_encounters_hold(false);
		to(T_DONE);
		break;
	case T_LOST:
		if (T.t == 1) cinema_input(CINEMA_TALK);
		if (T.t < 20) break;
		if (T.t == 20 && !talk_start(tourney_lost_words(T.spared), FACE_LAN)) { T.t = 19; break; }
		if (talk_busy() || emu_read8(BN6_CHATBOX)) break;
		D.checkpoint = true;
		cinema_input(CINEMA_FREE);
		emu_encounters_hold(false);
		to(T_DONE);
		break;
	default: break;
	}
}

bool tourney_busy(void) { return T.state >= T_SAVE && T.state < T_DONE; }

bool tourney_won(void) { return T.won; }

int tourney_foe(void) { return T.state == T_NONE ? 0 : T.b.navi[T.round > 2 ? 2 : T.round]; }

void tourney_describe(FILE *f) {
	if (T.state == T_NONE) { fprintf(f, "bracket none\n"); return; }
	const char *at = T.state == T_WAIT ? "waiting" : T.state == T_ASK ? "asking" : T.state == T_SAVE ? "entered" : T.state == T_SCREEN ? "screen"
		: T.state == T_DONE || T.state == T_PRIZE || T.state == T_LOST ? (T.out ? "lost" : "won") : "round";
	fprintf(f, "bracket %s\nround %d\nroundfoe %s\nrank %d\ntourneyswon %d\n", at, T.round + 1, guardian(tourney_foe())->name, T.b.rank, bracket_rank());
	if (T.state == T_FIGHT) fprintf(f, "roundhp %d\n", T.fought_hp);
}
