/* An area's tiles learned (tiles_learn.c), for tiles.c and tiles_pick.c. */
#ifndef CW_TILES_LEARN_H
#define CW_TILES_LEARN_H

#include "tiles.h"

typedef struct {
	uint32_t styles;
	uint16_t walk, skip, joints;
	bool background, glass_edges;
} TileStyle;

/* The tiles of a view, keeping the complete map for layout decisions. */
void tiles_learn(const AreaSrc *view, const AreaSrc *layout, const TileStyle *style, TileBook *out);
/* The caller supplies 64 writable colours in t->px. */
bool tl_read_tile(const AreaSrc *a, const TileStyle *style, int tx, int ty, uint64_t must, uint64_t never, TileCand *t);
/* Borrow the front mask as colour indices until tl_plane_end. */
void tl_plane_begin(const AreaSrc *a, AreaSrc *view);
void tl_plane_end(const AreaSrc *a);

void tl_index_classes(TileBook *b);
int tl_mod_of(int v, int m);

#endif
