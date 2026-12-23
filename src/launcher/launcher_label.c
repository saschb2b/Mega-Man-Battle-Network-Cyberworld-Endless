/* launcher_label.h. All three games keep their title alike: 256-colour
 * tiles, a map 32 tiles wide, a palette (docs/rom/graphics.md, bn4.md,
 * bn5-ds.md). Each edition has its own, so the label says Gregar, Red Sun
 * or Blue Moon, Double Team DS, or a Japanese cartridge's own name. */
#include "launcher_label.h"

#include <math.h>
#include <stddef.h>
#include <stdlib.h>

#include "bn5_ds.h"
#include "bytes.h"
#include "rom.h"

/* A title: its tiles unpacked, `rows` pixel rows of it */
typedef struct { const uint8_t *tiles, *map, *pal; size_t bytes; int rows; } Title;
enum { MAP_W = 32, TILE_BYTES = 64, PACKED_HEAD = 4 };

/* What of it a label shows: from column `x`, `w` wide, round row `mid`,
 * as tall as the label asks (past its edge the edge row goes on) */
static const struct { int x, w, mid; } crop[ROM_SLOTS] = {
	[SLOT_BN6] = { 8, 224, 64 }, [SLOT_BN5] = { 6, 242, 96 }, [SLOT_BN4] = { 2, 236, 60 },
};

/* Its title, `own` what to free after it */
static bool title_of(int slot, Title *t, uint8_t **own) {
	const XRom *x = slot > SLOT_BN6 && slot < ROM_SLOTS ? &XR[slot - 1] : NULL;
	const uint8_t *data = x ? x->data : slot == SLOT_BN6 ? R.data : NULL;
	*own = NULL;
	if (!data || !(x ? (const void *)x->layout : (const void *)R.layout)) return false;
	uint32_t tiles = x ? x->layout->title.tiles : R.layout->title.bg_tiles;
	t->map = data + (x ? x->layout->title.map : R.layout->title.bg_map);
	t->pal = data + (x ? x->layout->title.pal : R.layout->title.bg_pal);
	if (x && x->layout->ds) {
		t->tiles = data + tiles;
		t->bytes = BN5_DS_TITLE_BYTES;
		t->rows = 192;
		return true;
	}
	*own = lz77_decompress(data + tiles, ROM_SIZE - tiles, &t->bytes);
	if (!*own || t->bytes <= PACKED_HEAD) return false;
	t->tiles = *own + PACKED_HEAD;
	t->bytes -= PACKED_HEAD;
	t->rows = 160;
	return true;
}

static uint16_t colour(const Title *t, int x, int y) {
	y = y < 0 ? 0 : y < t->rows ? y : t->rows - 1;
	uint16_t e = get16(t->map + 2 * (y / 8 * MAP_W + x / 8));
	int across = e & 0x400 ? 7 - x % 8 : x % 8, down = e & 0x800 ? 7 - y % 8 : y % 8;
	size_t at = (size_t)(e & 0x3FF) * TILE_BYTES + (size_t)(down * 8 + across);
	return get16(t->pal + 2 * (at < t->bytes ? t->tiles[at] : 0));
}

/* Each pixel of the label the mean of what it covers, SPOTS x SPOTS of it
 * looked at. The mean is of their light, not of the palette's numbers,
 * which would dim a logo's thin bright letters. */
#define SPOTS 8
#define GAMMA 2.2f
static uint32_t mean(const Title *t, const float *light, float x, float y, float step) {
	float sum[3] = { 0, 0, 0 };
	for (int v = 0; v < SPOTS; ++v)
		for (int u = 0; u < SPOTS; ++u) {
			uint16_t c = colour(t, (int)(x + ((float)u + 0.5f) * step), (int)floorf(y + ((float)v + 0.5f) * step));
			for (int k = 0; k < 3; ++k) sum[k] += light[c >> (5 * k) & 31];
		}
	uint32_t px = 0xFF000000u;
	for (int k = 0; k < 3; ++k)
		px |= (uint32_t)(powf(sum[k] / (SPOTS * SPOTS), 1 / GAMMA) * 255 + 0.5f) << (16 - 8 * k);
	return px;
}

bool label_print(int slot, uint32_t *px, int pitch, int w, int h) {
	Title t;
	uint8_t *own;
	bool ok = title_of(slot, &t, &own);
	if (ok) {
		float light[32], wide = (float)crop[slot].w / (float)w, top = (float)crop[slot].mid - wide * (float)h / 2;
		for (int i = 0; i < 32; ++i) light[i] = powf((float)i / 31, GAMMA);
		for (int y = 0; y < h; ++y)
			for (int x = 0; x < w; ++x)
				px[y * pitch + x] = mean(&t, light, (float)crop[slot].x + wide * (float)x, top + wide * (float)y, wide / SPOTS);
	}
	free(own);
	return ok;
}
