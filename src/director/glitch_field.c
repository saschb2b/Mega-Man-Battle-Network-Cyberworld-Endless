/* Two places at once (docs/game/glitch-layer.md). The tears have addresses
 * on the map. Through each one the same floor shows in another area's
 * tiles, with the copy's pulse running out through the cuts. Everything
 * here reads the current frame, including when depth lighting draws it in
 * bands on several threads. */
#include "glitch_field.h"

#include <stdlib.h>

#include "gba_tiles.h"

/* Colours on the core's picture, red at the low end. */
#define INK    0x300D17u
#define BLUE   0x951E58u
#define PINK   0x981AFFu
#define CYAN   0xFFE030u
#define ICE    0xFFFFCEu

static uint32_t noise(uint32_t seed, int x, int y) {
	uint32_t h = seed ^ (uint32_t)x * 0x9E3779B9u ^ (uint32_t)y * 0x85EBCA6Bu;
	h = (h ^ h >> 16) * 0x7FEB352Du;
	return h ^ h >> 15;
}

/* Blend in sixteenths, leaving the layer byte for the display. */
static uint32_t mix(uint32_t a, uint32_t b, unsigned w) {
	unsigned rb = ((a & 0xFF00FFu) * (16 - w) + (b & 0xFF00FFu) * w) >> 4;
	unsigned g = ((a & 0xFF00u) * (16 - w) + (b & 0xFF00u) * w) >> 4;
	return (a & 0xFF000000u) | (rb & 0xFF00FFu) | (g & 0xFF00u);
}

/* Read only the tile rows that show through. The blocks occupy their
 * VRAM addresses in order, the later block winning where they overlap. */
static void tile(const AreaVram *g, unsigned e, int y, uint8_t out[8]) {
	if (!(e & 1023u)) return;
	unsigned at = (e & 1023u) * 32u + ((unsigned)y & 7u) * 4u;
	if (e & 0x800u) at ^= 28u;
	for (int b = 1; b >= 0; --b) {
		if (!g->tiles[b] || at < g->vram[b]) continue;
		unsigned off = at - g->vram[b];
		if (off + 4u > g->n[b]) continue;
		gba_tile_row4(g->tiles[b] + off, e, out);
		return;
	}
}

/* A missing pixel leaves the original underneath. Never fill a gap in
 * the real path or cut one in it, even where a look levels the stairs. */
static void borrow(const NetmapLook *l, int u, int v, const uint32_t *lut, const uint32_t *colours, uint32_t out[8]) {
	int x = u + 4 * l->tw, y = v + 4 * l->th;
	if (x < 0 || y < 0 || x >= 8 * l->tw || y >= 8 * l->th) return;
	int i = (y >> 3) * l->tw + (x >> 3);
	const AreaVram *g = &l->gfx;
	if (!((l->map[i] | l->map[i + l->tw * l->th]) & 1023u)) return;
	uint8_t lower[8] = { 0 }, upper[8] = { 0 };
	tile(g, l->map[i], y, lower);
	tile(g, l->map[i + l->tw * l->th], y, upper);
	for (int k = 0; k < 8; ++k) {
		unsigned index = upper[k] ? upper[k] : lower[k];
		if (!index) continue;
		if (colours) { out[k] = colours[index]; continue; }
		if (2 * index + 2 > g->npal) continue;
		unsigned c = gba_rd16(g->pal, 2 * index) & 0x7FFFu;
		out[k] = lut ? lut[c] : gba_shown(c);
	}
}

typedef struct {
	int left, right;          /* ends of the torn strip, relative to the copy */
	int look;
	int tooth;                /* a loose sliver beside the cut */
	unsigned light;
} Cut;

/* Break a patch along scan lines. The main shape stays put. A passing
 * pulse prises it open, changing which area shows beneath it. */
static Cut cut_at(const GlitchField *f, int col, int row, int dy) {
	int n = f->n;
	uint32_t h = noise(f->seed, col, row);
	int cx = col * 128 + (row & 1) * 64 + (int)(h & 31) - 16;
	int cy = row * 48 + (int)(h >> 5 & 7) - 4;
	int dist = abs(cx) + 2 * abs(cy);
	unsigned phase = f->tick * 2u + 4096u - (unsigned)dist;
	unsigned light = (phase & 255) < 64 ? 64 - (phase & 63) : 0;
	int width = 10 + f->strength * 2 / 5 + (int)(h >> 8 & 15) + (int)light / 5 - 2 * abs(dy - cy);
	uint32_t line = noise(h, dy >> 2, 0);
	int dx = (int)(line & 15) - 8;
	if ((line >> 4 & 3) == 0) dx *= 3;
	if (f->surge) dx += ((int)(noise(line, dy >> 1, (int)(f->tick >> 2)) & 7) - 4) * f->surge;
	int look = n ? (int)(((h >> 16) + (phase >> 8)) % (unsigned)n) : -1;
	if (look == f->shown && n > 1) look = (look + 1) % n;
	return (Cut){ cx + dx - width, cx + dx + width, look, (int)(line >> 8 & 15), light };
}

/* Bright cut, dark keyline, a few loose pixels of the other colour. */
static uint32_t seam(uint32_t c, const Cut *cut, int x, int y) {
	if (cut->right < cut->left) return c;
	int a = x - cut->left, b = cut->right - x;
	int d = a < b ? a : b;
	uint32_t edge = a < b ? CYAN : PINK;
	if (d >= 4) return c;
	if (d == 0 || d == 1) return mix(c, cut->light > 40 ? ICE : edge, 15);
	if (d == -1 || d == -2) return mix(c, INK, 14);
	if (d >= 2) return mix(c, edge, 6);
	if (cut->tooth > 6 && d < -5 && d > -cut->tooth - 6 && !(y & 3)) return mix(c, a < b ? PINK : CYAN, 13);
	return c;
}

/* A trail of broken data in the void. The further in, the more of the
 * sky drops out. Its pattern stays visible behind the missing rows. */
typedef struct { int u, length, v; unsigned shade; uint32_t hue; } Trail;

static Trail trail_at(const GlitchField *f, int y) {
	uint32_t h = noise(f->seed, y >> 3, 83);
	int u = (int)(((h >> 8) + ((h & 1) ? f->tick : 0u - f->tick) / 2) & 255);
	int v = (y & 7) - (int)(h >> 1 & 3);
	bool alive = (int)(h >> 16 & 127) < f->strength;
	unsigned shade = 2 + (unsigned)(f->strength * 12 / 75);
	if (shade > 14) shade = 14;
	return (Trail){ u, 10 + (int)(h >> 4 & 31), alive ? v : -1, shade, h & 8 ? CYAN : PINK };
}

static uint32_t sky(const Trail *s, uint32_t c, int x) {
	int u = (x + s->u) & 255, v = s->v;
	c = mix(c, 0x510C1Bu, s->shade);
	if (v < 0 || v > 3) return c;
	if (u < 3 && v < 3) return mix(c, s->hue, 14);
	if (u >= 6 && u < s->length && v == 1) return mix(c, s->hue, 11);
	if (u < s->length + 8 && v >= 2) return mix(c, BLUE, 6);
	if ((u >> 2) == 29 && v == 0) return mix(c, CYAN, 9);
	return c;
}

/* Data streaming up at the copy. A few shards separate from the columns,
 * climbing at different speeds on either side of the silhouette. */
static uint32_t stream(const GlitchField *f, uint32_t c, int x, int y) {
	int u = abs(x);
	if (u > 47 || y > 6 || y < -81) return c;
	uint32_t h = noise(f->seed, x >> 2, 327);
	int v = y + 11 - (u >> 1);
	if (v > 0 || v <= -80) return c;
	unsigned glow = (unsigned)(80 + v) * (unsigned)(48 - u);
	uint32_t hue = x < 0 ? CYAN : PINK;
	c = mix(c, BLUE, glow >> 9);
	unsigned t = ((unsigned)v + f->tick * (1 + (h >> 24 & 1)) / 2 + h) & 127;
	if (t > 39 || v < -48 - (int)(h >> 11 & 31)) return c;
	if (u < 32 && (x & 3) == 1) return mix(c, hue, 11 - t / 4);
	if (t < 3 && (x & 3) != 0) return mix(c, t == 0 ? ICE : hue, 15);
	if (t < 14 && u < 30) return mix(c, hue, 4);
	return c;
}

/* A broken diamond at the copy's feet and its signal running out along
 * the floor. A wave can pass underneath anyone standing on it. */
static uint32_t pulse(const GlitchField *f, uint32_t c, int x, int y) {
	int r = abs(x) + 2 * abs(y);
	if (r > HEART_REACH) return c;
	unsigned t = (f->tick * 2 - (unsigned)r) & 255;
	if (r <= 53) {
		unsigned arc = (unsigned)((x < 0) != (y < 0) ? abs(x) : r - abs(x)) + f->tick;
		if (r < 30) return mix(c, (y & 1) ? INK : BLUE, 12);
		if (r < 32) return mix(c, CYAN, 11);
		if (r < 36) return mix(c, (arc & 31) < 9 ? ICE : CYAN, 16);
		if (r < 41) return mix(c, INK, 14);
		if (r < 47 && (arc & 31) < 22) return mix(c, PINK, 16);
		if (r > 49 && (arc & 31) < 5) return mix(c, ICE, 16);
	}
#if HEART_REACH != 448
#error update pulse/echo reciprocal constants for HEART_REACH
#endif

	if (t < 44) {
		unsigned w = ((44u - t) * (unsigned)(HEART_REACH - r) * 6809u) >> 23;
		c = mix(c, t < 4 ? ICE : t < 14 ? CYAN : PINK, w);
	}
	return c;
}

typedef struct {
	const GlitchField *f;
	const uint32_t *lut;
	uint32_t *map, *sky;
	const uint8_t *mask;
	int x0, y;
	Trail trail;
} Line;

/* A quieter echo crosses the spaces between platforms. Leave breaks in
 * it, so it never looks like a continuous walkway through the sky. */
static uint32_t echo(const GlitchField *f, uint32_t c, int x, int y) {
	int r = abs(x) + 2 * abs(y);
	unsigned t = (f->tick * 2 - (unsigned)r) & 255;
	if (r > HEART_REACH || t >= 26 || ((x + y) & 31) < 8) return c;
	unsigned w = ((26u - t) * (unsigned)(HEART_REACH - r) * 11523u) >> 24;
	return mix(c, t < 3 ? CYAN : BLUE, w);
}

/* Cool the bright tiles without losing the detail of a dark one. */
static uint32_t through(uint32_t c, uint32_t art, int v, bool turn) {
	if (art && turn) art = (art & 0xFF000000u) | ((art & 0xFFFFu) << 8) | (art >> 16 & 0xFFu);
	c = art ? mix(c, art, (art & 0xF0F0F0u) == 0xF0F0F0u ? 9 : 13) : mix(c, BLUE, 7);
	return mix(c, BLUE, (v & 3) ? 2 : 5);
}

/* On the PSP, spend the frame on the open cuts, the pulse and the
 * circuit itself. Keep the sky and the undamaged floor in their native
 * colours. Only the leading edge of each wave needs a row there. */
static void crest(const Line *line, int width) {
	const GlitchField *f = line->f;
	int centre = f->sx - line->x0, dy = line->y - f->sy;
	int edge = (int)(f->tick * 2 & 255) - 2 * abs(dy);
	for (int d = edge; d < HEART_REACH - 2 * abs(dy); d += 256) {
		if (d < 0) continue;
		for (int sign = -1; sign <= 1; sign += 2)
			for (int k = 0; k < 5; ++k) {
				int x = centre + sign * (d - k);
				if (x >= 0 && x < width && line->mask[x] == 1)
					line->map[x] = mix(line->map[x], k < 2 ? CYAN : PINK, 10);
			}
	}
	int r = 53 - 2 * abs(dy);
	int start = centre - r;
	for (int x = start > 0 ? start : 0; x <= centre + r && x < width; ++x)
		if (line->mask[x] == 1) line->map[x] = pulse(f, line->map[x], x - centre, dy);
}

static void draw_span(const Line *line, const Cut *cut, int x0, int x1) {
	const GlitchField *f = line->f;
	int dy = line->y - f->sy, v = line->y + f->y;
	const uint32_t *colours = !line->lut && f->colours && cut->look >= 0 ? f->colours + 256 * cut->look : NULL;
	int aligned = f->x + line->x0 + (f->n ? 4 * f->looks->tw : 0);
	unsigned floor_dark = (unsigned)f->strength / 17u;
	for (int x = x0; x < x1;) {
		int at = (aligned + x) & 7, stop = x + 8 - at;
		if (stop > x1) stop = x1;
		uint32_t paint[8] = { 0 };
		int dx = x + line->x0 - f->sx;
		if (cut->look >= 0 && dx <= cut->right && dx + 8 > cut->left)
			borrow(&f->looks[cut->look], f->x + x + line->x0 - at + ((dy & 8) ? f->slip : 0), v, line->lut, colours, paint);
		for (; x < stop; ++x, ++at, ++dx) {
			int part = line->mask ? line->mask[x] : line->map[x] ? 1 : 3;
			if (f->sparse) {
				if (part != 1) continue;
				if (dx <= cut->left + 1 || dx >= cut->right - 1) line->map[x] = seam(line->map[x], cut, dx, dy);
				else if (paint[at]) line->map[x] = paint[at];
			} else if (part == 3) {
				uint32_t *p = line->sky ? line->sky + x : line->map + x;
				*p = stream(f, echo(f, sky(&line->trail, *p, dx), dx, dy), dx, dy);
			} else if (part == 1) {
				uint32_t c = mix(line->map[x], INK, floor_dark);
				if (dx >= cut->left && dx <= cut->right) c = through(c, paint[at], v, f->turn && (dy & 8));
				c = pulse(f, seam(c, cut, dx, dy), dx, dy);
				line->map[x] = stream(f, c, dx, dy);
			}
		}
	}
}

static void draw_cut(const Line *line, const Cut *cut, int x0, int x1) {
	const GlitchField *f = line->f;
	if (f->sparse) {
		int left = cut->left + f->sx - line->x0, right = cut->right + f->sx - line->x0;
		if (left >= right) return;
		if (x0 < left - 1) x0 = left - 1;
		if (x1 > right + 2) x1 = right + 2;
	}
	draw_span(line, cut, x0, x1);
}

/* Each broken arm ends in a vertical shaft, split into packets climbing
 * out of a socket. Draw only the narrow columns they occupy, even on a
 * wide window. Both rise on the beat of the copy's outgoing wave. */
static uint32_t shaft(uint32_t c, uint32_t hue, int x, int y, unsigned tick) {
	int u = abs(x), r = u + 2 * abs(y);
	if (r <= 20) {
		if (r >= 18) return mix(c, INK, 15);
		if (r >= 14) return mix(c, hue, 16);
		c = mix(c, INK, 13);
	}
	if (y > 0) return c;
	unsigned t = (tick + (unsigned)y) & 63;
	int w = 4 + (int)(noise(tick >> 3, y >> 2, 0) & 3);
	if (u > w + 4) return c;
	if (u > w) return mix(c, hue, 3);
	if (t < 3) return mix(c, ICE, 16);
	if (u == w || u == 0) return mix(c, hue, 13);
	return mix(c, hue, t < 12 ? 10 : 5);
}

static void arms(const Line *line, int width) {
	const GlitchField *f = line->f;
	for (int k = 0; k < 2; ++k) {
		int y = line->y - f->sy - f->tip[k].y;
		if (y > 10 || y < -90) continue;
		int centre = f->sx + f->tip[k].x - line->x0;
		int r = y < -10 ? 11 : 20;
		int start = centre - r, end = centre + r + 1;
		for (int x = start > 0 ? start : 0; x < width && x < end; ++x) {
			int part = line->mask ? line->mask[x] : line->map[x] ? 1 : 3;
			if (part != 1 && part != 3) continue;
			uint32_t *p = (part == 3 && line->sky ? line->sky : line->map) + x;
			*p = shaft(*p, k ? PINK : CYAN, x - centre, y, f->tick);
		}
	}
}

/* A charge jumps from each broken end into the copy just before the
 * wave leaves its feet. Each bolt has eight short, jagged segments. */
static void spark(const GbaWindow *win, const uint8_t *mask, int x, int y, uint32_t hue, unsigned light) {
	x -= win->x0;
	y -= win->y0;
	if (x < 0 || x >= win->w || y < 0 || y >= win->h) return;
	int i = y * win->stride + x;
	if (mask && mask[i] != 1 && mask[i] != 3) return;
	uint32_t *p = (win->sky && !win->map[i] ? win->sky : win->map) + i;
	*p = mix(*p, hue, light);
}

static void charge(const GlitchField *f, const GbaWindow *win, const uint8_t *mask, int k) {
	unsigned age = (f->tick + 36) & 127;
	if (age >= 40) return;
	uint32_t hue = k ? PINK : CYAN;
	int tx = f->tip[k].x, ty = f->tip[k].y - 28;
	int px = tx, py = ty;
	for (int j = 1; j <= 8; ++j) {
		uint32_t h = noise(f->tick >> 3, k, j);
		int x = tx * (8 - j) / 8, y = ty + (-16 - ty) * j / 8;
		if (j < 8) { x += (int)(h & 15) - 8; y += (int)(h >> 8 & 15) - 8; }
		int dx = x - px, dy = y - py, n = abs(dx) + abs(dy);
		unsigned t = age - 3u * (unsigned)(j - 1);
		for (int i = 0; t <= 16 && i < n; ++i) {
			int u = f->sx + px + dx * i / n, v = f->sy + py + dy * i / n;
			spark(win, mask, u, v + 1, hue, 11);
			spark(win, mask, u + 1, v, hue, 9);
			spark(win, mask, u, v, t < 6 ? ICE : hue, 16 - t / 2);
		}
		px = x; py = y;
	}
}

void glitch_field_draw(const GlitchField *f, const GbaWindow *win, const uint8_t *mask, const uint32_t *lut) {
	for (int j = 0; j < win->h; ++j) {
		int offset = j * win->stride;
		Line line = { f, lut, win->map + offset, win->sky ? win->sky + offset : NULL,
			mask ? mask + offset : NULL, win->x0, win->y0 + j };
		/* Round to the nearest strip even above the copy (negative y). */
		int dy = line.y - f->sy, row = (dy + 24 + 48 * 128) / 48 - 128;
		line.trail = trail_at(f, dy);
		int start = win->x0 - f->sx + 64 - (row & 1) * 64;
		for (int x = 0; x < win->w;) {
			int col = (x + start) >> 7, end = (col + 1) * 128 - start;
			Cut cut = cut_at(f, col, row, dy);
			draw_cut(&line, &cut, x, end < win->w ? end : win->w);
			x = end;
		}
		if (f->sparse) crest(&line, win->w);
		if (f->arms) arms(&line, win->w);
	}
	if (f->arms)
		for (int k = 0; k < 2; ++k) charge(f, win, mask, k);
}
