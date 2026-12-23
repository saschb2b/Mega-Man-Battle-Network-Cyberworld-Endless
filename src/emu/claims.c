/* claims.h: the installers' bytes, a list of ranges by who wrote them,
 * each new range looked for among the others'. */
#include "claims.h"
#include "lean.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Ranges kept: room for this many at first, doubled whenever it is full.
 * A start with BN6, BN5 and BN4 keeps 2580 ranges of 7348 claims
 * (2026-12), where a list of 2048 kept none past it and so told no write
 * over those (MeddySoul's hook on the Souls' moved code went untold;
 * docs/engine/emulation/free-space.md, An overrun is told) */
#define CLAIMS_FIRST 1024
#define DEPTH_MAX  4      /* installers within installers (the families' within xvirus_install, the panels' within the fields') */

typedef struct {
	uint32_t at, end;      /* [at, end) */
	uint32_t max_end;      /* max(claims[0..i].end): monotone, for O(log N) lookup */
	const char *who;
} Claim;

static Claim *claims;
static int nclaims, cap, overlaps;
static const char *writer[DEPTH_MAX];
static int depth;
static bool full, quiet;

void claims_begin(const char *who) {
	if (depth < DEPTH_MAX) writer[depth] = who;
	++depth;
}

void claims_end(void) {
	if (depth > 0) --depth;
}

static const char *current(void) { return depth > 0 && depth <= DEPTH_MAX ? writer[depth - 1] : NULL; }

/* (two names, the same installer: the same string, or the same words) */
static bool same(const char *a, const char *b) { return a == b || (a && b && !strcmp(a, b)); }

/* First index whose prefix max_end >= target (all earlier ranges end before target) */
static int first_reaching(uint32_t target) {
	int lo = 0, hi = nclaims;
	while (lo < hi) {
		int mid = lo + (hi - lo) / 2;
		if (claims[mid].max_end < target) lo = mid + 1;
		else hi = mid;
	}
	return lo;
}

/* Recompute monotone prefix max_end from index `from` while it changes */
static void fix_max_end(int from) {
	uint32_t cur = from > 0 ? claims[from - 1].max_end : 0;
	for (int i = from; i < nclaims; ++i) {
		if (claims[i].end > cur) cur = claims[i].end;
		if (claims[i].max_end == cur && i > from) break;
		claims[i].max_end = cur;
	}
}

/* [at, end) claimed by `who`: another's overlapping range told; joined to
 * a range of its own it touches. claims[] stays sorted by `at` with monotone
 * prefix `max_end`, turning ~7,300 installer claims from O(N^2) to O(log N). */
static bool claim(const char *who, uint32_t at, uint32_t end) {
	bool ok = true;
	int own_idx = -1;
	for (int i = first_reaching(at); i < nclaims && claims[i].at <= end; ++i) {
		Claim *c = &claims[i];
		if (at > c->end) continue;
		bool same_who = same(c->who, who);
		if (at < c->end && c->at < end && !same_who) {
			if (!quiet)
				fprintf(stderr, "claims: %s writes %08x-%08x, where %s wrote %08x-%08x\n", who, (unsigned)at, (unsigned)(end - 1), c->who,
					(unsigned)c->at, (unsigned)(c->end - 1));
			++overlaps;
			ok = false;
		}
		if (same_who && own_idx < 0) own_idx = i;
	}
	if (own_idx >= 0) {
		Claim m = claims[own_idx];
		if (at < m.at) m.at = at;
		if (end > m.end) m.end = end;
		while (own_idx > 0 && claims[own_idx - 1].at > m.at) {
			claims[own_idx] = claims[own_idx - 1];
			--own_idx;
		}
		claims[own_idx] = m;
		fix_max_end(own_idx);
		return ok;
	}
	if (nclaims == cap) {
		int more = cap ? 2 * cap : CLAIMS_FIRST;
		Claim *c = realloc(claims, (size_t)more * sizeof *c);
		if (!c) {
			if (!full) fprintf(stderr, "claims: no memory for more than %d ranges, the rest not looked at\n", cap);
			full = true;
			return ok;
		}
		claims = c;
		cap = more;
	}
	int pos = nclaims;
	if (pos > 0 && claims[pos - 1].at > at) {
		int lo = 0, hi = nclaims;
		while (lo < hi) {
			int mid = lo + (hi - lo) / 2;
			if (claims[mid].at <= at) lo = mid + 1;
			else hi = mid;
		}
		pos = lo;
		memmove(&claims[pos + 1], &claims[pos], (size_t)(nclaims - pos) * sizeof *claims);
	}
	++nclaims;
	claims[pos] = (Claim){ at, end, end, who };
	fix_max_end(pos);
	return ok;
}

bool claims_note(uint32_t at, uint32_t len) {
	const char *who = current();
	if (!who || !len) return true;
	return LEAN_NO_CLAIMS || claim(who, at, at + len);
}

bool claims_hook(uint32_t at) {
	const char *who = current();
	at &= ~1u;
	return LEAN_NO_CLAIMS || claim(who ? who : CLAIMS_HOOKS, at, at + 2);
}

const char *claims_who(uint32_t at) {
	for (int i = first_reaching(at); i < nclaims && claims[i].at <= at; ++i)
		if (at < claims[i].end) return claims[i].who;
	return NULL;
}

int claims_overlaps(void) { return overlaps; }

void claims_report(void) {
	int writers = 0;
	for (int i = 0; i < nclaims; ++i) {
		int k = 0;
		while (k < i && !same(claims[k].who, claims[i].who)) ++k;
		writers += k == i;
	}
	fprintf(stderr, "claims: %d ranges of %d writers (the installers and the hooks), %d over another's\n", nclaims, writers, overlaps);
}

void claims_reset(void) {
	nclaims = overlaps = depth = 0;
	full = false;
}

void claims_quiet(bool on) { quiet = on; }
