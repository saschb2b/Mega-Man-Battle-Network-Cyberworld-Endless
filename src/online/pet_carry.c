/* pet_carry.h. */
#include "pet_carry.h"

#include <string.h>

#include "bytes.h"
#include "chip_entry.h"
#include "xchips_registry.h"

const PetCarryRegion pet_carry_regions[PET_CARRY_REGIONS] = {
	{ BN6_EVENT_FLAGS, PET_CARRY_MAIN },
	{ BN6_NAVICUST_LINE, BN6_NAVICUST_LINE_BYTES },
	{ BN6_PACK_EXT, PET_CARRY_EXT },
	{ BN6_PACK_SAVE, BN6_PACK_SAVE_BYTES },
};

void pet_carry_clear(PetCarry *c, uint32_t seed, int32_t depth, uint32_t bits) {
	memset(c, 0, sizeof *c);
	c->seed = seed;
	c->depth = depth;
	c->bits = bits < PET_CARRY_BYTES ? bits : 0;
}

static unsigned counted(const PetCarry *c) {
	unsigned n = 0;
	for (unsigned k = 0; k < PET_CARRY_BYTES; ++k) n += c->mask[k] != 0;
	return n;
}

unsigned pet_carry_note(PetCarry *c, const uint8_t *open, const uint8_t *shut) {
	unsigned n = 0;
	for (unsigned k = 0; k < PET_CARRY_BYTES; ++k) {
		uint8_t m = open[k] ^ shut[k];
		if (!m) continue;
		++n;
		/* (a flag's byte: the bits this session changed, the others the Square's own; any other byte whole,
		 * as the first session found it) */
		if (k < c->bits) {
			uint8_t first = (uint8_t)(m & ~c->mask[k]);
			c->old[k] = (uint8_t)((c->old[k] & ~first) | (open[k] & first));
			c->now[k] = (uint8_t)((c->now[k] & ~m) | (shut[k] & m));
			c->mask[k] |= m;
		} else {
			if (!c->mask[k]) c->old[k] = open[k];
			c->now[k] = shut[k];
			c->mask[k] = 0xFF;
		}
		/* (changed and changed back: left alone) */
		if (!((c->old[k] ^ c->now[k]) & c->mask[k])) c->mask[k] = 0;
	}
	c->count = counted(c);
	return n;
}

bool pet_carry_fits(const PetCarry *c, const uint8_t *home) {
	for (unsigned k = 0; k < PET_CARRY_BYTES; ++k)
		if ((home[k] ^ c->old[k]) & c->mask[k]) return false;
	return true;
}

void pet_carry_apply(const PetCarry *c, uint8_t *home) {
	for (unsigned k = 0; k < PET_CARRY_BYTES; ++k)
		if (c->mask[k]) home[k] = (uint8_t)((home[k] & ~c->mask[k]) | (c->now[k] & c->mask[k]));
}

bool pet_carry_sound(const PetCarry *c) {
	if (c->bits >= PET_CARRY_BYTES || c->count != counted(c) || c->traded > 1) return false;
	for (unsigned k = c->bits; k < PET_CARRY_BYTES; ++k)
		if (c->mask[k] && c->mask[k] != 0xFF) return false;
	return true;
}

/* The Pack counts include folder copies. No counts change as a chip
 * moves into a folder. Protect those copies from a trade until the
 * loan is put back, even if they look spare in the Square. */
int pet_folders_reserved(const PetFolders *solo, unsigned id, unsigned code) {
	if (!solo->active) return 0;
	int count = 0;
	for (unsigned i = 0; i < sizeof solo->folders; i += 2)
		count += get16(solo->folders + i) == chip_entry(id, code);
	return count;
}

void pet_folders_project(PetFolders *solo, uint8_t *image, uint32_t offset) {
	if (!offset || offset > PET_CARRY_MAIN - sizeof solo->folders) return;
	/* The Pack uses a wide entry for the loan. Its counts and check
	 * bytes stay in the Square even if the PET has sorted the Pack. */
	unsigned entry = PET_CARRY_MAIN + BN6_NAVICUST_LINE_BYTES + (XREG_BUGCHAIN - BN6_PACK_WIDE_FIRST) * BN6_PACK_ENTRY;
	memset(image + entry, 0, BN6_PACK_ENTRY);
	uint8_t *folders = image + offset;
	uint8_t *regular = image + (BN6_NAVI_FOLDER1_REG - BN6_EVENT_FLAGS);
	uint8_t *tags = image + (BN6_NAVI_FOLDER1_TAG - BN6_EVENT_FLAGS);
	solo->active = false;
	for (unsigned i = 0; i < sizeof solo->folders; i += 2)
		if (chip_entry_id(get16(folders + i)) == XREG_BUGCHAIN) solo->active = true;
	if (solo->active) {
		memcpy(folders, solo->folders, sizeof solo->folders);
		memcpy(regular, solo->regular, sizeof solo->regular);
		memcpy(tags, solo->tags, sizeof solo->tags);
	} else {
		memcpy(solo->folders, folders, sizeof solo->folders);
		memcpy(solo->regular, regular, sizeof solo->regular);
		memcpy(solo->tags, tags, sizeof solo->tags);
	}
}
