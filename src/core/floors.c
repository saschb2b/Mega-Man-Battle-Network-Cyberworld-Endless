/* floors.h: the floors of an area's random battles. */
#include "floors.h"

#include <stdbool.h>
#include <stddef.h>

#include "bn5.h"
#include "bn6.h"
#include "formations.h"
#include "rom.h"
#include "xbattles.h"
#include "xrecords.h"

#define BUS 0x08000000u
#define HIS 3   /* MegaMan's columns, from the left */

/* Battles counted, and those of them on a floor asked for */
typedef struct { int all, with; } Share;
static int percent(Share s) { return s.all ? s.with * 100 / s.all : 0; }

int floors_panel(const uint8_t *d, uint32_t table, int field, int col, int row) {
	if (!d || field < 0 || field > 0xFF || col < 0 || col > 5 || row < 0 || row > 2) return -1;
	uint32_t at = table - BUS + 12u * (uint32_t)field + 4u * (uint32_t)row;
	if (at + 4 > ROM_SIZE) return -1;
	uint32_t w = (uint32_t)d[at] | (uint32_t)d[at + 1] << 8 | (uint32_t)d[at + 2] << 16 | (uint32_t)d[at + 3] << 24;
	return (int)(w >> (4 * col) & 15);
}

/* (another game's panels by BN6's numbers as `bn6_type` has them, NULL for BN6's own) */
static bool asked(const uint8_t *d, uint32_t table, int field, unsigned types, int (*bn6_type)(int type)) {
	bool has = false;
	for (int i = 0; i < 3 * HIS; ++i) {
		int t = floors_panel(d, table, field, i % HIS, i / HIS);
		if (bn6_type) t = bn6_type(t);
		has |= t >= 0 && (types >> t & 1);
	}
	return has;
}

/* The records an area of BN5's fights in BN6's engine, its three maps' */
static Share territory(int tiles, unsigned types, int (*bn6_type)(int type)) {
	Share s = { 0, 0 };
	const NetAreaDef *a = net_area_def(tiles);
	const uint8_t *d = XR[XROM_BN5_DS_US].data;
	for (int m = 0; a && d && m < 3; ++m)
		for (int i = 0, n = xrecords_count(a->xrom - 1, a->xbattles[m][0], a->xbattles[m][1]); i < n; ++i) {
			uint32_t r = xrecords_at(a->xrom - 1, a->xbattles[m][0], a->xbattles[m][1], i);
			if (d[r - BUS + 7]) continue;   /* (a story's: never a random battle) */
			++s.all;
			s.with += asked(d, BN5_FIELDS, d[r - BUS], types, bn6_type);
		}
	return s;
}

int floors_share(int biome, int tiles, unsigned types, int (*bn6_type)(int type)) {
	const Formation *f;
	Share own = { 0, 0 }, beats = { 0, 0 };
	for (int i = 0, n = formations_of(biome, &f); i < n; ++i) {
		bool has = asked(R.data, BN6_FIELDS, f[i].battlefield, types, NULL), again = false;
		own.all += f[i].weight;
		own.with += has ? f[i].weight : 0;
		for (int k = 0; k < i && !again; ++k) again = f[k].battlefield == f[i].battlefield;
		beats.all += !again;
		beats.with += !again && has;
	}
	if (xterritory_native(tiles)) own = territory(tiles, types, bn6_type);
	return (percent(own) + percent(beats)) / 2;
}
