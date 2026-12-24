/* Checkpoints and CONTINUE: the run's state saved beside the emulator's,
 * what the director knows of the act kept with it, the quit's save, the
 * arena door's, home's, and the layer rebuilt and the game restored. Each
 * waits for MegaMan free as BN6 has him (director_hold.c, issue #23): a
 * state written while BN6 held him came back held after a CONTINUE. */
#include "director_save.h"

#include <stdio.h>
#include <stddef.h>
#include <string.h>

#include "bn6_fields.h"
#include "boss.h"
#include "cinema.h"
#include "darkchips.h"
#include "debug.h"
#include "director.h"
#include "director_board.h"
#include "director_duel.h"
#include "director_folder.h"
#include "director_hold.h"
#include "director_home.h"
#include "director_layer.h"
#include "director_state.h"
#include "gamecall.h"
#include "layer_make.h"
#include "netmap.h"
#include "save.h"
#include "save_blob.h"
#include "souls.h"

/* (LAYER_MAKE: layer_make.h, beside its hash) */
#define LAYER_MAKE_MAGIC 0x434D4B31u   /* "CMK1" */
#define LAYER_AREA_MAGIC 0x43415231u   /* "CAR1" */
#define LAYER_SEEN_MAGIC 0x43534E31u   /* "CSN1" */

/* What the director knows of the act a checkpoint is in, saved beside its
 * state: the viruses deleted before the act began, its frames, the act
 * whose Net Dealer has spoken, and the act whose guardian a bystander has
 * named. A CONTINUE takes it back, where an act continued from a save had
 * no count on its AREA CLEAR card and its next Net Dealer greeted MegaMan
 * as new (a playtester's, both), and the guardian a rumor had named on
 * the act's first layer was "one we've never faced" again (session 63).
 * And the random battles fought on the checkpoint's layer before it: the
 * layer's next battle is rolled by their count (the act's beat is its
 * first, loot.h), and a CONTINUE that began it at 0 again met the beat
 * after each one, a playtester's act 1 pair three times on one layer
 * across two CONTINUEs (session 77).
 * (A note from before `heard` or `battles` reads it as 0.) */
#define ACT_NOTE_MAGIC 0x41435432u   /* "ACT2" */
/* Older notes have no cap flag, archive receipt, echo, loan, third family or gift reroll. save_read_blob_upto
 * leaves the missing tail zero. */
typedef struct {
	uint32_t seed;
	int32_t act, viruses, frames, dealer, unknown, heard, where, battles, capped;
	ArchiveReport archive;
	EchoNote echo;
	uint32_t gift_rerolled;
} ActNote;
_Static_assert(sizeof(ActNote) == 148 && offsetof(ActNote, gift_rerolled) == 144 && offsetof(ActNote, echo.third) == 140 && offsetof(ActNote, echo.stranger) == 141 &&
	offsetof(ActNote, echo.rescue) == 136 && offsetof(ActNote, echo) == 52 &&
	offsetof(ActNote, archive) == 40 && offsetof(ActNote, seed) == 0 && offsetof(ActNote, act) == 4 &&
	offsetof(ActNote, viruses) == 8 && offsetof(ActNote, frames) == 12 && offsetof(ActNote, dealer) == 16 &&
	offsetof(ActNote, unknown) == 20 && offsetof(ActNote, heard) == 24 && offsetof(ActNote, where) == 28 &&
	offsetof(ActNote, battles) == 32 && offsetof(ActNote, capped) == 36, "Act save layout changed");
_Static_assert(sizeof(int) == 4 && sizeof D.layer_tiles == 4 && sizeof D.seen == 4096, "Layer save layout changed");
enum { SAVED_START = 1, SAVED_HERE, SAVED_DATA, SAVED_LEFT, SAVED_DOOR, SAVED_HOME, SAVED_HOME_HERE, SAVED_TALK, SAVED_PET, SAVED_RIDE };   /* the checkpoint's place (ActNote's where; 0 a note from before) */
static bool suspending;   /* the checkpoint being saved is a quit's, where MegaMan stands */
static int before;        /* ... or the set held back before a talk or the PET opened: its place (SAVED_TALK, SAVED_PET) */
static int door;          /* ... or the arena's door's, or the train's: SAVED_DOOR, SAVED_RIDE */
static ActNote act_note, held_note;
static bool act_note_ok;

static void act_note_save(void) {
	/* (an act already continued without one has no whole count to keep) */
	ActNote an = { run.seed, (run.depth - 1) / 3, D.act_viruses, D.act_frames, D.dealer_act, D.act_resumed, D.heard_act,
		before ? before : suspending ? SAVED_LEFT : D.town ? (D.checkpoint_here ? SAVED_HOME_HERE : SAVED_HOME) : door ? door : D.checkpoint_here ? SAVED_HERE :
		D.checkpoint_data ? SAVED_DATA : SAVED_START, D.battles, D.home_hp_capped, { 0 }, D.echo, D.gift_rerolled };
	if (D.town && D.home) an.archive = home_archive_report();
	if (before) held_note = an;
	save_write_blob("run.act", ACT_NOTE_MAGIC, &an, sizeof an);
}

static bool home_note(ActNote *an, uint32_t seed, int depth) {
	return save_read_blob_upto("run.act", ACT_NOTE_MAGIC, an, sizeof *an) && an->seed == seed && an->act == (depth - 1) / 3 &&
		(an->where == SAVED_HOME || an->where == SAVED_HOME_HERE);
}

static const char *const from[] = { NULL, "From the layer's start", "From where you saved", "From the Guardian Data", "From where you left off",
	"From the arena's door", "From Lan's HP", "From where you saved", "From before that talk", "From before the PET", "From before the ride" };

/* The title reads the same checkpoint note as CONTINUE, without changing
 * the director's copy. Old saves may predate the note. */
const char *director_saved_place(uint32_t seed, int depth, bool *home, int *area) {
	ActNote an;
	if (!save_read_blob("run.area", LAYER_AREA_MAGIC, area, sizeof *area)) *area = -1;
	if (!save_read_blob_upto("run.act", ACT_NOTE_MAGIC, &an, sizeof an) ||
		an.seed != seed || an.act != (depth - 1) / 3) return NULL;
	*home = an.where == SAVED_HOME || an.where == SAVED_HOME_HERE;
	return an.where >= SAVED_START && an.where <= SAVED_RIDE ? from[an.where] : NULL;
}

/* Quitting at home can go back to the arrival checkpoint. Keep the
 * rest of that checkpoint's note exactly as saved. */
void home_archive_read(void) {
	ActNote an;
	if (!home_note(&an, run.seed, run.depth) || !an.archive.sent) return;
	an.archive = (ArchiveReport){ 0 };
	save_write_blob("run.act", ACT_NOTE_MAGIC, &an, sizeof an);
}

static void act_note_read(void) {
	act_note_ok = save_read_blob_upto("run.act", ACT_NOTE_MAGIC, &act_note, sizeof act_note) && act_note.seed == run.seed &&
		act_note.act == (run.depth - 1) / 3;
	D.gift_rerolled = act_note_ok && act_note.gift_rerolled;
	D.echo = act_note_ok ? act_note.echo : (EchoNote){ 0 };
	if (act_note_ok) {
		D.dealer_act = act_note.dealer;
		D.heard_act = act_note.heard;
		D.home_hp_capped = act_note.capped != 0;
	}
}

static void say(CapsuleMark mark, const char *text, int frames) {
	CapsuleLine line = { .mark = mark };
	SDL_strlcpy(line.text, text, sizeof line.text);
	capsule_say("saves", &line, frames);
}

/* CONTINUE's word on where the run goes on from: a playtester's two chips,
 * bought after the layer's checkpoint, were gone with no word why
 * (session 63) */
static void resume_note(bool restarted) {
	/* (a layer made otherwise, by this build or without the ROM that drew
	 * it, starts again: "From where you left off" over the layer's start
	 * misled a playtester, session 67) */
	if (restarted) say(CAPSULE_PLAIN, from[SAVED_START], 240);
	else if (act_note_ok && act_note.where >= SAVED_START && act_note.where <= SAVED_RIDE) say(CAPSULE_PLAIN, from[act_note.where], 240);
	/* (already at the arena's door: MegaMan said his "just ahead" line before the save) */
	if (!restarted && act_note_ok && act_note.where == SAVED_DOOR) D.last_stop_told = true;
}

/* ... and after it, where building it began the act afresh */
static void act_note_apply(void) {
	D.act_resumed = !act_note_ok || act_note.unknown;
	if (act_note_ok) { D.act_viruses = act_note.viruses; D.act_frames = act_note.frames; }
	if (emu_debug_on()) fprintf(stderr, "act note: %s, act %d, viruses from %d, %d frames, dealer %d\n", act_note_ok ? "taken back" : "none",
		act_note.act, act_note.viruses, act_note.frames, act_note.dealer);
}

/* The checkpoint's files: false where the run's or its state could not be
 * given to the save queue */
static bool checkpoint_files(void) {
	char path[600];
	save_state_path(path, sizeof path);
	bool ok = save_run();
	ok = emu_save_state_queued(path) && ok;
	int make = LAYER_MAKE;
	save_write_blob("run.make", LAYER_MAKE_MAGIC, &make, sizeof make);
	save_write_blob("run.area", LAYER_AREA_MAGIC, &D.layer_tiles, sizeof D.layer_tiles);
	/* the map's panels seen so far, beside the state they go with */
	save_write_blob("run.seen", LAYER_SEEN_MAGIC, D.seen, sizeof D.seen);
	folder_made_save();
	act_note_save();
	dark_save();
	souls_save();
	lib_save();
	off_board_save();
	runlog_tally_save();
	return ok;
}

/* ---- the run as it stood before a talk (a quit with one open) ----
 * A quit while a chat box, a shop or the PET is open saved nothing, for
 * no state is saved under one (checkpoint_update), and the CONTINUE went
 * back to the last save under "From where you left off": a playtester's
 * purchase, two Mystery Data, a race won and a Chip Order's chip, gone
 * (session 78). So on the last frame MegaMan is free before one opens (A
 * or START pressed, or a talk of the director's begun) the checkpoint's
 * files are made and held back (save_queue.h); a quit before he is free
 * again writes them, and the CONTINUE says "From before that talk". A
 * battle, a warp or a guardian's staging lets them go, as a quit there
 * keeps the last checkpoint; so do some frames of MegaMan free, where a
 * quit saves where he stands. The set is the state a quit a frame sooner
 * would have saved: nothing to roll again, and the profile's records
 * (Library, programs found, heard lines) are of a talk heard, the same
 * when it is heard again (docs/engine/emulation/layer.md, the quit's save). */

#define HELD_FREE_MOST 8   /* frames MegaMan free, one after another, that let the set go */

static int held_kind;   /* the held set's place (SAVED_TALK, SAVED_PET), 0 none */
static int held_free;

static void held_forget(void) {
	if (held_kind) save_queue_drop();
	held_kind = 0;
}

static void held_save(int kind) {
	if (!director_can_suspend()) {
		if (emu_debug_on()) fprintf(stderr, "held: none, MegaMan not free (%s%s%s%s)\n", held_names(bn6_held()), hold_save_ok() ? "" : " busy",
			D.challenge ? " challenge" : "", D.warping ? " warping" : "");
		return;
	}
	/* (each may save the profile, no file of the set) */
	library_from_game();
	programs_from_game();
	save_queue_hold(true);
	before = kind;
	if (!checkpoint_files()) save_queue_spoil();
	before = 0;
	save_queue_hold(false);
	held_kind = save_queue_held() ? kind : 0;
	held_free = 0;
	if (emu_debug_on()) fprintf(stderr, "held: the run saved before %s%s\n", kind == SAVED_PET ? "the PET" : "a talk", held_kind ? "" : ", spoilt");
}

void director_before_talk(void) { held_save(SAVED_TALK); }

bool talk_due_now(void) { return hold_save_ok(); }

/* each frame's keys as the game takes them: A or START pressed afresh */
void director_before_keys(uint32_t keys) {
	static uint32_t last;
	uint32_t pressed = keys & ~last;
	last = keys;
	if (!D.active || D.town || !on_map()) return;
	if (pressed & KEY_START) held_save(SAVED_PET);
	else if (pressed & KEY_A) held_save(SAVED_TALK);
}

static bool in_battle(void) {
	int sub = emu_read8(BN6_GAMESTATE);
	return D.in_battle || (main_mode() == BN6_MODE_GAME && (sub == BN6_SUB_BATTLE_INIT || sub == BN6_SUB_BATTLE));
}

/* whether the held set may stand for the run now */
static bool held_stands(void) {
	return held_kind && D.active && !D.town && !D.gameover && !D.warping && boss_idle() && !D.challenge && !D.battler_series && !in_battle();
}

/* Keep the safe point before Mr.Prog spoke. The reroll is the only
 * change to its note. Never save a state with a gift script open. */
void keep_gift_reroll(void) {
	D.gift_rerolled = true;
	ActNote an;
	if (held_stands()) {
		an = held_note;
		save_queue_release();
		save_run_played();
		held_kind = 0;
	} else if (!save_read_blob_upto("run.act", ACT_NOTE_MAGIC, &an, sizeof an) || an.seed != run.seed || an.act != 0) return;
	an.gift_rerolled = 1;
	save_write_blob("run.act", ACT_NOTE_MAGIC, &an, sizeof an);
}

void held_watch(void) {
	if (!held_kind) return;
	if (!held_stands()) held_forget();
	else if (!hold_save_ok()) held_free = 0;
	else if (++held_free >= HELD_FREE_MOST) held_forget();
}

static int saves;   /* the checkpoints this start has saved */

void save_checkpoint(void) {
	library_from_game();
	programs_from_game();
	/* (a newer save than any held back) */
	held_forget();
	/* Persist the personal clock even on a layer with no new finds. */
	if (!save_slot_weekly()) profile_save();
	if (checkpoint_files()) save_run_played();
	++saves;
}

bool director_can_suspend(void) {
	return D.active && !D.lab && !D.town && !D.gameover && !D.warping && boss_idle() && !D.challenge && !D.battler_series && hold_save_ok();
}

/* where the run was last saved, for the quit prompt; the week's dive by its own name: its save is not the run's */
static const char *saved_where(const char *place) {
	static char s[64];
	snprintf(s, sizeof s, "%s %s", capsule_saved_words(), place);
	return s;
}

/* the PET's Save's checkpoint taken, its box still to open (pet.c) */
static bool pet_said;

bool director_pet_saved(void) {
	bool was = pet_said;
	pet_said = false;
	return was;
}

bool director_save_here(void) {
	/* (the PET's Save: in the town, before the run's first layer, there is
	 * no run to save yet; home after an act saves where Lan stands, as the
	 * HP's arrival saved: a playtester's purchase and request in town were
	 * not saved, and "Saves begin on layer 1" told him so wrongly, session
	 * 70) */
	if (!D.active) return false;
	if (D.town && D.home) { D.home_save_due = true; return true; }
	if (D.town) { say(CAPSULE_WARN, "Saves begin on layer 1", 150); return false; }
	D.checkpoint = true;
	D.checkpoint_here = true;
	return true;
}

/* The run saved on the last frame MegaMan is free before what no quit can
 * keep: `place` SAVED_DOOR or SAVED_RIDE, `where` as the quit prompt says it */
static bool door_save(int place, const char *where) {
	if (!hold_save_ok() || D.warping) return false;
	door = place;
	save_checkpoint();
	door = 0;
	D.saved_at = where;
	return true;
}

/* The arena's door (the owner's: bigger RPGs save before a boss): a quit
 * in the fight goes on from the door with the HP he walked in with, where
 * it went back to the layer's start before (a playtester's free retry,
 * session 64) */
void arena_door_save(void) {
	if (door_save(SAVED_DOOR, "at the arena's door")) cinema_saved(66);   /* in the lower bar, clear by the login beam */
}

/* The exit pad as the train is boarded: a quit in the ride goes on from
 * there, the ROUTE panel up again */
void ride_save(void) { door_save(SAVED_RIDE, "before the ride"); }

/* (the PET's Save says so in its own box, pet.c; the others on the
 * capsule) */
static void home_save(bool pet) {
	save_checkpoint();
	D.saved_at = "at home";
	if (pet) pet_said = true;
	else capsule_saved();
}

/* Home's saves once MegaMan (or Lan) is free: its checkpoint in Lan's HP,
 * once its words are said, and the PET's Save */
void home_saves(void) {
	if (!hold_save_ok()) return;
	if (D.home_save_due) {
		D.home_save_due = false;
		D.checkpoint_here = true;
		home_save(true);
		D.checkpoint_here = false;
	}
	if (D.home && home_in_hp() && D.intro_said && !D.home_saved) {
		D.home_saved = true;
		if (D.home_beaten) home_archive_collect();
		home_recover();
		home_save(false);
	}
}

#define CHECKPOINT_AFTER 60   /* frames after a layer is entered */

/* The checkpoint due, saved once MegaMan is free (never with a chat box
 * open: a state would keep it, and the talk slot's text is not in a state;
 * nor while the arrival still holds him: the jack-in and the warp pad keep
 * him for about 90 frames, and the release is not in the state) */
void checkpoint_update(void) {
	if (boss_take_checkpoint()) D.checkpoint = D.checkpoint_data = true;
	if (!D.checkpoint || D.frame < CHECKPOINT_AFTER || !hold_save_ok()) return;
	D.checkpoint = false;
	/* (and BN6's camera on MegaMan where no one holds it, issue #1016) */
	camera_settle();
	save_checkpoint();
	/* (said: a playtester who plays in short sessions asked where it is
	 * safe to stop) */
	D.saved_at = D.checkpoint_here ? "where you saved it" : D.checkpoint_data ? "at the Guardian Data" : "at the layer's start";
	if (D.checkpoint_here) pet_said = true;
	else capsule_saved();
	D.checkpoint_data = D.checkpoint_here = false;
	if (D.nest_cleared) { D.nest_cleared = false; profile.nest_clears++; profile_save(); }
}

/* (at a quit, or as iOS sends the game to the background, where it may
 * end it unasked: its files written before it returns, save_queue.h) */
bool director_suspend(void) {
	if (!director_can_suspend()) {
		/* (with a talk open: the run as it stood before it) */
		if (!held_stands()) return false;
		if (!save_slot_weekly()) profile_save();
		save_run_played();
		save_held_write();
		held_kind = 0;
		return true;
	}
	suspending = true;
	save_checkpoint();
	suspending = false;
	save_queue_wait();
	return true;
}

/* the quit prompt's line on where the run goes on from */
const char *director_quit_where(void) {
	if (director_quit_keeps()) return save_slot_weekly() ? "Your dive is saved right here" : "Your run is saved right here";
	if (held_stands()) return saved_where(held_kind == SAVED_PET ? "before the PET" : "before this talk");
	return saved_where(D.saved_at ? D.saved_at : "at the layer's start");
}

/* For a state: what a quit now would keep, in a word (here: where MegaMan
 * stands; after: where a won battle or a layer's exit leaves him, the
 * game run on; talk, pet: the run as it stood before the box; checkpoint:
 * the last one saved), what the quit prompt says of it, and the
 * checkpoints this start has saved. The fuzz of quits reads them
 * (tools/scenarios_fuzz.py; docs/devtools/scenarios.md, A quit at any
 * frame). */
void director_quit_describe(FILE *f) {
	fprintf(f, "quit %s\nquitsays %s\nsaves %d\n", director_can_suspend() ? "here" : director_settles() ? "after" :
		!held_stands() ? "checkpoint" : held_kind == SAVED_PET ? "pet" : "talk", director_quit_where(), saves);
}

/* Whether the layer just rebuilt is the one the checkpoint saved: made by
 * this build's generation, and drawn in the same area. A layer another
 * game's area drew, continued without that game's ROM, is laid out as
 * BN6's own, and the state's place and picks would land on another layer:
 * it starts again (owner's call, 4 October 2026). */
static bool same_layer(void) {
	int make = 0, drawn = -1;
	bool same = save_read_blob("run.make", LAYER_MAKE_MAGIC, &make, sizeof make) && make == LAYER_MAKE;
	if (save_read_blob("run.area", LAYER_AREA_MAGIC, &drawn, sizeof drawn) && drawn != D.layer_tiles) same = false;
	if (!same && emu_debug_on()) fprintf(stderr, "resume: the layer was made by another build or drawn in area %d, now %d: from its start\n",
		drawn, D.layer_tiles);
	return same;
}

/* The way MegaMan faces where a CONTINUE puts him at (x, y): as he stood
 * there, or at the layer's start as he arrived, along the way on (issue
 * #106). */
static int resume_face(int x, int y) {
	int face = emu_read8(BN6_PLAYER_FACING);
	return (x == D.start_x && y == D.start_y) || face > 7 ? D.start_face : face;
}

/* MegaMan into the layer's map again, the game reloading its NPCs and
 * tiles from this build's tables, which a state does not hold: where he
 * stands (a build that lays the layer out otherwise may have no floor
 * there any more: then its arrival), or at its start */
void layer_reenter(bool at_start) {
	int x = bn6_player_x(), y = bn6_player_y(), cx, cy;
	if (at_start || !netmap_panel(x, y, &cx, &cy) || cx < 0 || cy < 0 || cx >= MAP_W || cy >= MAP_H ||
	    (layer.cell[cy][cx] != C_PATH && layer.cell[cy][cx] != C_PROPPED))
		x = D.start_x, y = D.start_y;
	emu_warp(D.group, D.number, x, y, resume_face(x, y));
}

/* choices made before the checkpoint stay made */
static void resume_choices(void) {
	for (int i = 0; i < D.objs.nchoices; ++i)
		if (flag_get(D.objs.choice[i].flag)) {
			D.chosen |= 1u << i;
			if (D.objs.choice[i].type == OBJ_NPC) D.heard_act = D.layer_act;
		}
}

/* CONTINUE at home: the town entered where Lan stood, its words said */
static bool resume_home(void) {
	spins_sync();
	run.fragments = key_item(SCRIPTS_SECRET_DATA);
	own_folder_chips();
	library_to_game();
	star_folder_pack();
	official_sync(true);
	home_resume();
	home_archive_resume(act_note.archive);
	hold_watch_arm();
	act_note_apply();
	D.beat[0] = 0;
	resume_note(false);
	return true;
}

/* Another build's layer: its flags and Mystery Data picks forgotten, and in
 * from the start. (A gift taken stays taken, and a guardian beaten stays
 * beaten, his Guardian Data shown or taken, his exit open: they are the
 * run's, not the layer's; a playtester's run saved beside ElementMan's open
 * exit would have met him again, his Guardian Data twice) */
static void forget_layer(void) {
	static const int flags[] = { LAYER_VAULT_FLAG, LAYER_OFFICIAL_FLAG, LAYER_DUEL_CALLED_FLAG, LAYER_PCODE_FLAG, LAYER_NUMBER_SEALED_FLAG,
		LAYER_SERVER_WON_FLAG, LAYER_SERVER_TAKEN_FLAG, LAYER_RESCUE_WON_FLAG, LAYER_RESCUE_PAID_FLAG };
	for (int f = MAPSLOT_MD_FLAG; f <= LAYER_HEAL_TOLD_FLAG; ++f)
		if (f != LAYER_GIFT_FLAG && (f < LAYER_BOSS_GONE_FLAG || f > LAYER_EXIT_OPEN_FLAG)) flag_clear(f);
	for (unsigned k = 0; k < sizeof flags / sizeof *flags; ++k) flag_clear(flags[k]);
	for (int k = 0; k < LAYER_DUTY_FLAGS; ++k) flag_clear(LAYER_DUTY_FLAG + k);
	/* (a tournament on it not entered, as he is in from the start) */
	for (int f = LAYER_TOURNEY_IN_FLAG; f <= LAYER_TOURNEY_LOST_FLAG; ++f) flag_clear(f);
	for (int f = LAYER_RELAY_IN_FLAG; f <= LAYER_RELAY_TAKEN_FLAG; ++f) flag_clear(f);
	for (int f = LAYER_TOLD_BASE; f <= LAYER_TOLD_FLAME; ++f) flag_clear(f);
	for (int i = 0; i <= LAYER_GIFT_FLAG - MAPSLOT_MD_FLAG; ++i) { uint8_t z[2] = { 0, 0 }; emu_write(BN6_MYSTERY_PICKS + 2 * (uint32_t)i, z, 2); }
	emu_write32(BN6_PLAYER_X, (uint32_t)D.start_x << 16);
	emu_write32(BN6_PLAYER_Y, (uint32_t)D.start_y << 16);
}

bool director_resume(void) {
	drop_events();
	held_forget();
	/* (a checkpoint resumed is saved already: a save asked for before it,
	 * on the map a Net Square visit left, would write the new map's state) */
	D.checkpoint = D.checkpoint_here = D.checkpoint_data = false;
	D.home_save_due = pet_said = false;
	off_board_load();
	forget_heard();
	D.saved_at = "where you continued";
	folder_made_load();
	act_note_read();
	dark_load(run.seed);
	souls_load(run.seed);
	folder_souls_load();
	runlog_tally_load(run.seed);
	/* the layer's tables live in the ROM copy, which a state does not hold */
	if (!new_layer()) return false;
	/* (saved at home: the town's too, the layer behind its port) */
	bool home = act_note_ok && (act_note.where == SAVED_HOME || act_note.where == SAVED_HOME_HERE) && home_rebuild();
	char path[600];
	save_state_path(path, sizeof path);
	bool same = same_layer();
	if (emu_load_state(path)) {
		home_friends_restore(home);
		layer_resume_music(same || home);
		personal_resumed();
		save_run_played();
		lock_run();
		partner_equip();
		/* (the layer was built before the state held MegaMan's max HP:
		 * its Recovery Mr.Prog's half patch from it now, session 77) */
		layer_objs_heal_again(&D.objs);
		/* the shops' data in RAM is the saved one: this layer's again,
		 * what was bought before the save still bought (a CONTINUE had
		 * restocked both shops); another build's layer, afresh. At home
		 * too, the layer behind the port's: its shops were left as the
		 * state held them, the ROM copy BN6 checks a list against as the
		 * layer built again wrote it, and the next act's Net Dealer, the
		 * port taken with no layer made, opened on no rows (issue #929) */
		layer_objs_shops(&D.objs, same);
		if (home) return resume_home();
		spins_sync();
		/* (the ScrtData the state holds, as the game counts them) */
		run.fragments = key_item(SCRIPTS_SECRET_DATA);
		own_folder_chips();   /* (a run saved with the folder's chips unmarked) */
		library_to_game();   /* (including discoveries made while this run was parked) */
		star_folder_pack();
		official_sync(true);
		/* L starts over, its first words and then the rest at a second L:
		 * the state kept that L had spoken, and a playtester's first L
		 * after a CONTINUE said the rest at once, a dozen boxes with no
		 * word of where they were (session 64) */
		flag_clear(LAYER_TOLD_FLAG);
		if (!same) forget_layer();
		/* a state saved while the jack-in still held MegaMan (runs from
		 * before the checkpoint waited for him): the game's own release
		 * would never come, so it is done here */
		if (emu_read8(BN6_DIALOGUE_LOCK) || !flag_get(BN6_FLAG_PLAYER_CAN_MOVE)) {
			emu_write8(BN6_DIALOGUE_LOCK, 0);
			flag_set(BN6_FLAG_PLAYER_CAN_MOVE);
			flag_clear(BN6_FLAG_DIALOGUE_1719);
		}
		boss_resume();
		tourney_resume();
		relay_resume();
		crosstalk_resume();
		patrol_resume();
		/* (a liberation's board as it stood: its panels, units and phase) */
		if (same) lib_resume();
		else lib_camera_mend();
		/* the map as far as it was seen (none for another build's layer) */
		if (same && !save_read_blob("run.seen", LAYER_SEEN_MAGIC, D.seen, sizeof D.seen)) memset(D.seen, 0, sizeof D.seen);
		resume_duel();
		resume_choices();
		layer_reenter(false);
		/* (and watched: a state saved while BN6 held him, issue #23) */
		hold_watch_arm();
		/* where they are, again; the arrival's words were said before */
		begin_area(false);
		D.dive_card = save_slot_weekly();   /* (and which of the player's nets this is) */
		act_note_apply();
		/* (the layer's battles fought before it count on: its next is
		 * rolled by them, as it would have been without the quit) */
		if (same && act_note_ok && act_note.battles > 0) {
			D.battles = act_note.battles;
			roll_encounter();
		}
		D.beat[0] = 0;
		resume_note(!same);
		return true;
	}
	/* The checkpoint did not load (missing, cut short, refused by the
	 * core): nothing entered and nothing saved, the run's files left as
	 * they are for a build or a device that loads them. Entering the
	 * layer anyway ran BN6 from its power-on under the black screen, its
	 * own title and music; its CONTINUE took BN6's own save onto the
	 * layer, MegaMan at 100 HP and the folder damaged chips, and the next
	 * checkpoint wrote that game over the run (issue #1000) */
	fprintf(stderr, "resume: the checkpoint %s did not load; the run's files are kept\n", path);
	return false;
}
