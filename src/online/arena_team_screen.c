/* --dev arena2v2: a partner's own Custom screen, BN6's own (arena_team_screen.h). */
#include "arena_team_screen.h"

#include <stdio.h>
#include <stdlib.h>

#include <SDL.h>

#include <mgba/core/core.h>

#include "arena_loadout.h"
#include "arena_pair.h"
#include "arena_team_custom.h"
#include "arena_team_navi.h"
#include "bn6.h"
#include "emu.h"
#include "hook.h"
#include "soullife.h"
#include "soulunite.h"
#include "xinstall_log.h"

#define NONE16  0xFFFFu
#define CROSSES 5   /* Gregar's, their flags from BN6_FLAG_HEAT_CROSS on */

struct TeamScreen {
	ArenaPair *pair;         /* the plain copy, both GBAs on their own cable */
	ArenaPairSnap *snap;     /* the pair copied each turn */
	unsigned side;           /* his side's GBA there */
	bool open;               /* a turn under way, his OK not yet pressed */
	uint8_t mode;            /* BN6_CUSTOM_MODE the frame before */
	bool pa;                 /* his OK made a Program Advance: his hand read once BN6 has shown it */
	uint16_t built[BN6_HAND_MAX];   /* the hand BN6 built at his last OK (its chips), */
	uint16_t pa_id;          /* ... the Program Advance in it (0 none) */
	uint8_t crosses;         /* his own Crosses (bit i Gregar's Cross i, BN6_FLAG_HEAT_CROSS's order) */
	uint32_t used;           /* ... those he has chosen this battle (BN6_CROSSES_USED's), kept from his last OK */
	double ms, worst, copy, copy_worst;
	unsigned frames, copies;
	/* a party's (team_screen_one): one core, no cable */
	struct mCore *one;
	ArenaCoreSnap *one_snap;
	uint32_t one_video[ARENA_W * ARENA_H];
};

/* the GBA his screen runs on */
static struct mCore *gba(const TeamScreen *s) { return s->one ? s->one : arena_pair_core(s->pair, s->side); }

static uint32_t core_read32(void *context, uint32_t address) {
	struct mCore *c = context;
	return c->rawRead32(c, address, -1);
}

static void core_write8(void *context, uint32_t address, uint8_t value) {
	struct mCore *c = context;
	c->rawWrite8(c, address, -1, value);
}

/* mark the partner's deck chips owned on his Custom screen core so BN6 does not substitute blank chip 389 */
static void mark_deck(struct mCore *c, const uint16_t *deck, unsigned n) {
	ArenaMemory m = { core_read32, core_write8, c };
	arena_loadout_mark_chips(&m, deck, n);
}

static double since(uint64_t t) {
	return (double)(SDL_GetPerformanceCounter() - t) * 1000.0 / (double)SDL_GetPerformanceFrequency();
}

TeamScreen *team_screen_new(const uint8_t *rom, size_t size, ArenaPair *pair, unsigned side, unsigned souls) {
	TeamScreen *s = calloc(1, sizeof *s);
	if (!s || !pair) { free(s); return NULL; }
	s->side = side & 1u;
	uint8_t *state[2] = { NULL, NULL };
	size_t n[2] = { 0, 0 };
	for (unsigned g = 0; g < 2; ++g) state[g] = arena_core_save(arena_pair_core(pair, g), &n[g]);
	const uint8_t *from[2] = { state[0], state[1] };
	/* (his Souls held: UNITE offered by BN5's installs' hooks on his side's GBA there, as on his lead's; none, no hook at all) */
	if (state[0] && state[1])
		s->pair = souls && soulunite_ready() ? arena_pair_open_screen(rom, size, from, n, s->side, souls) : arena_pair_open_plain(rom, size, from, n);
	free(state[0]);
	free(state[1]);
	if (s->pair) s->snap = arena_pair_snap_new(pair);
	if (!s->pair || !s->snap) { team_screen_free(s); return NULL; }
	/* (his side's picture alone: the other GBA's is never shown) */
	arena_pair_draw(s->pair, 1u << s->side);
	return s;
}

void team_screen_free(TeamScreen *s) {
	if (!s) return;
	arena_pair_snap_free(s->snap);
	arena_pair_close(s->pair);
	arena_core_snap_free(s->one_snap);
	if (s->one) {
		emu_audio_drop_from(s->one);
		hook_detach(s->one);
		arena_core_free(s->one);
	}
	free(s);
}

TeamScreen *team_screen_one(const uint8_t *rom, size_t size, const uint8_t *field_rom, size_t field_size) {
	TeamScreen *s = calloc(1, sizeof *s);
	if (!s) return NULL;
	/* (the field's ROM copy and the installs' hooks, as the party's core has them: BN5's and BN4's chips drawn as there) */
	s->one = arena_core_new(rom, size, s->one_video, true);
	if (!s->one || !arena_core_rom(s->one, field_rom, field_size) || !hook_core(s->one) || !xlog_hook_core(s->one) ||
		!(s->one_snap = arena_core_snap_new(s->one))) {
		team_screen_free(s);
		return NULL;
	}
	return s;
}

/* Only in the screen copy. BN6 reads the first actor for the HP box
 * and for the power of chips like NumberBall and Muramasa. */
static void screen_hp(struct mCore *c, unsigned side, unsigned hp, unsigned max) {
	uint32_t lead = (uint32_t)c->rawRead32(c, BN6_BATTLE_PLAYERS + side * BN6_BATTLE_PLAYER_STEP, -1);
	if (!lead || !max) return;
	c->rawWrite16(c, lead + BN6_T1_HP, -1, (uint16_t)hp);
	c->rawWrite16(c, lead + BN6_T1_MAX_HP, -1, (uint16_t)max);
}

bool team_screen_open_one(TeamScreen *s, struct mCore *field, unsigned p, const uint16_t *deck, unsigned n, unsigned hp, unsigned max) {
	uint64_t t = SDL_GetPerformanceCounter();
	uint8_t rec[BN6_BATTLE_NAVI_SIZE];
	bool own = arena_team_navi_record(field, p, rec);
	if (!arena_core_snap_save(field, s->one_snap) || !arena_core_snap_load(s->one, s->one_snap)) return false;
	struct mCore *c = s->one;
	for (unsigned i = 0; i < BN6_DECK_SIZE; ++i) c->rawWrite16(c, BN6_BATTLE_DECK + 2 * i, -1, (uint16_t)(i < n ? deck[i] : NONE16));
	mark_deck(c, deck, n);
	/* (his own record as side 0's battle NaviStats there: BN6's screen deals his hand by his own Custom level) */
	for (unsigned i = 0; own && i < BN6_BATTLE_NAVI_SIZE; ++i) c->rawWrite8(c, BN6_BATTLE_NAVI + i, -1, rec[i]);
	screen_hp(c, 0, hp, max);   /* issue #757 */
	/* (the Custom screen's phase at its first step: BN6 sets the screen up anew the next frame, its hand dealt from the deck) */
	c->rawWrite8(c, BN6_BATTLE_STEP, -1, 0);
	double took = since(t);
	s->copy += took;
	if (took > s->copy_worst) s->copy_worst = took;
	++s->copies;
	s->open = true;
	s->pa = false;
	s->mode = (uint8_t)c->rawRead8(c, BN6_CUSTOM_MODE, -1);
	return true;
}

unsigned team_screen_one_hp(const TeamScreen *s) {
	struct mCore *c = s->one;
	uint32_t lead = c ? (uint32_t)c->rawRead32(c, BN6_BATTLE_PLAYERS, -1) : 0;
	return lead ? (unsigned)(uint16_t)c->rawRead16(c, lead + BN6_T1_HP, -1) : 0;
}

bool team_screen_open(TeamScreen *s, ArenaPair *pair, const uint16_t *deck, unsigned n) {
	uint64_t t = SDL_GetPerformanceCounter();
	if (!arena_pair_save(pair, s->snap) || !arena_pair_load(s->pair, s->snap)) return false;
	struct mCore *c = arena_pair_core(s->pair, s->side);
	for (unsigned i = 0; i < BN6_DECK_SIZE; ++i) c->rawWrite16(c, BN6_BATTLE_DECK + 2 * i, -1, (uint16_t)(i < n ? deck[i] : NONE16));
	mark_deck(c, deck, n);
	/* (his own record as his side's battle NaviStats there: BN6's screen deals his hand by his own Custom level, his NaviCust's) */
	uint8_t rec[BN6_BATTLE_NAVI_SIZE];
	if (arena_team_navi_record(c, s->side, rec))
		for (unsigned i = 0; i < BN6_BATTLE_NAVI_SIZE; ++i) c->rawWrite8(c, BN6_BATTLE_NAVI + s->side * BN6_BATTLE_NAVI_SIZE + i, -1, rec[i]);
	uint32_t partner = (uint32_t)c->rawRead32(c, BN6_BATTLE_PLAYERS + s->side * BN6_BATTLE_PLAYER_STEP + BN6_SIDE_PARTNER, -1);
	if (partner) screen_hp(c, s->side, c->rawRead16(c, partner + BN6_T1_HP, -1), c->rawRead16(c, partner + BN6_T1_MAX_HP, -1));
	/* (his own Crosses there, his lead's off, and those he has used this battle; Beast Out off: not his yet) */
	for (unsigned f = BN6_FLAG_BEAST_OUT; f < BN6_FLAG_HEAT_CROSS + CROSSES; ++f) {
		uint32_t at = BN6_EVENT_FLAGS + f / 8;
		uint8_t bit = (uint8_t)(0x80u >> (f & 7)), was = (uint8_t)c->rawRead8(c, at, -1);
		bool his = f >= BN6_FLAG_HEAT_CROSS ? (s->crosses >> (f - BN6_FLAG_HEAT_CROSS) & 1u) != 0 : (s->crosses & TEAM_SCREEN_BEAST) != 0;
		if (f == BN6_FLAG_BEAST_OUT || f >= BN6_FLAG_HEAT_CROSS) c->rawWrite8(c, at, -1, (uint8_t)(his ? was | bit : was & ~bit));
	}
	c->rawWrite32(c, BN6_CROSSES_USED, -1, s->used);
	/* (his own Souls' state as his side's there, which UNITE reads: his mood, the Souls he has used, a Soul he is united with) */
	struct mCore *from = arena_pair_core(pair, s->side);
	for (uint32_t i = 0; i < BN6_SOULS_SIDE; ++i)
		c->rawWrite8(c, (uint32_t)soul_field((int)s->side, i), -1,
			(uint8_t)from->rawRead8(from, BN6_SOULS_PARTNERS + s->side * BN6_SOULS_SIDE + i, -1));
	/* (the Custom screen's phase at its first step: BN6 sets the screen up anew the next frame, its hand dealt from the deck) */
	c->rawWrite8(c, BN6_BATTLE_STEP, -1, 0);
	arena_pair_anchor(s->pair);
	double took = since(t);
	s->copy += took;
	if (took > s->copy_worst) s->copy_worst = took;
	++s->copies;
	s->open = true;
	s->mode = (uint8_t)c->rawRead8(c, BN6_CUSTOM_MODE, -1);
	return true;
}

bool team_screen_frame(TeamScreen *s, uint16_t keys, uint8_t *picks, unsigned *n) {
	*n = 0;
	if (!s->open) return false;
	uint64_t t = SDL_GetPerformanceCounter();
	bool ran = true;
	if (s->one) {
		s->one->setKeys(s->one, keys);
		s->one->runFrame(s->one);
		emu_audio_drop_from(s->one);
	} else {
		uint16_t k[ARENA_LOOKAHEAD][2] = { { 0, 0 } };
		k[0][s->side] = keys;
		ran = arena_pair_step(s->pair, (const uint16_t (*)[2])k, false);
		arena_pair_mute(s->pair);
	}
	double ms = since(t);
	s->ms += ms;
	if (ms > s->worst) s->worst = ms;
	++s->frames;
	if (!ran) { s->open = false; return false; }
	struct mCore *c = gba(s);
	uint8_t mode = (uint8_t)c->rawRead8(c, BN6_CUSTOM_MODE, -1), was = s->mode;
	s->mode = mode;
	/* (his OK; where it made a Program Advance, BN6 shows it first: his hand is whole once the screen waits for the cable) */
	bool ok = mode != was && mode == BN6_MODE_OK, pa = c->rawRead8(c, BN6_CUSTOM_NEXT, -1) == BN6_MODE_PA;
	if (ok && pa) s->pa = true;
	if (!(ok && !pa) && !(s->pa && mode != was && mode == BN6_MODE_WAIT)) return false;
	*n = team_screen_picks(s, picks);
	/* (the hand BN6 built, BN6_CUSTOM_BUILT, and the Program Advance in it) */
	s->pa_id = 0;
	for (unsigned i = 0; i < BN6_HAND_MAX; ++i) {
		s->built[i] = (uint16_t)c->rawRead16(c, BN6_CUSTOM_BUILT + BN6_HAND_CHIPS + 2 * i, -1);
		if (s->pa && !s->pa_id && s->built[i] >= BN6_PA_FIRST && s->built[i] <= BN6_PA_LAST) s->pa_id = s->built[i];
	}
	s->pa = false;
	s->open = false;
	return true;
}

unsigned team_screen_picks(const TeamScreen *s, uint8_t *picks) {
	struct mCore *c = gba(s);
	unsigned picked = (unsigned)c->rawRead8(c, BN6_CUSTOM_PICKED, -1);
	if (picked > TEAM_CUSTOM_PICKS) picked = TEAM_CUSTOM_PICKS;
	for (unsigned i = 0; i < picked; ++i) picks[i] = (uint8_t)c->rawRead8(c, BN6_CUSTOM_PICKS + i, -1);
	return picked;
}

void team_screen_crosses(TeamScreen *s, uint8_t crosses) {
	if (s) s->crosses = crosses;
}

uint8_t team_screen_cross(TeamScreen *s) {
	struct mCore *c = arena_pair_core(s->pair, s->side);
	uint8_t form = (uint8_t)c->rawRead8(c, BN6_CROSS_RECORD, -1);
	/* (the Crosses he has chosen, kept for his next turn's CROSSSELECT) */
	s->used = (uint32_t)c->rawRead32(c, BN6_CROSSES_USED, -1);
	return form && form < BN6_FORMS ? form : 0;
}

uint8_t team_screen_soul(const TeamScreen *s, uint8_t *chaos, uint16_t *chip) {
	struct mCore *c = arena_pair_core(s->pair, s->side);
	int side = (int)s->side;
	*chaos = (uint8_t)c->rawRead8(c, soul_field(side, BN6_SOUL_NEXT_CHAOS), -1);
	*chip = (uint16_t)c->rawRead16(c, soul_field(side, BN6_SOUL_NEXT_CHIP), -1);
	return (uint8_t)c->rawRead8(c, soul_field(side, BN6_SOUL_NEXT), -1);
}

uint16_t team_screen_pa(const TeamScreen *s, uint16_t *built) {
	for (unsigned i = 0; i < BN6_HAND_MAX; ++i) built[i] = s->built[i];
	return s->pa_id;
}

void team_screen_close(TeamScreen *s) { s->open = false; }
const uint32_t *team_screen_video(const TeamScreen *s) { return s->one ? s->one_video : arena_pair_video(s->pair, s->side); }

bool team_screen_open_now(const TeamScreen *s) { return s && s->open; }
unsigned team_screen_mode(const TeamScreen *s) { return s->mode; }
double team_screen_ms(const TeamScreen *s, bool worst) { return worst ? s->worst : s->frames ? s->ms / s->frames : 0; }
double team_screen_copy_ms(const TeamScreen *s, bool worst) { return worst ? s->copy_worst : s->copies ? s->copy / s->copies : 0; }
