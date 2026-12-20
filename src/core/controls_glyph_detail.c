/* Kenney's button shapes on the PET's finer grid. Work in physical
 * texels so round faces, inner marks and the keys' rims scale separately. */
#include "controls_glyph_detail.h"

#include "gfx.h"
#include "pet_look.h"
#include "pixfont.h"
#include "platform.h"

static void face(int x, int y, int n, int radius, int glyph, SDL_Color c) {
	SDL_Rect rows[48]; /* at most 4 × 11, plus a two-texel rim on either side */
	for (int i = 0; i < n; ++i) {
		int d = i < n / 2 ? i : n - 1 - i, inset = 0;
		if (d < radius) {
			int dy = 2 * (radius - d) - 1;
			while (inset < radius && (2 * (radius - inset) - 1) * (2 * (radius - inset) - 1) + dy * dy > 4 * radius * radius)
				++inset;
		}
		int left = inset, right = inset;
		if (glyph == LEFT_LIP && i < n / 3) left += n / 3 - i;
		if (glyph == RIGHT_LIP && i < n / 3) right += n / 3 - i;
		if (glyph == ENTER && i < n * 2 / 5) left += n / 3;
		rows[i] = (SDL_Rect){ x + left, y + i, n - left - right, 1 };
	}
	fill_rects(rows, n, c);
}

/* The two overlapping windows on the View button. */
static bool view_mark(int u, int v, int r, int line) {
	int edge = r - line;
	return (u <= r / 3 && v <= r / 3 && (u < -edge || v < -edge || (u > r / 3 - line && v < -r / 3) ||
		(v > r / 3 - line && u < -r / 3))) || (u >= -r / 3 && v >= -r / 3 &&
		(u > edge || v > edge || u < line - r / 3 || v < line - r / 3));
}

static bool key_mark(int glyph, int u, int v, int r, int line) {
	int a = SDL_abs(u), b = SDL_abs(v), edge = r - line;
	switch (glyph) {
	case SPACE: return v >= 0 && (v > edge / 2 || (a > edge && v <= r / 2));
	case TAB: return SDL_abs(b - r / 2) <= line / 2 || (v < 0 ? u : -u) >= edge - b / 2;
	case ENTER:
	case BACKSPACE: return (glyph == ENTER && u > edge && v < 0) || b <= line / 2 || (u <= 0 && b <= r / 2 && u + r >= b && u + r < b + line);
	default: return false;
	}
}

static bool symbol(int glyph, int u, int v, int r, int line) {
	int a = SDL_abs(u), b = SDL_abs(v), edge = r - line;
	switch (glyph) {
	case CROSS: return SDL_abs(a - b) <= line / 2;
	case CIRCLE: return a * a + b * b <= r * r && a * a + b * b >= edge * edge;
	case SQUARE: return a > edge || b > edge;
	case TRIANGLE: return a * 2 <= v + r && (v > edge || a * 2 + 2 * line > v + r);
	case MENU: return b <= line / 2 || b > edge;
	case VIEW: return view_mark(u, v, r, line);
	case PLUS: return a <= line / 2 || b <= line / 2;
	case MINUS: return b <= line / 2;
	default: return key_mark(glyph, u, v, r, line);
	}
}

static void mark(int x, int y, int glyph, int n, int k, SDL_Color ink) {
	int r = n * 3 / 10, line = (n + 4) / 7;
	SDL_Rect runs[128];
	int count = 0;
	if (glyph == ENTER) y += k;
	for (int v = -r; v <= r; ++v) {
		int start = -r;
		for (int u = -r; u <= r + 1; ++u) {
			if (u <= r && symbol(glyph, u, v, r, line)) continue;
			if (count == 128) { fill_rects(runs, count, ink); count = 0; }
			if (start < u) runs[count++] = (SDL_Rect){ x + start, y + v, u - start, 1 };
			start = u + 1;
		}
	}
	fill_rects(runs, count, ink);
}

bool controls_glyph_detail(int x, int y, int glyph, const char *name, bool small, bool lit) {
	if (gfx_in_memory()) return false;
	platform_detail_begin();
	int k = P.density;
	if (!k || SDL_GetRenderTarget(P.renderer) != P.detail) return false;
	int n = (small ? 7 : 11) * k, rim = small ? 0 : (k + 1) / 2;
	int cx = (x + 1) * k, cy = (y - (lit && !small)) * k;
	bool round = glyph >= BUTTON && glyph <= MINUS;
	int radius = round ? n / 2 : n / 5;
	SDL_RenderSetScale(P.renderer, 1, 1);
	if (rim) face(cx - rim, cy, n + 2 * rim, radius + rim, glyph, LOOK_NAVY_LO);
	cy += rim;
	face(cx, cy, n, radius, glyph, lit ? LOOK_GOLD : LOOK_PAGE);
	if (glyph == BUTTON || glyph == KEY || glyph == LEFT_LIP || glyph == RIGHT_LIP) {
		int letter = (n + 1) / 9;
		while (letter > 1 && (pixfont_width(name, letter) > n - k || PIXFONT_CAP * letter > n - 2 * k)) --letter;
		pixfont_draw(cx + n / 2, cy + (n - PIXFONT_CAP * letter) / 2, name, LOOK_NAVY_LO, rgba(0, 0, 0, 0), PIXFONT_CENTER, letter);
	} else mark(cx + n / 2, cy + n / 2, glyph, n, k, LOOK_NAVY_LO);
	SDL_RenderSetScale(P.renderer, (float)k, (float)k);
	return true;
}
