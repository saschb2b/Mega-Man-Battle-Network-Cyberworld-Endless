/* The pixel test of a tile (tiles.c): the floor its pixels lie on and look
 * at, and so which of them must be drawn there and which must not.
 *
 * A tile looks at some ten panels, and the tiles of a map lie among theirs
 * in sixteen ways alone. So a tile asks after each panel once, not after
 * each of a thousand pixels, and what its test comes to is kept by what
 * those panels are: a map of ten thousand tiles has a few hundred tests.
 * Asking pixel by pixel was half of the time an area's maps take to learn,
 * ten seconds on a PSP (docs/devtools/profiling.md). */
#include <limits.h>
#include <stdlib.h>
#include <string.h>

#include "tiles_parts.h"

#define IN    2    /* pixels inside the floor's edge that must be drawn */
/* (OUT, the pixels beyond it that may be: tiles_parts.h) */
#define DEEP  10   /* pixels inside the floor's edge where it must look plain */
#define FACE_SOLID 12   /* pixels of a side face that must be drawn */
#define FACE_SIDE 1     /* pixels beside a side face a tile may draw */
#define NO_FLOOR (INT_MAX / 2)
#define WIN (8 + 2 * OUT)   /* the columns a tile's pixels look at */

/* ---- the floor round a tile ---- */

#define ROUND 4   /* panels to each side of the tile's own that are kept: some 100 pixels up and down */
#define ROUND_W (2 * ROUND + 1)

typedef struct {
	TileFloor floor;
	const void *ctx;
	int A, B, a, b;   /* the tile's panel, and where its first pixel lies from that panel's corner, a panel being 128 */
	int8_t of[ROUND_W * ROUND_W];   /* the panels' floors (-1: not asked yet) */
} Round;

static void round_open(Round *r, const TileGrid *g, int tx, int ty, TileFloor floor, const void *ctx) {
	int phase;
	r->floor = floor;
	r->ctx = ctx;
	tile_class(g, tx, ty, &phase, &r->A, &r->B);
	tl_pixel_place(g, tx * 8, ty * 8, &r->a, &r->b);
	r->a -= 128 * r->A;
	r->b -= 128 * r->B;
	memset(r->of, -1, sizeof r->of);
}

/* The floor under the tile's pixel (x, y), those round it too: 0 none, else
 * its material */
static inline int round_at(Round *r, int x, int y) {
	int da = tl_floor_shift(r->a + 2 * x - 4 * y, 7), db = tl_floor_shift(r->b + 2 * x + 4 * y, 7);
	unsigned i = (unsigned)(da + ROUND), j = (unsigned)(db + ROUND);
	if (i >= ROUND_W || j >= ROUND_W) return TILE_MATERIAL(r->floor(r->A + da, r->B + db, r->ctx));
	int8_t *m = &r->of[j * ROUND_W + i];
	if (*m < 0) *m = (int8_t)TILE_MATERIAL(r->floor(r->A + da, r->B + db, r->ctx));
	return *m;
}

uint64_t tl_above_floor(const TileGrid *g, int tx, int ty, TileFloor floor, const void *ctx, int band) {
	Round r;
	round_open(&r, g, tx, ty, floor, ctx);
	uint32_t half[2] = { 0, 0 };
	for (int x = 0; x < 8; ++x)
		for (int y = 7 + band, next = NO_FLOOR; y > 0; --y) {   /* (the nearest floor from row y down) */
			if (round_at(&r, x, y)) next = y;
			if (y <= 8 && next <= y - 1 + band) half[(y - 1) / 4] |= 1u << ((y - 1) % 4 * 8 + x);
		}
	return (uint64_t)half[1] << 32 | half[0];
}

bool tiles_in_front(const TileGrid *g, int tx, int ty, TileFloor fa, const void *ca, TileFloor fb, const void *cb) {
	/* votes: pixels on one floor's top within a side face's height under
	 * the other's */
	int va = 0, vb = 0;
	Round a, b;
	round_open(&a, g, tx, ty, fa, ca);
	round_open(&b, g, tx, ty, fb, cb);
	for (int y = 0; y < 8; ++y)
		for (int x = 0; x < 8; ++x) {
			bool ta = round_at(&a, x, y) != 0, tb = round_at(&b, x, y) != 0;
			if (ta == tb) continue;
			Round *other = ta ? &b : &a;
			for (int k = 1; k <= g->face; ++k)
				if (round_at(other, x, y - k)) { ++*(ta ? &va : &vb); break; }
			/* (and one floor's top just behind the other's upper edge lies
			 * behind the wall that may stand on it) */
			for (int k = 1; k <= g->wall; ++k)
				if (round_at(other, x, y + k)) { ++*(ta ? &vb : &va); break; }
		}
	if (va != vb) return va > vb;
	/* only faces meet here: the floor lower on screen in front (panel
	 * (A + k % 3 - 1, B + k / 3 - 1) lies k / 3 - k % 3 rows further down) */
	int phase, A, B, sa = 0, na = 0, sb = 0, nb = 0;
	tile_class(g, tx, ty, &phase, &A, &B);
	for (int k = 0; k < 9; ++k) {
		int down = k / 3 - k % 3;
		if (TILE_MATERIAL(fa(A + k % 3 - 1, B + k / 3 - 1, ca))) { sa += down; ++na; }
		if (TILE_MATERIAL(fb(A + k % 3 - 1, B + k / 3 - 1, cb))) { sb += down; ++nb; }
	}
	return sa * nb >= sb * na;
}

/* ---- the panels a tile looks at ---- */

/* The panels a tile at one phase looks at, by how far up its pixels must
 * look to see each (0: those its own rows see). */
#define VIEW_PANELS 24
#define VIEW_UP 80   /* (as far up as a tile ever looks: the tallest face measured and its legs) */
typedef struct TileView { uint8_t n; struct { int8_t a, b; uint8_t up; } panel[VIEW_PANELS]; } View;

static void view_add(View *v, const Round *r, int x, int y, int up) {
	int da = tl_floor_shift(r->a + 2 * x - 4 * y, 7), db = tl_floor_shift(r->b + 2 * x + 4 * y, 7);
	for (int k = 0; k < v->n; ++k) if (v->panel[k].a == da && v->panel[k].b == db) return;
	if (v->n >= VIEW_PANELS) { v->n = UINT8_MAX; return; }   /* (more than a test is kept by) */
	v->panel[v->n].a = (int8_t)da;
	v->panel[v->n].b = (int8_t)db;
	v->panel[v->n++].up = (uint8_t)up;
}

/* (what look_make asks after, and no less: a panel left out here would be
 * one two tiles differ in unseen) */
static void view_make(View *v, const TileGrid *g, int tx, int ty) {
	Round r;
	round_open(&r, g, tx, ty, NULL, NULL);
	v->n = 0;
	for (int y = 0; y < 8 && v->n <= VIEW_PANELS; ++y)
		for (int x = 0; x < 8 && v->n <= VIEW_PANELS; ++x) {
			static const int8_t looks[][2] = { { 0, 0 }, { -DEEP, 0 }, { DEEP, 0 }, { 0, -DEEP / 2 }, { 0, DEEP / 2 }, { -OUT, 0 }, { OUT, 0 }, { 0, -IN / 2 }, { 0, OUT / 2 },
				{ 0, 3 }, { 9, -4 }, { -9, -4 } };   /* (the last three the Undernet's alone) */
			for (size_t k = 0; k < sizeof looks / sizeof *looks - (g->undernet ? 0 : 3) && v->n <= VIEW_PANELS; ++k) view_add(v, &r, x + looks[k][0], y + looks[k][1], 0);
		}
	for (int up = 1; up <= VIEW_UP; ++up)
		for (int x = -OUT; x < 8 + OUT && v->n <= VIEW_PANELS; ++x) view_add(v, &r, x, -up, up);
}

/* How a map's floor lies among its tiles, with the views of its phases, each
 * made as it is first asked for: an area's maps draw theirs a pixel or two
 * apart, and a tile's test is the same on all that draw it alike. */
typedef struct { int lie, dv; bool undernet; uint64_t have; View view[64]; } Lattice;
#define LATTICES 4   /* (told apart in a test's `id`) */
/* A tile's test, by the panels of its view: two bits each, from the lowest,
 * then the material whose middle is asked, the phase and the lattice. */
typedef struct { uint64_t panels, must, never, deep; int16_t face, hang, side; } Kept;
#define KEPT (LEAN_SMALL_TABLES ? 1 << 11 : 1 << 12)
#define KEPT_USED (1ull << 63)
typedef struct { Kept slot[KEPT]; Lattice lattice[LATTICES]; } Tests;
static struct {
	Tests *kept;
	int lattices, at;   /* how many of them it holds, and the one asked last */
	int begun;          /* how many tiles_keep_begin are open */
} look;

static bool lies_so(const Lattice *l, int lie, const TileGrid *g) { return l->lie == lie && l->dv == g->dv && l->undernet == g->undernet; }

/* Grid g's lattice: a new one where none lies so (past the last, all that
 * is kept is forgotten). */
static Lattice *lattice_of(const TileGrid *g) {
	int lie = tl_lie(g);
	if (look.at < look.lattices && lies_so(&look.kept->lattice[look.at], lie, g)) return &look.kept->lattice[look.at];
	for (look.at = 0; look.at < look.lattices; ++look.at)
		if (lies_so(&look.kept->lattice[look.at], lie, g)) return &look.kept->lattice[look.at];
	if (look.lattices == LATTICES) {
		memset(look.kept->slot, 0, sizeof look.kept->slot);
		look.lattices = look.at = 0;
	}
	Lattice *l = &look.kept->lattice[look.lattices++];
	l->lie = lie;
	l->dv = g->dv;
	l->undernet = g->undernet;
	l->have = 0;
	return l;
}

/* The view of tile (tx, ty), or NULL where its test is not kept. */
static const View *view_of(const TileGrid *g, int tx, int ty, int phase) {
	if (!look.kept) return NULL;
	Lattice *l = lattice_of(g);
	View *v = &l->view[phase];
	if (!(l->have >> phase & 1)) {
		l->have |= 1ull << phase;
		view_make(v, g, tx, ty);
	}
	return v->n <= VIEW_PANELS ? v : NULL;
}

void tiles_keep_begin(bool picking) {
	if (picking) tl_best_begin();
	if (look.begun++) return;
	look.kept = calloc(1, sizeof *look.kept);   /* (none: each tile tested afresh) */
	look.lattices = look.at = 0;
}

void tiles_keep_books(const TileBook *books, int nbooks, const TileGrid *g) { tl_best_books(books, nbooks, g); }

void tiles_keep_end(void) {
	tl_best_end();
	if (--look.begun) return;
	free(look.kept);
	look.kept = NULL;
}

/* ---- the test ---- */

/* What a tile's pixel test finds whatever the faces, then the test for one
 * book's faces and legs (expect_for): a tile's pick tests it for each
 * book's. Per pixel and the OUT columns beside the tile, how far up the
 * nearest floor is (NO_FLOOR: none as far as looked). */
typedef struct {
	int up[8][WIN];
	uint64_t inner, below, deep;
} Look;

/* how far up a tile's pixels look for floor, for faces and legs so deep */
int tl_reach_of(int face, int hang) {
	int solid = face - 2 < FACE_SOLID ? face - 2 : FACE_SOLID, hangs = hang + OUT;
	return hangs > solid ? hangs : solid;
}

/* Each column's nearest floor at or above each of the tile's rows (up):
 * above the tile only where its top row has none, looked for upwards and
 * no further than the first. */
static void look_up(Round *r, int reach, Look *l) {
	for (int c = 0; c < WIN; ++c) {
		int x = c - OUT, last = -NO_FLOOR;
		if (!round_at(r, x, 0))
			for (int y = -1; y >= -reach; --y)
				if (round_at(r, x, y)) { last = y; break; }
		for (int y = 0; y < 8; ++y) {
			if (round_at(r, x, y)) last = y;
			l->up[y][c] = last == -NO_FLOOR ? NO_FLOOR : y - last;
		}
	}
}

/* Floor or none beside and below a pixel of the tile, read from `up` (0
 * where floor is) and asked only past the tile's top and bottom rows */
_Static_assert(OUT / 2 == 1 && IN / 2 == 1 && IN <= OUT, "below and inner read up's neighbours");

static bool floor_below(Round *r, bool undernet, const Look *l, int x, int y) {
	/* BN6's Undernet clamps rise three pixels above the calibrated rim.
	 * A side pin lies on the same diamond shifted nine pixels out and
	 * four down. Only a platform can carry either, never a bridge. */
	if (undernet && l->up[y][x + OUT] &&
		(round_at(r, x, y + 3) == TILE_A || round_at(r, x + 9, y - 4) == TILE_A || round_at(r, x - 9, y - 4) == TILE_A)) return true;
	return y < 7 ? !l->up[y + 1][x + OUT] : round_at(r, x, y + OUT / 2) != 0;
}

static bool inner_at(Round *r, const Look *l, int x, int y) {
	int c = x + OUT;
	return !l->up[y][c - IN] && !l->up[y][c + IN] && (y > 0 ? !l->up[y - 1][c] : round_at(r, x, y - IN / 2) != 0) &&
		(y < 7 ? !l->up[y + 1][c] : round_at(r, x, y + IN / 2) != 0);
}

static void look_make(const TileLook *t, Look *l) {
	Round r;
	round_open(&r, t->g, t->tx, t->ty, t->floor, t->ctx);
	look_up(&r, t->reach, l);
	l->inner = l->below = l->deep = 0;
	for (int y = 0; y < 8; ++y)
		for (int x = 0; x < 8; ++x) {
			uint64_t bit = 1ull << (y * 8 + x);
			if (floor_below(&r, t->g->undernet, l, x, y)) l->below |= bit;
			if (l->up[y][x + OUT] || !inner_at(&r, l, x, y)) continue;   /* (not on the floor, or at its edge) */
			l->inner |= bit;
			if (round_at(&r, x, y) == t->cm && round_at(&r, x - DEEP, y) == t->cm && round_at(&r, x + DEEP, y) == t->cm && round_at(&r, x, y - DEEP / 2) == t->cm &&
				round_at(&r, x, y + DEEP / 2) == t->cm) l->deep |= bit;
		}
}

/* The pixels of the tile that must be drawn (inside the floor and on the
 * side faces under it) and those that must not (away from the floor and
 * what hangs under it, but for an outline a pixel beside a face), for side
 * faces `face` deep over legs `hang` (a map drawn with faces `map_face`:
 * outlines beside them no deeper). The look reached at least as far. */
static void expect_for(const Look *l, int face, int hang, int map_face, uint64_t *must, uint64_t *never) {
	/* (only its top need be solid: CopyBot's pods leave gaps lower down) */
	int solid = face - 2 < FACE_SOLID ? face - 2 : FACE_SOLID;
	int hangs = hang + OUT, reach = tl_reach_of(face, hang);
	/* (beside a raised view's faces, which reach down to the ground, their
	 * tops alone; and no deeper than the faces of the map being drawn) */
	int side = face <= FACE_TALL ? face : solid;
	if (map_face && map_face < side) side = map_face;
	*must = l->inner;
	*never = 0;
	_Static_assert(OUT == 3 && FACE_SIDE == 1 && WIN <= 16, "expect_for's bitmasks");
	for (int y = 0; y < 8; ++y) {
		int lim = reach + y;
		uint16_t zmask = 0, smask = 0;
		for (int c = 0; c < WIN; ++c) {
			int d = l->up[y][c];
			if (d == 0) zmask |= (uint16_t)(1u << c);
			if (d <= side && d <= lim) smask |= (uint16_t)(1u << c);
		}
		for (int x = 0; x < 8; ++x) {
			uint64_t bit = 1ull << (y * 8 + x);
			int a = l->up[y][x + OUT];
			if (a > lim) a = NO_FLOOR;
			/* under a bottom edge: its side face, then nothing */
			if (a && a <= solid) { *must |= bit; continue; }
			if (l->inner & bit) continue;
			/* near the floor or under it (its faces, legs and pedestals), and
			 * beside its faces: the originals' outlines stand a pixel beyond a
			 * face's side at the panels' corners */
			bool near = a <= hangs || (l->below & bit) || ((zmask >> x) & 0x7Fu) || ((smask >> (x + OUT - FACE_SIDE)) & 0x7u);
			if (!near) *never |= bit;
		}
	}
}

void tl_look_at(TileLook *t, const TileGrid *g, int tx, int ty, TileFloor floor, const void *ctx, int cm, int reach) {
	int phase, A, B;
	*t = (TileLook){ .g = g, .tx = tx, .ty = ty, .floor = floor, .ctx = ctx, .cm = cm, .reach = reach };
	tile_class(g, tx, ty, &phase, &A, &B);
	const View *v = reach <= VIEW_UP ? view_of(g, tx, ty, phase) : NULL;
	if (!v) return;
	t->view = v;
	t->id = KEPT_USED | (uint64_t)look.at << 56 | (uint64_t)phase << 50 | (uint64_t)cm << 48;
	_Static_assert(2 * VIEW_PANELS <= 48, "a view's panels beside the phase and the material");
	for (int k = 0; k < v->n && v->panel[k].up <= reach; ++k)
		t->panels |= (uint64_t)TILE_MATERIAL(floor(A + v->panel[k].a, B + v->panel[k].b, ctx)) << (2 * k);
}

/* What the panels that faces and legs so deep make the tile look at are,
 * and so the test it is kept by */
static uint64_t kept_by(const TileLook *t, int reach) {
	const View *v = t->view;
	int n = v->n;
	while (n && v->panel[n - 1].up > reach) --n;
	return t->id | (t->panels & ((1ull << (2 * n)) - 1));
}

static bool is_kept(const Kept *k, uint64_t panels, int face, int hang, int side) {
	return k->panels == panels && k->face == face && k->hang == hang && k->side == side;
}

void tl_look_for(TileLook *t, int face, int hang, int side, uint64_t *must, uint64_t *never) {
	Look l;
	if (!t->view) {
		look_make(t, &l);
		expect_for(&l, face, hang, side, must, never);
		t->deep = l.deep;
		return;
	}
	uint64_t panels = kept_by(t, tl_reach_of(face, hang));
	uint32_t h = (uint32_t)(panels >> 32) * 0x9E3779B1u ^ (uint32_t)panels * 0x85EBCA77u ^ (uint32_t)(face * 64 + hang) * 0xC2B2AE3Du;
	/* (two places for each, the one asked last first: with one, a layer
	 * made twice as many tests over) */
	Kept *k = &look.kept->slot[(h ^ h >> 15) & (KEPT - 2)];
	if (!is_kept(k, panels, face, hang, side)) {
		Kept was = *k;
		*k = k[1];
		k[1] = was;
	}
	if (!is_kept(k, panels, face, hang, side)) {
		look_make(t, &l);
		expect_for(&l, face, hang, side, &k->must, &k->never);
		k->deep = l.deep;
		k->panels = panels;
		k->face = (int16_t)face; k->hang = (int16_t)hang; k->side = (int16_t)side;
	}
	*must = k->must;
	*never = k->never;
	t->deep = k->deep;
}

/* The pixels of tile (tx, ty) that must be drawn, those that must not, and
 * those well inside floor of material `cm`. */
void tl_expect(const TileGrid *g, int tx, int ty, TileFloor floor, const void *ctx, int cm, uint64_t *must, uint64_t *never, uint64_t *deep) {
	TileLook t;
	tl_look_at(&t, g, tx, ty, floor, ctx, cm, tl_reach_of(g->face, g->hang));
	tl_look_for(&t, g->face, g->hang, g->side, must, never);
	*deep = t.deep;
}
