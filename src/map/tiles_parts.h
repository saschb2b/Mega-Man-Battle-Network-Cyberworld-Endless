/* What a tile is checked by (tiles.c), for learning and picking tiles (tiles_learn.c, tiles_pick.c). */
#ifndef CW_TILES_PARTS_H
#define CW_TILES_PARTS_H

#include <stdbool.h>
#include <stdint.h>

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

/* unplain's answers through a map's pick as well: a pair and the tile's
 * deep pixels decide them, and a map's tiles share them (the pick's passes
 * ask again besides) */
#if defined(__PSP__) || defined(CW_HEAP_PSP)
#define MEMO_SIZE (1 << 12)
#else
#define MEMO_SIZE (1 << 16)
#endif

#define MEMO_PROBES 8

typedef struct { const void *pair; uint64_t deep; int m, value; } PlainMemo;
extern PlainMemo *tl_plain_memo;

#define FACE_TALL 32        /* taller faces are a raised floor's, down to the ground */

#define OUT 3               /* pixels beyond the floor's edge that may be drawn */
#define TILE_OUT OUT
#define WIN (8 + 2 * OUT)   /* the columns a tile's pixels look at */

typedef struct {
	int up[8][WIN];   /* per pixel and the OUT columns beside the tile, how far up the nearest floor is (NO_FLOOR: none as far as looked) */
	uint64_t inner, below, deep;
} Look;

int tl_reach_of(int face, int hang);
void tl_expect_look(const TileGrid *g, int tx, int ty, TileFloor floor, const void *ctx, int cm, int reach, Look *l);
void tl_expect_for(const Look *l, int face, int hang, int map_face, uint64_t *must, uint64_t *never);
void tl_expect(const TileGrid *g, int tx, int ty, TileFloor floor, const void *ctx, int cm, uint64_t *must, uint64_t *never, uint64_t *deep);
static inline int tl_misses(uint64_t mask, uint64_t must, uint64_t never) {
	return tl_popcount64(must & ~mask) + tl_popcount64(never & mask);
}
/* The tile's pixels up to `band` pixels straight above floor: where a wall
 * stands on a floor's upper edge. */
uint64_t tl_above_floor(const TileGrid *g, int tx, int ty, TileFloor floor, const void *ctx, int band);
/* The panel whose floor map pixel (px, py) shows, drawn where the grid
 * draws its floor. */
void tl_pixel_panel(const TileGrid *g, int px, int py, int *A, int *B);
/* The panels round tile (tx, ty)'s own (bit k: (A + k % 3 - 1,
 * B + k / 3 - 1)) that its pixels lie on, each looked for `out` pixels to
 * its sides too (half as far up and down), and from `up` pixels above it to
 * `down` below. */
unsigned tl_tile_panels(const TileGrid *g, int tx, int ty, int out, int up, int down);
bool tl_filler(const Src *src, const TileGrid *g, int tx, int ty, bool walkway);
uint64_t tl_drawn(const AreaSrc *a, bool first, int tx, int ty, uint16_t px[64]);
void tl_calibrate(const AreaSrc *a, const Src *src, TileGrid *g);
int tl_cmp_cand(const void *a, const void *b);
int tl_cmp_u32(const void *a, const void *b);
int tl_cmp_count(const void *a, const void *b);
void tl_find_plain(TileBook *b);
bool tl_pad_look(const Src *s, const uint8_t *pads, int A, int B);
bool tl_skipped(const Src *s, int A, int B);

/* (dev) Whether tile (tx, ty) is one CYBERWORLD_TILE_AT names, "x,y;x,y": its picks and its laid panel printed */
bool tl_tile_debug(int tx, int ty);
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
