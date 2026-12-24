/* A guardian from the arena door to the way on (docs/game/bosses/sequence.md).
 * His cyberbarrier bars the path to the exit. A win leaves his Guardian
 * Data behind. Taking it opens the way. */
#include "boss.h"

#include <stdio.h>

#include "bn6_fields.h"
#include "boss_grand.h"
#include "boss_stage.h"
#include "cinema.h"
#include "debug.h"
#include "emu.h"
#include "encounter.h"
#include "flags.h"
#include "friends.h"
#include "gamecall.h"
#include "loot.h"
#include "net_arena.h"
#include "netmap.h"
#include "pacing.h"
#include "platform.h"
#include "powers.h"
#include "rivals.h"
#include "save.h"
#include "xguardian.h"

#define WALK_NEAR   52   /* world units from the guardian MegaMan walks up to, where he has no place beside him */
#define WALK_FRAMES 100  /* his steps up to a guardian, at most */
#define STAND_NEAR  4    /* world units from his place beside the guardian he stops at */
#define BN6_VERSIONS 3   /* a guardian of BN6's: V1, EX, SP (lab_navis.c's) */
#define MOVED_VERSIONS 4 /* another game's: V1, V2, V3, SP */

enum {
	B_NONE,      /* no guardian on this layer */
	B_WAIT,      /* waiting in the arena */
	B_ENTER,     /* bars in, prelude, the guardian logs in */
	B_TITLE,     /* its title card */
	B_TALK,      /* its words before the battle */
	B_FIGHT,     /* the battle is on */
	B_AFTER,     /* back on the map, the music hushed */
	B_LAST_WORD, /* its words, deleted */
	B_LOGOUT,    /* it logs out */
	B_DROP,      /* the camera holds on the crystal */
	B_REWARD,    /* its Guardian Data waits to be taken */
	B_UNLOCK,    /* the data taken, the camera returns to the gate */
	B_OPEN,      /* the way to the pad opens */
	B_DONE,
};

/* Frames his data shows before an A takes it: two playtesters' A's,
 * pressed in step to page his last word, came 5 and 14 frames after it
 * showed and took it from a panel and a half away, MegaMan turned and
 * walked to it, before they had seen it (session 78) */
#define REWARD_SEEN 60

static struct {
	int state, t;
	bool chat_seen;
	uint16_t reward_hp, reward_max;   /* HP as MegaMan checks the crystal */
	bool checkpoint;      /* the guardian fell: the run wants saving past it */
	bool door, door_taken;   /* MegaMan stepped in: the run wants saving at the arena's door (once an approach) */
	bool there;              /* ... and has stepped up to the guardian */
	int leg;                 /* ... the eighth his steps' leg keeps (walk_toward), -1 none yet */
	uint32_t archive;
	GuardianStage g;
	Encounter fought;        /* his battle, as it was forced (the run log's), */
	int fought_hp;           /* ... and the HP he spawns with */
	int party;               /* the shared dive's party fighting him next (1 alone; boss_party_set) */
	bool soul_new;           /* BN5's guardian beaten, his Soul new to the run: his data's words told it (souls.h) */
	/* how his battle stands, its last frame his record's (rivals.h):
	 * MegaMan's form while he stands, and each side's HP and max */
	int form, hp, max, g_hp, g_max;
	bool tengu;              /* ... that form TenguCross, not a Soul on its number */
	/* the Navi fought and his version: the guardian's */
	int foe, foe_version, practice_version;
} B;

static void to(int state) {
	if (emu_debug_on()) fprintf(stderr, "guardian %d state %d -> %d at frame %u\n", B.g.navi, B.state, state, (unsigned)P.frame);
	B.state = state;
	B.t = 0;
	B.chat_seen = false;
}

static void run_script(int script) { game_call(BN6_CHAT_RUN_SCRIPT, B.archive, (uint32_t)script); }

/* A conversation started with run_script has been read to its end. */
static bool chat_done(void) {
	bool open = emu_read8(BN6_CHATBOX) != 0;
	if (open) B.chat_seen = true;
	return (B.chat_seen && !open) || B.t > 60 * 60;
}

/* MegaMan's grid panel. */
static bool megaman_panel(int *x, int *y) {
	int wx = bn6_player_x(), wy = bn6_player_y();
	return netmap_panel(wx, wy, x, y);
}

/* In the arena (or, without one, close to the guardian), or within
 * `margin` panels of it. */
static bool near_arena(int margin) {
	int x, y;
	if (!megaman_panel(&x, &y)) return false;
	if (layer.arena >= 0) {
		const Room *a = &layer.rooms[layer.arena];
		return x >= a->x - margin && x < a->x + a->w + margin && y >= a->y - margin && y < a->y + a->h + margin;
	}
	for (int i = 0; i < layer.nobj; ++i)
		if (layer.obj[i].type == OBJ_BOSS) {
			int dx = x - (int)layer.obj[i].x, dy = y - (int)layer.obj[i].y;
			return dx * dx + dy * dy <= (2 + margin) * (2 + margin);
		}
	return false;
}

static bool entered(void) { return near_arena(0); }

/* No random battle on the step into the arena: the game rolls one as he
 * steps in, before the staging can hold it, and the staging waited on a
 * virus battle (issue #38; the walk's steps, issue #24). Nor on the way
 * there, the antechamber and its bridge: MegaMan's last words before the
 * arena are said as he steps into the antechamber ("Once we're in,
 * there's no running from a guardian!"), and a playtester met a random
 * battle right after them, on the bridge three panels short of the arena:
 * the pair that had taken him from 320 to 10 HP a layer before (session
 * 64). The antechamber, where its dealer stands, is the last place to get
 * ready. Held a panel out around the arena and on its way in while its
 * guardian waits, lifted again away from them. */
static void door_quiet(void) {
	static bool held;
	int x, y;
	bool near = near_arena(1) || (megaman_panel(&x, &y) && arena_approach(x, y));
	if (near) flag_set(BN6_FLAG_NO_ENCOUNTERS);
	else if (held) flag_clear(BN6_FLAG_NO_ENCOUNTERS);
	held = near;
}

/* SlipRunr's slide ended at the arena's door, as a wall ends one (bn6f
 * ow_player.s, sub_809DE30: B still held, no new slide until it is let
 * go). A slide reads no pad, so the staging's steps never moved him: a
 * player slid in, stopped on the guardian's own spot, met him there and
 * stood on his Guardian Data (issue #697). BN6's own scenes never begin
 * mid-slide (its triggers wait for its end, sub_8034C36); this one stops
 * him on the step in instead, where he walks up as a walker does. */
static void slide_end(void) {
	if (!flag_get(BN6_FLAG_SLIDING)) return;
	flag_set(BN6_FLAG_SLID_HELD);
	flag_clear(BN6_FLAG_SLIDING);
	flag_clear(BN6_FLAG_SLIDING2);
}

/* MegaMan in the arena, no chat open and no card showing (a CONTINUE at
 * the arena's door shows the act's card first): the staging begins. */
static bool steps_in(void) {
	door_quiet();
	return !emu_read8(BN6_CHATBOX) && !cinema_busy() && entered();
}

/* The pad keys that walk MegaMan towards world (x, y), 0 once he is within
 * `near` units: UP moves him +X -Y, RIGHT +X +Y, DOWN -X +Y, LEFT -X -Y. In
 * straight legs, as BN6's cutscenes walk him: a leg keeps its eighth while
 * (x, y) still lies ahead along it, and only then turns, and one ended
 * within twice `near` is there (an eighth picked afresh each frame swung
 * him between two neighbours, left and right quickly: the owner, on the
 * Nova). */
static uint32_t walk_toward(int x, int y, int near) {
	static const struct { int x, y; uint32_t k; } dirs[8] = {
		{ 7, -7, KEY_UP }, { 10, 0, KEY_UP | KEY_RIGHT }, { 7, 7, KEY_RIGHT }, { 0, 10, KEY_DOWN | KEY_RIGHT },
		{ -7, 7, KEY_DOWN }, { -10, 0, KEY_DOWN | KEY_LEFT }, { -7, -7, KEY_LEFT }, { 0, -10, KEY_UP | KEY_LEFT },
	};
	int dx = x - (bn6_player_x()), dy = y - (bn6_player_y());
	long left = (long)dx * dx + (long)dy * dy;
	if (left <= (long)near * near) return 0;
	if (B.leg >= 0 && (long)dirs[B.leg].x * dx + (long)dirs[B.leg].y * dy > 0) return dirs[B.leg].k;
	if (B.leg >= 0 && left <= 4L * near * near) return 0;
	long best = -1000000;
	for (int i = 0; i < 8; ++i) {
		long d = (long)dirs[i].x * dx + (long)dirs[i].y * dy;
		if (d > best) { best = d; B.leg = i; }
	}
	return dirs[B.leg].k;
}

static struct { int n, hp_per, steps; } dev_party = { 0, -1, -1 };

void boss_party_dev(int n, int hp_per, int steps) {
	dev_party.n = n;
	dev_party.hp_per = hp_per;
	dev_party.steps = steps;
}

void boss_begin_layer(uint32_t archive, const GuardianStage *g) {
	ambush_reset();
	caller_begin(g);
	boss_stage_frame(ARENA_OFF, 0);
	B.archive = archive;
	B.g = *g;
	/* (a super boss's staging: boss_grand.c) */
	if (super_grand(g->navi)) grand_begin(archive, g);
	if (emu_debug_on() && g->navi)
		fprintf(stderr, "guardian %d at %d %d, arena entered along %d, MegaMan meets him at %d %d facing %d\n", g->navi, g->x, g->y,
			layer.arena_dir, g->stand_x, g->stand_y, g->stand_face);
	B.door = B.door_taken = false;
	B.party = dev_party.n > 0 ? dev_party.n : 1;
	emu_encounters_hold(false);
	B.foe = g->navi;
	B.foe_version = g->version;
	to(g->navi ? B_WAIT : B_NONE);
	cinema_input(CINEMA_FREE);
	cinema_letterbox(false);
}

/* MegaMan turned to face eighth `face`, as BN6's cutscenes turn him (his
 * facing and the animation he stands in) */
static void face_to(int face) {
	emu_write8(BN6_PLAYER_FACING, (uint8_t)face);
	emu_write8(BN6_PLAYER_ANIM, (uint8_t)face);
}

/* MegaMan's steps up to the guardian, the staging's own as BN6's
 * cutscenes walk him (cs_move_player_in_facing_direction: as if the
 * player walked him, the pad the staging's while his is held): to his
 * place beside the guardian (guardian_stand), where the chat box under
 * them covers neither, then a turn to face him; straight at him to `near`
 * units where the layer gives no place. Whether he is there, at the
 * latest after `frames`. No random battle from its steps: one rolled as a
 * player ran in was fought under the staging's bars (issue #24); the
 * game lifts the flag as it enters the next map. */
static bool enter_walk(int frames, int near) {
	flag_set(BN6_FLAG_NO_ENCOUNTERS);
	if (B.there) return true;
	bool beside = B.g.stand_face >= 0;
	uint32_t keys = B.t > frames ? 0 : beside ? walk_toward(B.g.stand_x, B.g.stand_y, STAND_NEAR) : walk_toward(B.g.x, B.g.y, near);
	cinema_walk(keys);
	if (keys) return false;
	B.there = true;
	if (beside) face_to(B.g.stand_face);
	return true;
}

/* The guardian waits: MegaMan steps in, the run is saved at the arena's
 * door, and the staging begins on the next frame. */
static void wait_update(void) {
	if (!entered()) { B.door_taken = false; ambush_reset(); }   /* (out of the arena: the next step in is a new approach) */
	/* (a super boss's approach: the theme fading near his arena, the
	 * floor shaking before the Cybeast) */
	if (super_grand(B.g.navi)) {
		int x, y;
		grand_approach(near_arena(0) || (megaman_panel(&x, &y) && arena_approach(x, y)));
	}
	if (!steps_in()) return;
	/* (a slide stopped on the step in, before the door's save holds it) */
	slide_end();
	/* the run saved at the arena's door first, on the last frame he is
	 * free (the owner's: bigger RPGs save before a boss), so a quit in the
	 * fight goes on from here, not from the layer's start */
	if (!B.door_taken) { B.door = B.door_taken = true; return; }
	/* (the shared dive's party forming at the door: the staging waits on
	 * its leader, boss_door_hold) */
	if (boss_door_hold && boss_door_hold()) return;
	if (ambush_wait()) return;
	if (ambush_dark()) {
		B.foe = GUARDIAN_DARKMEGA;
		B.foe_version = xguardian_version(B.foe, run.depth);
	}
	/* the arena closes around MegaMan, who steps up to the guardian */
	cinema_input(CINEMA_WALK);
	cinema_letterbox(true);
	run_script(super_grand(B.g.navi) ? B.g.hush : B.g.fade);
	guardian_meet(B.foe, B.foe_version);
	B.there = false;
	B.leg = -1;
	to(B_ENTER);
}

/* What the Guardian Data, taken, has told once: the draft the board's rules,
 * BN5's guardian's what a Soul does (docs/game/meta/souls.md) */
static void reward_taught(void) {
	bool older = B.soul_new, soul = older && !profile.soul_taught, form = older && !profile.soul_form_taught,
		board = !profile.navicust_taught && run.side_kind == LAYER_NORMAL;
	if (soul) profile.soul_taught = 1;
	if (form) profile.soul_form_taught = 1;
	if (board) profile.navicust_taught = 1;
	if (soul || form || board) profile_save();
}

/* A party's guardian (the shared dive, docs/online/shared-dive.md): the
 * version a diver alone meets, his HP alone grown for the party (party_hp;
 * the owner's call of 22 November 2026, issue #754: the version raised made
 * a party's fight slower and bloodier a head than going alone). The dev's
 * measure may raise it (boss_party_dev), as far as his versions go (`most`) */
static int party_version(int version, int most) {
	int steps = dev_party.steps >= 0 && B.party > 1 ? dev_party.steps : 0;
	if (super_grand(B.foe)) return version;
	return version + steps < most ? version + steps : most - 1;
}

static int party_hp(int hp) {
	long n = (long)hp * (B.party > 1 ? B.party : 1);
	if (dev_party.hp_per >= 0) n = (long)hp * (100 + dev_party.hp_per * (B.party > 1 ? B.party - 1 : 0)) / 100;
	return n > PARTY_HP_MOST ? PARTY_HP_MOST : (int)n;
}

/* No question after his words: the battle begins, the player's again. */
static void fight_begin(void) {
	cinema_input(CINEMA_FREE);
	cinema_letterbox(false);
	/* (BN5's and BN4's in BN6's engine as BN6's are, his moved id at the
	 * version his act's band takes: docs/game/bosses/bn5-navis.md,
	 * bn4-navis.md) */
	bool moved = guardian_moved(B.foe) || ambush_dark();
	int version = moved ? party_version(B.foe_version, MOVED_VERSIONS) : 0;
	Encounter e = moved ? xguardian_encounter(B.foe, version) : make_boss(run.depth, run.biome, B.foe);
	if (!moved) e.foes[0].version = party_version(e.foes[0].version, BN6_VERSIONS);
	/* (BN5's last boss to its Final Battle, his story records' song, where it is copied in: docs/multirom/music.md) */
	if (guardian_nebula_grey(B.foe) || (caller_here() && guardian_nebula_grey_song)) e.song = guardian_nebula_grey_song;
	emu_encounters_hold(false);
	/* (no running from a guardian, as from BN6's story bosses: a
	 * playtester ran from CircusMan at 5 HP, healed beside the arena and
	 * came back to a fresh fight) */
	e.held = true;
	/* (a tenth more HP each notch of the Net's clock, docs/world/home/: on his
	 * own HP, or on what the act's band holds him to, as he spawns) */
	int own = moved ? xguardian_hp(B.foe, version) : navi_hp(e.foes[0].family, e.foes[0].version);
	int fought = moved ? xguardian_hp_fought(B.foe, version, run.depth) : navi_hp_fought(e.foes[0].family, e.foes[0].version, run.depth);
	/* (a special route's last boss at the endless Nest: the Cybeast's HP) */
	if (run.biome == BIOME_NEST && run.side_kind == LAYER_NORMAL) fought = run_nest_hp(run.depth, B.g.navi, fought);
	B.fought_hp = ambush_hp(party_hp(pacing_clock_hp(fought, run.clock)));
	if (emu_debug_on()) fprintf(stderr, "guardian %d: enemy id %#x, version %d, HP %d fought at %d\n", B.foe, e.foes[0].id, e.foes[0].version, own,
		B.fought_hp);
	/* (a shared dive's party on one field: pin the battle backdrop to the
	 * layer's seed, as director_crew.c pins a crew's battle, so every seat
	 * builds the same field regardless of its own RNG state, issue #1160) */
	if (boss_party_fight && !e.backdrop_set && !e.map_backdrop) {
		e.backdrop = biome_backdrop(e.biome, (int)(run.layer_seed & 1u));
		e.backdrop_set = true;
	}
	B.fought = e;
	B.practice_version = moved ? version : e.foes[0].version;
	/* (the shared dive's party on one field: its own core fights him,
	 * party_play.c; else this one, his HP raised at his spawn: a fight after
	 * a party's, the hook still set, had left him at his own) */
	if (boss_party_fight && boss_party_fight(&e, own, B.fought_hp)) return;
	if (!ambush_dark()) emu_battle_hp(own, B.fought_hp);
	if (B.foe == GUARDIAN_BN4_DUO) boss_stage_bn4_fight(&e, -1);
	else emu_battle_force(&e);
}

/* Both entrances wait for MegaMan to reach his mark. */
static void enter_update(void) {
	bool grand = super_grand(B.g.navi);
	bool there = enter_walk(grand ? GRAND_WALK_FRAMES : WALK_FRAMES, grand ? GRAND_WALK_NEAR : WALK_NEAR);
	if (there && cinema_input_mode() == CINEMA_WALK) cinema_input(CINEMA_HOLD);
	if (grand ? grand_enter(B.t, there) : boss_stage_enter(B.t, there)) to(B_TITLE);
}

/* His last word read: a guardian logs out, BN6's beam beside him (a
 * super boss's fall boss_grand.c's); no flash, which BN6 never gives a
 * Navi's log-out */
static void last_word_done(void) {
	cinema_input(CINEMA_HOLD);
	cinema_letterbox(true);
	if (!super_grand(B.g.navi)) flag_set(LAYER_BOSS_GONE_FLAG);
	to(B_LOGOUT);
}

/* Back on the map after the battle: bars and silence, then his last word.
 * The game starts the map's theme a frame after the battle, over a hush
 * run before it: the hush runs while a song plays (BN6_MUSIC_STATUS read
 * each frame after a guardian's battle). */
static bool music_on(void) { return !(emu_read32(BN6_MUSIC_STATUS) & BN6_MUSIC_STOPPED); }

static void after_update(void) {
	if (B.t == 1) {
		cinema_input(CINEMA_HOLD);
		cinema_letterbox(true);
	}
	if (B.t < SEAL_SILENCE) {
		if (music_on()) run_script(B.g.hush);
		return;
	}
	/* (nobody's last word: the body goes, and what was in it stays, boss_caller.c) */
	if (caller_here()) { last_word_done(); return; }
	cinema_letterbox(false);
	cinema_input(CINEMA_LINES);
	if (!ambush_active()) run_script(B.g.defeat);
	else if (!ambush_speak(true)) return;
	to(B_LAST_WORD);
}

/* He logs out; a beat after, what he leaves behind shows, and MegaMan goes
 * to take it, the area's theme back (after the Cybeast the Net stays
 * quiet) */
static void logout_update(void) {
	bool grand = super_grand(B.g.navi);
	if (caller_here() ? !caller_farewell() : grand ? !grand_fall(B.t) : B.t < (ambush_active() ? AMBUSH_RELEASE : SEAL_DATA)) return;
	flag_set(LAYER_REWARD_FLAG);
	to(B_DROP);
}

static void drop_update(void) {
	if (B.t < SEAL_HANDOFF) return;
	cinema_letterbox(false);
	cinema_input(CINEMA_FREE);
	if (!super_grand(B.g.navi) || grand_theme_after()) run_script(B.g.theme);
	/* (a checkpoint here, which boss_resume takes up with the Guardian
	 * Data waiting: a playtester quit in its talk after deleting HeatMan,
	 * and his CONTINUE began the layer, and HeatMan, again) */
	B.checkpoint = true;
	to(B_REWARD);
}

/* The title card read: on to his intro */
static void title_done(void) {
	/* the bars make way for the chat box */
	cinema_letterbox(false);
	cinema_input(CINEMA_LINES);
	bool stranger = ambush_active();
	if (caller_here() ? !caller_speak() : stranger && !ambush_speak(false)) return;
	if (!stranger && !caller_here()) run_script(B.g.intro);
	to(B_TALK);
}

/* The Guardian Data script clears the crystal flag before its first
 * gift. HPMemory can raise max HP a frame before it adds the HP.
 * Wait for both, then keep just the higher maximum until home. */
static void reward_health(void) {
	if (!guardian_leads_home()) return;
	if (flag_get(LAYER_REWARD_FLAG)) {
		B.reward_hp = emu_read16(BN6_NAVI_HP);
		B.reward_max = emu_read16(BN6_NAVI_MAX_HP);
	} else if (B.reward_max && emu_read16(BN6_NAVI_MAX_HP) > B.reward_max && emu_read16(BN6_NAVI_HP) > B.reward_hp) {
		uint8_t bytes[] = { (uint8_t)B.reward_hp, (uint8_t)(B.reward_hp >> 8) };
		emu_write(BN6_NAVI_HP, bytes, sizeof bytes);
		B.reward_max = 0;
	}
}

/* Let the pick and its last box finish. The door opens in view,
 * and the camera returns before the next call or mail. */
static void reward_update(void) {
	reward_health();
	if (!flag_get(LAYER_REWARD_TAKEN_FLAG) || emu_read8(BN6_CHATBOX)) return;
	reward_taught();
	cinema_input(CINEMA_HOLD);
	cinema_letterbox(true);
	to(B_UNLOCK);
}

/* Set the picture after the transition, including its first frame. */
static void stage_update(void) {
	if (!B.g.navi) return;
	/* Hold the pose through the last map frame. cinema_on_map gives him
	 * up as BN6 takes the field into its battle wipe. */
	if (B.state == B_FIGHT && !B.t && guardian_battle_body(B.g.navi)) return;
	switch (B.state) {
	case B_ENTER: boss_stage_frame(ARENA_SEAL, B.t); break;
	case B_TITLE: boss_stage_frame(ARENA_TITLE, B.t); break;
	case B_TALK: boss_stage_frame(guardian_battle_body(B.g.navi) || ambush_active() || caller_here() ? ARENA_TITLE : ARENA_OFF, B.t); break;
	case B_AFTER: boss_stage_frame(ARENA_AFTER, B.t); break;
	case B_LAST_WORD: boss_stage_frame(ARENA_AFTER, SEAL_SILENCE); break;
	case B_LOGOUT: boss_stage_frame(ARENA_FALL, B.t); break;
	case B_DROP: boss_stage_frame(ARENA_DROP, B.t); break;
	case B_UNLOCK: boss_stage_frame(ARENA_OPEN, B.t); break;
	case B_OPEN: boss_stage_frame(ARENA_OPEN, B.t + SEAL_OPEN); break;
	default: boss_stage_frame(ARENA_OFF, 0); break;
	}
}

void boss_update(void) {
	++B.t;
	switch (B.state) {
	case B_WAIT: wait_update(); break;
	case B_ENTER:
		enter_update();
		break;
	case B_TITLE:
		if (!cinema_busy()) title_done();
		break;
	case B_TALK:
		if (!chat_done()) break;
		fight_begin();
		B.form = B.hp = B.max = B.g_hp = B.g_max = 0;
		B.tengu = false;
		to(B_FIGHT);
		break;
	case B_FIGHT:
	case B_NONE:
	case B_DONE:
		break;
	case B_AFTER: after_update(); break;
	case B_LAST_WORD:
		if (chat_done()) last_word_done();
		break;
	case B_LOGOUT:
		logout_update();
		break;
	case B_DROP: drop_update(); break;
	case B_REWARD: reward_update(); break;
	case B_UNLOCK:
		if (B.t >= SEAL_OPEN) {
			boss_stage_gate(false);
			flag_set(LAYER_EXIT_OPEN_FLAG);
			to(B_OPEN);
		}
		break;
	case B_OPEN:
		if (B.t + SEAL_OPEN >= SEAL_END) {
			cinema_letterbox(false);
			cinema_input(CINEMA_FREE);
			to(B_DONE);
		}
		break;
	}
	stage_update();
}

bool boss_fighting(void) { return B.state == B_FIGHT; }

bool (*boss_door_hold)(void);

bool boss_at_door(void) { return B.state == B_WAIT && B.door_taken; }

void boss_party_set(int n) { B.party = n < 1 ? 1 : n; }

bool (*boss_party_fight)(const Encounter *e, int own_hp, int fought_hp);

/* DarkMegaMan is a player object. His own set-up supplies both HP
 * fields after the normal guardian spawn (docs/multirom/navis.md,
 * DarkMegaMan). Match only his first full object, never a later heal. */
static bool copied_hp(uint32_t o, int hp, int max) {
	if (B.g_max || !ambush_dark() || hp != max || max <= 0 ||
		emu_read16(o + BN6_T1_NAME_ID) != B.fought.foes[0].id) return false;
	uint8_t value[2] = { (uint8_t)B.fought_hp, (uint8_t)(B.fought_hp >> 8) };
	emu_write(o + BN6_T1_MAX_HP, value, sizeof value);
	emu_write(o + BN6_T1_HP, value, sizeof value);
	return true;
}

void boss_battle_frame(void) {
	if (B.state != B_FIGHT) return;
	bool mine = false;
	for (uint32_t k = 0; k < BN6_T1_COUNT; ++k) {
		uint32_t o = BN6_T1_OBJECTS + k * BN6_T1_SIZE;
		if (!(emu_read8(o + BN6_T1_IN_PLAY) & 1)) continue;
		int side = emu_read8(o + BN6_T1_ALLIANCE), hp = emu_read16(o + BN6_T1_HP), max = emu_read16(o + BN6_T1_MAX_HP);
		/* (MegaMan the first in play on his side, as encounter.c takes
		 * him; the guardian the enemy with the most MaxHP, his soldiers
		 * and summons fewer) */
		if (side == 0 && !mine) {
			mine = true;
			B.hp = hp;
			B.max = max;
			if (hp > 0) {
				B.form = emu_read8(BN6_BATTLE_FORM);
				B.tengu = B.form == BN6_FORM_PROXY && !emu_read8(BN6_SOULS + BN6_SOUL_ID);
			}
		} else if (side == 1 && max >= B.g_max) {
			if (copied_hp(o, hp, max)) hp = max = B.fought_hp;
			B.g_hp = hp;
			B.g_max = max;
		}
	}
}

const Encounter *boss_battle(int *hp) {
	*hp = B.fought_hp;
	return &B.fought;
}

/* The battle's end for his record: the winner's HP of its max */
static void remember(int result, int hp, int max) {
	RivalEnd end = { B.tengu ? RIVAL_FORM_TENGU : B.form, hp, max };
	rival_result(B.foe, result, &end, profile.runs + 1);
}

void boss_battle_over(bool won) {
	if (B.state != B_FIGHT) return;
	if (!won) {
		/* not deleted but not won either: it waits to fight again */
		to(B_WAIT);
		return;
	}
	friends_result(B.foe, B.practice_version, RIVAL_MEGAMAN_WON);
	remember(RIVAL_MEGAMAN_WON, B.hp, B.max);
	achievements_refresh(false);
	/* Only super bosses still require a win for each Lab copy. */
	int beaten = B.fought.nfoes ? B.fought.foes[0].version : -1;
	if (super_boss(B.foe) && beaten >= 0 && beaten < 8) {
		profile.lab_navi_versions[B.foe] |= (uint8_t)(1u << beaten);
		profile_save();
	}
	run.bosses_beaten++;
	B.soul_new = powers_after_boss(B.g.navi);
	if (run.side_kind == LAYER_SECRET) run.secret_cleared = true;
	to(B_AFTER);
}

void boss_lost(void) {
	if (B.state != B_FIGHT) return;
	caller_lost();
	friends_result(B.foe, B.practice_version, RIVAL_NAVI_WON);
	remember(RIVAL_NAVI_WON, B.g_hp, B.g_max);
}

int boss_foe(void) { return B.foe; }
int boss_form(void) { return B.form; }


bool boss_exit_open(void) { return B.state == B_NONE || B.state >= B_OPEN; }

bool boss_beaten(void) { return B.state >= B_AFTER; }

bool boss_cinematic(void) {
	return (B.state >= B_ENTER && B.state <= B_DROP && B.state != B_FIGHT) ||
		B.state == B_UNLOCK || B.state == B_OPEN;
}

bool boss_reward_waiting(void) { return B.state == B_REWARD; }

bool boss_reward_fresh(void) { return B.state == B_REWARD && B.t < REWARD_SEEN; }

bool boss_done(void) { return B.state >= B_OPEN; }

bool boss_idle(void) { return B.state == B_NONE || B.state == B_WAIT || B.state >= B_UNLOCK; }

bool boss_take_checkpoint(void) {
	bool due = B.checkpoint;
	B.checkpoint = false;
	return due;
}

bool boss_take_door(void) {
	bool due = B.door;
	B.door = false;
	return due;
}

void boss_resume(void) {
	/* (a run saved mid-layer: the guardian's flags are in the state; saved
	 * at the arena's door, he stands in it, and the staging begins) */
	if (B.state != B_WAIT) return;
	B.door_taken = entered();
	/* A quit during the pan already owns the pick. Continue beyond the
	 * opening even if the barrier had yet to lift. */
	if (flag_get(LAYER_EXIT_OPEN_FLAG) || flag_get(LAYER_REWARD_TAKEN_FLAG)) {
		flag_set(LAYER_EXIT_OPEN_FLAG);
		to(B_DONE);
	} else if (flag_get(LAYER_REWARD_FLAG)) to(B_REWARD);
	if (B.state != B_WAIT) B.foe = ambush_resume(B.foe);
	boss_stage_gate(B.state != B_DONE);
}

/* The guardian's course in the state's words (director_describe's; tests/
 * scenarios reads them): his version as the layer set it, whether MegaMan
 * has battle data on him, his Guardian Data (hidden while he stands,
 * fresh in the second no A takes it, waiting, taken), where MegaMan met
 * him; the exit pad's line is the layer's (layer_describe.c).
 * Reads alone. */
void boss_describe(FILE *f) {
	if (B.state == B_NONE) return;
	boss_stage_describe(f);
	ambush_describe(f);
	bool taken = B.state >= B_OPEN || flag_get(LAYER_REWARD_TAKEN_FLAG);
	fprintf(f, "version %d\nknown %s\ndata %s\n", B.g.version, guardian_known(B.g.navi) ? "yes" : "no",
		taken ? "taken" : B.state != B_REWARD ? "hidden" : boss_reward_fresh() ? "fresh" : "waiting");
	/* (MegaMan's form as his record keeps it from their last battle: rivals.h) */
	fprintf(f, "guardianform %d\n", rival(B.foe)->form);
	if (B.state == B_FIGHT) fprintf(f, "guardianhp %d\n", B.fought_hp);
	/* (the version he is fought at and the party he is scaled for: a party's the solo's version, issue #754) */
	if (B.state == B_FIGHT && B.fought.nfoes) fprintf(f, "guardianfought version %d party %d\n", B.fought.foes[0].version, B.party);
	/* (where the staging's steps left MegaMan, from his card to the
	 * battle: at his place beside the guardian, or astray: issue #697's
	 * slide left him on the guardian's own spot) */
	if (B.state >= B_ENTER && B.state < B_FIGHT && B.there) {
		bool beside = B.g.stand_face >= 0;
		int dx = bn6_player_x() - (beside ? B.g.stand_x : B.g.x), dy = bn6_player_y() - (beside ? B.g.stand_y : B.g.y);
		int near = beside ? 2 * STAND_NEAR : WALK_NEAR + 8;
		fprintf(f, "met %s\n", dx * dx + dy * dy <= near * near ? "beside" : "astray");
	}
}

bool boss_goal(int *x, int *y, bool *talk) {
	if (B.state == B_NONE || B.state >= B_OPEN) return false;
	for (int i = 0; i < layer.nobj; ++i)
		if (layer.obj[i].type == OBJ_BOSS) {
			*x = (int)layer.obj[i].x;
			*y = (int)layer.obj[i].y;
			*talk = B.state == B_REWARD;
			return true;
		}
	return false;
}
