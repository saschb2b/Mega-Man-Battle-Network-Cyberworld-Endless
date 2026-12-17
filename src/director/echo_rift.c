/* Two versions of the same map, pulling apart between the speakers.
 * Work on a scanline of the finished picture. The core, the layer
 * flags, the HP plate and the dialogue itself stay untouched. */
#include "director_echo.h"

#include <stdlib.h>
#include <string.h>

#include "emu.h"

static uint32_t ink(unsigned r, unsigned g, unsigned b) {
	return r | (g << 8) | (b << 16);
}

/* Alpha in 256ths. The high byte always belongs to the source pixel. */
static uint32_t tint(uint32_t c, uint32_t light, unsigned a) {
	unsigned rb = ((c & 0xFF00FFu) * (256 - a) + (light & 0xFF00FFu) * a) >> 8;
	unsigned g = ((c & 0xFF00u) * (256 - a) + (light & 0xFF00u) * a) >> 8;
	return (c & 0xFF000000u) | (rb & 0xFF00FFu) | (g & 0xFF00u);
}

/* A stepped fault. Its elbow passes between their hands, leaving the
 * walkable panels in register on the player's side. */
static int fault(int y) {
	static const int8_t turns[] = { 27, 19, 21, 13, 5, 9, 1, -3, 3, -5, -2, -10, -18 };
	if (y >= 96) y = 191 - y;
	int i = y / 8;
	return turns[i] + (turns[i + 1] - turns[i]) * (y % 8) / 8;
}

static uint32_t gap(int d, int width, int y, int pulse, bool bright) {
	int rim = width - abs(d);
	uint32_t near = bright ? ink(76, 255, 166) : ink(39, 234, 255);
	uint32_t far = bright ? ink(134, 255, 244) : ink(217, 101, 255);
	if (rim == 0) return d < 0 ? near : far;
	if (rim == 1) return ink(231, 254, 255);
	if (rim == 2) return d < 0 ? ink(9, 109, 211) : ink(106, 52, 226);
	/* Flecks travel in opposite directions inside the split. */
	int t = y + (d < 0 ? pulse : -pulse) + d * 13 + 192;
	if (t % 32 < 2) return d < 0 ? near : far;
	if ((t + 8) % 16 < 2) return ink(49, 59, 140);
	return bright ? ink(11, 42, 75) : ink(12, 9, 58);
}

static uint32_t shard(uint32_t c, int d, int y, int pulse) {
	int a = abs(d);
	int t = (y + (d < 0 ? pulse : -pulse) + 128) >> 2;
	if ((t & 3) == 0 && a >= 6 && a < 11)
		return d < 0 ? ink(95, 250, 255) : ink(234, 178, 255);
	if (((t + 3) & 7) == 0 && a > 9 && (y & 3) == 1)
		return tint(c, ink(171, 209, 255), 204);
	return c;
}

/* The far Net is out of phase. Slide its bands by different amounts,
 * but keep the same landmarks visible on either side of the break. */
static uint32_t shifted(const uint32_t *row, int x, int shift, unsigned far_a) {
	int u = x + shift;
	if ((unsigned)u >= (unsigned)EMU_W) u = x;
	uint32_t c = row[u];
	unsigned r = (((c & 255u) * 3u + (c >> 16 & 255u)) * 52429u) >> 18;
	unsigned g = (((c >> 8 & 255u) * 3u) >> 2) + 8u;
	unsigned b = (((c >> 16 & 255u) * 5u) >> 3) + 92u;
	return tint(ink(r, g, b), ink(37, 13, 111), far_a);
}

void echo_rift(uint32_t *pixels, int player, int copy, int pulse, int strength, bool bright, int height) {
	int dir = copy > player ? 1 : -1, middle = (player + copy) / 2;
	uint32_t row[EMU_W];
	int wave = 16 - abs((pulse & 31) - 16);
	for (int y = 0; y < height; ++y) {
		uint32_t *dst = pixels + y * EMU_W;
		memcpy(row, dst, sizeof row);
		int center = middle + dir * fault(y);
		int width = 4 + (abs(y - 58) >> 4) + (wave + (y & 7)) / 12 + (bright ? 2 : 0);
		int band = (y + (pulse >> 1)) & 31;
		int shift = dir * (band < 3 ? 10 : band < 7 ? -3 : 4);
		unsigned far_a = (y & 3) == 0 ? 93u : 34u;
		bool may_shard = (y & 3) < 2;
		for (int x = y < 16 ? 46 : 0; x < EMU_W; ++x) {
			int d = (x - center) * dir, edge = abs(d) - width;
			uint32_t c;
			if (edge <= 0) c = gap(d, width, y, pulse, bright);
			else {
				c = d > 0 ? shifted(row, x, shift, far_a) : tint(row[x], ink(10, 7, 62), 53);
				if (edge <= 5) c = tint(c, d > 0 ? ink(143, 59, 245) : ink(24, 164, 251), (unsigned)(6 - edge) * 32u);
				if (may_shard && edge >= 4 && edge <= 20 && (y < 36 || abs(x - player) > 10))
					c = shard(c, d > 0 ? edge : -edge, y, pulse);
			}
			dst[x] = strength == 256 ? (row[x] & 0xFF000000u) | (c & 0xFFFFFFu) : tint(row[x], c, (unsigned)strength);
		}
	}
}
