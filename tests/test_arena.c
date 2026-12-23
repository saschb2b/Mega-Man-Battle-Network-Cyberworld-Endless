/* The Arena's ROM-free parts (issue #120): the keys' buffer and its
 * delay, the local link's latency, a carried MegaMan checked and written
 * into a made-up core's memory, the messages on the wire (as the server's
 * protocol.py packs them) and two network links back to back; the
 * stands' messages, a watched battle's keys and its report (issue #128). */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "arena_format.h"
#include "chip_entry.h"
#include "arena_input.h"
#include "arena_link.h"
#include "arena_link_net.h"
#include "arena_loadout.h"
#include "arena_sync.h"
#include "arena_text.h"
#include "arena_wire.h"
#include "bn6.h"
#include "online_chips.h"
#include "protocol.h"
#include "stands_report.h"
#include "stands_wire.h"
#include "team_check.h"
#include "team_outbox.h"
#include "test_arena_pace.h"
#include "watch_keys.h"

/* (the game's chip records, no ROM here: every id to chip_last known but one the test names, online_chips.h) */
static unsigned unknown_chip;
bool online_chip_known(unsigned id) { return id >= 1 && id <= ONLINE_CHIP_LAST && id != unknown_chip; }
bool online_chip_plays(unsigned id) { return online_chip_known(id); }

static void buffer(void) {
	ArenaInput in;
	arena_input_init(&in, 1);
	assert(in.delay == ARENA_DELAY_MIN);
	arena_input_init(&in, 1000);
	assert(in.delay == ARENA_DELAY_MAX);
	arena_input_init(&in, 6);
	/* the first D frames released on both sides: frame 0 needs 0 and 1, known */
	assert(arena_input_ready(&in, 0));
	uint16_t keys[ARENA_LOOKAHEAD][ARENA_PLAYERS];
	for (unsigned f = 0; f < 5; ++f) assert(arena_input_take(&in, 0, keys) && keys[0][0] == 0 && keys[1][1] == 0);
	assert(!arena_input_ready(&in, 0) && !arena_input_take(&in, 0, keys));
	/* each stream in order: a resent frame left alone, a gap refused */
	assert(arena_input_put(&in, 0, 6, 0xFFFF) == ARENA_PUT_OK);
	assert(arena_input_put(&in, 0, 6, 1) == ARENA_PUT_OLD);
	assert(arena_input_put(&in, 0, 8, 1) == ARENA_PUT_GAP);
	assert(arena_input_put(&in, 2, 6, 1) == ARENA_PUT_GAP);
	assert(!arena_input_ready(&in, 0));   /* (the peer's frame 6 not yet in) */
	assert(arena_input_put(&in, 1, 6, 0x10) == ARENA_PUT_OK);
	assert(arena_input_take(&in, 0, keys));
	/* frame 5's keys, and the one after: frame 6, masked to ten buttons */
	assert(keys[0][0] == 0 && keys[1][0] == ARENA_KEYS_MASK && keys[1][1] == 0x10 && in.next == 6);
	/* no further ahead than the ring holds */
	for (uint32_t f = 7; f < in.next + ARENA_RING; ++f) assert(arena_input_put(&in, 0, f, (uint16_t)f) == ARENA_PUT_OK);
	assert(arena_input_put(&in, 0, in.next + ARENA_RING, 1) == ARENA_PUT_FULL);
}

/* A rollback window (issue #128): frames run before the other's keys
 * come, each guessed as his last held; one that comes otherwise says the
 * first frame that read it, and the frames from there take what is known */
static void guesses(void) {
	ArenaInput in;
	arena_input_init(&in, 1);
	uint16_t keys[ARENA_LOOKAHEAD][ARENA_PLAYERS];
	/* frame 0 needs frame 1's keys: mine sampled, his not yet come */
	assert(arena_input_put(&in, 0, 1, 5) == ARENA_PUT_OK);
	assert(!arena_input_ready(&in, 0) && arena_input_ready(&in, 3));
	assert(arena_input_take(&in, 3, keys) && keys[1][0] == 5 && keys[1][1] == 0);
	assert(arena_input_put(&in, 0, 2, 6) == ARENA_PUT_OK && arena_input_take(&in, 3, keys));
	assert(arena_input_put(&in, 0, 3, 7) == ARENA_PUT_OK && arena_input_take(&in, 3, keys));
	/* three frames on guesses: as many as the window */
	assert(arena_input_put(&in, 0, 4, 8) == ARENA_PUT_OK && !arena_input_ready(&in, 3) && arena_input_settled(&in) == 0);
	/* his frame 1 as guessed: nothing to roll back, frame 0 settled */
	assert(arena_input_put(&in, 1, 1, 0) == ARENA_PUT_OK && arena_input_wrong(&in) == ARENA_NO_FRAME && arena_input_settled(&in) == 1);
	/* his frame 2 otherwise: frames 1 and 2 read it, back to frame 1 */
	assert(arena_input_put(&in, 1, 2, 9) == ARENA_PUT_OK && arena_input_wrong(&in) == 1);
	arena_input_rewind(&in, arena_input_wrong(&in));
	assert(in.next == 1 && arena_input_wrong(&in) == ARENA_NO_FRAME);
	/* run again: frame 1 with his frame 2 as it came, frame 2 with his 3 guessed anew, held from it */
	assert(arena_input_take(&in, 3, keys) && keys[0][0] == 5 && keys[0][1] == 0 && keys[1][0] == 6 && keys[1][1] == 9);
	assert(arena_input_take(&in, 3, keys) && keys[1][0] == 7 && keys[1][1] == 9 && in.next == 3);
	/* his frame 3 as the new guess: nothing wrong */
	assert(arena_input_put(&in, 1, 3, 9) == ARENA_PUT_OK && arena_input_wrong(&in) == ARENA_NO_FRAME && arena_input_settled(&in) == 3);
}

/* Four streams (--dev arena2v2: each side's partner, players 2 and 3):
 * a frame settles once every stream is known for it and the one after,
 * the partners' guessed and rolled back as the other player's are; two
 * streams leave the partners' columns released */
static void four_streams(void) {
	ArenaInput in;
	uint16_t keys[ARENA_LOOKAHEAD][ARENA_PLAYERS];
	arena_input_init(&in, 1);
	assert(in.players == 2 && arena_input_put(&in, 2, 1, 1) == ARENA_PUT_GAP);
	arena_input_players(&in, 9);
	assert(in.players == ARENA_PLAYERS && arena_input_put(&in, 4, 1, 1) == ARENA_PUT_GAP);
	/* frame 0 runs on guesses: frame 1's keys mine alone */
	assert(arena_input_put(&in, 0, 1, 5) == ARENA_PUT_OK && !arena_input_ready(&in, 0) && arena_input_take(&in, 2, keys));
	assert(keys[1][0] == 5 && keys[1][1] == 0 && keys[1][2] == 0 && keys[1][3] == 0);
	/* the peer's and one partner's frame 1 as guessed: still not settled, the other partner's not in */
	assert(arena_input_put(&in, 1, 1, 0) == ARENA_PUT_OK && arena_input_put(&in, 2, 1, 0) == ARENA_PUT_OK);
	assert(arena_input_settled(&in) == 0 && arena_input_wrong(&in) == ARENA_NO_FRAME);
	/* side 1's partner's frame 1 otherwise than guessed: back to frame 0, then settled */
	assert(arena_input_put(&in, 3, 1, 0x002) == ARENA_PUT_OK && arena_input_wrong(&in) == 0 && arena_input_settled(&in) == 1);
	arena_input_rewind(&in, arena_input_wrong(&in));
	assert(in.next == 0 && arena_input_take(&in, 2, keys) && keys[1][3] == 0x002 && keys[1][0] == 5);
	/* frame 1 on a guess: side 1's partner held, side 0's released */
	assert(arena_input_take(&in, 2, keys) && keys[1][3] == 0x002 && keys[1][2] == 0 && in.next == 2);
	/* two streams: the partners' columns released whatever the ring held */
	arena_input_init(&in, 1);
	in.keys[1][2] = in.keys[1][3] = 0x123;
	assert(arena_input_take(&in, 1, keys) && keys[1][2] == 0 && keys[1][3] == 0);
}

/* The local link with the partners on it: each stream after the latency,
 * by the frame as the peer's; without them, poll_player finds none */
static uint16_t partner_script(void *context, unsigned player, uint32_t frame) {
	(void)context;
	return (uint16_t)(frame * player);
}

static void local_partners(void) {
	ArenaLocalLink local;
	ArenaLink *link = arena_link_local(&local, 2, 1, NULL, NULL);
	uint16_t keys;
	link->tick(link);
	link->tick(link);   /* (tick 1: tick 0's messages there) */
	assert(link->poll(link, 2, &keys) && !link->poll_player(link, 2, 2, &keys));
	link = arena_link_local(&local, 2, 1, NULL, NULL);
	arena_link_local_partners(&local, partner_script, NULL);
	link->tick(link);
	assert(!link->poll_player(link, 2, 2, &keys));
	link->tick(link);
	assert(link->poll_player(link, 2, 2, &keys) && keys == 4 && link->poll_player(link, 3, 2, &keys) && keys == 6);
	assert(!link->poll_player(link, 3, 3, &keys) && link->poll(link, 2, &keys) && keys == 0 && !link->broken(link));
}

static uint16_t counting_peer(void *context, uint32_t frame) {
	++*(unsigned *)context;
	return (uint16_t)(frame * 7);
}

/* The arena's tick against the local link: ticks it stalled in `ticks` */
static unsigned play(unsigned delay, unsigned latency, unsigned ticks, unsigned *ran) {
	ArenaLocalLink local;
	unsigned made = 0;
	ArenaLink *link = arena_link_local(&local, delay, latency, counting_peer, &made);
	ArenaInput in;
	arena_input_init(&in, link->delay);
	unsigned stalls = 0;
	*ran = 0;
	for (uint32_t t = 0; t < ticks; ++t) {
		link->tick(link);
		uint32_t frame = t + in.delay;
		assert(arena_input_put(&in, 0, frame, (uint16_t)t) == ARENA_PUT_OK && link->send(link, frame, (uint16_t)t));
		uint16_t keys;
		while (link->poll(link, in.known[1], &keys)) {
			assert(keys == (uint16_t)(in.known[1] * 7) % (ARENA_KEYS_MASK + 1));
			assert(arena_input_put(&in, 1, in.known[1], keys) == ARENA_PUT_OK);
		}
		assert(!link->broken(link));
		/* (as arena_tick: frame N due at tick N) */
		uint16_t frame_keys[ARENA_LOOKAHEAD][ARENA_PLAYERS];
		if (in.next <= t && !arena_input_ready(&in, 0)) ++stalls;
		for (unsigned k = 0; k < 2 && in.next <= t && arena_input_take(&in, 0, frame_keys); ++k) {
			uint32_t n = in.next - 1;
			assert(frame_keys[0][0] == (n < in.delay ? 0 : (uint16_t)(n - in.delay)));
			if (n % 60 == 0) link->send_hash(link, n, 0x1234 + n);
			++*ran;
		}
	}
	/* the hashes come back after the latency, and only those sent */
	uint64_t h;
	assert(link->poll_hash(link, 540, &h) && h == 0x1234 + 540 && !link->poll_hash(link, 541, &h));
	assert(made == ticks);
	link->close(link);
	return stalls;
}

static void link_latency(void) {
	unsigned ran;
	/* a delay that covers the lookahead and the latency never waits */
	assert(play(6, 3, 600, &ran) == 0 && ran == 600);
	assert(play(ARENA_DELAY_MIN, 0, 600, &ran) == 0 && ran == 600);
	/* one that does not waits as many ticks as it falls short, once, and
	 * stays that far behind */
	assert(play(6, 7, 600, &ran) == 2 && ran == 598);
	/* the peer's keys never arrive early: none before its latency */
	ArenaLocalLink local;
	ArenaLink *link = arena_link_local(&local, 6, 4, NULL, NULL);
	uint16_t keys;
	for (unsigned t = 0; t < 4; ++t) { link->tick(link); assert(!link->poll(link, 6, &keys)); }
	link->tick(link);   /* (tick 4: tick 0's message there) */
	assert(link->poll(link, 6, &keys) && keys == 0 && !link->poll(link, 7, &keys));
	/* my keys go out in order, once each */
	assert(link->send(link, 6, 1) && !link->send(link, 6, 1) && !link->send(link, 8, 1) && link->send(link, 7, 1));
}

static OnlineLoadout starter(void) {
	OnlineLoadout l;
	memset(&l, 0, sizeof l);
	for (unsigned i = 0; i < BN6_FOLDER_ENTRIES; ++i) l.folder[i] = (uint16_t)((1 + i % 20) | (i % 27) << CHIP_ID_BITS);
	l.pack[5][0] = 3;
	l.board[0] = 0x2A;
	l.grid[24] = 1;
	l.hp = 40;
	l.max_hp = 400;
	l.base_hp = 300;
	l.attack = 2;
	l.crosses = 0x05;
	l.beast = 1;
	l.tag[0] = l.tag[1] = 0xFF;
	return l;
}

static void check(void) {
	char why[128];
	OnlineLoadout l = starter();
	assert(arena_loadout_check(&l, why, sizeof why));
	l.folder[7] = 0xFFFF;   /* (an empty entry is no chip) */
	assert(arena_loadout_check(&l, NULL, 0));
	l.folder[8] = (uint16_t)(1 | 27u << CHIP_ID_BITS);
	assert(!arena_loadout_check(&l, why, sizeof why) && strstr(why, "code 27"));
	l = starter();
	l.max_hp = 0;
	assert(!arena_loadout_check(&l, why, sizeof why) && strstr(why, "HP"));
	/* full rules, every NetBattle's (no ROM here, as on either game): BN5's chips in the folder, BN6's blanks the registry
	 * fills, the pack's extension and the Souls go; the codes and HP are held as BN6 holds them */
	l = starter();
	l.folder[7] = (uint16_t)(411 | 12u << CHIP_ID_BITS);   /* MrkCan1 M */
	l.folder[8] = 205;                         /* WideSht2, a blank of BN6's */
	l.pack[411][0] = 2;
	l.pack[511][3] = 1;
	l.souls = 0x04;
	assert(arena_loadout_check(&l, why, sizeof why));
	l.folder[9] = (uint16_t)(411 | 27u << CHIP_ID_BITS);
	assert(!arena_loadout_check(&l, why, sizeof why) && strstr(why, "code 27"));
	l.folder[9] = 0xFFFF;
	l.max_hp = 10000;
	assert(!arena_loadout_check(&l, why, sizeof why) && strstr(why, "HP"));
	/* (protocol v17: BN4's chips past 511 in the folder, ten-bit ids; a chip the game has no record of refused, by
	 * the sender's game and the receiver's) */
	l = starter();
	l.folder[3] = CHIP_ENTRY(700, 2);
	l.folder[4] = CHIP_ENTRY(ONLINE_CHIP_LAST, 26);
	assert(arena_loadout_check(&l, why, sizeof why));
	unknown_chip = 700;
	assert(!arena_loadout_check(&l, why, sizeof why) && strstr(why, "chip 700") && strstr(why, "no record"));
	unknown_chip = 0;
}

/* ---- a made-up core: EWRAM in an array ---- */

static uint8_t ewram[BN6_EWRAM_END - BN6_EWRAM];
static unsigned outside;

static uint32_t fake_read32(void *context, uint32_t a) {
	(void)context;
	if (a < BN6_EWRAM || a + 4 > BN6_EWRAM_END) { ++outside; return 0; }
	const uint8_t *p = ewram + (a - BN6_EWRAM);
	return p[0] | p[1] << 8 | p[2] << 16 | (uint32_t)p[3] << 24;
}

static void fake_write8(void *context, uint32_t a, uint8_t v) {
	(void)context;
	if (a < BN6_EWRAM || a >= BN6_EWRAM_END) { ++outside; return; }
	ewram[a - BN6_EWRAM] = v;
}

static uint8_t at(uint32_t a) { return ewram[a - BN6_EWRAM]; }
static uint16_t at16(uint32_t a) { return (uint16_t)(at(a) | at(a + 1) << 8); }

static void put32(uint32_t a, uint32_t v) {
	for (unsigned i = 0; i < 4; ++i) ewram[a - BN6_EWRAM + i] = (uint8_t)(v >> (8 * i));
}

static bool flag(unsigned f) { return at(BN6_EVENT_FLAGS + f / 8) & (0x80u >> (f & 7)); }

static void install(void) {
	const ArenaMemory m = { fake_read32, fake_write8, NULL };
	OnlineLoadout l = starter();
	char why[128];
	/* the folder and pack not where BN6 keeps them: refused, nothing written */
	memset(ewram, 0xEE, sizeof ewram);
	put32(BN6_TOOLKIT + BN6_TOOLKIT_CHIPS, 0);
	assert(!arena_loadout_install(&m, &l, why, sizeof why) && strstr(why, "folder"));
	put32(BN6_TOOLKIT + BN6_TOOLKIT_CHIPS, 0x02002178u);
	put32(BN6_TOOLKIT + BN6_TOOLKIT_PACK, 0x02002230u);
	l.folder[8] = (uint16_t)(1 | 27u << CHIP_ID_BITS);
	assert(!arena_loadout_install(&m, &l, why, sizeof why) && at16(0x02002178u) == 0xEEEE);
	l = starter();
	assert(arena_loadout_install(&m, &l, why, sizeof why) && !outside);
	for (unsigned i = 0; i < BN6_FOLDER_ENTRIES; ++i) assert(at16(0x02002178u + 2 * i) == l.folder[i]);
	assert(at(0x02002230u + 5 * BN6_PACK_ENTRY) == 3 && at(0x02002230u + 6 * BN6_PACK_ENTRY) == 0);
	assert(at(BN6_PACK_EXT) == 0xEE);   /* (the extension is BN5's: left as it was) */
	assert(at(BN6_NAVICUST_PLACED) == 0x2A && at(BN6_NAVICUST_GRID + 24) == 1 && at(BN6_NAVICUST_GRID) == 0);
	/* a NetBattle begins at full HP */
	assert(at16(BN6_NAVI_HP) == 400 && at16(BN6_NAVI_MAX_HP) == 400 && at16(BN6_NAVI_BASE_MAX_HP) == 300);
	assert(at(BN6_NAVI_ATTACK) == 2 && at(BN6_NAVI_FOLDER1_TAG) == 0xFF);
	assert(flag(BN6_FLAG_HEAT_CROSS) && !flag(BN6_FLAG_HEAT_CROSS + 1) && flag(BN6_FLAG_HEAT_CROSS + 2) && flag(BN6_FLAG_BEAST_OUT));
	l.crosses = 0;
	l.beast = 0;
	assert(arena_loadout_install(&m, &l, NULL, 0) && !flag(BN6_FLAG_HEAT_CROSS) && !flag(BN6_FLAG_BEAST_OUT));
	/* ownership marks (BN6_TOOLKIT_CHIP_MARKS): folder chips and explicit ranges marked key ^ XOR, ids >= BN6_PACK_EXT_IDS skipped */
	uint32_t marks = 0x02004600u;
	put32(BN6_TOOLKIT + BN6_TOOLKIT_CHIP_MARKS, marks);
	ewram[BN6_CHIP_KEYS - BN6_EWRAM + 177] = 0x5Au;
	ewram[BN6_CHIP_KEYS - BN6_EWRAM + 184] = 0xA3u;
	ewram[BN6_CHIP_KEYS - BN6_EWRAM + BN6_PA_FIRST] = 0x3Cu;
	ewram[BN6_CHIP_KEYS - BN6_EWRAM + BN6_PA_LAST] = 0xC1u;
	l.folder[0] = (uint16_t)(177u | 26u << CHIP_ID_BITS);
	l.folder[1] = (uint16_t)(520u | 0u << CHIP_ID_BITS);
	assert(arena_loadout_install(&m, &l, NULL, 0) && !outside);
	assert(at(marks + 177) == (uint8_t)(0x5Au ^ BN6_CHIP_KEY_XOR));
	assert(at(marks + 184) == 0xEEu);
	uint16_t deck[2] = { (uint16_t)(184u | 26u << CHIP_ID_BITS), 0xFFFFu };
	arena_loadout_mark_chips(&m, deck, 2);
	assert(at(marks + 184) == (uint8_t)(0xA3u ^ BN6_CHIP_KEY_XOR));
	arena_loadout_mark_range(&m, BN6_PA_FIRST, BN6_PA_LAST);
	assert(at(marks + BN6_PA_FIRST) == (uint8_t)(0x3Cu ^ BN6_CHIP_KEY_XOR));
	assert(at(marks + BN6_PA_LAST) == (uint8_t)(0xC1u ^ BN6_CHIP_KEY_XOR) && !outside);
}

/* ---- the wire: the server's struct shapes (protocol.py), byte for byte ---- */

static void wire(void) {
	uint8_t m[ONLINE_MAX_MESSAGE];
	/* ARENA !BBIHBB (v9: no rules byte; v15: a team challenge's format; v31: the window): a challenge of session
	 * 0x01020304 at 40 ms, side by side, a window of 7; latency and window clamped, a zero ref or another format refused */
	assert(arena_wire_action(m, ARENA_ACT_CHALLENGE, 0x01020304u, 40, ONLINE_TEAM_SIDE_BY_SIDE, 7) == ONLINE_ARENA_BYTES && ONLINE_ARENA_BYTES == 10);
	static const uint8_t challenge[] = { 17, 1, 1, 2, 3, 4, 0, 40, 1, 7 };
	assert(!memcmp(m, challenge, sizeof challenge));
	assert(arena_wire_action(m, ARENA_ACT_OVER, 9, 99999, 0, 99) && m[6] == 0x13 && m[7] == 0x88 && m[8] == 0 && m[9] == ONLINE_ARENA_WINDOW_MOST);
	assert(!arena_wire_action(m, ARENA_ACT_ACCEPT, 0, 0, 0, 0) && !arena_wire_action(m, 6, 1, 0, 0, 0) && !arena_wire_action(m, 0, 1, 0, 0, 0));
	assert(!arena_wire_action(m, ARENA_ACT_CHALLENGE, 1, 0, 2, 0));
	assert(arena_wire_action(m, ARENA_ACT_CHALLENGE, 1, 0, ONLINE_ARENA_ARCHIVE, 0) && m[8] == ONLINE_ARENA_ARCHIVE);
	assert(!arena_wire_action(m, ARENA_ACT_ACCEPT, 1, 0, ONLINE_ARENA_ARCHIVE, 0));
	/* (v13: the question seen, the challenged's word) */
	assert(arena_wire_action(m, ARENA_ACT_SEEN, 7, 0, 0, 0) && m[1] == ONLINE_ARENA_SEEN);
	/* ARENA_STATE !BBII16sBBB4IBB: START, match 7, the other 9, side 1, delay 8 */
	uint8_t st[ONLINE_ARENA_STATE_BYTES] = { 18, 3, 0, 0, 0, 7, 0, 0, 0, 9 };
	memset(st + 10, 0xAB, ONLINE_IDENTITY_BYTES);
	st[26] = 1;
	st[27] = 8;
	ArenaWireState s;
	assert(arena_wire_state(st, sizeof st, &s) && s.stage == ARENA_WIRE_START && s.match == 7 && s.other == 9);
	assert(s.side == 1 && s.delay == 8 && s.identity[15] == 0xAB && ONLINE_ARENA_STATE_BYTES == 47 && !s.form && !s.seats[2]);
	assert(!arena_wire_state(st, sizeof st - 1, &s));
	st[28] = ONLINE_ARENA_ARCHIVE;
	assert(arena_wire_state(st, sizeof st, &s) && s.form == ONLINE_ARENA_ARCHIVE);
	st[40] = 3;
	st[44] = 4;
	assert(!arena_wire_state(st, sizeof st, &s));
	st[28] = st[40] = st[44] = 0;
	/* (v31: the own delays, mine 0 and the other's 8; neither past the battle's) */
	st[46] = 8;
	assert(arena_wire_state(st, sizeof st, &s) && s.own == 0 && s.other_own == 8);
	st[45] = 9;
	assert(!arena_wire_state(st, sizeof st, &s));
	st[45] = 0;
	/* (v15: a 2v2's START, my seat 3, the four seats' sessions; a seat past the GBAs' only with four named) */
	st[26] = 3;
	assert(!arena_wire_state(st, sizeof st, &s));
	st[28] = 1;
	for (int k = 0; k < 4; ++k) st[32 + 4 * k] = (uint8_t)(10 + k);
	assert(arena_wire_state(st, sizeof st, &s) && s.side == 3 && s.form == 1 && s.seats[0] == 10 && s.seats[3] == 13);
	st[28] = 2;
	assert(!arena_wire_state(st, sizeof st, &s));
	st[28] = 0;
	st[26] = 1;
	st[1] = 5;
	assert(arena_wire_state(st, sizeof st, &s) && s.stage == ARENA_WIRE_SEEN);
	st[1] = 6;
	assert(!arena_wire_state(st, sizeof st, &s));
	/* ARENA_SEAT (v15): a seat's relayed message, its seat first */
	static const uint8_t seat[] = { 35, 2, 21, 0 };
	unsigned seat_of;
	const uint8_t *inner;
	size_t inner_n;
	assert(arena_wire_seat(seat, sizeof seat, &seat_of, &inner, &inner_n) && seat_of == 2 && inner[0] == 21 && inner_n == 2);
	static const uint8_t seat_bad[] = { 35, 4, 21 };
	assert(!arena_wire_seat(seat_bad, sizeof seat_bad, &seat_of, &inner, &inner_n));
	/* TEAM !BBIB (v12): a team asked of session 0x01020304; a split takes no session, the rest one */
	assert(arena_wire_team(m, TEAM_ACT_PROPOSE, 0x01020304u, false) == ONLINE_TEAM_BYTES && ONLINE_TEAM_BYTES == 7);
	static const uint8_t team[] = { 33, 1, 1, 2, 3, 4, 0 };
	assert(!memcmp(m, team, sizeof team));
	assert(arena_wire_team(m, TEAM_ACT_ANSWER, 5, true) && m[6] == 1);
	assert(arena_wire_team(m, TEAM_ACT_SPLIT, 0, false) && !arena_wire_team(m, TEAM_ACT_ORDER, 0, false) && !arena_wire_team(m, 5, 1, false));
	/* TEAM_STATE !BBIII4IBBBBHB: a bout called, the stayer's HP 29 (v15: the format last) */
	uint8_t ts[ONLINE_TEAM_STATE_BYTES] = { 34, TEAM_BOUT, 0, 0, 0, 2, 0, 0, 0, 1, 0, 0, 0, 3 };
	for (int k = 0; k < 4; ++k) ts[17 + 4 * k] = (uint8_t)(k + 1);
	ts[30] = 1; ts[31] = 2; ts[32] = 2; ts[34] = 0; ts[35] = 29;
	TeamWireState t;
	assert(arena_wire_team_state(ts, sizeof ts, &t) && t.stage == TEAM_BOUT && t.partner == 2 && t.match == 1 && t.bout == 3);
	assert(t.players[0] == 1 && t.players[3] == 4 && t.left[0] == 1 && t.left[1] == 2 && t.number == 2 && t.hp == 29 && !t.form);
	assert(ONLINE_TEAM_STATE_BYTES == 37 && !arena_wire_team_state(ts, sizeof ts - 1, &t));
	ts[36] = 1;
	assert(arena_wire_team_state(ts, sizeof ts, &t) && t.form == ONLINE_TEAM_SIDE_BY_SIDE);
	ts[36] = 2;
	assert(!arena_wire_team_state(ts, sizeof ts, &t));
	ts[36] = 0;
	ts[30] = 3;
	assert(!arena_wire_team_state(ts, sizeof ts, &t));
	ts[30] = 1; ts[1] = 10;
	assert(!arena_wire_team_state(ts, sizeof ts, &t));
	/* ARENA_INPUT !BIIB + n u16: keys from frame 0x100 */
	const uint16_t keys[3] = { 0x0001, 0x0210, 0x03FF };
	assert(arena_wire_input(m, sizeof m, 7, 0x100, keys, 3) == 16);
	static const uint8_t input[] = { 20, 0, 0, 0, 7, 0, 0, 1, 0, 3, 0, 1, 2, 0x10, 3, 0xFF };
	assert(!memcmp(m, input, sizeof input));
	uint32_t match, frame;
	uint16_t back[ONLINE_ARENA_INPUT_MAX];
	unsigned count;
	assert(arena_wire_read_input(m, 16, &match, &frame, back, &count) && match == 7 && frame == 0x100 && count == 3 && back[2] == 0x3FF);
	assert(!arena_wire_read_input(m, 15, &match, &frame, back, &count));
	assert(!arena_wire_input(m, sizeof m, 7, 0, keys, 0) && !arena_wire_input(m, sizeof m, 7, 0, keys, ONLINE_ARENA_INPUT_MAX + 1));
	/* ARENA_HASH !BIIQ */
	assert(arena_wire_hash(m, 7, 59, 0x0123456789ABCDEFull) == 17 && m[0] == 21 && m[9] == 0x01 && m[16] == 0xEF);
	uint64_t h;
	assert(arena_wire_read_hash(m, 17, &match, &frame, &h) && match == 7 && frame == 59 && h == 0x0123456789ABCDEFull);
	/* ARENA_LOADOUT !BIH + bytes */
	const uint8_t bytes[3] = { 1, 0, 0 };
	assert(arena_wire_loadout(m, sizeof m, 7, bytes, 2) == 9 && m[0] == 19 && m[5] == 0 && m[6] == 2);
	const uint8_t *got;
	size_t n;
	assert(arena_wire_read_loadout(m, 9, &match, &got, &n) && match == 7 && n == 2 && got[0] == 1);
	assert(!arena_wire_read_loadout(m, 10, &match, &got, &n) && !arena_wire_loadout(m, sizeof m, 7, bytes, ONLINE_ARENA_LOADOUT_MAX + 1));
}

/* A carried MegaMan's bytes: back as he went, the pack left home; the
 * game's start's in two bytes; bytes not one refused */
static void loadout_bytes(void) {
	OnlineLoadout l = starter(), back;
	l.board[3 * 8 + 5] = 0x77;
	l.grid[30] = 4;
	uint8_t b[ONLINE_ARENA_LOADOUT_MAX];
	bool carried;
	char why[128];
	size_t n = arena_loadout_pack(&l, b, sizeof b);
	assert(n && n <= ONLINE_ARENA_LOADOUT_MAX);
	assert(arena_loadout_unpack(b, n, &back, &carried, why, sizeof why) && carried);
	assert(!memcmp(back.folder, l.folder, sizeof l.folder) && !memcmp(back.board, l.board, sizeof l.board));
	/* (v2: the HP he goes in with, a Team NetBattle's winner's left from his last bout) */
	assert(!memcmp(back.grid, l.grid, sizeof l.grid) && back.max_hp == 400 && back.hp == 40 && back.base_hp == 300);
	assert(back.attack == 2 && back.crosses == 5 && back.beast == 1 && back.tag[1] == 0xFF);
	assert(back.pack[5][0] == 0);   /* (the pack stays home) */
	/* the same bytes again from what came: both games install the same MegaMan */
	uint8_t again[ONLINE_ARENA_LOADOUT_MAX];
	assert(arena_loadout_pack(&back, again, sizeof again) == n && !memcmp(again, b, n));
	assert(arena_loadout_pack(NULL, b, sizeof b) == 2 && arena_loadout_unpack(b, 2, &back, &carried, NULL, 0) && !carried);
	/* (v22: a shared dive's pull-back spent, the flags' second bit, back as it went; no bit past it) */
	assert(!back.pulled);
	l.pulled = true;
	n = arena_loadout_pack(&l, b, sizeof b);
	assert(b[1] == 3 && arena_loadout_unpack(b, n, &back, &carried, why, sizeof why) && carried && back.pulled);
	b[1] = 17;
	assert(!arena_loadout_unpack(b, n, &back, &carried, why, sizeof why) && strstr(why, "flags"));
	/* (issue #879: his look, the flags' third bit and six bytes after the tail, back as it went; none where BN6's) */
	l.pulled = false;
	assert(!back.looked);
	l.looked = true;
	l.look = (Look){ { 2, 3, LOOK_NONE }, { 9, 11, LOOK_NONE } };
	size_t looked = arena_loadout_pack(&l, b, sizeof b);
	assert(b[1] == 5 && arena_loadout_unpack(b, looked, &back, &carried, why, sizeof why) && back.looked);
	assert(!memcmp(&back.look, &l.look, sizeof l.look) && arena_loadout_pack(&back, again, sizeof again) == looked && !memcmp(again, b, looked));
	l.call_hp = 23;
	assert(arena_loadout_pack(&l, b, sizeof b) == looked + 2 && b[1] == 13);
	assert(arena_loadout_unpack(b, looked + 2, &back, &carried, why, sizeof why) && back.looked && back.call_hp == 23);
	assert(!arena_loadout_unpack(b, looked, &back, &carried, why, sizeof why));
	l.call_hp = 0;
	assert(arena_loadout_pack(&l, b, sizeof b) == looked);
	b[looked - 4] = LOOK_PALETTES;   /* (a palette past the last: refused) */
	assert(!arena_loadout_unpack(b, looked, &back, &carried, why, sizeof why) && strstr(why, "colours"));
	assert(!arena_loadout_unpack(b, looked - 1, &back, &carried, why, sizeof why) && strstr(why, "size"));
	l.looked = false;
	l.pulled = false;
	n = arena_loadout_pack(&l, b, sizeof b);
	assert(b[1] == 1);
	assert(!arena_loadout_unpack(b, n - 1, &back, &carried, why, sizeof why) && strstr(why, "size"));
	b[0] = 1;
	assert(!arena_loadout_unpack(b, n, &back, &carried, why, sizeof why) && strstr(why, "version"));
	/* HP past his max, or none, does not come */
	l.hp = 401;
	n = arena_loadout_pack(&l, b, sizeof b);
	assert(!arena_loadout_unpack(b, n, &back, &carried, why, sizeof why) && strstr(why, "HP"));
	l.hp = 0;
	n = arena_loadout_pack(&l, b, sizeof b);
	assert(!arena_loadout_unpack(b, n, &back, &carried, why, sizeof why) && strstr(why, "HP"));
	l.hp = 400;
	/* the receiver's refusals are the local ones */
	l.folder[8] = (uint16_t)(1 | 27u << CHIP_ID_BITS);
	n = arena_loadout_pack(&l, b, sizeof b);
	assert(arena_loadout_unpack(b, n, &back, &carried, NULL, 0) && !arena_loadout_check(&back, why, sizeof why) && strstr(why, "code 27"));
	/* a NaviCust past what the message holds does not go */
	l = starter();
	memset(l.board, 1, sizeof l.board);
	assert(!arena_loadout_pack(&l, b, sizeof b));
}

/* ---- two network links back to back, through a relay that takes `latency` ticks ---- */

#define PIPE 2048
typedef struct {
	uint8_t data[PIPE][ARENA_INPUT_HEAD + 2 * ONLINE_ARENA_INPUT_MAX];
	size_t size[PIPE];
	uint32_t at[PIPE];
	unsigned head, tail;
	uint32_t now, latency;
	bool full;   /* (an outbox with no room) */
	bool lose;   /* (a link dropping: what is sent is lost on the way) */
} Pipe;

static bool pipe_send(void *context, const uint8_t *data, size_t size) {
	Pipe *p = context;
	if (p->full || p->tail - p->head == PIPE || size > sizeof p->data[0]) return false;
	if (p->lose) return true;
	unsigned i = p->tail++ % PIPE;
	memcpy(p->data[i], data, size);
	p->size[i] = size;
	p->at[i] = p->now + p->latency;
	return true;
}

static void pipe_deliver(Pipe *p, ArenaNetLink *to) {
	while (p->head != p->tail && p->at[p->head % PIPE] <= p->now) {
		unsigned i = p->head++ % PIPE;
		assert(arena_link_net_take(to, p->data[i], p->size[i]));
	}
}

/* one side's tick as arena_tick runs it: its keys for frame f are
 * f * (side + 3); every frame run sees both sides', in order; true where
 * it stalled */
static bool side_tick(ArenaNetLink *net, ArenaInput *in, unsigned side, uint32_t t) {
	ArenaLink *l = &net->link;
	l->tick(l);
	uint32_t frame = t + in->delay;
	uint16_t mine = (uint16_t)(frame * (side + 3) & ARENA_KEYS_MASK);
	assert(arena_input_put(in, side, frame, mine) == ARENA_PUT_OK && l->send(l, frame, mine));
	uint16_t keys;
	while (l->poll(l, in->known[side ^ 1], &keys)) assert(arena_input_put(in, side ^ 1, in->known[side ^ 1], keys) == ARENA_PUT_OK);
	assert(!l->broken(l));
	uint16_t frame_keys[ARENA_LOOKAHEAD][ARENA_PLAYERS];
	bool stalled = in->next <= t && !arena_input_ready(in, 0);
	for (unsigned k = 0; k < 2 && in->next <= t && arena_input_take(in, 0, frame_keys); ++k) {
		uint32_t n = in->next - 1;
		for (unsigned p = 0; p < 2; ++p) assert(frame_keys[0][p] == (n < in->delay ? 0 : (uint16_t)(n * (p + 3) & ARENA_KEYS_MASK)));
		if (n % 60 == 59) l->send_hash(l, n, 0x5000 + n);
		uint64_t theirs;
		if (n >= 120 && n % 60 == 59 && l->poll_hash(l, n - 60, &theirs)) assert(theirs == 0x5000 + n - 60);
	}
	return stalled;
}

/* both sides from the ready's exchange; side 0's ticks stalled */
static unsigned play_net(unsigned delay, unsigned latency, unsigned ticks) {
	ArenaNetLink net[2];
	Pipe *pipes = calloc(2, sizeof *pipes);   /* (pipes[i]: side i's messages to the other) */
	ArenaInput in[2];
	unsigned stalls = 0;
	for (unsigned side = 0; side < 2; ++side) {
		pipes[side].latency = latency;
		arena_link_net(&net[side], 77, side, delay, pipe_send, &pipes[side]);
		arena_input_init(&in[side], net[side].link.delay);
		/* (the installs' record first, side 1's another: told apart from the ready's hash, kept beside it) */
		assert(arena_link_net_record(&net[side], side ? 0xB5B5 : 0xB5));
		assert(arena_link_net_ready(&net[side], 0xFEED));
	}
	uint64_t h;
	assert(!arena_link_net_peer_ready(&net[0], &h) && !arena_link_net_peer_record(&net[0], &h));
	for (uint32_t t = 0; t < ticks; ++t)
		for (unsigned side = 0; side < 2; ++side) {
			pipes[0].now = pipes[1].now = t;
			pipe_deliver(&pipes[side ^ 1], &net[side]);
			if (t >= latency) assert(arena_link_net_peer_ready(&net[side], &h) && h == 0xFEED);
			if (t >= latency) assert(arena_link_net_peer_record(&net[side], &h) && h == (side ? 0xB5u : 0xB5B5u));
			if (side_tick(&net[side], &in[side], side, t) && side == 0) ++stalls;
		}
	/* the battle over on side 0's: side 1 spends the keys come, then the link breaks, saying so */
	ArenaLink *l1 = &net[1].link;
	arena_link_net_ended(&net[1]);
	for (unsigned t = 0; t < ARENA_NET_GRACE; ++t) { l1->tick(l1); assert(!l1->broken(l1)); }
	l1->tick(l1);
	assert(l1->broken(l1) && strstr(l1->broken(l1), "left"));
	free(pipes);
	return stalls;
}

/* ---- four network links through a relay of four seats (protocol v15) ---- */

#define RELAY 4096
typedef struct {
	struct { uint8_t data[2 + ARENA_INPUT_HEAD + 2 * ONLINE_ARENA_INPUT_MAX]; size_t size; uint32_t at; unsigned to; } q[RELAY];
	unsigned head, tail;
	uint32_t now, latency;
} Relay;
typedef struct { Relay *relay; unsigned seat; } SeatOut;

/* a seat's message: to the three others as ARENA_SEAT, after the relay's latency */
static bool seat_send(void *context, const uint8_t *data, size_t size) {
	SeatOut *o = context;
	Relay *r = o->relay;
	if (r->tail - r->head + 3 > RELAY || size + 2 > sizeof r->q[0].data) return false;
	for (unsigned to = 0; to < 4; ++to) {
		if (to == o->seat) continue;
		unsigned i = r->tail++ % RELAY;
		r->q[i].data[0] = ONLINE_ARENA_SEAT;
		r->q[i].data[1] = (uint8_t)o->seat;
		memcpy(r->q[i].data + 2, data, size);
		r->q[i].size = size + 2;
		r->q[i].at = r->now + r->latency;
		r->q[i].to = to;
	}
	return true;
}

/* Four seats' games, each keys for frame f f * (seat + 3) (a partner's
 * past the GBA's ten bits), every frame run seeing all four in order; the
 * readies and hashes said against all four, seat `apart`'s hash at frame
 * 119 another (4 none): every other game's poll then gives it */
static void play_four(unsigned delay, unsigned latency, unsigned ticks, unsigned apart) {
	ArenaNetLink *net = calloc(4, sizeof *net);
	Relay *relay = calloc(1, sizeof *relay);
	SeatOut out[4];
	ArenaInput in[4];
	relay->latency = latency;
	for (unsigned seat = 0; seat < 4; ++seat) {
		out[seat] = (SeatOut){ relay, seat };
		arena_link_net(&net[seat], 77, seat & 1u, delay, seat_send, &out[seat]);
		arena_link_net_seats(&net[seat], seat);
		assert(net[seat].link.side == (seat & 1u) && arena_link_seat(&net[seat].link) == seat && net[seat].link.poll_player);
		arena_input_init(&in[seat], delay);
		arena_input_players(&in[seat], ARENA_PLAYERS);
		assert(arena_link_net_record(&net[seat], 0xB5) && arena_link_net_ready(&net[seat], seat == 3 ? 0xBAD : 0xFEED));
	}
	uint64_t h;
	unsigned apart_seen = 0;
	for (uint32_t t = 0; t < ticks; ++t) {
		relay->now = t;
		while (relay->head != relay->tail && relay->q[relay->head % RELAY].at <= t) {
			unsigned i = relay->head++ % RELAY;
			assert(arena_link_net_take(&net[relay->q[i].to], relay->q[i].data, relay->q[i].size));
		}
		for (unsigned seat = 0; seat < 4; ++seat) {
			ArenaLink *l = &net[seat].link;
			/* (the readies: once all four are in, seat 3's apart from the others', so each sees a difference) */
			if (t > latency) {
				assert(arena_link_net_peer_ready(&net[seat], &h) && h == (seat == 3 ? 0xFEED : 0xBAD));
				assert(arena_link_net_peer_record(&net[seat], &h) && h == 0xB5);
				assert(arena_link_net_seat_ready(&net[seat], (seat + 1) & 3u));
			}
			l->tick(l);
			uint32_t frame = t + in[seat].delay;
			uint16_t mine = (uint16_t)(frame * (seat + 3) & (seat < 2 ? ARENA_KEYS_MASK : ARENA_PARTNER_MASK));
			assert(arena_input_put(&in[seat], seat, frame, mine) == ARENA_PUT_OK && l->send(l, frame, mine));
			uint16_t keys;
			unsigned peer = (seat & 1u) ^ 1u;
			while (l->poll(l, in[seat].known[peer], &keys)) assert(arena_input_put(&in[seat], peer, in[seat].known[peer], keys) == ARENA_PUT_OK);
			for (unsigned p = 0; p < 4; ++p)
				while (p != peer && p != seat && l->poll_player(l, p, in[seat].known[p], &keys))
					assert(arena_input_put(&in[seat], p, in[seat].known[p], keys) == ARENA_PUT_OK);
			assert(!l->broken(l));
			uint16_t k[ARENA_LOOKAHEAD][ARENA_PLAYERS];
			while (in[seat].next <= t && arena_input_take(&in[seat], 0, k)) {
				uint32_t n = in[seat].next - 1;
				for (unsigned p = 0; p < 4; ++p)
					assert(k[0][p] == (n < delay ? 0 : (uint16_t)(n * (p + 3) & (p < 2 ? ARENA_KEYS_MASK : ARENA_PARTNER_MASK))));
				if (n % 60 == 59) l->send_hash(l, n, seat == apart && n == 119 ? 0xDEAD : 0x5000 + n);
				uint64_t theirs;
				if (n >= 120 && n % 60 == 59 && l->poll_hash(l, n - 60, &theirs)) {
					bool off = apart < 4 && n - 60 == 119;
					assert(off ? theirs != 0x5000 + n - 60 || seat == apart : theirs == 0x5000 + n - 60);
					apart_seen += off && theirs != 0x5000 + n - 60 && seat != apart;
				}
			}
		}
	}
	/* (every frame of the window run by every seat) */
	for (unsigned seat = 0; seat < 4; ++seat) assert(in[seat].next + delay + latency + 2 >= ticks);
	if (apart < 4) assert(apart_seen == 3);
	free(net);
	free(relay);
}

/* Two games' clocks, the second started `offset` ticks after the first (so
 * the first leads), each `half[i]` ticks from the server, which passes the
 * keys on at once; each game's sync told its round trip to the server;
 * ticks of wall time run, each game holding as its sync says. With
 * `notes`, each says its least lag to the other once a second, as v11's
 * games do (arriving the two halves later). `loud` the ticks a game's keys
 * are not quiet, from the first (a hold waits for a quiet tick, unless it
 * leads by far). Returns the holds of each, in `late` the keys that came
 * after their frame was due, from the fifth second on, and each game's lag
 * at the end */
typedef struct { uint32_t holds[2], late, last_hold[2]; int lag[2]; } SyncRun;

static SyncRun sync_notes(unsigned offset, const unsigned half[2], unsigned delay, unsigned ticks, bool notes, unsigned loud) {
	enum { QUEUE = 512, NOTES = 64 };
	ArenaSync sync[2];
	uint32_t clock[2] = { 0, 0 };   /* ticks sampled: each game's next tick */
	struct { uint32_t at, frame; } q[2][QUEUE];
	struct { uint32_t at; int lag; } note[2][NOTES];
	unsigned head[2] = { 0, 0 }, tail[2] = { 0, 0 }, nhead[2] = { 0, 0 }, ntail[2] = { 0, 0 };
	SyncRun r = { { 0, 0 }, 0, { 0, 0 }, { 0, 0 } };
	for (unsigned i = 0; i < 2; ++i) {
		arena_sync_init(&sync[i]);
		arena_sync_rtt(&sync[i], (uint32_t)(2 * half[i] * 1000 / 60));
	}
	for (uint32_t w = 0; w < ticks; ++w) {
		for (unsigned i = 0; i < 2; ++i) {
			if (i == 1 && w < offset) continue;
			int lag;
			if (notes && w % ARENA_SYNC_NOTE == 0 && arena_sync_lag(&sync[i], &lag)) {
				unsigned k = ntail[i]++ % NOTES;
				note[i][k].at = w + half[0] + half[1];
				note[i][k].lag = lag;
			}
			while (nhead[i ^ 1] != ntail[i ^ 1] && note[i ^ 1][nhead[i ^ 1] % NOTES].at <= w)
				arena_sync_peer(&sync[i], note[i ^ 1][nhead[i ^ 1]++ % NOTES].lag);
			int lead = 0;
			bool far = arena_sync_lead(&sync[i], &lead) && lead >= ARENA_SYNC_FAR;
			if (arena_sync_hold(&sync[i], w >= loud, 0)) {
				assert(!r.holds[i] || w - r.last_hold[i] >= ARENA_SYNC_SPREAD);
				assert(far || w >= loud || w - (i ? offset : 0) >= ARENA_SYNC_LOUD);
				++r.holds[i];
				r.last_hold[i] = w;
			} else {
				unsigned k = tail[i]++ % QUEUE;
				q[i][k].at = w + half[0] + half[1];
				q[i][k].frame = clock[i]++ + delay;
			}
			/* the other's keys come: their lag, and whether they came in time (frame - 3 not yet due) */
			unsigned o = i ^ 1;
			while (head[o] != tail[o] && q[o][head[o] % QUEUE].at <= w) {
				uint32_t frame = q[o][head[o]++ % QUEUE].frame;
				int32_t now = (int32_t)clock[i] - 1;
				arena_sync_arrived(&sync[i], now - (int32_t)(frame - delay));
				if (w > 300 && (int32_t)frame - 3 < now) ++r.late;
			}
		}
	}
	for (unsigned i = 0; i < 2; ++i) arena_sync_lag(&sync[i], &r.lag[i]);
	return r;
}

static SyncRun sync_run(unsigned offset, const unsigned half[2], unsigned delay, unsigned ticks) {
	return sync_notes(offset, half, delay, ticks, false, 0);
}

static void sync(void) {
	/* the lag a game holds itself at: its least round trip's ticks (six in 100 ms) and one */
	ArenaSync s;
	int lead;
	arena_sync_init(&s);
	arena_sync_rtt(&s, 100);
	arena_sync_rtt(&s, 0);
	arena_sync_rtt(&s, 120);
	for (int i = 0; i < 60; ++i) arena_sync_arrived(&s, 7);
	assert(s.rtt_ms == 100 && arena_sync_lead(&s, &lead) && lead < ARENA_SYNC_EVEN);
	for (int i = 0; i < 60; ++i) arena_sync_arrived(&s, 8);
	assert(arena_sync_lead(&s, &lead) && lead == ARENA_SYNC_EVEN);
	/* no hold before a second's keys are judged, nor without a round trip */
	ArenaSync none;
	arena_sync_init(&none);
	for (int i = 0; i < 200; ++i) { arena_sync_arrived(&none, 40); assert(!arena_sync_hold(&none, true, 0)); }
	/* the game whose ready came last leads by the one way (here four ticks, each 2 from the server) and
	 * at the server's delay (3, a tick, the round trip) its keys came late: it holds, spread out, until
	 * its lag is its round trip and a tick, then never again; the other never holds; nothing is late */
	const unsigned even[2] = { 2, 2 };
	SyncRun r = sync_run(4, even, 3 + 1 + 4, 1800);
	assert(r.holds[0] == 3 && r.holds[1] == 0 && r.last_hold[0] < 300 && r.late == 0);
	/* asymmetric halves (the server nearer the first): each holds its lag at its own round trip */
	const unsigned uneven[2] = { 1, 3 };
	r = sync_run(4, uneven, 3 + 1 + 6, 1800);
	assert(r.holds[0] == 5 && r.holds[1] == 0 && r.late == 0);
	/* clocks already even: nobody holds */
	r = sync_run(0, even, 3 + 1 + 4, 1800);
	assert(r.holds[0] == 0 && r.holds[1] == 0 && r.late == 0);
	/* v11's notes (issue #167): the leading game holds until the two lags are within a tick of each
	 * other, the other never; on even links as the old rule did, on uneven ones past it, the lags met
	 * (here the old rule left the first game's lag at 3 ticks and the second's at 5; v11's, 4 and 4) */
	r = sync_notes(4, even, 3 + 1 + 4, 3600, true, 0);
	assert(r.holds[1] == 0 && r.late == 0 && abs(r.lag[0] - r.lag[1]) <= 1);
	r = sync_run(4, uneven, 3 + 1 + 6, 3600);
	const int old_apart = abs(r.lag[0] - r.lag[1]);
	r = sync_notes(4, uneven, 3 + 1 + 6, 3600, true, 0);
	assert(r.holds[1] == 0 && r.late == 0 && abs(r.lag[0] - r.lag[1]) <= 1 && old_apart >= 2);
	/* a game never quiet still holds, ARENA_SYNC_LOUD late; one quiet from the fourth second holds then */
	r = sync_notes(4, uneven, 3 + 1 + 6, 3600, true, 4000);
	assert(r.holds[0] > 0 && abs(r.lag[0] - r.lag[1]) <= 1);
	r = sync_notes(4, uneven, 3 + 1 + 6, 3600, true, 240);
	assert(r.holds[0] > 0 && r.last_hold[0] >= 240 && abs(r.lag[0] - r.lag[1]) <= 1);
	/* the other's note is of keys from before my clock's last holds: they are reckoned in as it comes, so the game
	 * that led by 6 holds three times, 20 ticks apart, and not a fourth for a note that knows of none of them */
	arena_sync_init(&s);
	arena_sync_rtt(&s, 100);
	for (int i = 0; i < 60; ++i) arena_sync_arrived(&s, 10);
	arena_sync_peer(&s, 4);
	uint32_t at[8], held = 0;
	for (uint32_t w = 0; w < 120; ++w) {
		if (w == 45 || w == 105) arena_sync_peer(&s, 4);
		if (arena_sync_hold(&s, true, 0)) at[held++ & 7] = w;
		else if (w > 60) arena_sync_arrived(&s, 7);
	}
	int lag;
	assert(held == 3 && at[1] - at[0] == ARENA_SYNC_SPREAD && arena_sync_lead(&s, &lead) && lead < ARENA_SYNC_EVEN);
	/* ... and once it knows them, he is taken at his word */
	for (uint32_t w = 0; w < 200; ++w) arena_sync_hold(&s, true, 0);
	arena_sync_peer(&s, 7);
	assert(s.peer_lag == 7 && s.held == 3);
	/* a hitch: the keys that piled up while my game stood still come with no lag, which is no lead of the other's */
	arena_sync_init(&s);
	for (int i = 0; i < 60; ++i) arena_sync_arrived(&s, i >= 30 && i < 48 ? i - 40 : 8);
	assert(arena_sync_lag(&s, &lag) && lag == 8);
	/* frames of my pair owed: a held tick runs them, so nobody sees it, and I hold as long as I lead */
	arena_sync_init(&s);
	arena_sync_rtt(&s, 100);
	assert(arena_sync_hold(&s, false, 1) && !arena_sync_hold(&s, false, 0));   /* (before anything is known: my clock waits) */
	for (int i = 0; i < 60; ++i) arena_sync_arrived(&s, 10);
	arena_sync_peer(&s, 3);
	for (held = 0; held < 60 && arena_sync_hold(&s, false, 5); ++held) {}
	assert(held == 3 && arena_sync_lag(&s, &lag) && lag == 7);
	/* the round trips said for the delay: mean and twice the spread, one a ping */
	ArenaPings p;
	memset(&p, 0, sizeof p);
	assert(arena_pings_latency(&p) == 0);
	arena_pings_note(&p, 50, 1000);
	arena_pings_note(&p, 90, 1500);   /* (within the same ping: not kept) */
	assert(p.n == 1 && arena_pings_latency(&p) == 50);
	arena_pings_note(&p, 70, 3000);
	assert(p.n == 2 && arena_pings_latency(&p) == 80);   /* 60 and twice 10 */
	for (uint32_t t = 5000; t < 40000; t += 2000) arena_pings_note(&p, 60, t);
	assert(p.n == ARENA_SYNC_PINGS && arena_pings_latency(&p) == 60);
	/* the window a frame's cost affords (the Nova's 1.07 ms a battle frame: 9; this machine's 0.9: 10, the most), and the latency said less what it covers */
	assert(arena_window_for(1.07) == 9 && arena_window_for(0.9) == ARENA_WINDOW_MOST && arena_window_for(6.0) == 0 && arena_window_for(0) == 0);
	/* ... and what it reaches to in need: five frames more, fewer where a tick and a half would not do, none without a window */
	assert(arena_reach_for(1.07, 9) == 14 && arena_reach_for(0.9, 10) == 15 && arena_reach_for(2.7, 3) == 7 && arena_reach_for(5.3, 1) == 3);
	assert(arena_reach_for(6.0, 0) == 0 && arena_reach_for(0, 4) == 4 && arena_reach_for(30, 4) == 4);
	/* (the window but a frame: the tick a key waits to be taken, issue #167) */
	assert(arena_ask_ms(100, 0) == 117 && arena_ask_ms(100, 4) == 50 && arena_ask_ms(60, 4) == 10 && arena_ask_ms(50, 4) == 0);
	assert(arena_ask_ms(0, 1) == 0 && arena_ask_ms(16, 1) == 16 && arena_ask_ms(0, 0) == 17);
}

/* A battle through side 1's dropped link (protocol v21, issue #180): from
 * tick `at` both ways' messages lost on the way for 3 ticks, then side 1's
 * link down (its outbox refusing, side 0's to it still lost) until `back`,
 * then its resume. Every frame either side runs still sees both sides'
 * true keys (side_tick's asserts), and both streams go on; side 0's
 * stalled ticks */
static unsigned play_drop(unsigned delay, unsigned latency, uint32_t at, uint32_t back, unsigned ticks) {
	ArenaNetLink net[2];
	Pipe *pipes = calloc(2, sizeof *pipes);
	ArenaInput in[2];
	unsigned stalls = 0;
	for (unsigned side = 0; side < 2; ++side) {
		pipes[side].latency = latency;
		arena_link_net(&net[side], 77, side, delay, pipe_send, &pipes[side]);
		arena_input_init(&in[side], net[side].link.delay);
	}
	for (uint32_t t = 0; t < ticks; ++t) {
		bool losing = t >= at && t < back, down = t >= at + 3 && t < back;
		pipes[0].lose = losing;
		pipes[1].lose = losing && !down;
		pipes[1].full = down;
		arena_link_net_hold(&net[1], down);
		if (t == back) arena_link_net_resumed(&net[1]);
		for (unsigned side = 0; side < 2; ++side) {
			pipes[0].now = pipes[1].now = t;
			pipe_deliver(&pipes[side ^ 1], &net[side]);
			if (side_tick(&net[side], &in[side], side, t) && side == 0) ++stalls;
		}
	}
	/* (both streams whole to the end: every frame run on both sides) */
	assert(in[0].next + delay + latency + 4 >= ticks && in[1].next + delay + latency + 4 >= ticks);
	assert(net[1].resent > 0 && net[1].asks > 0);
	free(pipes);
	return stalls;
}

/* Each player's own delay (protocol v31, issue #180): side s's keys for
 * frame f are f * (s + 3) from the battle's delay on, sampled at tick f -
 * own[s]; each side runs its pair at its tick, a window W on a guess, my
 * own next key guessed where my own delay is 0, a key come otherwise run
 * again from the first frame that read it, as arena.c does. Every frame
 * settles on both sides with every key as sampled; side 0's frames behind
 * its tick at most, once begun (a stall here moves no clock, arena.c's
 * does: so many frames behind are so many stalls there) */
static uint16_t truth(unsigned side, uint32_t frame, unsigned delay) {
	return frame < delay ? 0 : (uint16_t)(frame * (side + 3) & ARENA_KEYS_MASK);
}

static unsigned play_own(unsigned delay, const unsigned own[2], unsigned window, unsigned latency, unsigned ticks, unsigned *rolled) {
	ArenaNetLink net[2];
	Pipe *pipes = calloc(2, sizeof *pipes);
	ArenaInput in[2];
	uint32_t done[2] = { 0, 0 };
	uint16_t ran[2][ARENA_RING][ARENA_LOOKAHEAD][2];
	unsigned behind = 0;
	*rolled = 0;
	for (unsigned side = 0; side < 2; ++side) {
		pipes[side].latency = latency;
		arena_link_net(&net[side], 78, side, delay, pipe_send, &pipes[side]);
		arena_link_net_own(&net[side], own[side], own[side ^ 1]);
		assert(net[side].link.own == own[side] && net[side].link.peer_own == own[side ^ 1]);
		arena_input_init(&in[side], delay);
	}
	for (uint32_t t = 0; t < ticks; ++t)
		for (unsigned side = 0; side < 2; ++side) {
			ArenaLink *l = &net[side].link;
			ArenaInput *i = &in[side];
			pipes[0].now = pipes[1].now = t;
			pipe_deliver(&pipes[side ^ 1], &net[side]);
			l->tick(l);
			uint32_t frame = t + l->own;
			if (frame >= delay) assert(arena_input_put(i, side, frame, truth(side, frame, delay)) == ARENA_PUT_OK && l->send(l, frame, truth(side, frame, delay)));
			uint16_t k;
			while (l->poll(l, i->known[side ^ 1], &k)) assert(arena_input_put(i, side ^ 1, i->known[side ^ 1], k) == ARENA_PUT_OK);
			assert(!l->broken(l));
			uint32_t from = arena_input_wrong(i), until = i->next;
			if (from != ARENA_NO_FRAME) {
				/* (never before a frame settled, never past the window) */
				assert(from >= done[side] && until - from <= window + 1);
				arena_input_rewind(i, from);
				*rolled += side == 0;
				while (i->next < until) {
					uint16_t keys[ARENA_LOOKAHEAD][ARENA_PLAYERS];
					uint32_t n = i->next;
					assert(arena_input_take(i, window, keys));
					for (unsigned a = 0; a < ARENA_LOOKAHEAD; ++a) for (unsigned p = 0; p < 2; ++p) ran[side][n % ARENA_RING][a][p] = keys[a][p];
				}
			}
			for (unsigned c = 0; c < 2 && i->next <= t && arena_input_ready(i, window); ++c) {
				uint16_t keys[ARENA_LOOKAHEAD][ARENA_PLAYERS];
				uint32_t n = i->next;
				assert(arena_input_take(i, window, keys));
				for (unsigned a = 0; a < ARENA_LOOKAHEAD; ++a) for (unsigned p = 0; p < 2; ++p) ran[side][n % ARENA_RING][a][p] = keys[a][p];
			}
			if (side == 0 && t >= 30 && t + 1 - i->next > behind) behind = t + 1 - i->next;
			/* (a frame settled ran with every key as sampled) */
			uint32_t settled = arena_input_settled(i) < i->next ? arena_input_settled(i) : i->next;
			for (; done[side] < settled; ++done[side])
				for (unsigned a = 0; a < ARENA_LOOKAHEAD; ++a) for (unsigned p = 0; p < 2; ++p)
					assert(ran[side][done[side] % ARENA_RING][a][p] == truth(p, done[side] + a, delay));
		}
	/* (both sides settled the battle's frames but the last few) */
	assert(done[0] + 2 * latency + delay + 4 >= ticks && done[1] + 2 * latency + delay + 4 >= ticks);
	free(pipes);
	return behind;
}

static void own_delays(void) {
	unsigned rolled;
	/* (both at the battle's delay, which covers a lag of 2 with a window of 2: as before v31) */
	assert(play_own(2, (unsigned[]){ 2, 2 }, 2, 2, 600, &rolled) == 0);
	/* side 0 at 0: his next key guessed, put right a tick on (his keys change every frame: rolled back every tick) */
	assert(play_own(2, (unsigned[]){ 0, 2 }, 4, 2, 600, &rolled) == 0 && rolled > 500);
	/* both at 0 over a lag of 2 with a window of 4, and side 1 at 1 with the battle's 3 */
	assert(play_own(1, (unsigned[]){ 0, 0 }, 4, 2, 600, &rolled) == 0);
	assert(play_own(3, (unsigned[]){ 0, 1 }, 5, 3, 600, &rolled) == 0);
	/* a window too short for side 1's 0 over a lag of 4: side 0 runs behind its tick, every settled frame still right */
	assert(play_own(1, (unsigned[]){ 1, 0 }, 2, 4, 300, &rolled) >= 2);
}

/* Keys over UDP (protocol v32): each side's datagrams through a relay
 * that loses every `lose`-th one, the WebSocket losing all from `cut` on:
 * every frame of the other's comes, in order, the ones the WebSocket
 * lost by datagram, a lost datagram's keys in the next (each carries
 * what the other lacks); and a datagram's keys taken first are not taken
 * again from the WebSocket */
#define DGRAMS 512
typedef struct {
	struct { uint8_t data[1 + ARENA_UDP_HEAD + 2 * ONLINE_UDP_KEYS_MAX]; size_t size; uint32_t at; } q[DGRAMS];
	unsigned head, tail, sent, seat, lose;
	uint32_t now, latency;
} Dgrams;

static bool dgram_send(void *context, const uint8_t *data, size_t size) {
	Dgrams *d = context;
	if (d->tail - d->head == DGRAMS || size + 1 > sizeof d->q[0].data) return false;
	if (d->lose && ++d->sent % d->lose == 0) return true;
	unsigned i = d->tail++ % DGRAMS;
	d->q[i].data[0] = (uint8_t)d->seat;   /* (the server's: the sending seat first) */
	memcpy(d->q[i].data + 1, data, size);
	d->q[i].size = size + 1;
	d->q[i].at = d->now + d->latency;
	return true;
}

static void udp_keys(void) {
	uint8_t m[64];
	uint32_t lacks[ONLINE_SEATS] = { 0, 9, 0, 0 }, l2[ONLINE_SEATS], f, match;
	uint16_t k[ONLINE_UDP_KEYS_MAX], keys[3] = { 1, 2, 0x3FF };
	unsigned seat, count;
	size_t n = arena_wire_udp_keys(m + 1, sizeof m - 1, 77, lacks, 40, keys, 3);
	m[0] = 1;
	assert(n == ARENA_UDP_HEAD + 6 && arena_wire_read_udp_keys(m, n + 1, &seat, &match, l2, &f, k, &count));
	assert(seat == 1 && match == 77 && l2[1] == 9 && f == 40 && count == 3 && k[2] == 0x3FF);
	assert(!arena_wire_read_udp_keys(m, n, &seat, &match, l2, &f, k, &count));
	assert(!arena_wire_udp_keys(m, sizeof m, 1, lacks, 1, keys, 0));
	for (unsigned lose = 0; lose <= 3; lose += 3) {
		ArenaNetLink net[2];
		Pipe *pipes = calloc(2, sizeof *pipes);
		Dgrams *dg = calloc(2, sizeof *dg);
		for (unsigned side = 0; side < 2; ++side) {
			pipes[side].latency = 3;
			dg[side] = (Dgrams){ .seat = side, .lose = lose, .latency = 2 };
			arena_link_net(&net[side], 77, side, 2, pipe_send, &pipes[side]);
			arena_link_net_udp(&net[side], dgram_send, &dg[side]);
		}
		uint32_t known[2] = { 2, 2 };
		for (uint32_t t = 0; t < 400; ++t)
			for (unsigned side = 0; side < 2; ++side) {
				ArenaLink *l = &net[side].link;
				pipes[0].now = pipes[1].now = dg[0].now = dg[1].now = t;
				/* (the WebSocket's way lost from tick 100 on: both games' messages gone) */
				pipes[0].lose = pipes[1].lose = t >= 100;
				pipe_deliver(&pipes[side ^ 1], &net[side]);
				Dgrams *d = &dg[side ^ 1];
				while (d->head != d->tail && d->q[d->head % DGRAMS].at <= t) {
					unsigned i = d->head++ % DGRAMS;
					assert(arena_link_net_take_udp(&net[side], d->q[i].data, d->q[i].size));
				}
				l->tick(l);
				uint32_t frame = t + 2;
				assert(l->send(l, frame, (uint16_t)(frame * (side + 3) & ARENA_KEYS_MASK)));
				uint16_t v;
				while (l->poll(l, known[side], &v)) {
					assert(v == (uint16_t)(known[side] * ((side ^ 1) + 3) & ARENA_KEYS_MASK));
					++known[side];
				}
				assert(!l->broken(l));
				/* (never more than a tick or two behind, the WebSocket lost or not) */
				if (t > 10) assert(known[side] + 4 >= frame);
			}
		/* (a datagram of a seat not the peer's, another battle's, refused) */
		uint8_t bad[1 + ARENA_UDP_HEAD + 2];
		uint16_t one = 1;
		arena_wire_udp_keys(bad + 1, sizeof bad - 1, 78, lacks, 1, &one, 1);
		bad[0] = 1;
		assert(!arena_link_net_take_udp(&net[0], bad, sizeof bad));
		bad[0] = 0;
		arena_wire_udp_keys(bad + 1, sizeof bad - 1, 77, lacks, 1, &one, 1);
		assert(!arena_link_net_take_udp(&net[0], bad, sizeof bad));
		assert(net[0].by_udp > 300 && net[1].by_udp > 300 && net[0].from[1].lacks > 350);
		free(pipes);
		free(dg);
	}
	/* Party battle over UDP (4 seats): once all seats are live on UDP, redundant TCP
	 * ARENA_INPUT frames are suppressed completely while every frame arrives in order;
	 * and if one seat has no UDP, the other seats' UDP datagrams stay compact instead
	 * of bloating to ONLINE_UDP_KEYS_MAX. */
	{
		ArenaNetLink net[4];
		Pipe *pipes = calloc(4, sizeof *pipes);
		Dgrams *dg = calloc(4, sizeof *dg);
		for (unsigned s = 0; s < 4; ++s) {
			pipes[s].latency = 2;
			dg[s] = (Dgrams){ .seat = s, .latency = 1 };
			arena_link_net(&net[s], 88, 0, 2, pipe_send, &pipes[s]);
			arena_link_net_party(&net[s], s, 4);
			arena_link_net_udp(&net[s], dgram_send, &dg[s]);
		}
		uint32_t known[4][4];
		for (unsigned a = 0; a < 4; ++a) for (unsigned b = 0; b < 4; ++b) known[a][b] = 2;
		for (uint32_t t = 0; t < 200; ++t) {
			for (unsigned s = 0; s < 4; ++s) {
				pipes[s].now = dg[s].now = t;
				for (unsigned o = 0; o < 4; ++o) {
					if (o == s) continue;
					/* Deliver UDP datagrams from seat o to seat s */
					for (unsigned i = dg[o].head; i < dg[o].tail; ++i) {
						unsigned idx = i % DGRAMS;
						if (dg[o].q[idx].at == t)
							assert(arena_link_net_take_udp(&net[s], dg[o].q[idx].data, dg[o].q[idx].size));
					}
				}
				net[s].link.tick(&net[s].link);
				uint32_t frame = t + 2;
				assert(net[s].link.send(&net[s].link, frame, (uint16_t)(frame + s)));
				for (unsigned o = 0; o < 4; ++o) {
					if (o == s) continue;
					uint16_t v;
					while (net[s].link.poll_player(&net[s].link, o, known[s][o], &v)) {
						assert(v == (uint16_t)(known[s][o] + o));
						++known[s][o];
					}
				}
			}
			for (unsigned o = 0; o < 4; ++o)
				while (dg[o].head < dg[o].tail && dg[o].q[dg[o].head % DGRAMS].at <= t) ++dg[o].head;
		}
		/* After the first few ticks before UDP liveness is confirmed, zero TCP ARENA_INPUT should be sent. */
		assert(pipes[0].tail < 10 && net[0].by_udp > 550);
		/* Multi-seat lag notes round-trip positive, zero, and negative values across 4 seats. */
		int16_t sent_lags[ONLINE_SEATS] = { 0, 5, -3, 0 };
		pipes[0].head = pipes[0].tail = 0;
		arena_link_net_send_lags(&net[0], sent_lags, (1u << 1) | (1u << 2) | (1u << 3));
		assert(pipes[0].tail == 1);
		uint8_t seated[ONLINE_MAX_MESSAGE];
		seated[0] = ONLINE_ARENA_SEAT;
		seated[1] = 0;
		memcpy(seated + 2, pipes[0].data[0], pipes[0].size[0]);
		int got_lag = 999;
		assert(arena_link_net_take(&net[1], seated, pipes[0].size[0] + 2) && arena_link_net_seat_lag(&net[1], 0, &got_lag) && got_lag == 5);
		assert(arena_link_net_take(&net[2], seated, pipes[0].size[0] + 2) && arena_link_net_seat_lag(&net[2], 0, &got_lag) && got_lag == -3);
		assert(arena_link_net_take(&net[3], seated, pipes[0].size[0] + 2) && arena_link_net_seat_lag(&net[3], 0, &got_lag) && got_lag == 0);
		free(pipes);
		free(dg);
	}
	/* Mixed UDP/non-UDP 4-seat party: seat 3 never sends UDP, yet seat 0's UDP datagrams
	 * stay small (not bloated to ONLINE_UDP_KEYS_MAX) and seat 3 still gets TCP keys. */
	{
		ArenaNetLink net[4];
		Pipe *pipes = calloc(4, sizeof *pipes);
		Dgrams *dg = calloc(4, sizeof *dg);
		for (unsigned s = 0; s < 4; ++s) {
			arena_link_net(&net[s], 89, 0, 2, pipe_send, &pipes[s]);
			arena_link_net_party(&net[s], s, 4);
			if (s < 3) {
				dg[s] = (Dgrams){ .seat = s, .latency = 1 };
				arena_link_net_udp(&net[s], dgram_send, &dg[s]);
			}
		}
		size_t max_dg = 0;
		for (uint32_t t = 0; t < 120; ++t) {
			for (unsigned s = 0; s < 3; ++s) {
				dg[s].now = t;
				for (unsigned o = 0; o < 3; ++o) {
					if (o == s) continue;
					for (unsigned i = dg[o].head; i < dg[o].tail; ++i) {
						unsigned idx = i % DGRAMS;
						if (dg[o].q[idx].at == t)
							assert(arena_link_net_take_udp(&net[s], dg[o].q[idx].data, dg[o].q[idx].size));
					}
				}
			}
			for (unsigned s = 0; s < 4; ++s) {
				net[s].link.tick(&net[s].link);
				assert(net[s].link.send(&net[s].link, t + 2, (uint16_t)t));
			}
			if (t > 20 && dg[0].tail > dg[0].head) {
				size_t sz = dg[0].q[(dg[0].tail - 1) % DGRAMS].size;
				if (sz > max_dg) max_dg = sz;
			}
			for (unsigned o = 0; o < 3; ++o)
				while (dg[o].head < dg[o].tail && dg[o].q[dg[o].head % DGRAMS].at <= t) ++dg[o].head;
			pipes[0].head = pipes[0].tail = 0;
		}
		/* Compact UDP datagrams: 1 (seat) + ARENA_UDP_HEAD (25) + <= 4 keys (8 bytes) = 34 bytes, far below 154 bytes. */
		assert(max_dg > 0 && max_dg <= 1 + ARENA_UDP_HEAD + 8);
		free(pipes);
		free(dg);
	}
}

static void link_net(void) {
	/* a delay past the lookahead and the one way never waits; one short
	 * of it waits */
	assert(play_net(6, 2, 900) == 0);
	assert(play_net(6, 3, 300) == 0);
	assert(play_net(ARENA_DELAY_MIN + 1, 0, 300) == 0);   /* (side 1 sends after side 0 has run its tick) */
	assert(play_net(4, 4, 600) > 0);
	/* (a 2v2's four seats: every stream in order on every game, the readies and hashes said against all four) */
	play_four(6, 2, 600, 4);
	play_four(3, 5, 400, 2);
	/* (a dropped link held through: 40 ticks down, 2 seconds, then the battle goes on) */
	assert(play_drop(6, 2, 300, 340, 900) > 0);
	assert(play_drop(2, 1, 120, 300, 900) > 0);
	/* another battle's message, a gap */
	ArenaNetLink l;
	Pipe *p = calloc(1, sizeof *p);
	arena_link_net(&l, 5, 1, 6, pipe_send, p);
	uint8_t m[ONLINE_MAX_MESSAGE];
	uint16_t keys[2] = { 1, 2 };
	size_t n = arena_wire_input(m, sizeof m, 9, 6, keys, 2);
	assert(!arena_link_net_take(&l, m, n) && !l.link.broken(&l.link));
	/* (v21: a gap's keys dropped, the first missing asked for again, once a while; its keys again taken from the first new) */
	n = arena_wire_input(m, sizeof m, 5, 7, keys, 2);
	assert(arena_link_net_take(&l, m, n) && !l.link.broken(&l.link) && l.from[0].next == 6 && p->tail == 1);
	uint32_t asked_match, asked_frame;
	uint64_t asked;
	assert(arena_wire_read_hash(p->data[0], p->size[0], &asked_match, &asked_frame, &asked) && asked_frame == ARENA_NET_HAVE && asked == 6);
	assert(arena_link_net_take(&l, m, n) && p->tail == 1);   /* (asked once: the next ARENA_NET_ASK ticks on) */
	for (unsigned t = 0; t < ARENA_NET_ASK; ++t) l.link.tick(&l.link);
	assert(arena_link_net_take(&l, m, n) && p->tail == 2);
	n = arena_wire_input(m, sizeof m, 5, 6, keys, 2);
	assert(arena_link_net_take(&l, m, n) && l.from[0].next == 8);
	uint16_t again[3] = { 2, 3, 4 };
	n = arena_wire_input(m, sizeof m, 5, 7, again, 3);
	assert(arena_link_net_take(&l, m, n) && l.from[0].next == 10 && l.from[0].keys[7] == 2 && l.from[0].keys[9] == 4);
	n = arena_wire_input(m, sizeof m, 5, 6, keys, 2);
	assert(arena_link_net_take(&l, m, n) && l.from[0].next == 10 && !l.link.broken(&l.link));
	p->head = p->tail = 0;
	/* my keys: in order, once each, a frame a message */
	arena_link_net(&l, 5, 0, 6, pipe_send, p);
	assert(l.link.send(&l.link, 6, 1) && !l.link.send(&l.link, 6, 1) && !l.link.send(&l.link, 8, 1));
	assert(p->tail == 1 && p->size[0] == ARENA_INPUT_HEAD + 2);
	/* ... the outbox full: kept, and sent together once it has room */
	p->full = true;
	for (uint32_t f = 7; f < 10; ++f) assert(l.link.send(&l.link, f, (uint16_t)f) && !l.link.broken(&l.link));
	p->full = false;
	assert(l.link.send(&l.link, 10, 10) && p->tail == 2 && p->size[1] == ARENA_INPUT_HEAD + 8);
	uint32_t match, frame;
	unsigned count;
	uint16_t got[ONLINE_ARENA_INPUT_MAX];
	assert(arena_wire_read_input(p->data[1], p->size[1], &match, &frame, got, &count) && frame == 7 && count == 4 && got[3] == 10);
	/* ... and full for as many frames as a message holds and more (a link down, v21): kept, and sent once it has room */
	p->full = true;
	for (uint32_t f = 11; f < 11 + 3 * ONLINE_ARENA_INPUT_MAX; ++f) assert(l.link.send(&l.link, f, (uint16_t)f) && !l.link.broken(&l.link));
	p->full = false;
	l.link.tick(&l.link);
	assert(p->tail == 5 && arena_wire_read_input(p->data[4], p->size[4], &match, &frame, got, &count) && frame == 27 && count == 8 && got[7] == 34);
	/* ... asked for again from a frame (the other's ARENA_NET_HAVE, my seat's): sent again from there */
	uint8_t have[ARENA_HASH_BYTES];
	assert(arena_wire_hash(have, 5, ARENA_NET_HAVE, (uint64_t)1 << 32 | 20) && arena_link_net_take(&l, have, sizeof have) && p->tail == 5);   /* (another seat's) */
	assert(arena_wire_hash(have, 5, ARENA_NET_HAVE, 20) && arena_link_net_take(&l, have, sizeof have) && p->tail == 7 && l.resent == 15);
	assert(arena_wire_read_input(p->data[5], p->size[5], &match, &frame, got, &count) && frame == 20 && count == 8 && got[0] == 20);
	/* ... from a frame no longer kept: broken, saying so */
	for (uint32_t f = 35; f < 35 + ARENA_NET_PEER; ++f) assert(l.link.send(&l.link, f, 0));
	assert(arena_wire_hash(have, 5, ARENA_NET_HAVE, 20) && arena_link_net_take(&l, have, sizeof have) && strstr(l.link.broken(&l.link), "late"));
	/* ... and held back past what is kept: broken */
	arena_link_net(&l, 5, 0, 6, pipe_send, p);
	p->full = true;
	for (uint32_t f = 6; f < 6 + ARENA_NET_PEER; ++f) assert(l.link.send(&l.link, f, 0));
	assert(!l.link.send(&l.link, 6 + ARENA_NET_PEER, 0) && strstr(l.link.broken(&l.link), "sent"));
	p->full = false;
	/* the connection gone: broken at once */
	arena_link_net(&l, 5, 0, 6, pipe_send, p);
	arena_link_net_lost(&l, "gone");
	assert(!strcmp(l.link.broken(&l.link), "gone"));
	/* (issue #1033) a seat's ask for my keys again has my hashes kept said again with them: one written to his socket
	 * after his link was lost, before the server knew, comes again */
	arena_link_net(&l, 5, 0, 6, pipe_send, p);
	for (uint32_t f = 6; f < 130; ++f) assert(l.link.send(&l.link, f, 0));
	l.link.send_hash(&l.link, 60, 0x60);
	l.link.send_hash(&l.link, 120, 0x120);
	p->head = p->tail = 0;
	assert(arena_wire_hash(have, 5, ARENA_NET_HAVE, 100) && arena_link_net_take(&l, have, sizeof have));
	unsigned hashes = 0;
	for (unsigned i = p->head; i < p->tail; ++i) {
		uint64_t said;
		if (arena_wire_read_hash(p->data[i % PIPE], p->size[i % PIPE], &match, &frame, &said))
			hashes |= (unsigned)(frame == 60 && said == 0x60) | (unsigned)(frame == 120 && said == 0x120) << 1;
	}
	assert(hashes == 3);
	/* ... and at his end each kept once, in its frame's order, the newest last (surely_had reads it), however they came */
	ArenaNetLink to;
	arena_link_net(&to, 5, 1, 6, pipe_send, p);
	uint64_t kept;
	const uint32_t order[] = { 120, 60, 120, 180, 60 };
	for (unsigned i = 0; i < sizeof order / sizeof *order; ++i)
		assert(arena_wire_hash(have, 5, order[i], 0x1000 + order[i]) && arena_link_net_take(&to, have, sizeof have));
	assert(to.from[0].nhashes == 3 && to.from[0].hashes[0].frame == 60 && to.from[0].hashes[2].frame == 180);
	assert(to.link.poll_hash(&to.link, 60, &kept) && kept == 0x1000 + 60);
	/* ... full, the oldest goes; one older than every kept is not kept */
	for (uint32_t f = 240; f < 240 + 60 * ARENA_NET_HASHES; f += 60)
		assert(arena_wire_hash(have, 5, f, f) && arena_link_net_take(&to, have, sizeof have));
	assert(to.from[0].nhashes == ARENA_NET_HASHES && to.from[0].hashes[0].frame == 240);
	assert(arena_wire_hash(have, 5, 60, 0x60) && arena_link_net_take(&to, have, sizeof have) && to.from[0].hashes[0].frame == 240);
	free(p);
}

/* the folders that hold chips, and the carried MegaMan's folder (every
 * NetBattle by full rules: his Souls and BN5's chips go) */
static void formats(void) {
	static OnlineLoadout l, out;
	memset(&l, 0, sizeof l);
	for (unsigned i = 0; i < BN6_FOLDER_ENTRIES; ++i) {
		l.folders[0][i] = (uint16_t)(411 | 12u << CHIP_ID_BITS);      /* BN5's MrkCan1 M */
		l.folders[1][i] = (uint16_t)(1 + i);                 /* BN6's own, in A */
	}
	l.folders[0][3] = 5;
	l.regulars[1] = 4; l.tags[1][0] = 2; l.tags[1][1] = 7;
	l.souls = 0x21;
	l.pack[411][0] = 3; l.pack[214][1] = 1; l.pack[5][2] = 2;
	assert(arena_folders_fitting(&l) == 3u);
	l.folders[1][0] = 0xFFFF;
	for (unsigned i = 1; i < BN6_FOLDER_ENTRIES; ++i) l.folders[1][i] = 0;
	assert(arena_folders_fitting(&l) == 1u);
	for (unsigned i = 0; i < BN6_FOLDER_ENTRIES; ++i) l.folders[1][i] = (uint16_t)(1 + i);
	arena_format_carry(&l, 1, &out);
	assert(!memcmp(out.folder, l.folders[1], sizeof out.folder) && out.regular == 4 && out.tag[0] == 2 && out.tag[1] == 7);
	assert(out.souls == 0x21 && out.pack[411][0] == 3 && out.pack[214][1] == 1 && out.pack[5][2] == 2);
	arena_format_carry(&l, 0, &out);
	assert(out.souls == 0x21 && out.pack[411][0] == 3 && out.folder[0] == (411 | 12u << CHIP_ID_BITS));
	/* (what full rules carry, both games check alike) */
	char why[160];
	out.max_hp = 100;
	assert(arena_loadout_check(&out, why, sizeof why));
}

/* the stands (issue #128): their messages as the server's protocol.py packs them */
static void stands(void) {
	ArenaReport r = { .hp = { 80, 0 }, .max_hp = { 100, 100 }, .chip = { 54, 1 }, .used = { 2, 1 }, .winner = 1 };
	uint8_t m[ONLINE_MAX_MESSAGE];
	assert(stands_wire_status(m, 7, &r) == ONLINE_ARENA_STATUS_BYTES && m[0] == ONLINE_ARENA_STATUS && m[4] == 7);
	assert(m[5] == 0 && m[6] == 80 && m[8] == 100 && m[14] == 54 && m[17] == 2 && m[19] == 1);
	ArenaReport bad = r;
	bad.hp[1] = 101;
	assert(!stands_wire_status(m, 7, &bad) && !stands_wire_status(m, 0, &r));
	bad = r;
	bad.chip[0] = ONLINE_CHIP_LAST + 1;
	assert(!stands_wire_status(m, 7, &bad));
	assert(stands_wire_watch(m, WATCH_ACT_WATCH, 9) == ONLINE_WATCH_BYTES && m[0] == ONLINE_WATCH && m[1] == 1 && m[5] == 9);
	assert(!stands_wire_watch(m, 3, 9) && !stands_wire_watch(m, WATCH_ACT_STOP, 0));
	/* STANDS: one battle on, its report */
	uint8_t s[2 + ONLINE_STANDS_ENTRY_BYTES] = { ONLINE_STANDS, 1 };
	uint8_t *e = s + 2;
	e[3] = 7; e[7] = 1; e[11] = 2;
	memcpy(e + 12, "Alpha", 5);
	memcpy(e + 28, "Beta", 4);
	e[44] = STANDS_FIGHTING; e[45] = 2; e[46] = 3;
	e[48] = 80; e[50] = 100; e[52] = 20; e[54] = 100; e[56] = 54; e[58] = 1; e[59] = 2; e[60] = 1;
	e[62] = 2;   /* (v12: a Team NetBattle's bout 2) */
	StandsEntry got[ONLINE_STANDS_MAX];
	assert(stands_wire_read(s, sizeof s, got) == 1 && got[0].match == 7 && got[0].side[0] == 1 && got[0].side[1] == 2);
	assert(!strcmp(got[0].name[0], "Alpha") && !strcmp(got[0].name[1], "Beta") && got[0].watchers == 2 && got[0].cheers == 3);
	assert(got[0].report.hp[0] == 80 && got[0].report.hp[1] == 20 && got[0].report.chip[0] == 54 && got[0].report.used[0] == 2);
	assert(got[0].bout == 2 && ONLINE_STANDS_ENTRY_BYTES == 63);
	assert(stands_wire_read(s, sizeof s - 1, got) < 0);
	e[44] = 9;
	assert(stands_wire_read(s, sizeof s, got) < 0);
	/* WATCH_STATE, WATCH_KEYS, WATCH_RELAY */
	uint8_t st[ONLINE_WATCH_STATE_BYTES] = { ONLINE_WATCH_STATE, WATCH_ON, 0, 0, 0, 7, 0, 0, 0, 1, 0, 0, 0, 2, 6 };
	WatchState w;
	assert(stands_wire_state(st, sizeof st, &w) && w.match == 7 && w.side[1] == 2 && w.delay == 6);
	st[1] = 3;
	assert(!stands_wire_state(st, sizeof st, &w));
	uint8_t k[ONLINE_WATCH_KEYS_HEAD + 4] = { ONLINE_WATCH_KEYS, 0, 0, 0, 7, 1, 0, 0, 0, 6, 0, 2, 0x01, 0x02, 0x03, 0xFF };
	uint32_t match, first;
	unsigned side, count;
	const uint8_t *keys;
	assert(stands_wire_keys(k, sizeof k, &match, &side, &first, &keys, &count) && match == 7 && side == 1 && first == 6 && count == 2);
	assert(!stands_wire_keys(k, sizeof k - 1, &match, &side, &first, &keys, &count));
	uint8_t hashed[2 + ARENA_HASH_BYTES] = { ONLINE_WATCH_RELAY, 0 };
	assert(arena_wire_hash(hashed + 2, 7, 59, 0x1234));
	const uint8_t *inner;
	size_t n;
	assert(stands_wire_relay(hashed, sizeof hashed, &side, &inner, &n) && side == 0 && n == ARENA_HASH_BYTES && inner[0] == ONLINE_ARENA_HASH);
	hashed[2] = ONLINE_ARENA_INPUT;
	assert(!stands_wire_relay(hashed, sizeof hashed, &side, &inner, &n));
}

/* a watched battle's keys: from the first frame, a stretch known left, a gap refused */
static void watch_keys(void) {
	WatchKeys w = { 0 };
	uint8_t be[2 * 300];
	for (unsigned i = 0; i < 300; ++i) { be[2 * i] = (uint8_t)(i >> 8 | 0xFC); be[2 * i + 1] = (uint8_t)i; }
	assert(watch_keys_put(&w, 0, 0, be, 6) && watch_keys_runnable(&w) == 0);
	assert(watch_keys_put(&w, 1, 0, be, 4) && watch_keys_runnable(&w) == 3);
	assert(!watch_keys_put(&w, 1, 5, be, 1));   /* (frame 4 missing) */
	assert(watch_keys_put(&w, 1, 2, be, 300) && w.known[1] == 302 && watch_keys_runnable(&w) == 5);
	assert(watch_keys_put(&w, 0, 6, be + 12, 294) && watch_keys_runnable(&w) == 299);
	uint16_t out[ARENA_LOOKAHEAD][ARENA_PLAYERS];
	watch_keys_take_all(&w, 4, out);
	/* (the keys' ten bits: the top six of the byte pair dropped; a battle of two's partners released) */
	assert(out[0][0] == 4 && out[0][1] == 2 && out[1][0] == 5 && out[1][1] == 3 && !out[0][2] && !out[1][3]);
	watch_keys_free(&w);
	assert(!w.known[0] && !w.keys[0]);
	/* (a 2v2's four seats, v15: runnable once all four are known, a partner's sixteen bits kept) */
	watch_keys_seats(&w, ARENA_PLAYERS);
	for (unsigned seat = 0; seat < 4; ++seat) assert(watch_keys_put(&w, seat, 0, be, seat == 3 ? 4 : 10));
	assert(watch_keys_runnable(&w) == 3 && !watch_keys_put(&w, 4, 0, be, 1));
	uint16_t all[ARENA_LOOKAHEAD][ARENA_PLAYERS];
	watch_keys_take_all(&w, 1, all);
	assert(all[0][0] == 1 && all[0][3] == 0xFC01 && all[1][2] == 0xFC02);
	watch_keys_free(&w);
}

/* the report off the player objects: a chip counted as it gives way under a chip's action, a charged shot not */
static void report(void) {
	ArenaReport r = { 0 };
	ReportSeen seen = { 0 };
	stands_report_side(&r, &seen, 0, 100, 100, 0x08, 54);
	stands_report_side(&r, &seen, 0, 100, 100, 0x12, 0xFFFF);
	assert(r.used[0] == 1 && r.chip[0] == 54);
	stands_report_side(&r, &seen, 0, 100, 100, 0x08, 0xFFFF);
	stands_report_side(&r, &seen, 0, 100, 100, 0x16, 0xFFFF);
	assert(r.used[0] == 1);
	stands_report_side(&r, &seen, 1, 120, 100, 0x08, 1);
	assert(r.hp[1] == 100 && r.max_hp[1] == 100 && !r.used[1]);
}

/* the PET's words on the Arena's screens (issue #167): every stop names
 * no frame, the other's named where he is the cause; the set's score, mine
 * first; a carried MegaMan's Crosses and Souls by name, "---" none */
static void pet_text(void) {
	for (int why = ARENA_STOP_ERROR; why <= ARENA_STOP_MEMORY; ++why) {
		const char *s = arena_stop_line((ArenaStop)why, "Alpha");
		assert(*s && !strstr(s, "frame") && !strstr(s, "lag") && !strstr(s, "delay"));
	}
	assert(strstr(arena_stop_line(ARENA_STOP_LEFT, "Alpha"), "Alpha left"));
	assert(strstr(arena_stop_line(ARENA_STOP_SILENT, "Alpha"), "Alpha's PET"));
	assert(!strcmp(arena_score(2, 1), "2 - 1"));
	assert(!strcmp(arena_crosses_named(0x5), "Heat Slash"));
	assert(!strcmp(arena_souls_named(0x21), "Colonel Toad"));
	assert(!strcmp(arena_souls_named(0), arena_none));
	assert(strstr(arena_waiting_for("Beta"), "Beta's PET"));
}

/* a partner's outbox (team_outbox.h): a turn's nine messages and room to spare, first in first out round its end, a push past
 * it refused and nothing written, then taken again once one has gone out (the wait's limit's "no picks" so never lost) */
static uint8_t outbox_ram[0x40];
static uint8_t ob_read8(void *c, uint32_t at) { (void)c; return outbox_ram[at]; }
static void ob_write8(void *c, uint32_t at, uint8_t v) { (void)c; outbox_ram[at] = v; }

static void outbox(void) {
	const TeamMem m = { ob_read8, ob_write8, NULL };
	const uint32_t room = 0x20;
	uint16_t v;
	assert(TEAM_OUTBOX >= 9 + 3 && TEAM_OUTBOX_SIZE <= 0x1A);
	assert(!team_outbox_pop(&m, room, &v));
	for (unsigned turn = 0; turn < 3; ++turn) {            /* (three turns' worth: the entries go round) */
		for (uint16_t k = 0; k < 9; ++k) assert(team_outbox_push(&m, room, (uint16_t)(0x8000u | turn << 8 | k)));
		for (uint16_t k = 0; k < 9; ++k) assert(team_outbox_pop(&m, room, &v) && v == (0x8000u | turn << 8 | k));
	}
	for (uint16_t k = 0; k < TEAM_OUTBOX; ++k) assert(team_outbox_push(&m, room, (uint16_t)(0x9000u + k)));
	uint8_t before[sizeof outbox_ram];
	memcpy(before, outbox_ram, sizeof before);
	assert(!team_outbox_push(&m, room, 0x8000u));          /* (full: refused, the RAM as it was) */
	assert(!memcmp(before, outbox_ram, sizeof before) && team_outbox_count(&m, room) == TEAM_OUTBOX);
	assert(team_outbox_pop(&m, room, &v) && v == 0x9000u);
	assert(team_outbox_push(&m, room, 0x8000u));           /* (the limit's "no picks" taken once one went out) */
	for (uint16_t k = 1; k < TEAM_OUTBOX; ++k) assert(team_outbox_pop(&m, room, &v) && v == 0x9000u + k);
	assert(team_outbox_pop(&m, room, &v) && v == 0x8000u && !team_outbox_count(&m, room));
	for (uint32_t at = 0; at < room; ++at) assert(!outbox_ram[at]);   /* (another room untouched) */
}

/* a partner's messages checked (team_check.h): BN6's picks (the hand dealt, once each, one code with '*' or one chip, five at
 * most), the forms his MegaMan holds, his Souls once a battle, ColonelSoul's chip, and a Program Advance against made-up
 * lists in BN6's recipe layout (n, kind, its id, its chips) */
#define E(chip, code) ((uint16_t)((chip) | (code) << CHIP_ID_BITS))
static uint8_t pa_rom[0x80];
static uint32_t pa_read(void *c, uint32_t at, unsigned bytes) {
	(void)c;
	at -= 0x08000000u;
	uint32_t v = 0;
	for (unsigned i = 0; i < bytes; ++i) v |= (uint32_t)pa_rom[at + i] << 8 * i;
	return v;
}

static void checks(void) {
	const uint16_t hand[10] = { E(1, 0), E(1, 1), E(1, 2), E(12, 0), E(5, 26), E(7, 3), E(1, 26), E(9, 0), E(9, 0), E(9, 0) };
	const uint8_t cannons[3] = { 0, 1, 2 }, code_a[3] = { 0, 3, 4 }, mixed[2] = { 1, 3 }, star[3] = { 6, 3, 7 };
	const uint8_t twice[2] = { 1, 1 }, past[1] = { 5 }, six[6] = { 0, 1, 2, 6, 3, 4 };
	assert(!team_check_picks(hand, 10, cannons, 3));       /* (one chip, three codes) */
	assert(!team_check_picks(hand, 10, code_a, 3));        /* (one code, '*' with it) */
	assert(!team_check_picks(hand, 10, star, 3));          /* ('*' first, then A) */
	assert(team_check_picks(hand, 10, mixed, 2));          /* (Cannon B and HiCannon A: neither) */
	assert(team_check_picks(hand, 10, twice, 2) && team_check_picks(hand, 5, past, 1) && team_check_picks(hand, 10, six, 6));
	assert(!team_check_picks(hand, 10, cannons, 0));
	const uint8_t emblem[3] = { 11, 0, 1 };                 /* (the Beast Out emblem among the picks: passed over) */
	assert(!team_check_picks(hand, 10, emblem, 3));
	const TeamAllowed heat_beast = { 1u << 0, 1u << 2, true }, none = { 0, 0, false };
	assert(!team_check_form(1, &heat_beast) && team_check_form(2, &heat_beast) && !team_check_form(11, &heat_beast));
	assert(!team_check_form(13, &heat_beast) && team_check_form(14, &heat_beast) && team_check_form(11, &none));
	assert(!team_check_form(8, &heat_beast) && team_check_form(8, &none) && team_check_form(23, &heat_beast));
	assert(!team_check_soul(9, 0, 2, &heat_beast, 0) && team_check_soul(9, 0, 2, &heat_beast, 1u << 9));
	assert(!team_check_soul(9, 1, 2, &heat_beast, 1u << 9) && team_check_soul(7, 0, 0, &heat_beast, 0));
	assert(team_check_soul(9, 0, -1, &heat_beast, 0) && team_check_soul(13, 0, 2, &heat_beast, 0));
	assert(!team_check_soul_chip(7, true, hand, 10) && team_check_soul_chip(7, false, hand, 10) && team_check_soul_chip(9, true, hand, 7));
	/* (two lists: the first a kind-4 recipe, Cannon Cannon HiCannon into 320; the second a kind-0 one, three Cannon in a row
	 * into 336) */
	memset(pa_rom, 0, sizeof pa_rom);
	const uint8_t recipes[] = { 3, 4, 0x40, 0x01, 1, 0, 1, 0, 12, 0, 3, 0, 0x50, 0x01, 1, 0 };
	memcpy(pa_rom + 0x40, recipes, sizeof recipes);
	pa_rom[0x00] = 0x40; pa_rom[0x03] = 0x08;               /* (list 1 at +0: its one recipe at +0x40, then 0) */
	pa_rom[0x10] = 0x4A; pa_rom[0x13] = 0x08;               /* (list 2 at +0x10: the recipe at +0x4A) */
	const uint32_t lists[2] = { 0x08000000u, 0x08000010u };
	const uint16_t kind4[3] = { E(1, 0), E(1, 0), E(12, 0) }, row[3] = { E(1, 1), E(1, 26), E(1, 3) };
	const uint16_t gap[3] = { E(1, 1), E(1, 3), E(1, 4) }, stars[3] = { E(1, 26), E(1, 26), E(1, 3) };
	assert(!team_check_pa(pa_read, NULL, lists, 320, kind4, 3) && team_check_pa(pa_read, NULL, lists, 336, kind4, 3));
	assert(!team_check_pa(pa_read, NULL, lists, 336, row, 3) && team_check_pa(pa_read, NULL, lists, 336, gap, 3));
	assert(team_check_pa(pa_read, NULL, lists, 336, stars, 3) && team_check_pa(pa_read, NULL, lists, 320, kind4, 2));
}

int main(int argc, char **argv) {
	if (argc > 1 && !strcmp(argv[1], "--links")) { arena_pace_table(); return 0; }
	pet_text();
	formats();
	buffer();
	guesses();
	four_streams();
	local_partners();
	link_latency();
	check();
	install();
	wire();
	loadout_bytes();
	own_delays();
	udp_keys();
	link_net();
	sync();
	test_arena_pace();
	stands();
	watch_keys();
	report();
	outbox();
	checks();
	puts("test_arena: ok");
	return 0;
}
