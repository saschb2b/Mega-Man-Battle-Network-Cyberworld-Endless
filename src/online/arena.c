/* The Arena's local engine (arena.h).
 *
 * A key sampled at tick t is frame t + D's (D the link's delay); the
 * first D frames are released keys on both sides, on every client. Frame
 * N of the pair is due at tick N and needs both players' keys for N and
 * the frame after it (arena_input.h), each core taking those of its own
 * frame clock. With a rollback window W (issue #128, docs/online/arena/rollback/overview.md,
 * Rollback) frame N runs at its tick with up to W frames on a guess: the
 * other player's keys not yet come are his last held, the pair's snapshot
 * kept before each frame that ran on one, and a key that comes otherwise
 * than guessed loads the snapshot before the first frame that read it and
 * runs the frames again, unheard, to where they were. Whatever a frame
 * left (its hash, the battle's end) is taken up only once both players'
 * keys for it are known: every client and spectator agrees on those. W 0
 * is the delay alone: a frame runs once its keys have all come.
 *
 * A frame due that may not run yet is a stall; the frames behind are
 * caught up CATCH_UP a tick. A stall moves my clock: the tick after it
 * samples nothing and runs the frame that waited, so a wait shows one
 * frame twice and never skips one; and the game that leads holds a tick
 * now and then, spread out, until it no longer does (arena_sync.h): a
 * stall is then a game truly fallen behind.
 *
 * Each player's own delay (protocol v31, issue #180): my keys go to frame
 * t + own (the link's, at most D), the other's come from t + his; a frame
 * below D stays released on every stream. At own 0 my frame t runs at the
 * tick I sampled its keys, and my key for the frame after it, which its
 * second core takes (arena_input.h), is guessed as mine held, put right
 * at the next tick like any guess: a frame of my presses sooner, the other
 * game's window covering it. */
#include "arena.h"

#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <SDL.h>

#include <mgba/core/core.h>

#include "arena_boot.h"
#include "arena_looks.h"
#include "arena_pair.h"
#include "arena_roll.h"
#include "arena_seats.h"
#include "arena_sync.h"
#include "arena_window.h"
#include "arena_wire.h"
#include "bn6.h"
#include "emu.h"
#include "stands_report.h"

#define CATCH_UP 2       /* frames of the pair a tick may run */
/* frames my keys may run past the pair's next one: past it a tick samples
 * none and waits, so the other game held still (its app sent to the
 * background, its window dragged) stalls the battle rather than filling
 * the ring (ARENA_RING) and stopping it four seconds on */
#define LEAD     (ARENA_RING / 2)
#define PENDING  8       /* my hashes waiting for the peer's */
#define SETTLE   300     /* frames of the battle after which the clocks have settled (arena_sync.h): its uneven ticks counted apart */
#define LOG      64      /* frames whose outcome waits to be taken up: past the largest window and a tick's catch-up */

typedef struct { uint32_t frame; uint64_t hash; } Hashed;

/* what a frame of the pair left, read as it ran (and again where it ran again) */
typedef struct {
	uint64_t hash;      /* the pair's, at every ARENA_HASH_EVERY-th frame */
	bool fight, gone;   /* my core's battle under way; both cores' gone, back at the Comm menu */
	uint8_t result[2];  /* mine and the other's (BN6_BATTLE_RESULT) */
	ArenaReading reading;   /* both MegaMen as the cable's first core has them */
	uint64_t sound;         /* the sound ring's mark before it (emu_audio_mark): a rollback's sound goes back to it */
} Ran;

/* the two MegaMen a pair was made with, side by side as their bytes
 * (arena_loadout_pack, the carried HP among them): a kept pair is gone
 * into again only for the same two on the same sides, in the same looks
 * (their palettes in its cores' ROM copies, arena_looks.h) */
typedef struct { uint8_t bytes[2][ONLINE_ARENA_LOADOUT_MAX]; size_t n[2]; uint64_t looks; } ArenaKey;

struct ArenaKept {
	ArenaPair *pair;
	ArenaPairSnap *snap;   /* the pair as the last bout began, before its seed */
	ArenaKey key;
};

struct Arena {
	ArenaStage stage;
	ArenaLink *link;
	ArenaBoot *boot;
	ArenaPair *pair;
	ArenaPairSnap *kept;       /* the pair where the bout's seed went in (arena_keep) */
	ArenaKey key;
	bool from_kept;            /* the way in from a kept pair */
	ArenaInput input;
	ArenaSync sync;
	uint32_t tick, stalls, hashes;
	uint32_t ticks, uneven;    /* the battle's ticks, and those that ran no frame or more than one */
	uint32_t settled;          /* ... of them, once the clocks have settled (past SETTLE frames) */
	bool owed;                 /* a stall last tick: this one holds my clock and runs the frame that waited */
	uint16_t last_keys;        /* my keys the tick before ... */
	uint32_t idle;             /* ... the same for this many ticks: a hold then is not seen (arena_sync.h) */
	int roll_window;           /* --dev arena's rollback tried (arena_roll.h): its frames; 0 the game's hash said alone; -1 none */
	ArenaRoll *roll;
	unsigned players;          /* arena_players: the streams asked for (0 two) */
	ArenaStream stream;        /* arena_stream: my seat's stream made from my keys (a 2v2's partner's), NULL my keys */
	void *stream_context;
	int show;                  /* arena_show: the GBA whose picture is drawn and shown, -1 mine */
	int window_asked;          /* arena_window: the rollback window set, -1 this system's own */
	unsigned window;           /* frames that may run on a guess: 0 the delay alone */
	unsigned own;              /* my keys' delay (the link's own, v31): 1 at least without a window, which guesses my next */
	ArenaPairSnap *snap[ARENA_WINDOW_MOST];   /* the pair before each frame that ran on a guess, by frame % window */
	Ran ran[LOG];              /* by frame % LOG */
	uint32_t done;             /* the frames taken up: their keys all known, their hashes sent, the end looked for */
	uint32_t rollbacks, again, deepest;   /* the rollbacks, the frames they ran again, the most at once */
	double cost, worst;        /* the pair's frames timed, ms */
	uint32_t costed;
	double tick_worst;         /* a tick of the battle's longest, ms */
	uint32_t late;             /* ticks longer than a 60th of a second */
	Hashed pending[PENDING];
	unsigned npending;
	ArenaReading reading;      /* the last settled frame's, for the stands' report */
	bool read;                 /* ... once one is */
	uint32_t waited;           /* the ticks stalled in a row, up to this one */
	uint32_t shaken;           /* the tick of the last rollback or stall, 0 none */
	ArenaReport tally;         /* both sides' HP and chips used, from the settled frames (stands_report.h) */
	ReportSeen seen;
	uint32_t fought_frames;    /* the settled frames of BN6's fight */
	bool fought, apart;
	unsigned result;
	char error[160];
};

/* the GBA whose picture is drawn and shown: mine, or the one arena_show names */
static unsigned shown(const Arena *a) { return a->show >= 0 ? (unsigned)a->show & 1u : a->link->side; }

static ArenaStage fail(Arena *a, const char *why) {
	snprintf(a->error, sizeof a->error, "%s", why);
	printf("arena: stopped at frame %" PRIu32 ": %s\n", a->input.next, a->error);
	return a->stage = ARENA_FAILED;
}

static void key_of(const OnlineLoadout *loadout[2], ArenaKey *key) {
	memset(key, 0, sizeof *key);
	for (unsigned side = 0; side < 2; ++side)
		key->n[side] = arena_loadout_pack(loadout ? loadout[side] : NULL, key->bytes[side], sizeof key->bytes[side]);
	key->looks = arena_looks_hash(1);
}

static bool same_key(const ArenaKey *x, const ArenaKey *y) {
	if (x->looks != y->looks) return false;
	for (unsigned side = 0; side < 2; ++side)
		if (!x->n[side] || x->n[side] != y->n[side] || memcmp(x->bytes[side], y->bytes[side], x->n[side])) return false;
	return true;
}

Arena *arena_new_bout(const uint8_t *rom, size_t size, const OnlineLoadout *loadout[2], ArenaLink *link, uint32_t seed, ArenaKept *kept) {
	Arena *a = calloc(1, sizeof *a);
	if (!a) { arena_kept_free(kept); return NULL; }
	a->link = link;
	a->roll_window = -1;
	a->window_asked = -1;
	a->show = -1;
	key_of(loadout, &a->key);
	/* (two a side: always the whole way in, whose state each partner's NaviCust is compiled over, arena_seats_compile; over
	 * the network a 2v2 keeps no pair, square_arena.c) */
	a->from_kept = kept && same_key(&kept->key, &a->key) && !arena_seats_on();
	if (kept && !a->from_kept) printf("arena: the last bout's pair kept, but for other MegaMen, sides or two a side: the whole way in\n");
	if (a->from_kept) {
		a->boot = arena_boot_again(loadout, kept->pair, kept->snap);
		kept->pair = NULL;
		kept->snap = NULL;
		arena_kept_free(kept);
	} else {
		/* (its memory given back before the whole way in's) */
		arena_kept_free(kept);
		a->boot = arena_boot_new(rom, size, loadout);
	}
	if (!a->boot) { free(a); return NULL; }
	arena_boot_seed(a->boot, seed);
	arena_boot_keep(a->boot);
	if (arena_boot_stage(a->boot) == ARENA_BOOT_FAILED) fail(a, arena_boot_error(a->boot));
	else if (a->from_kept) printf("arena: the way in again from the last bout's pair, seed %08x\n", (unsigned)seed);
	return a;
}

void arena_free(Arena *a) {
	if (!a) return;
	arena_boot_free(a->boot);
	arena_roll_free(a->roll);
	for (unsigned i = 0; i < ARENA_WINDOW_MOST; ++i) arena_pair_snap_free(a->snap[i]);
	arena_pair_snap_free(a->kept);
	arena_pair_close(a->pair);
	if (a->link && a->link->close) a->link->close(a->link);
	free(a);
}

ArenaKept *arena_keep(Arena *a) {
	if (!a || !a->pair || !a->kept) return NULL;
	ArenaKept *k = malloc(sizeof *k);
	if (!k) return NULL;
	k->pair = a->pair;
	k->snap = a->kept;
	k->key = a->key;
	a->pair = NULL;
	a->kept = NULL;
	return k;
}

void arena_kept_free(ArenaKept *k) {
	if (!k) return;
	arena_pair_close(k->pair);
	arena_pair_snap_free(k->snap);
	free(k);
}

bool arena_again(const Arena *a) { return a->from_kept; }

/* the window this battle rolls back: --dev arena's rollback tried has its
 * own; one set (arena_window); else what a frame of the pair costs here,
 * as the way in timed it; a snapshot made for each of its frames */
static bool open_window(Arena *a) {
	double ms = arena_boot_frame_ms(a->boot, false);
	if (a->roll) a->window = 0;
	else if (a->window_asked >= 0) a->window = (unsigned)a->window_asked < ARENA_WINDOW_MOST ? (unsigned)a->window_asked : ARENA_WINDOW_MOST;
	else a->window = arena_window_for(ms * ARENA_MENUS_TO_BATTLE);
	for (unsigned i = 0; i < a->window; ++i)
		if (!(a->snap[i] = arena_pair_snap_new(a->pair))) return false;
	printf("arena: a frame of the pair %.2f ms here (the worst %.2f): rolling back %u frames at most\n", ms,
		arena_boot_frame_ms(a->boot, true), a->window);
	return true;
}

ArenaStage arena_connect(Arena *a, unsigned frames) {
	if (a->stage != ARENA_CONNECTING) return a->stage;
	ArenaBootStage s = arena_boot_run(a->boot, frames);
	if (s == ARENA_BOOT_FAILED) return fail(a, arena_boot_error(a->boot));
	if (s != ARENA_BOOT_READY) return a->stage;
	a->pair = arena_boot_take(a->boot);
	a->kept = arena_boot_take_kept(a->boot);
	arena_pair_draw(a->pair, 1u << shown(a));   /* (my GBA's picture alone: the one shown) */
	printf("arena: both cores at the Custom screen after %u frames, %u cable transfers; delay %u frames\n",
		arena_boot_done(a->boot), arena_pair_transfers(a->pair), a->link->delay);
	/* (the first hand of each, which the bout's seed shuffled) */
	for (unsigned side = 0; side < 2; ++side) {
		struct mCore *c = arena_pair_core(a->pair, side);
		unsigned hand[5];
		for (unsigned k = 0; k < 5; ++k) hand[k] = (unsigned)c->rawRead16(c, BN6_BATTLE_DECK + 2u * k, -1);
		printf("arena: side %u's GBA deals %04x %04x %04x %04x %04x\n", side, hand[0], hand[1], hand[2], hand[3], hand[4]);
	}
	for (unsigned side = 0; side < 2; ++side) {
		struct mCore *c = arena_pair_core(a->pair, side);
		uint32_t folder = c->rawRead32(c, BN6_TOOLKIT + BN6_TOOLKIT_CHIPS, -1);
		printf("arena: side %u: HP %u, the folder's first chips %04x %04x %04x\n", side, c->rawRead16(c, BN6_NAVI_MAX_HP, -1),
			c->rawRead16(c, folder, -1), c->rawRead16(c, folder + 2, -1), c->rawRead16(c, folder + 4, -1));
	}
	arena_input_init(&a->input, a->link->delay);
	if (a->players > 2 && a->link->poll_player) arena_input_players(&a->input, a->players);
	arena_sync_init(&a->sync);
	if (a->roll_window > 0 && !(a->roll = arena_roll_new(a->pair, (unsigned)a->roll_window))) return fail(a, "no room for the rollback's snapshots");
	bool room = open_window(a);
	a->own = a->link->own < a->input.delay ? a->link->own : a->input.delay;
	if (!a->own && !a->window) a->own = 1;
	if (a->own != a->input.delay || a->link->peer_own != a->input.delay)
		printf("arena: my keys' own delay %u frames, the other's %u (the battle's %u)\n", a->own, a->link->peer_own, a->input.delay);
	arena_boot_free(a->boot);
	a->boot = NULL;
	if (!room) return fail(a, "no room for the rollback's snapshots");
	return a->stage = ARENA_BATTLE;
}

static struct mCore *core(const Arena *a, unsigned side) { return a->pair ? arena_pair_core(a->pair, side) : NULL; }

/* the core back at the PET's Comm menu, where a NetBattle returns */
static bool at_comm(struct mCore *c) {
	uint32_t main = c->rawRead32(c, BN6_TOOLKIT, -1), menu = c->rawRead32(c, BN6_TOOLKIT + BN6_TOOLKIT_SUBMENU, -1);
	return c->rawRead8(c, main, -1) == BN6_MODE_SUBMENU && c->rawRead8(c, menu, -1) == BN6_SUBMENU_COMM;
}

/* the peer's keys as they come, each its stream's next; and the
 * others' where they play (arena_players: the partners', and in a 2v2
 * over the network every seat's but mine and the peer's) */
static bool take_peer(Arena *a) {
	ArenaLink *l = a->link;
	unsigned peer = l->side ^ 1, mine = arena_link_seat(l);
	uint16_t keys;
	while (l->poll(l, a->input.known[peer], &keys)) {
		/* (its lag: my tick now, less the tick the other game sampled it on, by his own delay) */
		arena_sync_arrived(&a->sync, (int32_t)(a->tick - 1) - ((int32_t)a->input.known[peer] - (int32_t)l->peer_own));
		if (arena_input_put(&a->input, peer, a->input.known[peer], keys) != ARENA_PUT_OK) return false;
	}
	for (unsigned p = 0; p < a->input.players; ++p) {
		if (p == peer || p == mine) continue;
		while (l->poll_player(l, p, a->input.known[p], &keys))
			if (arena_input_put(&a->input, p, a->input.known[p], keys) != ARENA_PUT_OK) return false;
	}
	return true;
}

/* a core whose NetBattle is decided and gone, back at the PET's Comm menu
 * (which it reads through the battle too: the result byte, 0 until the
 * battle is decided, and the battle's mode say when it has ended) */
static bool battle_gone(struct mCore *c) {
	return c->rawRead8(c, BN6_BATTLE_RESULT, -1) && c->rawRead8(c, BN6_BATTLE_MODE, -1) == BN6_BATTLE_GONE && at_comm(c);
}

/* both MegaMen as core `c` has them (each side's player object, BN6_BATTLE_PLAYERS) */
static void read_sides(struct mCore *c, ArenaReading *out) {
	memset(out, 0, sizeof *out);
	for (unsigned side = 0; side < 2; ++side) {
		uint32_t o = c->rawRead32(c, BN6_BATTLE_PLAYERS + side * BN6_BATTLE_PLAYER_STEP, -1);
		if (o < BN6_EWRAM || o >= BN6_EWRAM_END - BN6_T1_SIZE) continue;
		out->seen[side] = true;
		out->hp[side] = (uint16_t)c->rawRead16(c, o + BN6_T1_HP, -1);
		out->max_hp[side] = (uint16_t)c->rawRead16(c, o + BN6_T1_MAX_HP, -1);
		out->action[side] = (uint8_t)c->rawRead8(c, o + BN6_T1_ACTION, -1);
		out->chip[side] = (uint16_t)c->rawRead16(c, o + BN6_T1_CHIP, -1);
		/* (a 2v2's partner beside him, where his object stands) */
		uint32_t p = c->rawRead32(c, BN6_BATTLE_PLAYERS + side * BN6_BATTLE_PLAYER_STEP + BN6_SIDE_PARTNER, -1);
		if (p < BN6_EWRAM || p >= BN6_EWRAM_END - BN6_T1_SIZE) continue;
		out->partner_hp[side] = (uint16_t)c->rawRead16(c, p + BN6_T1_HP, -1);
		out->partner_max[side] = (uint16_t)c->rawRead16(c, p + BN6_T1_MAX_HP, -1);
	}
}

/* what frame `frame` left, noted as it ran */
static void note(Arena *a, uint32_t frame) {
	Ran *r = &a->ran[frame % LOG];
	struct mCore *mine = arena_pair_core(a->pair, a->link->side), *theirs = arena_pair_core(a->pair, a->link->side ^ 1);
	r->fight = mine->rawRead8(mine, BN6_BATTLE_PHASE, -1) == BN6_PHASE_FIGHT;
	r->gone = battle_gone(mine) && battle_gone(theirs);
	r->result[0] = mine->rawRead8(mine, BN6_BATTLE_RESULT, -1);
	r->result[1] = theirs->rawRead8(theirs, BN6_BATTLE_RESULT, -1);
	r->hash = (frame + 1) % ARENA_HASH_EVERY == 0 ? arena_pair_hash(a->pair) : 0;
	read_sides(arena_pair_core(a->pair, 0), &r->reading);
}

/* the pair's next frame: its snapshot kept where it runs on a guess, its
 * keys taken (the other's not yet come guessed), what it left noted */
static bool run_frame(Arena *a) {
	uint32_t frame = a->input.next;
	if (a->window && frame >= arena_input_settled(&a->input) && !arena_pair_save(a->pair, a->snap[frame % a->window])) return false;
	uint16_t keys[ARENA_LOOKAHEAD][ARENA_PLAYERS];
	if (!arena_input_take(&a->input, a->window, keys)) return false;
	if (a->roll) arena_roll_before(a->roll, frame, (const uint16_t (*)[ARENA_PLAYERS])keys);
	uint64_t sound = emu_audio_mark();
	uint64_t t = SDL_GetPerformanceCounter();
	if (!arena_pair_step_all(a->pair, (const uint16_t (*)[ARENA_PLAYERS])keys)) return false;
	double ms = (double)(SDL_GetPerformanceCounter() - t) * 1000.0 / (double)SDL_GetPerformanceFrequency();
	a->cost += ms;
	if (ms > a->worst) a->worst = ms;
	++a->costed;
	if (a->roll && !arena_roll_after(a->roll, frame)) return false;
	note(a, frame);
	/* (my GBA's sound a frame at a time, each frame's place in the ring kept) */
	arena_pair_sound(a->pair, a->link->side);
	a->ran[frame % LOG].sound = sound;
	return true;
}

/* a key come otherwise than guessed: the pair back before the first frame
 * that read it, and the frames since run again with what is known now,
 * their sound in place of the guess's where it is not yet heard (issue
 * #167: unheard before, the other's attacks losing their starts); false
 * where the pair could not be (a snapshot or the cable) */
static bool roll_back(Arena *a) {
	uint32_t from = arena_input_wrong(&a->input), until = a->input.next;
	if (from == ARENA_NO_FRAME) return true;
	arena_input_rewind(&a->input, from);
	if (from >= until) return true;
	if (!a->window || from < a->done || !arena_pair_load(a->pair, a->snap[from % a->window])) return false;
	/* (the guess's sound from the first frame run again: what is not yet
	 * heard cut, and what was heard skipped in the sound run again) */
	arena_pair_mute(a->pair);
	emu_audio_rewind(a->ran[from % LOG].sound);
	while (a->input.next < until) {
		/* (no picture but the last frame's, the one shown) */
		arena_pair_draw(a->pair, a->input.next + 1 == until ? 1u << shown(a) : 0);
		if (!run_frame(a)) return false;
	}
	a->shaken = a->ticks;
	++a->rollbacks;
	a->again += until - from;
	if (until - from > a->deepest) a->deepest = until - from;
	return true;
}

/* my hash for a frame settled, and the peer's for the ones before */
static void hash_out(Arena *a, uint32_t frame, uint64_t h) {
	a->link->send_hash(a->link, frame, h);
	if (a->npending == PENDING) {   /* (the oldest given up: a peer that sends none is not a difference) */
		memmove(a->pending, a->pending + 1, sizeof a->pending - sizeof *a->pending);
		--a->npending;
	}
	a->pending[a->npending++] = (Hashed){ frame, h };
	/* (and the ticks waited on keys so far, of the battle's: a stall's when in the log, issue #1033) */
	printf("arena: frame %" PRIu32 " hash %016" PRIx64 " (stalls %" PRIu32 " in %" PRIu32 " ticks)\n", frame, h, a->stalls, a->ticks);
	/* (--dev arena's rollback tried compares these: the game's state, without the sound's fields) */
	if (a->roll_window >= 0) printf("arena: frame %" PRIu32 " the game's hash %016" PRIx64 "\n", frame, h);
}

static void hashes_in(Arena *a) {
	for (unsigned i = 0; i < a->npending && a->stage == ARENA_BATTLE;) {
		uint64_t theirs;
		if (!a->link->poll_hash(a->link, a->pending[i].frame, &theirs)) { ++i; continue; }
		if (theirs != a->pending[i].hash) {
			char why[96];
			snprintf(why, sizeof why, "the two games went apart by frame %" PRIu32, a->pending[i].frame);
			a->apart = true;
			fail(a, why);
			return;
		}
		++a->hashes;
		memmove(a->pending + i, a->pending + i + 1, (a->npending - i - 1) * sizeof *a->pending);
		--a->npending;
	}
}

/* the battle seen under way, then both games out of it: over */
static void over(Arena *a, uint32_t frame, const Ran *r) {
	a->result = r->result[0];
	printf("arena: over at frame %" PRIu32 ": result %u and the other's %u (1 won, 2 lost), %" PRIu32 " ticks stalled, %" PRIu32
		" held, %" PRIu32 " of %" PRIu32 " uneven (%" PRIu32 " after frame %u), %" PRIu32 " hashes agreed, %u cable transfers\n",
		frame, a->result, r->result[1], a->stalls, a->sync.held, a->uneven, a->ticks, a->settled, SETTLE, a->hashes,
		arena_pair_transfers(a->pair));
	arena_looks_probe_report();
	printf("arena: window %u, delay %u (my own %u, the other's %u): %" PRIu32 " rollbacks, %" PRIu32 " frames run again, %" PRIu32
		" the most at once; a frame of the pair %.2f ms (the worst %.2f), a tick at worst %.2f ms, %" PRIu32 " past a 60th\n",
		a->window, a->input.delay, a->own, a->link->peer_own, a->rollbacks, a->again,
		a->deepest, a->costed ? a->cost / a->costed : 0, a->worst, a->tick_worst, a->late);
	int lag = 0;
	arena_sync_least(&a->sync, &lag);
	printf("arena: the other's keys' least lag %d ticks, his of mine %d as he last said it%s\n", lag, a->sync.peer_lag,
		a->sync.peer_known ? "" : " (none said)");
	arena_roll_say(a->roll);
	/* (what a frame costs here, kept for the window the next challenge asks by) */
	if (a->costed) arena_window_keep(a->cost / a->costed);
	a->stage = ARENA_OVER;
}

/* the frames whose keys are all known, taken up in order: their hashes
 * sent, the battle's end looked for; then the peer's hashes compared */
static void settle(Arena *a) {
	uint32_t until = arena_input_settled(&a->input);
	if (until > a->input.next) until = a->input.next;
	for (; a->done < until && a->stage == ARENA_BATTLE; ++a->done) {
		const Ran *r = &a->ran[a->done % LOG];
		a->reading = r->reading;
		a->read = true;
		if ((a->done + 1) % ARENA_HASH_EVERY == 0) hash_out(a, a->done, r->hash);
		if (r->fight) { a->fought = true; ++a->fought_frames; }
		for (unsigned side = 0; side < 2; ++side)
			if (r->reading.seen[side])
				stands_report_side(&a->tally, &a->seen, side, r->reading.hp[side], r->reading.max_hp[side], r->reading.action[side],
					r->reading.chip[side]);
		if (a->fought && r->gone) over(a, a->done + 1, r);
	}
	hashes_in(a);
}

/* the time sync's notes: mine to the other once a second, his taken
 * (protocol v11; a link without them, the local one, keeps the old rule) */
static void lag_notes(Arena *a) {
	ArenaLink *l = a->link;
	int lag;
	if (l->poll_lag && l->poll_lag(l, &lag)) arena_sync_peer(&a->sync, lag);
	if (l->send_lag && a->ticks % ARENA_SYNC_NOTE == 0 && arena_sync_least(&a->sync, &lag)) l->send_lag(l, lag);
}

/* a hold now would not be seen: my GBA on the Custom screen, or my keys
 * unchanged half a second (issue #167) */
#define IDLE_TICKS 30
static bool quiet(const Arena *a) {
	return a->idle >= IDLE_TICKS || arena_phase(a, a->link->side) == BN6_PHASE_CUSTOM;
}

/* my clock held this tick, nothing sampled: after a stall, or the leading game's */
static bool hold(Arena *a) {
	bool held = a->owed;
	if (held) arena_sync_shift(&a->sync);
	else if ((held = arena_sync_hold(&a->sync, quiet(a))))
		printf("arena: a tick held at frame %" PRIu32 " (%s), the other's keys' lag past %s %d\n", a->input.next,
			quiet(a) ? "quiet" : "a quiet one waited for too long", a->sync.peer_known ? "his of mine," : "my round trip's,",
			a->sync.peer_known ? a->sync.peer_lag : (int)arena_sync_target(&a->sync));
	a->owed = false;
	return held;
}

static ArenaStage tick(Arena *a, uint16_t keys) {
	ArenaLink *l = a->link;
	l->tick(l);
	++a->ticks;
	a->idle = (keys & ARENA_KEYS_MASK) == a->last_keys ? a->idle + 1 : 0;
	a->last_keys = keys & ARENA_KEYS_MASK;
	lag_notes(a);
	bool held = hold(a);
	uint32_t now = a->tick - 1;
	if (!held && a->tick + a->own < a->input.next + LEAD) {
		uint32_t frame = (now = a->tick++) + a->own;
		/* (a 2v2's partner: his stream made from them, his Custom screen's picks among it) */
		keys = a->stream ? a->stream(a->stream_context, a, frame, keys) : keys & ARENA_KEYS_MASK;
		/* (below the battle's delay a frame is released on every stream: my own delay's first ticks send none) */
		if (frame >= a->input.delay &&
		    (arena_input_put(&a->input, arena_link_seat(l), frame, keys) != ARENA_PUT_OK || !l->send(l, frame, keys)))
			return fail(a, "my keys could not be sent");
	}
	if (!take_peer(a)) return fail(a, "the other player's keys came out of order");
	const char *broken = l->broken(l);
	if (broken) return fail(a, broken);
	if (!roll_back(a)) return fail(a, "the cable between the two cores stuck");
	bool settled = a->input.next >= SETTLE;
	uint32_t ran = a->input.next;
	if (a->input.next <= now && !arena_input_ready(&a->input, a->window)) {
		++a->stalls;
		++a->waited;
		a->shaken = a->ticks;
		a->owed = true;
	} else a->waited = 0;
	for (unsigned i = 0; i < CATCH_UP && a->input.next <= now && arena_input_ready(&a->input, a->window); ++i)
		if (!run_frame(a)) return fail(a, "the cable between the two cores stuck");
	settle(a);
	if (a->input.next - ran != 1) { ++a->uneven; a->settled += settled; }
	return a->stage;
}

ArenaStage arena_tick(Arena *a, uint16_t keys) {
	if (a->stage != ARENA_BATTLE) return a->stage;
	uint64_t t = SDL_GetPerformanceCounter();
	ArenaStage s = tick(a, keys);
	double ms = (double)(SDL_GetPerformanceCounter() - t) * 1000.0 / (double)SDL_GetPerformanceFrequency();
	if (ms > a->tick_worst) a->tick_worst = ms;
	a->late += ms > 1000.0 / 60;
	return s;
}

uint16_t arena_bot_keys(const Arena *a, unsigned side, uint32_t tick) {
	if (arena_phase(a, side) == BN6_PHASE_CUSTOM) {
		unsigned t = tick % 160;
		if (t >= 40 && t < 100) return (t - 40) % 12 < 4 ? KEY_RIGHT : 0;
		return t >= 100 && t < 104 ? KEY_A : 0;
	}
	return tick % 120 < 100u + 4 * side ? KEY_B : 0;   /* (the second lets go a little later: one of them wins) */
}

void arena_rtt(Arena *a, uint32_t ms) { arena_sync_rtt(&a->sync, ms); }
void arena_rollback(Arena *a, int window) { a->roll_window = window; }
void arena_window(Arena *a, int window) { a->window_asked = window; }
void arena_players(Arena *a, unsigned players) { a->players = players; }
void arena_stream(Arena *a, ArenaStream stream, void *context) { a->stream = stream; a->stream_context = context; }
void arena_show(Arena *a, int side) { a->show = side; }
struct mCore *arena_core(const Arena *a, unsigned side) { return core(a, side & 1u); }
ArenaPair *arena_pair_of(Arena *a) { return a->pair; }

ArenaStage arena_stage(const Arena *a) { return a->stage; }
const char *arena_error(const Arena *a) { return a->error; }

int arena_progress(const Arena *a) {
	if (a->stage != ARENA_CONNECTING) return 100;
	unsigned done = arena_boot_done(a->boot), total = arena_boot_total();
	return done >= total ? 99 : (int)(done * 100 / total);
}

const uint32_t *arena_video(const Arena *a) { return a->pair ? arena_pair_video(a->pair, shown(a)) : NULL; }

unsigned arena_phase(const Arena *a, unsigned side) {
	struct mCore *c = core(a, side);
	return c ? c->rawRead8(c, BN6_BATTLE_PHASE, -1) : 0;
}

unsigned arena_result(const Arena *a) { return a->result; }
bool arena_apart(const Arena *a) { return a->apart; }
uint32_t arena_waited(const Arena *a) { return a->waited; }

ArenaLinkState arena_link_state(const Arena *a) {
	if (a->waited >= ARENA_LINK_STALL) return ARENA_LINK_STALLED;
	return a->shaken && a->ticks - a->shaken < ARENA_LINK_SHAKY ? ARENA_LINK_ROLLING : ARENA_LINK_STEADY;
}

void arena_tally(const Arena *a, ArenaTally *out) {
	*out = (ArenaTally){ .seen = a->read, .fought = a->fought_frames };
	for (unsigned side = 0; side < 2; ++side) {
		out->hp[side] = a->tally.hp[side];
		out->max_hp[side] = a->tally.max_hp[side];
		out->used[side] = a->tally.used[side];
		out->partner_hp[side] = a->read ? a->reading.partner_hp[side] : 0;
		out->partner_max[side] = a->read ? a->reading.partner_max[side] : 0;
	}
}

unsigned arena_waiting_on(const Arena *a) {
	unsigned mine = arena_link_seat(a->link), who = a->link->side ^ 1;
	for (unsigned p = 0; p < a->input.players; ++p)
		if (p != mine && a->input.known[p] < a->input.known[who]) who = p;
	return who;
}

void arena_numbers(const Arena *a, ArenaNumbers *out) {
	*out = (ArenaNumbers){ a->input.delay, a->window, a->rollbacks, a->deepest, a->stalls, a->done, a->tick_worst };
}

const ArenaReading *arena_reading(const Arena *a) { return a->read ? &a->reading : NULL; }

uint64_t arena_hash(Arena *a) { return a->pair ? arena_pair_hash(a->pair) : 0; }
uint64_t arena_record(const Arena *a) { return a->pair ? arena_pair_record(a->pair) : 0; }

void arena_sound(Arena *a) {
	if (a->pair) arena_pair_sound(a->pair, a->link->side);
}
