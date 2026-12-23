/* BN6's Humor and Poem, as L has them said on a layer (program_talk.h). */
#include "program_talk.h"

#include <stdlib.h>

#include "bn6_navicust.h"
#include "rom.h"

/* The commands the archives' first scripts are made of (bn6f
 * text_script_commands.inc): a check of the map's group or its number (from,
 * to, the script where it lies in between, the one where not), of the
 * game's version (Gregar's script, Falzar's) and a draw among eight scripts
 * by their weights; 0xFF where a script reads on */
enum { TS_CHECK = 0xEF, CHECK_NUMBER = 2, CHECK_GROUP = 4, CHECK_VERSION = 5, TS_JUMP = 0xF0, JUMP_DRAW = 0x47, READ_ON = 0xFF };
enum { MAP_CHECK = 6, VERSION_CHECK = 4, DRAW_OF = 8, DRAW = 2 + 2 * DRAW_OF };
#define HOPS 8   /* scripts gone through at most: the map's group, its number, the draw */

static int u16_at(const uint8_t *a, int i) { return a[i] | a[i + 1] << 8; }

/* Where script `s` begins and ends; false where the archive has none */
static bool script_at(const uint8_t *a, int n, int s, int *from, int *to) {
	int count = n >= 2 ? u16_at(a, 0) / 2 : 0;
	if (s < 0 || s >= count || 2 * count > n) return false;
	*from = u16_at(a, 2 * s);
	*to = n;
	for (int i = 0; i < count; ++i) {
		int o = u16_at(a, 2 * i);
		if (o > *from && o < *to) *to = o;
	}
	return *from >= 2 * count && *from < *to;
}

/* The script a draw at `d` gives the `turn`th time, those of no weight left out */
static int drawn(const uint8_t *d, unsigned turn) {
	int to[DRAW_OF], n = 0;
	for (int i = 0; i < DRAW_OF; ++i)
		if (d[2 + i]) to[n++] = d[2 + DRAW_OF + i];
	return n ? to[turn % (unsigned)n] : READ_ON;
}

int program_talk_pick(const uint8_t *a, int n, int group, int number, unsigned turn, const uint8_t **at) {
	int s = 0;
	for (int hop = 0; hop < HOPS; ++hop) {
		int p, end, to = READ_ON;
		if (!script_at(a, n, s, &p, &end)) return 0;
		while (to == READ_ON) {
			int left = end - p, step;
			if (left >= MAP_CHECK && a[p] == TS_CHECK && (a[p + 1] == CHECK_GROUP || a[p + 1] == CHECK_NUMBER)) {
				int v = a[p + 1] == CHECK_GROUP ? group : number;
				to = v >= a[p + 2] && v <= a[p + 3] ? a[p + 4] : a[p + 5];
				step = MAP_CHECK;
			} else if (left >= VERSION_CHECK && a[p] == TS_CHECK && a[p + 1] == CHECK_VERSION) {
				to = a[p + 2];
				step = VERSION_CHECK;
			} else if (left >= DRAW && a[p] == TS_JUMP && a[p + 1] == JUMP_DRAW) {
				to = drawn(a + p, turn);
				step = DRAW;
			} else {
				/* (the words themselves; a script of its end alone has none) */
				*at = a + p;
				return left > 1 && a[end - 1] == 0xE6 ? left : 0;
			}
			if (to == READ_ON) p += step;
		}
		s = to;
	}
	return 0;
}

bool program_talk_script(bool poem, int group, int number, unsigned turn, TextArchive *out) {
	/* (the archive as BN6's L routine names it: bit 31 set, LZ77, a word before the archive as it unpacks) */
	uint32_t ref = (poem ? BN6_L_POEM_REF : BN6_L_HUMOR_REF) - 0x08000000u;
	if (!R.data) return false;
	uint32_t src = rom_u32(ref);
	if (src >> 25 != (0x88000000u >> 25)) return false;
	src &= 0x1FFFFFFu;
	size_t len = 0;
	uint8_t *raw = lz77_decompress(R.data + src, ROM_SIZE - src, &len);
	const uint8_t *at = NULL;
	int n = raw && len > 4 ? program_talk_pick(raw + 4, (int)len - 4, group, number, turn, &at) : 0;
	ta_begin(out);
	ta_script(out);
	if (n > 0) ta_bytes(out, at, n);
	free(raw);
	return n > 0 && !out->full;
}
