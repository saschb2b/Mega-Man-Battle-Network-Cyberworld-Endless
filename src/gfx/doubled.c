/* doubled.h: each pixel becomes four, and a corner between two alike takes
 * their colour. */
#include "doubled.h"

void doubled(const uint8_t *in, int w, int h, uint8_t *out) {
	for (int v = 0; v < h; ++v) for (int u = 0; u < w; ++u) {
		uint8_t p = in[v * w + u], a = v ? in[(v - 1) * w + u] : p, d = v < h - 1 ? in[(v + 1) * w + u] : p;
		uint8_t c = u ? in[v * w + u - 1] : p, b = u < w - 1 ? in[v * w + u + 1] : p;
		uint8_t *o = out + (v * 2 * w + u) * 2;
		o[0] = c == a && c != d && a != b ? a : p;
		o[1] = a == b && a != c && b != d ? b : p;
		o[2 * w] = d == c && d != b && c != a ? c : p;
		o[2 * w + 1] = b == d && b != a && d != c ? d : p;
	}
}
