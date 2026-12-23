/* A floor as its panels are laid on it (panels.h): panels_lay.c lays them
 * and takes up again what does not meet its neighbours, panels_seek.c finds
 * the panel, or the panels piece by piece, that go in a place. Theirs alone. */
#ifndef CW_PANELS_LAID_H
#define CW_PANELS_LAID_H

#include <stddef.h>

#include "panels.h"

#define NO_TILE PANEL_NO_TILE
#define WALL_BAND 8   /* pixels over a floor's upper edge a wall on it may stand (tiles_learn.c) */

/* A panel laid piece by piece: per slot, the panel its tile is from (book
 * -1 none, NOTHING left so: keep_to_whole). */
typedef struct { int8_t book[PANEL_TILES]; uint16_t index[PANEL_TILES]; } Pieced;
#define NOTHING (-2)

/* The slots (a bit each) that show any of a set of the nine panels round
 * theirs, for the whole set at once: slots_by. */
typedef struct { uint16_t low[32], high[16]; } SlotSet;
static inline unsigned slots_by(const SlotSet *s, unsigned panels) { return s->low[panels & 31] | s->high[panels >> 5 & 15]; }

/* The floor's panels a map shows, w x h from (A0, B0), each with its shape
 * (0: no floor in or around it) and the panel laid on it (book, index; book
 * -1 none), or its pieces (`pieced`, -1 none; book and index then its first
 * piece's). */
typedef struct {
	const TileBook *books;
	const TileSeams *seams;
	const TileGrid *g;
	int nbooks, A0, B0, w, h;
	uint32_t *shape;
	int8_t *book;
	uint16_t *index;
	int16_t *pieced;
	uint8_t *apart;   /* whether a piece drawn apart lies in or round the panel */
	Pieced *pieces;
	int npieces, cap;
	int8_t slot[64];                       /* a phase's slot on this map, -1 none */
	uint16_t on[PANEL_TILES], touches[PANEL_TILES];   /* the panels (bit k, as a shape's) each slot's tile lies on; or beside too */
	SlotSet lies, near, wide, far, any;    /* the slots whose tiles show a panel so (pl_views) */
	bool *lend;                            /* per book: whether its panels are laid here */
	struct Likes *likes;                   /* the panels that lend each shape tiles (panels_seek.c) */
	int nlikes, caplikes;
	int *tile_first, *tile_list;   /* each of the floor's panels' tiles, from tile_first[i] to [i + 1] (tiles_index), NULL until asked */
} Laid;

/* Whether a rule of the thin books' laying holds on grid g. */
static inline bool rule(const TileGrid *g, unsigned r) { return g->thin || g->rules & r; }

static inline uint32_t shape_at(const Laid *d, int A, int B) {
	return A < d->A0 || B < d->B0 || A >= d->A0 + d->w || B >= d->B0 + d->h ? 0 : d->shape[(size_t)(B - d->B0) * d->w + A - d->A0];
}

/* The panels with floor in their neighbourhood; whether the middle one of a
 * shape is floor, and whether it is a floor's end: floor on one of its four
 * sides at most. */
static inline unsigned floors_of(uint32_t shape) { return (shape >> 18 | shape >> 9) & 0x1FF; }
static inline bool is_floor(uint32_t shape) { return floors_of(shape) & 0x10; }
static inline bool is_end(uint32_t shape) { return is_floor(shape) && __builtin_popcount(floors_of(shape) & 0xAA) <= 1; }

/* The panels round one: its sides, then its corners. */
static const int round8[8][2] = { { -1, 0 }, { 0, -1 }, { 1, 0 }, { 0, 1 }, { -1, -1 }, { 1, -1 }, { -1, 1 }, { 1, 1 } };

/* Whether a panel draws on both layers in some tile. */
bool pl_two_layers(const TilePanels *p, const TilePanel *t);
/* A book's first whole panel of `shape` (they lie together), p->n none. */
int pl_first_of(const TilePanels *p, uint32_t shape);

/* The books whose panels this map can take: their floor drawn where it
 * draws its own (their faces may be another height: BN4's Town Area's
 * squares stand 17 pixels tall, its walkways 10). */
bool pl_lends(const TileBook *b, const TileGrid *g);
/* What a panel's tiles show on this map, by their slots (a phase's place
 * among the map's phases in order, as a book numbers its own); and the
 * books that lend it panels: drawn as it draws its floor, on its lattice. */
void pl_views(Laid *d);

/* The floor's panel i laid with the panel that suits it best, of the books'
 * with its shape (the first book's first, then the first found); false none. */
bool pl_lay_whole(Laid *d, size_t i);
/* ... or piece by piece: of every panel that is like it in some of its
 * tiles, the one lying most as its map lays it beside what is laid already,
 * then the one with the most tiles still missing; and so on for the tiles
 * then missing, as far as any has them; of a panel laid in pieces already,
 * the tiles it still misses. Off the floor only from a panel that lies so,
 * unless `loose`. False where none has any. */
bool pl_lay_pieces(Laid *d, size_t i, bool loose);
/* ... the tiles it is still short of from the pieces it has. */
void pl_lay_more(Laid *d, size_t i);
/* What lies round the floor, round after round (panels_lay). */
void pl_lay_around(Laid *d);
/* Room for one more panel in pieces, all its slots empty; -1 without memory. */
int pl_pieced_new(Laid *d);
void pl_likes_free(Laid *d);

#endif
