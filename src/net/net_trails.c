/* The trail layout: a path two or three panels wide winding down the window
 * (net_layouts.c's layout_build picks it). */
#include "net_layouts_parts.h"

#include <stddef.h>

#include "game.h"
#include "net_shapes.h"
#include "net_signature.h"
#include "run.h"

/* The trail swelling into its signature: the box from (x, y), where the last
 * leg (`last`: x, y, w, h) ends in its corner, in the window and clear of
 * all but that leg and a panel round it; its side in *s. */
static bool trail_heart(int sig, int biome, int size, int x, int y, const int last[4], int *s) {
	int sh;
	sig_box(sig, biome, size, s, &sh);
	if (!win_in(x, y) || !win_in(x + *s - 1, y) || !win_in(x, y + *s - 1) || !win_in(x + *s - 1, y + *s - 1)) return false;
	for (int j = y - 1; j <= y + *s; ++j)
		for (int i = x - 1; i <= x + *s; ++i)
			if (floor_at(i, j) && !(i >= last[0] - 1 && i <= last[0] + last[2] && j >= last[1] - 1 && j <= last[1] + last[3])) return false;
	return sig_carve(sig, biome, x, y, *s, *s) >= 0;
}

/* A trail's leg from (x, y), along x or y: two or three panels wide, steered
 * back towards the middle (a leg along x carries the path right across the
 * screen, one along y left: or the window's edge cut the legs to stubs),
 * short of the window's edge, a bulge a panel wider on its outer side now
 * and then; its box into leg[4] (x, y, w, h), its length (2 or less: none
 * laid). */
static int trail_leg(int x, int y, bool along_x, int leg[4]) {
	int drift = (x - y) * (along_x ? 1 : -1), len = drift > 3 ? rng_range(4, 5) : drift < -3 ? rng_range(7, 8) : rng_range(5, 8);
	int wide = rng_range(2, 3);
	int bw = along_x ? len : wide, bh = along_x ? wide : len;
	while (len > 2 && !(win_in(x, y) && win_in(x + bw - 1, y) && win_in(x, y + bh - 1) && win_in(x + bw - 1, y + bh - 1))) {
		--len;
		bw = along_x ? len : wide; bh = along_x ? wide : len;
	}
	if (len <= 2) return len;
	for (int j = y; j < y + bh; ++j)
		for (int i = x; i < x + bw; ++i) put(i, j);
	if (len >= 5 && rng_range(0, 2) == 0) {
		int t0 = rng_range(1, len - 3);
		for (int t = t0; t < t0 + 2; ++t) {
			int bx = along_x ? x + t : x - 1, by = along_x ? y - 1 : y + t;
			if (win_in(bx, by)) put(bx, by);
		}
	}
	leg[0] = x; leg[1] = y; leg[2] = bw; leg[3] = bh;
	return len;
}

/* After Central Area 1: a path two or three panels wide winding down the
 * window in legs along x and y by turns (the screen's two diagonals), a
 * bulge a panel wider here and there, and pads hung off its sides on short
 * catwalks. Two or three legs in, it swells into the signature, entered at
 * one corner and left from the one across. */
void layout_trail(int biome, int size, int sig) {
	int x = WIN_C - 10 + rng_range(-1, 1), y = WIN_C - 10 + rng_range(-1, 1);
	int sig_leg = sig ? 2 + rng_range(0, 1) : -1, last[4] = { x, y, 0, 0 }, s;
	bool along_x = rng_range(0, 1);
	for (int l = 0; l < 7 + size; ++l) {
		if (l == sig_leg && l + 3 < 7 + size && trail_heart(sig, biome, size, x, y, last, &s)) {
			/* (on from the corner across, along the other way) */
			if (along_x) { x += s - 2; y += s - 3; } else { y += s - 2; x += s - 3; }
			along_x = !along_x;
			continue;
		}
		if (l == sig_leg) ++sig_leg;
		int len = trail_leg(x, y, along_x, last);
		if (len <= 2) break;
		/* (a room of every second leg: the legs overlap at their turns) */
		if (!(l & 1)) add_room(last[0], last[1], last[2], last[3], ROOM_LEG);
		/* the next leg turns at this one's end, overlapping its corner */
		if (along_x) x += len - 2; else y += len - 2;
		along_x = !along_x;
	}
	spurs(3 + size, 1, 2, NULL);
	stubs(2, false);
}
