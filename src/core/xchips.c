/* Another game's chips as BN6's, by name (xchips.h). */
#include "xchips.h"

#include "chip_entry.h"

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#include "bn4.h"
#include "bn5.h"
#include "bn6.h"
#include "chips.h"
#include "data.h"
#include "rom.h"
#include "xchips_registry.h"

#include "xchips_names.inc"

_Static_assert(sizeof name_no6 / sizeof *name_no6 == CHIPS_BN6_RECORDS && sizeof name_no5 / sizeof *name_no5 == BN5_CHIPS &&
	sizeof name_no4 / sizeof *name_no4 == BN4_CHIP_COUNT, "tools/chip_namesakes.py writes a number for each chip");

int xchips_name_no(int game, int id) {
	if (game == 5) return id > 0 && id < BN5_CHIPS ? name_no5[id] : 0;
	if (game == 4) return id > 0 && id < BN4_CHIP_COUNT ? name_no4[id] : 0;
	const XChipReg *r = xreg_at(id);
	if (r) return name_no5[r->bn5];
	const XChipReg4 *r4 = xreg4_at(id);
	if (r4) return name_no4[r4->bn4];
	return id > 0 && id < CHIPS_BN6_RECORDS ? name_no6[id] : 0;
}

int xchips_pair(const uint16_t *names6, int n6, const uint16_t *namesx, int nx, uint16_t *to_x, uint16_t *from_x) {
	int paired = 0;
	for (int i = 0; i < n6; ++i) {
		to_x[i] = 0;
		for (int j = 1; i > 0 && names6[i] && j < nx && !to_x[i]; ++j)
			if (names6[i] == namesx[j]) to_x[i] = (uint16_t)j;
		paired += to_x[i] != 0;
	}
	/* (and back: each of the other game's chips of a name BN6 has) */
	for (int j = 0; j < nx; ++j) {
		from_x[j] = 0;
		for (int i = 1; j > 0 && namesx[j] && i < n6 && !from_x[j]; ++i)
			if (namesx[j] == names6[i]) from_x[j] = (uint16_t)i;
	}
	return paired;
}

int xchips_code(const uint8_t codes[4], int code) {
	for (int i = 0; i < 4; ++i)
		if (codes[i] == code) return code;
	for (int i = 0; i < 4; ++i)
		if (codes[i] == 26) return 26;
	return codes[0] <= 26 ? codes[0] : code;
}

int xchips_out(const uint16_t *folder, int n, const uint16_t *to_x, int n6, uint16_t *out, int max) {
	int k = 0;
	for (int i = 0; i < n; ++i) {
		int id = (int)chip_entry_id(folder[i]);
		if (folder[i] == 0xFFFF || !id || (id < n6 && to_x[id])) continue;
		bool again = false;
		for (int e = 0; e < i && !again; ++e) again = folder[e] != 0xFFFF && (int)chip_entry_id(folder[e]) == id;
		if (again) continue;
		if (k < max) out[k] = (uint16_t)id;
		++k;
	}
	return k;
}

static int has(const uint8_t codes[4], int code) {
	for (int i = 0; i < 4; ++i)
		if (codes[i] == code) return 1;
	return 0;
}

int xchips_fit(const uint8_t other[4], const uint8_t bn6[4], const uint8_t folder[3], int code, int row) {
	if (!(row & 1)) return code;
	for (int k = 0; k < 3 && folder[k]; ++k)
		if (has(other, folder[k] - 1) && has(bn6, folder[k] - 1)) return folder[k] - 1;
	return code;
}

/* ---- the run's chips and BN5's, paired at run time ---- */

static uint16_t to_bn5[XREG_IDS], from_bn5[BN5_CHIPS];
static int paired;   /* BN6's chips paired by name (on the main thread: the director's words read them) */

/* Only Gregar's own names participate in the first pairing pass, and
 * explicit registry rows take precedence. */
static void pair(void) {
	if (paired || !XR[XROM_BN5_DS_US].data || !R.data) return;
	paired = xchips_pair(name_no6, XCHIPS_BN6, name_no5, BN5_CHIPS, to_bn5, from_bn5);
	for (int i = 0; i < xreg_count; ++i)
		if (xreg_own(&xreg_rows[i]) || xreg4_at(xreg_rows[i].bn6)) to_bn5[xreg_rows[i].bn6] = xreg_rows[i].bn5;
}

static int xchips_paired(void) {
	pair();
	return paired;
}

int xchips_bn6_of(int x) {
	pair();
	return paired && x > 0 && x < BN5_CHIPS ? from_bn5[x] : 0;
}

int xchips_run_chip(int x) {
	const XChipReg *r = xchips_paired() ? xreg_of_bn5(x) : NULL;
	int id = r ? r->bn6 : xchips_bn6_of(x);
	return id && !chips_sits_out(id) ? id : 0;
}

int xchips_kind(int kind, uint16_t *out, int max) {
	const uint8_t *d = XR[XROM_BN5_DS_US].data;
	if (!xchips_paired() || !d || kind < 0) return 0;
	int n = 0;
	for (int id = 1; id < XCHIPS_BN6_STANDARD && n < max; ++id)
		if (to_bn5[id] && d[BN5_CHIP_RECORDS + 0x2Cu * to_bn5[id] + BN5_CHIP_KIND] == kind) out[n++] = (uint16_t)id;
	return n;
}


int xchips_darkloid_chip(int ai, int version) {
	/* (BN5's V1 chip of each Darkloid the registry holds, its SP and DS
	 * after it: its records, family 0x41 by the Navi's subfamily) */
	static const struct { uint8_t ai; uint16_t v1; } V1[] = { { BN5_NAVI_SHADEMAN, 260 }, { BN5_NAVI_BLIZZARDMAN, 263 }, { BN5_NAVI_CLOUDMAN, 266 },
		{ BN5_NAVI_COSMOMAN, 269 } };
	int step = version == XCHIPS_VERSION_SP ? 1 : version == XCHIPS_VERSION_DS ? 2 : version ? -1 : 0;
	for (size_t i = 0; i < sizeof V1 / sizeof *V1 && step >= 0; ++i)
		if (V1[i].ai == ai) return xchips_run_chip(V1[i].v1 + step);
	return 0;
}

bool xchips_for_dark(int id) {
	enum { WHILE_NOT_DARK = 1 };   /* (0 at any time, any other only while dark) */
	const XChipReg *r = xreg_at(id);
	const uint8_t *d = XR[XROM_BN5_DS_US].data;
	return r && xreg_own(r) && d && d[BN5_CHIP_RECORDS + BN6_CHIP_RECORD_SIZE * (uint32_t)r->bn5 + BN5_CHIP_DARK_GATE] > WHILE_NOT_DARK;
}

/* BN6's chip `id`'s four codes as its record holds them (0-25 A-Z, 26 *,
 * 0xFF none: the All * helper's aside, which the battle's results apply
 * as they lean, encounter.c) */
static void codes_of(int id, uint8_t out[4]) {
	const uint8_t *rec = chips_record(id);
	for (uint32_t i = 0; i < 4; ++i) out[i] = rec ? rec[BN6_CHIP_CODES + i] : 0xFF;
}

bool xchips_kept_out(int id) { return !id || xreg4_dark(id) || xchips_for_dark(id) || id == XREG_BUGCHAIN || xreg4_operator(id); }

/* A chip entry as BN6's chip `id` in its code (the stand-in's zenny where
 * there is none, where it is kept out (xchips_kept_out), where it sits out
 * of BN6's battles, or where the pack has no entry to count it in: a
 * Program Advance's id, 603-634) */

static uint16_t reward_as(int id, uint16_t v) {
	if (xchips_kept_out(id) || chips_sits_out(id) || !bn6_pack_holds((unsigned)id)) return (uint16_t)(1u << 14 | XCHIPS_STAND_IN);
	uint8_t codes[4];
	codes_of(id, codes);
	return reward_chip((unsigned)id, (unsigned)xchips_code(codes, (int)(chip9_code(v) & 0x1F)));
}

/* BN5's chip `x` as its reward rows pay it: a Navi's DS chip, which only a
 * dark win pays (xchips_kept_out), as his first, two before it. His V3's row
 * holds four of the DS among sixteen of the first, his SP's four of twenty */
static int row_chip(int x) {
	int id = xchips_run_chip(x);
	const uint8_t *d = XR[XROM_BN5_DS_US].data;
	bool ds = xchips_for_dark(id) && d[BN5_CHIP_RECORDS + BN6_CHIP_RECORD_SIZE * (uint32_t)x + BN6_CHIP_PARAMS] == XCHIPS_VERSION_DS;
	return ds ? xchips_run_chip(x - 2) : id;
}

uint16_t xchips_reward_bn6(uint16_t v) {
	if (v == 0xFFFF || v >> 14) return v;
	/* (the registry's id where it registers the chip, BN6's of its name
	 * otherwise; none, or one that sits out of BN6's battles, the
	 * stand-in's zenny: docs/multirom/one-net.md, BN5's viruses' own
	 * rewards) */
	return reward_as(row_chip((int)chip9_id(v)), v);
}

/* ---- BN4 Red Sun's chips as a run's (docs/multirom/bn4.md, Its viruses'
 * rewards; docs/multirom/bn4-chips.md, The build plan's unit 0) ---- */

#define BUS 0x08000000u
static uint16_t from_bn4[BN4_CHIP_COUNT];
static uint16_t named_bn4[BN4_CHIP_COUNT];   /* (... and each one's by its name alone, whatever its class: xchips_bn4_named) */
static bool bn4_paired;

int xchips_v1_of(const uint8_t *version, const uint16_t *navi, const uint8_t *cls, int n, int x) {
	if (x <= 0 || x >= n || cls[x] != 1 || (version[x] != XCHIPS_VERSION_SP && version[x] != XCHIPS_VERSION_DS)) return 0;
	int v = x - (version[x] - XCHIPS_VERSION_SP + 1);
	return v > 0 && cls[v] == 1 && !version[v] && navi[v] == navi[x] ? v : 0;
}

bool xchips_sp(int id) { return id >= XCHIPS_SP_FIRST && id <= XCHIPS_SP_LAST && (id - XCHIPS_SP_FIRST) % 3 == 0; }

static const uint8_t *bn4_record(const uint8_t *d4, int x) { return d4 + (BN4_CHIP_RECORDS - BUS) + BN6_CHIP_RECORD_SIZE * (uint32_t)x; }

/* the registry's own id for BN5's chip of BN4's chip `bn4`'s name (BN5's
 * ROM read), 0 none or a Program Advance (no reward names one) */
static int registry_named(int bn4) {
	/* SearchMan has a separate BN4 attack. Keep its three reserved records. */
	if (!paired || !name_no4[bn4] || xreg4_of(bn4)) return 0;
	for (int j = 1; j < BN5_CHIPS; ++j) {
		const XChipReg *r = name_no4[bn4] == name_no5[j] ? xreg_of_bn5(j) : NULL;
		if (r && xreg_own(r) && r->how != XREG_PA && r->how != XREG_CAPSULE) return r->bn6;
	}
	return 0;
}

/* The run's chip of V1 `y`'s Navi in BN4's version `version`: the
 * registry's row of BN5's id as many after the V1's, its record of that
 * version (BN5 orders them V1, SP, DS as BN4 does); else BN6's own chip of
 * the V1's family and subfamily that is an SP (BN6's Navi chips are V1,
 * EX and SP: none is a DS); 0 none */
static int run_version(int y, int version) {
	const XChipReg *v1 = xreg_at(y);
	/* Gregar has ProtoMan and his SP, the DS cartridge has his DS grade. */
	if (!v1 && version == XCHIPS_VERSION_DS) v1 = xreg_named(y);
	if (v1) {
		const XChipReg *r = paired ? xreg_of_bn5(v1->bn5 + version - XCHIPS_VERSION_SP + 1) : NULL;
		const uint8_t *d5 = XR[XROM_BN5_DS_US].data;
		return r && xreg_own(r) && d5[BN5_CHIP_RECORDS + BN6_CHIP_RECORD_SIZE * (uint32_t)r->bn5 + BN6_CHIP_PARAMS] == version ? r->bn6 : 0;
	}
	const uint8_t *ry = chips_record(y);
	if (version != XCHIPS_VERSION_SP || !ry) return 0;
	for (int i = 1; i < XCHIPS_BN6; ++i) {
		const uint8_t *ri = chips_record(i);
		if (ri && ri[BN6_CHIP_FAMILY] == ry[BN6_CHIP_FAMILY] && ri[BN6_CHIP_SUBFAMILY] == ry[BN6_CHIP_SUBFAMILY] && xchips_sp(i)) return i;
	}
	return 0;
}

/* (once, where both ROMs are read; BN5's registry rows where its ROM is
 * read too) A BN4 chip pays the run's chip it is, by three rules, each
 * one chip per name as the registry's (docs/multirom/bn4-chips.md, unit
 * 0): by name, BN6's own of its name whatever their classes (BN6's ten
 * standard chips BN4 calls Mega: Muramasa to SuprVulc, a folder chip in
 * both); else by name, the registry's own id of BN5's chip of its name
 * (Z Saver, the moved, the playing records, a DarkChip: its 34 that a
 * reward can name, none of its Program Advances); else by Navi and
 * version, BN4's SP and DS (spelt with letters where BN6 and BN5 mark
 * them) as the run's chip of their V1's Navi in that version. BN4's
 * pseudo-chips and Program Advances pair none (its Giga FinalGun's
 * namesake in BN6 is a pseudo-chip: it waits for an id of its own) */
static void pair_bn4(void) {
	const uint8_t *d4 = XR[XROM_BN4_RED_SUN_US].data;
	if (bn4_paired || !d4 || !R.data) return;
	pair();
	static uint16_t to_bn4[XCHIPS_BN6], navi[BN4_CHIP_COUNT];
	static uint8_t cls[BN4_CHIP_COUNT], version[BN4_CHIP_COUNT];
	for (int i = 1; i < BN4_CHIP_COUNT; ++i) {
		const uint8_t *rec = bn4_record(d4, i);
		cls[i] = rec[BN4_CHIP_CLASS];
		version[i] = rec[BN6_CHIP_PARAMS];
		navi[i] = (uint16_t)(rec[BN6_CHIP_FAMILY] << 8 | rec[BN6_CHIP_SUBFAMILY]);
	}
	xchips_pair(name_no6, XCHIPS_BN6, name_no4, BN4_CHIP_COUNT, to_bn4, from_bn4);
	/* (one chip under two spellings, xreg4_alias: BN6's) */
	for (int k = 0; k < xreg4_alias_count; ++k) from_bn4[xreg4_alias[k][0]] = xreg4_alias[k][1];
	/* (each one's run id by its name alone first, whatever its class: xchips_bn4_named) */
	for (int x = 1; x < BN4_CHIP_COUNT; ++x) named_bn4[x] = from_bn4[x] ? from_bn4[x] : (uint16_t)registry_named(x);
	for (int x = 1; x < BN4_CHIP_COUNT; ++x)
		if (cls[x] > XCHIPS_GIGA) from_bn4[x] = 0;
		else if (!from_bn4[x]) from_bn4[x] = (uint16_t)registry_named(x);
	for (int x = 1; x < BN4_CHIP_COUNT; ++x) {
		int v = from_bn4[x] ? 0 : xchips_v1_of(version, navi, cls, BN4_CHIP_COUNT, x);
		if (v && from_bn4[v]) from_bn4[x] = (uint16_t)run_version(from_bn4[v], version[x]);
	}
	/* (and the registry's row of its own, unit 2: its id there, which pays once its code plays; until then it sits out
	 * and a reward of it is the stand-in's, reward_as) */
	for (int x = 1; x < BN4_CHIP_COUNT; ++x)
		if (!from_bn4[x] && xreg4_of(x) && xreg4_of(x)->how != XREG_PA) from_bn4[x] = xreg4_of(x)->bn6;
	bn4_paired = true;
}

int xchips_bn4_paid(int x) {
	pair_bn4();
	return bn4_paired && x > 0 && x < BN4_CHIP_COUNT ? from_bn4[x] : 0;
}

int xchips_bn4_named(int x) {
	pair_bn4();
	return bn4_paired && x > 0 && x < BN4_CHIP_COUNT ? named_bn4[x] : 0;
}

uint16_t xchips_reward_bn4(uint16_t v) {
	if (v == 0xFFFF || v >> 14) return v;
	return reward_as(xchips_bn4_paid((int)chip9_id(v)), v);
}
