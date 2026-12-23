/* launcher_art.h, in the colours of Gregar's PET (pet_look.h). */
#include "launcher_art.h"

#include "gfx.h"
#include "pixfont.h"
#include "pet_look.h"

void art_plus(int cx, int cy, SDL_Color c) {
	fill_rect(cx - 4, cy - 1, 9, 3, c);
	fill_rect(cx - 1, cy - 4, 3, 9, c);
}

void art_cursor(SDL_Rect r, int t) {
	int k = t / 16 % 2;
	SDL_Color c = k ? LOOK_LABEL_GOLD : rgba(255, 247, 165, 255);
	SDL_Rect f[4] = { { r.x - 3, r.y - 3, r.w + 6, 1 }, { r.x - 3, r.y + r.h + 2, r.w + 6, 1 },
		{ r.x - 3, r.y - 2, 1, r.h + 4 }, { r.x + r.w + 2, r.y - 2, 1, r.h + 4 } };
	fill_rects(f, 4, c);
}

void art_button(SDL_Rect r, const char *label, bool gold, bool lit, bool off, bool icon) {
	SDL_Color edge, fill, top, foot, ink;
	if (off) { edge = LOOK_SLOT_EDGE; fill = rgba(40, 78, 98, 255); top = fill; foot = fill; ink = LOOK_SPENT; }
	else if (gold) { edge = rgba(198, 90, 0, 255); fill = LOOK_LABEL_GOLD; top = rgba(255, 247, 165, 255); foot = rgba(247, 165, 0, 255); ink = rgba(0, 49, 74, 255); }
	else { edge = lit ? LOOK_LABEL_GOLD : LOOK_EDGE; fill = LOOK_SLOT; top = rgba(33, 123, 132, 255); foot = LOOK_SLOT_EDGE; ink = LOOK_TEXT; }
	if (lit) fill_rect(r.x - 2, r.y - 2, r.w + 4, r.h + 4, gold ? LOOK_TEXT : LOOK_LABEL_GOLD);
	fill_rect(r.x, r.y, r.w, r.h, edge);
	fill_rect(r.x + 1, r.y + 1, r.w - 2, r.h - 2, fill);
	fill_rect(r.x + 1, r.y + 1, r.w - 2, 1, top);
	fill_rect(r.x + 1, r.y + r.h - 2, r.w - 2, 1, foot);
	int w = pixfont_width(label, 1) + (icon ? 7 : 0), x = r.x + (r.w - w) / 2, y = r.y + (r.h - PIXFONT_CAP) / 2;
	SDL_Color none = { 0, 0, 0, 0 }, shade = gold && !off ? none : rgba(0, 49, 74, 255);
	pixfont_draw(x, y, label, ink, shade, PIXFONT_LEFT, 1);
	if (icon) pixfont_draw(x + w - 4, y, PIXFONT_PLAY, ink, shade, PIXFONT_LEFT, 1);
}

int art_chip_width(const char *word, bool check) { return pixfont_width(word, 1) + (check ? 9 : 0) + 6; }

void art_chip(int x, int y, const char *word, SDL_Color fill, SDL_Color ink, bool check) {
	int w = art_chip_width(word, check);
	fill_rect(x + 1, y, w - 2, CHIP_H, fill);
	fill_rect(x, y + 1, w, CHIP_H - 2, fill);
	SDL_Color none = { 0, 0, 0, 0 };
	if (check) pixfont_draw(x + 3, y + 2, PIXFONT_CHECK, ink, none, PIXFONT_LEFT, 1);
	pixfont_draw(x + 3 + (check ? 9 : 0), y + 2, word, ink, none, PIXFONT_LEFT, 1);
}
