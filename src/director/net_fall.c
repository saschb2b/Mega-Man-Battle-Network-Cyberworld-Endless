/* net_fall.h */
#include "net_fall.h"

#include <math.h>
#include <stdbool.h>

#include "emu.h"
#include "jack_in_art.h"

void net_fall_dark(uint32_t *px, int x, int y, int most) {
	enum { REACH = 160 * 160 };
	uint32_t by[257];
	for (int k = 0; k <= most; ++k) by[k] = mix(colour(5, 8, 28), colour(22, 44, 128), k);
	for (int j = 0; j < EMU_H; j += GRAIN, px += GRAIN * EMU_W) {
		const int here = REACH - 2 * (j - y) * (j - y);
		for (int i = 0; i < EMU_W; i += GRAIN) {
			int near = here - (i - x) * (i - x);
			grain(px, i, 0, by[near > 0 ? (unsigned)(most * near) / REACH : 0]);
		}
	}
}

void net_fall_bits(uint32_t *px, float x, float y, float t, int strength) {
	enum { MANY = 52 };
	static const uint8_t hue[4][3] = { { 120, 220, 255 }, { 70, 150, 255 }, { 190, 250, 255 }, { 255, 226, 120 } };
	for (int i = 0; i < MANY; ++i) {
		float turn = (float)(i * 137 % 360) * .0174533f, near = (float)(i * 23 % MANY) / MANY + t;
		near -= floorf(near);
		float r = 7 / (1.03f - near), length = r * .16f + 1, dx = cosf(turn), dy = sinf(turn) * .8f;
		uint32_t c = colour(hue[i & 3][0], hue[i & 3][1], hue[i & 3][2]);
		for (float d = 0; d < length; d += 1) {
			int u = (int)(x + dx * (r + d)), v = (int)(y + dy * (r + d)), k = (int)((float)strength * near * (.3f + .7f * d / length));
			dot(px, u, v, c, k);
			if (r > 50) dot(px, u, v + 1, c, k);
		}
	}
}

void net_fall_floors(uint32_t *px, const FallFloor *f, int n, float at, int sway, int x, int y) {
	enum { MOST = 8 };
	const float gone = logf(2.2f), past = logf(5.5f), far = logf(.02f), lit = logf(.42f);
	NetFloor seen[MOST];
	int shown = 0;
	for (int i = 0; i < n && shown < MOST; ++i) {
		float lg = at - f[i].deep, size = expf(lg), deep = 1 - smooth(lg, far, lit);
		if (!f[i].map || size > 14 || size < .008f) continue;
		deep = deep * (1 - f[i].dim) + f[i].dim;
		seen[shown++] = (NetFloor){ f[i].map, f[i].u + sway, f[i].v, (int)(size * 65536), (int)(deep * 256), (int)(smooth(lg, gone, past) * 256) };
	}
	net_picture_draw(px, seen, shown, x, y);
}
