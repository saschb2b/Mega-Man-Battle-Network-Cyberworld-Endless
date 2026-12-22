/* A path on Underground 2 and a court on Graveyard 1 that BN6's USA build
 * left out. A layer's floor and tiles are learned from its area's maps, so
 * with them one seed made two runs. Numbers alone: a rectangle emptied, or
 * filled from another place of the same map. */
#include "area_jp.h"

#include <stddef.h>
#include <stdint.h>

/* w x h tiles from (x, y): as those (dx, dy) from them, none where both are 0 */
static const struct { uint8_t group, number, layer, x, y, w, h; int8_t dx, dy; } piece[] = {
	{ 0x93, 1, 0, 110, 8, 17, 5, 0, 0 },
	{ 0x93, 1, 0, 113, 13, 14, 2, 0, 0 },
	{ 0x93, 1, 0, 117, 15, 10, 1, 0, 0 },
	{ 0x93, 1, 0, 110, 13, 4, 2, -28, 34 },
	{ 0x93, 1, 0, 114, 15, 4, 2, -28, 34 },
	{ 0x96, 1, 0, 138, 88, 23, 5, 0, 0 },
	{ 0x96, 1, 0, 141, 93, 20, 2, 0, 0 },
	{ 0x96, 1, 0, 152, 95, 9, 2, 0, 0 },
	{ 0x96, 1, 0, 132, 87, 4, 2, 8, -4 },
	{ 0x96, 1, 0, 136, 85, 2, 3, 4, 10 },
	{ 0x96, 1, 0, 135, 86, 1, 1, 12, -26 },
	{ 0x96, 1, 1, 134, 86, 8, 5, 0, 0 },
};

void area_jp_tiles(AreaSrc *a) {
	for (size_t k = 0; k < sizeof piece / sizeof *piece; ++k) {
		if (piece[k].group != a->group || piece[k].number != a->number || piece[k].layer >= a->layers) continue;
		uint16_t *t = a->tile[piece[k].layer] + piece[k].y * a->tw + piece[k].x;
		int from = piece[k].dy * a->tw + piece[k].dx;
		for (int y = 0; y < piece[k].h; ++y, t += a->tw)
			for (int x = 0; x < piece[k].w; ++x) t[x] = from ? t[x + from] : 0;
	}
}

bool area_jp_lane(const AreaSrc *a, const CoordCell *c) {
	return a->group == 0x96 && a->number == 1 && c->x >= -8 && c->x <= 8 && c->y >= 424 && c->y <= 456;
}
