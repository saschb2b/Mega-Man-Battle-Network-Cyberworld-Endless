/* duty_tab_rules.h: one walk for the scene and for the solver. */
#include "duty_tab_rules.h"

#include <string.h>

#define ON(p) (1u << (p))

enum { ALWAYS = 99 };

/* Its squares, the places it's good for and how often. Food is gone once
 * it's eaten and leaves its squares free. A flask stays, empty. */
static const struct { uint16_t shape; uint8_t good, uses; bool food; } thing_of[THINGS] = {
	[THING_LAMP]     = { 0x011, ON(PLACE_DARK) | ON(PLACE_COLD), ALWAYS, false },
	[THING_UMBRELLA] = { 0x007, ON(PLACE_WIND) | ON(PLACE_GAP), ALWAYS, false },
	[THING_CAKE]     = { 0x003, ON(PLACE_STAIRS), 1, true },
	[THING_BLANKET]  = { 0x033, ON(PLACE_COLD) | ON(PLACE_WIND), ALWAYS, false },
	[THING_TEA]      = { 0x011, ON(PLACE_COLD) | ON(PLACE_STAIRS), 1, false },
	[THING_ROPE]     = { 0x003, ON(PLACE_GAP) | ON(PLACE_STAIRS), ALWAYS, false },
	[THING_BEAR]     = { 0x031, ON(PLACE_DARK), ALWAYS, false },
	[THING_RADIO]    = { 0x003, ON(PLACE_DARK) | ON(PLACE_STAIRS), ALWAYS, false },
	[THING_YARN]     = { 0x001, 0, ALWAYS, false },
	[THING_COMIC]    = { 0x001, 0, ALWAYS, false },
	[THING_STOOL]    = { 0x031, 0, 1, true },
	[THING_GIFT]     = { 0x033, 0, ALWAYS, false },
};

uint16_t tab_shape(int thing) { return thing_of[thing].shape; }

int tab_squares(uint16_t mask) {
	int n = 0;
	for (; mask; mask &= (uint16_t)(mask - 1)) ++n;
	return n;
}

int tab_wide(int thing) {
	uint16_t s = thing_of[thing].shape, across = s | s >> PACK_W | s >> 2 * PACK_W;
	int w = 1;
	while (w < PACK_W && across >> w & 1) ++w;
	return w;
}

int tab_tall(int thing) {
	uint16_t s = thing_of[thing].shape;
	return s >> (2 * PACK_W) ? 3 : s >> PACK_W ? 2 : 1;
}

uint16_t tab_mask(int thing, int at) {
	if (at % PACK_W + tab_wide(thing) > PACK_W || at / PACK_W + tab_tall(thing) > PACK_H) return 0;
	return (uint16_t)(thing_of[thing].shape << at);
}

uint16_t tab_taken(const TabBag *b) {
	uint16_t m = 0;
	for (int i = 0; i < b->n; ++i) m |= tab_mask(b->put[i].thing, b->put[i].at);
	return m;
}

bool tab_fits(const TabDeal *d, const TabBag *b, int thing, int at) {
	uint16_t m = tab_mask(thing, at);
	return m && (m & d->room) == m && !(m & tab_taken(b));
}

/* ---- who gets on how ---- */

static bool loud(int thing) { return thing == THING_UMBRELLA || thing == THING_RADIO; }

/* A flash is lamp enough, whoever sings isn't afraid, and nobody ever
 * met the dragon. */
static bool easy(const TabDeal *d, int i) {
	int p = d->place[i];
	return p == PLACE_DRAGON || (p == PLACE_DARK && (d->navi == LOST_CAMERA || d->navi == LOST_SINGER));
}

bool tab_helps(const TabDeal *d, int thing, int i) {
	int who = d->navi, p = d->place[i];
	if (easy(d, i)) return false;
	if (thing == THING_STOOL) return who == LOST_SITTER;
	if (who == LOST_WHISPERS && loud(thing)) return false;
	if (who == LOST_CAMERA && thing == THING_UMBRELLA && p == PLACE_WIND) return false;   /* both hands on the camera */
	if (who == LOST_HEEL && thing == THING_BEAR && p == PLACE_COLD) return true;
	return thing_of[thing].good >> p & 1;
}

typedef struct { const TabDeal *d; const TabBag *b; int left[PACKED_MOST], free; TabWalk w; } Walker;

static void step(Walker *k, int what, int place, int put) {
	if (k->w.steps == WALK_MOST) return;
	int thing = put < 0 ? THINGS : k->b->put[put].thing;
	k->w.step[k->w.steps++] = (TabStep){ (uint8_t)what, (uint8_t)place, (uint8_t)thing, (uint8_t)(put < 0 ? PACKED_MOST : put) };
}

static int size_of(const Walker *k, int put) { return tab_squares(thing_of[k->b->put[put].thing].shape); }

/* What stays whole goes before food, and of the food whatever is no good
 * for anything else. */
static int pick(const Walker *k, int place, int not_this) {
	int best = -1, score = 0;
	for (int i = 0; i < k->b->n; ++i) {
		int t = k->b->put[i].thing;
		if (i == not_this || !k->left[i] || !tab_helps(k->d, t, place)) continue;
		int s = t == THING_STOOL ? 1 : k->left[i] == ALWAYS ? 9 : t == THING_CAKE ? 3 : 2;
		if (s > score) { best = i; score = s; }
	}
	return best;
}

static void used(Walker *k, int put) {
	if (k->left[put] == ALWAYS || --k->left[put]) return;
	if (thing_of[k->b->put[put].thing].food) k->free += size_of(k, put);
}

static void sit(Walker *k, int place) {
	step(k, STEP_SIT, place, -1);
	++k->w.sits;
}

/* First stop, first thing! He goes by the order it was packed in, and
 * after the last of them he starts again. */
static void stop(Walker *k, int i) {
	int put = k->b->n ? i % k->b->n : -1;
	if (put >= 0 && k->left[put] && tab_helps(k->d, k->b->put[put].thing, i)) {
		step(k, STEP_USE, i, put);
		used(k, put);
		return;
	}
	step(k, STEP_SIT, i, put);
	++k->w.sits;
}

static void place(Walker *k, int i) {
	const TabDeal *d = k->d;
	if (easy(d, i)) { step(k, STEP_FREE, i, -1); return; }
	if (d->navi == LOST_GUIDE) { stop(k, i); return; }
	int put = pick(k, i, -1), other = -1;
	if (put >= 0 && d->navi == LOST_BROTHERS && thing_of[k->b->put[put].thing].uses == 1) {
		/* a slice for one of them */
		other = pick(k, i, put);
		if (other < 0) put = -1;
	}
	if (put < 0) { sit(k, i); return; }
	step(k, STEP_USE, i, put);
	used(k, put);
	if (other >= 0) used(k, other);
}

/* He can't leave it lying there. Something else has to stay, the biggest
 * of what he's got. */
static bool swap(Walker *k, int slot) {
	int big = -1;
	for (int i = 0; i < k->b->n; ++i)
		if (k->left[i] && (big < 0 || size_of(k, i) > size_of(k, big))) big = i;
	if (big < 0) return false;
	step(k, STEP_SWAP, slot, big);
	k->left[big] = 0;
	k->free += size_of(k, big);
	return true;
}

static void shine(Walker *k, int slot) {
	if (!(k->d->glitter >> slot & 1)) return;
	if (k->free <= 0 && !(k->d->navi == LOST_ONE_MORE && swap(k, slot))) { step(k, STEP_NO_ROOM, slot, -1); return; }
	--k->free;
	++k->w.finds;
	step(k, STEP_SHINE, slot, -1);
}

static bool has(const TabBag *b, int thing) {
	for (int i = 0; i < b->n; ++i)
		if (b->put[i].thing == thing) return true;
	return false;
}

/* "Are we there yet?" Nothing to eat gets further than the first step
 * while there's nothing to do. */
static void snack(Walker *k) {
	if (k->d->navi != LOST_THERE_YET || has(k->b, THING_COMIC)) return;
	for (int i = 0; i < k->b->n; ++i) {
		if (k->left[i] != 1) continue;
		step(k, STEP_SNACK, 0, i);
		used(k, i);
	}
}

/* The guide only ever has one chance at each stop. */
int tab_patience(const TabDeal *d) { return d->navi == LOST_GUIDE ? SITS + 1 : SITS; }

TabWalk tab_walk(const TabDeal *d, const TabBag *b) {
	int most = tab_patience(d);
	Walker k = { .d = d, .b = b, .free = tab_squares(d->room) - tab_squares(tab_taken(b)) };
	for (int i = 0; i < b->n; ++i) k.left[i] = thing_of[b->put[i].thing].uses;
	bool lost = d->navi == LOST_CIRCLES && !has(b, THING_YARN);
	snack(&k);
	for (int i = 0; i < PLACES && k.w.sits < most; ++i) {
		shine(&k, i);
		place(&k, i);
		if (i == 1 && lost && k.w.sits < most) {
			step(&k, STEP_AGAIN, 1, -1);
			lost = false;
			place(&k, 0);
			if (k.w.sits < most) place(&k, 1);
		}
	}
	if (k.w.sits < most) {
		shine(&k, PLACES);
		if (d->navi == LOST_SINGER) {
			int tea = -1;
			for (int i = 0; i < b->n; ++i)
				if (b->put[i].thing == THING_TEA && k.left[i]) tea = i;
			step(&k, tea < 0 ? STEP_SIT : STEP_HOARSE, PLACES, tea);
			k.w.sits += tea < 0;
		}
	}
	k.w.home = k.w.sits < most;
	step(&k, k.w.home ? STEP_HOME : STEP_STAY, PLACES, -1);
	return k.w;
}

int tab_worry(const TabDeal *d, const TabBag *b) {
	TabWalk w = tab_walk(d, b);
	for (int i = 0; i < w.steps; ++i)
		if (w.step[i].what == STEP_SIT) return w.step[i].place;
	return PLACES;
}

/* ---- the solver ---- */

/* Where each of the shelf's things can lie in the pack, the present after
 * them. A layer's deal takes a hundred tries now and then, each with every
 * set of them, so nothing is worked out twice. */
typedef struct { int n; uint16_t mask[PACK_W * PACK_H]; uint8_t at[PACK_W * PACK_H]; } Spots;
typedef struct { const TabDeal *d; Spots spot[SHELF_MOST + 1]; } Table;

static void lay_out(const TabDeal *d, Table *t) {
	t->d = d;
	for (int i = 0; i <= d->shelves; ++i) {
		int thing = i < d->shelves ? d->shelf[i] : d->fixed.thing;
		Spots *s = &t->spot[i];
		s->n = 0;
		for (int at = 0; at < PACK_W * PACK_H && thing < THINGS; ++at) {
			uint16_t m = tab_mask(thing, at);
			if (!m || (m & d->room) != m) continue;
			s->mask[s->n] = m;
			s->at[s->n++] = (uint8_t)at;
		}
	}
}

static bool fit_from(const Table *t, unsigned set, int i, uint16_t taken, TabBag *b) {
	while (i < t->d->shelves && !(set >> i & 1)) ++i;
	if (i == t->d->shelves) return true;
	const Spots *s = &t->spot[i];
	for (int k = 0; k < s->n; ++k) {
		if (s->mask[k] & taken) continue;
		b->put[b->n++] = (TabPut){ t->d->shelf[i], s->at[k] };
		if (fit_from(t, set, i + 1, taken | s->mask[k], b)) return true;
		--b->n;
	}
	return false;
}

/* The present can be moved out of the way, but it stays. */
static bool pack_set(const Table *t, unsigned set, TabBag *b) {
	const TabDeal *d = t->d;
	bool gift = d->fixed.thing < THINGS;
	int squares = gift ? tab_squares(tab_shape(d->fixed.thing)) : 0;
	for (int i = 0; i < d->shelves; ++i)
		if (set >> i & 1) squares += tab_squares(tab_shape(d->shelf[i]));
	*b = (TabBag){ 0 };
	if (squares > tab_squares(d->room)) return false;
	if (!gift) return fit_from(t, set, 0, 0, b);
	const Spots *s = &t->spot[d->shelves];
	for (int k = 0; k < s->n; ++k) {
		b->n = 1;
		b->put[0] = (TabPut){ d->fixed.thing, s->at[k] };
		if (fit_from(t, set, 0, s->mask[k], b)) return true;
	}
	return false;
}

static bool good(const TabWalk *w) { return w->home && !w->sits && w->finds >= 2; }

/* One thing for each place, the one it makes you think of */
static const uint8_t first[PLACE_KINDS] = {
	[PLACE_DARK] = THING_LAMP, [PLACE_WIND] = THING_UMBRELLA, [PLACE_STAIRS] = THING_CAKE,
	[PLACE_GAP] = THING_ROPE, [PLACE_COLD] = THING_BLANKET
};

static unsigned obvious(const TabDeal *d, const bool *in) {
	unsigned set = 0;
	for (int i = 0; i < PLACES; ++i)
		for (int k = 0; k < d->shelves && d->place[i] < PLACE_KINDS; ++k)
			if (d->shelf[k] == first[d->place[i]] && in[set | 1u << k]) set |= 1u << k;
	return set;
}

static bool better(const TabWalk *a, const TabWalk *b) {
	if (a->home != b->home) return a->home;
	return a->sits != b->sits ? a->sits < b->sits : a->finds > b->finds;
}

/* The best that can be made of a bag. Only the guide minds the order. */
static TabWalk best_of(const TabDeal *d, TabBag *b, int from) {
	TabWalk best = tab_walk(d, b);
	if (d->navi != LOST_GUIDE || b->n > PLACES) return best;
	for (int i = from; i < b->n; ++i)
		for (int k = i + 1; k < b->n; ++k) {
			TabPut t = b->put[i];
			b->put[i] = b->put[k];
			b->put[k] = t;
			TabWalk w = best_of(d, b, i + 1);
			if (better(&w, &best)) best = w;
			b->put[k] = b->put[i];
			b->put[i] = t;
		}
	return best;
}

/* Without any one of them it already doesn't go in. */
static bool too_much(const TabDeal *d, unsigned set, const bool *in) {
	for (int i = 0; i < d->shelves; ++i)
		if (set >> i & 1 && !in[set & ~(1u << i)]) return true;
	return false;
}

TabSolved tab_solve(const TabDeal *d) {
	TabSolved s = { .best = -1 };
	TabWalk w[1 << SHELF_MOST];
	bool in[1 << SHELF_MOST];
	unsigned sets = 1u << d->shelves;
	Table t;
	TabBag b;
	lay_out(d, &t);
	for (unsigned m = 0; m < sets; ++m) {
		in[m] = !too_much(d, m, in) && pack_set(&t, m, &b);
		if (!in[m]) continue;
		++s.packs;
		w[m] = best_of(d, &b, 0);
		if (w[m].home && !w[m].sits && w[m].finds > s.best) s.best = w[m].finds;
		if (!good(&w[m])) continue;
		/* Whatever is in it for nothing isn't another way to pack. */
		bool lean = true;
		for (int i = 0; i < d->shelves && lean; ++i)
			lean = !(m >> i & 1) || !good(&w[m & ~(1u << i)]);
		if (!lean) continue;
		if (s.good == GOOD_MOST) { ++s.good; return s; }   /* (too many, however many) */
		s.good_set[s.good++] = m;
	}
	s.all = in[sets - 1];
	unsigned plain = obvious(d, in);
	s.obvious_sits = w[plain].sits;
	s.obvious_finds = w[plain].finds;
	return s;
}

bool tab_fair(const TabSolved *s) {
	return !s->all && s->good >= GOOD_LEAST && s->good <= GOOD_MOST && (s->obvious_sits || s->obvious_finds < 2);
}

/* ---- the deal ---- */

static uint32_t mix(uint32_t h) {
	h ^= h >> 16; h *= 0x7FEB352Du;
	h ^= h >> 15; h *= 0x846CA68Bu;
	return h ^ h >> 16;
}

static uint32_t draw(uint32_t *h) { return *h = mix(*h + 0x9E3779B9u); }

static void shuffle(uint8_t *v, int n, uint32_t *h) {
	for (int i = n - 1; i > 0; --i) {
		int k = (int)(draw(h) % (uint32_t)(i + 1));
		uint8_t t = v[i];
		v[i] = v[k];
		v[k] = t;
	}
}

static const uint16_t rooms[] = { 0x377, 0x777, 0x7F7, 0xFF6, 0x6FF, 0x7FF, 0xFF7 };

/* What only they can use */
static const uint8_t own[LOST_COUNT] = { [LOST_CIRCLES] = THING_YARN, [LOST_THERE_YET] = THING_COMIC, [LOST_SITTER] = THING_STOOL };

/* What each place makes you think of is on the shelf, and two things more. */
static void stock(TabDeal *d, uint32_t *h) {
	uint8_t more[] = { THING_LAMP, THING_UMBRELLA, THING_CAKE, THING_BLANKET, THING_TEA, THING_ROPE, THING_BEAR, THING_RADIO };
	enum { MORE = sizeof more };
	for (int i = 0; i < PLACES; ++i)
		if (d->place[i] < PLACE_KINDS) d->shelf[d->shelves++] = first[d->place[i]];
	shuffle(more, MORE, h);
	for (int i = 0; i < MORE && d->shelves < SHELF_STOCK; ++i)
		if (!memchr(d->shelf, more[i], d->shelves)) d->shelf[d->shelves++] = more[i];
	shuffle(d->shelf, d->shelves, h);
	if (own[d->navi]) d->shelf[d->shelves++] = own[d->navi];
}

static TabDeal make(uint32_t seed, int navi) {
	uint32_t h = mix(seed ^ (uint32_t)navi * 0x9E3779B9u);
	TabDeal d = { .navi = (uint8_t)navi, .fixed = { THINGS, 0 }, .room = 0xFFF };
	uint8_t kinds[PLACE_KINDS] = { PLACE_DARK, PLACE_WIND, PLACE_STAIRS, PLACE_GAP, PLACE_COLD }, slots[PLACES + 1] = { 0, 1, 2, 3, 4 };
	shuffle(kinds, PLACE_KINDS, &h);
	memcpy(d.place, kinds, PLACES);
	if (navi == LOST_MAP) d.place[draw(&h) % PLACES] = PLACE_DRAGON;
	stock(&d, &h);
	if (navi == LOST_LATE) d.fixed = (TabPut){ THING_GIFT, 1 };
	else d.room = rooms[draw(&h) % (sizeof rooms / sizeof *rooms)];
	shuffle(slots, PLACES + 1, &h);
	for (int i = 0; i < GLITTER; ++i) d.glitter |= (uint8_t)(1u << slots[i]);
	return d;
}

TabDeal tab_deal(uint32_t seed, int navi) {
	TabDeal d = make(seed, navi);
	for (uint32_t i = 1; i < 400; ++i) {
		TabSolved s = tab_solve(&d);
		if (tab_fair(&s)) break;
		d = make(seed + i * 0x632BE59Bu, navi);
	}
	return d;
}
