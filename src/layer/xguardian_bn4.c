/* BN4 Red Sun's Navis as a run meets them (xguardian_bn4.h). */
#include "xguardian_bn4.h"

#include <stddef.h>
#include <stdint.h>

#include "bn4.h"
#include "bytes.h"
#include "rom.h"
#include "xchips.h"
#include "xchips_registry.h"

#define BUS 0x08000000u
#define NO_PLATE 0xFF   /* (a Navi BN4's bracket has no plate of: proved[].plate) */

/* The proved: BN4's V1 enemy id (his seat (id - BN4_NAVI_FIRST_ID) / 4), his plate on BN4's bracket (BN4_ENTRANT_ID, named
 * BN4_PLATE_*, tied to his Navi from BN4's data: docs/multirom/bn4-tournament.md, Each plate's Navi), his overworld sprite's
 * number in BN4's list 6 (his mugshot's the same in its list 8, BN4_OW_*: docs/rom/bn4.md, Sprite lists), his own V1 chip
 * (BN4_NAVI_CHIPS, then SP and DS; no Navi chips for the legends: docs/game/bosses/bn4-navis.md), the animations
 * his overworld sprite stands in facing each diagonal (BN4_OW_VIEWS*, read off his sprite) and his look on a card. A Navi joins with his line once his spec PASSes (docs/multirom/bn4-navis.md), every mutation of it caught. */
#define BN4_PLATE_NONE 0xFF   /* (a Navi BN4's bracket draws no plate of: Duo) */
static const struct {
	uint8_t v1, plate, ow;
	uint16_t chip;
	uint8_t views[4];
	Guardian look;
} proved[] = {
	{ 0x84, BN4_PLATE_GUTSMAN, BN4_OW_GUTSMAN, 224, BN4_OW_VIEWS, { "GutsMan", "The Pounding Fist", GUARDIAN_NO_MUGSHOT, -1, 232, 152, 56 } },   /* tests/xdiff/gutsman_v1.json */
	{ 0x88, BN4_PLATE_WINDMAN, BN4_OW_WINDMAN, 227, BN4_OW_VIEWS_FOUR, { "WindMan", "Master of the Wind", GUARDIAN_NO_MUGSHOT, -1, 120, 200, 168 } },   /* tests/xdiff/windman_v1.json */
	{ 0x8C, BN4_PLATE_SEARCHMAN, BN4_OW_SEARCHMAN, 230, BN4_OW_VIEWS, { "SearchMan", "The Unseen Marksman", GUARDIAN_NO_MUGSHOT, -1, 136, 168, 80 } },   /* tests/xdiff/searchman_v1.json */
	{ 0x90, BN4_PLATE_FIREMAN, BN4_OW_FIREMAN, 233, BN4_OW_VIEWS, { "FireMan", "The Blazing Furnace", GUARDIAN_NO_MUGSHOT, -1, 232, 80, 48 } },   /* tests/xdiff/fireman_v1.json */
	{ 0x94, BN4_PLATE_THUNDERMAN, BN4_OW_THUNDERMAN, 236, BN4_OW_VIEWS, { "ThunderMan", "The Thundering Cloud", GUARDIAN_NO_MUGSHOT, -1, 240, 200, 48 } },   /* tests/xdiff/thunderman_v1.json */
	{ 0xA8, BN4_PLATE_AQUAMAN, BN4_OW_AQUAMAN, 251, BN4_OW_VIEWS, { "AquaMan", "The Rushing Tide", GUARDIAN_NO_MUGSHOT, -1, 72, 152, 240 } },   /* tests/xdiff/aquaman_v1.json */
	{ 0x80, BN4_PLATE_ROLL, BN4_OW_ROLL, 221, BN4_OW_VIEWS, { "Roll", "The Summoning Petal", GUARDIAN_NO_MUGSHOT, -1, 248, 120, 176 } },   /* tests/xdiff/roll_v1.json */
	{ 0xAC, BN4_PLATE_WOODMAN, BN4_OW_WOODMAN, 254, BN4_OW_VIEWS, { "WoodMan", "The Towering Timber", GUARDIAN_NO_MUGSHOT, -1, 112, 192, 64 } },   /* tests/xdiff/woodman_v1.json */
	{ 0xA4, BN4_PLATE_JUNKMAN, BN4_OW_JUNKMAN, 248, BN4_OW_VIEWS, { "JunkMan", "The Scrapheap Storm", GUARDIAN_NO_MUGSHOT, -1, 184, 136, 80 } },   /* tests/xdiff/junkman_v1.json */
	{ 0xB0, BN4_PLATE_TOPMAN, BN4_OW_TOPMAN, 257, BN4_OW_VIEWS_FRONT, { "TopMan", "The Whirling Top", GUARDIAN_NO_MUGSHOT, -1, 224, 72, 64 } },   /* tests/xdiff/topman_v1.json */
	{ 0xC0, BN4_PLATE_SPARKMAN, BN4_OW_SPARKMAN, 269, BN4_OW_VIEWS_FRONT, { "SparkMan", "The Crackling Spark", GUARDIAN_NO_MUGSHOT, -1, 248, 216, 64 } },   /* tests/xdiff/sparkman_v1.json */
	{ 0xB8, BN4_PLATE_BURNERMAN, BN4_OW_BURNERMAN, 263, BN4_OW_VIEWS, { "BurnerMan", "The Roaring Burner", GUARDIAN_NO_MUGSHOT, -1, 240, 112, 40 } },   /* tests/xdiff/burnerman_v1.json */
	{ 0xBC, BN4_PLATE_COLDMAN, BN4_OW_COLDMAN, 266, BN4_OW_VIEWS, { "ColdMan", "The Biting Frost", GUARDIAN_NO_MUGSHOT, -1, 136, 208, 248 } },   /* tests/xdiff/coldman_v1.json */
	{ 0xA0, BN4_PLATE_METALMAN, BN4_OW_METALMAN, 245, BN4_OW_VIEWS, { "MetalMan", "The Grinding Gears", GUARDIAN_NO_MUGSHOT, -1, 224, 72, 72 } },   /* tests/xdiff/metalman_v1.json */
	/* (LaserMan: no plate on BN4's bracket, no overworld sprite or mugshot in Red Sun's lists 6 and 8 (docs/rom/bn4.md, Sprite
	 * lists): met in the deep alone, in a HeelNavi's body, as Nebula's two; xguardian_bn4_deep) */
	{ 0xD0, NO_PLATE, 0, 272, BN4_OW_VIEWS, { "LaserMan", "The Piercing Beam", GUARDIAN_NO_MUGSHOT, -1, 232, 72, 88 } },   /* tests/xdiff/laserman_v1.json */
	/* (Duo and Bass are legends. Their Guardian Data pays a GigaChip.) */
	{ 0xE0, NO_PLATE, BN4_OW_DUO, 0, BN4_OW_VIEWS_FOUR, { "Duo", "The Judging Comet", GUARDIAN_NO_MUGSHOT, -1, 168, 152, 224 } },   /* tests/xdiff/duo_v1.json */
	{ BN4_V1_BASS, NO_PLATE, BN4_OW_BASS, 0, BN4_OW_VIEWS, { "Bass", "The Cloaked Wanderer", GUARDIAN_NO_MUGSHOT, -1, 168, 112, 72 } },   /* tests/xdiff/bass_v1.json */
	{ 0xD4, BN4_PLATE_KENDOMAN, BN4_OW_KENDOMAN, 275, BN4_OW_VIEWS_FRONT, { "KendoMan", "The Kendo Master", GUARDIAN_NO_MUGSHOT, -1, 88, 104, 184 } },   /* tests/xdiff/kendoman_v1.json */
	/* (VideoMan: no sprite of Red Sun's maps draws him, BN4_OW_VIDEOMAN, so he guards no area and his round shows no hologram) */
	{ 0xD8, BN4_PLATE_VIDEOMAN, BN4_OW_VIDEOMAN, 278, BN4_OW_VIEWS, { "VideoMan", "The Rewinding Reel", GUARDIAN_NO_MUGSHOT, -1, 184, 192, 168 } },   /* tests/xdiff/videoman_v1.json */
};
#define NPROVED ((int)(sizeof proved / sizeof *proved))

/* (his line of the proved, -1 none) */
static int line_of(int navi) {
	for (int k = 0; guardian_bn4(navi) && k < NPROVED; ++k)
		if (GUARDIAN_BN4_FIRST + BN4_NAVI_SEAT(proved[k].v1) == navi) return k;
	return -1;
}

int xguardian_bn4_count(void) { return NPROVED; }

int xguardian_bn4_navi(int k) { return k >= 0 && k < NPROVED ? GUARDIAN_BN4_FIRST + BN4_NAVI_SEAT(proved[k].v1) : 0; }

int xguardian_bn4_v1(int navi) {
	int k = line_of(navi);
	return k >= 0 ? proved[k].v1 : -1;
}

const Guardian *xguardian_bn4_look(int navi) {
	int k = line_of(navi);
	return k >= 0 ? &proved[k].look : NULL;
}

int xguardian_bn4_plate(int navi) {
	int k = line_of(navi);
	return k >= 0 && proved[k].plate != NO_PLATE ? proved[k].plate : -1;
}

bool xguardian_bn4_deep(int navi, int group) {
	/* (BN4's records set him in its deep group alone, 0x94: the Undernet's and Black Earth's maps; docs/rom/bn4.md, Battle
	 * records) */
	int k = line_of(navi);
	return k >= 0 && proved[k].plate == NO_PLATE && group == BN4_GROUP_DEEP;
}

int xguardian_bn4_id(int navi, int version) {
	int k = line_of(navi), n = k >= 0 ? BN4_NAVI_VERSIONS(proved[k].v1) : 0;
	return k >= 0 && version >= 0 && version <= 3 ? proved[k].v1 + (version < n ? version : n - 1) : -1;
}

int xguardian_bn4_ow(int navi) {
	int k = line_of(navi);
	return k >= 0 ? proved[k].ow : 0;
}

int xguardian_bn4_stand(int navi, int face) {
	/* (BN6's facing to the diagonal drawn: up and up-right up-right, right and down-right down-right, down, down-left and left
	 * down-left, up-left up-left; a side turned to the camera, as BN6's sprites drawn only towards it are (guardians.c),
	 * where BN4's own even animations round it clockwise, his left to his back) */
	static const uint8_t diagonal[8] = { 0, 0, 1, 1, 2, 2, 2, 3 };
	int k = line_of(navi);
	return k >= 0 ? proved[k].views[diagonal[face & 7]] : face & 7;
}

int xguardian_bn4_view(int navi, int anim) {
	int k = line_of(navi);
	if (k < 0 || anim < 0) return -1;
	/* (a sprite of four views alone holds the diagonals in order; the others a pair each, eight) */
	if (proved[k].views[1] == 1) return anim < 4 ? anim : -1;
	return anim < 8 ? anim / 2 : -1;
}

/* A battle version and a chip grade are different. The Navi's slot in
 * the enemy list also stops matching his chip triplet after SparkMan.
 * Keep the BN4 records of each grade. Only Roll's V1 is shared by name. */
int xguardian_bn4_chip(int navi, int version, bool dark) {
	int k = line_of(navi);
	if (k < 0 || !proved[k].chip) return 0;
	int id = proved[k].chip + (dark ? 2 : version == XCHIPS_VERSION_SP ? 1 : 0);
	if (id == BN4_NAVI_CHIPS) return xchips_bn4_paid(id);
	const XChipReg4 *r = xreg4_of(id);
	return r ? r->bn6 : 0;
}

int xguardian_bn4_hp(int navi, int version) {
	int k = line_of(navi);
	const uint8_t *d = XR[XROM_BN4_RED_SUN_US].data;
	int id = xguardian_bn4_id(navi, version);
	uint32_t at = BN4_ENEMY_STATS - BUS + (uint32_t)(id >= 0 ? id : 0) * BN4_ENEMY_STAT_SIZE + BN4_ENEMY_HP;
	if (k < 0 || id < 0 || !d || at + 2 > ROM_SIZE) return -1;
	return get16(d + at) & 0x0FFF;
}

int xguardian_bn4_element(int navi) {
	int k = line_of(navi);
	const uint8_t *d = XR[XROM_BN4_RED_SUN_US].data;
	uint32_t at = BN4_ENEMY_STATS - BUS + (uint32_t)(k >= 0 ? proved[k].v1 : 0) * BN4_ENEMY_STAT_SIZE + BN4_ENEMY_HP;
	if (k < 0 || !d || at + 2 > ROM_SIZE) return 0;
	/* (BN4's element numbers BN6's: 1 Fire, 2 Aqua, 3 Elec, 4 Wood) */
	int e = get16(d + at) >> 12;
	return e <= 4 ? e : 0;
}
