/* What a lost Navi does at a fork (duty_glide.h), and which of them stand
 * where for a round. The player watches the very walk the solver has
 * tried. */
#include "duty_glide.h"

#include <stdlib.h>
#include <string.h>

enum { NEARLY = 28, UNSURE = 16 };   /* a turn that still feels like straight on, two that feel the same */
enum { STARTS_FAR = 12 };            /* panels from home to the nearest start */

/* Straight on, or the nearest thing to it. `leave` is not to be taken. */
static int ahead(const GlideSpot *s, int in, int leave, bool *doubt) {
	int best = -1, least = 999, next = 999;
	for (int k = 0; k < s->ways; ++k) {
		if (k == in || k == leave) continue;
		int a = 2 * abs(s->turn[in][k]) - (s->turn[in][k] > 0);   /* (as much to either side: right) */
		if (a < least) { next = least; least = a; best = k; }
		else if (a < next) next = a;
	}
	*doubt = least > 2 * NEARLY || next - least < 2 * UNSURE;
	return best;
}

static int hardest(const GlideSpot *s, int in, int side) {
	int best = -1;
	for (int k = 0; k < s->ways; ++k)
		if (k != in && (best < 0 || side * s->turn[in][k] > side * s->turn[in][best])) best = k;
	return best;
}

/* The way that lies most nearly opposite to where the arrow points */
static int opposite(const GlideSpot *s, int in, int sign, bool *doubt) {
	int best = -1, least = 999, next = 999;
	for (int k = 0; k < s->ways; ++k) {
		if (k == in) continue;
		int a = k == sign ? 100 : abs(s->turn[sign][k]);
		if (a < least) { next = least; least = a; best = k; }
		else if (a < next) next = a;
	}
	*doubt = next - least < UNSURE;
	return best;
}

typedef struct { uint64_t had; int read; } Mind;   /* where he has been for something, the signs he has read */

/* Something for them at the end of a lane they can see from here */
static int glitters(const GlideMap *m, const GlidePuzzle *p, int at, int in, uint64_t had) {
	const GlideSpot *s = &m->spot[at];
	for (int k = 0; p->habit == SHINY && k < s->ways; ++k)
		if (k != in && (p->shiny & ~had) >> glide_to(m, s->way[k]) & 1) return k;
	return -1;
}

static int choose(const GlideMap *m, const GlidePuzzle *p, int at, int in, Mind *mind, bool *doubt, uint8_t *then) {
	const GlideSpot *s = &m->spot[at];
	int sign = p->sign[at], shiny = glitters(m, p, at, in, mind->had), own;
	*doubt = false;
	if (shiny >= 0) { *then = FOUND_IT; return shiny; }
	if (p->habit == ALWAYS_RIGHT || p->habit == ALWAYS_LEFT) own = hardest(s, in, p->habit == ALWAYS_RIGHT ? 1 : -1);
	else own = ahead(s, in, -1, doubt);
	*then = p->habit == TOUR ? LOST_ONE : NO_SIGN;
	if (sign < 0) return own;
	*then = PASSED_SIGN;
	if (p->habit == EVERY_SECOND && ++mind->read % 2) return own;
	if (p->habit == SLEEPY && abs(s->turn[in][own]) < NEARLY) return own;
	*then = TOOK_WRONG;
	if (p->habit == UPSIDE_DOWN) return opposite(s, in, sign, doubt);
	if (p->habit == CONTRARY) return sign == own ? ahead(s, in, sign, doubt) : own;
	*doubt = false;
	*then = sign == in ? PASSED_SIGN : TOOK_SIGN;
	return sign == in ? own : sign;   /* (nobody turns back for a sign) */
}

/* The end of a lane with nothing beyond: whether they turn back there */
static bool worth_it(const GlidePuzzle *p, int at, Mind *mind) {
	uint64_t bit = (uint64_t)1 << at;
	if (!(p->shiny & bit) || mind->had & bit) return false;
	mind->had |= bit;
	return true;
}

static bool done(GlideRoute *r, int end, int then) {
	r->end = end;
	r->then[r->n - 1] = (uint8_t)then;
	return true;
}

static bool home_now(const GlidePuzzle *p, GlideRoute *r, const Mind *mind) {
	bool short_of = r->lost || (p->habit == DELIVERY && !mind->had);
	return done(r, short_of ? NOT_ALL : GOT_HOME, ARRIVED);
}

void glide_walk(const GlideMap *m, const GlidePuzzle *p, GlideRoute *r) {
	static struct { int way; Mind mind; } been[GLIDE_STEPS];
	Mind mind = { 0 };
	int way = m->spot[p->start].way[0], panels = 0;
	memset(r, 0, sizeof *r);
	while (r->n < GLIDE_STEPS) {
		for (int k = 0; k < r->n; ++k)
			if (been[k].way == way && been[k].mind.had == mind.had && (been[k].mind.read ^ mind.read) % 2 == 0) {
				done(r, IN_CIRCLES, BEEN_HERE);
				return;
			}
		been[r->n].way = way;
		been[r->n].mind = mind;
		r->way[r->n++] = (uint8_t)way;
		panels += glide_len(m, way);
		int at = glide_to(m, way), in = 0;
		const GlideSpot *s = &m->spot[at];
		if (p->habit == TIRED && panels > p->far && done(r, SAT_DOWN, SITS)) return;
		if (at == m->home && home_now(p, r, &mind)) return;
		if (s->ways == 1) {
			if (!worth_it(p, at, &mind)) { done(r, DEAD_END, BUMPED); return; }
			r->then[r->n - 1] = FOUND_IT;
			way ^= 1;
			continue;
		}
		while (s->way[in] != (way ^ 1)) ++in;
		bool doubt;
		int k = choose(m, p, at, in, &mind, &doubt, &r->then[r->n - 1]);
		r->lost += r->then[r->n - 1] == LOST_ONE;
		r->doubt += doubt;
		way = s->way[k];
	}
	done(r, IN_CIRCLES, BEEN_HERE);
}

/* ---- what there is to solve ---- */

/* A sign that helps stands where they come by with the ones already up. */
static bool helped(const GlideMap *m, GlidePuzzle *p, int left, int *first, int *point) {
	GlideRoute r;
	glide_walk(m, p, &r);
	if (r.end == GOT_HOME) return true;
	uint64_t tried = 0;
	for (int k = 0; left && k < r.n; ++k) {
		int at = glide_to(m, r.way[k]);
		if (m->spot[at].ways < 3 || p->sign[at] >= 0 || at == m->home || tried >> at & 1) continue;
		tried |= (uint64_t)1 << at;
		for (int w = 0; w < m->spot[at].ways; ++w) {
			p->sign[at] = (int8_t)w;
			bool home = helped(m, p, left - 1, NULL, NULL);
			p->sign[at] = -1;
			if (home && first) { *first = at; *point = w; }
			if (home) return true;
		}
	}
	return false;
}

int glide_least(const GlideMap *m, GlidePuzzle *p, int most, int *at, int *way) {
	int n = 0;
	while (n <= most && !helped(m, p, n, at, way)) ++n;
	return n;
}

int glide_far(const GlideMap *m, int spot, int *way) {
	int far[GLIDE_SPOTS];
	for (int i = 0; i < m->spots; ++i) far[i] = i == m->home ? 0 : 9999;
	for (bool more = true; more;) {
		more = false;
		for (int w = 0; w < 2 * m->lanes; ++w) {
			int d = far[glide_to(m, w)] + glide_len(m, w), a = glide_from(m, w);
			if (d < far[a]) { far[a] = d; more = true; }
		}
	}
	const GlideSpot *s = &m->spot[spot];
	for (int k = 0; way && k < s->ways; ++k)
		if (far[glide_to(m, s->way[k])] + glide_len(m, s->way[k]) == far[spot]) *way = k;
	return far[spot];
}

/* The first thing anybody tries: signs on the first forks, all pointing home */
static bool too_plain(const GlideMap *m, GlidePuzzle *p, int signs) {
	GlideRoute r;
	int at = p->start, up[GLIDE_SIGNS], n = 0;
	for (int k = 0; k < GLIDE_STEPS && at != m->home && n < signs; ++k) {
		int way = 0;
		glide_far(m, at, &way);
		if (m->spot[at].ways > 2) {
			up[n++] = at;
			p->sign[at] = (int8_t)way;
		}
		at = glide_to(m, m->spot[at].way[way]);
	}
	glide_walk(m, p, &r);
	while (n--) p->sign[up[n]] = -1;
	return r.end == GOT_HOME;
}

static uint32_t mix(uint32_t h, uint32_t v) {
	h = (h ^ v) * 0x9E3779B1u;
	return h ^ h >> 15;
}

/* How good a round it makes, 0 none */
static int judge(const GlideMap *m, GlidePuzzle *p, int *signs) {
	GlideRoute bare, r;
	glide_walk(m, p, &bare);
	if (bare.end == GOT_HOME) return 0;
	int at = 0, way = 0, least = glide_least(m, p, GLIDE_SIGNS - 1, &at, &way), forks = 0, panels = 0;
	if (least > GLIDE_SIGNS - 1) least = glide_least(m, p, GLIDE_SIGNS, &at, &way);
	if (least > GLIDE_SIGNS) return 0;
	p->sign[at] = (int8_t)way;
	glide_walk(m, p, &r);
	p->sign[at] = -1;
	for (int k = 0; k < r.n; ++k) {
		forks += m->spot[glide_to(m, r.way[k])].ways > 2;
		panels += glide_len(m, r.way[k]);
	}
	*signs = least;
	return 100 + (least == 2 ? 60 : least == 3 ? 40 : 0) + (too_plain(m, p, least) ? 0 : 50) + 8 * (forks < 5 ? forks : 5)
		- 6 * (bare.doubt + r.doubt) - (panels > 60 ? panels - 60 : 0) - (panels < 16 ? 40 : 0)
		- (glide_len(m, m->spot[p->start].way[0]) < 5 ? 30 : 0);
}

/* Dead ends for them on the way, or the address of a parcel */
static void hide(const GlideMap *m, GlidePuzzle *p, uint32_t h, int nth) {
	int end[GLIDE_SPOTS], n = 0;
	p->shiny = 0;
	for (int i = 0; i < m->spots; ++i)
		if (m->spot[i].ways == 1 && i != p->start && i != m->home) end[n++] = i;
	int most = p->habit == DELIVERY ? 1 : p->habit == SHINY ? 2 : 0;
	for (int k = 0; k < most && k < n; ++k) p->shiny |= (uint64_t)1 << end[(h + (uint32_t)(nth + k * (1 + nth % 2))) % (uint32_t)n];
}

int glide_deal(const GlideMap *m, GlidePuzzle *p, int habit, uint32_t seed, int *signs) {
	int most = 0, best = 0;
	for (int s = 0; s < m->spots; ++s) {
		int far = glide_far(m, s, NULL);
		if (m->spot[s].ways != 1 || s == m->home || far < STARTS_FAR) continue;
		for (int nth = 0; nth < (habit == SHINY || habit == DELIVERY ? 3 : 1); ++nth) {
			GlidePuzzle q = { .start = s, .habit = habit, .far = far + far / 5 };
			memset(q.sign, -1, sizeof q.sign);
			hide(m, &q, mix(seed, 77), nth);
			int n = 0, worth = judge(m, &q, &n), liked = worth + (int)(mix(seed, (uint32_t)(s * 8 + nth)) % 24);
			if (!worth || liked <= most) continue;
			most = liked;
			best = worth;
			*p = q;
			*signs = n;
		}
	}
	return best;
}
