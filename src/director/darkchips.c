/* The run's DarkChips (darkchips.h). */
#include "darkchips.h"

#include <string.h>
#include <stddef.h>

#include "data.h"
#include "save_blob.h"
#include "xchips_registry.h"

#define DARK_MAGIC 0x444B4331u   /* "DKC1" */

/* (it grows at its end, so a run saved before the flame's layer was kept
 * reads with none kept: save_read_blob_upto) */
typedef struct {
	uint32_t seed;
	uint8_t count[DARK_KINDS];
	uint16_t flame_depth;        /* the layer whose flame is kept, 0 none */
	uint8_t flame_side;          /* ... its side kind */
	uint8_t flame_kind;          /* ... the kind it holds + 1 (0: none there), DARK_FLAME_BN6 where it is BN6's */
	uint8_t four[DARK_FOUR];   /* appended in December 2026, old saves zero-fill the new tail */
} DarkSave;
static DarkSave dark;
_Static_assert(offsetof(DarkSave, four) == 20 && offsetof(DarkSave, seed) == 0 && offsetof(DarkSave, count) == 4 &&
	offsetof(DarkSave, flame_depth) == 16 && offsetof(DarkSave, flame_side) == 18 && offsetof(DarkSave, flame_kind) == 19,
	"DarkChip save layout changed");
#define DARK_FLAME_BN6 0x80
#define DARK_FLAME_BN4 0x40
uint16_t dark_dev_mask;

void dark_new_run(uint32_t seed) {
	memset(&dark, 0, sizeof dark);
	dark.seed = seed;
	for (int k = 0; k < DARK_KINDS; ++k) dark.count[k] = (uint8_t)(dark_dev_mask >> k & 1);
}

void dark_begin(uint32_t seed) {
	if (dark.seed != seed) dark_new_run(seed);
}

void dark_save(void) { save_write_blob("run.dark", DARK_MAGIC, &dark, sizeof dark); }

void dark_load(uint32_t seed) {
	if (!save_read_blob_upto("run.dark", DARK_MAGIC, &dark, sizeof dark) || dark.seed != seed) dark_new_run(seed);
}

int dark_count(int k) {
	if (k < 0 || k >= DARK_TOTAL) return 0;
	return k < DARK_KINDS ? dark.count[k] : dark.four[k - DARK_KINDS];
}

void dark_give(int k) {
	if (k >= DARK_KINDS && k < DARK_TOTAL) dark.four[k - DARK_KINDS] = 1;
	else if (k >= 0 && k < DARK_KINDS) dark.count[k] = 1;   /* (one of each, as BN5's folder takes them) */
}

/* BN6's five by DarkChipID, as BN5's kinds (DrkSword 188, DarkThnd 193,
 * DrkRecov 194, DarkInvs 189, DarkPlus 190: paired by name, docs/rom/) */
static const int8_t bn6_kinds[DARK_BN6_COUNT] = { 1, 6, 7, 2, 3 };

int dark_bn6_kind(int id) { return id >= DARK_BN6_FIRST && id < DARK_BN6_FIRST + DARK_BN6_COUNT ? bn6_kinds[id - DARK_BN6_FIRST] : -1; }

int dark_bn6_id(int k) {
	for (int i = 0; i < DARK_BN6_PLAYED; ++i)
		if (bn6_kinds[i] == k) return DARK_BN6_FIRST + i;
	return 0;
}

static const XChipReg4 *flame_row(int k) {
	static const uint16_t source[DARK_FOUR] = { 187, 189, 190, 192, 193, 82, 216, 213, 303, 308 };
	return k >= DARK_KINDS && k < DARK_TOTAL ? xreg4_of(source[k - DARK_KINDS]) : NULL;
}

int dark_flame_code(int k) {
	const XChipReg4 *r = flame_row(k);
	if (!r) return CHIP_CODE_STAR;
	for (unsigned i = 0; i < sizeof r->codes; ++i)
		if (r->codes[i] == CHIP_CODE_STAR) return CHIP_CODE_STAR;
	return r->codes[0];
}

int dark_chip_id(int k) {
	const XChipReg4 *four = flame_row(k);
	if (four) return four->bn6;
	const XChipReg *r = k >= 0 && k < DARK_KINDS ? xreg_of_bn5(DARK_FIRST_BN5_ID + k) : NULL;
	return r ? r->bn6 : 0;
}

int dark_chip_kind(int id) {
	for (int k = 0; id > 0 && k < DARK_KINDS; ++k)
		if (dark_chip_id(k) == id) return k;
	return -1;
}

unsigned dark_kinds_offered(bool bn5, bool plus) {
	unsigned m = 0;
	for (int i = 0; i < DARK_BN6_PLAYED; ++i) m |= 1u << bn6_kinds[i];
	return bn5 ? ((1u << DARK_KINDS) - 1) & ~(plus ? 0u : 1u << DARK_PLUS_KIND) : m;
}

int dark_flame_pick(uint32_t seed, int depth, bool bn6, const uint8_t held[DARK_KINDS], unsigned offered) {
	int n = bn6 ? DARK_BN6_PLAYED : DARK_KINDS;
	uint32_t h = seed ^ (uint32_t)depth * 2654435761u;
	/* (BN5's as it was; BN6's mixed first, so seeds that differ in their
	 * low bits alone, a test's 1 to 12, start apart too) */
	int k0 = (int)((bn6 ? (h * 2246822519u) >> 16 : h >> 8) % (uint32_t)n);
	for (int j = 0; j < n; ++j) {
		int i = (k0 + j) % n, k = bn6 ? bn6_kinds[i] : i;
		if (!held[k] && (offered >> k & 1)) return k;
	}
	return -1;
}

int dark_flame_of(uint32_t seed, int depth, int side, bool bn6, unsigned offered) {
	uint8_t net = bn6 ? DARK_FLAME_BN6 : 0;
	if (dark.flame_depth == depth && dark.flame_side == side && dark.flame_kind && (dark.flame_kind & (DARK_FLAME_BN6 | DARK_FLAME_BN4)) == net)
		return (dark.flame_kind & ~DARK_FLAME_BN6) - 1;
	int k = dark_flame_pick(seed, depth, bn6, dark.count, offered);
	dark.flame_depth = (uint16_t)depth;
	dark.flame_side = (uint8_t)side;
	dark.flame_kind = (uint8_t)(k >= 0 ? (k + 1) | net : 0);
	return k;
}

/* A BN4 flame draws without replacement. The saved offer stays on its
 * layer after taking it, as the BN5 and BN6 flames do. */
int dark_flame_four(uint32_t seed, int depth, int side) {
	if (dark.flame_depth == depth && dark.flame_side == side && (dark.flame_kind & DARK_FLAME_BN4)) {
		int offer = dark.flame_kind - DARK_FLAME_BN4 - 1;
		if (offer >= 0 && offer < DARK_FOUR) return DARK_KINDS + offer;
	}
	uint32_t h = seed ^ (uint32_t)depth * 2654435761u;
	int start = (int)(((h * 2246822519u) >> 16) % DARK_FOUR);
	for (int j = 0; j < DARK_FOUR; ++j) {
		int i = (start + j) % DARK_FOUR;
		if (dark.four[i]) continue;
		dark.flame_depth = (uint16_t)depth;
		dark.flame_side = (uint8_t)side;
		dark.flame_kind = (uint8_t)(DARK_FLAME_BN4 | (i + 1));
		return DARK_KINDS + i;
	}
	return -1;
}

void dark_price_hp(int base, int max, int hp, int out[3]) {
	out[0] = base > DARK_PRICE + 10 ? base - DARK_PRICE : 10;
	out[1] = max - (base - out[0]);
	out[2] = hp > out[1] ? out[1] : hp;
}

bool dark_chip_is(int id) { return dark_chip_kind(id) >= 0; }

bool dark_bn4_is(int id) { return xreg4_dark(id); }

unsigned dark_ran_add(unsigned ran, int id, int dark_id) {
	if (dark_bn4_is(id)) return ran | DARK_RAN_BN4;
	if (!dark_chip_is(id)) return ran;
	return ran | (dark_id >= 0 && dark_id < DARK_BN6_COUNT ? 1u << dark_id : DARK_RAN_BN5);
}
