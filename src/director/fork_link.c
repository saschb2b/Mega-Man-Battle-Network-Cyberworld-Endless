/* The foot of ROUTE's bracket. A way on winds into the Net link as
 * on the field. A trip back lands on the blue ring instead. */
#include "fork_link.h"

#include <stdlib.h>

#include "bytes.h"
#include "fork_panel.h"
#include "gfx.h"
#include "hp_tiles.h"
#include "lcd_canvas.h"
#include "platform.h"

enum { W = 56, H = 32, X = W / 2, Y = H - 10 };
enum { RX = 16, RY = 6, INKS = 16, ARM = INKS - HP_LINK_STEPS, EDGE = ARM - 1, NIGHT = EDGE - 1 };
#define SKY 0xFF081031u

/* Sample the two openings once. The floating-point spiral stays off
 * the frame path. The whole effect lives on this little patch of sky. */
static uint8_t aperture[2][2 * RY + 1][2 * RX + 1];
static void openings(void) {
	for (int y = -RY; y <= RY; ++y)
		for (int x = -RX; x <= RX; ++x) {
			int ink = hp_link_ink(x * 1.24, y * 1.75, true);
			if (ink < NIGHT) continue;
			int d = x * x + 6 * y * y;
			int ring = d < 16 ? NIGHT : ARM + (d / 38) % HP_LINK_STEPS;
			aperture[0][RY + y][RX + x] = ink;
			aperture[1][RY + y][RX + x] = ink == EDGE ? EDGE : ring;
		}
}

/* The light that comes through the opening belongs to the row. */
static uint32_t light(int kind) {
	switch (kind) {
	case WAY_DARK: case WAY_LEGEND: return 0xFFDA5BFF;
	case WAY_UNDERNET: return 0xFFFF8139;
	case WAY_SPECIAL: return 0xFF5AFF91;
	case WAY_GLITCH: case WAY_CROSSTALK: return 0xFFFF60BC;
	default: return 0xFF42E7FF;
	}
}

static uint32_t mix(uint32_t a, uint32_t b, int k) {
	unsigned rb = ((a & 0xFF00FF) * (32 - k) + (b & 0xFF00FF) * k) >> 5;
	unsigned g = ((a & 0x00FF00) * (32 - k) + (b & 0x00FF00) * k) >> 5;
	return 0xFF000000u | (rb & 0xFF00FF) | (g & 0x00FF00);
}

static void colours(uint32_t *ink, int kind, int phase) {
	static const uint32_t blue[HP_LINK_STEPS] = {
		0xFF8BFFFF, 0xFF18BDFF, 0xFF1063DE, 0xFF10399C, 0xFF1852BD, 0xFF2194FF
	};
	uint8_t pal[32];
	hp_link_colours(pal, phase);
	for (int i = NIGHT; i < INKS; ++i) {
		ink[i] = bgr555(get16(pal + 2 * i));
		if (i >= ARM && kind == WAY_BACK) ink[i] = blue[(i - ARM + phase) % HP_LINK_STEPS];
		else if (i > ARM && kind != WAY_LINE && !WAY_SHUT(kind)) ink[i] = mix(ink[i], light(kind), 11);
	}
}

/* Rising fragments catch the light, then fade. */
static void fragments(uint32_t px[H][W], int kind, int step) {
	for (int i = 0; i < 10; ++i) {
		int age = (step + i * 7) % 20;
		int x = X + (i & 1 ? 1 : -1) * (5 + i * 13 % 20);
		int y = Y - 2 - (kind == WAY_BACK ? 19 - age : age);
		uint32_t c = light(kind);
		if ((kind == WAY_GLITCH || kind == WAY_CROSSTALK) && i % 2) c = light(WAY_LINE);
		px[y][x] = mix(SKY, c, 30 - abs(10 - age) * 2);
		px[y + 1][x] = mix(SKY, c, 14 - abs(10 - age));
		if (age == 10 && i % 3 == 0) {
			px[y - 1][x] = px[y][x - 1] = px[y][x + 1] = c;
			px[y][x] = 0xFFFFFFFF;
		}
	}
}

static void paint(uint32_t px[H][W], int kind, int step, int tear) {
	uint32_t ink[INKS], glow = light(kind);
	colours(ink, kind, step / 2);
	int breathe = abs(step % 12 - 6);
	for (int v = 0; v < H; ++v) {
		int y = v - Y;
		for (int u = 0; u < W; ++u) {
			int x = abs(u - X), d = x * x + 6 * y * y;
			int i = x <= RX && abs(y) <= RY ? aperture[kind == WAY_BACK][y + RY][u - X + RX] : 0;
			int heat = 13 - d / 70;
			uint32_t c = mix(SKY, 0xFF1852BD, heat > 0 ? heat : 0);
			if (y >= -7 && ((y + 7) % 6 == 0 || x == y + 20)) c = 0xFF225690;
			if (d < 385) c = mix(0xFF182F8E, glow, 12 - breathe);
			if (d < 320) c = y < 0 ? 0xFF182363 : 0xFF2359BC;
			if (i) c = ink[i];
			if (i == EDGE && (x + step + (u < X ? 4 : 0)) % 10 < 4) c = 0xFFFFFFFF;
			if (y <= 1 && x < 8 && y >= -14 && !WAY_SHUT(kind)) {
				int power = 29 - 3 * x + y - breathe;
				if (power > 0) c = mix(c, glow, power);
			}
			px[v][u] = c;
		}
	}
	/* Two scanlines slip in opposite directions with the Glitch row. */
	if (tear) {
		SDL_memmove(&px[Y - 4][X - RX + tear], &px[Y - 4][X - RX], (2 * RX + 1) * sizeof(uint32_t));
		SDL_memmove(&px[Y + 2][X - RX - tear], &px[Y + 2][X - RX], (2 * RX + 1) * sizeof(uint32_t));
	}
	fragments(px, kind, step);
}

/* One small texture for the whole opening, updated every four frames.
 * A new selection or a tear shows immediately. Both halves of the
 * closing screen can use the same picture. */
static bool copy_link(SDL_Rect dst, int kind, int step, int tear, uint32_t px[H][W]) {
	static SDL_Texture *tex;
	static int lost, last = -1, last_kind, last_tear;
	static unsigned generation;
	if (gfx_in_memory()) return false;
	if (lost != P.textures_lost || !tex) {
		if (tex) SDL_DestroyTexture(tex);
		tex = SDL_CreateTexture(P.renderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, W, H);
		if (!tex) return false;
		last = -1;
		lost = P.textures_lost;
	}
	if (step != last || kind != last_kind || tear != last_tear || generation != lcd_canvas_gen()) {
		paint(px, kind, step, tear);
		lcd_canvas_pixels(px[0], W * H);
		if (SDL_UpdateTexture(tex, NULL, px, sizeof px[0]) != 0) return false;
		last = step;
		last_kind = kind;
		last_tear = tear;
		generation = lcd_canvas_gen();
	}
	return SDL_RenderCopy(P.renderer, tex, NULL, &dst) == 0;
}

int fork_link(SDL_Rect s, int kind, int t, int tear) {
	static uint32_t px[H][W];
	SDL_Rect dst = { s.x + s.w / 2 - X, s.y + s.h - H, W, H };
	fill_rect(s.x, s.y, s.w, s.h, rgba(8, 16, 49, 255));
	if (!aperture[0][RY][RX]) openings();
	if (copy_link(dst, kind, t / 4, tear, px)) return dst.y + Y;
	/* Drawing into memory, or no streaming textures. */
	paint(px, kind, t / 4, tear);
	for (int y = 0; y < H; ++y)
		for (int x = 0; x < W; ) {
			uint32_t c = px[y][x];
			int first = x++;
			while (x < W && px[y][x] == c) ++x;
			fill_rect(dst.x + first, dst.y + y, x - first, 1, rgba(c >> 16, c >> 8, c, 255));
		}
	return dst.y + Y;
}
