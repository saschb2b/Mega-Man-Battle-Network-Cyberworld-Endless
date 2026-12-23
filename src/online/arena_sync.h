/* The Arena's time sync (issue #128, docs/online/arena/smoothed-delay.md, Smoothed
 * delay): a NetBattle that feels like the player's own presses, the
 * leading game running a little slower for a moment instead of stopping a
 * whole frame now and then.
 *
 * Each game starts its ticks when the other's ready has come, so the one
 * ready last led by up to the link's one way, and at the delay's edge it
 * waited for the other's keys again and again (one frame in eight on the
 * deployed server). The lag of a key (my tick as it comes, less the tick
 * the other game sampled it on) is the two clocks' offset plus the trip;
 * the two games' lags add up to the two round trips through the server,
 * so each game holds its own at its own round trip and a tick: when its
 * lag over the last second is past that, it holds a tick (neither samples
 * nor runs a frame), one at most every ARENA_SYNC_SPREAD ticks, until it is
 * not.
 *
 * Balanced (issue #167, protocol v11): held at its own round trip, the
 * game with the worse link kept the larger lag and saw the deeper
 * rollbacks. Each game now says its lag of the last second to the other
 * once a second (ARENA_HASH's lag note), and the one whose lag is two ticks
 * or more past the other's holds a tick: each hold takes one from its lag
 * and gives one to the other's, so the two meet, the waits split evenly.
 * Before the first note, the old rule: my own round trip and a tick. A hold
 * waits for a tick nobody sees (the Custom screen, my keys unchanged a
 * while, or frames of my pair still owed, which a held tick runs all the
 * same), ARENA_SYNC_LOUD at most, and not at all where I lead by
 * ARENA_SYNC_FAR.
 *
 * His note is of keys I sampled a second and a trip ago: my clock's holds
 * since are not in it yet, so they are reckoned in as it comes. A hold
 * then need not be seen in his next note before another is made (three
 * seconds each, before), and a game whose other's machine is slow holds as
 * often as that takes instead of running into his missing keys.
 *
 * The lag of a second's keys is the one a third of them came with or
 * sooner. The least of them, before, was a hitch's: the game that stands
 * still for a moment has the other's keys pile up, and takes a few of them
 * with no lag at all, so the other game held its clock for a lead it did
 * not have. ROM-free: tests/test_arena.c. */
#ifndef CW_ARENA_SYNC_H
#define CW_ARENA_SYNC_H

#include <stdbool.h>
#include <stdint.h>

#define ARENA_SYNC_WINDOW 60   /* the peer's frames a lead is judged by: a second's */
#define ARENA_SYNC_JUDGED 30   /* ... once half a second's have come */
#define ARENA_SYNC_SPREAD 20   /* ticks at least between two held: the game at most 5% slower */
#define ARENA_SYNC_PINGS  8    /* round trips kept for the delay asked for */
#define ARENA_SYNC_PING_MS 2000 /* (the transport's ping, one each) */
#define ARENA_SYNC_EVEN   2    /* my lag past the other's by this much: I lead, and hold */
#define ARENA_SYNC_FAR    4    /* ... by this much: at once, seen or not */
#define ARENA_SYNC_LOUD   120  /* ticks a hold waits for a quiet one at most */
#define ARENA_SYNC_NOTE   60   /* ticks between my lag notes to the other */
#define ARENA_SYNC_RECENT 256  /* ticks back my clock's holds are remembered: past the second and the two trips a note is old */

typedef struct {
	int16_t lag[ARENA_SYNC_WINDOW];   /* ticks, by my clock as it is now */
	unsigned n, at;
	uint32_t rtt_ms;                  /* my least round trip to the server seen, 0 none */
	unsigned since;                   /* ticks since the last held */
	uint32_t held;                    /* ticks held in all */
	int16_t peer_lag;                 /* the other's lag, as he last said it, and my clock's holds since */
	bool peer_known;                  /* ... once he has */
	unsigned due;                     /* ticks a hold has waited for a quiet one */
	uint32_t now;                     /* ticks begun */
	bool later[ARENA_SYNC_RECENT];    /* by tick: my keys a tick later from there on */
} ArenaSync;

void arena_sync_init(ArenaSync *s);
/* my round trip to the server, as the transport measures it (the least is kept) */
void arena_sync_rtt(ArenaSync *s, uint32_t ms);
/* a key of the other player's come, `lag` ticks after the tick it was sampled on, by my clock */
void arena_sync_arrived(ArenaSync *s, int32_t lag);
/* the lag the game holds itself at: ticks of its least round trip, and one
 * for the tick a key waits to be taken */
unsigned arena_sync_target(const ArenaSync *s);
/* how far I lead, in ticks of lag: ARENA_SYNC_EVEN and I hold; false while it cannot be told */
bool arena_sync_lead(const ArenaSync *s, int *lead);
/* a tick begun: true where it is held (my clock waits a tick); `quiet`
 * where a hold now would not be seen, `behind` the frames of my pair still
 * owed: a held tick runs them all the same, so it holds then as long as I
 * lead, or as long as nobody can tell */
bool arena_sync_hold(ArenaSync *s, bool quiet, unsigned behind);
/* the other game's lag, as his note says it (protocol v11) */
void arena_sync_peer(ArenaSync *s, int lag);
/* my lag over the last second, for my note to him: false before half a second's keys have come */
bool arena_sync_lag(const ArenaSync *s, int *lag);
/* my clock held a tick for another reason: the lags seen a tick less by
 * it, and the other's of mine a tick more */
void arena_sync_shift(ArenaSync *s);
/* my keys a frame later from this tick on (a frame of my own delay given
 * back, arena_pace.h): the other's next notes do not know it yet */
void arena_sync_later(ArenaSync *s);

/* The round trips the transport measured in the Square, for the delay the
 * server picks (ARENA's latency field, unchanged on the wire): kept one a
 * ping, said as their mean and twice their spread, so that a link that
 * jitters asks for the delay it needs */
typedef struct {
	uint16_t ms[ARENA_SYNC_PINGS];
	unsigned n, at;
	uint32_t last;   /* when the last was kept (SDL_GetTicks), 0 never */
} ArenaPings;

void arena_pings_note(ArenaPings *p, uint32_t rtt_ms, uint32_t now_ms);
uint32_t arena_pings_latency(const ArenaPings *p);

/* The rollback window (issue #128, docs/online/arena/rollback/overview.md): the
 * frames a tick can run again after one snapshot loaded, and the new one,
 * each saved, within three quarters of a 60th of a second (a quarter kept
 * for the drawing, the picture's present and the system), from a battle
 * frame of the pair's mean cost here and a tenth more; ARENA_WINDOW_MOST
 * at most. The way in's frames, BN6's menus, cost less: a battle's is
 * taken as ARENA_MENUS_TO_BATTLE of theirs (measured: 0.65 ms and 1.0
 * here, docs/online/arena/) */
#define ARENA_WINDOW_MOST  10   /* frames rolled back at most: past them a guess shows too long */
#define ARENA_WINDOW_FIRST 4    /* ... where no frame was measured here yet */
#define ARENA_MENUS_TO_BATTLE 1.6
unsigned arena_window_for(double frame_ms);
/* ... and in need: a key later than the window covers is still put right,
 * not waited for, as far back as ARENA_REACH_MOST frames past it, where
 * running them again takes a tick and a half at most (the picture a
 * moment late, the frames caught up); the window itself at least */
#define ARENA_REACH_MOST 5
unsigned arena_reach_for(double frame_ms, unsigned window);
/* The latency a game says in its challenge or Yes (ARENA's, protocol v8):
 * its round trip with its jitter, less what its rollback window covers but
 * a frame, the tick a key waits to be taken (a game with no window says a
 * frame more for it). The server's delay is the lockstep's frame and the
 * longer of the two said (arena.py's delay_for): 1 where both windows
 * cover the trip (issue #167; 2 before, the server adding that tick) */
uint32_t arena_ask_ms(uint32_t latency_ms, unsigned window);

#endif
