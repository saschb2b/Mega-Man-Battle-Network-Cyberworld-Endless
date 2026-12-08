/* claims.h: the installers' bytes, a list of ranges by who wrote them,
 * each new range looked for among the others'. */
#include "claims.h"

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
	uint32_t at, end;   /* [at, end) */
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

/* [at, end) claimed by `who`: another's overlapping range told; joined to
 * a range of its own it touches */
static bool claim(const char *who, uint32_t at, uint32_t end) {
	bool ok = true;
	/* (one pass: another's overlaps told, and the first range of its own it
	 * touches found, which the two passes there were found the same way;
	 * names compared only where the ranges meet. A start with BN5 and BN4
	 * compared four million names; docs/devtools/profiling.md) */
	Claim *own = NULL;
	for (int i = 0; i < nclaims; ++i) {
		Claim *c = &claims[i];
		if (at > c->end || c->at > end) continue;
		bool same_who = same(c->who, who);
		if (at < c->end && c->at < end && !same_who) {
			if (!quiet)
				fprintf(stderr, "claims: %s writes %08x-%08x, where %s wrote %08x-%08x\n", who, (unsigned)at, (unsigned)(end - 1), c->who,
					(unsigned)c->at, (unsigned)(c->end - 1));
			++overlaps;
			ok = false;
		}
		if (same_who && !own) own = c;
	}
	if (own) {
		if (at < own->at) own->at = at;
		if (end > own->end) own->end = end;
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
	claims[nclaims++] = (Claim){ at, end, who };
	return ok;
}

bool claims_note(uint32_t at, uint32_t len) {
	const char *who = current();
	if (!who || !len) return true;
	return claim(who, at, at + len);
}

bool claims_hook(uint32_t at) {
	const char *who = current();
	at &= ~1u;
	return claim(who ? who : CLAIMS_HOOKS, at, at + 2);
}

const char *claims_who(uint32_t at) {
	for (int i = 0; i < nclaims; ++i)
		if (at >= claims[i].at && at < claims[i].end) return claims[i].who;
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
