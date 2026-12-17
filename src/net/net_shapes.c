/* Carving the pieces of a layer into layer.cell (see net_shapes.h). */
#include "net_shapes.h"

#include <stdlib.h>
#include <string.h>

#include "game.h"

const int dir_dx[4] = { 1, 0, -1, 0 }, dir_dy[4] = { 0, 1, 0, -1 };

static bool in_map(int x, int y) { return x >= 1 && y >= 1 && x < MAP_W - 1 && y < MAP_H - 1; }

bool win_in(int x, int y) {
	int dx = x - WIN_C, dy = y - WIN_C;
	return in_map(x, y) && abs(dx - dy) <= WIN_U && abs(dx + dy) <= WIN_V;
}

bool floor_at(int x, int y) { return in_map(x, y) && layer.cell[y][x] == C_PATH; }

void put(int x, int y) {
	if (win_in(x, y)) layer.cell[y][x] = C_PATH;
}

bool box_free(int x, int y, int w, int h, int margin) {
	for (int j = y - margin; j < y + h + margin; ++j)
		for (int i = x - margin; i < x + w + margin; ++i) {
			bool inner = i >= x && i < x + w && j >= y && j < y + h;
			if ((inner && !win_in(i, j)) || floor_at(i, j)) return false;
		}
	return true;
}

static void fill(int x, int y, int w, int h) {
	for (int j = y; j < y + h; ++j)
		for (int i = x; i < x + w; ++i) put(i, j);
}

static void clear(int x, int y) {
	if (in_map(x, y)) layer.cell[y][x] = C_VOID;
}

void carve_void(int x, int y, int w, int h) {
	for (int j = y; j < y + h; ++j)
		for (int i = x; i < x + w; ++i) clear(i, j);
}

void carve_shape(int shape, int x, int y, int w, int h) {
	switch (shape) {
	case SHAPE_OCTAGON: {
		/* corners cut: one cell, or a triangle of three on big ones */
		fill(x, y, w, h);
		int cut = w >= 6 && h >= 6 ? 2 : w >= 4 && h >= 4 ? 1 : 0;
		for (int k = 0; k < cut; ++k)
			for (int t = 0; t < cut - k; ++t) {
				clear(x + t, y + k); clear(x + w - 1 - t, y + k);
				clear(x + t, y + h - 1 - k); clear(x + w - 1 - t, y + h - 1 - k);
			}
		break;
	}
	case SHAPE_PLUS: {
		/* a cross: the middle third (at least one cell) of each side */
		int bw = w - 2 * (w / 3), bh = h - 2 * (h / 3);
		fill(x + (w - bw) / 2, y, bw, h);
		fill(x, y + (h - bh) / 2, w, bh);
		break;
	}
	case SHAPE_RAGGED:
		/* bites out of the edges and bumps beyond them, never the corners' neighbours */
		fill(x, y, w, h);
		for (int i = 2; i < w - 2; ++i) {
			if (rng_range(0, 99) < 30) clear(x + i, y);
			else if (rng_range(0, 99) < 20) put(x + i, y - 1);
			if (rng_range(0, 99) < 30) clear(x + i, y + h - 1);
			else if (rng_range(0, 99) < 20) put(x + i, y + h);
		}
		for (int j = 2; j < h - 2; ++j) {
			if (rng_range(0, 99) < 30) clear(x, y + j);
			else if (rng_range(0, 99) < 20) put(x - 1, y + j);
			if (rng_range(0, 99) < 30) clear(x + w - 1, y + j);
			else if (rng_range(0, 99) < 20) put(x + w, y + j);
		}
		break;
	case SHAPE_HOLED: {
		/* Graveyard's slabs: a line of single holes along the middle, as its
		 * maps punch them, three panels apart (the tiles draw two holes one
		 * panel apart poorly), centred and two in from the ends */
		fill(x, y, w, h);
		int len = w >= h ? w : h, span = len - 4, k = 1 + (span - 1) / 3, first = 2 + (span - 1 - 3 * (k - 1)) / 2;
		for (int i = 0; i < k; ++i)
			if (w >= h) clear(x + first + 3 * i, y + h / 2);
			else clear(x + w / 2, y + first + 3 * i);
		break;
	}
	case SHAPE_CRATER:
		/* a field around a pit, as Central Area 3's */
		fill(x, y, w, h);
		for (int j = y + 3; j < y + h - 3; ++j)
			for (int i = x + 3; i < x + w - 3; ++i) clear(i, j);
		break;
	default:
		fill(x, y, w, h);
		break;
	}
}

int add_room(int x, int y, int w, int h, int kind) {
	if (layer.nrooms >= MAX_ROOMS) return -1;
	Room *r = &layer.rooms[layer.nrooms];
	*r = (Room){ x, y, w, h, -1, -1, kind };
	/* the floor cell nearest the middle */
	int best = 1 << 30;
	for (int j = y; j < y + h; ++j)
		for (int i = x; i < x + w; ++i) {
			int d = abs(2 * i + 1 - (2 * x + w)) + abs(2 * j + 1 - (2 * y + h));
			if (floor_at(i, j) && d < best) { best = d; r->ax = i; r->ay = j; }
		}
	if (r->ax < 0) return -1;
	return layer.nrooms++;
}

bool bridge_line(int x, int y, int d, int len) {
	for (int k = 1; k <= len; ++k)
		if (!win_in(x + dir_dx[d] * k, y + dir_dy[d] * k)) return false;
	for (int k = 1; k <= len; ++k) put(x + dir_dx[d] * k, y + dir_dy[d] * k);
	return true;
}

static void raw_put(int x, int y) {
	if (in_map(x, y)) layer.cell[y][x] = C_PATH;
}

void bridge_l(int ax, int ay, int bx, int by, bool x_first) {
	int x = ax, y = ay;
	raw_put(x, y);
	while (x != bx || y != by) {
		if (x_first ? x != bx : y == by) x += x < bx ? 1 : -1;
		else y += y < by ? 1 : -1;
		raw_put(x, y);
	}
}

/* Use floor occupancy alone. A path can change colour at its join and
 * the platform can carry an emblem. Neither divides the floor. */
static bool filled_square(const uint8_t *p, int span) {
	for (int y = -1; y <= 1; ++y)
		for (int x = -1; x <= 1; ++x)
			if (!p[y * span + x]) return false;
	return true;
}

static bool centred_exits(const uint8_t *p, int span) {
	for (int i = -1; i <= 1; i += 2)
		for (int j = -1; j <= 1; j += 2)
			if (p[2 * i * span + j] || p[i * span + 2 * j]) return false;
	return true;
}

/* Count only runs the layout can use. A long street is not a short
 * spur even if the first three panels look like one. */
static int clear_run(const uint8_t *grid, int span, int x, int y, int d) {
	int across = dir_dx[d] ? span : 1;
	for (int k = 2; k <= PLATE_RUNS + 2; ++k) {
		int i = x + k * dir_dx[d], j = y + k * dir_dy[d];
		if (i < 0 || j < 0 || i >= span || j >= span) return 0;
		const uint8_t *p = grid + j * span + i;
		if (!*p || p[across] || p[-across]) return k - 2;
	}
	return 0;
}

/* A ring leaves one opening away from the axes, so a spoke can
 * still cross it. Walk each corner once. */
static bool open_ring(const uint8_t *p, int span, int r) {
	int gaps = 0;
	for (int d = 0; d < 4; ++d) {
		int a = (d + 1) % 4;
		for (int t = -r; t < r; ++t) {
			int i = r * dir_dx[d] + t * dir_dx[a], j = r * dir_dy[d] + t * dir_dy[a];
			if (!p[j * span + i] && (!t || ++gaps > 1)) return false;
		}
	}
	return gaps == 1;
}

/* Remember the spokes leading into each circuit of the deepest nest.
 * The outermost square must fit across the window. */
static void hub_rings(PlateProfile *out, const uint8_t *grid, int span, int x, int y) {
	const uint8_t *p = grid + y * span + x;
	unsigned spokes = 0;
	_Static_assert(WIN_U < 18, "one nibble per circuit in PlateProfile.spokes");
	for (int r = 3; 2 * r <= WIN_U && x >= r && y >= r && x + r < span && y + r < span; r += 2) {
		if (!open_ring(p, span, r)) break;
		unsigned mask = 0;
		for (int d = 0; d < 4; ++d)
			if (p[(r - 1) * (dir_dx[d] + span * dir_dy[d])]) mask |= 1u << d;
		if (!mask) break;
		int n = r / 2;
		spokes |= mask << (4 * (n - 1));
		if (n > out->rings) {
			out->rings = (uint8_t)n;
			out->spokes = (uint16_t)spokes;
		}
	}
}

/* A link must land on another whole square across one panel. */
static unsigned neighbours(const uint8_t *grid, int span, int x, int y) {
	unsigned mask = 0;
	for (int d = 0; d < 4; ++d) {
		int i = x + 4 * dir_dx[d], j = y + 4 * dir_dy[d];
		if (i < 2 || j < 2 || i >= span - 2 || j >= span - 2) continue;
		const uint8_t *p = grid + j * span + i;
		if (p[-2 * (dir_dx[d] + span * dir_dy[d])] && filled_square(p, span) && centred_exits(p, span))
			mask |= 1u << d;
	}
	return mask;
}

void layer_measure_plates(PlateProfile *out, const uint8_t *grid, int span) {
	*out = (PlateProfile){ 0 };
	for (int y = 2; y < span - 2; ++y)
		for (int x = 2; x < span - 2; ++x) {
			const uint8_t *p = grid + y * span + x;
			if (!*p || !filled_square(p, span)) continue;
			out->centres++;
			if (!centred_exits(p, span)) continue;
			out->plates++;
			unsigned links = neighbours(grid, span, x, y);
			if (links) ++out->linked;
			if (links & (links >> 2)) ++out->straight;
			hub_rings(out, grid, span, x, y);
			for (int d = 0; d < 4; ++d) {
				int length = clear_run(grid, span, x, y, d);
				if (length) out->runs[length - 1]++;
				int step = dir_dx[d] + dir_dy[d] * span;
				if (!p[2 * step]) out->bare++;
				else if (length == 1 && !p[3 * step]) out->docks++;
			}
		}
}

/* In source order the next panel east is one row on. A filled strip,
 * a pair of unrelated paths and a single crossing do not make a street
 * grid. Require at least two links alternating with two openings. */
int layer_street_span(const uint8_t *grid, int span) {
	int longest = 0;
	for (int x = 1; x < span - 1; ++x) {
		int length = 0;
		bool link = false;
		for (int y = 0; y < span; ++y) {
			const uint8_t *p = grid + y * span + x;
			if (!p[-1] || !p[1]) { length = 0; continue; }
			length = length && link != !!*p ? length + 1 : 1;
			link = *p != 0;
			if (length > longest) longest = length;
		}
	}
	return longest >= 5 ? longest : 0;
}

/* A whole plate with a centred path can still lose a corner when the
 * legalizer adjusts a nearby junction. Keep its nine panels and its
 * entrances together. Leave the paths beyond them free to change. */
void layer_keep_plates(uint8_t keep[MAP_H][MAP_W], uint8_t pads[MAP_H][MAP_W]) {
	for (int y = 2; y < MAP_H - 2; ++y)
		for (int x = 2; x < MAP_W - 2; ++x) {
			const uint8_t *p = &layer.cell[y][x];
			if (!*p || !filled_square(p, MAP_W) || !centred_exits(p, MAP_W)) continue;
			for (int j = -2; j <= 2; ++j)
				for (int i = -2; i <= 2; ++i) {
					if (abs(i) + abs(j) < 4) keep[y + j][x + i] = 1;
					if (abs(i) < 2 && abs(j) < 2) pads[y + j][x + i] = 1;
				}
		}
}

/* For an unused hub side, draw between a one-panel dock and open
 * space as often as the lead map did. A dock is walked on. Keep its
 * flanks and its end clear so it cannot make a shortcut. */
void hub_docks(const PlateProfile *p) {
	if (!p || !p->docks) return;
	for (int i = 0; i < layer.nrooms; ++i) {
		const Room *r = &layer.rooms[i];
		if (r->w != 3 || r->h != 3) continue;
		for (int d = 0; d < 4; ++d) {
			int x = r->ax + 2 * dir_dx[d], y = r->ay + 2 * dir_dy[d];
			if (!box_free(x + dir_dx[d], y + dir_dy[d], 1, 1, 1) || !win_in(x, y)) continue;
			if (rng_range(1, p->docks + p->bare) <= p->docks) put(x, y);
		}
	}
}

static bool spur_fits(int x, int y, int d, int len) {
	int sx = dir_dx[(d + 1) % 4], sy = dir_dy[(d + 1) % 4];   /* across */
	/* the bridge (past its first cell) and the pad, a cell clear around */
	for (int k = 2; k <= len + 4; ++k)
		for (int s = -2; s <= 2; ++s) {
			int i = x + dir_dx[d] * k + sx * s, j = y + dir_dy[d] * k + sy * s;
			bool pad = k >= len + 1 && k <= len + 3 && abs(s) <= 1;
			if (floor_at(i, j) || ((pad || s == 0) && k <= len + 3 && !win_in(i, j))) return false;
		}
	return true;
}

int pad_spur(int x, int y, int d, int len) {
	if (!spur_fits(x, y, d, len)) return -1;
	int px = x + dir_dx[d] * (len + 2), py = y + dir_dy[d] * (len + 2);   /* the pad's middle */
	bridge_line(x, y, d, len);
	carve_shape(SHAPE_RECT, px - 1, py - 1, 3, 3);
	return add_room(px - 1, py - 1, 3, 3, ROOM_PAD);
}

/* Continue straight where possible, then try the free sides of the
 * last square. Every new square spends one ordinary spur. */
int pad_string(int room, int first, int want) {
	int made = 0;
	while (made < want && layer.nrooms < MAX_ROOMS) {
		const Room *r = &layer.rooms[room];
		int next = -1;
		for (int k = 0; k < 4; ++k) {
			int d = (first + k) % 4;
			int x = r->ax + dir_dx[d], y = r->ay + dir_dy[d];
			if (floor_at(x + dir_dx[d], y + dir_dy[d])) continue;
			next = pad_spur(x, y, d, 1);
			if (next >= 0) { first = d; break; }
		}
		if (next < 0) break;
		++made;
		room = next;
	}
	return made;
}

/* A lattice plus is a 3 by 3 with four broad arms. Keep its links
 * to other nodes, narrowing the arms to their centre panels. Only
 * change it if both pads fit in line, clear of the rest of the tree. */
bool cross_string(void) {
	if (layer.nrooms + 2 > MAX_ROOMS) return false;
	for (int i = 1; i < layer.nrooms; ++i) {
		Room *r = &layer.rooms[i];
		if (r->kind != ROOM_PLATFORM || r->w != 5 || r->h != 5) continue;
		for (int d = 0; d < 2; ++d) {
			int dx = dir_dx[d], dy = dir_dy[d];
			if (!spur_fits(r->ax + dx, r->ay + dy, d, 1) ||
				!spur_fits(r->ax - dx, r->ay - dy, d + 2, 1)) continue;
			for (int a = 0; a < 4; ++a) {
				int u = dir_dx[a], v = dir_dy[a];
				for (int t = -1; t <= 1; ++t)
					if (t || !floor_at(r->ax + 3 * u, r->ay + 3 * v)) clear(r->ax + 2 * u + t * v, r->ay + 2 * v + t * u);
			}
			++r->x;
			++r->y;
			r->w = r->h = 3;
			r->kind = ROOM_PAD;
			pad_spur(r->ax + dx, r->ay + dy, d, 1);
			pad_spur(r->ax - dx, r->ay - dy, d + 2, 1);
			return true;
		}
	}
	return false;
}

void teeth(int x, int y, int d, int len, int side) {
	int s = side > 0 ? (d + 1) % 4 : (d + 3) % 4;
	for (int k = 1; k <= len; k += 2) {
		int i = x + dir_dx[d] * k + dir_dx[s], j = y + dir_dy[d] * k + dir_dy[s];
		/* only where the tooth stands alone */
		if (floor_at(i, j) || floor_at(i + dir_dx[s], j + dir_dy[s]) ||
			floor_at(i + dir_dx[d], j + dir_dy[d]) || floor_at(i - dir_dx[d], j - dir_dy[d])) continue;
		put(i, j);
	}
}

bool room_edge(int r, int d, int *ex, int *ey) {
	const Room *m = &layer.rooms[r];
	int cand[64][2], n = 0;
	for (int j = m->y; j < m->y + m->h; ++j)
		for (int i = m->x; i < m->x + m->w; ++i)
			if (floor_at(i, j) && !floor_at(i + dir_dx[d], j + dir_dy[d]) && n < 64) { cand[n][0] = i; cand[n][1] = j; ++n; }
	if (!n) return false;
	/* the middle of that side, give or take one */
	int best = -1, bd = 1 << 30;
	for (int k = 0; k < n; ++k) {
		int along = d == DIR_E || d == DIR_W ? cand[k][1] - m->ay : cand[k][0] - m->ax;
		int across = d == DIR_E ? -cand[k][0] : d == DIR_W ? cand[k][0] : d == DIR_S ? -cand[k][1] : cand[k][1];
		int score = abs(along) * 4 + across * 8;
		if (score < bd) { bd = score; best = k; }
	}
	*ex = cand[best][0];
	*ey = cand[best][1];
	return true;
}

/* ---- joining ---- */

static int16_t comp[MAP_H][MAP_W];

static int label(void) {
	memset(comp, -1, sizeof comp);
	static int16_t q[MAP_W * MAP_H];
	int n = 0;
	for (int y = 0; y < MAP_H; ++y)
		for (int x = 0; x < MAP_W; ++x) {
			if (!floor_at(x, y) || comp[y][x] >= 0) continue;
			int h = 0, t = 0;
			q[t++] = (int16_t)(y * MAP_W + x);
			comp[y][x] = (int16_t)n;
			while (h < t) {
				int c = q[h++], cx = c % MAP_W, cy = c / MAP_W;
				for (int d = 0; d < 4; ++d) {
					int nx = cx + dir_dx[d], ny = cy + dir_dy[d];
					if (!floor_at(nx, ny) || comp[ny][nx] >= 0) continue;
					comp[ny][nx] = (int16_t)n;
					q[t++] = (int16_t)(ny * MAP_W + nx);
				}
			}
			++n;
		}
	return n;
}

void connect_all(void) {
	if (!layer.nrooms) return;
	for (int guard = 0; guard < 32 && label() > 1; ++guard) {
		int main = comp[layer.rooms[0].ay][layer.rooms[0].ax];
		static int16_t mx[MAP_W * MAP_H], my[MAP_W * MAP_H];
		int nm = 0;
		for (int y = 0; y < MAP_H; ++y)
			for (int x = 0; x < MAP_W; ++x)
				if (floor_at(x, y) && comp[y][x] == main) { mx[nm] = (int16_t)x; my[nm++] = (int16_t)y; }
		/* the closest pair of cells between the main piece and any other */
		int best = 1 << 30, ax = 0, ay = 0, bx = 0, by = 0;
		for (int y = 0; y < MAP_H; ++y)
			for (int x = 0; x < MAP_W; ++x) {
				if (!floor_at(x, y) || comp[y][x] == main) continue;
				for (int k = 0; k < nm; ++k) {
					int d = abs(mx[k] - x) + abs(my[k] - y);
					if (d < best) { best = d; ax = mx[k]; ay = my[k]; bx = x; by = y; }
				}
			}
		/* bend where the corner stays in the window */
		bridge_l(ax, ay, bx, by, win_in(bx, ay));
	}
}

int dead_ends(int *xs, int *ys, int max) {
	int n = 0;
	for (int y = 0; y < MAP_H; ++y)
		for (int x = 0; x < MAP_W; ++x) {
			if (!floor_at(x, y)) continue;
			int k = 0;
			for (int d = 0; d < 4; ++d) k += floor_at(x + dir_dx[d], y + dir_dy[d]);
			if (k == 1 && n < max) { xs[n] = x; ys[n] = y; ++n; }
		}
	return n;
}

int fill_pits(void) {
	int n = 0;
	for (int y = 1; y + 1 < MAP_H; ++y)
		for (int x = 1; x + 1 < MAP_W; ++x) {
			if (layer.cell[y][x] != C_VOID || !floor_at(x + 1, y) || !floor_at(x - 1, y) || !floor_at(x, y + 1) || !floor_at(x, y - 1)) continue;
			if (floor_at(x + 1, y + 1) && floor_at(x - 1, y + 1) && floor_at(x + 1, y - 1) && floor_at(x - 1, y - 1)) continue;
			layer.cell[y][x] = C_PATH;
			++n;
		}
	return n;
}
