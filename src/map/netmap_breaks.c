/* The breaks in a generated layer's picture, counted for the tile test
 * (breaks.c): the edges of a pad's centre are left out of the count. A round
 * stump's lit centre is pasted where its ring stood (netmap_paste.c), and the
 * edges it has against the floor are the stump's own, which no original map
 * shows there. */
#include "netmap_parts.h"
#include "netmap.h"

void nm_count_breaks(Breaks *b, const uint32_t *px, int tw, int th, int *breaks, int *nicks) {
	uint8_t *out = nm_last.breaks;
	breaks_count(b, px, tw, th, out, breaks, nicks);
	for (int ty = 0; ty < th; ++ty)
		for (int tx = 0; tx < tw; ++tx) {
			size_t i = (size_t)ty * tw + tx;
			if (!(nm_last.pasted[i] & NETMAP_PASTED_CENTRE)) continue;
			*breaks -= __builtin_popcount(out[i] & 3);
			*nicks -= __builtin_popcount(out[i] >> 2 & 3);
			out[i] = 0;
			if (tx > 0 && !(nm_last.pasted[i - 1] & NETMAP_PASTED_CENTRE)) {
				if (out[i - 1] & 1) { --*breaks; out[i - 1] &= ~1; }
				if (out[i - 1] & 4) { --*nicks; out[i - 1] &= ~4; }
			}
			if (ty > 0 && !(nm_last.pasted[i - tw] & NETMAP_PASTED_CENTRE)) {
				if (out[i - tw] & 2) { --*breaks; out[i - tw] &= ~2; }
				if (out[i - tw] & 8) { --*nicks; out[i - tw] &= ~8; }
			}
		}
}
