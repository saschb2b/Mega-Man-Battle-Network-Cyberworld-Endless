/* The pads as they are drawn (issue #1021). A room the area draws in its
 * pads' look (the Aquarium's glass pads: its rooms of up to 16 panels, its
 * guardian's arena and its signature, nm_mark_pads) is laid out as
 * a rectangle, and the legalizer may take a cell off its side after. No
 * original map draws a pad with a notch, so the pick found no pieces round
 * one and left the floor under it: the Aquarium's arena drew its glass cut
 * in steps into the water, its frame broken off, two rows of it gone. So
 * the pad's look is drawn on the whole rectangle of floor left in it, the
 * row or column the notch is in drawn as the floor round it, whole as its
 * maps draw a pad beside a walkway. The layout stays as it was: what is
 * walked is the same, only how it is drawn changes. */
#include "netmap_pads.h"

#include <stdlib.h>
#include <string.h>

#include "netmap_parts.h"
#include "tiles.h"   /* TILES_ONE_WIDE */

/* The pads, in their own look (and where the area's platforms are pads,
 * the small platforms, the guardian's arena and the layer's signature:
 * the Aquarium's water never widens into one). */
void nm_mark_pads(int area, uint8_t pads[MAP_H][MAP_W]) {
	const NetAreaDef *na = net_area_def(area);
	int small = na ? na->pad_rooms : 0;
	bool every = na && (na->styles & TILES_ONE_WIDE);
	memset(pads, 0, sizeof(uint8_t[MAP_H][MAP_W]));
	for (int r = 0; r < layer.nrooms; ++r) {
		const Room *m = &layer.rooms[r];
		bool pad = m->kind == ROOM_PAD || every || (small && ((m->kind == ROOM_PLATFORM && m->w * m->h <= small) || r == layer.arena || r == layer.sig_room));
		/* (a pad of another size where the area's pads are cut whole from
		 * its maps, 3 x 3: a teleport's island of 4 x 4 is a platform there,
		 * and so is a small platform that is not 3 x 3; picked tile by tile
		 * in the pads' look it was a jumble of frames) */
		if (pad && na && na->pad_hues && (m->w != 3 || m->h != 3) && r != layer.arena && r != layer.sig_room) pad = false;
		if (!pad) continue;
		for (int y = m->y; y < m->y + m->h; ++y)
			for (int x = m->x; x < m->x + m->w; ++x) pads[y][x] = 1;
	}
}

/* A one-wide path inside a room's box may cross it, or end there.
 * Keep a lone projection of the square with the square. A walkway's
 * round cap would show through from under the rim. */
bool nm_branch(int x, int y) {
	static const int d4[4][2] = { { 1, 0 }, { 0, 1 }, { -1, 0 }, { 0, -1 } };
	int sides = 0;
	for (int d = 0; d < 4; ++d) {
		int nx = x + d4[d][0], ny = y + d4[d][1], kind = nm_kind(nx, ny);
		if (kind != K_FLOOR && kind != K_SOLID) continue;
		if (++sides == 2 || nm_walkway(nx, ny)) return true;
	}
	return false;
}

static uint8_t *drawn, *seen;
static size_t room;
static NetLayout cut;

static bool floor_at(const NetLayout *lay, int x, int y) { return lay->cell[y * lay->gw + x] != C_VOID; }

/* A side of box (x0, y0)-(x1, y1), 0 top, 1 bottom, 2 left, 3 right: how
 * many of its cells are floor of the pad, and whether one is not. */
static int side_floor(const NetLayout *lay, const int box[4], int s, bool *gap) {
	int n = 0;
	*gap = false;
	int len = s < 2 ? box[2] - box[0] + 1 : box[3] - box[1] + 1;
	for (int k = 0; k < len; ++k) {
		int x = s < 2 ? box[0] + k : s == 2 ? box[0] : box[2], y = s < 2 ? (s ? box[3] : box[1]) : box[1] + k;
		if (drawn[y * lay->gw + x] && floor_at(lay, x, y)) ++n;
		else *gap = true;
	}
	return n;
}

/* Whether the box holds the pad's floor whole. */
static bool whole(const NetLayout *lay, const int box[4]) {
	for (int y = box[1]; y <= box[3]; ++y)
		for (int x = box[0]; x <= box[2]; ++x)
			if (!drawn[y * lay->gw + x] || !floor_at(lay, x, y)) return false;
	return true;
}

/* The piece of pad cells from cell i (its box in `box`), marked seen;
 * `queue` holds its cells, how many. */
static int piece_from(const NetLayout *lay, int i, int *queue, int box[4]) {
	int n = 0;
	queue[n++] = i;
	seen[i] = 1;
	box[0] = box[2] = i % lay->gw;
	box[1] = box[3] = i / lay->gw;
	for (int h = 0; h < n; ++h) {
		int x = queue[h] % lay->gw, y = queue[h] / lay->gw;
		static const int d[4][2] = { { 1, 0 }, { -1, 0 }, { 0, 1 }, { 0, -1 } };
		for (int k = 0; k < 4; ++k) {
			int nx = x + d[k][0], ny = y + d[k][1], j = ny * lay->gw + nx;
			if (nx < 0 || ny < 0 || nx >= lay->gw || ny >= lay->gh || seen[j] || !drawn[j]) continue;
			seen[j] = 1;
			queue[n++] = j;
			if (nx < box[0]) box[0] = nx;
			if (nx > box[2]) box[2] = nx;
			if (ny < box[1]) box[1] = ny;
			if (ny > box[3]) box[3] = ny;
		}
	}
	return n;
}

/* One piece cut to its whole rectangle: a side with a gap in it taken off
 * at a time, the one of least floor, till the box is whole (a hole inside
 * it, no side's: left as it was). Whether it was cut. */
static bool cut_piece(const NetLayout *lay, const int *cells, int n, int box[4]) {
	bool any = false;
	while (box[2] > box[0] && box[3] > box[1] && !whole(lay, box)) {
		int best = -1, least = 0;
		for (int s = 0; s < 4; ++s) {
			bool gap;
			int f = side_floor(lay, box, s, &gap);
			if (gap && (best < 0 || f < least)) { best = s; least = f; }
		}
		if (best < 0) break;
		if (best == 0) ++box[1];
		else if (best == 1) --box[3];
		else if (best == 2) ++box[0];
		else --box[2];
		any = true;
	}
	if (!any) return false;
	for (int k = 0; k < n; ++k) {
		int x = cells[k] % lay->gw, y = cells[k] / lay->gw;
		if (x < box[0] || x > box[2] || y < box[1] || y > box[3]) drawn[cells[k]] = 0;
	}
	return true;
}

/* (where every room is drawn as a pad of a shape of its own, its cut
 * corners are the pad's: BN5's SciLab's and Oran's octagon hubs (pad_rooms
 * 64) drew their corners squared, and the End Area's pads and BN4's Town's
 * squares, every room one with the way one wide between (TILES_ONE_WIDE),
 * broke as much: up to half as many breaks again. BN4's ACDC's squares,
 * as big, are rectangles (TILES_SQUARE_PADS) and draw better cut.) */
#define HUB_ROOMS 25
const NetLayout *nm_pads_drawn(const NetLayout *lay, const NetAreaDef *na) {
	bool hubs = na && na->pad_rooms >= HUB_ROOMS && !(na->styles & TILES_SQUARE_PADS);
	if (!lay->pad || !lay->cell || !na || hubs || na->styles & TILES_ONE_WIDE) return lay;
	size_t cells = (size_t)lay->gw * lay->gh;
	if (cells > room) {
		uint8_t *d = realloc(drawn, cells), *s = realloc(seen, cells);
		if (d) drawn = d;
		if (s) seen = s;
		if (!d || !s) return lay;   /* (no memory: drawn as before) */
		room = cells;
	}
	int *queue = malloc(cells * sizeof *queue);
	if (!queue) return lay;
	memcpy(drawn, lay->pad, cells);
	memset(seen, 0, cells);
	bool any = false;
	for (size_t i = 0; i < cells; ++i) {
		if (!drawn[i] || seen[i]) continue;
		int box[4], n = piece_from(lay, (int)i, queue, box);
		any |= cut_piece(lay, queue, n, box);
	}
	free(queue);
	if (!any) return lay;
	cut = *lay;
	cut.pad = drawn;
	return &cut;
}
