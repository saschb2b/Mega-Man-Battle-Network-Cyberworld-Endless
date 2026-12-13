/* Aquarium Comp repeats its shells, stars and green coral a panel apart
 * along the gaps between lanes. The ordinary scenery pass finds the
 * singles but scatters most of them round the outside of the map.
 * See docs/world/level-design/side-pieces.md, Between the water lanes. */
#include "aquarium.h"

#include <stdlib.h>

enum { SIDE = 4, LONGEST = 4, ROWS = 3, REACH = 10 };

typedef struct {
	uint16_t *tiles;
	int w, h;
} Water;

typedef struct {
	int x, y, dy, n;
} Row;

static bool drawn(const Water *m, int x, int y) {
	int i = y * m->w + x;
	return m->tiles[i] || m->tiles[m->w * m->h + i];
}

/* An empty tile all round the square on both planes. Look up and down
 * its middle for the two banks so a row doesn't drift out to open sea. */
static bool gap(const Water *m, int x, int y) {
	if (x < 1 || y < 1 || x + SIDE >= m->w || y + SIDE >= m->h) return false;
	for (int j = y - 1; j <= y + SIDE; ++j)
		for (int i = x - 1; i <= x + SIDE; ++i)
			if (drawn(m, i, j)) return false;
	int mid = x + SIDE / 2;
	bool above = false, below = false;
	for (int k = 2; k <= REACH; ++k) {
		if (y >= k && drawn(m, mid, y - k)) above = true;
		if (y + SIDE - 1 + k < m->h && drawn(m, mid, y + SIDE - 1 + k)) below = true;
	}
	return above && below;
}

/* Leave space between groups, measuring from their centres. */
static bool apart(Row r, const Row *rows, int n) {
	int x = r.x + (r.n - 1) * SIDE / 2, y = r.y + (r.n - 1) * r.dy / 2;
	for (int i = 0; i < n; ++i) {
		Row p = rows[i];
		int dx = x - (p.x + (p.n - 1) * SIDE / 2), dy = y - (p.y + (p.n - 1) * p.dy / 2);
		if (abs(dx) < 20 && abs(dy) < 12) return false;
	}
	return true;
}

/* Prefer a long row, the seed choosing between equals. Find them all
 * before writing any so one row can never serve as a bank for another. */
static Row next_row(const Water *m, const Row *rows, int n, uint32_t seed) {
	Row best = { 0 };
	uint32_t rank = 0;
	for (int y = 1; y + SIDE < m->h; ++y)
		for (int x = 1; x + SIDE < m->w; ++x) {
			if (!gap(m, x, y)) continue;
			for (int dy = -2; dy <= 2; dy += 4) {
				Row r = { x, y, dy, 1 };
				while (r.n < LONGEST && gap(m, x + r.n * SIDE, y + r.n * dy)) ++r.n;
				if (r.n < 2 || r.n < best.n || !apart(r, rows, n)) continue;
				uint32_t h = (seed ^ (uint32_t)(x + y * m->w + (dy > 0) * m->w * m->h)) * 2654435761u;
				if (r.n > best.n || h > rank) { best = r; rank = h; }
			}
		}
	return best;
}

static void stamp(const Water *m, const DecorPiece *p, Row r) {
	for (int k = 0; k < r.n; ++k)
		for (int j = 0; j < SIDE; ++j)
			for (int i = 0; i < SIDE; ++i) {
				int at = (r.y + k * r.dy + j) * m->w + r.x + k * SIDE + i;
				m->tiles[at] = p->e0[j * SIDE + i];
				m->tiles[m->w * m->h + at] = p->e1[j * SIDE + i];
			}
}

int aquarium_rows(const DecorBook *book, uint16_t *map, int tw, int th, uint32_t seed) {
	Water m = { map, tw, th };
	const DecorPiece *single[DECOR_MAX];
	int count = 0;
	for (int i = 0; i < book->n; ++i) {
		const DecorPiece *p = &book->piece[i];
		if (p->w == SIDE && p->h == SIDE) single[count++] = p;
	}
	Row rows[ROWS];
	int n = 0, placed = 0;
	while (n < ROWS && n < count) {
		rows[n] = next_row(&m, rows, n, seed);
		if (!rows[n].n) break;
		placed += rows[n++].n;
	}
	for (int i = 0; i < n; ++i)
		stamp(&m, single[(seed % (uint32_t)count + (uint32_t)i) % (uint32_t)count], rows[i]);
	return placed;
}
