/* The differential's hooks on both cores (issue #82; docs/devtools/differential.md, The
 * differential): each core's random draws, the battle objects it spawns
 * (every spawner of the first, third and fourth kinds), the sounds it
 * starts, its effects, setAttack, a panel reserved, an object's blink and
 * its sprite set up,
 * each logged with the frame, the caller, the family's own code that led to
 * it and the outermost caller; and the subject's draws replayed from the
 * reference's (rng=replay). BN5's hooks are on the guest's core (per-core
 * hooks, hook.h), BN6's on BN6's: the run's battles have none. Local only,
 * as src/dev/xdiff.c, which writes the events into its traces. */
#ifndef CW_XDIFF_EVENTS_H
#define CW_XDIFF_EVENTS_H

#include <stdbool.h>
#include <stdint.h>

#include "xvirus.h"

/* An event's kind */
enum {
	XD_DRAW = 1,   /* a random number drawn: sub the routine (0 GetRNG, 1 its positive, 2 the second word's, 3 its positive) */
	XD_SPAWN,      /* a battle object spawned: sub its kind (1, 3, 4) */
	XD_SOUND,      /* a sound started (PlaySoundEffect) */
	XD_EFFECT,     /* an effect spawned (the fourth kind's type 0) */
	XD_ATTACK,     /* setAttack: sub its N */
	XD_RESERVE,    /* a panel reserved */
	XD_BLINK,      /* the blink step of an object flashing */
	XD_SPRITE,     /* an object's sprite set up (sprite_load): a its bytes' CRC32 (xdiff_sprite.h), b its list's offset and number */
	XD_MOOD,       /* (BN5's alone) a side's mood raised as a hit lands: a the side, b what it rose by (BN5_MOOD_GAIN); or set
	                * outright, a the side with XD_MOOD_SET (BN5_MOOD_SET, BN5_MOOD_CALM), as BN6's twins set its own */
};
#define XD_MOOD_SET 2

/* A draw's flags */
enum {
	XD_KEPT = 1,       /* the reference's, kept for the subject's replay: ref its number + 1 */
	XD_REPLAYED = 2,   /* the subject's, the reference's draw ref - 1's word written into the RNG word first */
	XD_UNMATCHED = 4,  /* the subject's, with no draw of its key left in the reference's frame: drawn as it is */
	XD_UNMAPPED = 8,   /* the subject's, its caller neither the family's code nor a twin of BN5's: drawn as it is */
	XD_SETUP = 0x10,   /* (a spawn's, a sprite's set-up) made while the battle was set up, before its fight: told only for which
	                      objects set up no sprite since they spawned, compared as nothing else */
};

/* An event, ten words in the trace (src/dev/xdiff.c): kind, sub and flags;
 * the core's frame and the battle's timer before it; the caller (a
 * spawn's: its spawner's), the family's own code that led to it (the
 * innermost return address in a family's moved code, BN6's copy or BN5's
 * own; 0 none), the outermost caller (the outermost return address under
 * the object runner's); the object (a spawn's: the one spawned; a draw's,
 * a sound's, an effect's, setAttack's: the one running; a reservation's and
 * a blink's and a sprite's: its own); a and b (a draw's word before and the word drawn
 * from; a spawn's type and the object running; a sound's song; an effect's
 * id; setAttack's CurAction; a blink's flash timer and 1 where this game
 * hides the object this frame); ref (a draw's: the reference's draw it was
 * replayed from, or kept as, + 1) */
typedef struct {
	uint8_t kind, sub;
	uint16_t flags;
	uint32_t frame, t, caller, family, outer, object, a, b, ref;
} XdEvent;
#define XD_EVENT_WORDS 10

/* A BN6 routine whose body is BN5's: a draw from within it is keyed by the
 * same place in its BN5 twin (BN6's address, BN5's, its bytes), and by the
 * word BN5's draws there take where it is not BN6's (0 the first, 1 the
 * second; -1 the same): BN6's camera shakes from its second word, BN5's
 * from its first */
typedef struct { uint32_t bn6, bn5, len; int word; } XdTwin;

typedef struct XdLog XdLog;

/* A game's routines the hooks are placed on and the places they read (bn5.h, bn6.h; BN4's, bn4.h, its own module's:
 * xdiff_bn4_trace.h's xd4_routines); 0 none (BN4's setAttack, its moods) */
typedef struct {
	uint32_t draw[4], spawn, spawn_end, sound, effect, attack, reserved, blink, sprite;
	uint32_t t1;   /* the first kind's objects, MegaMan first */
	uint32_t runner_ret, running, rng[2];
	uint32_t flash, hides;   /* the flash timer's place in a collision data; its bit 1 as the blink hides an object */
	uint32_t mood_gain, navi, navi_size;   /* the mood raised as a hit lands (0 none: BN6's) and the battle NaviStats it raises */
	uint32_t mood_set, mood_calm;          /* ... and set outright (0 none: BN6's) */
} XdGame;
/* BN4's routines, for a log of game 4 (BN4 Red Sun's battle on the guest core, the reference): given before its
 * xd_log_start */
void xd_log_bn4(const XdGame *g);

/* The log of game 5 (the reference, the guest's core) or 6 (the subject,
 * BN6's), emptied, its hooks placed on its core: NULL where one could not
 * be. The families' code is xvirus_moved's (BN6's copy, BN5's own): the
 * blocks of `fams` (the spec's families: n of them) and of any family that
 * moved a type one of them runs as shared (XV_TYPE_SHARED), every family's
 * where n is 0. BN5's own code in another family's blocks (a routine of its
 * engine that family copied: a helper, an object type's) is its engine's
 * for the spec, as BN6 runs its twin for the spec's family. The Navis' code
 * is a foe's too where `navis` (a foe of the spec's is a moved Navi: their
 * copies hold engine routines BN5 runs for MegaMan too, a Soul's companion,
 * which are no foe's code in a spec without one). */
XdLog *xd_log_start(int game, const XVirusFamily *const *fams, int n, bool navis);
/* A range of code keyed as its game's, beside the families' (`to` its place in BN6's ROM, `from` its game's): a BN4
 * Navi's summon's draw, its shim's, as BN4_SPAWN_ENEMY's (xdiff_bn4.h xd4_summon_draws); false, said on stderr, where
 * the log has no room for it: the log is not to be read then, a block of code unwatched */
bool xd_log_key(XdLog *log, uint32_t from, uint32_t to, uint32_t len);
/* The spec's foes' BN5 ids, for the logs started after: a Navi's code is a foe's where `navis` and its Navi is one of them
 * (another Navi's copy of BN5's engine code is its engine's there) */
#define XD_NAVI_IDS_MAX 8
void xd_log_navis(const int *ids5, int n);
/* Whether `to`, a moved range's copy, is in the code of a BN5 Navi none of the BN5 ids `ids5` (`n` of them, a spec's foes)
 * names: a poke goes to no other Navi's copy (src/dev/xdiff_pokes.c, poke_range) */
bool xd_navi_copy_apart(const int *ids5, int n, uint32_t to);
/* Whether `to`, a moved range's copy, is in a BN5 virus family's code or Team ProtoMan's Souls' (FREE_TEAM_SOULS): a poke of
 * a BN4 spec never goes there, its address BN4's and BN5's blocks at the same numbers as BN4's code (a BN5 family's
 * 0x080D6C90-0x080D6EB0 over BN4's TimeBomb's bomb's, 0x080D6BF8-0x080D6ED4, whose pokes it took: six mutations of the bomb's
 * copy passed unbroken; MagnetSoul's copy of BN5's 0x080EC7DE-0x080EC884 over BN4's spread chips' state, 0x080EC760-0x080EC842:
 * four) */
bool xd_bn5_family_copy(uint32_t to);
/* The chips' units whose moved code is the family's in the logs started after: those BN6's folder `folder` (its `n`
 * chips, as the spec gives them: code << 9 | id) plays */
void xd_log_units(const uint16_t *folder, int n);
/* ... and those that moved a type one of the spec's families `fams` runs as theirs (XV_TYPE_SHARED: the chips' copy, run
 * for the family, its code the family's as a family's that moved a type another shares is) */
void xd_log_shared(const XVirusFamily *const *fams, int n);
/* ... and those holding another track's copy the Souls' code runs (soulcode.h's routes: the types it shares), where the
 * spec runs it (the Souls installed, or a Colonel's side arming the obstacle strike's soldier, xstrike.h) */
void xd_log_routes(void);
/* Whether the trace names BN6's moved range at `to` (its header's, which the comparator reads pointers by): every
 * family's and helper's, a chip unit's where the spec plays it or a family of its shares its copy (xd_log_units,
 * xd_log_shared: another unit's copy of BN5's data, which BN6's own code has a twin of, read as BN5's own in BN5 and BN6's
 * twin's in BN6) */
bool xd_moved_kept(uint32_t to);
/* The subject's draws replayed from the reference's: each keyed by the
 * family's own code that led to it (its BN5 address), else by its caller
 * (a BN6 routine's through its twin), the k-th of its key in a frame the
 * reference's k-th in the same frame by the battle's timer */
void xd_replay(XdLog *subject, const XdLog *reference, const XdTwin *twins, int ntwins);
/* ... every keyed draw (the family's own, those its code led to, and its twins') given the reference's of `lag` fight
 * frames before: BN6's battle runs a fight frame behind BN4's (lag=1, a BN4 spec's; docs/devtools/differential.md, The BN4
 * trace); the engine's per-frame steps have no key */
void xd_replay_lag(XdLog *subject, int lag);
/* ... and the family's draws before the fight is seeded too (a BN4 spec's: Spikey's init draws its moves before its first
 * attack in the opening, 0x080BA46C): the reference's kept as its setup's, in order, and the subject's k-th of a key in its
 * setup given the reference's k-th of that key in its, whatever the frame (docs/devtools/differential.md, The BN4 trace) */
void xd_replay_setup(XdLog *subject, XdLog *reference);
#define XD_SETUP_SKIPS 4   /* (xd_replay_setup_skip) the keys a spec's opening may pair from its end */
/* (with xd_replay_setup) the subject's setup draws of `key` given the reference's from its (n + 1)-th on: the reference's
 * first n of the key left without a twin, the opening's draws paired from its end (legit.json's bn4 opening_draws); false where
 * the log has no room for another key */
bool xd_replay_setup_skip(XdLog *subject, uint32_t key, int n);
/* Before each frame: the core's frame and the battle's timer, events
 * logged (its battle under way), draws kept and replayed (its fight seeded) */
void xd_frame(XdLog *log, uint32_t frame, uint32_t t, bool on, bool seeded);
/* While the battle is set up (before its fight, `on` false): its spawns and
 * sprites' set-ups logged as XD_SETUP (an object that spawned then and set
 * up no sprite holds its slot's last occupant's sprite state) */
void xd_setup(XdLog *log, bool setup);
/* The events since the last call, oldest first: how many (at most max) */
int xd_take(XdLog *log, XdEvent *out, int max);
/* What happened to its draws (the subject's: replayed, unmatched,
 * unmapped) and the events lost to a full log, in that order */
#define XD_COUNTS 4
void xd_counts(const XdLog *log, int out[XD_COUNTS]);

/* (CYBERWORLD_XDRAWS=keep|PATH: tools/xcontrol.py, the control's runs,
 * BN6's against BN6's; src/emu/battle_trace.c) After each frame of the
 * game: from a battle's first
 * frame on, BN6's draws keyed as the replay keys them, the control's code
 * (BN6's own Mettaur) at its own place and its moved copy alike, the
 * engine's by their caller; with keep, kept into the data folder's
 * xdraws.bin, else each replayed from that file of another run (its
 * path); and as its results begin, what became of them on stdout
 * ("xdraws: ..."). The run with the same draws plays the same. */
void xd_control_frame(const char *how);

/* The song a BN6 slot plays a copy of (xsong.h): its number in BN5, -1 for
 * one of BN6's own or a copy of BN4's, which is read by its slot (the BN4
 * differential pairs BN4's sound with it by the routines that play them,
 * tests/xdiff/legit.json's bn4 sounds, and so tells it from BN6's own song
 * of BN4's number): a sound read in BN5's numbers. */
int xd_song_copy(int slot);
/* The slot of BN6's live song table (grown or not: xsong.h) whose header is `header`, -1 none */
int xd_song_slot(uint32_t header);

#endif
