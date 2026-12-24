/* Red Sun's homepages all use one sheet. A panel cut through the middle
 * of a garden, or across the rings, carries fragments into unrelated
 * rooms. Instead use the four panels meeting at each corner. Their
 * occupancy chooses one complete piece of the lip and face. Only then
 * set an inset inside a frame of unbroken floor.
 * docs/world/level-design/identity.md, BN4 maps in an act. */
#include "netmap_paste.h"

#include <stdlib.h>

#include "bn4.h"
#include "tiles_parts.h"
#include "voids.h"

enum { AQUA, PINK, LIME, AMBER, GOLD, ARROW, GRID, RING, HOMES };
typedef struct { int u, v; } Point;
typedef struct { int x, y, w, h; } Box;
typedef struct { int page, x, y; } Sample;
typedef struct {
	AreaSrc *src[HOMES];
	int page, tw, th;
	uint16_t *map;
} Home;

/* Tile position of the vertex above panel (0,0) on each map. Measured
 * from the map's own lattice, the same projection as vertex() below.
 * Keep just the tile entries we need, never expand them to pixels. */
static const Point origin[HOMES] = {
	{ 56, 29 }, { 58, 29 }, { 70, 31 }, { 54, 29 },
	{ 90, 33 }, { 72, 33 }, { 72, 34 }, { 68, 34 }
};

static Point step(Point p, int x, int y) {
	return (Point){ p.u + 4 * (x - y), p.v + 2 * (x + y) };
}

static Point vertex(const Home *h, int x, int y) {
	int wx, wy;
	netmap_world(x, y, &wx, &wy);
	return (Point){ area_px(h->tw, wx, wy) / 8, (area_py(h->th, wx, wy) - 16) / 8 };
}

static uint16_t source(const AreaSrc *a, int u, int v) {
	if (u < 0 || u >= a->tw || v < 0 || v >= a->th) return 0;
	uint16_t t = a->tile[0][v * a->tw + u];
	return t & 1023 ? t : 0;
}

static void place(const Home *h, Point p, int dx, int dy, uint16_t t, bool flip) {
	int u = p.u + (flip ? -1 - dx : dx), v = p.v + dy;
	if (u >= 0 && u < h->tw && v >= 0 && v < h->th && t)
		h->map[v * h->tw + u] = flip ? t ^ 0x400 : t;
}

/* Four, eight, four tiles. Adjacent diamonds share no entries. */
static void diamond(const Home *h, Point dest, Sample from, bool flip) {
	const AreaSrc *a = h->src[from.page];
	Point src = step(origin[from.page], from.x, from.y);
	for (int dy = 0; dy < 3; ++dy) {
		int r = dy == 1 ? 4 : 2;
		/* Keep the pool wall but take the crown of the duck below
		 * from the row that faces the same way as its body. */
		if (from.page == AMBER && from.x == 1 && from.y == -2 && dy == 2) src = step(origin[AMBER], 1, -3);
		for (int dx = -r; dx < r; ++dx) {
			/* The two flanks of Aqua's pool touch its rounded outer
			 * lip. Leave the corner of the new frame there. */
			if (from.page == AQUA && dy == 1 && ((from.x == 1 && dx == 3) || (from.y == 4 && dx == -4))) continue;
			place(h, dest, dx, dy, source(a, src.u + dx, src.v + dy), flip);
		}
	}
}

/* Bits in screen order: top, right, left, bottom. Mirror the side
 * corners. Pink's ruled sheet fits the gardens. Gold and Ring
 * use a smooth finish between their spokes. */
static const Sample corners[2][16] = {
	{
		[1] = { PINK, 0, 6 }, [2] = { PINK, -4, 5 }, [3] = { PINK, -3, 5 },
		[7] = { PINK, 0, 5 }, [8] = { PINK, -4, 2 }, [10] = { LIME, -6, -2 },
		[13] = { PINK, 0, -1 }, [14] = { PINK, -3, 2 }, [15] = { PINK, -3, 3 }
	}, {
		[1] = { RING, 4, 6 }, [2] = { GOLD, -5, 7 }, [3] = { GOLD, -4, 7 },
		[7] = { RING, -6, -4 }, [8] = { GOLD, -5, -8 }, [10] = { GOLD, -5, 6 },
		[13] = { GOLD, -4, 6 }, [14] = { GOLD, -2, 10 }, [15] = { AMBER, -2, -7 }
	}
};

static bool floor_at(int x, int y) { return nm_kind(x, y) != K_VOID; }

static void pave(const Home *h, const Sample *set) {
	Home front = *h;
	front.map += h->tw * h->th;
	for (int y = 0; y <= nm_cur->gh; ++y)
		for (int x = 0; x <= nm_cur->gw; ++x) {
			int mask = floor_at(x - 1, y - 1) + 2 * floor_at(x, y - 1) + 4 * floor_at(x - 1, y) + 8 * floor_at(x, y);
			if (!mask) continue;
			Point p = vertex(h, x, y);
			/* Opposite tips meet inside one tile. Keep the first tip
			 * visible through the clear pixels of the second. */
			if (mask == 6 || mask == 9) {
				diamond(h, p, set[mask == 6 ? 2 : 1], false);
				diamond(&front, p, set[mask == 6 ? 2 : 8], mask == 6);
				continue;
			}
			bool mirror = mask == 4 || mask == 5 || mask == 11 || mask == 12;
			if (mirror) mask ^= 6;
			if (mask == 15 && h->page == GOLD) diamond(h, p, (Sample){ GOLD, 4, -1 }, false);
			else if (mask == 15 && h->page == AMBER) diamond(h, p, (Sample){ AMBER, 0, -5 }, false);
			else diamond(h, p, set[mask], mirror);
		}
}

/* The tab protrudes one tile into the adjoining material. At a
 * mouth only these entries can be replaced without clipping a corner
 * of the room, or a branch. Offset along the original down-left run. */
static void tab(const Home *h, Point p, bool flip, bool end, bool outside) {
	Point q = step(origin[GOLD], -5, end ? 5 : 1);
	static const Point before[] = { { -2, 2 }, { -1, 2 }, { 0, 2 }, { 1, 2 }, { 0, 3 }, { 1, 3 }, { 2, 4 } };
	static const Point after[] = { { 2, 1 }, { 3, 1 }, { 5, 2 } };
	const Point *part = end ? after : before;
	int n = end ? sizeof after / sizeof *after : sizeof before / sizeof *before;
	if (end && !outside) --n;   /* the last tile belongs to the outer rim */
	for (int k = 0; k < n; ++k) {
		int dx = part[k].u, dy = part[k].v;
		place(h, p, dx, dy, source(h->src[GOLD], q.u + dx, q.v + dy), flip);
	}
}

/* Across a wider road, repeat Arrow's continuous tooth between
 * the two ends from Ring. Its join runs from white to the main
 * colour. Turn it through 180 degrees at the opposite end. The
 * tooth starts in the preceding diamond and finishes in the next. */
static void tooth(const Home *h, Point p, bool flip, bool turn) {
	Point q = step(origin[ARROW], -4, 0);
	for (int dy = turn ? -1 : 0; dy <= 2; ++dy) {
		int start = dy == -1 ? 0 : dy == 1 ? -4 : -2;
		int stop = dy == 1 || (turn && !dy) ? 4 : 2;
		for (int dx = start; dx < stop; ++dx) {
			int u = q.u + (turn ? 1 - dx : dx + 2), v = q.v + (turn ? -dy : dy - 1);
			uint16_t e = source(h->src[ARROW], u, v);
			place(h, p, dx, dy, turn ? e ^ 0xC00 : e, flip);
		}
	}
}

/* Read the run down-left on the original. Reflect the entire strip
 * for the other direction. Only the plain middle repeats. */
static void stripe(const Home *h, Point p, int n, int width, bool flip) {
	for (int i = 0; i < width; ++i) {
		Point edge = step(p, flip ? 0 : i, flip ? i : 0);
		tab(h, edge, flip, false, i + 1 == width);
		tab(h, step(edge, flip ? n : 0, flip ? 0 : n), flip, true, i + 1 == width);
	}
	for (int k = 1; k < n; ++k) {
		int row = k == 1 ? -3 : k == n - 1 ? -6 : -7;
		Point a = step(p, flip ? k : 0, flip ? 0 : k);
		diamond(h, a, (Sample){ RING, -2, row }, flip);
		diamond(h, step(a, flip ? 0 : width, flip ? width : 0), (Sample){ RING, -1, row }, flip);
		if (width == 1) continue;
		Point middle = step(a, !flip, flip);
		if (k == 1 || k == n - 1) tooth(h, middle, flip, k == 1);
		else diamond(h, middle, (Sample){ ARROW, -5, -4 }, flip);
	}
}

static int straight(int x, int y, int dx, int dy) {
	if (floor_at(x - dy, y - dx)) return 0;
	for (int width = 1; width <= 2; ++width) {
		if (!floor_at(x, y) || !floor_at(x - dx, y - dy) || !floor_at(x + dx, y + dy)) return 0;
		x += dy;
		y += dx;
		if (!floor_at(x, y)) return width;
	}
	return 0;
}

/* Gold's hanging sign includes a section of the rim above the
 * lettering. Set it on that same joint, with clear space below.
 * Never mirror the letters. */
static void welcome(const Home *h, int x, int y) {
	for (int k = 0; k < 5; ++k)
		if (floor_at(x + 2, y + k)) return;
	Point p = vertex(h, x + 1, y + 3);
	Point q = step(origin[GOLD], 2, -6);
	for (int dy = -2; dy <= 4; ++dy)
		for (int dx = -2; dx <= 7; ++dx)
			if (dx + 2 * dy >= 2 && dx + 2 * dy <= 9)
				place(h, p, dx, dy, source(h->src[GOLD], q.u + dx, q.v + dy), false);
}

static void roads(const Home *h, int dx, int dy) {
	for (int y = 0; y < nm_cur->gh; ++y)
		for (int x = 0; x < nm_cur->gw; ++x) {
			int width = straight(x, y, dx, dy);
			if (!width || straight(x - dx, y - dy, dx, dy) == width) continue;
			int n = 1;
			while (straight(x + n * dx, y + n * dy, dx, dy) == width) ++n;
			if (h->page == GOLD && dy && n >= 6) {
				stripe(h, vertex(h, x, y + 2), n - 2, width, false);
				welcome(h, x + width - 1, y);
			} else if (n >= 3) stripe(h, vertex(h, x, y), n, width, dx != 0);
		}
}

/* On the map the inset's corners and its top, bottom and side runs
 * share a phase. Repeat only the middle, so that even a short bed
 * has both end caps. Arrow's left and right ranks have one shared
 * top rail. Grid has a second row under the top of the monitors. */
static Sample garden(int page, Box b, int x, int y) {
	static const Box beds[HOMES] = {
		[AQUA] = { -4, -3, 5, 7 }, [PINK] = { -2, 0, 2, 4 }, [LIME] = { -3, -2, 1, 6 },
		[ARROW] = { -6, 1, 11, 4 }, [GRID] = { -5, -7, 7, 4 }
	};
	Box s = beds[page];
	int col = x == b.w ? s.w : x != 0;
	int row = y == b.h ? s.h : y != 0;
	/* Aqua's first row and column include the pool's highlight.
	 * Pink's third row keeps both halves of each bear facing us. */
	if (page == AQUA && x > 1 && x < b.w) col = 2;
	if (page == AQUA && y > 1 && y < b.h) row = 2;
	if (page == PINK && y && y < b.h) row = 3;
	if (page == GRID && y > 1 && y < b.h) row = 2;
	return (Sample){ page, s.x + col, s.y + row };
}

/* The soldiers stand in two ranks joined by one file across the back.
 * Use the two inside turns of that file when there is room to split. */
static Sample ranks(Box b, int x, int y) {
	int arm = (b.w + 1) / 4;
	if (!arm || b.h < 2 || !y || x < arm || x > b.w - arm) return garden(ARROW, b, x, y);
	if (x != arm && x != b.w - arm) return (Sample){ ARROW, -2, y == 1 ? 2 : 3 };
	return (Sample){ ARROW, x == arm ? -3 : 2, y == 1 ? 2 : y == b.h ? 5 : 3 };
}

/* Amber's ducks follow a stair-step diagonal to the front of the
 * pool. Keep the two end turns and the narrowing point. */
static Sample ducks(Box b, int x, int y) {
	if (y == b.h) return (Sample){ AMBER, x == b.w ? 6 : 1 + x, 4 };
	if (!x) return (Sample){ AMBER, 0, y ? -3 : -4 };
	if (x == b.w) return (Sample){ AMBER, 6, x == y + 1 ? 2 : 3 };
	if (x > y) return (Sample){ AMBER, x, y - 4 };
	if (x == y) return x == 1 ? (Sample){ AMBER, 1, -3 } : (Sample){ AMBER, 3, -1 };
	return x == 1 ? (Sample){ AMBER, 1, -2 } : (Sample){ AMBER, 5, 3 };
}

/* The unmarked, non-warp end of Pink's left spur. Mirror its free
 * half, which has no piece of path attached. Lay it over the floor
 * so that no cut-out corner of a square becomes transparent. */
static void roundel(const Home *h, Box b) {
	Point p = vertex(h, b.x, b.y);
	p.v += 2;
	const AreaSrc *a = h->src[PINK];
	for (int dy = -4; dy <= 6; ++dy)
		for (int dx = dy == 6 ? -4 : -9; dx < 0; ++dx) {
			uint16_t t = source(a, 34 + dx, 15 + dy);
			if (!t) continue;
			for (int side = 0; side < 2; ++side) {
				int u = p.u + (side ? -1 - dx : dx), v = p.v + dy;
				if (u >= 0 && u < h->tw && v >= 0 && v < h->th)
					h->map[(h->th + v) * h->tw + u] = side ? t ^ 0x400 : t;
			}
		}
}

/* Find a rectangle INSIDE a room, with at least one full panel of
 * clear floor left around the bed. Never square off a notched room. */
static Box inset(const Room *r) {
	Box best = { 0 };
	for (int y = r->y; y <= r->y + r->h - 3; ++y)
		for (int x = r->x; x <= r->x + r->w - 3; ++x) {
			int width = r->x + r->w - x;
			for (int j = y; j < r->y + r->h && width >= 3; ++j) {
				int n = 0;
				while (n < width && floor_at(x + n, j)) ++n;
				width = n;
				if (width >= 3 && j >= y + 2 && (width - 2) * (j - y - 1) > best.w * best.h)
					best = (Box){ x + 1, y + 1, width - 2, j - y - 1 };
			}
		}
	return best;
}

/* Most of these circles are terminals on the originals. Keep the
 * rich inner pattern in broad rooms even if the room is a pad. */
static bool has_ring(int page, int room, Box b) {
	bool end = !room || room == layer.exit_room;
	bool pad = layer.rooms[room].kind == ROOM_PAD;
	if (page == RING) return end || pad || room == layer.sig_room;
	if (page == GOLD || page == AQUA) return end;
	if (page == PINK) return end || (pad && b.w * b.h == 1);
	return page == AMBER && room == layer.exit_room;
}

static void bed(const Home *h, Box b) {
	if (h->page == GRID && b.h < 2) return;
	if (h->page == AQUA && b.w * b.h == 1) return;
	if (h->page == AMBER && (b.w == 1 || b.h == 1)) return;
	if (h->page == LIME) { b.x += (b.w - 1) / 2; b.w = 1; }
	if (h->page == AMBER) {
		if (b.w > b.h) b.w = b.h;
		if (b.w > 5) b.w = 5;
	}
	for (int y = 0; y <= b.h; ++y)
		for (int x = 0; x <= b.w; ++x) {
			if (h->page == AMBER && x > y + 1) continue;
			Sample s = h->page == AMBER ? ducks(b, x, y) : h->page == ARROW ? ranks(b, x, y) : garden(h->page, b, x, y);
			diamond(h, vertex(h, b.x + x, b.y + y), s, false);
		}
}

static void centres(const Home *h) {
	if (nm_cur->cell != &layer.cell[0][0]) return;
	for (int i = 0; i < layer.nrooms; ++i) {
		const Room *r = &layer.rooms[i];
		if (r->kind == ROOM_LEG) continue;
		Box b = inset(r);
		if (!b.w) continue;
		if (has_ring(h->page, i, b)) {
			b.x += (b.w - 1) / 2;
			b.y += (b.h - 1) / 2;
			roundel(h, b);
		} else if (h->page != GOLD && h->page != RING) bed(h, b);
	}
}

/* The atlas asks the same question as tilemap.c's trouble() for a
 * whole panel. Compare its right and lower neighbour after assembly.
 * The pixel test in netmap.c measures the finished picture as usual. */
static void measure(const Home *h, const TileSeams *seams) {
	const uint64_t *opaque = voids_opaque(SLOT_BN4, BN4_GROUP_HP, h->page);
	if (!opaque || !nm_last.seams) return;
	for (int i = 0; i < h->tw * h->th; ++i) {
		uint16_t e = h->map[i];
		uint64_t mask = voids_entry_px(opaque, e);
		if (mask) { ++tiles_stats.whole; ++tiles_stats.picks; }
		for (int v = 0; v < 2; ++v) {
			if (v ? i + h->tw >= h->tw * h->th : i % h->tw == h->tw - 1) continue;
			uint16_t next = h->map[i + (v ? h->tw : 1)];
			TileNeighbours n = { { SEAM_ANY, SEAM_ANY, SEAM_ANY, SEAM_ANY } };
			n.mask[2 + v] = voids_entry_px(opaque, next);
			n.look[2 + v] = n.mask[2 + v] ? next : SEAM_VOID;
			if (tiles_trouble(seams, mask ? e : SEAM_VOID, mask, NULL, &n)) nm_last.seams[i] |= 1 << v;
		}
	}
}

static bool load_page(Home *h, int page) {
	if (h->src[page]) return true;
	AreaSrc *a = malloc(sizeof *a);
	if (!a || !area_src_tiles_as(SLOT_BN4, BN4_GROUP_HP, page, a)) { free(a); return false; }
	h->src[page] = a;
	return true;
}

bool nm_homepage_floor(const Learned *L, const TileGrid *g, uint16_t *map) {
	const NetAreaDef *a = L->def;
	if (a->xrom != SLOT_BN4 || a->group != BN4_GROUP_HP || a->number >= HOMES || nm_cur->nstairs) return false;
	Home h = { .page = a->number, .tw = g->tw, .th = g->th, .map = map };
	const Sample *set = corners[h.page == RING || h.page == GOLD];
	bool ok = load_page(&h, h.page) && load_page(&h, PINK);
	if (ok) ok = load_page(&h, GOLD) && load_page(&h, RING) && load_page(&h, ARROW);
	for (int k = 1; ok && k < 16; ++k)
		if (set[k].x || set[k].y) ok = load_page(&h, set[k].page);
	if (ok) {
		pave(&h, set);
		roads(&h, 1, 0);
		roads(&h, 0, 1);
		centres(&h);
		if (tiles_measure) measure(&h, &L->seams);
	}
	for (int k = 0; k < HOMES; ++k)
		if (h.src[k]) { area_src_free(h.src[k]); free(h.src[k]); }
	return ok;
}
