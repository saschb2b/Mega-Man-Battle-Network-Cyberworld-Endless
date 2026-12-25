/* voxel.h's picture at the output's scale: the world's pixels whole, the
 * sky behind them and the glow over them smooth (docs/engine/voxel.md, The
 * picture). */
#include "voxel.h"

#include <string.h>

#define SCALES 8

static void (*bands)(VoxBand band, int rows, void *ctx);

void voxel_bands(void (*run)(VoxBand band, int rows, void *ctx)) { bands = run; }

void voxel_in_bands(VoxBand band, int rows, void *ctx) {
	if (bands) bands(band, rows, ctx);
	else band(0, rows, ctx);
}

/* One of a pixel's columns (or rows) at the output's scale: between it and
 * the one after it, or (`before`) the one before it and it, so far toward
 * the second, of 256 */
typedef struct { bool before; unsigned part; } Tap;

typedef struct { const VoxPicture *p; int scale; uint32_t *out; Tap tap[SCALES]; } Draw;

/* Two colours, `part` of 256 of the second */
static inline uint32_t mixed(uint32_t a, uint32_t b, unsigned part) {
	uint32_t rb = ((a & 0xFF00FFu) * (256u - part) + (b & 0xFF00FFu) * part) >> 8 & 0xFF00FFu;
	return rb | (((a >> 8 & 0xFFu) * (256u - part) + (b >> 8 & 0xFFu) * part) & 0xFF00u);
}

/* Light over light: `g` added to what of `c` is left to white */
static inline uint32_t over(uint32_t c, uint32_t g) {
	uint32_t out = 0;
	for (int s = 0; s < 24; s += 8) {
		unsigned a = c >> s & 0xFFu, b = g >> s & 0xFFu;
		out |= (a + b * (255u - a) / 255u) << s;
	}
	return out;
}

/* A smooth layer's row at the output's row `k` of the frame's row `y`, still 240 wide */
static void row_between(const uint32_t *layer, int y, Tap t, uint32_t row[VOX_W]) {
	int a = t.before ? y - 1 : y, b = t.before ? y : y + 1;
	if (a < 0) a = 0;
	if (b >= VOX_H) b = VOX_H - 1;
	const uint32_t *ra = &layer[a * VOX_W], *rb = &layer[b * VOX_W];
	for (int x = 0; x < VOX_W; ++x) row[x] = ra[x] == rb[x] ? ra[x] : mixed(ra[x], rb[x], t.part);
}

static inline uint32_t between(const uint32_t row[VOX_W], int x, Tap t) {
	uint32_t a = row[t.before && x ? x - 1 : x], b = row[t.before || x + 1 >= VOX_W ? x : x + 1];
	return a == b ? a : mixed(a, b, t.part);
}

/* What the frame's row `y` needs of the smooth layers */
static bool row_has(const uint32_t *layer, int y0, int y1, bool none) {
	for (int i = (y0 < 0 ? 0 : y0) * VOX_W, end = (y1 >= VOX_H ? VOX_H : y1 + 1) * VOX_W; i < end; ++i)
		if ((layer[i] == 0) == none) return true;
	return false;
}

static void draw_line(const Draw *d, int y, int k, bool sky, bool glow, uint32_t *out) {
	uint32_t s[VOX_W], g[VOX_W];
	const uint32_t *lit = &d->p->lit[y * VOX_W];
	if (sky) row_between(d->p->sky, y, d->tap[k], s);
	if (glow) row_between(d->p->glow, y, d->tap[k], g);
	for (int x = 0; x < VOX_W; ++x, out += d->scale) {
		bool shines = glow && (g[x] || (x && g[x - 1]) || (x + 1 < VOX_W && g[x + 1]));
		for (int i = 0; i < d->scale; ++i) {
			uint32_t c = lit[x] ? lit[x] : between(s, x, d->tap[i]);
			out[i] = 0xFF000000u | (shines ? over(c, between(g, x, d->tap[i])) : c);
		}
	}
}

static void draw_rows(int from, int to, void *ctx) {
	const Draw *d = ctx;
	size_t wide = (size_t)(VOX_W * d->scale);
	for (int y = from; y < to; ++y) {
		bool sky = d->p->skies && row_has(d->p->lit, y, y, true), glow = d->p->glows && row_has(d->p->glow, y - 1, y + 1, false);
		uint32_t *out = d->out + (size_t)(y * d->scale) * wide;
		for (int k = 0; k < d->scale; ++k, out += wide) {
			if (k && !sky && !glow) memcpy(out, out - wide, wide * sizeof *out);
			else draw_line(d, y, k, sky, glow, out);
		}
	}
}

uint32_t voxel_pixel(const VoxPicture *p, int at) {
	uint32_t c = p->lit[at];
	return c && p->glows ? 0xFF000000u | over(c, p->glow[at]) : c;
}

void voxel_draw(const VoxPicture *p, int scale, uint32_t *out) {
	Draw d = { p, scale < 1 ? 1 : scale > SCALES ? SCALES : scale, out, { { false, 0 } } };
	for (int i = 0; i < d.scale; ++i) {
		/* (how far its middle is from the pixel's, of 256) */
		int far = (2 * i + 1 - d.scale) * 128 / d.scale;
		d.tap[i] = (Tap){ far < 0, (unsigned)(far < 0 ? 256 + far : far) };
	}
	voxel_in_bands(draw_rows, VOX_H, &d);
}
