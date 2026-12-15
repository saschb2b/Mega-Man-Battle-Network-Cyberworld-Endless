/* The chip runs as a family of BN6's attacks. The sprite preload and
 * the uncounted mid-fight spawn are the same ones battle_swap.c uses.
 * All transient state belongs to the calling core, including rollback. */
#include "partner_call.h"

#include <stdio.h>
#include <string.h>

#include "bn6.h"
#include "claims.h"
#include "debug.h"
#include "emu.h"
#include "hook.h"
#include "xattack_grow.h"
#include "xchips_partner.h"

enum { SEATS = 4, WINDOW = 240 };

typedef struct {
	uint32_t owner, body, start;
	PartnerResult result;
} Caller;
typedef struct {
	Caller seat[SEATS];
	uint8_t origin[BN6_T3_COUNT];  /* seat + 1 of each attack, including a wave's next panel */
	HookRegs saved;
	unsigned which, enemy, px, py, side;
	uint16_t crew_hp[SEATS];
	bool loading, crew, active;
} Field;
static Field field[HOOK_CORES];

void partner_call_begin(int chip, int hp) {
	emu_sync();
	Field *f = &field[hook_slot()];
	memset(f, 0, sizeof *f);
	f->seat[0].result.chip = (uint16_t)chip;
	f->seat[0].result.hp = (uint16_t)hp;
}

PartnerResult partner_call_result(void) { emu_sync(); return field[hook_slot()].seat[0].result; }

void partner_call_share(int slot, unsigned seat, uint16_t hp) {
	if ((unsigned)slot >= HOOK_CORES || seat >= SEATS) return;
	Field *f = &field[slot];
	if (!seat) memset(f, 0, sizeof *f);
	f->crew = true;
	f->crew_hp[seat] = hp;
}

bool partner_call_take(int slot, unsigned seat) {
	if ((unsigned)slot >= HOOK_CORES || seat >= SEATS) return false;
	PartnerResult r = field[slot].seat[seat].result;
	if (!r.calls) return false;
	partner_call_begin(r.chip, r.hp);
	field[hook_slot()].seat[0].result = r;
	return true;
}

int partner_call_out(void) {
	Field *f = &field[hook_slot()];
	if (hook_slot() || f->active) memset(f, 0, sizeof *f);
	const PartnerResult *c = &f->seat[0].result;
	return c->hp ? 0 : c->chip;
}

static bool present(uint32_t o) {
	return o >= BN6_T1_OBJECTS && o < BN6_T1_OBJECTS + BN6_T1_COUNT * BN6_T1_SIZE && (hook_read8(o + BN6_T1_IN_PLAY) & 1);
}

static bool panel(Field *f, uint32_t owner) {
	unsigned y = hook_read8(owner + BN6_T1_PANEL_Y);
	if (y < 1 || y > 3) return false;
	for (unsigned i = 1; i <= 6; ++i) {
		unsigned x = f->side ? i : 7 - i;
		uint32_t p = BN6_FIELD_PANELS + (y * BN6_FIELD_COLUMNS + x) * BN6_PANEL_SIZE;
		if (hook_read8(p + BN6_PANEL_ALLIANCE) != f->side || hook_read8(p + BN6_PANEL_TYPE) <= BN6_PANEL_HOLE ||
		    hook_read32(p + BN6_PANEL_RESERVER) || x == hook_read8(owner + BN6_T1_PANEL_X)) continue;
		f->px = x;
		f->py = y;
		return true;
	}
	return false;
}

static HookAct finish(HookRegs *r) {
	r->r[12] = BN6_EXIT_ATTACK | 1;
	return HOOK_JUMP;
}

static unsigned caller(const Field *f, uint32_t owner) {
	for (unsigned i = 0; i < SEATS; ++i) {
		if (f->crew) {
			if (hook_read32(BN6_BATTLE_PLAYERS + i * BN6_SIDE_PARTNER) == owner) return i;
		} else if (!f->seat[i].owner || f->seat[i].owner == owner) return i;
	}
	return SEATS;
}

static HookAct begin(HookRegs *r, void *user) {
	(void)user;
	Field *f = &field[hook_slot()];
	uint32_t owner = r->r[5], ai = hook_read32(owner + BN6_T1_AI_DATA);
	unsigned chip = hook_read16(ai + BN6_AI_ATTACK_VARS + BN6_ATTACK_CHIP);
	int family = partner_ai((int)chip);
	if (!family || !present(owner)) return finish(r);
	f->side = hook_read8(owner + BN6_T1_ALLIANCE);
	if (f->side > 1 || !panel(f, owner)) return finish(r);
	unsigned seat = caller(f, owner);
	if (seat == SEATS || f->crew_hp[seat] == 1) return finish(r);
	Caller *c = &f->seat[seat];
	if (c->result.live || (c->result.chip == chip && !c->result.hp)) return finish(r);
	c->owner = owner;
	f->active = true;
	f->which = seat;
	f->enemy = chip - PARTNER_FIRST + 1;
	f->saved = *r;
	f->loading = true;
	r->r[0] = 4 * BN6_SPRITES_VIRUSES;
	r->r[1] = (uint32_t)family;
	r->lr = (FREE_PARTNER + 4) | 1;
	r->r[12] = BN6_SPRITE_DECOMPRESS | 1;
	return HOOK_JUMP;
}

static HookAct returned(HookRegs *r, void *user) {
	(void)user;
	Field *f = &field[hook_slot()];
	if (f->loading) {
		f->loading = false;
		r->r[0] = f->enemy;
		r->r[1] = f->px;
		r->r[2] = f->py;
		r->r[3] = f->side;
		r->r[5] = f->saved.r[5];
		r->lr = (FREE_PARTNER + 4) | 1;
		r->r[12] = BN6_SPAWN_ENEMY_1 | 1;
		return HOOK_JUMP;
	}
	uint32_t o = r->r[0];
	if (present(o) && hook_read16(o + BN6_T1_NAME_ID) == f->enemy) {
		Caller *c = &f->seat[f->which];
		c->body = o;
		c->start = hook_read32(BN6_BATTLE_TIMER);
		if (c->result.chip != PARTNER_FIRST + f->enemy - 1) {
			uint16_t carried = f->crew_hp[f->which];
			c->result.hp = hook_read16(o + BN6_T1_HP);
			if (carried && carried - 1 < c->result.hp) c->result.hp = (uint16_t)(carried - 1);
		}
		c->result.chip = (uint16_t)(PARTNER_FIRST + f->enemy - 1);
		hook_write16(o + BN6_T1_HP, c->result.hp);
		c->result.live = true;
		++c->result.calls;
		if (emu_debug_on()) fprintf(stderr, "call: virus %u on %u,%u at %08x hp %u\n", f->enemy, f->px, f->py, o, c->result.hp);
	}
	*r = f->saved;
	return finish(r);
}

static void observe(Caller *c) {
	uint32_t o = c->body;
	if (!c->result.live) return;
	if (!present(o) || hook_read16(o + BN6_T1_NAME_ID) != c->result.chip - PARTNER_FIRST + 1) {
		c->result.live = false;
		return;
	}
	unsigned dt = hook_read32(BN6_BATTLE_TIMER) - c->start;
	c->result.hp = hook_read16(o + BN6_T1_HP);
	if (!c->result.hp || dt >= WINDOW) {
		c->result.live = false;
		if (c->result.hp) hook_write16(o + BN6_T1_HP, 0);
	}
}

static int projectile(uint32_t o) {
	if (o < BN6_T3_OBJECTS || o >= BN6_T3_OBJECTS + BN6_T3_COUNT * BN6_T1_SIZE) return -1;
	return (int)((o - BN6_T3_OBJECTS) / BN6_T1_SIZE);
}

/* Follow the running battle object's children. A Gunner's shots have
 * no parent pointer. Each new use of a slot overwrites the old credit. */
static HookAct spawned(HookRegs *r, void *user) {
	(void)user;
	Field *f = &field[hook_slot()];
	int i = projectile(r->r[5]);
	if (i < 0 || !f->active) return HOOK_CONTINUE;
	uint32_t from = hook_read32(BN6_OBJECT_RUNNING) + BN6_OBJECT_NODE;
	int parent = projectile(from);
	uint8_t origin = parent < 0 ? 0 : f->origin[parent];
	for (int k = 0; k < SEATS; ++k)
		if (f->seat[k].result.live && f->seat[k].body == from) origin = (uint8_t)(k + 1);
	f->origin[i] = origin;
	return HOOK_CONTINUE;
}

/* BN6's collision pass leaves the attack's own bit on the struck
 * actor. Only a hit from this call can earn the last hit. */
static unsigned striker(const Field *f, uint32_t bits) {
	if (!bits) return 0;
	for (unsigned i = 0; i < BN6_T3_COUNT; ++i) {
		if (!f->origin[i]) continue;
		uint32_t o = BN6_T3_OBJECTS + i * BN6_T1_SIZE, p = hook_read32(o + BN6_T1_COLLISION);
		if (p && hook_read32(p + BN6_COLL_OBJECT) == o && (hook_read32(p + BN6_COLL_INDEX_BIT) & bits)) return f->origin[i];
	}
	for (unsigned k = 0; k < SEATS; ++k) {
		const Caller *c = &f->seat[k];
		if (!c->result.live) continue;
		uint32_t p = hook_read32(c->body + BN6_T1_COLLISION);
		if (p && (hook_read32(p + BN6_COLL_INDEX_BIT) & bits)) return k + 1;
	}
	return 0;
}

static HookAct damage(HookRegs *r, void *user) {
	(void)user;
	Field *f = &field[hook_slot()];
	uint32_t o = r->r[5];
	if (!r->r[0] || !f->active || !present(o) || hook_read8(o + BN6_T1_TYPE) || !hook_read16(o + BN6_T1_HP)) return HOOK_CONTINUE;
	uint32_t p = hook_read32(o + BN6_T1_COLLISION);
	unsigned who = p ? striker(f, hook_read32(p + BN6_COLL_STRUCK_BY)) : 0;
	if (!who) return HOOK_CONTINUE;
	Caller *c = &f->seat[who - 1];
	if (hook_read8(o + BN6_T1_ALLIANCE) == hook_read8(c->owner + BN6_T1_ALLIANCE)) return HOOK_CONTINUE;
	if (!r->r[1] && !hook_read8(o + BN6_T1_PARAM2)) {
		++c->result.finishes;
		c->result.navi |= hook_read16(o + BN6_T1_NAME_ID) >= 0x100;
	}
	if (emu_debug_on()) fprintf(stderr, "call: hit %u with %u for %u, %u left\n", hook_read16(o + BN6_T1_NAME_ID), c->result.chip, r->r[0], r->r[1]);
	return HOOK_CONTINUE;
}

static HookAct tick(HookRegs *r, void *user) {
	(void)r;
	(void)user;
	Field *f = &field[hook_slot()];
	for (int i = 0; i < SEATS; ++i) observe(&f->seat[i]);
	return HOOK_CONTINUE;
}

bool partner_call_install(void) {
	if (!xattack_grow() || !xattack_set(PARTNER_ATTACK, FREE_PARTNER | 1u)) return false;
	claims_begin("the call chip (partner_call.c)");
	bool ok = hook_keep_slots(field, sizeof field[0]) && emu_hook(FREE_PARTNER, begin, NULL)
		&& emu_hook(FREE_PARTNER + 4, returned, NULL) && emu_hook(BN6_PARTNER_TICK, tick, NULL)
		&& emu_hook(BN6_PARTNER_CHILD, spawned, NULL)
		&& emu_hook(BN6_HP_STORED, damage, NULL);
	claims_end();
	return ok;
}
