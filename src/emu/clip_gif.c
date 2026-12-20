#include "clip_gif.h"

#include "battle_tape.h"
#if CW_BATTLE_CLIPS
#include <stdlib.h>
#include <string.h>

#include "emu.h"

#define PIXELS (EMU_W * EMU_H)
#define SLOTS 8192u
struct ClipGif {
	FILE *file;
	bool first;
	uint32_t last[PIXELS];
	uint8_t index[PIXELS], map[32768], palette[256][3];
	uint32_t key[SLOTS];
	uint16_t value[SLOTS];
	uint8_t block[255];
	unsigned used, bits, pending;
};

static void byte(FILE *f, unsigned b) { fputc((int)(b & 255), f); }
static void word(FILE *f, unsigned w) { byte(f, w); byte(f, w >> 8); }

ClipGif *clip_gif_open(FILE *file) {
	ClipGif *g = calloc(1, sizeof *g);
	if (!g) return NULL;
	g->file = file;
	g->first = true;
	fwrite("GIF89a", 1, 6, file);
	word(file, EMU_W);
	word(file, EMU_H);
	/* Local palettes. Loop the battle when it ends. */
	static const char loop[] = "\x70\0\0\x21\xFF\x0BNETSCAPE2.0\x03\x01\0\0\0";
	fwrite(loop, 1, sizeof loop - 1, file);
	return g;
}

static void flush(ClipGif *g) {
	if (!g->used) return;
	byte(g->file, g->used);
	fwrite(g->block, 1, g->used, g->file);
	g->used = 0;
}

static void code(ClipGif *g, unsigned value, unsigned width) {
	g->pending |= value << g->bits;
	g->bits += width;
	while (g->bits >= 8) {
		g->block[g->used++] = (uint8_t)g->pending;
		if (g->used == sizeof g->block) flush(g);
		g->bits -= 8;
		g->pending >>= 8;
	}
}

/* GIF LZW. Each dictionary entry extends a previous string by one pixel.
 * The decoder learns that entry one output code later. */
static void image(ClipGif *g, int left, int top, int right, int bottom, unsigned depth) {
	unsigned clear = 1u << depth, next = clear + 2, width = depth + 1;
	memset(g->value, 0, sizeof g->value);
	byte(g->file, depth);
	code(g, clear, width);
	unsigned prefix = g->index[top * EMU_W + left];
	for (int y = top; y <= bottom; ++y) {
		for (int x = left + (y == top); x <= right; ++x) {
			unsigned pixel = g->index[y * EMU_W + x];
			unsigned k = (prefix << 8) | pixel;
			unsigned slot = (k * 2654435761u) >> 19;
			while (g->value[slot] && g->key[slot] != k) slot = (slot + 1) & (SLOTS - 1);
			if (g->value[slot]) { prefix = g->value[slot]; continue; }
			code(g, prefix, width);
			if (next == (1u << width) && width < 12) ++width;
			if (next < 4096) {
				g->key[slot] = k;
				g->value[slot] = (uint16_t)next++;
			} else {
				code(g, clear, width);
				memset(g->value, 0, sizeof g->value);
				next = clear + 2;
				width = depth + 1;
			}
			prefix = pixel;
		}
	}
	code(g, prefix, width);
	if (next == (1u << width) && width < 12) ++width;
	code(g, clear + 1, width);
	if (g->bits) code(g, 0, 8 - g->bits);
	flush(g);
	byte(g->file, 0);
}

/* Index zero leaves the previous frame visible. Keep the GBA's colours
 * exactly while they fit, then map only the surplus to the nearest ink. */
static uint8_t colour(ClipGif *g, uint32_t p, unsigned *n) {
	unsigned key = ((p >> 3) & 31) | ((p >> 6) & 992) | ((p >> 9) & 31744);
	if (g->map[key]) return g->map[key];
	int r = (uint8_t)p, green = (uint8_t)(p >> 8), b = (uint8_t)(p >> 16);
	unsigned index = *n;
	if (index < 256) {
		g->palette[index][0] = (uint8_t)r;
		g->palette[index][1] = (uint8_t)green;
		g->palette[index][2] = (uint8_t)b;
		++*n;
	} else {
		int best = 3 * 256 * 256;
		for (unsigned i = 1; i < 256; ++i) {
			int dr = r - g->palette[i][0], dg = green - g->palette[i][1], db = b - g->palette[i][2];
			int dist = dr * dr + dg * dg + db * db;
			if (dist < best) { best = dist; index = i; }
		}
	}
	return g->map[key] = (uint8_t)index;
}

bool clip_gif_frame(ClipGif *g, const uint32_t *pixels, unsigned delay_cs) {
	int left = EMU_W, top = EMU_H, right = 0, bottom = 0;
	unsigned n = 1;
	memset(g->map, 0, sizeof g->map);
	for (int y = 0; y < EMU_H; ++y) {
		for (int x = 0; x < EMU_W; ++x) {
			int i = y * EMU_W + x;
			if (!g->first && pixels[i] == g->last[i]) { g->index[i] = 0; continue; }
			g->last[i] = pixels[i];
			g->index[i] = colour(g, pixels[i], &n);
			if (x < left) left = x;
			if (x > right) right = x;
			if (y < top) top = y;
			bottom = y;
		}
	}
	g->first = false;
	if (n == 1) left = top = 0;   /* transparent beat */
	unsigned depth = 2;
	while ((1u << depth) < n) ++depth;
	FILE *f = g->file;
	fwrite("\x21\xF9\x04\x05", 1, 4, f);
	word(f, delay_cs);
	fwrite("\0\0\x2C", 1, 3, f);
	word(f, left);
	word(f, top);
	word(f, right - left + 1);
	word(f, bottom - top + 1);
	byte(f, 0x80 | (depth - 1));
	fwrite(g->palette, 3, 1u << depth, f);
	image(g, left, top, right, bottom, depth);
	return !ferror(f);
}

bool clip_gif_end(ClipGif *g) {
	bool ok = fputc(0x3B, g->file) != EOF && !ferror(g->file);
	free(g);
	return ok;
}
#endif
