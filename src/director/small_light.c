/* small_light.h. */
#include "small_light.h"

void small_light_disc(int x, int y, int r, SDL_Color c) {
	for (int j = -r; j <= r; ++j) {
		int w = 0;
		while ((w + 1) * (w + 1) + j * j <= r * r + r) ++w;
		fill_rect(x - w, y + j, 2 * w + 1, 1, c);
	}
}

void small_light(int x, int y, int lit) {
	static const struct { int r, a; } soft[] = { { 10, 22 }, { 7, 30 }, { 4, 58 }, { 2, 120 } };
	for (size_t k = 0; k < sizeof soft / sizeof *soft; ++k) small_light_disc(x, y, soft[k].r, rgba(255, 222, 112, soft[k].a * lit / 256));
	small_light_disc(x, y, 1, rgba(255, 246, 204, 255 * lit / 256));
}

void small_light_trail(int x, int y, int ago) { small_light_disc(x, y, 1, rgba(255, 214, 92, 150 - 40 * ago)); }
