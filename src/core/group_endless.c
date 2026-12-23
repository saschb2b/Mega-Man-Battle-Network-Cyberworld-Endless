/* The familiar area came back with different partners. Choose between
 * native formations, even when no pair can reach the act's HP target.
 * docs/game/progression/encounter-groups.md, After Gregar. */
#include "group_endless.h"

#include "group_arc.h"
#include "run.h"

/* Carry the last Net's Undernet, then Graveyard, through the opening.
 * As soon as this act reaches further, take its own limits. HP is a
 * preference in the draw, never a reason to run out of legal partners. */
GroupLimits group_endless_limits(int depth, unsigned nets) {
	int loop = pacing_loop(depth);
	GroupLimits l = group_limits(depth, 2, nets);
	if (!loop) return l;
	int past = (loop - 1) * CYCLE_LAYERS + group_rebuild_band(depth);
	GroupLimits prior = group_limits(past, 2, nets);
	if (prior.band.hi > l.band.hi) l = prior;
	l.band.lo = 0;
	return l;
}

/* A private draw: rerolling the overworld record or continuing the run
 * must not skip an opponent or draw from the loot stream. */
static uint32_t mix(uint32_t k) {
	k ^= k >> 16;
	k *= 0x7FEB352Du;
	k ^= k >> 15;
	k *= 0x846CA68Bu;
	return k ^ (k >> 16);
}

/* One uniform sample on the first return. Each doubling of the distance
 * into Endless lets the Net compare another candidate. The same template
 * can keep drawing different opponents after even its strongest versions
 * are available. Reservoirs keep the entire list off the stack. */
typedef struct {
	const GroupFam *pool;
	uint32_t roll;
	FamilyMask last, before;
	const GroupLimits *limits;
	int fixed, version;     /* the family's pool index and optional rare version */
	int elem;               /* the element a group must hold, 0 any */
	int draws, count, repeats;
	GroupFill picks[GROUP_POOL_MAX];
} Draw;

static void consider(Draw *d, const GroupFill *g) {
	/* Prefer new faces within the card, especially over a repeat of
	 * the last fight. The signature itself can be compulsory. */
	if (d->elem && !group_fill_holds(d->pool, g, d->elem)) return;
	int repeats = 0;
	for (int i = 0; i < g->n; ++i) {
		int family = d->pool[g->fam[i]].family;
		if (family_mask_has(d->last, family)) repeats += GROUP_SIZE + 1;
		else if (family_mask_has(d->before, family)) ++repeats;
	}
	if (d->count && repeats > d->repeats) return;
	if (repeats < d->repeats) d->count = 0;
	d->repeats = repeats;
	++d->count;
	for (int k = 0; k < d->draws; ++k) {
		d->roll += 0x9E3779B9u;
		if (mix(d->roll) % (unsigned)d->count == 0) d->picks[k] = *g;
	}
}

/* All three measured in HP: how much the formation can take, what it
 * does to a standing target and what it cost the fighting autopilot. */
static int strength(const GroupFill *g) { return g->hp + g->pressure + g->cost; }

static GroupFill strongest(const Draw *d) {
	int best = 0;
	for (int k = 1; k < d->draws; ++k)
		if (strength(&d->picks[k]) > strength(&d->picks[best])) best = k;
	return d->picks[best];
}

static bool support(const Draw *d, const GroupFill *g, int i, GroupFill *out) {
	const GroupFam *a = &d->pool[g->fam[0]], *b = &d->pool[g->fam[1]], *c = &d->pool[i];
	if (c->tricks & (a->tricks | b->tricks)) return false;
	if (a->lean == b->lean && c->lean == a->lean) return false;
	if (d->fixed < 0 && (c->lean == a->lean || c->lean == b->lean) && !c->tricks) return false;
	return group_support(d->pool, d->limits, g, i, d->version, out);
}

static void partners(const GroupFill *g, void *ctx) {
	Draw *d = ctx;
	if (d->pool[g->fam[0]].tricks & d->pool[g->fam[1]].tricks) return;
	GroupFill trio;
	if (d->fixed < 0) consider(d, g);
	else if (support(d, g, d->fixed, &trio)) consider(d, &trio);
}

/* Rotate the problem across the available templates. A stride across the deck
 * on a second battle separates it from the next layer's first. A card
 * that has no legal answer with this signature gives way to the next. */
static bool any_pair(Draw *d, int n, const EndlessFight *f, int signature, GroupFill *out) {
	static const int deck[] = { GROUP_WALL, GROUP_PANEL_WAR, GROUP_CLASH, GROUP_HELD_GROUND,
		GROUP_ONE_ELEMENT, GROUP_SUMMONER, GROUP_NETS_MEET };
	/* Summoners and mixed Nets require an older Net in the pool. */
	unsigned len = (f->nets & (f->nets - 1)) ? sizeof deck / sizeof *deck : 5;
	unsigned at = mix(f->seed) + (unsigned)f->depth + (unsigned)f->index * (len / 2);
	for (unsigned i = 0; i < len; ++i) {
		int t = deck[(at + i) % len];
		group_fillings_with(d->pool, n, d->limits, t, signature, partners, d);
		if (d->count) { *out = strongest(d); return true; }
	}
	return false;
}

/* With a lure, a group of any template that holds its element before one
 * that does not. */
static bool pair(Draw *d, int n, const EndlessFight *f, int signature, GroupFill *out) {
	d->elem = f->elem;
	if (d->elem && any_pair(d, n, f, signature, out)) return true;
	d->elem = 0;
	return any_pair(d, n, f, signature, out);
}

/* Bring in a different role on the free row. A third virus that does
 * the same job as one of its partners just doubles the same demand. */
static void reinforce(Draw *d, int n, int elem, GroupFill *g) {
	d->count = 0;
	/* (a lure's element among the three, where a third brings it) */
	for (d->elem = elem; !d->count; d->elem = 0) {
		for (int i = 0; i < n; ++i) {
			GroupFill trio;
			if (support(d, g, i, &trio)) consider(d, &trio);
		}
		if (!d->elem) break;
	}
	if (d->count) *g = strongest(d);
}

bool group_endless_pick(const GroupFam *pool, int n, const EndlessFight *f, GroupFill *out) {
	if (f->depth <= CYCLE_LAYERS || n < 2 || n > GROUP_POOL_MAX || f->index < 0) return false;
	int loop = pacing_loop(f->depth), pos = (f->depth - 1) % CYCLE_LAYERS;
	if (!pos && !f->index) return false;   /* the sole reprieve */
	GroupLimits l = group_endless_limits(f->depth, f->nets);
	Draw d = { .pool = pool, .last = f->last, .before = f->before, .limits = &l, .fixed = -1, .version = -1,
		.roll = mix(f->seed ^ (uint32_t)f->depth * 0x524F4C45u ^ (uint32_t)f->index * 0x9E3779B9u) };
	for (int k = loop; k; k >>= 1) ++d.draws;
	if (f->rare) {
		/* With the rare fixed, both partners are chosen together.
		 * Compare the product of the two slot draws in one pass. */
		d.draws *= d.draws;
		if (d.draws > GROUP_POOL_MAX) d.draws = GROUP_POOL_MAX;
		for (int i = 0; i < n; ++i)
			if (pool[i].family == f->rare->family) d.fixed = i;
		d.version = f->rare->version;
		return d.fixed >= 0 && pair(&d, n, f, -1, out);
	}
	if (f->promised) *out = *f->promised;
	else if (!pair(&d, n, f, f->signature, out)) {
		/* If the signature fits no pair, put it on the spare row. */
		d.fixed = f->signature;
		return d.fixed >= 0 && d.fixed < n && pair(&d, n, f, -1, out);
	}
	/* On the first return the last layer of an act brings the third
	 * role. Then the middle layer does too. From the third rebuild it
	 * can already be there at entry. Later fights get the same test. */
	if (loop + pos % 3 >= 3 || f->index) reinforce(&d, n, f->elem, out);
	return true;
}
