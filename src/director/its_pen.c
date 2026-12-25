/* its_pen.h. */
#include "its_pen.h"

#include <math.h>

#include "emu.h"

/* -1 to 1, the same each time */
static float crooked(int a, int b) {
	unsigned h = (unsigned)(a * 374761393 + b * 668265263 + 12345);
	h = (h ^ h >> 13) * 1274126177u;
	return (float)((h ^ h >> 16) & 0xFFFF) / 32768 - 1;
}

static void put(Pen *p, float x, float y, int is) {
	if (p->n == p->most) return;
	int u = (int)lroundf(x), v = (int)lroundf(y);
	p->to[p->n++] = (PenStep){ (uint8_t)(u < 0 ? 0 : u > EMU_W - 2 ? EMU_W - 2 : u), (uint8_t)(v < 0 ? 0 : v > EMU_H - 2 ? EMU_H - 2 : v), (uint8_t)is };
}

static void over_to(Pen *p, float x, float y) {
	int n = (int)hypotf(x - p->x, y - p->y) / PEN_AIR;
	for (int i = 0; i < n; ++i) put(p, p->x + (x - p->x) * (float)i / (float)n, p->y + (y - p->y) * (float)i / (float)n, PEN_IN_AIR);
	p->x = x;
	p->y = y;
	p->down = p->first = true;
}

/* A line to there: it bows a little, and it waves */
static void line_to(Pen *p, float x, float y) {
	const float pi = 3.14159f, dx = x - p->x, dy = y - p->y, far = hypotf(dx, dy);
	int n = far < 1 ? 1 : (int)far;
	++p->bend;
	float bow = crooked(p->bend, 1) * (far < 19 ? far / 12 : 1.6f), wave = crooked(p->bend, 2) * (far < 20 ? far / 20 : 1);
	for (int i = 0; i < n; ++i) {
		float t = (float)i / (float)n, off = far < 1 || p->straight ? 0 : (sinf(t * pi) * bow + sinf(2 * t * pi) * wave) / far;
		bool gap = p->dotted && ++p->run % 6 >= 4;
		put(p, p->x + dx * t - dy * off, p->y + dy * t + dx * off, gap ? PEN_IN_AIR : p->first ? PEN_PUT_DOWN : PEN_ON_IT);
		p->first = false;
	}
	p->x = x;
	p->y = y;
}

/* Round and a little further than round, and larger than it began */
static void oval(Pen *p, const PenPoint at, const PenPoint r) {
	int n = r[0] > 4 ? 12 : 8;
	for (int i = 0; i < n + 2; ++i) {
		float a = (float)i * 6.28318f / (float)n - 1.5708f, by = p->straight ? 1 : 1 + crooked(at[0] * 7 + i, at[1]) * .08f + (float)i * .008f;
		float x = (float)at[0] + (float)r[0] * by * cosf(a), y = (float)at[1] + (float)r[1] * by * sinf(a);
		if (i) line_to(p, x, y); else over_to(p, x, y);
	}
	p->down = false;
}

void pen_along(Pen *p, const PenPoint *of, size_t n) {
	for (size_t k = 0; k < n; ++k) {
		if (of[k][0] == PEN_LIFT) p->down = false;
		else if (of[k][0] == PEN_DOTS) p->dotted = of[k][1];
		else if (of[k][0] == PEN_OVAL) { oval(p, of[k + 1], of[k + 2]); k += 2; }
		else if (p->down) line_to(p, of[k][0], of[k][1]);
		else over_to(p, of[k][0], of[k][1]);
	}
}
