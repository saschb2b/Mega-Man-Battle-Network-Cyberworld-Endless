/* The Arena's pace (docs/online/arena/late-keys.md): what a tick of a
 * NetBattle does with my clock and with my keys' delay, so that a key of
 * the other player's that comes late costs the game that waits a frame,
 * and the other one nothing.
 *
 * A late key was contagious before. The game that waited held its clock
 * the tick after and sampled no key, so its own keys came late to the
 * other game, which waited in turn: over a Wi-Fi that drops out for 40 ms
 * every few seconds two games froze some 25 frames a minute each, and
 * over a link that loses packets on the WebSocket alone six in a second.
 * Now a wait stays where it is:
 *
 * - My keys go on through it, each tick's to its own frame, and the pair's
 *   frames owed are caught up two a tick once the keys are there. Only a
 *   game that leads (arena_sync.h) gives its clock a tick, where a held
 *   tick is not seen, and one that waits for ARENA_PACE_BEHIND frames,
 *   whose other is gone for a moment: both stand still then.
 * - Past the window it asked with, a game goes on guessing for some frames
 *   more in need (arena_reach_for).
 * - Where his keys come short again and again, it asks the other for a
 *   frame more of delay on them, ARENA_LEND_MOST at most, and gives it
 *   back once half a minute went well. The other's hands wait that frame,
 *   evenly, instead of both pictures sticking. A game before it knows no
 *   such ask and lends none.
 *
 * ROM-free: tests/test_arena.c, and measured over modelled links there. */
#ifndef CW_ARENA_PACE_H
#define CW_ARENA_PACE_H

#include <stdbool.h>
#include <stdint.h>

#include "arena_input.h"
#include "arena_link.h"
#include "arena_sync.h"

#define ARENA_PACE_BEHIND 12     /* frames the pair may wait behind my clock, a fifth of a second to catch up: past them my clock waits too */
#define ARENA_LEND_MOST   5      /* frames of delay one game lends the other */
#define ARENA_LEND_CALM   1800   /* ticks without a key at the window's edge before one is given back */
#define ARENA_LEND_APART  90     /* ticks at least between two asks for more: the last one's frame come and judged */

typedef struct {
	ArenaSync sync;
	uint32_t tick;            /* my clock: the ticks my keys were sampled on */
	unsigned window, reach;   /* the frames that may run on a guess: as a matter of course, and in need */
	unsigned own, peer_own;   /* my keys' delay now, and START's of his */
	unsigned lent, wanted;    /* the frames of mine lent him, and those he asks for */
	unsigned asked;           /* the frames I ask of him */
	bool lends, said;         /* the link carries asks; my last one is on its way */
	double debt;              /* how short his keys came of late: a frame waited 1, a key past the window a quarter */
	uint32_t calm;            /* ticks since one last came at the window's edge */
	uint32_t apart;           /* ticks since I last asked for more */
	uint32_t ticks;           /* the battle's, for the notes' time */
	uint32_t owed;            /* the ticks in a row my pair has run behind my clock */
	uint32_t stalls, waited;  /* the ticks a frame due had to wait, and those in a row up to now */
} ArenaPace;

/* the battle's first tick to come: my own delay and his as START said
 * them, the window and what it reaches to in need */
void arena_pace_init(ArenaPace *p, const ArenaLink *link, unsigned own, unsigned window, unsigned reach);
/* a tick begun: the link's notes taken and said, once a second */
void arena_pace_notes(ArenaPace *p, ArenaLink *link);
/* ... and the frames this tick's keys are for, from *frame on: one; none
 * where my clock is held or a frame of delay goes back; two where one more
 * is lent. `next` is the pair's next frame, `quiet` a tick whose hold
 * nobody sees, `idle` the ticks my keys have not changed */
unsigned arena_pace_keys(ArenaPace *p, uint32_t next, bool quiet, uint32_t idle, uint32_t *frame);
/* the other player's keys for `frame` came */
void arena_pace_came(ArenaPace *p, uint32_t frame);
/* the keys in and any rollback done: true where the frame due has to wait
 * for his keys (a stall, counted), once a tick */
bool arena_pace_stalls(ArenaPace *p, const ArenaInput *in);
/* a frame of the pair is due and may run */
bool arena_pace_due(const ArenaPace *p, const ArenaInput *in);

#endif
