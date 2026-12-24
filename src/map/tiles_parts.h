/* What a tile is checked by (tiles.c, tiles_look.c), for learning and picking tiles (tiles_learn.c, tiles_pick.c). */
#ifndef CW_TILES_PARTS_H
#define CW_TILES_PARTS_H

#include <stdbool.h>
#include <stdint.h>

#include "lean.h"
#include "tiles.h"

/* Multiple phases, neighbourhoods and variations share these colours.
 * The hash chains are needed only while learning, the list until eviction. */
typedef struct TilePixels {
	uint16_t px[64];
	struct TilePixels *next, *same_hash;
} TilePixels;

#define SLACK 2    /* stray pixels a tile may have */

int tl_floordiv(int a, int b);
int tl_style_at(const AreaSrc *a, int cx, int cy);

#define SPAN 128   /* panels cached per axis, centred on the world origin */

#define OTHER 3    /* a source panel of neither material */

typedef struct {
	const AreaSrc *a;
	uint32_t styles;
	uint16_t walk_styles, skip_styles, joint_hues;
	bool bg_in_map;
	int8_t *state;   /* SPAN x SPAN panel states, -1 until measured */
	int8_t *drawn;   /* ... whether each is floor of this view at all */
	bool inner_walls;   /* rings of walls inside the floor ring no holes (TILES_INNER_WALLS) */
	const uint8_t *pads;   /* its pads (find_pads), once found: SKIP_OFF_PADS spares them */
	const uint64_t *art;  /* one floor mask per tile (tiles_art.c), or NULL */
	int8_t *skipped;   /* SPAN x SPAN: tl_skipped of each panel, -1 until asked (asked again once the pads are set) */
} Src;

int tl_src_panel(const Src *s, int A, int B);
const int8_t *tl_src_panels(const Src *s);   /* ... of all of them, by rows of B: SPAN x SPAN */
int tl_src_floor(int A, int B, const void *ctx);

#define PAD_LOOK 8      /* how far a tile of the wrong look (pad or not) is */

uint8_t *tl_find_pads(const Src *s);   /* (NULL: no memory for them) */
unsigned tl_visible(const TileGrid *g, int tx, int ty, unsigned occupied);
unsigned tl_nearest(int phase, bool corner);
void tl_occupancy(TileFloor floor, const void *ctx, int A, int B, unsigned *a, unsigned *b);
/* (bits set: libgcc's call, on a machine without the instruction, was a
 * twentieth of making a layer) */
static inline int tl_popcount64(uint64_t x) {
	x -= x >> 1 & 0x5555555555555555ull;
	x = (x & 0x3333333333333333ull) + (x >> 2 & 0x3333333333333333ull);
	x = (x + (x >> 4)) & 0x0F0F0F0F0F0F0F0Full;
	return (int)(x * 0x0101010101010101ull >> 56);
}

/* A class: phase, then the platform and walkway panels around. */
#define KEY(phase, a, b) ((uint32_t)(phase) << 18 | (uint32_t)(a) << 9 | (uint32_t)(b))

#define KEY_PHASE(k) ((int)((k) >> 18))

#define KEY_A(k) (((k) >> 9) & 0x1FFu)

#define KEY_B(k) ((k) & 0x1FFu)

#define FACE_TALL 32        /* taller faces are a raised floor's, down to the ground */

#define OUT 3               /* pixels beyond the floor's edge that may be drawn */
#define TILE_OUT OUT

/* Where map pixel (px, py) lies among the grid's panels, 128 a panel: it
 * shows the floor of panel (*a / 128, *b / 128) at z 0, rounded down, with
 * the floor drawn dv pixels below it (the world point under the pixel's
 * centre, X = (u - 2v) / 2 and Y = (u + 2v) / 2, in quarter units). Each
 * pixel to the right adds 2 to both, each one down takes 4 from *a and
 * adds 4 to *b. */
static inline void tl_pixel_place(const TileGrid *g, int px, int py, int *a, int *b) {
	int u2 = 2 * px + 1 - g->tw * 8, v2 = 2 * (py - g->dv) + 1 - g->th * 8;
	*a = u2 - 2 * v2 - 4 * g->ex;
	*b = u2 + 2 * v2 - 4 * g->ey;
}
/* How a grid's tiles lie among its panels, dv aside: tiles step by four
 * units of the panels' lattice, so a map's all lie by the same remainder.
 * Tiles of one phase show the same of their panels on every grid with the
 * same lie and dv. */
static inline int tl_lie(const TileGrid *g) {
	int x = -2 - 2 * g->tw - g->ex, y = 2 - 2 * g->tw - g->ey;
	return (x & 3) << 2 | (y & 3);
}
/* The panels a grid's tiles lie in, w x h from (*A0, *B0), and `past` more
 * on every side. */
void tl_panels_box(const TileGrid *g, int past, int *A0, int *B0, int *w, int *h);
/* v / 2^n rounded down (a call to divide, a few per pixel, was a tenth of
 * learning an area on a PSP) */
static inline int tl_floor_shift(int v, int n) { return v >> n; }
_Static_assert(-1 >> 1 == -1, "a shift rounds down below zero too");
/* The panel whose floor map pixel (px, py) shows, drawn where the grid
 * draws its floor. */
static inline void tl_pixel_panel(const TileGrid *g, int px, int py, int *A, int *B) {
	tl_pixel_place(g, px, py, A, B);
	*A = tl_floor_shift(*A, 7);
	*B = tl_floor_shift(*B, 7);
}

int tl_reach_of(int face, int hang);
/* The pixel test of tile (tx, ty) for the floor `floor`, its middle of
 * material `cm`, by the faces and legs of one book after another: begun
 * with the furthest any of them reaches (tl_reach_of), then for each its
 * pixels that must be drawn and those that must not (faces beside it no
 * deeper than `side`, where given); `deep`, those well inside floor of
 * material cm, known from the first on. */
struct TileView;
typedef struct { const TileGrid *g; int tx, ty; TileFloor floor; const void *ctx; int cm; } TileSpot;
typedef struct {
	TileSpot at;
	int reach;
	const struct TileView *view;   /* the panels it looks at (NULL: tested afresh each time) */
	uint64_t id, panels;           /* ... and their materials */
	uint64_t deep;
} TileLook;
void tl_look_at(TileLook *t, const TileSpot *at, int reach);
void tl_look_for(TileLook *t, int face, int hang, int side, uint64_t *must, uint64_t *never);
/* ... all at once, by the grid's own faces */
void tl_expect(const TileSpot *at, uint64_t *must, uint64_t *never, uint64_t *deep);
/* The pixels of a tile drawing `mask` that miss its test (no pixel is in
 * both: a pick asks this of a few thousand pairs a tile) */
static inline int tl_misses(uint64_t mask, uint64_t must, uint64_t never) {
	uint32_t a = ((uint32_t)must & ~(uint32_t)mask) | ((uint32_t)never & (uint32_t)mask);
	uint32_t b = ((uint32_t)(must >> 32) & ~(uint32_t)(mask >> 32)) | ((uint32_t)(never >> 32) & (uint32_t)(mask >> 32));
	if (!(a | b)) return 0;
	a -= a >> 1 & 0x55555555u;
	b -= b >> 1 & 0x55555555u;
	a = (a & 0x33333333u) + (a >> 2 & 0x33333333u) + (b & 0x33333333u) + (b >> 2 & 0x33333333u);
	return (int)(((a & 0x0F0F0F0Fu) + (a >> 4 & 0x0F0F0F0Fu)) * 0x01010101u >> 24);
}
/* The tile's pixels up to `band` pixels straight above floor: where a wall
 * stands on a floor's upper edge. */
uint64_t tl_above_floor(const TileGrid *g, int tx, int ty, TileFloor floor, const void *ctx, int band);
/* The panels round tile (tx, ty)'s own (bit k: (A + k % 3 - 1,
 * B + k / 3 - 1)) that its pixels lie on, each looked for `out` pixels to
 * its sides too (half as far up and down), and from `up` pixels above it to
 * `down` below. */
unsigned tl_tile_panels(const TileGrid *g, int tx, int ty, int out, int up, int down);
bool tl_filler(const Src *src, const TileGrid *g, int tx, int ty, bool walkway);
uint64_t tl_drawn(const AreaSrc *a, bool first, int tx, int ty, uint16_t px[64]);
void tl_calibrate(const AreaSrc *a, const Src *src, TileGrid *g);
int tl_cmp_u32(const void *a, const void *b);
int tl_cmp_count(const void *a, const void *b);
void tl_find_plain(TileBook *b);
bool tl_pad_look(const Src *s, const uint8_t *pads, int A, int B);
bool tl_skipped(const Src *s, int A, int B);

/* A pair as its neighbours see it. */
static inline uint32_t tl_look_of(const TileCand *c) { return c->mask ? c->e0 : SEAM_VOID; }

/* The tile being picked, where it lies and what is round it. */
typedef struct { const TileBook *books; int nbooks; const TileGrid *g; int tx, ty; const TileNeighbours *n; } TileAt;
/* ... and the floor it is to show: its panels' materials (tl_occupancy) and
 * whether its own is a pad's; with `single`, by a pair without a back tile. */
typedef struct { TileFloor floor; const void *ctx; unsigned oa, ob; bool pad, single; } TileShown;
/* The best pair for it (tiles_best.c), NULL where there is none at all; how
 * near it came (-1: none fits) and how far off it was seen (TILE_EXACT ...).
 * With `seams` it also meets the tiles beside it. */
const TileCand *tl_best(const TileAt *at, const TileSeams *seams, const TileShown *shown, int *dist, int *off);
/* From here on tiles are picked, and what those of the same books on the
 * same lattice share is kept (tl_best_books: of these books and grid now) */
void tl_best_begin(void);
void tl_best_books(const TileBook *books, int nbooks, const TileGrid *g);
void tl_best_end(void);

/* From here to its tiles_keep_end (one may lie inside another) the tiles'
 * pixel tests are kept, by the panels each looks at (tiles_look.c), and
 * while `picking` how plain each pair's middle looks and a tile's nearest
 * pairs, of these books, which must not change meanwhile, on such a grid
 * (tiles_best.c). */
void tiles_keep_begin(bool picking);
void tiles_keep_books(const TileBook *books, int nbooks, const TileGrid *g);
void tiles_keep_end(void);

/* How badly a tile that looks like `look` and draws `mask` with sides
 * `side` (NULL: not known) meets them: SEAM_COST for each neighbour no original map sets beside it
 * (where either is not drawn whole: at the floor's edges; inside the
 * floor, where both are, the classes keep the look, and pairs the
 * originals happen not to show are no seam), BREAK_COST more where the
 * picture breaks across their edge, inside the floor too (the strip of
 * pixels there is one no original map shows at a tile's edge, seams.h: a
 * panel's line cut off, a block of another shade), and a point
 * for each pixel along its top and bottom where it draws and the tile over
 * or under it does not (or the other way round), past the few a diagonal
 * edge crossing there leaves: a floor that stops on a tile's edge instead
 * of its own shows as steps. */
#define SEAM_COST 3
#define BREAK_COST 4
#define CUT_EDGE 3
int tiles_trouble(const TileSeams *s, uint32_t look, uint64_t mask, const uint32_t *side, const TileNeighbours *n);
/* ... with neighbour k alone. */
int tiles_trouble_at(const TileSeams *s, uint32_t look, uint64_t mask, const uint32_t *side, const TileNeighbours *n, int k);

/* (dev) Whether grid g's tile (tx, ty) is one CYBERWORLD_TILE_AT names, "x,y;x,y" on the whole map: its picks and its laid panel printed */
bool tl_tile_debug(const TileGrid *g, int tx, int ty);
int tl_first_class(const TileBook *b, uint32_t key);
int tl_first_of(const TileBook *b, uint32_t key);

/* A gap one panel wide between two floors, open to the void at both its
 * ends, at tile (tx, ty): its panel (A, B), and the tile's pixels on it
 * well past the faces hanging from the floor above, where it shows the
 * background (sky). False none (issue 836). */
typedef struct { int A, B; uint64_t sky; } TileGap;
bool tiles_gap(const TileGrid *g, int tx, int ty, TileFloor floor, const void *ctx, TileGap *out);
/* While set, tiles_pick draws a gap's tile (tiles_gap) as its two floors
 * apart, each as if the other were not there: tilemap.c's pass over a gap
 * whose picks painted it as floor (TILES_GAPS_APART: Mr. Weather Comp's
 * walled slots, sunken floor in its maps; in 19 of the tile test's layers
 * of other areas, drawing apart counted worse). */
extern bool tiles_pick_gaps;

#endif
