/* pacing_report.h: the encounter groups against their limits
 * (docs/game/progression/encounter-groups.md; groups.h, group_pool.h). */
#include "pacing_report.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "chip_entry.h"
#include "data.h"
#include "footing.h"
#include "group_endless.h"
#include "group_pool.h"
#include "groups.h"
#include "guardians.h"
#include "loot.h"
#include "net.h"
#include "pacing.h"
#include "game.h"
#include "rom.h"
#include "run.h"
#include "visitor_families.h"
#include "xbattles.h"

#define ROLLS 300   /* group battles rolled an act's area and layer */

static const struct { const char *name; unsigned nets; } SETS[] = {
	{ "BN6", 1 }, { "BN6+BN5", 3 }, { "BN6+BN4", 5 }, { "BN6+BN5+BN4", 7 },
};

/* an act's depth at its middle layer, the Nest's its one */
static int act_depth(int act) { return act < 6 ? act * 3 + 2 : CYCLE_LAYERS; }

/* (a ROM set's pool by act, and how many ways each template fills) */
static void set_report(FILE *out, const GroupFam *pool, int n, const char *name, unsigned nets) {
	fprintf(out, "\n%s: the pool by act", name);
	for (int act = 0; act < PACING_ACTS; ++act) {
		GroupLimits l = group_limits(act_depth(act), loot_stage_allowed(act_depth(act)), nets);
		int in = 0;
		for (int i = 0; i < n; ++i) in += group_in_pool(&pool[i], &l);
		fprintf(out, " %d", in);
	}
	fprintf(out, "\n");
	for (int t = 0; t < GROUP_TEMPLATES; ++t) {
		fprintf(out, "  %-20s", group_template_name(t));
		for (int act = 0; act < PACING_ACTS; ++act) {
			GroupLimits l = group_limits(act_depth(act), loot_stage_allowed(act_depth(act)), nets);
			fprintf(out, " %5d", group_fillings(pool, n, &l, t, NULL, NULL));
		}
		fprintf(out, "\n");
	}
}

/* A group battle's own numbers, read again from the ROM's records: its HP
 * together, its hardest hit and the pressure its families' tags predict
 * (-1 where one has none) */
static void measure(const Encounter *e, int *hp, int *hit, int *pressure, int *cost) {
	double sum = 0, spent = 0, scale[MAX_FOES] = { 0 };
	int net[MAX_FOES] = { 0 };
	const GroupTag *tag[MAX_FOES] = { NULL };
	bool one = e->nfoes > 1;
	*hp = *hit = 0;
	*pressure = *cost = 0;
	for (int i = 0; i < e->nfoes; ++i) {
		int h, d, h1, d1;
		net[i] = visitor_net(e->foes[i].family);
		tag[i] = group_tag(net[i], e->foes[i].family);
		if (!enemy_stats(e->foes[i].id, &h, &d) || !enemy_stats(visitor_id(net[i], e->foes[i].family, 0), &h1, &d1) || !tag[i] || tag[i]->pressure < 0 ||
			tag[i]->cost < 0) {
			*pressure = *cost = -1;
			return;
		}
		*hp += h;
		if (d > *hit) *hit = d;
		one &= e->foes[i].family == e->foes[0].family;
		scale[i] = (double)d / (double)(d1 > 1 ? d1 : 1);
		sum += (double)(tag[i]->pressure * d) / (double)(d1 > 1 ? d1 : 1);
		spent += (double)(tag[i]->cost * d) / (double)(d1 > 1 ? d1 : 1);
	}
	/* (several of one family: their measured numbers, where they were fought) */
	const GroupMulti *m = one && e->nfoes <= 3 ? &tag[0]->multi[e->nfoes - 2] : NULL;
	if (m && m->pressure1 && m->cost1) {
		*pressure = (int)lrint((double)(m->pressure1 - 1) * scale[0]);
		*cost = (int)lrint((double)(m->cost1 - 1) * scale[0]);
		return;
	}
	/* (two the pairs' passes found pressing or costing more together: their excess, by the larger scale) */
	for (int i = 0; i < e->nfoes; ++i)
		for (int k = i + 1; k < e->nfoes; ++k) {
			if (e->foes[i].family == e->foes[k].family) continue;
			double larger = scale[i] > scale[k] ? scale[i] : scale[k];
			sum += group_pair_extra(net[i], e->foes[i].family, net[k], e->foes[k].family) * larger;
			spent += group_pair_cost(net[i], e->foes[i].family, net[k], e->foes[k].family) * larger;
		}
	*pressure = (int)lrint(sum);
	*cost = (int)lrint(spent);
}

/* Only a rebuilt wall with a clear front panel can share a row.
 * Check the final formation against the field, including winter ice, and
 * MegaMan's panel: in the middle row, one he can begin on, no trap of a virus's to slide into. */
static bool misplaced(const Encounter *e, bool rebuilt) {
	if (!group_field_fair(e->field)) return true;
	int start = footing_start(e);
	if (start >> 4 != 2 || (start & 15) > 2 || !footing_sound_at(e, start) || footing_traps(e)) return true;
	bool cover = false;
	if (rebuilt && e->group == 1 + GROUP_WALL && e->nfoes >= 2 && e->foes[0].col == 3 && e->foes[1].col == 5) {
		int target = visitor_panel(e, 3, 0);
		cover = target == 2 || target == 3;
	}
	static const int rows[GROUP_SIZE] = { 1, 0, 2 };
	if (e->nfoes > GROUP_SIZE) return true;
	for (int i = 0; i < e->nfoes; ++i) {
		if (e->foes[i].row != (i == 0 && cover ? 0 : rows[i])) return true;
		int p = visitor_panel(e, e->foes[i].col, e->foes[i].row);
		if (p != 2 && p != 3) return true;
		for (int k = 0; k < i; ++k)
			if (e->foes[k].col == e->foes[i].col && e->foes[k].row == e->foes[i].row) return true;
	}
	return false;
}

static int cmp_int(const void *a, const void *b) { return *(const int *)a - *(const int *)b; }

/* ROLLS group battles at `depth` in area `b`: each against the band, the
 * cap on one hit and the pressure cap; how many lie past one */
static int rolls(FILE *out, int depth, int b, uint32_t seed) {
	static int hps[ROLLS];
	GroupLimits l = group_limits(depth, loot_stage_allowed(depth), group_nets());
	int n = 0, over = 0, top = 0, most = 0, by[GROUP_TEMPLATES] = { 0 }, fields = 0;
	for (int k = 0; k < ROLLS; ++k) {
		Encounter e = { 0 };
		int hp, hit, pressure, cost;
		e.biome = b;
		if (!group_battle(depth, b, seed + (uint32_t)k / 8, k % 8, -1, &e)) continue;
		measure(&e, &hp, &hit, &pressure, &cost);
		bool bad = hp < l.band.lo || hp > l.band.hi || hit > l.band.cap || pressure < 0 || pressure > l.pressure || cost > l.cost || misplaced(&e, false);
		over += bad;
		hps[n++] = hp;
		if (hit > top) top = hit;
		if (pressure > most) most = pressure;
		fields += e.field != 0;
		if (e.from_pick >= GROUP_FROM_PICK && e.from_pick < GROUP_FROM_PICK + GROUP_TEMPLATES) ++by[e.from_pick - GROUP_FROM_PICK];
	}
	if (!n) {
		fprintf(out, "  depth %2d %-14s no group fills (band %d-%d, cap %d, pressure %d)\n", depth, guardian_area_name(b), l.band.lo, l.band.hi, l.band.cap, l.pressure);
		return 1;
	}
	qsort(hps, (size_t)n, sizeof *hps, cmp_int);
	fprintf(out, "  depth %2d %-14s HP %4d / %4d / %4d (band %d-%d)  hit %3d (cap %d)  pressure %4d (cap %d)  on an area's field %3d%%  templates",
		depth, guardian_area_name(b), hps[0], hps[n / 2], hps[n - 1], l.band.lo, l.band.hi, top, l.band.cap, most, l.pressure, fields * 100 / n);
	for (int t = 0; t < GROUP_TEMPLATES; ++t) fprintf(out, " %d", by[t]);
	fprintf(out, "%s\n", over ? "  OVER" : "");
	return over;
}

int pacing_groups_report(FILE *out) {
	const GroupFam *pool;
	int n = group_pool(&pool), flagged = 0;
	unsigned have = group_nets();
	fprintf(out, "\nEncounter groups (docs/game/progression/encounter-groups.md; the battles an act's arc is built from): %d families\n"
		"in the pool. Each ROM set's pool by act (acts 1 to 6, the Nest) and how many ways each template fills, a group held\n"
		"to the act's band, its cap on one hit, its pressure cap (%d %d %d %d %d %d, the Nest %d) and its cap on cost (%d %d %d %d %d %d, %d).\n", n,
		group_pressure_cap(0), group_pressure_cap(1), group_pressure_cap(2), group_pressure_cap(3), group_pressure_cap(4), group_pressure_cap(5),
		group_pressure_cap(6), group_cost_cap(0), group_cost_cap(1), group_cost_cap(2), group_cost_cap(3), group_cost_cap(4), group_cost_cap(5),
		group_cost_cap(6));
	/* A family missing from the dump never passes a cap, so the rolls alone cannot catch it. */
	for (int i = 0; i < n; ++i) {
		if (pool[i].pressure >= 0 && pool[i].cost >= 0) continue;
		fprintf(out, "  OVER missing measurements for net %d family %d\n", pool[i].net, pool[i].family);
		++flagged;
	}
	for (unsigned s = 0; s < sizeof SETS / sizeof *SETS; ++s)
		if ((SETS[s].nets & have) == SETS[s].nets) set_report(out, pool, n, SETS[s].name, SETS[s].nets);
	fprintf(out, "\nGroup battles rolled with the ROMs read (%d a line: the layer's seed and the battle's index): HP lowest / median /\n"
		"highest, the hardest hit, the most pressure predicted, the share on a field of the area's own, and each template's\n"
		"count in the order above; OVER where one lies past a limit, shares a panel or stands on a special one.\n", ROLLS);
	for (int act = 0; act < PACING_ACTS; ++act) {
		uint8_t areas[PACING_AREA_POOL] = { act == 4 ? BIOME_UNDERNET : act == 5 ? BIOME_GRAVEYARD : BIOME_NEST };
		int na = act < 4 ? pacing_area_pool(act, areas) : 1, first = act * 3 + 1, last = act == 6 ? first : first + 2;
		for (int i = 0; i < na; ++i)
			for (int d = first; d <= last; ++d) flagged += rolls(out, d, areas[i], 0x6709u + (uint32_t)(act * 977 + i * 131 + d));
	}
	/* (a later cycle's limits: the cap by the band's own growth, groups.h) */
	for (int act = 0; act < PACING_ACTS; act += 3)
		flagged += rolls(out, CYCLE_LAYERS + act * 3 + 1, act == 6 ? BIOME_NEST : act == 3 ? BIOME_SKY : BIOME_CENTRAL, 0x6710u + (uint32_t)act);
	return flagged;
}

/* ---- the acts' arcs (group_arc.h) ---- */

/* What reward rows pay, tallied over the rows' healthy halves (entries 0
 * to 9, MegaMan's HP over three eighths: docs/rom/battle.md, Battle
 * rewards): the rows, their chip entries, their zenny, and the kinds of
 * chip among them */
typedef struct { int rows, chips, zenny; uint8_t kind[2048 / 8]; } Pays;

static void pays_row(Pays *p, int id) {
	++p->rows;
	for (int k = 0; k < ENEMY_DROPS / 2; ++k) {
		uint16_t v = enemy_drop(id, k);
		if (reward_is_chip(v)) {
			unsigned chip = reward_chip_id(v) & 2047;
			++p->chips;
			p->kind[chip >> 3] |= (uint8_t)(1u << (chip & 7));
		} else if (v >> 14 == 1) p->zenny += v & 0x3FFF;
	}
}

static int pays_kinds(const Pays *p) {
	int n = 0;
	for (unsigned i = 0; i < sizeof p->kind * 8; ++i) n += p->kind[i >> 3] >> (i & 7) & 1;
	return n;
}

#define ARCS 200   /* runs' arcs rolled an act's area */

/* Pool membership alone does not say which families survive the caps,
 * the signature and the choice of partners. Count the resulting fights. */
typedef struct {
	int count, trios, hp, hit, pressure, cost;
	FamilyMask families;
} BeatStats;

/* Player reports suggest which openings to look for. Count a formation
 * once per example, even with duplicates. A family match alone doesn't
 * establish an attack trigger. docs/game/progression/formation-reports.md */
typedef struct {
	int fights, extra, walls, covered, cir_spidy, cir_gaia, flashy_ogre;
	int mech_hat, hat_base, hat_sp, mech_eye, mech_bulb, tank_wind, tank_push;
} Formations;

static bool pair_excess(const Encounter *e) {
	for (int i = 0; i < e->nfoes; ++i) {
		const Foe *a = &e->foes[i];
		if (a->kind != FOE_VIRUS) continue;
		for (int j = 0; j < i; ++j) {
			const Foe *b = &e->foes[j];
			if (b->kind != FOE_VIRUS || a->family == b->family) continue;
			int x = visitor_net(a->family), y = visitor_net(b->family);
			if (group_pair_extra(x, a->family, y, b->family) || group_pair_cost(x, a->family, y, b->family)) return true;
		}
	}
	return false;
}

static void count_formation(Formations *s, const Encounter *e) {
	/* Installed family numbers, including imports. Keep uncertain SP
	 * status effects separate from the base versions. */
	enum { EYE = 5, TANK = 7, WIND = 9, BULB = 18, HAT = 19, FLASHY = 49, OGRE = 50, CIRKILL = 69, SPIDY = 75, GAIA = 80 };
	FamilyMask present = FAMILY_MASK_NONE;
	bool base = false, sp = false, push = false;
	for (int i = 0; i < e->nfoes; ++i) {
		const Foe *f = &e->foes[i];
		if (f->kind != FOE_VIRUS) continue;
		family_mask_add(&present, f->family);
		base |= f->family == HAT && f->version == 0;
		sp |= f->family == HAT && f->version == 3;
		push |= f->family == WIND && f->version == 0;
	}
	++s->fights;
	s->extra += pair_excess(e);
	if (e->group == 1 + GROUP_WALL && e->nfoes >= 2) {
		++s->walls;
		s->covered += e->foes[0].row == e->foes[1].row && e->foes[0].col < e->foes[1].col;
	}
	if (family_mask_has(present, CIRKILL)) {
		s->cir_spidy += family_mask_has(present, SPIDY);
		s->cir_gaia += family_mask_has(present, GAIA);
	}
	s->flashy_ogre += family_mask_has(present, FLASHY) && family_mask_has(present, OGRE);
	if (family_mask_has(present, FAMILY_DARKMECH)) {
		s->mech_hat += family_mask_has(present, HAT);
		s->hat_base += base;
		s->hat_sp += sp;
		s->mech_eye += family_mask_has(present, EYE);
		s->mech_bulb += family_mask_has(present, BULB);
	}
	if (family_mask_has(present, TANK)) {
		s->tank_wind += family_mask_has(present, WIND);
		s->tank_push += push;
	}
}

static void print_formations(FILE *out, const char *kind, int at, const Formations *s) {
	fprintf(out, "  %-8s %3d %7d %7d %5d/%-5d %7d %7d %7d %7d %5d %5d %7d %7d %7d %5d\n",
		kind, at, s->fights, s->extra, s->covered, s->walls, s->cir_spidy, s->cir_gaia, s->flashy_ogre, s->mech_hat,
		s->hat_base, s->hat_sp, s->mech_eye, s->mech_bulb, s->tank_wind, s->tank_push);
}

typedef struct {
	BeatStats layers[CYCLE_LAYERS];
	Formations area[PACING_ACTS], arc[PACING_ACTS];
} Curve;

static void count_beat(BeatStats *s, const Encounter *e, int hp, int hit, int pressure, int cost) {
	++s->count;
	s->trios += e->nfoes == 3;
	s->hp += hp;
	s->hit += hit;
	s->pressure += pressure;
	s->cost += cost;
	family_mask_join(&s->families, e->from_families);
}

static void print_curve(FILE *out, const BeatStats *curve) {
	fprintf(out, "\nFirst Net, ordinary arc battles only, each area's seeds weighted equally. Layer 1 uses the second battle.\n"
		"  layer   rolls   families   trios   mean group HP   hardest hit (mean)   mean pressure   mean cost\n");
	for (int i = 0; i < CYCLE_LAYERS; ++i) {
		const BeatStats *s = &curve[i];
		int n = s->count, kinds = 0;
		if (!n) continue;
		for (int f = 1; f < FAMILY_MASK_BITS; ++f) kinds += family_mask_has(s->families, f);
		fprintf(out, "  %5d %7d %10d %6d%% %15d %20d %15d %11d\n", i + 1, n, kinds, s->trios * 100 / n,
			s->hp / n, s->hit / n, s->pressure / n, s->cost / n);
	}
}

/* One beat of an arc as its battle, against limits `l`: 1 where it lies
 * past one (HP over the top, or under the floor where `floor`; the hit;
 * the pressure; a panel), its pressure into *most where it is more */
typedef struct { uint32_t seed; int area; Pays *pays; FILE *list; Curve *curve; } ArcRun;

/* (a beat's battle listed once, as the `foes` step takes it: enemy ids in hex at column and row from 1, for
 * tools/encounter_danger.py battles; act 1's alone, whose beats are few enough to fight each) */
static void beat_listed(FILE *out, const Encounter *e, int beat) {
	static uint32_t seen[512];
	static int nseen;
	uint32_t h = 2166136261u;
	for (int i = 0; i < e->nfoes; ++i) h = (h ^ (uint32_t)(e->foes[i].id << 8 | e->foes[i].col << 4 | e->foes[i].row)) * 16777619u;
	for (int i = 0; i < nseen; ++i)
		if (seen[i] == h) return;
	if (nseen >= 512) return;
	seen[nseen++] = h;
	fprintf(out, "      beat %d:", beat);
	for (int i = 0; i < e->nfoes; ++i) fprintf(out, "%s%X@%d%d", i ? "/" : " ", (unsigned)e->foes[i].id, e->foes[i].col + 1, e->foes[i].row + 1);
	fprintf(out, "\n");
}

static int beat_over(const ArcRun *run_, int depth, bool challenge, const GroupLimits *l, bool floor, int *most) {
	Encounter e = { 0 };
	int hp, hit, pressure, cost;
	e.biome = run_->area;
	if (!group_arc_battle(run_->seed, depth, run_->area, challenge, &e)) return 1;
	if (!challenge && loot_paying_id(&e)) pays_row(run_->pays, loot_paying_id(&e));
	if (run_->list && !challenge) beat_listed(run_->list, &e, e.arc_beat);
	measure(&e, &hp, &hit, &pressure, &cost);
	if (!challenge && run_->curve) {
		count_beat(&run_->curve->layers[depth - 1], &e, hp, hit, pressure, cost);
		count_formation(&run_->curve->arc[pacing_act(depth)], &e);
	}
	if (pressure > *most) *most = pressure;
	return (floor && hp < l->band.lo) || hp > l->band.hi || hit > l->band.cap || pressure < 0 || pressure > l->pressure || cost > l->cost ||
		misplaced(&e, false) || !e.signature;
}

/* ARCS runs' arcs of act `act` (0-5, 6 the Nest; cycle `loop`) in area `b` */
static int arcs(FILE *out, int act, int loop, int b, Curve *curve) {
	int first = loop * CYCLE_LAYERS + act * 3 + 1, stage = loot_stage_allowed(first), made = 0, home = 0, over = 0, challenges = 0;
	int most[ARC_BEATS + 1] = { 0 }, seen[GROUP_POOL_MAX] = { 0 }, kinds = 0;
	Pays arc_pays = { 0, 0, 0, { 0 } }, own_pays = { 0, 0, 0, { 0 } };
	/* (what the area's own battles pay there: each roll's viruses' rows, as BN6's pick takes any of them) */
	rng_seed(0xA7C6u + (uint32_t)(first * 131 + b));
	for (int k = 0; k < ARCS; ++k) {
		Encounter own = make_encounter(first + (act == 6 ? 0 : 1), b, ENC_NORMAL);
		if (curve) count_formation(&curve->area[act], &own);
		for (int i = 0; i < own.nfoes; ++i)
			if (own.foes[i].kind == FOE_VIRUS && own.foes[i].id > 0) pays_row(&own_pays, own.foes[i].id);
	}
	unsigned nets = group_nets();
	GroupLimits eased = group_limits_kind(first, stage, nets, GROUP_EASED), plain = group_limits_kind(first, stage, nets, GROUP_PLAIN),
		challenge = group_limits_kind(first, stage, nets, GROUP_CHALLENGE);
	if (act == 0 && loop == 0) plain = eased;   /* (act 1 holds every beat to the eased limits: group_pool.c rules_at) */
	for (int k = 0; k < ARCS; ++k) {
		uint32_t seed = 0xA7C5u + (uint32_t)k * 2654435761u;
		GroupArc arc;
		if (!group_arc_at(seed, first, b, &arc)) continue;
		++made;
		home += arc.home;
		kinds += !seen[arc.signature]++;
		ArcRun of = { seed, b, &arc_pays, act == 0 && loop == 0 ? out : NULL, curve };
		if (act == 6) {
			over += beat_over(&of, first, false, &plain, true, &most[ARC_CONSTELLATION]);
			continue;
		}
		over += beat_over(&of, first, false, &eased, false, &most[ARC_ALONE]);
		over += beat_over(&of, first + 1, false, &plain, act > 0 || loop > 0, &most[ARC_PAIR]);
		over += beat_over(&of, first + 2, false, &plain, act > 0 || loop > 0, &most[ARC_CONSTELLATION]);
		if (arc.has_challenge) {
			++challenges;
			over += beat_over(&of, first + 1, true, &challenge, true, &most[ARC_BEATS]);
		}
	}
	fprintf(out, "  act %d%s %-14s arcs %3d of %d  of the area's own %3d%%  signatures %2d  pressure alone %4d (cap %d) pair %4d constellation %4d (cap %d)"
		"  challenge %3d%% %4d (cap %d)%s\n", act + 1, loop ? " cycle 2" : "", guardian_area_name(b), made, ARCS, made ? home * 100 / made : 0, kinds,
		most[ARC_ALONE], eased.pressure, most[ARC_PAIR], most[ARC_CONSTELLATION], plain.pressure, made ? challenges * 100 / made : 0, most[ARC_BEATS],
		challenge.pressure, over ? "  OVER" : !made ? "  (no family can carry the act here)" : "");
	if (arc_pays.rows && own_pays.rows)
		fprintf(out, "      rows' healthy halves: the beats' chips %d.%d of 10 entries, zenny %d a row, %d kinds of chip; the area's own %d.%d, %d, %d\n",
			arc_pays.chips / arc_pays.rows, arc_pays.chips * 10 / arc_pays.rows % 10, arc_pays.zenny / arc_pays.rows, pays_kinds(&arc_pays),
			own_pays.chips / own_pays.rows, own_pays.chips * 10 / own_pays.rows % 10, own_pays.zenny / own_pays.rows, pays_kinds(&own_pays));
	return over;
}

/* How many of APART runs' arcs of act `act` in area `b`, its layers wearing `tiles` (an older net's area, or `b` itself),
 * have another signature, partner or home where a later layer of the act asks first, as a game started there does (a
 * CONTINUE): none may. The arc kept is put out of mind between the asks by one of another seed. */
#define APART 40
static int arcs_apart(int act, int b, int tiles) {
	int first = act * 3 + 1, apart = 0;
	loot_layer_nets(b, tiles);
	for (int k = 0; k < APART; ++k) {
		uint32_t seed = 0xC0A7u + (uint32_t)k * 2654435761u;
		GroupArc at[3], other;
		bool ok[3];
		for (int d = 0; d < 3; ++d) {
			group_arc_at(~seed, first + d, b, &other);
			ok[d] = group_arc_at(seed, first + d, b, &at[d]);
		}
		for (int d = 1; d < 3; ++d)
			apart += ok[d] != ok[0] || (ok[0] && (at[d].signature != at[0].signature || at[d].partner != at[0].partner || at[d].home != at[0].home));
	}
	return apart;
}

/* ... over every act's areas and the older nets' areas that dress them (rom.h's NetAreaDef.like), their territories' records
 * differing by the layer (xbattles.h) */
static int arcs_apart_report(FILE *out) {
	int apart = 0, asked = 0, old_territory = loot_territory;
	for (int act = 0; act < 6; ++act) {
		uint8_t areas[PACING_AREA_POOL] = { act == 4 ? BIOME_UNDERNET : BIOME_GRAVEYARD };
		int na = act < 4 ? pacing_area_pool(act, areas) : 1;
		for (int i = 0; i < na; ++i) {
			apart += arcs_apart(act, areas[i], areas[i]);
			asked += 2 * APART;
			for (int k = 0; k < XAREAS_MAX; ++k) {
				const NetAreaDef *a = net_area_def(NET_AREAS + k);
				if (!a || a->like != areas[i] || !xterritory_native(NET_AREAS + k)) continue;
				apart += arcs_apart(act, areas[i], NET_AREAS + k);
				asked += 2 * APART;
			}
		}
	}
	loot_layer_nets(BIOME_CENTRAL, BIOME_CENTRAL);
	loot_territory = old_territory;
	fprintf(out, "  an act's arc asked first on its second or third layer, as a CONTINUE there asks: %d of %d another than its first layer's%s\n", apart,
		asked, apart ? "  OVER" : "");
	return apart;
}

/* Check the encounters with the transmission intact and broken,
 * including the field, the single shared prize and the easy opening. */
static int rebuild_over(const Rebuild *p, int beat, bool swap) {
	Encounter e = { .biome = run.biome };
	group_rebuild_battle(p, swap, beat, &e);
	int d = beat ? group_rebuild_band(run.depth) : run.depth;
	GroupLimits l = group_limits_kind(d, 2, group_nets(), beat ? GROUP_PLAIN : GROUP_EASED);
	int hp, hit, pressure, cost;
	measure(&e, &hp, &hit, &pressure, &cost);
	if (!beat && (e.nobj != 1 || (e.obj[0].kind >> 4) != FIELD_GEM)) return 1;
	if (beat == ARC_PAIR && e.nfoes != 2) return 1;
	return (beat && hp < l.band.lo) || hp > l.band.hi || hit > l.band.cap || pressure < 0 || pressure > l.pressure || cost > l.cost ||
		misplaced(&e, true) || !e.signature;
}

static int rebuilds(FILE *out, int first) {
	Run saved = run;
	const GroupFam *pool;
	int n = group_pool(&pool), made = 0, over = 0, hp[ARCS], other[ARCS];
	for (int k = 0; k < ARCS; ++k) {
		run.seed = 0xA7C5u + (uint32_t)k * 2654435761u;
		run.biome = BIOME_CENTRAL;
		Rebuild p;
		FamilyMask met = FAMILY_MASK_NONE;
		GroupArc old;
		if (group_arc_at(run.seed, first - 3, BIOME_GRAVEYARD, &old)) {
			family_mask_add(&met, pool[old.signature].family);
			family_mask_add(&met, pool[old.partner].family);
		}
		if (!group_rebuild(pool, n, first, group_nets(), run.seed, met, &p)) continue;
		hp[made] = p.pair[0].hp;
		other[made++] = p.pair[1].hp;
		for (int beat = 0; beat < ARC_BEATS; ++beat) {
			run.depth = first + beat;
			run.layer_seed = run_layer_seed(run.depth, LAYER_NORMAL);
			over += rebuild_over(&p, beat, false);
			if (beat == ARC_PAIR) over += rebuild_over(&p, beat, true);
		}
	}
	run = saved;
	qsort(hp, made, sizeof *hp, cmp_int);
	qsort(other, made, sizeof *other, cmp_int);
	fprintf(out, "  rebuilt Net at %d: %d of %d forks, median pair HP %d / %d, %d over limits%s\n", first, made, ARCS,
		made ? hp[made / 2] : 0, made ? other[made / 2] : 0, over, over || !made ? "  OVER" : "");
	return over + !made;
}

/* Check the actual enemies, including the version a local record rolled
 * as a rare. All partners on legal panels and inside the carried limits. */
static bool endless_over(const Encounter *e, const GroupFill *g, const GroupLimits *l) {
	int hp, hit, pressure, cost;
	measure(e, &hp, &hit, &pressure, &cost);
	if (e->nfoes < 2 || e->nfoes != g->n || misplaced(e, true)) return true;
	for (int i = 0; i < e->nfoes; ++i)
		for (int j = 0; j < i; ++j)
			if (e->foes[i].family == e->foes[j].family) return true;
	return hp != g->hp || hp > l->band.hi || hit > l->band.cap || pressure < 0 || pressure > l->pressure ||
		cost < 0 || cost > l->cost || pressure != g->pressure || cost != g->cost;
}

static int native_rare(const Encounter *e) {
	for (int i = 0; i < e->nfoes; ++i) {
		const Foe *f = &e->foes[i];
		if (f->kind == FOE_VIRUS && visitor_net(f->family) == VISIT_BN6 && f->version > 3) return f->id;
	}
	return -1;
}

static int endless_at(FILE *out, int depth, Formations *formations) {
	Run saved = run;
	uint32_t state = rng_state();
	int bad = 0, native = 0, triples = 0, hp[ARCS * 2], score[ARCS * 2], count = 0;
	GroupLimits l = group_endless_limits(depth, group_nets());
	run.depth = depth;
	run.biome = BIOME_SKY;
	for (int k = 0; k < ARCS; ++k) {
		run.seed = 0xA7C5u + (uint32_t)k * 2654435761u;
		run.layer_seed = run_layer_seed(depth, LAYER_NORMAL);
		EndlessRoll roll = { 0 };
		for (int i = 0; i < 2; ++i) {
			rng_seed(run.layer_seed);
			Encounter original = make_encounter(depth, run.biome, ENC_NORMAL), e;
			memcpy(&e, &original, sizeof e);
			uint32_t before = rng_state();
			group_endless_battle(i, NULL, &roll, &e);
			bool changed = before != rng_state() || native_rare(&original) != native_rare(&e);
			/* With no legal partners for a rare, keep the exact local battle. No generated fill to score. */
			if (!roll.fill.n && native_rare(&original) >= 0) {
				bad += changed || memcmp(&original, &e, sizeof e) != 0;
				++native;
				continue;
			}
			bad += changed || endless_over(&e, &roll.fill, &l);
			count_formation(formations, &e);
			triples += e.nfoes == 3;
			hp[count] = roll.fill.hp;
			score[count++] = roll.fill.pressure + roll.fill.cost;
		}
	}
	run = saved;
	rng_restore(state);
	qsort(hp, count, sizeof *hp, cmp_int);
	qsort(score, count, sizeof *score, cmp_int);
	if (!count) ++bad;
	fprintf(out, "  rebuilt Net at %d: %d of %d trios, median HP %d, median pressure + cost %d, %d native rare battles kept, %d over limits%s\n",
		depth, triples, count, count ? hp[count / 2] : 0, count ? score[count / 2] : 0, native, bad, bad ? "  OVER" : "");
	return bad;
}

int pacing_arcs_report(FILE *out) {
	int flagged = 0;
	Curve curve = { 0 };
	fprintf(out, "\nThe acts' arcs (group_arc.h; every run's, --dev noarc without): %d runs' arcs an act's area, by their seeds. How\n"
		"many acts have one, the share whose signature is one of the area's own (three quarters of act 1's, half, a third, a\n"
		"quarter; the deep any family), how many families were a signature, the most pressure of each beat against its cap, and\n"
		"the Server's challenge (the share of arcs with one, its most pressure); OVER where a beat lies past a limit.\n", ARCS);
	for (int act = 0; act < PACING_ACTS; ++act) {
		uint8_t areas[PACING_AREA_POOL] = { act == 4 ? BIOME_UNDERNET : act == 5 ? BIOME_GRAVEYARD : BIOME_NEST };
		int na = act < 4 ? pacing_area_pool(act, areas) : 1;
		for (int i = 0; i < na; ++i) flagged += arcs(out, act, 0, areas[i], &curve);
	}
	print_curve(out, curve.layers);
	flagged += arcs(out, 0, 1, BIOME_CENTRAL, NULL) + arcs(out, 3, 1, BIOME_SKY, NULL);
	flagged += arcs_apart_report(out);
	flagged += rebuilds(out, CYCLE_LAYERS + 1);
	flagged += rebuilds(out, 2 * CYCLE_LAYERS + 1);
	/* Compare the same position in act 4 as the third role opens up. */
	static const int deep[] = { 29, 48, 67, 86, 162, 200, 390, 941 };
	Formations rebuilt[sizeof deep / sizeof *deep] = { 0 };
	for (unsigned i = 0; i < sizeof deep / sizeof *deep; ++i) flagged += endless_at(out, deep[i], &rebuilt[i]);

	fprintf(out, "\nCommunity formations (docs/game/progression/formation-reports.md). Area records and arc fights by act, rebuilt groups by depth.\n"
		"Each column counts fights. Extra = any distinct pair meeting either V1 threshold. Cover = same-row guard / all wall templates.\n"
		"CirKill with Spidy or Gaia, Flashy with Eleogre, DarkMech with BigHat (all, V1, SP), KillrEye or PulsBulb, Catack with wind (all, V1).\n"
		"  sample    at  fights   extra cover/walls   Spidy    Gaia Eleogre  BigHat    V1    SP     Eye    Bulb    Wind    V1\n");
	for (int act = 0; act < PACING_ACTS; ++act) {
		print_formations(out, "area", act + 1, &curve.area[act]);
		print_formations(out, "arc", act + 1, &curve.arc[act]);
	}
	for (unsigned i = 0; i < sizeof deep / sizeof *deep; ++i) print_formations(out, "rebuilt", deep[i], &rebuilt[i]);
	return flagged;
}
