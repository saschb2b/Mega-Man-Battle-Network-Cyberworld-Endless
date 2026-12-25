/* group_pool.h: the encounter groups' pool, read from the ROMs. */
#include "group_pool.h"

#include <string.h>

#include "data.h"
#include "footing.h"
#include "formations.h"
#include "group_endless.h"
#include "loot.h"
#include "pacing.h"
#include "rom.h"
#include "run.h"
#include "season.h"
#include "visitor_families.h"
#include "xbattles.h"
#include "xvirus.h"
#include "xvirus_bn4.h"

static struct {
	const uint8_t *rom6;
	int installed;
	int made_n;      /* how many times it was made: what was counted from it holds for one */
	int n;
	unsigned nets;
	GroupFam fam[GROUP_POOL_MAX];
	uint8_t start[256];   /* by battlefield, MegaMan's panel in BN6's own battles on it; 0 none is fought there */
} P;

/* (net `net`'s family `family` into the pool, unless its game binds it to
 * special panels) */
static void add(int net, int family) {
	const VisitorKin *kin;
	int nk = visitor_kin(net, &kin);
	if (P.n >= GROUP_POOL_MAX) return;
	GroupFam *f = &P.fam[P.n];
	*f = (GroupFam){ (int16_t)family, (int8_t)net, GROUP_FREE, 0, 0, -1, { { 0 } }, -1, { { 0, 0 }, { 0, 0 } } };
	for (int i = 0; i < nk; ++i) {
		if (kin[i].family != family) continue;
		if (kin[i].bound) return;
		f->lean = (int8_t)group_lean(kin[i].cols[0], kin[i].cols[1], kin[i].cols[2]);
		f->stage = kin[i].stage;
	}
	const GroupTag *tag = group_tag(net, family);
	if (tag) {
		f->pressure = tag->pressure;
		f->tricks = tag->tricks;
		f->cost = tag->cost;
		f->multi[0] = tag->multi[0];
		f->multi[1] = tag->multi[1];
	}
	bool any = false;
	for (int v = 0; v < GROUP_VERSIONS; ++v) {
		int id = visitor_id(net, family, v), hp, hit, elem;
		f->ver[v] = (GroupVer){ -1, 0, 0, 0 };
		if (net == VISIT_BN6 && v > 3) id = enemy_id(0, family, v);   /* (its two rare ones, which no act's version reaches) */
		if (id < 0 || !enemy_stats(id, &hp, &hit)) continue;
		elem = enemy_element(id);
		f->ver[v] = (GroupVer){ (int16_t)id, (int16_t)hp, (int16_t)hit, (int8_t)(elem >= ELEM_FIRE && elem <= ELEM_WOOD ? elem : 0) };
		any = true;
	}
	if (!any) return;
	P.nets |= 1u << net;
	++P.n;
}

/* (where records of one field differ, column 2, row 2 is as safe as the
 * other: some of them keep him off it for a virus's sake, never a panel's) */
static void starts_make(void) {
	memset(P.start, 0, sizeof P.start);
	for (int b = 0; b < BIOME_COUNT; ++b) {
		const Formation *list;
		for (int i = 0, n = formations_of(b, &list); i < n; ++i) {
			uint8_t *at = &P.start[list[i].battlefield];
			if (!*at || list[i].player == FOOTING_START) *at = list[i].player;
		}
	}
}

static void make(void) {
	P.rom6 = R.data;
	P.installed = xvirus_count();
	++P.made_n;
	P.n = 0;
	P.nets = 0;
	starts_make();
	if (!R.data) return;
	for (int ai = 1; ai <= 29; ++ai)
		if (enemy_id(0, ai, 0) >= 0) add(VISIT_BN6, ai);
	for (int ai = 1; ai < 64; ++ai) {
		const XVirusFamily *f = xvirus_installed(XROM_BN5_DS_US, ai);
		if (f && !f->summoned) add(VISIT_BN5, f->ai);
	}
	for (int i = 0; i < xvirus_bn4_count; ++i) {
		const XVirusFamily *f = xvirus_installed(XROM_BN4_RED_SUN_US, xvirus_bn4[i]->src_ai);
		if (f && !f->summoned) add(VISIT_BN4, f->ai);
	}
}

/* A tool can ask before the core installs the families. After that
 * the cartridge set is fixed for the lifetime of the core. */
static void ready(void) {
	if (P.rom6 != R.data || P.installed != xvirus_count()) make();
}

int group_pool(const GroupFam **out) {
	ready();
	*out = P.fam;
	return P.n;
}

unsigned group_nets(void) {
	ready();
	/* (a run without the older nets: BN6's families alone, as its finds are, docs/game/meta/extras.md) */
	return run_extra(EXTRA_OLDER) ? P.nets : P.nets & 1u;
}

static uint32_t mix(uint32_t k) {
	k ^= k >> 16;
	k *= 0x7FEB352Du;
	k ^= k >> 15;
	k *= 0x846CA68Bu;
	return k ^ (k >> 16);
}

static bool plain_or_cracked(const Encounter *e, int col, int row) {
	int panel = visitor_panel(e, col, row);
	return panel == 2 || panel == 3;
}

/* `e` on BN6's field `field`, MegaMan where BN6's own battles there have him:
 * whether that is fair to both sides. Its foes all stand on plain or cracked
 * panels, he begins on one that neither hurts nor moves him, and none of
 * them lays traps he would slide into (footing.h) */
static bool set_on(Encounter *e, int field) {
	e->field = field;
	e->player = P.start[field];
	for (int i = 0; i < e->nfoes; ++i)
		if (!plain_or_cracked(e, e->foes[i].col, e->foes[i].row)) return false;
	return footing_sound_at(e, footing_start(e)) && !footing_traps(e);
}

/* ... on the plain field, MegaMan at column 2, row 2 */
static void set_plain(Encounter *e) { e->field = e->player = 0; }

/* December's snowed-in fields (docs/game/seasons/december.md): BN6's own
 * battlefields with Ice panels on both sides alike, each one of the fields
 * group_field_fair holds fair (the test autopilot won every fight on it) */
static const uint8_t snow_fields[] = { 0x3D, 0x3E, 0x3F, 0x42, 0x45, 0x47, 0x48, 0x4C, 0xDF };

void group_snowed_in(Encounter *e, uint32_t layer_seed, int index) {
	if (run_season() != SEASON_DECEMBER || !e->group || e->nobj) return;
	uint32_t k = mix(mix(layer_seed ^ (uint32_t)index * 0x9E3779B9u) ^ 0x534E4F57u);   /* ("SNOW") */
	if (k % 3) return;
	int was = e->field, player = e->player, n = (int)(sizeof snow_fields / sizeof *snow_fields);
	for (int i = 0; i < n; ++i) {
		int f = snow_fields[(k / 3 + (uint32_t)i) % (uint32_t)n];
		if (group_field_fair(f) && set_on(e, f)) return;
	}
	e->field = was;
	e->player = player;
}

/* The group's field: one of area `biome`'s own battles' fields that is
 * fair to any group (groups.h's group_field_fair) and to this one (set_on),
 * each such field as likely as any, by `roll`; else the plain field */
static void field_of(Encounter *e, int biome, uint32_t roll) {
	const Formation *list;
	int n = formations_of(biome, &list), fields[64], m = 0;
	for (int i = 0; i < n && m < 64; ++i) {
		bool again = false;
		for (int k = 0; k < m && !again; ++k) again = fields[k] == list[i].battlefield;
		if (!again && group_field_fair(list[i].battlefield) && set_on(e, list[i].battlefield)) fields[m++] = list[i].battlefield;
	}
	if (m) set_on(e, fields[mix(roll ^ 0x4649454Cu) % (uint32_t)m]);   /* ("FIEL") */
	else set_plain(e);
}

/* How many ways the pool fills each template under `l`, counted once for
 * the limits a layer's battles share (kept till they or the pool change) */
static const int *counts_under(const GroupFam *pool, int n, const GroupLimits *l) {
	static GroupLimits kept;
	static int counts[GROUP_TEMPLATES], made = -1;
	bool same = made == P.made_n && kept.band.lo == l->band.lo && kept.band.hi == l->band.hi && kept.band.cap == l->band.cap &&
		kept.stage == l->stage && kept.nets == l->nets && kept.pressure == l->pressure;
	for (int k = 0; k < GROUP_NETS && same; ++k) same = kept.top[k] == l->top[k];
	if (same) return counts;
	kept = *l;
	made = P.made_n;
	for (int t = 0; t < GROUP_TEMPLATES; ++t) counts[t] = group_fillings(pool, n, l, t, NULL, NULL);
	return counts;
}

/* Battle `e` made the group `g`'s: its foes on the panels, the area's own
 * battle's objects and record let go, its field and MegaMan's panel on it (field_of), and what the
 * repeat rule keeps of it once fought (loot_battle_fought: no formation's
 * number, its families and its viruses) */
static void battle_of(const GroupFam *pool, const GroupFill *g, int biome, uint32_t roll, Encounter *e) {
	Encounter out = *e;
	out.xrecord = 0;
	out.nobj = 0;
	out.gem_own = false;
	out.sides = 0;
	out.arc_beat = out.signature = 0;
	for (int i = 0; i < MAX_FOES; ++i) out.foes[i] = (Foe){ FOE_VIRUS, 0, 0, 0, 0, -1 };
	group_place(pool, g, &out);
	uint32_t ids = 2166136261u;
	for (int i = 0; i < out.nfoes; ++i) {
		const uint8_t *row = enemy_triple(out.foes[i].id);
		if (row) out.foes[i].version = row[0];
		ids = (ids ^ (uint32_t)out.foes[i].id) * 16777619u;
	}
	out.group = 1 + g->template;
	out.from_biome = biome;
	out.from_pick = GROUP_FROM_PICK + g->template;
	out.from_viruses = ids;
	field_of(&out, biome < BIOME_COUNT ? biome : -1, roll);
	*e = out;
}

bool group_battle(int depth, int biome, uint32_t layer_seed, int index, int only, Encounter *e) {
	const GroupFam *pool;
	int n = group_pool(&pool);
	GroupLimits l = group_limits(depth, loot_stage_allowed(depth), group_nets());
	GroupFill g;
	uint32_t roll = mix(layer_seed ^ (uint32_t)index * 0x9E3779B9u);
	const int *counts = counts_under(pool, n, &l);
	int t = only < 0 ? group_template_roll(counts, roll) : only;
	if (t < 0 || t >= GROUP_TEMPLATES || !group_pick_counted(pool, n, &l, t, counts[t], roll, &g)) return false;
	battle_of(pool, &g, biome, roll, e);
	return true;
}

/* ---- an act's arc (group_arc.h) ---- */

/* The area's own virus families: a BN6 area's from its random battles'
 * formations; an older net's area's (loot.h's loot_arc_territory: the act's, outside the
 * deep) from its records as BN6's engine fights them at `depth` */
static FamilyMask home_of(int depth, int biome) {
	FamilyMask in = FAMILY_MASK_NONE;
	if (loot_deep[0] < 0 && loot_arc_territory >= 0) return xterritory_families(depth, loot_arc_territory, NULL);
	const Formation *list;
	int n = formations_of(biome, &list);
	for (int i = 0; i < n; ++i)
		for (int k = 0; k < list[i].n; ++k) {
			const uint8_t *row = enemy_triple(list[i].ent[k].id);
			if (row && row[1] == 0 && row[2] >= 1 && row[2] <= 29) family_mask_add(&in, row[2]);
		}
	return in;
}

/* The arc's rules at `depth` in area `biome`: the limits of the act's
 * layers (one band an act), the area's own families, the share by act.
 * Act 1 of the first cycle holds every beat to the eased limits (the
 * band's lower half, two thirds of the caps): its MegaMan has 100 HP, and
 * a pair inside the full band deleted the test autopilot from full HP in
 * three runs of twelve; with the lower half no group battle did
 * (docs/game/progression/encounter-groups.md, Easing act 1's pair). */
static ArcRules rules_at(int depth, int biome) {
	int act = pacing_act(depth), stage = loot_stage_allowed(depth);
	unsigned nets = group_nets();
	ArcRules r = { group_limits_kind(depth, stage, nets, GROUP_EASED), group_limits_kind(depth, stage, nets, GROUP_PLAIN),
		group_limits_kind(depth, stage, nets, GROUP_CHALLENGE), home_of(depth, biome), arc_home_share(act), act >= 2 };
	if (act == 0 && pacing_loop(depth) == 0) r.plain = r.eased;
	return r;
}

bool group_arc_at(uint32_t run_seed, int depth, int biome, GroupArc *out) {
	static struct { uint32_t seed; int act, biome, made_n, territory; bool ok; GroupArc arc; } kept = { 0, -1, 0, 0, 0, false, { 0 } };
	const GroupFam *pool;
	int n = group_pool(&pool), act = pacing_loop(depth) * PACING_ACTS + pacing_act(depth);
	if (kept.act != act || kept.seed != run_seed || kept.biome != biome || kept.made_n != P.made_n || kept.territory != loot_arc_territory) {
		/* (under the rules of the act's first layer, whichever layer asks: group_arc.h's group_arc_depth) */
		ArcRules r = rules_at(group_arc_depth(depth), biome);
		kept.seed = run_seed;
		kept.act = act;
		kept.biome = biome;
		kept.made_n = P.made_n;
		kept.territory = loot_arc_territory;
		kept.ok = group_arc_make(pool, n, &r, mix(run_seed ^ 0x41524353u ^ (uint32_t)act * 0x9E3779B9u), &kept.arc);   /* ("ARCS") */
	}
	*out = kept.arc;
	return kept.ok;
}

/* (the first of `e`'s foes of the arc's signature family, 1 + its index) */
static int signature_foe(const GroupFam *pool, const GroupArc *arc, const Encounter *e) {
	for (int i = 0; i < e->nfoes; ++i)
		if (e->foes[i].family == pool[arc->signature].family) return i + 1;
	return 0;
}

/* The beat's group with the lure's element beside the signature
 * (group_arc_lured), kept for the layer and the element once found: the
 * layer's battle is rolled again every few seconds; NULL where the beat
 * holds the element already, or none fits it */
static const GroupFill *lured_beat(const GroupFam *pool, int n, const GroupArc *arc, uint32_t run_seed, int depth, int biome, int beat) {
	static struct { uint32_t seed; int depth, biome, elem, made_n, territory; bool ok; GroupFill fill; } kept;
	if (loot_lure <= 0 || group_fill_holds(pool, &arc->beat[beat], loot_lure)) return NULL;
	if (kept.elem != loot_lure || kept.seed != run_seed || kept.depth != depth || kept.biome != biome || kept.made_n != P.made_n ||
		kept.territory != loot_arc_territory) {
		ArcRules r = rules_at(group_arc_depth(depth), biome);
		kept.seed = run_seed;
		kept.depth = depth;
		kept.biome = biome;
		kept.elem = loot_lure;
		kept.made_n = P.made_n;
		kept.territory = loot_arc_territory;
		const ArcLure want = { arc->signature, beat, loot_lure, mix(run_seed ^ (uint32_t)depth * 0x9E3779B9u) };
		kept.ok = group_arc_lured(pool, n, beat == ARC_ALONE ? &r.eased : &r.plain, &want, &kept.fill);
	}
	return kept.ok ? &kept.fill : NULL;
}

bool group_arc_battle(uint32_t run_seed, int depth, int biome, bool challenge, Encounter *e) {
	const GroupFam *pool;
	GroupArc arc;
	int n = group_pool(&pool);
	if (!group_arc_at(run_seed, depth, biome, &arc) || (challenge && !arc.has_challenge)) return false;
	/* (the Nest's one layer is its constellation's) */
	int beat = pacing_act(depth) == 6 ? ARC_CONSTELLATION : ((depth - 1) % CYCLE_LAYERS) % 3;
	const GroupFill *lured = challenge ? NULL : lured_beat(pool, n, &arc, run_seed, depth, biome, beat);
	battle_of(pool, challenge ? &arc.challenge : lured ? lured : &arc.beat[beat], biome, mix(run_seed ^ (uint32_t)depth * 0x9E3779B9u), e);
	e->arc_beat = 1 + (challenge ? ARC_BEATS : beat);
	e->signature = signature_foe(pool, &arc, e);
	return true;
}

/* Only on a rebuilt Net. A tough virus can fill the wall slot from
 * farther back. Move only a true front guard, keeping the shooter off
 * MegaMan's starting row. The third foe stays on the bottom row and
 * loot_add_gem never uses the front column. Keep the chosen field. */
static void screen_artillery(Encounter *e) {
	if (e->group != 1 + GROUP_WALL || e->nfoes < 2) return;
	Foe *guard = &e->foes[0], *rear = &e->foes[1];
	if (guard->col == 3 && rear->col == 5 && plain_or_cracked(e, guard->col, rear->row))
		guard->row = rear->row;
}

void group_rebuild_battle(const Rebuild *plan, bool swap, int beat, Encounter *e) {
	const GroupFam *pool;
	group_pool(&pool);
	const GroupFill *g = beat == ARC_ALONE ? &plan->alone : beat == ARC_PAIR ? &plan->pair[swap] : &plan->last;
	battle_of(pool, g, run.biome, mix(run.seed ^ (uint32_t)run.depth * 0x9E3779B9u), e);
	e->arc_beat = beat + 1;
	int family = pool[plan->alone.fam[0]].family;
	for (int i = 0; i < e->nfoes; ++i)
		if (e->foes[i].family == family) { e->signature = i + 1; break; }
	if (beat == ARC_ALONE) {
		set_plain(e);
		loot_add_gem(e);
	} else group_snowed_in(e, run.layer_seed, 0);
	screen_artillery(e);
}

/* A rare roll belongs to the battle. Only the local pool uses versions
 * past SP this way. An older Net's fifth or sixth version is ordinary. */
static const Foe *rare_foe(const Encounter *e) {
	for (int i = 0; i < e->nfoes; ++i) {
		const Foe *f = &e->foes[i];
		if (f->kind == FOE_VIRUS && f->version > 3 && visitor_net(f->family) == VISIT_BN6) return f;
	}
	return NULL;
}

/* The act card's family keeps its role in the reward pick. An ordinary
 * battle that had no signature still lets the game pick among the foes.
 * A local battle's Mystery Data keeps its row on an unoccupied panel. */
void group_endless_battle(int index, const GroupFill *promised, EndlessRoll *roll, Encounter *e) {
	const GroupFam *pool;
	int n = group_pool(&pool);
	int family = e->signature ? e->foes[e->signature - 1].family : 0;
	int escort = promised ? promised->fam[0] : -1;
	const Foe *rare = rare_foe(e);
	int id = rare ? rare->id : -1;
	LootMemory m;
	loot_memory(&m);
	if (!roll->fill.n || roll->index != index || roll->signature != family || roll->escort != escort || roll->rare != id || roll->lure != loot_lure ||
		memcmp(&roll->last, &m.families, sizeof m.families) || memcmp(&roll->before, &m.families_before, sizeof m.families_before)) {
		EndlessFight fight = { run.seed, run.depth, index, -1, group_nets(), m.families, m.families_before, promised, rare, loot_lure };
		for (int i = 0; i < n; ++i)
			if (pool[i].family == family) fight.signature = i;
		*roll = (EndlessRoll){ .index = index, .signature = family, .escort = escort, .rare = id, .lure = loot_lure,
			.last = m.families, .before = m.families_before };
		if (!group_endless_pick(pool, n, &fight, &roll->fill)) return;
	}
	bool gem = false, own = e->gem_own;
	for (int i = 0; i < e->nobj; ++i) gem |= e->obj[i].kind >> 4 == FIELD_GEM;
	int beat = e->arc_beat;
	battle_of(pool, &roll->fill, run.biome, mix(run.layer_seed ^ (unsigned)index), e);
	e->arc_beat = beat;
	for (int i = 0; i < e->nfoes; ++i)
		if (e->foes[i].family == family) e->signature = i + 1;
	if (gem) {
		set_plain(e);
		e->gem_own = own;
		loot_add_gem(e);
	} else group_snowed_in(e, run.layer_seed, index);
	screen_artillery(e);
}
