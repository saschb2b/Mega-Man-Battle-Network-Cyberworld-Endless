/* A test battle inside a snapshot of the game (lab_battle.h;
 * docs/game/battle-lab.md, The battle). */
#include "lab_battle.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "bn6.h"
#include "bn6_forms.h"
#include "bn6_panels.h"
#include "btlr_card.h"
#include "debug.h"
#include "director_layer.h"
#include "director_state.h"
#include "emu.h"
#include "encounter.h"
#include "events.h"
#include "game.h"
#include "lab_folder.h"
#include "op_battle.h"
#include "run.h"

static struct {
	bool due;            /* asked for: begins with the next update */
	bool dive_folder;
	Encounter e;
	uint32_t record;     /* ... or BN6's own BattleSettings (a Virus Battler's round, lab_battle_record), 0 none */
	int ask_backdrop;
	bool show;           /* the builder's: begun to be held with its field up (lab_battle_show) */
	bool post;           /* begun between frames, the director's update of its first frame already run: none is owed as it ends */
	bool held;           /* ... and held there now: the scene runs no frame of it */
	bool bare;           /* ... a field with no foe on it: held before the one its record names comes in */
	int in_battle;       /* frames since BN6 left its map for it */
	bool fought;         /* BN6 has left its map for the battle */
	void *state;         /* the core's state as the battle began, its flash save in it */
	size_t size;
	DirectorState d;     /* ... the director's, */
	Run run;             /* ... the run's, */
	int backdrop;        /* ... and the layer's battle background */
	int hp;
	uint32_t rng;        /* ... and the engine's own dice, so that a set shown again rolls its background the same */
	bool painted;        /* its field is ours: BN6's last field's bytes in the core's copy, */
	bool ours;           /* ... written there now */
	uint8_t types[18];              /* ... its panels' types whole, row by row: one past a field's nibble (BN4's Hole, 16) is written
	                                      * into the battle's own panels once BN6 has made them */
	bool wide, wide_set; /* ... there is one, and it is written */
	uint8_t field[BN6_FIELD_SIZE], was[BN6_FIELD_SIZE];   /* ... ours and BN6's */
	LabResult result, last;   /* the battle under way's, and the last one fought to its end */
	int record_result;        /* the last record's BN6_BATTLE_RESULT as it ended (0 none yet) */
} L;

#define LAB_FIELD (BN6_FIELD_COUNT - 1)   /* the field of BN6's a painted one takes the place of while its battle is on */
#define LAB_FIELD_AT (BN6_FIELDS + LAB_FIELD * BN6_FIELD_SIZE)

/* the game's work RAM, hashed (FNV-1a): the proof that it came back */
static uint32_t ram_hash(void) {
	uint32_t h = 2166136261u;
	for (uint32_t at = BN6_EWRAM; at < BN6_EWRAM_END; at += 4) h = (h ^ emu_read32(at)) * 16777619u;
	return h;
}

void lab_battle_ask(const Encounter *e, int backdrop) {
	if (D.lab) return;
	L.e = *e;
	L.e.held = false;
	L.e.leave = true;
	L.ask_backdrop = backdrop;
	L.record = 0;
	L.show = L.post = false;
	L.due = true;
}

void lab_battle_dive(const Encounter *e) {
	if (lab_battle_on()) return;
	lab_battle_panels(NULL);
	lab_battle_ask(e, encounter_backdrop);
	L.last = (LabResult){ 0 };
	L.dive_folder = true;
}

void lab_battle_record(uint32_t record) {
	if (D.lab || !record) return;
	L.record = record;
	L.record_result = 0;
	L.painted = L.show = L.post = false;
	L.due = true;
}

int lab_battle_record_result(void) { return L.record_result; }

void lab_battle_panels(const uint8_t *panels) {
	L.painted = panels != NULL;
	L.wide = false;
	if (!panels) return;
	for (int i = 0; i < 18; ++i) {
		L.types[i] = panels[i];
		L.wide |= panels[i] > 15;
	}
	/* (a field's bytes: a u32 a row, a nibble a column from the left) */
	for (int row = 0; row < 3; ++row) {
		uint32_t w = 0;
		/* (a type past the nibble stands as plain until it is written, wide_write) */
		for (int col = 0; col < 6; ++col) w |= (uint32_t)(panels[row * 6 + col] > 15 ? BN6_PANEL_PLAIN : panels[row * 6 + col]) << (4 * col);
		for (int k = 0; k < 4; ++k) L.field[row * 4 + k] = (uint8_t)(w >> (8 * k));
	}
}

bool lab_battle_on(void) { return L.due || D.lab; }
bool lab_battle_held(void) { return D.lab && L.held; }
bool lab_battle_loading(void) { return L.show && !L.held && (L.due || D.lab) && !L.result.end; }

const LabResult *lab_battle_result(void) { return &L.last; }

/* The game, the director and the run kept, to be put back (put_back) */
static bool keep(void) {
	free(L.state);
	L.state = emu_snapshot(&L.size);
	if (!L.state) {
		fprintf(stderr, "lab: the game's state could not be kept\n");
		return false;
	}
	L.d = D;
	L.run = run;
	L.backdrop = encounter_backdrop;
	L.hp = emu_read16(BN6_NAVI_HP);
	L.rng = rng_state();
	L.fought = L.held = L.wide_set = false;
	L.in_battle = 0;
	battle_clock_start();
	L.result = (LabResult){ .before = emu_debug_on() ? ram_hash() : 0 };
	D.lab = true;
	return true;
}

/* The battle begun: the game and the director kept first */
static bool begin(bool real_op) {
	if (!keep()) return false;
	/* (a Virus Battler's round: BN6's record as it stands, the profile's card in the game for its VIRUS LIST; MegaMan
	 * off the field, his place the first virus placed, so no blow is watched and the record pays nothing of its own) */
	if (L.record) {
		card_to_game();
		emu_battle_force_record(L.record);
		return true;
	}
	/* (with the Lab's own folder where the profile has it so: lab_folder.h) */
	if (!L.dive_folder) lab_folder_into_game(real_op);
	encounter_backdrop = L.ask_backdrop;
	if (L.painted) {
		for (uint32_t k = 0; k < BN6_FIELD_SIZE; ++k) L.was[k] = emu_read8(LAB_FIELD_AT + k);
		emu_write(LAB_FIELD_AT, L.field, sizeof L.field);
		L.e.field = LAB_FIELD;
		L.ours = true;
	}
	emu_battle_watch(0, true);
	emu_battle_unpaid();
	set_encounter(&L.e, true);
	return true;
}

/* The game, the run and the director as they were before the battle, BN6's
 * field its own again: whether each came back */
static bool put_back(bool *run_same, bool *field_back) {
	op_battle_arm(false, false, false);
	emu_battle_release();
	bool back = emu_snapshot_load(L.state, L.size);
	free(L.state);
	L.state = NULL;
	*run_same = !memcmp(&run, &L.run, sizeof run);
	run = L.run;
	D = L.d;
	encounter_backdrop = L.backdrop;
	*field_back = true;
	if (L.ours) {
		emu_write(LAB_FIELD_AT, L.was, sizeof L.was);
		for (uint32_t k = 0; k < BN6_FIELD_SIZE; ++k) *field_back &= emu_read8(LAB_FIELD_AT + k) == L.was[k];
	}
	L.ours = L.held = false;
	/* (the battle the map was owed is the engine's record again: the test's took its place) */
	if (D.active && !D.town) set_encounter(&D.next, false);
	/* (the dice as they lay, after that record's own rolls: a set shown again rolls its background the same) */
	rng_seed(L.rng);
	return back;
}

/* The battle over, by its end or by a deletion the sparing blow did not
 * meet: its result read, then all put back */
static void over(bool deleted) {
	if (L.record) {
		int result = emu_read8(BN6_BATTLE_RESULT);
		bool run_same, field_back, back = put_back(&run_same, &field_back);
		L.record_result = result ? result : BN6_RESULT_LOST;
		L.record = 0;
		if (emu_debug_on() || !back || !run_same)
			fprintf(stderr, "lab: a Battler's round, result %d; the game %s, the run %s\n", result, back ? "put back" : "NOT put back",
				run_same ? "untouched" : "CHANGED, put back");
		return;
	}
	bool won = !deleted && emu_read8(BN6_BATTLE_RESULT) == 1;
	int hp = deleted ? 0 : emu_read16(BN6_NAVI_HP);
	L.result.end = emu_battle_unwatch() || deleted ? LAB_DELETED : won ? LAB_WON : LAB_LEFT;
	L.result.frames = battle_clock_time();
	L.result.bust = won ? battle_clock_level() : 0;
	L.result.hp_lost = hp < L.hp ? L.hp - hp : 0;
	bool run_same, field_back, back = put_back(&run_same, &field_back);
	if (emu_debug_on()) L.result.after = ram_hash();
	if (emu_debug_on() || !back || !run_same || !field_back)
		fprintf(stderr, "lab: %s in %d frames, busting level %d, %d HP lost; %d frames of the game %s (RAM %08x, then %08x), the run %s, BN6's field %s\n",
			L.result.end == LAB_WON ? "won" : L.result.end == LAB_DELETED ? "deleted" : "left", L.result.frames, L.result.bust, L.result.hp_lost,
			L.result.took, back ? "put back" : "NOT put back", (unsigned)L.result.before, (unsigned)L.result.after, run_same ? "untouched" : "CHANGED, put back",
			field_back ? "as it was" : "NOT put back");
	L.last = L.result;
}

/* ---- the folder editor's (lab_folder.c): the game kept and put back with no battle ---- */

bool lab_battle_keep(void) {
	L.due = L.show = false;
	return !D.lab && keep();
}

void lab_battle_put(const char *what) {
	if (!D.lab) return;
	bool run_same, field_back;
	uint32_t before = L.result.before;
	bool back = put_back(&run_same, &field_back);
	if (emu_debug_on() || !back || !run_same)
		fprintf(stderr, "lab: %s; the game %s (RAM %08x, then %08x), the run %s\n", what, back ? "put back" : "NOT put back", (unsigned)before,
			(unsigned)(emu_debug_on() ? ram_hash() : 0), run_same ? "untouched" : "CHANGED, put back");
}

/* ---- the builder's: the battle shown, held with its field up ---- */

/* frames into BN6's battle at which its field is whole and no foe has come in yet (seen headless: the first materializes
 * about 20 frames on) */
#define LAB_BARE_FRAMES 104
/* ... and at most before it is held whatever its Custom screen says */
#define LAB_HOLD_MOST 600

void lab_battle_show(const Encounter *e, int backdrop, bool bare) {
	/* (one shown already: put back first, the game on the frame it began on) */
	if (D.lab) {
		bool a, b;
		emu_battle_unwatch();
		put_back(&a, &b);
	}
	L.e = *e;
	L.e.held = false;
	L.e.leave = true;
	L.ask_backdrop = backdrop;
	L.record = 0;
	L.show = L.post = true;
	L.bare = bare;
	L.due = false;
	if (!begin(false)) L.show = false;
}

void lab_battle_go(bool real_op) {
	if (!lab_battle_held()) return;
	if (real_op) {
		/* (the preview held inside Custom Screen init: restore snapshot and
		 * launch fresh with Real-Op armed so BN6_CUSTOM_PHASE_IN skips cleanly) */
		bool a, b;
		emu_battle_unwatch();
		put_back(&a, &b);
		L.held = L.show = L.due = false;
		op_battle_arm(true, false, true);
		if (!begin(true)) op_battle_arm(false, false, false);
		if (emu_debug_on()) fprintf(stderr, "lab: Real-Op test battle launched, background %d\n", encounter_backdrop);
		return;
	}
	L.held = L.show = false;
	if (emu_debug_on()) fprintf(stderr, "lab: the battle held runs on, background %d, BN6's song %#x playing\n", encounter_backdrop, emu_read8(BN6_SONG_PLAYING));
}

void lab_battle_leave(void) {
	L.due = L.show = false;
	if (!D.lab) return;
	bool run_same, field_back;
	uint32_t before = L.result.before;
	emu_battle_unwatch();
	bool back = put_back(&run_same, &field_back);
	if (emu_debug_on() || !back || !run_same || !field_back)
		fprintf(stderr, "lab: left with no fight; the game %s (RAM %08x, then %08x), the run %s, BN6's field %s\n", back ? "put back" : "NOT put back",
			(unsigned)before, (unsigned)(emu_debug_on() ? ram_hash() : 0), run_same ? "untouched" : "CHANGED, put back", field_back ? "as it was" : "NOT put back");
}

/* The painted field's types past a field's nibble into the battle's own panels (rows and columns from 1, 8 a row),
 * once BN6 has made them plain from the field's bytes: the type and the type drawn, the flags BN6's own update's */
static void wide_write(void) {
	if (!L.painted || !L.wide || L.wide_set || emu_read8(BN6_FIELD_PANELS + (BN6_FIELD_COLUMNS + 1u) * BN6_PANEL_SIZE + BN6_PANEL_TYPE) == 0) return;
	for (int row = 0; row < 3; ++row)
		for (int col = 0; col < 6; ++col) {
			uint8_t type = L.types[row * 6 + col];
			uint32_t at = BN6_FIELD_PANELS + ((uint32_t)(row + 1) * BN6_FIELD_COLUMNS + (uint32_t)(col + 1)) * BN6_PANEL_SIZE;
			if (type <= 15) continue;
			emu_write(at + BN6_PANEL_TYPE, &type, 1);
			emu_write(at + BN6_PANEL_ANIM, &type, 1);
		}
	L.wide_set = true;
}

/* whether the battle shown has its field up as the builder wants it: its foes all in and BN6's Custom screen about to
 * open (its state's first byte 4, a frame before its window slides in), or for a field with no foe the frame before
 * the first comes in */
static bool field_up(void) {
	if (L.in_battle >= LAB_HOLD_MOST) return true;
	return L.bare ? L.in_battle >= LAB_BARE_FRAMES : emu_read8(BN6_CUSTOM_SCREEN) == BN6_CUSTOM_OPENING;
}

bool lab_battle_frame(void) {
	/* (the Lab's folder in BN6's editor: its frames in a battle's place, lab_folder.h) */
	if (lab_folder_frame()) return true;
	if (L.due) {
		L.due = false;
		bool started = !D.lab && begin(false);
		L.dive_folder = false;
		if (started) return true;
	}
	if (!D.lab) return false;
	if (L.held) return true;
	++L.result.took;
	/* (the hooks' events: the battle's start alone, for the Souls BN6's engine is handed) */
	HookEvent ev[32];
	int n = emu_hook_events(ev, 32);
	for (int i = 0; i < n; ++i)
		if (ev[i].kind == EV_BATTLE_START) emu_encounter_started(ev[i].r[0]);
	/* (ended: all put back, and the update this battle took the place of runs now, unless it ran before the battle began) */
	if (main_mode() == BN6_MODE_GAME_OVER) { over(true); return L.post; }
	int sub = emu_read8(BN6_GAMESTATE);
	if (sub == BN6_SUB_BATTLE_INIT || sub == BN6_SUB_BATTLE) {
		L.fought = true;
		++L.in_battle;
		wide_write();
		emu_battle_release();
		if (sub == BN6_SUB_BATTLE) battle_clock_frame();
		if (!L.show && sub == BN6_SUB_BATTLE) {
			op_battle_update();
			if (op_battle_lab_leave()) { over(false); return L.post; }
		}
		if (L.show && sub == BN6_SUB_BATTLE && field_up()) L.held = true;
		return true;
	}
	if (L.fought && on_map()) { over(false); return L.post; }
	return true;
}
