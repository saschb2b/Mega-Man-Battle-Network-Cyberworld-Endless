/* SubChip, in the PET's own screen (docs/rom/pet-and-second-screen.md).
 * Keep BN6's held counts, check at full HP, confirmation and TakeItem. */
#include "subchip_text.h"

#include <stdio.h>

#include "bn6.h"
#include "claims.h"
#include "emu.h"
#include "rom.h"
#include "run.h"
#include "shop.h"
#include "text.h"

static const uint8_t order[] = { SUB_MINI_ENERGY, SUB_HALF_ENERGY, SUB_FULL_ENERGY, SUB_SNEAK_RUN, SUB_UNTRAP, SUB_UNLOCKER };

/* Each time BN6 counts the items, put each pair (id, count) under its
 * own label. The cursor reads both the description and use from here. */
static HookAct rows(HookRegs *r, void *user) {
	(void)user;
	if (r->r[7] != SUB_UNLOCKER + 1) return HOOK_CONTINUE;
	uint16_t pairs[sizeof order];
	for (unsigned i = 0; i < sizeof order; ++i)
		pairs[i] = hook_read16(r->r[4] + 2u * (unsigned)(order[i] - SUB_MINI_ENERGY));
	for (unsigned i = 0; i < sizeof order; ++i) hook_write16(r->r[4] + 2 * i, pairs[i]);
	return HOOK_CONTINUE;
}

static int gain(uint32_t menu, int id) {
	int max = hook_read16(menu + BN6_SUBCHIP_MAX), missing = max - hook_read16(menu + BN6_SUBCHIP_HP);
	int amount = max;
	if (id == SUB_MINI_ENERGY) amount = max < 200 ? 50 : max / 4;
	if (id == SUB_HALF_ENERGY) amount = max / 2;
	return amount < missing ? amount : missing;
}

/* Both unpacked archives end before +0x200. The last 256 bytes have
 * room for the description at the cursor and the result of a use. */
#define DESCRIPTION 0x200
#define RESULT 0x240

static void script(unsigned index, unsigned offset, const char *line, bool result) {
	uint8_t buf[64];
	int n = 0;
	if (result) {
		buf[n++] = 0xE8; buf[n++] = 8;   /* open the menu box */
		buf[n++] = 0xFA; buf[n++] = 1; buf[n++] = 0;   /* current Navi */
	}
	n += ta_encode(line, buf + n, (int)sizeof buf - n - 3);
	if (result) { buf[n++] = 0xE7; buf[n++] = 0; }   /* wait for A */
	buf[n++] = 0xE6;
	for (int i = 0; i < n; ++i) hook_write8(BN6_SUBCHIP_TEXT + offset + (unsigned)i, buf[i]);
	hook_write16(BN6_SUBCHIP_TEXT + 2 * index, (uint16_t)offset);
}

static HookAct describe(HookRegs *r, void *user) {
	(void)user;
	int id = (int)r->r[1] + SUB_MINI_ENERGY;
	if (id == SUB_UNTRAP) {
		script(r->r[1], DESCRIPTION, "Open Red\nData safely", false);
		return HOOK_CONTINUE;
	}
	/* (what it does besides BN6's "No weak viruses": area_game.c) */
	if (id == SUB_SNEAK_RUN && run_extra(EXTRA_GAMES)) {
		script(r->r[1], DESCRIPTION, "No weak\nviruses or\nlookouts", false);
		return HOOK_CONTINUE;
	}
	if (!shop_heal_name(id)) return HOOK_CONTINUE;
	const char *what = id == SUB_MINI_ENERGY ? "25% max HP\nMin. 50 HP" : id == SUB_HALF_ENERGY ? "50% max HP" : "All lost HP";
	char line[48];
	int hp = gain(r->r[5], id);
	if (hp) snprintf(line, sizeof line, "%s\n+%d HP", what, hp);
	else snprintf(line, sizeof line, "%s\nHP full", what);
	script(r->r[1], DESCRIPTION, line, false);
	return HOOK_CONTINUE;
}

/* r0 stays the item ID for the question and for TakeItem. Snapshot
 * the gain here, before the HP counter starts moving. */
static HookAct heal(HookRegs *r, void *user) {
	(void)user;
	int hp = gain(r->r[5], (int)r->r[0]);
	r->r[1] = (uint32_t)hp;
	char line[40];
	snprintf(line, sizeof line, "\nrecovers\n%d HP!", hp);
	script(8, RESULT, line, true);
	return HOOK_CONTINUE;
}

/* One HP a frame would take 25 seconds at 1500 HP. Finish within a
 * second, leaving BN6's B to finish at once and the last step exact. */
static HookAct tick(HookRegs *r, void *user) {
	(void)user;
	if (r->r[4] == 1) {
		uint32_t left = hook_read16(r->r[5] + BN6_SUBCHIP_LEFT);
		uint32_t step = (hook_read16(r->r[5] + BN6_SUBCHIP_MAX) + 59u) / 60;
		r->r[4] = step < left ? step : left;
	}
	return HOOK_CONTINUE;
}

static uint32_t use_handler(int id) {
	return BN6_SUBCHIP_USE + sizeof(uint32_t) * (uint32_t)(id - SUB_MINI_ENERGY);
}

void subchip_install(void) {
	if (rom_u16(rom_off(BN6_SUBCHIP_ROWS)) != 0x2F85 || rom_u16(rom_off(BN6_SUBCHIP_HEAL)) != 0x82E9 ||
		rom_u16(rom_off(BN6_SUBCHIP_TICK)) != 0x2708 || rom_u16(rom_off(BN6_SUBCHIP_DESCRIBE)) != 0x4808 ||
		rom_u32(rom_off(BN6_SUBCHIP_USE)) != rom_u32(rom_off(use_handler(SUB_FULL_ENERGY)))) return;
	for (unsigned i = 0; i < sizeof order; ++i)
		if (rom_u16(rom_off(BN6_SUBCHIP_LABELS) + 2 * i) != SUB_MINI_ENERGY + i) return;
	claims_begin("the PET's SubChips (subchip_text.c)");
	emu_hook(BN6_SUBCHIP_ROWS, rows, NULL);
	emu_hook(BN6_SUBCHIP_DESCRIBE, describe, NULL);
	emu_hook(BN6_SUBCHIP_HEAL, heal, NULL);
	emu_hook(BN6_SUBCHIP_TICK, tick, NULL);
	emu_write32(use_handler(SUB_HALF_ENERGY), rom_u32(rom_off(BN6_SUBCHIP_USE)));
	for (unsigned i = 0; i < sizeof order; ++i) emu_write8(BN6_SUBCHIP_LABELS + 2 * i, order[i]);
	claims_end();
}
