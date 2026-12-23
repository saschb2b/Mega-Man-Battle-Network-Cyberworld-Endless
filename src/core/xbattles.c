/* xbattles.h: another game's battle records as BN6's Encounters, and a
 * territory's random battles from them. */
#include "xbattles.h"

#include <string.h>

#include "bn5.h"
#include "data.h"
#include "game.h"
#include "loot.h"
#include "net.h"
#include "pacing.h"
#include "rom.h"
#include "run.h"
#include "xchips.h"
#include "xfields.h"
#include "xvirus.h"

#define BUS 0x08000000u
#define POOL_MAX 192   /* a territory's records a battle is picked from, at most */

static const uint8_t *rom_of(int xrom) { return xrom == XROM_BN5_DS_US ? XR[xrom].data : NULL; }

static uint32_t rd32(const uint8_t *d, uint32_t a) {
	if (a < BUS || a - BUS + 4 > ROM_SIZE) return 0;
	const uint8_t *p = d + (a - BUS);
	return (uint32_t)p[0] | (uint32_t)p[1] << 8 | (uint32_t)p[2] << 16 | (uint32_t)p[3] << 24;
}

/* ---- the virus families both games have, by name ---- */

#define XB_AIS 64
/* BN5's AI index of each family BN6 has under one name, and BN6's (their
 * V1s' names in the USA ROMs): Mettaur, WindBox, Catack, Champy, Trumpy.
 * Numbers, as a Japanese cartridge spells its names otherwise */
static const struct { uint8_t bn5, bn6; } same_family[] = { { 1, 1 }, { 8, 10 }, { 10, 9 }, { 15, 7 }, { 19, 8 } };

/* BN6's family of `xrom`'s AI index `ai`, 0 none or its ROM not read */
static int shared_with(int xrom, int ai) {
	if (!R.data || !rom_of(xrom)) return 0;
	for (size_t i = 0; i < sizeof same_family / sizeof *same_family; ++i)
		if (same_family[i].bn5 == ai) return same_family[i].bn6;
	return 0;
}

bool xbattle_shared(int xrom, int family) {
	for (size_t i = 0; i < sizeof same_family / sizeof *same_family; ++i)
		if (same_family[i].bn6 == family) return shared_with(xrom, same_family[i].bn5) == family;
	return false;
}

int xbattle_enemy_bn6(int xrom, int id, int *why, int *what) {
	const uint8_t *t = xrecords_triple(xrom, id);
	*what = t ? t[2] : 0;
	*why = !t ? XB_NONE : t[1] == BN5_NAVI_TYPE ? XB_NAVI : t[1] ? XB_OBJECT : XB_FAMILY;
	if (!t || t[1]) return -1;
	/* (BN6's family at the tier of its version: BN5's V1 and V1EX as V1,
	 * V2 and V2EX as V2, V3 and V3EX as V3) */
	int family = shared_with(xrom, t[2]);
	if (family) {
		int bn6 = enemy_id(0, family, t[0] / 2);
		if (bn6 >= 0) return bn6;
	}
	const XVirusFamily *f = xvirus_installed(xrom, t[2]);
	return f && t[0] < XV_VERSIONS ? f->first_id + t[0] : -1;
}

/* ---- a record ---- */

/* Its viruses whatever their panels, as loot.c's repeat rule reads a
 * formation's: their ids sorted, hashed */
static uint32_t viruses_of(const Encounter *e) {
	int id[MAX_FOES], n = e->nfoes;
	for (int k = 0; k < n; ++k) id[k] = e->foes[k].id;
	for (int i = 1; i < n; ++i)
		for (int j = i; j > 0 && id[j - 1] > id[j]; --j) { int t = id[j]; id[j] = id[j - 1]; id[j - 1] = t; }
	uint32_t h = 2166136261u;
	for (int k = 0; k < n; ++k) h = (h ^ (uint32_t)id[k]) * 16777619u;
	return h;
}

/* An enemy of the record (its id in its game, at its panel) as BN6's foe */
static int foe_add(int xrom, int id, int panel, Encounter *e, int *what) {
	int why, bn6 = xbattle_enemy_bn6(xrom, id, &why, what);
	if (bn6 < 0) return why;
	if (e->nfoes >= MAX_FOES) return XB_FULL;
	const uint8_t *t = enemy_triple(bn6);
	if (!t) return XB_FAMILY;
	e->foes[e->nfoes++] = (Foe){ FOE_VIRUS, t[2], t[0], (panel & 15) - 1, (panel >> 4) - 1, bn6 };
	if (t[2] < XB_AIS) family_mask_add(&e->from_families, t[2]);
	return XB_FIGHTABLE;
}

/* Its green Mystery Data's finds, its game's row (byte 2 >> 4) as BN6's,
 * in * with the All * helper; false where it names no row of them */
static bool gem_rows(const uint8_t *d, int arg, Encounter *e) {
	uint32_t row = (uint32_t)(arg & 0xFF) >> 4;
	if (row >= BN5_FIND_ROW_COUNT) return false;
	for (uint32_t k = 0; k < 8; ++k) {
		const uint8_t *p = d + (BN5_FIND_ROWS - BUS) + 2u * (8u * row + k);
		uint16_t v = xchips_reward_bn6((uint16_t)(p[0] | p[1] << 8));
		e->gem_row[k] = run_all_star() && reward_is_chip(v) ? reward_chip(reward_chip_id(v), CHIP_CODE_STAR) : v;
	}
	e->gem_own = true;
	return true;
}

/* A field object of the record: a green Mystery Data (its byte 2 its row
 * and its chance, rolled later), a rock as BN6 has it */
static int object_add(const uint8_t *d, const uint8_t en[4], Encounter *e) {
	int kind = en[0] >> 4, arg = en[2] | en[3] << 8;
	if (kind != FIELD_GEM && kind != FIELD_ROCK) return XB_OBJECT;
	if (kind == FIELD_GEM && e->gem_own) return XB_FIGHTABLE;   /* (one a battle, as BN6 keeps one) */
	if (e->nobj >= MAX_FIELD_OBJS) return XB_FULL;
	if (kind == FIELD_GEM && !gem_rows(d, arg, e)) return XB_OBJECT;
	e->obj[e->nobj].kind = en[0];
	e->obj[e->nobj].panel = en[1];
	e->obj[e->nobj++].arg = arg;
	return XB_FIGHTABLE;
}

int xbattle_translate(int xrom, uint32_t record, XScale sc, Encounter *e, int *what) {
	const uint8_t *d = rom_of(xrom);
	*what = 0;
	if (!d || record < BUS || record - BUS + 16 > ROM_SIZE || d[record - BUS] == 0xFF) return XB_NONE;
	const uint8_t *r = d + (record - BUS);
	if (r[7]) { *what = r[7]; return XB_STORY; }
	memset(e, 0, sizeof *e);
	for (int i = 0; i < MAX_FOES; ++i) e->foes[i].id = -1;
	e->from_pick = -1;
	e->xrecord = record;
	e->field = xfield_bn6(xrom, r[0]);
	if (e->field < 0) { *what = r[0]; return XB_FIELD; }
	uint32_t a = rd32(d, record + 12);
	for (uint32_t k = 0; k < 16 && a >= BUS && a - BUS + 4u * k + 4 <= ROM_SIZE && d[a - BUS + 4u * k] != 0xF0; ++k) {
		const uint8_t *en = d + (a - BUS) + 4u * k;
		int why = XB_FIGHTABLE;
		if (en[0] == 0x00) e->player = en[1];
		else if (en[0] == 0x11) why = foe_add(xrom, xrecords_version_up(d, en[2] | en[3] << 8, sc), en[1], e, what);
		else why = object_add(d, en, e);
		if (why == XB_OBJECT && !*what) *what = en[0];
		if (why != XB_FIGHTABLE) return why;
	}
	if (!e->nfoes) return XB_NONE;
	e->from_viruses = viruses_of(e);
	return XB_FIGHTABLE;
}

int xbattle_encounter(int xrom, uint32_t record, XScale sc, Encounter *out, int *what) {
	Encounter e;
	int why = xbattle_translate(xrom, record, sc, &e, what);
	if (why != XB_FIGHTABLE) return why;
	/* (its Mystery Data by its game's rule: there where its byte 2 beats a
	 * roll of 15, rows 1 on always; BN6 keeps the one it is given,
	 * encounter.c) */
	for (int i = 0; i < e.nobj; ++i) {
		int chance = e.obj[i].arg & 0xFF;
		if (e.obj[i].kind >> 4 != FIELD_GEM || chance >= 15 || rng_range(0, 14) < chance) continue;
		e.obj[i] = e.obj[--e.nobj];
		e.gem_own = false;
		break;
	}
	e.biome = out->biome;
	*out = e;
	return XB_FIGHTABLE;
}

bool xbattle_fightable(int xrom, uint32_t record) {
	int what;
	return xbattle_why(xrom, record, &what) == XB_FIGHTABLE;
}

int xbattle_why(int xrom, uint32_t record, int *what) {
	Encounter e;
	return xbattle_translate(xrom, record, (XScale){ 0, 0 }, &e, what);
}

/* ---- a territory's random battles ---- */

int xterritory_records(int area, int *fightable) {
	const NetAreaDef *a = net_area_def(area);
	int n = 0;
	*fightable = 0;
	for (int m = 0; a && a->xrom > 0 && m < 3; ++m)
		for (int i = 0, k = xrecords_count(a->xrom - 1, a->xbattles[m][0], a->xbattles[m][1]); i < k; ++i) {
			uint32_t r = xrecords_at(a->xrom - 1, a->xbattles[m][0], a->xbattles[m][1], i);
			if (rom_of(a->xrom - 1)[r - BUS + 7]) continue;   /* (a story's: none of its random battles) */
			++n;
			*fightable += xbattle_fightable(a->xrom - 1, r);
		}
	return n;
}

bool xterritory_native(int area) {
	int fightable, n = xterritory_records(area, &fightable);
	return n > 0 && fightable == n;
}

int xterritory_like(int biome) {
	for (int k = 0; k < XAREAS_MAX; ++k) {
		const NetAreaDef *a = net_area_def(NET_AREAS + k);
		if (a && !a->held && a->xrom > 0 && a->like == biome && rom_of(a->xrom - 1) && xterritory_native(NET_AREAS + k)) return NET_AREAS + k;
	}
	return -1;
}

/* A territory's battle's pool: its records (xrecords_pool), each one's
 * versions up, at the act's band; and each as the repeat rule weighs it,
 * its viruses counted and whether it is the last battle again */
typedef struct {
	uint32_t rec[POOL_MAX];
	uint8_t ups[POOL_MAX];
	XBand band;
	int n, xrom, area;
	LootCand c[POOL_MAX];
	int nv[POOL_MAX];
	bool again[POOL_MAX];
} TPool;

/* (each record of it translated, as the repeat rule reads a formation;
 * with a program's lure, those that hold its element alone, where any does:
 * loot.h) */
static void candidates(TPool *t) {
	int last_area, last_pick, lured = 0;
	static bool holds[POOL_MAX];
	loot_last_fought(&last_area, &last_pick);
	for (int i = 0; i < t->n; ++i) {
		Encounter e;
		int what;
		bool ok = xbattle_translate(t->xrom, t->rec[i], (XScale){ t->ups[i], t->band.vcap }, &e, &what) == XB_FIGHTABLE;
		t->c[i] = (LootCand){ ok, ok ? e.from_families : FAMILY_MASK_NONE, ok ? e.from_viruses : 0 };
		t->nv[i] = ok ? e.nfoes : MAX_FOES + 1;
		t->again[i] = last_area == t->area && last_pick == (int)(t->rec[i] - BUS);
		holds[i] = ok && loot_lure && loot_holds(&e, loot_lure);
		lured += holds[i];
	}
	for (int i = 0; i < t->n && lured; ++i)
		if (!holds[i]) t->c[i].weight = 0;
}

/* The pick among them: an opening battle two viruses at most where the
 * pool has such (the run's first one), each not the last battle again
 * where another fits, by the repeat rule's weights; -1 none */
static int pick_of(TPool *t, int kind, bool easy) {
	static const int8_t tries[3][3] = { { 9, 0, 0 }, { 2, 9, 0 }, { 1, 2, 9 } };
	const int8_t *most = tries[kind == ENC_FIRST ? 2 : easy ? 1 : 0];
	static int weight[POOL_MAX];
	static bool fit[POOL_MAX];
	for (int i = 0; i < t->n; ++i) fit[i] = t->c[i].weight > 0;
	int total = 0;
	for (int k = 0; k < 3 && most[k] && !total; ++k)
		for (int allow = 0; allow < 2 && !total; ++allow) {
			for (int i = 0; i < t->n; ++i) t->c[i].weight = fit[i] && t->nv[i] <= most[k] && (allow || !t->again[i]) ? 1 : 0;
			total = loot_repeat_weights(t->c, t->n, t->area, weight);
		}
	return total ? loot_weighted_pick(weight, t->n, total) : -1;
}

/* A record's strength as BN6's engine fights it (XPool.measure): its foes'
 * HP together and the strongest hit, BN6's stats for a family both have,
 * the moved family's own; how many foes, 0 where it cannot be fought */
static int measure(int xrom, uint32_t record, XScale sc, int *hp, int *damage) {
	Encounter e;
	int what;
	*hp = *damage = 0;
	if (xbattle_translate(xrom, record, sc, &e, &what) != XB_FIGHTABLE) return 0;
	for (int i = 0; i < e.nfoes; ++i) {
		int h, d;
		if (!enemy_stats(e.foes[i].id, &h, &d)) return 0;
		*hp += h;
		if (d > *damage) *damage = d;
	}
	return e.nfoes;
}

/* The records a battle of `kind` on a layer of territory `area` at
 * `depth` is picked from (xrecords_pool) at the act's band, into *t; how
 * many, 0 none */
static int territory_pool(int depth, int area, int kind, TPool *t) {
	const NetAreaDef *a = net_area_def(area);
	t->n = 0;
	t->area = area;
	t->xrom = a ? a->xrom - 1 : -1;
	if (!a || a->xrom <= 0 || !rom_of(a->xrom - 1)) return 0;
	const uint8_t *xb = a->xbattles[layer_in_act(depth)];
	if (!xb[0]) return 0;
	bool challenge = encounter_challenge(kind), easy = kind == ENC_EASY || kind == ENC_FIRST || (kind == ENC_NORMAL && (run.helpers & HELP_GENTLE));
	PacingBand b = pacing_band(depth, challenge, easy);
	int vlo, vhi;
	pacing_virus_versions(depth, challenge, &vlo, &vhi);
	/* (the act's version by tier: BN6's V1 lets BN5's records go to V1EX,
	 * its V2 to V2EX, its V3 to V3EX) */
	t->band = (XBand){ b.lo, b.hi, b.cap, 2 * vhi + 1 };
	XPool p = { t->xrom, a, xb[0], xb[1], &t->band, xbattle_fightable, measure, t->rec, t->ups, POOL_MAX, false };
	return t->n = xrecords_pool(&p);
}

FamilyMask xterritory_families(int depth, int area, uint16_t weak[64]) {
	static TPool t;
	FamilyMask in = FAMILY_MASK_NONE;
	for (int i = 0, n = territory_pool(depth, area, ENC_NORMAL, &t); i < n; ++i) {
		Encounter e;
		int what;
		if (xbattle_translate(t.xrom, t.rec[i], (XScale){ t.ups[i], t.band.vcap }, &e, &what) != XB_FIGHTABLE) continue;
		family_mask_join(&in, e.from_families);
		for (int k = 0; weak && k < e.nfoes; ++k) {
			int w = e.foes[k].family > 0 && e.foes[k].family < 64 ? enemy_weakness(e.foes[k].id) : -1;
			if (w >= 0 && w < ELEM_COUNT) weak[e.foes[k].family] |= (uint16_t)(1u << w);
		}
	}
	return in;
}

bool xterritory_encounter(int depth, int area, int kind, Encounter *out) {
	static TPool t;
	int n = territory_pool(depth, area, kind, &t);
	bool easy = kind == ENC_EASY || kind == ENC_FIRST || (kind == ENC_NORMAL && (run.helpers & HELP_GENTLE));
	candidates(&t);
	int k = n ? pick_of(&t, kind, easy) : -1;
	Encounter e = { 0 };
	int what;
	e.biome = out->biome;
	if (k < 0 || xbattle_encounter(t.xrom, t.rec[k], (XScale){ t.ups[k], t.band.vcap }, &e, &what) != XB_FIGHTABLE) return false;
	e.from_biome = area;
	e.from_pick = (int)(t.rec[k] - BUS);
	*out = e;
	return true;
}
