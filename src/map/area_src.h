/* An original internet map, decoded from the ROM as the source of a
 * generated layer's tiles (see netmap.c). */
#ifndef CW_AREA_SRC_H
#define CW_AREA_SRC_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

/* One cell of a coordinate-data section: its 8x8 world cell (x, y) and
 * shape (lowest z, value, height, type). */
#define AREA_ARROWS 256

typedef struct {
	int16_t x, y;
	int8_t z;
	uint8_t value, height, type;
} CoordCell;

typedef struct {
	int group, number;
	int8_t rom;            /* where it was read: 0 BN6, 1 + XRomId an extra game's (docs/multirom/) */
	int tw, th;            /* size in tiles */
	int layers;
	uint16_t *tile[2];     /* map entries, row-major, per layer */
	/* The map's pixels as colour indices into its palette, 0 where empty
	 * (a 16-colour map's: its bank times 16 and the colour, which is never
	 * 0 where drawn), a byte a pixel where ARGB took four
	 * (area_src_px reads them as ARGB): */
	uint8_t *idx;          /* the map as the game shows it, the second layer in
	                        * front of the first: a 256-colour map's materials
	                        * are index ranges */
	uint8_t *idx0;         /* the first layer alone */
	uint8_t *front;        /* 1 where the last layer (the second) is drawn */
	uint32_t colors[256];  /* the palette, ARGB (alpha 255) */
	uint16_t gba[256];     /* ... as the game holds it, 15 bits a colour */
	int ex, ey;            /* panel edges in world units: X = ex, Y = ey (mod 32) */
	uint32_t desc;         /* ROM offset of its MapBGDescriptor */
	uint32_t coord_slot;   /* ROM offset of its coordinate-data pointer */
	CoordCell *sec[4];     /* walls, floor heights, layer priorities, triggers */
	int nsec[4];
	/* floor heights by wall cell (section 1), and the one this view shows */
	uint8_t *hz;           /* HEIGHT_UNEVEN on ramps */
	int hx0, hy0, hw, hh;  /* the cells hz covers */
	int level;
	bool stacked;          /* independent ground and bridge at the same world coordinates */
	/* inside how many rings of walls each wall cell lies, odd on floor */
	uint8_t *rings;
	int rx0, ry0, rw, rh;
	void *held;            /* a view made in place: what it moved aside (area_src_raise_in) */
	/* its arrow lanes' panels, their middles (X, Y, z on stacked maps): from section
	 * 3's start cells (0x48 + d) along their way to the end cells (0x4C +
	 * d) that close them (docs/rom/net-maps.md, Arrow panels) */
	int16_t arrow[AREA_ARROWS][3];
	int narrows;
} AreaSrc;

#define HEIGHT_UNEVEN 255

/* Pixel i (y * tw * 8 + x) of the map as the game shows it, ARGB with
 * alpha 0 where empty; of its first layer alone; and an index plane's
 * pixel the same way */
static inline uint32_t area_src_colour(const AreaSrc *a, const uint8_t *plane, size_t i) {
	return plane[i] ? a->colors[plane[i]] : 0;
}
static inline uint32_t area_src_px(const AreaSrc *a, size_t i) { return area_src_colour(a, a->idx, i); }
static inline uint32_t area_src_px0(const AreaSrc *a, size_t i) { return area_src_colour(a, a->idx0, i); }

/* Eight of a plane's pixels at once, a row of a tile from its first pixel
 * on (a plane's rows are whole tiles long, so it lies at a word's place) */
typedef struct { uint32_t four[2]; } AreaEight;
static inline AreaEight area_src_eight(const uint8_t *p) {
	AreaEight e;
	memcpy(e.four, __builtin_assume_aligned(p, 4), sizeof e.four);
	return e;
}
static inline bool area_src_none(AreaEight e) { return !(e.four[0] | e.four[1]); }

bool area_src_load(int group, int number, AreaSrc *a);
/* Just a BN6 map's tile entries, dimensions and layer count, without
 * expanding either plane to pixels or reading its walls. area_src_free
 * releases it, as for the whole map. _as takes the ROM slot instead
 * (0 for BN6 or 1 + XRomId for another game). */
bool area_src_tiles_as(int rom, int group, int number, AreaSrc *a);
bool area_src_tiles(int group, int number, AreaSrc *a);
/* ... and its picture too: for a map that is shown and never walked. */
bool area_src_picture(int rom, int group, int number, AreaSrc *a);
/* The same from an extra game's ROM (XRomId, docs/multirom/), where it
 * has been read. */
bool area_src_load_x(int xrom, int group, int number, AreaSrc *a);
/* Map (group, number)'s descriptor (tile set, palette, tile map: ROM
 * offsets of its 12 bytes) and its coordinate data's pointer. */
bool area_src_slots(int group, int number, uint32_t *desc, uint32_t *coord_slot);
/* A map of BN6 (rom 0) or another game's (1 + XRomId) as an area reads it
 * (NetAreaDef.recolour): loaded, then its tiles of both layers in palette
 * bank `from` read as bank `to` and the map drawn again, `recolour`
 * holding pairs of nibbles (from, then to), the lowest first (0x21: bank 2
 * as bank 1; 0: as it is). A game whose colour banks run alike draws one
 * surface in another's shades: BN5's Undernet its raised courts' pale
 * stone and purple slime, its plates' mauve stone and lava. */
bool area_src_load_as(int rom, int group, int number, uint32_t recolour, AreaSrc *a);
/* Release the separate layers after learning a town's two views. */
bool area_src_keep_image(AreaSrc *a);
void area_src_free(AreaSrc *a);
/* The map as the game shows it as ARGB pixels (tw * 8 x th * 8), `empty`
 * where nothing is drawn, for a picture of it (free them); NULL where the
 * memory could not be had */
uint32_t *area_src_argb(const AreaSrc *a, uint32_t empty);
/* Whether world (X, Y) lies on a panel of one of the map's arrow lanes: no
 * walkway's look is learned from one, its art an arrow's (a walkway drawn
 * from it lied: an arrow where nothing carries MegaMan). */
bool area_src_arrow_at(const AreaSrc *a, int X, int Y);
/* The map flipped left-right: world (X, Y) becomes (-Y, -X), tiles flip.
 * False, and `m` empty, where the memory for it could not be had. */
bool area_src_mirror(const AreaSrc *a, AreaSrc *m);
/* The map drawn `z` pixels lower (a multiple of 8), so that its floor at
 * height z lies where ground floor would: a view of that level. False,
 * and `r` empty, where the memory for it could not be had. */
bool area_src_raise(const AreaSrc *a, int z, AreaSrc *r);
/* The same two views made in place, for a map learned and let go: `a`'s
 * own tiles and pixels turned or moved (a raised view keeps the rows it
 * moves past the map's foot), `m` or `r` a view sharing them, a's own
 * fields as they were. Until the view's _end turns them back and frees
 * what the view holds alone, `a` reads as the view does; views ended in
 * the reverse order of their making, and never area_src_free'd. False,
 * and the view empty and `a` as it was, where memory could not be had.
 * The copies (area_src_mirror, area_src_raise) took a whole map's pixels
 * twice each, and a New 3DS's heap held a map, a raised view and its
 * mirror at once only just (docs/engine/emulation/3ds-memory.md). */
bool area_src_mirror_in(AreaSrc *a, AreaSrc *m);
void area_src_mirror_end(AreaSrc *a, AreaSrc *m);
bool area_src_raise_in(AreaSrc *a, int z, AreaSrc *r);
void area_src_raise_end(AreaSrc *a, AreaSrc *r);
/* Tile maps (tw x th entries of layer 0, then layer 1) drawn with map
 * (group, number)'s tiles and colours as the game shows them, layer 1 in
 * front: ARGB pixels, alpha 0 where empty (free them). The map is BN6's
 * (rom 0) or another game's (1 + XRomId, where read). */
uint32_t *area_src_render(int rom, int group, int number, const uint16_t *tiles, int tw, int th);
/* The pixels each of the 1024 tiles map (group, number)'s tile set holds
 * draws, unflipped (bit y * 8 + x; colour 0 draws none), into `out`, as
 * area_src_render draws them: the floor's holes are found by them
 * (voids.h). False where the tile set cannot be read. */
bool area_src_opaque(int rom, int group, int number, uint64_t out[1024]);
/* Whether map (group, number) of game `rom` (0 BN6, 1 + XRomId) is drawn in
 * 256-colour tiles: the real world's, and BN4's net maps */
bool area_src_bpp8(int rom, int group, int number);
/* Map (group, number)'s tile set and colours in game `rom` (as for
 * area_src_render), to stand anywhere: the tile set's header with its
 * blocks encoded again after it (*ts_out, *nts bytes), the palette as it
 * is (*pal_out, *npal); free both. */
bool area_src_gfx(int rom, int group, int number, uint8_t **ts_out, size_t *nts, uint8_t **pal_out, size_t *npal);
/* ... as VRAM and BN6's palette buffer take them at the map's entry
 * (docs/game/glitch-layer.md, a layer's other looks): its two blocks decoded,
 * where each goes in VRAM, and its colours (the 16 banks after the
 * palette's size); free with area_vram_free */
typedef struct {
	uint8_t *tiles[2];
	size_t n[2];
	uint32_t vram[2];
	uint8_t pal[0x200];
	size_t npal;
} AreaVram;
bool area_src_vram(int rom, int group, int number, AreaVram *out);
void area_vram_free(AreaVram *v);
/* Floor height at world (X, Y): 0 where section 1 says nothing. */
int area_src_height(const AreaSrc *a, int X, int Y);
/* Whether the walls put world (X, Y) on floor (1), off it (0) or cannot
 * tell (-1): floor lies inside an odd number of rings of walls, since the
 * walls ring each floor and again each hole in it. */
int area_src_walled_floor(const AreaSrc *a, int X, int Y);
/* ... and inside how many rings (-1: cannot tell): 2 and more, even, inside
 * a ring within the floor, a hole or what the walls keep MegaMan off. */
int area_src_rings(const AreaSrc *a, int X, int Y);
/* A Liberation map of BN5's (group 0x86, docs/game/liberation/): whether
 * world (X, Y) lies on one of its board's panels, which are its floor
 * whatever its walls say; -1 for any other map. */
int area_src_board(const AreaSrc *a, int X, int Y);

/* Pixel i of the map's floors: the first layer where it draws, else the
 * second, as if nothing stood in front of them (the originals set their
 * bridges, spikes and ornaments on the second layer, and some floors). */
static inline uint32_t area_src_floor_px(const AreaSrc *a, size_t i) { return a->idx0[i] ? area_src_px0(a, i) : area_src_px(a, i); }

/* World <-> map pixel, as the game's camera routine maps them. */
static inline int area_px(int tw, int x, int y) { return x + y + tw * 4; }
static inline int area_py(int th, int x, int y) { return (y - x) / 2 + th * 4; }

#endif
