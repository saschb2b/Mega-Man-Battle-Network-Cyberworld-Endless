/* The title's marks (title_marks.h). BN6 loads their sprites with the
 * copyright line, tiles from OBJ tile 0x180 and palettes from OBJ bank 6,
 * each four tiles wide (docs/rom/graphics.md, Title marks). */
#include "title_marks.h"

#include "gfx.h"
#include "meta.h"
#include "platform.h"
#include "rom.h"

#define T (R.layout->title)
#define FIRST_TILE 0x180
#define FIRST_BANK 6
#define COLS 4
#define ROW_MIDDLE 12   /* every mark's middle: the tallest ends above the emblem's top, y 25 */
#define GAP 8           /* between two marks, less where the row is full ... */
#define MARGIN 6        /* ... so that it keeps this much at either end */
#define ARRIVE 96       /* frames a new mark blinks, 4 on and 4 off */
#define SHADE 110       /* at the top of the picture ... */
#define SHADE_ROWS 40   /* ... and none here, where the name begins */

/* In the order of BN6's title: its top row, then the one under it. */
static const struct { int bit, tile, rows, bank; const char *name; } sprites[] = {
	{ MARK_WIN, 0x280, 3, 9, "gregar" }, { MARK_STD, 0x220, 2, 8, "std" }, { MARK_MEGA, 0x230, 2, 8, "mega" },
	{ MARK_GIGA, 0x240, 2, 8, "giga" }, { MARK_PA, 0x250, 2, 8, "pa" }, { MARK_NEST, 0x260, 2, 8, "bass" },
	{ MARK_THREAT, 0x200, 3, 7, "protoman" }, { MARK_SECRET, 0x210, 3, 7, "s" },
};
#define MARKS (int)(sizeof sprites / sizeof *sprites)

typedef struct { int mark; SDL_Rect ink, at; } Place;

static uint32_t tiles_of(int i) { return gfx_lz_ref(T.copy_tiles) + 4 + (uint32_t)(sprites[i].tile - FIRST_TILE) * 32; }

/* The box of a mark's pixels in its tiles, whose empty edges differ: the
 * row spaces the pictures, not their tiles. Empty where the ROM has none. */
static SDL_Rect ink_of(int i) {
	static SDL_Rect found[MARKS];
	static bool measured[MARKS];
	if (measured[i]) return found[i];
	int x0 = COLS * 8, y0 = sprites[i].rows * 8, x1 = 0, y1 = 0;
	for (int t = 0; t < COLS * sprites[i].rows; ++t) {
		const uint8_t *tile = gfx_tile_bytes(tiles_of(i) + (uint32_t)t * 32);
		for (int p = 0; tile && p < 64; ++p) {
			if (!((tile[p / 2] >> (p % 2 * 4)) & 15)) continue;
			int x = t % COLS * 8 + p % 8, y = t / COLS * 8 + p / 8;
			if (x < x0) x0 = x;
			if (y < y0) y0 = y;
			if (x >= x1) x1 = x + 1;
			if (y >= y1) y1 = y + 1;
		}
	}
	measured[i] = true;
	if (x1) found[i] = (SDL_Rect){ x0, y0, x1 - x0, y1 - y0 };
	return found[i];
}

/* The earned marks' places in the picture, left to right, the row in its
 * middle whatever their number; how many there are, none once it is away. */
static int set_row(const TitleMarks *m, Place *row) {
	int n = 0, wide = 0;
	for (int i = 0; i < MARKS && m->rise < TITLE_MARKS_RISE; ++i) {
		SDL_Rect ink = ink_of(i);
		if (!(m->earned & sprites[i].bit) || !ink.w) continue;
		row[n++] = (Place){ i, ink, { 0, ROW_MIDDLE - ink.h / 2 - m->rise, ink.w, ink.h } };
		wide += ink.w;
	}
	int gap = GAP, room = CORE_W - 2 * MARGIN - wide;
	if (n > 1 && gap > room / (n - 1)) gap = room / (n - 1);
	int x = (CORE_W - wide - gap * (n - 1)) / 2;
	for (int k = 0; k < n; ++k) {
		row[k].at.x = x;
		x += row[k].at.w + gap;
	}
	return n;
}

void title_marks_draw(int x0, int y0, const TitleMarks *m) {
	Place row[MARKS];
	int n = set_row(m, row);
	/* (sliding out at the picture's top, a taller display's border over it) */
	SDL_Rect clip = { x0, y0, CORE_W, CORE_H };
	if (m->rise) gfx_clip(&clip);
	for (int k = 0; k < n; ++k) {
		const Place *p = &row[k];
		if ((m->fresh & sprites[p->mark].bit) && m->frame < ARRIVE && m->frame / 4 % 2) continue;
		rom_tiles(tiles_of(p->mark), T.copy_pal + (uint32_t)(sprites[p->mark].bank - FIRST_BANK) * 32,
			x0 + p->at.x - p->ink.x, y0 + p->at.y - p->ink.y, COLS, sprites[p->mark].rows, 0);
	}
	if (m->rise) gfx_clip(NULL);
}

int title_marks_shade(const TitleMarks *m, int y) {
	if (!m->earned || y >= SHADE_ROWS) return 0;
	return SHADE * (SHADE_ROWS - y) / SHADE_ROWS * (TITLE_MARKS_RISE - m->rise) / TITLE_MARKS_RISE;
}

void title_marks_describe(FILE *f, const TitleMarks *m) {
	Place row[MARKS];
	int n = set_row(m, row);
	fprintf(f, "markrow%s", n ? "" : " none");
	for (int k = 0; k < n; ++k)
		fprintf(f, " %s:%d,%d,%d,%d", sprites[row[k].mark].name, row[k].at.x, row[k].at.y, row[k].at.w, row[k].at.h);
	fputc('\n', f);
}
