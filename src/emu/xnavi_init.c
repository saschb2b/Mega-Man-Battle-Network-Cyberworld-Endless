/* xnavi_init.h: a Navi's init's work past BN6's actor init, as shims of
 * its home. BN6 calls both places by mov lr,pc and bx r0 (0x0800F430, its
 * actor init's companion start at 0x08017064), lr without its Thumb bit:
 * a shim returns by pop {pc}, which stays in Thumb on the GBA's ARMv4T. */
#include "xnavi_init.h"

#include <stdbool.h>
#include <string.h>

#include "bn6.h"
#include "bn6_battle_loop.h"
#include "bn6_chips.h"
#include "bn6_ai.h"
#include "bn6_families.h"
#include "bn6_panels.h"
#include "bytes.h"
#include "xnavi_summoned.h"
#include "xvirus.h"
#include "xvirus_shim.h"
#include "xvirus_move.h"
#include "xvirus_tx.h"

#define SHIM_HALVES 64   /* a shim's instructions at most (BN4's Navis' longest, WindMan's two companions and his update: 34) */
#define SHIM_LITS   16   /* (Duo's pre-step: fourteen calls of BN6's) */
#define COLL_ARG6   3u   /* BN6's actor init's r3 (movs r3,#3 at 0x08016FE8) */
#define BL_REACH    0x400000
#define BUS         0x08000000u   /* (the ROM's bus address: its game's bytes by an address of it) */

typedef struct {
	uint32_t at;                   /* where it goes (a word's start) */
	uint16_t h[SHIM_HALVES];
	int k;
	uint32_t lit[SHIM_LITS];       /* its pool's words, after its code */
	int nlit;
	int ld_k[SHIM_HALVES], ld_n[SHIM_HALVES], nld;   /* each ldr's place and its word's */
	bool bad;
} Shim;

static void op(Shim *s, uint32_t x) {
	if (s->k < SHIM_HALVES) s->h[s->k++] = (uint16_t)x;
	else s->bad = true;
}

/* ldr rd,=v (its offset given as the pool is laid out) */
static void lit(Shim *s, int rd, uint32_t v) {
	int n = 0;
	while (n < s->nlit && s->lit[n] != v) ++n;
	if (n == s->nlit && s->nlit < SHIM_LITS) s->lit[s->nlit++] = v;
	if (n >= SHIM_LITS || s->nld >= SHIM_HALVES) { s->bad = true; return; }
	s->ld_k[s->nld] = s->k, s->ld_n[s->nld++] = n;
	op(s, 0x4800u | (unsigned)rd << 8);
}

/* bl target (its own code, a bl's reach away) */
static void bl(Shim *s, uint32_t target) {
	const int32_t off = (int32_t)((target & ~1u) - (s->at + 2u * (uint32_t)s->k + 4u));
	if (!target || off < -BL_REACH || off >= BL_REACH) s->bad = true;
	op(s, 0xF000u | ((uint32_t)off >> 12 & 0x7FFu));
	op(s, 0xF800u | ((uint32_t)off >> 1 & 0x7FFu));
}

/* a call of BN6's own code past a bl's reach: ldr r0,=target; mov r1,pc; adds r1,#5; mov lr,r1; bx r0 (lr with its Thumb
 * bit, as a bl gives) */
static void far_call(Shim *s, uint32_t target) {
	lit(s, 0, target | 1u);
	op(s, 0x4679), op(s, 0x3105), op(s, 0x468E), op(s, 0x4700);
}

/* one spawn of its init's (XnSpawn): its registers, the call, the words kept */
static void spawn(Shim *s, const XNavi *n, const XnSpawn *c) {
	if (c->r4 != XN_R4_ANY) {
		if (c->r4 <= 0xFFu) op(s, 0x2400u | c->r4);
		else lit(s, 4, c->r4);
	}
	if (c->table) {
		const XvBlock *b = xvirus_block_of(&n->code, c->table);
		if (!b) { s->bad = true; return; }
		op(s, 0x7929), lit(s, 3, b->at + (c->table - b->start)), op(s, 0x5C5A);   /* ldrb r1,[r5,#4]; ldr r3,=its table; ldrb r2,[r3,r1] */
		op(s, 0x2000u | c->hi), op(s, 0x0400), op(s, 0x4310);                     /* movs r0,#hi; lsls r0,r0,#16; orrs r0,r2 */
	}
	bl(s, xv_move_ref(c->spawner));
	const int stores = (c->link_at ? 3 : 0) + (c->keep_at ? 1 : 0);
	if ((c->link_at | c->keep_at) & 3u || c->link_at > 0x7Cu || c->keep_at > 0x7Cu) s->bad = true;
	if (!stores) return;
	op(s, 0x2800), op(s, 0xD000u | (unsigned)(stores - 1));   /* cmp r0,#0; beq past the stores */
	if (c->link_at) op(s, 0x2100u | c->link_from), op(s, 0x1949), op(s, 0x6001u | (c->link_at / 4u) << 6);
	if (c->keep_at) op(s, 0x6028u | (c->keep_at / 4u) << 6);
}

/* its init's tail entered (XnInit.tail): ldr r1,=tail; mov r0,pc; adds r0,#4 or #6 (the instruction past the bx, one
 * further where a push of its prologue's registers stands between: MetalMan's, which came back to the bx and entered his tail
 * again for ever); push {r0}; push {its prologue's low registers}; bx r1, whose own pop {..., pc} comes back here (a pop of
 * pc stays in Thumb on the GBA's ARMv4T, its bit 0 not read) */
static void tail_call(Shim *s, const XnInit *in) {
	lit(s, 1, xv_move_ref(in->tail) | 1u);
	op(s, 0x4678), op(s, in->tail_push ? 0x3006 : 0x3004), op(s, 0xB401);
	if (in->tail_push) op(s, 0xB400u | in->tail_push);
	op(s, 0x4708);
}

/* its code and pool written at s->at, `room` bytes at most, their size into *size; its address with the Thumb bit, 0 where
 * it failed */
static uint32_t shim_put(Shim *s, uint32_t room, const char *what, uint32_t *size_out) {
	if (s->k & 1) op(s, 0x46C0);
	const uint32_t pool = s->at + 2u * (uint32_t)s->k, size = pool + 4u * (uint32_t)s->nlit - s->at;
	if (s->bad || size > room) { xv_fail("its %s's shim does not fit its home or reach its calls", what); return 0; }
	for (int i = 0; i < s->nld; ++i) {
		const int k = s->ld_k[i];
		s->h[k] = (uint16_t)(s->h[k] | (pool + 4u * (uint32_t)s->ld_n[i] - ((s->at + 2u * (uint32_t)k + 4u) & ~3u)) / 4u);
	}
	*size_out = size;
	uint8_t *p = xv_put(s->at, size, true);
	for (int i = 0; p && i < s->k; ++i) put16(p + 2 * i, s->h[i]);
	for (int i = 0; p && i < s->nlit; ++i) put32(p + (pool - s->at) + 4u * (uint32_t)i, s->lit[i]);
	return p ? s->at | 1u : 0;
}

/* its palette by its version set (XNavi.palettes' byte by its AI data's BN6_AI_VERSION): ldr r0,[r5,#0x58]; ldrb r0,[r0,#ver];
 * lsls r0,r0,#3; ldr r1,=palettes; lsrs r1,r0; lsls r0,r1,#24; lsrs r0,r0,#24; then BN6_SPRITE_PALETTE_SET through r2 (mov r1,pc;
 * adds r1,#5; mov lr,r1; bx r2), which takes r0 alone */
static void palette(Shim *s, uint32_t palettes) {
	op(s, 0x6DA8), op(s, 0x7800u | BN6_AI_VERSION << 6), op(s, 0x00C0);
	lit(s, 1, palettes);
	op(s, 0x40C1), op(s, 0x0608), op(s, 0x0E00);
	lit(s, 2, BN6_SPRITE_PALETTE_SET | 1u);
	op(s, 0x4679), op(s, 0x3105), op(s, 0x468E), op(s, 0x4710);
}

/* its spawn's end where its init needs one: its collision's r3, +0x11, its panel at +6, its palette, its spawns where at_end,
 * its sprite, its update */
static void end_build(const XNavi *n, Shim *s) {
	static const XnInit none;
	const XnInit *in = n->init ? n->init : &none;
	op(s, 0xB510);   /* push {r4, lr} */
	if (n->coll_arg) op(s, 0x6D68), op(s, 0x2100u | n->coll_arg), op(s, 0x7001u | BN6_COLL_SETUP_ARG << 6);   /* [[r5,#0x54]+0xE] = arg */
	if (in->anim) op(s, 0x7C28), op(s, 0x7468);   /* ldrb r0,[r5,#0x10]; strb r0,[r5,#0x11] */
	if (in->home) op(s, 0x8A68), op(s, 0x80E8);   /* ldrh r0,[r5,#0x12]; strh r0,[r5,#6] */
	if (n->palettes) palette(s, n->palettes);   /* (after them: their places in the shim as before it, a mutation's poke) */
	for (int i = 0; in->at_end && i < in->nspawns; ++i) spawn(s, n, &in->spawns[i]);
	if (in->tail.addr) tail_call(s, in);
	if (in->sprite) far_call(s, BN6_SPRITE_UPDATE);
	if (in->frame) far_call(s, BN6_NAVI_FRAME);
	op(s, 0xBD10);   /* pop {r4, pc} */
}

/* ... written at `place` in its home past its shims where they leave it room, else at its home's top past its veneers
 * (SearchMan's hide step's stubs and seven sound shims leave 28 bytes, his palette by version takes more); its address,
 * `place` moved past it where it went there, 0 where it failed */
static uint32_t end_put(const XNavi *n, uint32_t *place) {
	const XVirusFamily *f = &n->code;
	Shim probe = { .at = f->home + *place };
	end_build(n, &probe);
	const uint32_t need = 2u * (uint32_t)(probe.k + (probe.k & 1)) + 4u * (uint32_t)probe.nlit;
	const uint32_t room = XV_HOME_VENEERS > *place ? XV_HOME_VENEERS - *place : 0, top = (xn_home_top(n) - need) & ~3u;
	uint32_t size = 0;
	if (need > room && top < XV_HOME_VENEERS + (uint32_t)xv_move_veneers() * THUMB_VENEER_SIZE) {
		xv_fail("no room in its home for its spawn end's shim");
		return 0;
	}
	Shim s = { .at = f->home + (need > room ? top : *place) };
	end_build(n, &s);
	const uint32_t at = shim_put(&s, need > room ? need : room, "spawn end", &size);
	if (need <= room) *place = (*place + size + 3u) & ~3u;
	return at;
}

/* its companion start: its spawns, where not at_end */
static uint32_t start_set(const XNavi *n, uint32_t at, uint32_t room) {
	uint32_t size;
	Shim s = { .at = at };
	op(&s, 0xB510);
	for (int i = 0; i < n->init->nspawns; ++i) spawn(&s, n, &n->init->spawns[i]);
	op(&s, 0xBD10);
	return shim_put(&s, room, "companion start", &size);
}

/* its collision setup's own r3 alone (GutsMan's: no init past it): ldr r0,[r5,#0x54]; movs r1,#arg; strb r1,[r0,#0xE];
 * mov pc,lr */
static uint32_t coll_arg_set(const XNavi *n, uint32_t at) {
	const uint16_t shim[4] = { 0x6D68, (uint16_t)(0x2100u | n->coll_arg), (uint16_t)(0x7001u | BN6_COLL_SETUP_ARG << 6), 0x46F7 };
	uint8_t *p = xv_put(at, sizeof shim, true);
	for (int i = 0; p && i < 4; ++i) put16(p + 2 * i, shim[i]);
	return p ? at | 1u : 0;
}

/* its states each entered through a stub (ldr r0,=the state; b the shared part) whose shared part runs its hide step first:
 * push {r0, lr}; ldr r1,=hide_step; mov lr,pc; bx r1; pop {r0, r1}; mov lr,r1; bx r0. BN6's status dispatcher calls a state
 * by mov lr,pc and bx r0 (0x0801AF44), so the state returns to it as before, r5-r7 as it gave them (the hide step keeps
 * them). Its state table's words aimed at the stubs (staged after the table's own, so written over them) */
#define XN_HIDE_SHARED 20u
#define XN_HIDE_STUB   8u
#define XN_HIDE_SIZE(f) (XN_HIDE_SHARED + XN_HIDE_STUB * (uint32_t)(f)->nstates)
/* a stub a state at `at` past `shared` bytes of its shared part, each `ldr r0,[pc,#0]; b at; .word the state`, its state table's
 * words aimed at them; back where the shared part goes (the caller writes it), NULL where they do not fit (xv_fail) */
static uint8_t *stubs_put(const XNavi *n, uint32_t at, uint32_t shared, uint32_t room) {
	const XVirusFamily *f = &n->code;
	const uint32_t size = shared + XN_HIDE_STUB * (uint32_t)f->nstates;
	if (at & 3u || size > room) { xv_fail("no room in its home for its states' stubs"); return NULL; }
	uint8_t *p = xv_put(at, size, true), *st = xv_put(f->home + xn_home_states(n), 4u * (uint32_t)f->nstates, false);
	if (!p || !st) return NULL;
	for (int i = 0; i < f->nstates; ++i) {
		const uint32_t off = shared + XN_HIDE_STUB * (uint32_t)i;
		const int32_t back = -(int32_t)(off + 2u + 4u);   /* (the b at off + 2 back to the shared part, pc 4 past it) */
		put16(p + off, 0x4800);                           /* ldr r0,[pc,#0]: the word past the b */
		put16(p + off + 2, (uint16_t)(0xE000u | ((uint32_t)back >> 1 & 0x7FFu)));
		put32(p + off + 4, xv_move_ref(f->states[i]));
		put32(st + 4 * i, (at + off) | 1u);
	}
	return p;
}

static bool hide_set(const XNavi *n, uint32_t at, uint32_t room) {
	static const uint16_t shared[7] = { 0xB501, 0x4903, 0x46FE, 0x4708, 0xBC03, 0x468E, 0x4700 };   /* (its ldr's word at +16) */
	uint8_t *p = stubs_put(n, at, XN_HIDE_SHARED, room);
	if (!p) return false;
	for (int i = 0; i < 7; ++i) put16(p + 2 * i, shared[i]);
	put16(p + 14, 0x46C0);   /* (nop: its word aligned) */
	put32(p + 16, xv_move_ref(n->hide_step));
	return true;
}

/* its hook A's shim (XNavi.pre): its update's calls between its pre-step and its runner, in turn, each with its r0; a gate's
 * (XN_R0_GATE) `bne` past the rest to the pop. BN6's Navi frame keeps the AI index in r4 across hook A (0x080F3682-0x080F36A2),
 * pushed here too */
#define XN_R4_BN6_BITS (BN6_OBJ_RESERVED | 0x04u)   /* (BN6's own bits of an object's +0 byte, which BN4's has not: r4_set below) */
static uint32_t pre_set(const XNavi *n, uint32_t at, uint32_t room, uint32_t *size) {
	Shim s = { .at = at };
	int gates[SHIM_LITS], ngates = 0;
	op(&s, 0xB510);   /* push {r4, lr} */
	/* (r4 its +0 byte as BN4's object runner leaves it, where its calls run before BN4's pre-step: XNavi.pre_r4) */
	if (n->pre_r4) op(&s, 0x782C), op(&s, 0x2100u | XN_R4_BN6_BITS), op(&s, 0x438C);   /* ldrb r4,[r5,#0]; movs r1,#0x24; bics r4,r1 */
	for (int i = 0; i < n->npre; ++i) {
		const uint32_t r0 = n->pre[i].r0;
		if (r0 != XN_R0_ANY && r0 != XN_R0_GATE && r0 <= 0xFFu) op(&s, 0x2000u | r0);   /* movs r0,#r0 */
		else if (r0 != XN_R0_ANY && r0 != XN_R0_GATE) lit(&s, 0, r0);
		/* (a gate's call the dispatch's stub, in the project's free space: no routine of BN6's ROM, xnavi_recipe.c checks it) */
		bl(&s, r0 == XN_R0_GATE ? n->pre[i].call.addr : xv_move_ref(n->pre[i].call));
		if (r0 != XN_R0_GATE) continue;
		if (ngates == SHIM_LITS) s.bad = true;
		else gates[ngates++] = s.k;
		op(&s, 0xD100u);   /* bne the pop (its offset below) */
	}
	for (int g = 0; g < ngates; ++g) {
		const int off = (s.k - gates[g] - 2);   /* (halfwords from its pc, its address + 4) */
		if (off > 0x7F) s.bad = true;
		else s.h[gates[g]] = (uint16_t)(0xD100u | (unsigned)off);
	}
	op(&s, 0xBD10);   /* pop {r4, pc} */
	return shim_put(&s, room, "hook A", size);
}

/* its post hook's shim (XNavi.post): its update's calls after its state runner, in turn, each with its r0. BN6's Navi frame keeps
 * the AI index in r4 across its post hook (0x080F36A8-0x080F36AE), pushed here too */
static uint32_t post_set(const XNavi *n, uint32_t at, uint32_t room, uint32_t *size) {
	Shim s = { .at = at };
	op(&s, 0xB510);   /* push {r4, lr} */
	for (int i = 0; i < n->npost; ++i) {
		const uint32_t r0 = n->post[i].r0;
		if (r0 != XN_R0_ANY && r0 <= 0xFFu) op(&s, 0x2000u | r0);   /* movs r0,#r0 */
		else if (r0 != XN_R0_ANY) lit(&s, 0, r0);
		bl(&s, xv_move_ref(n->post[i].call));
	}
	op(&s, 0xBD10);   /* pop {r4, pc} */
	return shim_put(&s, room, "post hook", size);
}

/* its states each entered through a stub (ldr r0,=the state; b the shared part) whose shared part loads r4 as BN4's Navi runner
 * leaves it, its +0 byte (BN4's object runner's ldrb r4,[r5,#0] at 0x08003166) without BN6's own bits there: BN6_OBJ_RESERVED
 * (0x20, which BN4 has not) and 0x04 (run while paused: BN4's generic state 1 clears it, 0x0801013A, BN6's keeps it,
 * 0x08017888): ldrb r4,[r5,#0]; movs r1,#0x24; bics r4,r1; bx r0 (r1 at a state's entry is each runner's own: BN4's its
 * table, BN6's its CurAction times four). BN6's state caller (0x0801B9E6) pushes r4 and pops it after the state, so the state
 * returns to it as before. Its state table's words aimed at the stubs (XNavi.runner_r4) */
#define XN_R4_SHARED 8u
#define XN_R4_SIZE(f) (XN_R4_SHARED + XN_HIDE_STUB * (uint32_t)(f)->nstates)
static bool r4_set(const XNavi *n, uint32_t at, uint32_t room) {
	uint8_t *p = stubs_put(n, at, XN_R4_SHARED, room);
	if (!p) return false;
	put16(p, 0x782C), put16(p + 2, (uint16_t)(0x2100u | XN_R4_BN6_BITS)), put16(p + 4, 0x438C), put16(p + 6, 0x4700);
	return true;
}

/* its summon's shim at its place in its code room (XNavi.summon): false where it does not fit or reach */
#define SUMMON_IDS  12
#define SUMMON_ROOM 0x100  /* (the generator's room for it, tools/xnavirecipe_bn4_summon.py SHIM_ROOM) */
static bool summon_set(const XNavi *n) {
	const XnSummon *m = n->summon;
	uint32_t ids[SUMMON_IDS];
	uint8_t code[SUMMON_ROOM];
	if (m->nids > SUMMON_IDS) { xv_fail("its summon names %d ids, past %d", m->nids, SUMMON_IDS); return false; }
	for (int k = 0; k < m->nids; ++k) ids[k] = m->ids[k].from | (uint32_t)m->ids[k].to << 16;
	const XvSummonShim s = { xv_move_ref(m->panels), BN6_RNG_DRAW_POSITIVE, BN6_SPAWN_ENEMY_1, BN6_PLAY_SOUND, BN6_VIRUS_INIT,
	                         { m->masks[0], m->masks[1], m->masks[2], m->masks[3] }, ids, m->nids, m->sound };
	const int size = xvirus_shim_summon(code, (int)sizeof code, m->at, &s);
	uint8_t *p = size ? xv_put(m->at, (uint32_t)size, true) : NULL;
	if (!p) { xv_fail("its summon's shim does not fit its room or reach its calls"); return false; }
	memcpy(p, code, (size_t)size);
	/* (past it, word-aligned, the state table its summoned enemies' state 0 is run from: xnavi_summoned.h) */
	const uint32_t word = (uint32_t)(size + 3) & ~3u;
	if (word + 4u > SUMMON_ROOM) { xv_fail("no room past its summon's shim for its word"); return false; }
	return xnavi_summoned_set(m, m->at + word);
}

/* whether its spawn's end has work of its own: its palette by version, its init's work there, or its collision's r3 alone */
static bool end_wanted(const XNavi *n) {
	const XnInit *in = n->init;
	if (n->palettes) return true;
	return in ? in->at_end || in->anim || in->sprite || in->frame || in->home || in->tail.addr : n->coll_arg != 0;
}

/* its loads of a field past an immediate's reach (XNavi.fars): each site's `ldrh rd,[rb,#was]; cmp rd,#0` in its game made a
 * call to a shim of its home at `place` on (word-aligned), `movs rd,#now; ldrh rd,[rb,rd]; cmp rd,#0; bx lr` (the call's lr
 * with its Thumb bit); the place past them (`place` as it is where it has none; where one is not the one expected or does not
 * fit, the install failed, xv_fail, and its place as it was) */
static uint32_t fars_set(const XNavi *n, uint32_t place) {
	const XVirusFamily *f = &n->code;
	const uint8_t *rom = xv_move_rom();
	if (n->nfars) place = (place + 3u) & ~3u;
	for (int i = 0; i < n->nfars; ++i, place += XN_FAR_SIZE) {
		const XnFar *k = &n->fars[i];
		const XvBlock *b = xvirus_block_of(f, k->at);
		const uint16_t ld = (uint16_t)(0x8800u | (unsigned)(k->was / 2u) << 6 | (unsigned)k->rb << 3 | k->rd);
		if (!rom || !b || get16(rom + (k->at - BUS)) != ld || get16(rom + (k->at + 2 - BUS)) != (0x2800u | (unsigned)k->rd << 8)) {
			xv_fail("its load at %08x is not the one expected", (unsigned)k->at);
			return place;
		}
		const uint32_t at = f->home + place, site = b->at + (k->at - b->start);
		uint8_t *p = place + XN_FAR_SIZE <= XV_HOME_VENEERS ? xv_put(at, XN_FAR_SIZE, true) : NULL, *q = p ? xv_put(site, 4, false) : NULL;
		if (!q || !thumb_bl_write(q, 0, site, at)) { xv_fail("its load at %08x's shim does not fit its home", (unsigned)k->at); return place; }
		put16(p, (uint16_t)(0x2000u | (unsigned)k->rd << 8 | k->now));                            /* movs rd,#now */
		put16(p + 2, (uint16_t)(0x5A00u | (unsigned)k->rd << 6 | (unsigned)k->rb << 3 | k->rd));   /* ldrh rd,[rb,rd] */
		put16(p + 4, (uint16_t)(0x2800u | (unsigned)k->rd << 8));                                 /* cmp rd,#0 */
		put16(p + 6, 0x4770);                                                                      /* bx lr */
	}
	return place;
}

/* its hide step's or its runner's r4's stubs, then its hook A's shim (table[2]) and its post hook's (table[5]), past its own shims at *place, which goes on past them: a Navi with
 * neither leaves its shims where they were; false where one failed */
static bool stubs_place(const XNavi *n, uint32_t table[BN6_NAVI_TABLE_COUNT], uint32_t *place) {
	const XVirusFamily *f = &n->code;
	if (n->hide_step.addr || n->runner_r4) {   /* (one stub a state: its hide step's, or its runner's r4) */
		const uint32_t room = XV_HOME_VENEERS > ((*place + 3u) & ~3u) ? XV_HOME_VENEERS - ((*place + 3u) & ~3u) : 0;
		*place = (*place + 3u) & ~3u;
		if (n->hide_step.addr && n->runner_r4) { xv_fail("its states' stubs are its hide step's and its r4's"); return false; }
		if (!(n->hide_step.addr ? hide_set(n, f->home + *place, room) : r4_set(n, f->home + *place, room))) return false;
		*place += n->hide_step.addr ? XN_HIDE_SIZE(f) : XN_R4_SIZE(f);
	}
	uint32_t size = 0;
	if (n->npre) {
		if (table[2] != BN6_NAVI_NULLSUB) { xv_fail("its hook A is its own: no room for its update's calls"); return false; }
		*place = (*place + 3u) & ~3u;
		table[2] = pre_set(n, f->home + *place, XV_HOME_VENEERS > *place ? XV_HOME_VENEERS - *place : 0, &size);
		*place += size;
		if (!table[2]) return false;
	}
	if (n->npost) {   /* (its post hook's shim, table 5: XNavi.post) */
		if (table[5] != BN6_NAVI_NULLSUB) { xv_fail("its post hook is its own: no room for its update's calls"); return false; }
		*place = (*place + 3u) & ~3u;
		table[5] = post_set(n, f->home + *place, XV_HOME_VENEERS > *place ? XV_HOME_VENEERS - *place : 0, &size);
		*place += size;
		if (!table[5]) return false;
	}
	return true;
}

uint32_t xnavi_init_set(const XNavi *n, uint32_t table[BN6_NAVI_TABLE_COUNT]) {
	if (n->summon && !summon_set(n)) return 0;
	const XVirusFamily *f = &n->code;
	const XnInit *in = n->init;
	const uint32_t companion = xv_move_ref(n->companion);
	const bool end = end_wanted(n);
	const bool start = in && !in->at_end && in->nspawns;
	uint32_t place = XV_HOME_SHIMS + xvirus_shims_room(f);
	place = fars_set(n, place);   /* (a refusal fails the install: xnavi_install's xv_failed) */
	if (end && table[7] != BN6_NAVI_NULLSUB) { xv_fail("its spawn end's hook is its own: no room for its init's work"); return 0; }
	if (start && companion != BN6_NAVI_NO_COMPANION) { xv_fail("its companion start is its own: no room for its init's spawns"); return 0; }
	if (!stubs_place(n, table, &place)) return 0;
	if (end && !in && !n->palettes) {
		if (place + 8u > XV_HOME_VENEERS) { xv_fail("no room in its home for its collision's r3 past its shims"); return 0; }
		table[7] = coll_arg_set(n, f->home + place);
		return companion;
	}
	place = (place + 3u) & ~3u;
	if (end && !(table[7] = end_put(n, &place))) return 0;
	return start ? start_set(n, f->home + place, XV_HOME_VENEERS > place ? XV_HOME_VENEERS - place : 0) : companion;
}

/* ---- the shims BN4's Navis' objects share (xnavi_recipe.h XN_BN4_SHIMS) ---- */

/* the banner's three, the project's own Thumb at fixed places: SHOW0 and SHOW1 make r3 the id (BN4's r0) and r0 the side's
 * kind, then go on to BN6_BANNER by r12 (push {r0}; ldr r0,=BN6_BANNER; mov r12,r0; pop {r0}; bx r12), lr still their
 * caller's; UP goes on to BN6_BANNER_UP by r0, which it answers in */
static const uint16_t banner_code[XN_BN4_BANNER_SIZE / 2 - 4] = {
	0x1C03, 0x2000 | BN6_BANNER_CHIP_SIDE0, 0xE002, 0x46C0,   /* SHOW0: adds r3,r0,#0; movs r0,#kind; b common; nop */
	0x1C03, 0x2000 | BN6_BANNER_CHIP_SIDE1,                   /* SHOW1: adds r3,r0,#0; movs r0,#kind */
	0xB401, 0x4803, 0x4684, 0xBC01, 0x4760, 0x46C0,           /* common: push {r0}; ldr r0,=BN6_BANNER; mov r12,r0; pop {r0}; bx r12 */
	0x4801, 0x4700,                                           /* UP: ldr r0,=BN6_BANNER_UP; bx r0 */
};

/* ACTOR_RUN (r0 the actor's state table, r5 the actor): BN6's runner (BN6_ACTOR_RUN; OBSTACLE_RUN's BN6_OBSTACLE_RUN), but where its hits word holds an alliance
 * hit's bits (BN6_ACTOR_ENDING_HITS) and its HP is not 0, as BN4's runner has it (0x08013F64-0x08013F74): the actor ended (its
 * flags' second word's bit 1, 0x0801A16C) with its HP kept, where BN6's zeroes it (0x0801B3C4); the hits word cleared of
 * those bits while BN6's runner runs and given back after. Its calls past a bl's reach: ldr r2,=routine; mov r3,pc;
 * adds r3,#5; mov lr,r3; bx r2 */
static const uint16_t actor_run_code[0x44 / 2] = {
	0xB5F0, 0x1C07, 0x2400, 0x6D6E, 0x6F30, 0x490E, 0x4208, 0xD00B,   /* push {r4-r7,lr}; r7 the table; r4 0; r6 its collision; r0 its hits; tst the bits; beq run */
	0x8CAA, 0x2A00, 0xD008, 0x1C04, 0x4388, 0x6730,                   /* ldrh r2,[r5,#0x24]; cmp #0; beq run; r4 the hits; bics; str them back cleared */
	0x2001, 0x4A0A, 0x467B, 0x3305, 0x469E, 0x4710,                   /* movs r0,#1; the flags' second word's bit 1 set */
	0xB410, 0x1C38, 0x4A07, 0x467B, 0x3305, 0x469E, 0x4710,           /* run: push {r4}; r0 the table; BN6's runner */
	0xBC01, 0x2800, 0xD001, 0x6D69, 0x6708, 0xBDF0, 0x46C0,           /* pop {r0}; where not 0, [[r5,#0x54],#0x70] = r0; pop {r4-r7,pc} */
};

/* ACTOR_RUN's code at `at`, BN6's runner `run` its last word (BN6_ACTOR_RUN, or BN6_OBSTACLE_RUN for OBSTACLE_RUN) */
static void actor_run_put(uint32_t at, uint32_t run) {
	uint8_t *q = xv_put(at, XN_BN4_ACTOR_RUN_SIZE, false);
	for (unsigned i = 0; q && i < sizeof actor_run_code / sizeof *actor_run_code; ++i) put16(q + 2 * i, actor_run_code[i]);
	if (q) put32(q + 0x44, BN6_ACTOR_ENDING_HITS), put32(q + 0x48, BN6_SET_FLAG2 | 1u), put32(q + 0x4C, run | 1u);
}

/* BN4's Duo's pre-step at XN_BN4_PRESTEP_BOSS: BN6's bosses' (BN6_NAVI_PRESTEP_D, 0x0801AB40) call for call, its guards and
 * its tail, without what it runs between its guards and its hits (0x0801A802, 0x0801A186, 0x0801A36A, 0x08010230,
 * 0x0802CFF8, 0x0802CEF4, 0x0801A6B4, 0x0801A720, 0x08013AE4: the panels' and statuses' chores, 0x0801A36A the one that
 * clears a Navi's flag 0x80000 off a conveyor) and 0x0800EB26 after them, as BN4's Duo's (0x0801374A) leaves BN4's
 * of those places out. Its calls reach BN6's code through `bx r3` at its start (ldr r3,=target; bl there), r3 free in each */
static const uint32_t boss_head[] = { 0x08002DD8u, 0x0800A2F0u, 0x0801A00Eu, 0x0800A18Eu, 0x0801A166u };
static const uint32_t boss_tail[] = { 0x0801AF0Eu, 0x0801A58Eu, 0x0801A2CCu, 0x0801A308u, 0x0800E3DEu, 0x0801A420u, 0x08010198u,
	0x0801A648u, 0x0800EB9Eu };

static void boss_call(Shim *s, uint32_t target) {
	lit(s, 3, target | 1u);
	bl(s, s->at);   /* (the bx r3 at its start) */
}

/* (a conditional branch at h[from] patched to h[to]) */
static void branch_to(Shim *s, int from, int to) { s->h[from] = (uint16_t)(s->h[from] | ((unsigned)(to - from - 2) & 0xFFu)); }

static void boss_prestep(void) {
	Shim s = { .at = XN_BN4_PRESTEP_BOSS };
	op(&s, 0x4718), op(&s, 0x46C0);                  /* bx r3; nop: the calls' way out (the entry past it, +4) */
	op(&s, 0xB590);                                  /* push {r4, r7, lr} */
	boss_call(&s, boss_head[0]);
	op(&s, 0x6D6F);                                  /* ldr r7,[r5,#0x54] */
	boss_call(&s, boss_head[1]);
	op(&s, 0x2101), op(&s, 0x4208);                  /* movs r1,#1; tst r0,r1 */
	const int b1 = s.k;
	op(&s, 0xD000);                                  /* beq the end: not fighting */
	boss_call(&s, boss_head[2]);
	boss_call(&s, boss_head[3]);
	op(&s, 0x4200);                                  /* tst r0,r0 */
	const int b2 = s.k;
	op(&s, 0xD100);                                  /* bne the end: time stopped */
	boss_call(&s, boss_head[4]);
	op(&s, 0x2101), op(&s, 0x0209), op(&s, 0x4208);  /* movs r1,#1; lsls r1,r1,#8; tst r0,r1 */
	const int b3 = s.k;
	op(&s, 0xD100);                                  /* bne the end: flag 0x100 */
	for (unsigned i = 0; i < sizeof boss_tail / sizeof *boss_tail; ++i) boss_call(&s, boss_tail[i]);
	const int end = s.k;
	op(&s, 0xBD90);                                  /* pop {r4, r7, pc} */
	branch_to(&s, b1, end), branch_to(&s, b2, end), branch_to(&s, b3, end);
	uint32_t size = 0;
	shim_put(&s, XN_BN4_PRESTEP_BOSS_SIZE, "bosses' pre-step", &size);
}

void xnavi_init_bn4_shims(const XNavi *n) {
	if (n->prestep.addr == XN_BN4_PRESTEP_BOSS_ENTRY) boss_prestep();
	bool banner = false, actor = false, obstacle = false;
	for (int i = 0; i < n->code.ncalls; ++i) {
		const uint32_t to = n->code.calls[i].to;
		banner |= to >= XN_BN4_BANNER && to < XN_BN4_BANNER + XN_BN4_BANNER_SIZE;
		actor |= to == XN_BN4_ACTOR_RUN;
		obstacle |= to == XN_BN4_OBSTACLE_RUN;
	}
	uint8_t *p = banner ? xv_put(XN_BN4_BANNER, XN_BN4_BANNER_SIZE, false) : NULL;
	for (unsigned i = 0; p && i < sizeof banner_code / sizeof *banner_code; ++i) put16(p + 2 * i, banner_code[i]);
	if (p) put32(p + 0x1C, BN6_BANNER | 1u), put32(p + 0x20, BN6_BANNER_UP | 1u);
	if (actor) actor_run_put(XN_BN4_ACTOR_RUN, BN6_ACTOR_RUN);
	if (obstacle) actor_run_put(XN_BN4_OBSTACLE_RUN, BN6_OBSTACLE_RUN);
}
