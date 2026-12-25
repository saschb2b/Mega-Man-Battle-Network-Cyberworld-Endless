#include "loot.h"

#include "chip_entry.h"

#include <string.h>

#include "boss_field.h"
#include "data.h"
#include "chip_pool.h"
#include "chips.h"
#include "economy.h"
#include "formations.h"
#include "game.h"
#include "group_pool.h"
#include "loot_souls.h"
#include "net.h"
#include "pacing.h"
#include "run.h"
#include "rom.h"
#include "super_boss.h"
#include "visitors.h"
#include "xbattles.h"
#include "xguardian.h"

#define NAVI_CHALLENGE 40   /* % of challenges from the fourth act on against one of the area's SP navis */

/* An enemy id's triple (version, actor type, AI index) as data.c reads it,
 * a family moved into the engine's as it was installed; one of no actor
 * type where it has none */
static const uint8_t *triple_of(int id) {
	static const uint8_t none[3] = { 0, 0xFF, 0 };
	const uint8_t *t = enemy_triple(id);
	return t ? t : none;
}

/* (the comps and homepages hold families of every stage and keep to the
 * ones the run has reached) */
int loot_family_stage(int family) {
	static int8_t stage[32];
	static bool known;
	if (!known) {
		known = true;
		for (int f = 0; f < 32; ++f) stage[f] = 3;
		static const struct { int biome, stage; } areas[] = {
			{ BIOME_CENTRAL, 0 }, { BIOME_SEASIDE, 0 }, { BIOME_SKY, 0 }, { BIOME_GREEN, 0 },
			{ BIOME_UNDERNET, 1 }, { BIOME_GRAVEYARD, 2 }, { BIOME_NEST, 2 },
		};
		for (unsigned a = 0; a < sizeof areas / sizeof *areas; ++a) {
			const Formation *list;
			int n = formations_of(areas[a].biome, &list);
			for (int i = 0; i < n; ++i)
				for (int k = 0; k < list[i].n; ++k) {
					const uint8_t *row = triple_of(list[i].ent[k].id);
					if (row[1] == 0 && row[2] < 32 && stage[row[2]] > areas[a].stage) stage[row[2]] = (int8_t)areas[a].stage;
				}
		}
	}
	return family >= 0 && family < 32 ? stage[family] : 3;
}

int loot_stage_allowed(int depth) {
	int p = (depth - 1) % CYCLE_LAYERS;
	return depth > CYCLE_LAYERS ? 2 : p < 6 ? 0 : p < 12 ? 1 : 2;
}

/* How many viruses a formation sets out (not its rocks and cubes). */
static int viruses_in(const Formation *f) {
	int n = 0;
	for (int k = 0; k < f->n; ++k) {
		const uint8_t *row = triple_of(f->ent[k].id);
		if (row[1] == 0 && row[2] >= 1 && row[2] <= 29) ++n;
	}
	return n;
}

static bool reached(const Formation *f, int allowed) {
	for (int k = 0; k < f->n; ++k) {
		const uint8_t *row = triple_of(f->ent[k].id);
		if (row[1] == 0 && row[2] >= 1 && row[2] <= 29 && loot_family_stage(row[2]) > allowed) return false;
	}
	return true;
}

/* enemy_id for viruses, remembered (families 1-29, versions 0-5) */
static int virus_id(int family, int version) {
	static int16_t ids[30][6];
	static bool known;
	if (!known) {
		known = true;
		for (int f = 0; f < 30; ++f)
			for (int v = 0; v < 6; ++v) ids[f][v] = (int16_t)(f ? enemy_id(0, f, v) : -1);
	}
	return family >= 1 && family <= 29 && version >= 0 && version <= 5 ? ids[family][version] : -1;
}

/* A formation's foes with its viruses at `want` (the originals are paced
 * for the story; the late story's heavy families, the dragons and
 * Nightmare, met in packs, stay at their first version on the first
 * cycle), one of them rare with `rare`; their HP together and the
 * strongest one's damage. */
#define GEM_KEEP 35   /* % of the battles whose original holds a Mystery Data that keep it */
static bool gem_kept;    /* the battle being built keeps its Mystery Data */

static void build_foes(const Formation *f, int depth, int want, bool rare, Encounter *e, int *hp, int *dmg) {
	e->nfoes = 0;
	e->field = f->battlefield;
	e->player = f->player;
	e->nobj = 0;
	for (int i = 0; i < f->nobj && i < MAX_FIELD_OBJS; ++i) {
		if (f->obj[i].kind >> 4 == FIELD_GEM && !gem_kept) continue;
		e->obj[e->nobj].kind = f->obj[i].kind;
		e->obj[e->nobj].panel = f->obj[i].panel;
		e->obj[e->nobj++].arg = f->obj[i].id;
	}
	*hp = *dmg = 0;
	for (int i = 0; i < f->n && e->nfoes < MAX_FOES; ++i) {
		const uint8_t *row = triple_of(f->ent[i].id);
		Foe *o = &e->foes[e->nfoes++];
		o->version = row[0];
		o->family = row[2];
		o->col = (f->ent[i].panel & 15) - 1;
		o->row = (f->ent[i].panel >> 4) - 1;
		o->id = f->ent[i].id;
		/* a virus is the first entry of its family and version; the rest of
		 * the table's type 0 are rocks, cubes and other objects */
		if (row[1] == 1) o->kind = FOE_NAVI;
		else if (row[1] == 0 && o->family >= 1 && o->family <= 29 && virus_id(o->family, o->version) == o->id) o->kind = FOE_VIRUS;
		else { o->kind = FOE_ROCK; continue; }
		if (o->kind == FOE_VIRUS && o->version <= 3) {
			int v = depth <= CYCLE_LAYERS && loot_family_stage(o->family) >= 2 ? 0 : want;
			if (rare) {
				/* the first virus with a rare form takes it */
				int r = virus_id(o->family, pacing_act(depth) < 4 ? 4 : 5);
				if (r >= 0) { v = pacing_act(depth) < 4 ? 4 : 5; rare = false; }
			}
			int id = virus_id(o->family, v);
			if (id >= 0) { o->version = v; o->id = id; }
		}
		int h, d;
		if (enemy_stats(o->id, &h, &d)) {
			*hp += h;
			if (d > *dmg) *dmg = d;
		}
	}
}

/* (a rare find, rarer than a blue Mystery Data's: three chips a tier above
 * its, each as it rolled, in the folder's code where it comes in one, else
 * its * where it has one (the code leans, never the chip: lean_find), and
 * zenny twice its; threat 6's chips only, a fourth chip for the zenny. A
 * playtester's gem paid 980 zenny, a blue Mystery Data's on the same
 * layer, and read as no find at all) */
void loot_gem_rewards(int depth, uint16_t out[4]) {
	for (int k = 0; k < 4; ++k) {
		if (k == 3 && run.threat < 6) break;
		char code = '*';
		int id = roll_chip(depth, 2, &code);
		char c = loot_folder_code(id, true);
		if (c) code = c;
		out[k] = reward_chip((unsigned)id, (unsigned)(code == '*' ? CHIP_CODE_STAR : code - 'A'));
	}
	if (run.threat < 6) out[3] = (uint16_t)(0x4000 | econ_payout(ECON_GEM, depth, 0));
}

void loot_add_gem(Encounter *e) {
	for (int i = 0; i < e->nobj; ++i) if (e->obj[i].kind >> 4 == FIELD_GEM) return;
	if (e->nobj >= MAX_FIELD_OBJS) return;
	static const uint8_t panels[] = { 0x26, 0x16, 0x36, 0x25, 0x15, 0x35 };
	for (unsigned k = 0; k < sizeof panels; ++k) {
		int col = (panels[k] & 15) - 1, row = (panels[k] >> 4) - 1;
		bool taken = false;
		for (int i = 0; i < e->nfoes; ++i) taken |= e->foes[i].col == col && e->foes[i].row == row;
		for (int i = 0; i < e->nobj; ++i) taken |= e->obj[i].panel == panels[k];
		if (taken) continue;
		e->obj[e->nobj].kind = FIELD_GEM << 4;
		e->obj[e->nobj].panel = panels[k];
		e->obj[e->nobj++].arg = 0;
		return;
	}
}

static void weak_kinds_here(int depth, int biome, uint16_t weak[64]);

/* The element that answers an act: the one that hits its guardian twice
 * as hard, of either wheel (TenguMan's Sword: "no weak element", the Net
 * Dealers had said of him, issue #39), or with a guardian weak to none,
 * the one half or more of the kinds of virus the area's battles can hold
 * at `depth` are weak to, two kinds at least, each as those battles field
 * it (Swordy2 is Fire, Swordy3 Aqua); 0 for none. A playtester told "the
 * viruses around here can't stand Aqua chips" met Piranhas, bees, crows
 * and planes: the area's most common element over all its battles had
 * been three kinds of Fire among nine elemental. */
int counter_element(int depth, int biome, int navi) {
	int w = navi > 0 ? guardian_weakness(navi) : -1;
	if (w > 0) return w;
	uint16_t weak[64] = { 0 };
	weak_kinds_here(depth, biome, weak);
	int count[ELEM_COUNT] = { 0 }, total = 0;
	for (int f = 1; f < 64; ++f)
		for (int v = 1; v < ELEM_COUNT; ++v)
			if (weak[f] >> v & 1) { ++count[v]; ++total; }
	/* (the act's signature family, in a battle of each of its layers: one more kind, where the area's own battles
	 * did not count it, docs/game/progression/encounter-groups.md) */
	int sig = loot_arc_signature(depth, biome);
	const uint8_t *row = sig >= 0 ? enemy_triple(sig) : NULL;
	int sw = sig >= 0 ? enemy_weakness(sig) : -1;
	if (sw > 0 && sw < ELEM_COUNT && !(row && row[2] < 64 && (weak[row[2]] >> sw & 1))) {
		++count[sw];
		++total;
	}
	int best = 0;
	for (int v = 1; v < ELEM_COUNT; ++v) if (count[v] > count[best]) best = v;
	return best && count[best] >= 2 && count[best] * 2 >= total ? best : 0;
}

/* the last battle fought, not the last rolled: the next random battle is
 * rolled again every few seconds, and those rolls had pushed a Server's
 * battle out of mind before the fight after it (loot_battle_fought) */
static int last_biome = -1, last_pick = -1;   /* no formation twice in a row */
static FamilyMask last_families;                /* the virus families of the last battle (a bit each) */
static uint32_t last_viruses;                   /* ... and its viruses (viruses_of) */
static FamilyMask before_families;              /* the battle's before it, its families */

void loot_battle_fought(const Encounter *e) {
	if (e->from_pick < 0) return;
	before_families = last_families;
	last_biome = e->from_biome;
	last_pick = e->from_pick;
	last_families = e->from_families;
	last_viruses = e->from_viruses;
}

void loot_memory(LootMemory *out) {
	*out = (LootMemory){ last_biome, last_pick, last_families, last_viruses, before_families };
}

void loot_last_fought(int *biome, int *pick) {
	*biome = last_biome;
	*pick = last_pick;
}

int loot_repeat_weights(const LootCand *c, int n, int biome, int *weight) {
	int total = 0;
	for (int again = 0; again < 4 && !total; ++again)
		for (int i = 0; i < n; ++i) {
			bool shares = family_mask_meet(c[i].families, last_families), before = family_mask_meet(c[i].families, before_families);
			bool same = biome == last_biome && c[i].viruses == last_viruses;
			weight[i] = !c[i].weight || (again == 0 && (shares || before)) || (again == 1 && shares) || (again == 2 && same)
				? 0 : c[i].weight * (shares ? 1 : 3);
			total += weight[i];
		}
	return total;
}

int loot_weighted_pick(const int *weight, int n, int total) {
	int roll = rng_range(0, total - 1);
	for (int i = 0; i < n; ++i) {
		if (!weight[i]) continue;
		if (roll < weight[i]) return i;
		roll -= weight[i];
	}
	return -1;
}

void loot_memory_set(const LootMemory *m) {
	last_biome = m->biome;
	last_pick = m->pick;
	last_families = m->families;
	last_viruses = m->viruses;
	before_families = m->families_before;
}

/* Formation `f`'s viruses, whatever their panels: the same few viruses
 * stand in several of an area's records. */
static uint32_t viruses_of(const Formation *f) {
	uint16_t id[FORMATION_MAX_ENTS];
	int n = f->n < FORMATION_MAX_ENTS ? f->n : FORMATION_MAX_ENTS;
	for (int k = 0; k < n; ++k) id[k] = f->ent[k].id;
	for (int i = 1; i < n; ++i)
		for (int j = i; j > 0 && id[j - 1] > id[j]; --j) { uint16_t t = id[j]; id[j] = id[j - 1]; id[j - 1] = t; }
	uint32_t h = 2166136261u;
	for (int k = 0; k < n; ++k) h = (h ^ id[k]) * 16777619u;
	return h;
}

/* The family of formation `f`'s first virus (0 none): the one a run's
 * first battle keeps. */
#define FAMILY_PIRANHA 2
static int first_family(const Formation *f) {
	for (int k = 0; k < f->n; ++k) {
		const uint8_t *row = triple_of(f->ent[k].id);
		if (row[1] == 0 && row[2] >= 1 && row[2] <= 29) return row[2];
	}
	return 0;
}

/* The virus families formation `f` brings, a bit each. */
static FamilyMask families_of(const Formation *f) {
	FamilyMask in = FAMILY_MASK_NONE;
	for (int k = 0; k < f->n; ++k) {
		const uint8_t *row = triple_of(f->ent[k].id);
		if (row[1] == 0 && row[2] < 32) family_mask_add(&in, row[2]);
	}
	return in;
}

/* How many of formation `f`'s viruses are of `family`. */
static int family_count(const Formation *f, int family) {
	int n = 0;
	for (int k = 0; k < f->n; ++k) {
		const uint8_t *row = triple_of(f->ent[k].id);
		n += row[1] == 0 && row[2] == family;
	}
	return n;
}

/* DarkMechs teleport beside MegaMan and slash, for more than the damage the
 * pacing reads (a playtester took 60-110 a slash): two in one battle took
 * one from 480 HP to 20 in act 3, and neither could be kept out of reach.
 * Not two in a battle before the Undernet, their own area (act 5); CopyBot's
 * comps hold them only in pairs, so they wait for it. */
static bool too_many_slashers(const Formation *f, int depth) {
	return pacing_act(depth) < 4 && family_count(f, FAMILY_DARKMECH) > 1;
}

#define MAX_FIT 160

/* What a roll looks for among an area's formations */
typedef struct {
	const Formation *list;
	int n, depth;
	int target;        /* the version aimed at */
	PacingBand band;
	int allowed;       /* the latest stage of its families */
	int skip;          /* one left out, -1 none */
	int most;          /* its viruses at most */
	int elem;          /* over 0: a virus of that element among them */
} Search;

/* Each formation's version inside the band (fit[i], -1 for none), and their
 * weight together: the ones that reach the band's aim if any do, else the
 * lighter ones. */
static int weigh(const Search *s, int8_t fit[MAX_FIT]) {
	static uint8_t inside[MAX_FIT];
	int in_total = 0, any_total = 0;
	for (int i = 0; i < s->n && i < MAX_FIT; ++i) {
		const Formation *f = &s->list[i];
		fit[i] = -1;
		inside[i] = 0;
		if (i == s->skip || f->navi || !reached(f, s->allowed) || viruses_in(f) > s->most || too_many_slashers(f, s->depth)) continue;
		for (int v = s->target; v >= 0; --v) {
			Encounter t;
			int hp, dmg;
			build_foes(f, s->depth, v, false, &t, &hp, &dmg);
			if (hp > s->band.hi || dmg > s->band.cap || (s->elem && !loot_holds(&t, s->elem))) continue;
			fit[i] = (int8_t)v;
			inside[i] = hp >= s->band.lo;
			break;
		}
		if (fit[i] < 0) continue;
		any_total += f->weight;
		if (inside[i]) in_total += f->weight;
	}
	if (!in_total) return any_total;
	for (int i = 0; i < s->n && i < MAX_FIT; ++i) if (!inside[i]) fit[i] = -1;
	return in_total;
}

/* ... not the last battle again, unless nothing else fits */
static int weigh_fresh(Search s, int8_t fit[MAX_FIT]) {
	int total = weigh(&s, fit);
	if (total || s.skip < 0) return total;
	s.skip = -1;
	return weigh(&s, fit);
}

/* ... of most[0] viruses at most, else of most[1], then of most[2] (0 ends
 * them), the band widened where none fits. With a program's lure first
 * those that hold its element inside the band itself (loot.h). */
static int gather(const Search *from, const int8_t most[3], int8_t fit[MAX_FIT]) {
	int total = 0;
	for (int t = 0; t < 3 && most[t] && !total && loot_lure; ++t) {
		Search s = *from;
		s.most = most[t];
		s.elem = loot_lure;
		total = weigh_fresh(s, fit);
	}
	for (int t = 0; t < 3 && most[t] && !total; ++t) {
		Search s = *from;
		s.most = most[t];
		for (int widen = 0; widen < 4 && !total; ++widen) {
			if (widen == 3) s.allowed = 3;   /* an area of late viruses only */
			total = weigh_fresh(s, fit);
			s.band = pacing_band_wider(s.band);
		}
	}
	return total;
}

/* A formation from the area's original random battles, at the highest
 * version up to the act's that keeps it inside the act's band
 * (docs/game/progression/). False when the ROM has none for the area. */
/* The area whose battles an area with few of its own shares, and in how
 * many thirds of them: the Sky and Green homepages' random battles are one
 * formation each (every act 2 battle on Sky HP was Gunner and FgtrPlne),
 * and each stands in an area of its own world with ten kinds of virus, two
 * in three; the Aquarium Comp's two kinds of virus take most of its battles
 * (seven in a row were Piranhas and Quakers), one in three from their
 * town's other area; the ACDC HP's three kinds two in three too (from
 * act 3, where its Catacks alone fill the band: three of a playtester's
 * four battles there were the same Catack pair). -1 for none. */
static int shares_with(int biome, int *thirds) {
	switch (biome) {
	case BIOME_SKY_HP: *thirds = 2; return BIOME_SKY;
	case BIOME_GREEN_HP: *thirds = 2; return BIOME_GREEN;
	case BIOME_AQUARIUM_COMP: *thirds = 1; return BIOME_HOMEPAGE;
	case BIOME_ACDC_HP: *thirds = 2; return BIOME_CENTRAL;
	default: return -1;
	}
}

static bool from_formations(int depth, int biome, int kind, Encounter *e);

/* The formations the area's plain random battles can hold at `depth`, each
 * at the version it fields there (fit, -1 for none) for a battle aiming at
 * version `target`; their count, 0 for none. */
static int fielded(int depth, int biome, int target, const Formation **list, int8_t fit[MAX_FIT]) {
	int n = formations_of(biome, list);
	const Search s = { *list, n, depth, target, pacing_band(depth, false, false), loot_stage_allowed(depth), .skip = -1, .most = 9 };
	return n && weigh(&s, fit) ? n : 0;
}

int loot_territory = -1;
int loot_arc_territory = -1;
int loot_deep[2] = { -1, -1 };
int loot_older_share, loot_older_net = CHIP_NET_BN5;
int loot_groups_always;
int loot_lure;
bool loot_arc = true;

bool loot_holds(const Encounter *e, int elem) {
	for (int i = 0; i < e->nfoes; ++i)
		if (e->foes[i].kind == FOE_VIRUS && enemy_element(e->foes[i].id) == elem) return true;
	return false;
}

/* What each virus family the area's plain random battles can hold at
 * `depth` is weak to, as they field it (a bit per ELEM_* in weak[family]):
 * the area's plain random battles, each at its version. */
static void bn6_weak_kinds(int depth, int biome, uint16_t weak[64]) {
	int lo, hi;
	pacing_virus_versions(depth, false, &lo, &hi);
	for (int v = lo; v <= hi; ++v) {
		const Formation *list;
		static int8_t fit[MAX_FIT];
		int n = fielded(depth, biome, v, &list, fit);
		for (int i = 0; i < n && i < MAX_FIT; ++i) {
			if (fit[i] < 0) continue;
			Encounter t;
			int hp, dmg;
			build_foes(&list[i], depth, fit[i], false, &t, &hp, &dmg);
			for (int k = 0; k < t.nfoes; ++k) {
				int w = t.foes[k].kind == FOE_VIRUS && t.foes[k].family < 32 ? enemy_weakness(t.foes[k].id) : -1;
				if (w >= 0 && w < ELEM_COUNT) weak[t.foes[k].family] |= (uint16_t)(1u << w);
			}
		}
	}
	int thirds, other = shares_with(biome, &thirds);
	if (other >= 0) bn6_weak_kinds(depth, other, weak);
}

static void weak_kinds_here(int depth, int biome, uint16_t weak[64]) {
	if (loot_deep[0] < 0 && loot_territory >= 0) {
		xterritory_families(depth, loot_territory, weak);
		return;
	}
	bn6_weak_kinds(depth, biome, weak);
}

static bool original_encounter(int depth, int biome, int kind, Encounter *e) {
	/* its thirds of the battles from the shared area, where one fits the act */
	int thirds = 0, other = shares_with(biome, &thirds);
	const Encounter blank = *e;
	if (other >= 0 && rng_range(0, 2) < thirds && from_formations(depth, other, kind, e) && (!loot_lure || loot_holds(e, loot_lure))) return true;
	if (loot_lure) *e = blank;
	if (!from_formations(depth, biome, kind, e)) return false;
	/* (a program's lure: the shared area's where its own hold none of the element) */
	Encounter t = blank;
	if (loot_lure && other >= 0 && !loot_holds(e, loot_lure) && from_formations(depth, other, kind, &t) && loot_holds(&t, loot_lure)) *e = t;
	return true;
}

/* Whether formation `f` is one of BN6's own random battles a Server never
 * holds: a super boss's (Bass BX, the beast's copy; docs/game/bosses/: they
 * come at their places, never at random) or the place of the Navi the US
 * version cut, drawn as MegaMan */
static bool navi_reserved(const Formation *f) {
	for (int k = 0; k < f->n; ++k) {
		const uint8_t *row = triple_of(f->ent[k].id);
		if (row[1] == 1 && super_reserved_ai(row[2])) return true;
	}
	return false;
}

/* One of the area's SP navis for a challenge, who keeps his own strength,
 * never one navi_reserved holds; whether there was one, into `e` */
static bool navi_challenge(const Formation *list, int n, int depth, int target, Encounter *e) {
	int total = 0;
	for (int i = 0; i < n; ++i) total += list[i].navi && !navi_reserved(&list[i]) ? list[i].weight : 0;
	if (!total) return false;
	int roll = rng_range(0, total - 1), pick = 0, hp, dmg;
	for (int i = 0; i < n; ++i) {
		if (!list[i].navi || navi_reserved(&list[i])) continue;
		if (roll < list[i].weight) { pick = i; break; }
		roll -= list[i].weight;
	}
	build_foes(&list[pick], depth, target, false, e, &hp, &dmg);
	return e->nfoes > 0;
}

static bool from_formations(int depth, int biome, int kind, Encounter *e) {
	const Formation *list;
	int n = formations_of(biome, &list);
	if (!n) return false;
	bool challenge = encounter_challenge(kind), easy = kind == ENC_EASY || kind == ENC_FIRST || (kind == ENC_NORMAL && (run.helpers & HELP_GENTLE));
	int target = pacing_virus_version(depth, challenge);
	bool rare = pacing_rare(depth, rng_range(0, 99));
	/* from the fourth act a challenge may meet one of the area's SP navis,
	 * who keeps his own strength */
	/* (threat 5, docs/game/meta/: from the first act) */
	if (kind == ENC_CHALLENGE && (pacing_act(depth) >= 3 || run.threat >= 5) && rng_range(0, 99) < NAVI_CHALLENGE && navi_challenge(list, n, depth, target, e))
		return true;
	static int8_t fit[MAX_FIT];
	PacingBand band = pacing_band(depth, challenge, easy);
	/* an opening battle sets out two viruses at most, the run's first one,
	 * where the area has such battles */
	static const int8_t tries[3][3] = { { 9, 0, 0 }, { 2, 9, 0 }, { 1, 2, 9 } };
	const Search from = { list, n, depth, target, band, loot_stage_allowed(depth), .skip = biome == last_biome ? last_pick : -1 };
	int total = gather(&from, tries[kind == ENC_FIRST ? 2 : easy ? 1 : 0], fit);
	if (!total) return false;
	/* none of the last two battles' virus families where another battle
	 * fits (a Server's pair came back two fights after it, and planes flew
	 * in three of a playtester's five Sky HP fights), then none of the
	 * last one's (six of seven act 1 battles held Gunners; a third as
	 * likely still let two repeats through in five), then a family it
	 * brought a third as likely but never its very viruses (Piranha and
	 * Puffy twice in a row, from two of the area's records), then anything:
	 * the area's own viruses, not the same ones fight after fight */
	int weight[MAX_FIT], m = n < MAX_FIT ? n : MAX_FIT;
	static LootCand cand[MAX_FIT];
	for (int i = 0; i < m; ++i) cand[i] = (LootCand){ fit[i] < 0 ? 0 : list[i].weight, families_of(&list[i]), viruses_of(&list[i]) };
	total = loot_repeat_weights(cand, m, biome, weight);
	/* the run's first battle, the formation's first virus alone: not a
	 * Piranha where another fits, which dives out of the starting folder's
	 * reach and on ice freezes MegaMan (a playtester's first fight, 40 HP) */
	if (kind == ENC_FIRST) {
		int kept = 0;
		for (int i = 0; i < n && i < MAX_FIT; ++i) kept += first_family(&list[i]) == FAMILY_PIRANHA ? 0 : weight[i];
		if (kept) {
			for (int i = 0; i < n && i < MAX_FIT; ++i) if (first_family(&list[i]) == FAMILY_PIRANHA) weight[i] = 0;
			total = kept;
		}
	}
	int pick = loot_weighted_pick(weight, m, total);
	if (pick < 0) return false;
	e->from_biome = biome;
	e->from_pick = pick;
	/* (a Mystery Data on the field about one battle in twenty, a run's two
	 * or so: every one the areas' battles hold came in one of seven, to
	 * one of four on Sky HP, each worth a blue Mystery Data) */
	gem_kept = rng_range(0, 99) < GEM_KEEP;
	e->from_families = families_of(&list[pick]);
	e->from_viruses = viruses_of(&list[pick]);
	int hp, dmg;
	build_foes(&list[pick], depth, fit[pick], false, e, &hp, &dmg);
	band = pacing_band(depth, challenge, easy);
	if (rare) {
		/* a rare virus, if the battle still fits with it */
		Encounter r = *e;
		int rhp, rdmg;
		build_foes(&list[pick], depth, fit[pick], true, &r, &rhp, &rdmg);
		if (rhp <= band.hi && rdmg <= band.cap) *e = r;
	}
	return e->nfoes > 0;
}

/* The run's first battle: the formation's first virus alone (the areas'
 * own battles all bring two or more), its first of a lured element */
static void first_alone(Encounter *e) {
	int n = 0, keep = -1;
	for (int i = 0; i < e->nfoes; ++i) {
		if (e->foes[i].kind != FOE_VIRUS) continue;
		if (keep < 0 || (loot_lure && enemy_element(e->foes[keep].id) != loot_lure && enemy_element(e->foes[i].id) == loot_lure)) keep = i;
	}
	for (int i = 0; i < e->nfoes; ++i)
		if (e->foes[i].kind != FOE_VIRUS || i == keep) e->foes[n++] = e->foes[i];
	for (int i = n; i < e->nfoes; ++i) e->foes[i].id = -1;
	e->nfoes = n;
}

/* (an older net's area whose own records the layers that wear it fight) */
static int territory_of(int tiles) {
	const NetAreaDef *a = tiles >= NET_AREAS ? net_area_def(tiles) : NULL;
	return run_extra(EXTRA_OLDER) && a && a->xrom > 0 && xterritory_native(tiles) ? tiles : -1;
}

void loot_arc_area(int tiles) { loot_arc_territory = territory_of(tiles); }

bool loot_layer_nets(int biome, int tiles) {
	loot_territory = loot_arc_territory = loot_deep[0] = loot_deep[1] = -1;
	loot_older_share = 0;
	if (!run_extra(EXTRA_OLDER)) return false;   /* (a run without the older nets: BN6's own battles and finds, docs/game/meta/extras.md) */
	if (biome == BIOME_UNDERNET || biome == BIOME_NEST) loot_deep[0] = xterritory_like(BIOME_UNDERNET);
	if (biome == BIOME_GRAVEYARD || biome == BIOME_NEST) loot_deep[loot_deep[0] >= 0] = xterritory_like(BIOME_GRAVEYARD);
	const NetAreaDef *a = tiles >= NET_AREAS ? net_area_def(tiles) : NULL;
	/* (an older net's area's own records where the layer wears it, in the deep too: the deep's coin between the nets is
	 * gone with the visitors, the older nets' families coming as the acts' signatures and their partners instead,
	 * docs/game/progression/encounter-groups.md) */
	loot_territory = loot_arc_territory = territory_of(tiles);
	/* (the older Net's half of the finds: the area's own game's catalogue, in the deep every game's read:
	 * docs/multirom/one-net.md, the older net's half; docs/multirom/bn4-chips.md, unit 7) */
	int net = loot_deep[0] >= 0 ? CHIP_NET_OLDER : a && a->xrom > 0 ? chip_pool_net_of(a->xrom - 1) : -1;
	if (net >= 0 && chip_pool_net_read(net)) {
		loot_older_share = LOOT_OLDER_SHARE;
		loot_older_net = net;
	}
	return loot_deep[0] >= 0 || loot_territory >= 0;
}

Encounter loot_random_battle(int depth, int biome, int kind, uint32_t layer_seed, int index) {
	Encounter e = make_encounter(depth, biome, kind);
	bool group = loot_groups_always && kind == ENC_NORMAL && group_battle(depth, biome, layer_seed, index, loot_groups_always - 2, &e);
	/* (the act's arc: the layer's one group battle, its first, on the run's first layer its second, after the run's very first
	 * battle: players fight 1.3 battles a layer, so a later one is seldom met; never the Gentle helper's) */
	if (!group && loot_arc && index == (depth == 1 ? 1 : 0) && (kind == ENC_NORMAL || kind == ENC_EASY) && !(run.helpers & HELP_GENTLE))
		group_arc_battle(run.seed, depth, biome, false, &e);
	group_snowed_in(&e, layer_seed, index);   /* (December's: docs/game/seasons/december.md) */
	return e;
}

Encounter loot_challenge_battle(int depth, int biome) {
	Encounter e = make_encounter(depth, biome, ENC_CHALLENGE);
	bool navi = false;
	for (int i = 0; i < e.nfoes; ++i) navi |= e.foes[i].kind == FOE_NAVI;
	if (loot_arc && !navi && !(run.helpers & HELP_GENTLE)) group_arc_battle(run.seed, depth, biome, true, &e);
	return e;
}

int loot_arc_signature(int depth, int biome) {
	const GroupFam *pool;
	GroupArc arc;
	if (!loot_arc || (run.helpers & HELP_GENTLE) || !group_arc_at(run.seed, depth, biome, &arc)) return -1;
	group_pool(&pool);
	return pool[arc.signature].ver[0].id;
}

bool loot_arc_home(int depth, int biome) {
	GroupArc arc;
	return loot_arc && !(run.helpers & HELP_GENTLE) && group_arc_at(run.seed, depth, biome, &arc) && arc.home;
}

int loot_paying_id(const Encounter *e) {
	if (e->signature <= 0 || e->signature > e->nfoes) return 0;
	int best = 0, most = 0;
	for (int i = 0; i < e->nfoes; ++i) {
		int id = e->foes[i].id, chips = 0;
		for (int k = 0; id > 0 && e->foes[i].kind == FOE_VIRUS && k < ENEMY_DROPS; ++k) chips += reward_is_chip(enemy_drop(id, k));
		if (i == e->signature - 1 && chips) return id;
		if (chips > most) {
			most = chips;
			best = id;
		}
	}
	return best;
}

Encounter make_encounter(int depth, int biome, int kind) {
	bool challenge = encounter_challenge(kind);
	Encounter e = { 0 };
	e.biome = biome;
	e.from_pick = -1;
	for (int i = 0; i < MAX_FOES; ++i) e.foes[i].id = -1;
	/* (an older net's area: its own game's records, fought in BN6's engine,
	 * issue #82; else BN6's area's) */
	if ((loot_territory >= 0 && xterritory_encounter(depth, loot_territory, kind, &e)) || original_encounter(depth, biome, kind, &e)) {
		if (kind == ENC_FIRST) first_alone(&e);
		return e;
	}
	e.nfoes = 0;
	for (int i = 0; i < MAX_FOES; ++i) e.foes[i].id = -1;
	int pool[16], n = 0;
	int p = (depth - 1) % CYCLE_LAYERS + (depth > CYCLE_LAYERS ? 12 : 0);
	for (int i = 0; i < virus_def_count; ++i)
		if ((virus_defs[i].biome_mask >> biome) & 1 && virus_defs[i].first_depth <= p) pool[n++] = virus_defs[i].family;
	if (!n) pool[n++] = 1;
	int count = depth <= 1 ? rng_range(1, 2) : rng_range(2, 3);
	if (challenge) ++count;
	if (count > 4) count = 4;
	bool used[3][3] = { { false } };
	for (int i = 0; i < count; ++i) {
		Foe *f = &e.foes[e.nfoes];
		f->kind = FOE_VIRUS;
		f->family = pool[rng_range(0, n - 1)];
		f->version = pacing_virus_version(depth, challenge);
		for (int tries = 0; tries < 20; ++tries) {
			int c = rng_range(0, 2), r = rng_range(0, 2);
			if (used[r][c]) continue;
			used[r][c] = true;
			f->col = 3 + c;
			f->row = r;
			e.nfoes++;
			break;
		}
	}
	return e;
}

Encounter make_boss(int depth, int biome, int navi) {
	Encounter e = { 0 };
	e.biome = biome;
	e.from_pick = -1;
	e.boss = true;
	e.nfoes = 1;
	e.foes[0].id = -1;
	e.foes[0].kind = FOE_NAVI;
	e.foes[0].family = navi;
	e.foes[0].col = 4;
	e.foes[0].row = 1;
	/* a super boss in his form (docs/game/bosses/super-bosses.md), in BN6's own
	 * record's music and on the background of the map he stands on, as
	 * BN6's records give his battles */
	if (super_boss(navi)) {
		e.foes[0].version = super_form(navi, depth);
		e.song = super_song(navi);
		e.map_backdrop = true;
		return e;
	}
	/* the version whose HP suits the act (docs/game/progression/) */
	e.foes[0].version = pacing_guardian_version(navi, pacing_act(depth), pacing_loop(depth),
		(biome == BIOME_NEST && !run_short_nest(depth)) || biome == BIOME_SECRET, navi_hp);
	/* (threat 4, docs/game/meta/: EX from act 2) */
	if (run.threat >= 4 && pacing_act(depth) >= 1 && e.foes[0].version < 1) e.foes[0].version = 1;
	boss_field_set(&e);
	return e;
}

Encounter make_boss_at(int depth, int biome, int navi, int version) {
	Encounter e = make_boss(depth, biome, navi);
	e.foes[0].version = version;
	boss_field_set(&e);
	return e;
}

int loot_pool_pick(int tier) {
	/* (the older net's catalogue its share of the time, of the same tier:
	 * BN6's where it has none of it) */
	int id = loot_older_share > 0 && rng_range(0, 99) < loot_older_share ? chip_pool_pick_net(tier, loot_older_net) : -1;
	return id > 0 ? id : chip_pool_pick(tier);
}

int roll_chip(int depth, int bonus_tier, char *code) {
	int p = (depth - 1) % CYCLE_LAYERS + 3 * ((depth - 1) / CYCLE_LAYERS);
	/* tiers (chip_pool.h): common and uncommon standard chips early, rarer
	 * ones and Megas deeper, a Giga now and then past the middle */
	int w[CHIP_TIERS] = { 60 - p * 3, 30, 6 + p * 2, p > 5 ? p : 0, p > 12 ? (p - 12) / 2 : 0 };
	if (w[0] < 8) w[0] = 8;
	for (int b = 0; b < bonus_tier; ++b) { w[0] /= 2; w[3] += 6; w[2] += 6; w[4] += p > 8 ? 2 : 0; }
	/* (the plan's good chips: their tiers weighed by its share in the
	 * plain finds, the green and blue data, a dealer's shelf, a request's
	 * chip; a prize keeps its odds, the rich data's, a Server's, a vault's,
	 * a purple data's: economy.h) */
	for (int t = ECON_GOOD_TIER; t < CHIP_TIERS && bonus_tier <= 1; ++t) w[t] = econ_scale(w[t], ECON_LEVER_GOOD, depth);
	int total = w[0] + w[1] + w[2] + w[3] + w[4];
	int roll = rng_range(0, total - 1), tier = 0;
	while (tier < CHIP_TIERS - 1 && roll >= w[tier]) roll -= w[tier++];
	int id = loot_pool_pick(tier);
	if (id <= 0) {
		/* without a ROM: the engine's own list */
		int pick[128], n = 0;
		if (tier > 3) tier = 3;
		for (int i = 0; i < chip_def_count; ++i)
			if (chip_defs[i].tier == tier && chip_defs[i].kind != CK_NAVI) pick[n++] = chip_defs[i].rom_id;
		if (!n) for (int i = 0; i < chip_def_count; ++i) if (chip_defs[i].tier <= 1) pick[n++] = chip_defs[i].rom_id;
		id = pick[rng_range(0, n - 1)];
	}
	ChipInfo ci;
	chip_info(id, &ci);
	*code = ci.ncodes ? ci.codes[rng_range(0, ci.ncodes - 1)] : '*';
	return id;
}

#define HP_MEMORY_CHANCE 15   /* % of the rich Mystery Data from the second act on */

/* The zenny a green (0) or blue (1) Mystery Data holds in place of a chip */
static int md_zenny(int param, int depth) {
	return param == 0 ? econ_payout(ECON_GREEN, depth, rng_range(0, 8)) : econ_payout(ECON_BLUE, depth, 0);
}

int loot_green_zenny(int depth) { return md_zenny(0, depth); }

/* A find's chip of bonus tier `bonus` (roll_chip), leaned: a share of
 * them, where the run holds a Soul, of its kind, of the tier rolled
 * (loot_souls.h); then, half the time, the chip as it rolled in one of the
 * folder's codes where it comes in one: the code leans, never the chip, as
 * a virus drops its one chip in the code busting earns. Rolling the chip
 * again for one in the folder's codes (eight times at most, until
 * docs/game/core-loop.md's Phase 2) narrowed which chips the net held: a
 * player 23 hours in found it not random enough, too many S and A codes */
static int lean_find(int depth, int bonus, char *code) {
	int id = roll_chip(depth, bonus, code);
	loot_soul_find(&id, code);
	if (run.codes[0] && rng_range(0, 1) && econ_keep(ECON_LEVER_LEAN, depth)) {
		char c = loot_folder_code(id, false);
		if (c) *code = c;
	}
	return id;
}

LootFind loot_mystery_roll(int param, int depth) {
	int roll = rng_range(0, 99);
	LootFind f = { LOOT_FIND_ZENNY, 100, '*' };
	/* (none on a trip back: the run's HPMemory lie where it goes on,
	 * docs/world/home/) */
	if (param == 2 && depth >= 4 && run.side_kind != LAYER_BACK && rng_range(0, 99) < HP_MEMORY_CHANCE) {
		f.kind = LOOT_FIND_HP_MEMORY;
		f.value = 1;
		return f;
	}
	/* (threat 6, docs/game/meta/: a chip where zenny would be) */
	bool chips_only = run.threat >= 6;
	int bonus = -1;   /* a chip's bonus tier (roll_chip), -1 for none */
	if (param == 0) {
		if (roll < 50 || (chips_only && roll < 85)) bonus = 0;
		else if (roll < 85) f.value = md_zenny(0, depth);
		else { f.kind = LOOT_FIND_BUGFRAGS; f.value = rng_range(3, 8); }
	} else if (param == 1) {
		if (roll < 60 || chips_only) bonus = 1;
		else f.value = md_zenny(1, depth);
	} else bonus = 3;
	/* (the plan's chips: a green data's chip kept by its share, else its
	 * zenny in its place; a blue one keeps its odds: economy.h) */
	if (bonus >= 0 && param == 0 && !chips_only && !econ_keep(ECON_LEVER_CHIPS, depth)) {
		bonus = -1;
		f.value = md_zenny(param, depth);
	}
	if (bonus >= 0) {
		f.kind = LOOT_FIND_CHIP;
		f.value = lean_find(depth, bonus, &f.code);
	}
	return f;
}

LootFind loot_rich_chip(int depth) {
	uint32_t was = rng_state();
	rng_seed(was ^ 0x48504D43u);
	LootFind f = { LOOT_FIND_CHIP, 0, '*' };
	f.value = lean_find(depth, 3, &f.code);
	rng_restore(was);
	return f;
}

/* (the folder's codes: run.codes, read as each layer is made) */
char loot_fit_code(int id, char code, bool always) {
	if (code == '*' || !run.codes[0]) return code;
	for (int k = 0; k < 3 && run.codes[k]; ++k)
		if (code == 'A' + run.codes[k] - 1) return code;   /* (one of them already) */
	ChipInfo ci;
	chip_info(id, &ci);
	for (int k = 0; k < 3 && run.codes[k]; ++k) {
		char c = (char)('A' + run.codes[k] - 1);
		if (memchr(ci.codes, c, (size_t)ci.ncodes)) return always || rng_range(0, 1) ? c : code;
	}
	return code;
}

char loot_folder_code(int id, bool star) {
	ChipInfo ci;
	chip_info(id, &ci);
	for (int k = 0; k < 3 && run.codes[k]; ++k) {
		char c = (char)('A' + run.codes[k] - 1);
		if (memchr(ci.codes, c, (size_t)ci.ncodes)) return c;
	}
	return star && memchr(ci.codes, '*', (size_t)ci.ncodes) ? '*' : 0;
}

static uint8_t folder_copies[CHIPS_IDS];

void loot_folder_counts(const uint16_t *folder, int n) {
	memset(folder_copies, 0, sizeof folder_copies);
	for (int i = 0; folder && i < n; ++i)
		if (folder_copies[chip_entry_id(folder[i])] < 255) ++folder_copies[chip_entry_id(folder[i])];
}

int loot_folder_copies(int id) { return id >= 0 && id < CHIPS_IDS ? folder_copies[id] : 0; }

bool loot_folder_full(int id) {
	if (id < 0 || id >= CHIPS_IDS || !folder_copies[id]) return false;
	ChipInfo ci;
	chip_info(id, &ci);
	int most = ci.mb < 20 ? 5 : ci.mb < 30 ? 4 : ci.mb < 40 ? 3 : ci.mb < 50 ? 2 : 1;
	return folder_copies[id] >= most;
}

void loot_folder_codes(const uint16_t *folder, int n, uint8_t out[3]) {
	int count[26] = { 0 };
	for (int i = 0; i < n; ++i) {
		int c = (int)chip_entry_code(folder[i]);
		if (c < 26) ++count[c];
	}
	/* (a code three chips hold: one a hand can be built on) */
	for (int k = 0; k < 3; ++k) {
		int best = -1;
		for (int c = 0; c < 26; ++c)
			if (count[c] >= 3 && (best < 0 || count[c] > count[best])) best = c;
		out[k] = (uint8_t)(best < 0 ? 0 : best + 1);
		if (best >= 0) count[best] = 0;
	}
}

int loot_guardian_zenny(int depth) {
	return econ_payout(ECON_GUARDIAN, depth, 0);
}

int chip_price(int id) {
	int t = chip_pool_tier(id);
	return t >= 0 ? econ_tier_price(t, run.depth) : econ_cycle_price(chip_def(id)->price * 100, run.depth);
}
