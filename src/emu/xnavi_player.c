/* xnavi_player.h: BN5's DarkMegaMan as one of BN6's player kind. */
#include "xnavi_player.h"

#include <stdint.h>
#include <stdio.h>

#include "bn5.h"
#include "bn5_darkmega.h"
#include "bn6.h"
#include "bn6_forms.h"
#include "bn6_navis.h"
#include "darkinvs.h"
#include "bytes.h"
#include "claims.h"
#include "emu.h"
#include "hook.h"
#include "rom.h"
#include "thumb_reloc.h"
#include "xchips_registry.h"
#include "xnavi_bn5.h"
#include "xnavi_install.h"
#include "xnavi_room.h"
#include "xvirus_move.h"
#include "xvirus_tx.h"

#define BUS 0x08000000u

_Static_assert(XN_PLAYER_FIRST_ID + XN_PLAYER_VERSIONS <= XN_MORE_IDS_END && XN_PLAYER_FIRST_ID >= XN_MORE_IDS,
	"DarkMegaMan's ids past the Navis' room");

/* whether battle object `obj` is a moved MegaMan of the player's kind (his NameID one of his ids) */
static bool player_is(uint32_t obj) {
	uint16_t id = hook_read16(obj + BN6_T1_NAME_ID);
	return id >= XN_PLAYER_FIRST_ID && id < XN_PLAYER_FIRST_ID + XN_PLAYER_VERSIONS;
}

/* his chip of BN5's id `bn5` as BN6 numbers it (the registry's), 0 where it names none */
static uint16_t chip6(uint32_t bn5) {
	const XChipReg *r = xreg_of_bn5((int)bn5);
	return r ? r->bn6 : 0;
}

/* where his copy holds BN5's address `a` (in his blocks), 0 none */
static uint32_t copy_of(const XVirusFamily *f, uint32_t a) {
	const XvBlock *b = xvirus_block_of(f, a);
	return b ? b->at + (a - b->start) : 0;
}

/* his chips' ids BN6's: the table's rows, and a movs past an immediate's reach made a call to a stub that sets it */
static void chips_set(const XnPlayer *p) {
	const XVirusFamily *f = &p->navi.code;
	const uint8_t *rom = xv_move_rom();
	for (int i = 0; i < p->nchips && !xv_failed(); ++i) {
		uint32_t row = p->chips + 8u * (uint32_t)i, at = copy_of(f, row), bn5 = get32(rom + (row - BUS)), bn6 = chip6(bn5);
		if (!at || !bn6 || bn6 > 0xFFFF) { xv_fail("his chip %u (row %d) has no BN6 id", (unsigned)bn5, i); return; }
		uint8_t *w = xv_put(at, 4, false);
		if (w) put32(w, bn6);
	}
	if (!p->chip_movs || xv_failed()) return;
	uint16_t movs = get16(rom + (p->chip_movs - BUS)), str = get16(rom + (p->chip_movs + 2 - BUS));
	uint32_t at = copy_of(f, p->chip_movs), bn6 = chip6(movs & 0xFFu);
	if ((movs & 0xFF00u) != 0x2000u || str != 0x6668u || !at || !bn6) { xv_fail("his chip's movs at %08x", (unsigned)p->chip_movs); return; }
	/* (the stub: ldr r0,[pc,#4]; str r0,[r5,#0x64]; bx lr; nop; .word BN6's id) */
	static const uint16_t stub[] = { 0x4801, 0x6668, 0x4770, 0x46C0 };
	uint8_t *s = xv_put(XN_PLAYER_CHIP_SET, sizeof stub + 4, true);
	for (size_t k = 0; s && k < sizeof stub / 2; ++k) put16(s + 2 * k, stub[k]);
	if (s) put32(s + sizeof stub, bn6);
	uint16_t hi, lo;
	uint8_t *c = xv_put(at, 4, false);
	if (!thumb_bl_encode(at, XN_PLAYER_CHIP_SET, &hi, &lo)) { xv_fail("his chip's stub out of a bl's reach"); return; }
	if (c) { put16(c, hi); put16(c + 2, lo); }
}

/* XN_PLAYER_SETUP: push {r6,r7,lr}; ldr r6,[r5,#0x58]; movs r7,#0xa0; adds r7,r7,r6; bl his setup 0; pop {r6,r7,pc}, as BN5's
 * dispatcher (0x0800F350) runs its table's entry 0 */
static void setup_set(const XnPlayer *p) {
	static const uint16_t head[] = { 0xB5C0, 0x6DAE, 0x27A0, 0x19BF };
	uint8_t *s = xv_put(XN_PLAYER_SETUP, sizeof head + 6, true);
	uint16_t hi, lo;
	if (!s || !thumb_bl_encode(XN_PLAYER_SETUP + sizeof head, xv_move_ref(p->setup0) & ~1u, &hi, &lo)) {
		xv_fail("his attack setup's stub");
		return;
	}
	for (size_t k = 0; k < sizeof head / 2; ++k) put16(s + 2 * k, head[k]);
	put16(s + sizeof head, hi);
	put16(s + sizeof head + 2, lo);
	put16(s + sizeof head + 4, 0xBDC0);
}

/* his state table in his home, his entries of BN6's player kind's tables (each still BN6's default), his stubs */
static void tables(const XNavi *n) {
	const XnPlayer *p = (const XnPlayer *)n;
	const XVirusFamily *f = &n->code;
	if (f->nstates != BN6_PLAYER_STATE_COUNT) { xv_fail("his state table, %d states", f->nstates); return; }
	uint8_t *st = xv_put(f->home + XV_HOME_STATES, 4u * (uint32_t)f->nstates, true);
	for (int i = 0; st && i < f->nstates; ++i) put32(st + 4 * i, xv_move_ref(f->states[i]));
	uint32_t s1 = copy_of(f, f->struct1), s2 = copy_of(f, p->struct2);
	if (!s1 || !s2) { xv_fail("his struct1 or struct2 is not in his blocks"); return; }
	static const uint32_t tables6[] = { BN6_PLAYER_KIND_STATES, BN6_PLAYER_KIND_AI, BN6_PLAYER_KIND_STRUCT1, BN6_PLAYER_KIND_STRUCT2,
		BN6_PLAYER_KIND_INIT, BN6_PLAYER_KIND_SPAWNED };
	static const uint32_t defaults[] = BN6_PLAYER_KIND_DEFAULTS;
	const uint32_t mine[] = { f->home + XV_HOME_STATES, xv_move_ref(p->ai_routine), s1, s2, xv_move_ref(p->init), xv_move_ref(p->spawned) };
	for (size_t k = 0; k < sizeof tables6 / sizeof *tables6 && !xv_failed(); ++k)
		xv_word(tables6[k] + 4u * XN_PLAYER_AI, defaults[k], mine[k]);
	/* (movs r0,#0; mvns r0,r0; adds r1,r0,#0; bx lr) */
	static const uint16_t no_unit[] = { 0x2000, 0x43C0, 0x1C01, 0x4770 };
	uint8_t *u = xv_put(XN_PLAYER_NO_UNIT, sizeof no_unit, true);
	for (size_t k = 0; u && k < sizeof no_unit / 2; ++k) put16(u + 2 * k, no_unit[k]);
	setup_set(p);
	chips_set(p);
}

/* (BN6_PLAYER_FORM_NAME, r5 him) a moved MegaMan keeps his NameID, as BN5's set-up writes none; (BN6_PLAYER_COLL_ARG) his
 * collision's r3 is 3, and (BN6_PLAYER_PALETTE) his palette 2, as BN5's give his AI: each on to `user` where he is the one */
static HookAct form_name(HookRegs *r, void *user) {
	if (!player_is(r->r[5])) return HOOK_CONTINUE;
	r->r[12] = (uint32_t)(uintptr_t)user | 1u;
	return HOOK_JUMP;
}

/* (BN6_PLAYER_CHARGE_READ, r5 the player, r0 1 or 2) his charged power attack's time by BN5's table, as BN5's
 * DeterminePowerAttackChargeTime (0x08010654) reads it for him: his AI data +5 or +7 its row, his side's buster's Charge
 * (NaviStats +3) its column; 0xFF where the row is none */
static HookAct charge_time(HookRegs *r, void *user) {
	const uint8_t *d = XR[XROM_BN5_COLONEL_US].data;
	if (!player_is(r->r[5]) || !d) return HOOK_CONTINUE;
	uint32_t ai = hook_read32(r->r[5] + BN6_T1_AI_DATA), side = hook_read8(r->r[5] + BN6_T1_ALLIANCE) & 1u;
	uint32_t row = hook_read8(ai + (r->r[0] == 1 ? 5u : 7u)), level = hook_read8(BN6_BATTLE_NAVI + side * BN6_BATTLE_NAVI_SIZE + 3u);
	r->r[0] = row == 0xFF || row >= BN5_POWER_ATTACKS || level > 4 ? 0xFFu : get16(d + (BN5_CHARGE_TIMES - BUS) + BN5_CHARGE_ROW * row + 2u * level);
	r->r[12] = (uint32_t)(uintptr_t)user | 1u;
	return HOOK_JUMP;
}

/* (BN6_PLAYER_INIT_AI_NEXT, r5 the player set up) his AI data BN5's 0x140 bytes, the DS chip AI's state past BN6's 0x100 */
static HookAct init_ai(HookRegs *r, void *user) {
	(void)user;
	if (!player_is(r->r[5])) return HOOK_CONTINUE;
	darkinvs_adopt_side1(r->r[5]);
	/* (his side's chip AI's lists as BN5's battle leaves a side no save fills, every byte 0xFF (BN5's 0x0802BE1E and 0x0802BE30 fill them so): none of
	 * its chips, so his chip AI's own pick finds none, as BN5's; BN6's are zeroed with the battle's RAM, chip 0 to it) */
	uint32_t list = BN6_DARK_LISTS + (hook_read8(r->r[5] + BN6_T1_ALLIANCE) & 1u) * BN5_DARK_LIST_SIZE;
	for (uint32_t k = 0; k < BN5_DARK_LIST_SIZE; k += 4) hook_write32(list + k, 0xFFFFFFFFu);
	return HOOK_CONTINUE;
}

const XNavi *const xnavi_player_moved = &xnavi_darkmega.navi;

bool xnavi_player_engine_copy(uint32_t from) {
	/* (BN5's move's setAttack 0x0800F22C, its attack setup 0 0x0800F51A on, its family 0x11 and arm 0x080EBA9A on: the starts of
	 * his blocks that tools/xdarkmega.py copies of them) */
	return from == 0x0800F22Cu || from == 0x0800F51Au || from == 0x080EBA9Au;
}

bool xnavi_player_install(int which) {
	static bool hooked;
	if (which != XNAVI_BN5 || !XR[XROM_BN5_COLONEL_US].data) return false;
	if (!xnavi_install_player(&xnavi_darkmega.navi, XN_PLAYER_KIND, tables)) return false;
	if (!hooked) {
		claims_begin(XN_CLAIMS);
		/* (his collision's r3 BN5's 3, as for an actor: BN6_PLAYER_COLL_ARG; the same hook's test, his NameID) */
		hooked = emu_hook(BN6_PLAYER_FORM_NAME, form_name, (void *)(uintptr_t)BN6_PLAYER_FORM_NAME_END) &&
			emu_hook(BN6_PLAYER_COLL_ARG, form_name, (void *)(uintptr_t)BN6_PLAYER_COLL_ARG_3) &&
			emu_hook(BN6_PLAYER_PALETTE, form_name, (void *)(uintptr_t)BN6_PLAYER_PALETTE_ROWS) &&
			emu_hook(BN6_PLAYER_DRAIN_READ, form_name, (void *)(uintptr_t)BN6_AI_DRAIN_DONE) && emu_hook(BN6_PLAYER_INIT_AI_NEXT, init_ai, NULL) &&
			emu_hook(BN6_COUNTER_TIME_PLAYER, form_name, (void *)(uintptr_t)BN6_COUNTER_TIME_SET) &&
			emu_hook(BN6_PLAYER_CAN_ACT, form_name, (void *)(uintptr_t)BN6_PLAYER_CAN_ACT_YES) &&
			emu_hook(BN6_PLAYER_POWER_STEP, form_name, (void *)(uintptr_t)BN6_PLAYER_POWER_DONE) &&
			emu_hook(BN6_PLAYER_CHARGE_READ, charge_time, (void *)(uintptr_t)BN6_PLAYER_CHARGE_DONE) &&
			emu_hook(BN6_PLAYER_MOOD_STEP, form_name, (void *)(uintptr_t)BN6_PLAYER_MOOD_END);
		claims_end();
	}
	return hooked;
}

int xnavi_player_hp(int version) {
	const uint8_t *d = XR[XROM_BN5_COLONEL_US].data;
	if (!d || version < 0 || version >= XN_PLAYER_VERSIONS) return -1;
	return d[BN5_DARKMEGA_HP - BUS + (uint32_t)version] * BN5_DARKMEGA_HP_STEP;
}

