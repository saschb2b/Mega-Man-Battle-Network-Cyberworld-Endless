/* rom_jp.h. The tables are written by tools/rom_jp.py, which has the same
 * rules and checks both against the finished view's SHA-1. */
#include "rom_jp.h"

#include <stdlib.h>
#include <string.h>

#include "bytes.h"
#include "rom.h"
#include "thumb_reloc.h"

#define ROWS(a) (sizeof (a) / sizeof (a)[0])
#include "rom_jp_bn6.inc"
#include "rom_jp_bn4rs.inc"
#include "rom_jp_bn4bm.inc"

#define NOWHERE UINT32_MAX
enum { CART, VIEW, SIZE };

/* where a byte of the cartridge stands now */
static uint32_t view_of(const RomJp *jp, uint32_t at) {
	size_t lo = 0, hi = jp->mapped;
	while (lo < hi) {
		size_t mid = (lo + hi) / 2;
		if (jp->part[mid][CART] <= at) lo = mid + 1;
		else hi = mid;
	}
	if (!lo) return NOWHERE;
	const uint32_t *p = jp->part[lo - 1];
	return at - p[CART] < p[SIZE] ? p[VIEW] + at - p[CART] : NOWHERE;
}

/* ---- the pieces ---- */

/* the pieces by where they go */
static uint16_t *in_view(const RomJp *jp) {
	uint16_t *order = malloc(jp->parts * sizeof *order);
	for (size_t i = 0; order && i < jp->parts; ++i) {
		size_t k = i;
		for (; k && jp->part[order[k - 1]][VIEW] > jp->part[i][VIEW]; --k) order[k] = order[k - 1];
		order[k] = (uint16_t)i;
	}
	return order;
}

/* A piece waits, its bytes read first, where the ones before it are written
 * over them. The bytes that wait, into `wait` unless it is NULL. */
static bool waits(const uint32_t *p, uint32_t *written) {
	bool w = p[CART] < *written;
	if (p[VIEW] + p[SIZE] > *written) *written = p[VIEW] + p[SIZE];
	return w;
}

static uint32_t read_first(const uint8_t *d, const RomJp *jp, const uint16_t *order, uint8_t *wait) {
	uint32_t n = 0, written = 0;
	for (size_t i = 0; i < jp->parts; ++i) {
		const uint32_t *p = jp->part[order[i]];
		if (!waits(p, &written)) continue;
		if (wait) memcpy(wait + n, d + p[CART], p[SIZE]);
		n += p[SIZE];
	}
	return n;
}

static bool lay(uint8_t *d, const RomJp *jp, const uint16_t *order) {
	uint8_t *wait = malloc(read_first(d, jp, order, NULL) + 1u);
	if (!wait) return false;
	read_first(d, jp, order, wait);
	const uint8_t *next = wait;
	uint32_t written = 0, end = 0;
	for (size_t i = 0; i < jp->parts; ++i) {
		const uint32_t *p = jp->part[order[i]];
		bool w = waits(p, &written);
		memmove(d + p[VIEW], w ? next : d + p[CART], p[SIZE]);
		if (w) next += p[SIZE];
	}
	free(wait);
	/* what is between them is nobody's */
	for (size_t i = 0; i < jp->parts; ++i) {
		const uint32_t *p = jp->part[order[i]];
		if (p[VIEW] > end) memset(d + end, 0, p[VIEW] - end);
		end = p[VIEW] + p[SIZE];
	}
	memset(d + end, 0, ROM_SIZE - end);
	return true;
}

/* ---- what they aim at ---- */

static void calls(uint8_t *d, const RomJp *jp, const uint16_t *order) {
	size_t skip = 0;
	for (size_t i = 0; i < jp->parts; ++i) {
		const uint32_t *p = jp->part[order[i]];
		if (p[CART] >= jp->code_end) continue;
		for (uint32_t x = p[VIEW] + (p[CART] & 1u), last = p[VIEW] + p[SIZE]; x + 4 <= last; x += 2) {
			uint32_t to;
			if (!thumb_bl_read(d, x, p[CART] - p[VIEW], &to)) continue;
			while (skip < jp->call_skips && jp->call_skip[skip] < x) ++skip;
			bool none = skip < jp->call_skips && jp->call_skip[skip] == x;
			to = view_of(jp, to);
			if (to != NOWHERE && !none) thumb_bl_write(d, x, 0, to);
			x += 2;
		}
	}
}

/* a word as a pointer into the ROM, its top bit a sprite's or an archive's
 * mark; NOWHERE for none */
static uint32_t aimed(const RomJp *jp, uint32_t v) {
	uint32_t at = v & 0x7FFFFFu;
	if ((v & 0x7F800000u) != 0x08000000u || at < 0x100u) return NOWHERE;
	uint32_t to = view_of(jp, at);
	if (to == NOWHERE && (at & 1u) && view_of(jp, at - 1) != NOWHERE) to = view_of(jp, at - 1) + 1;   /* (Thumb) */
	return to == NOWHERE ? NOWHERE : (v & 0xFF800000u) | to;
}

/* the next of a list of steps, NOWHERE past its end */
typedef struct { const uint8_t *step, *end; uint32_t at; } Places;
static uint32_t next_place(Places *l) {
	while (l->step < l->end) {
		uint8_t s = *l->step++;
		l->at += s;
		if (s != 255) return l->at;
	}
	return NOWHERE;
}

static void pointers(uint8_t *d, const RomJp *jp, const uint16_t *order) {
	Places skips = { jp->ptr_skip, jp->ptr_skip + jp->ptr_skips, 0 }, odd = { jp->ptr_odd, jp->ptr_odd + jp->ptr_odds, 0 };
	uint32_t skip = next_place(&skips);
	for (size_t i = 0; i < jp->parts; ++i) {
		const uint32_t *p = jp->part[order[i]];
		if (p[VIEW] >= jp->ptr_end) break;
		for (uint32_t x = (p[VIEW] + 3) & ~3u; x + 4 <= p[VIEW] + p[SIZE]; x += 4) {
			uint32_t to = aimed(jp, get32(d + x));
			if (to == NOWHERE) continue;
			while (skip < x) skip = next_place(&skips);
			if (skip != x) put32(d + x, to);
		}
	}
	for (uint32_t x; (x = next_place(&odd)) != NOWHERE; ) put32(d + x, aimed(jp, get32(d + x)));
}

static void ram(uint8_t *d, const RomJp *jp) {
	Places l = { jp->ram, jp->ram + jp->rams, 0 };
	for (uint32_t x; (x = next_place(&l)) != NOWHERE; ) {
		uint32_t v = get32(d + x);
		put32(d + x, v - (v < jp->ram_edge ? jp->ram_low : jp->ram_high));
	}
}

bool rom_jp_prepare(uint8_t *data, const RomJp *jp) {
	uint16_t *order = in_view(jp);
	bool ok = order && lay(data, jp, order);
	if (ok) {
		calls(data, jp, order);
		pointers(data, jp, order);
		ram(data, jp);
		for (size_t i = 0; i < jp->halves; ++i) put16(data + jp->half[i][0], (uint16_t)jp->half[i][1]);
	}
	free(order);
	return ok;
}
