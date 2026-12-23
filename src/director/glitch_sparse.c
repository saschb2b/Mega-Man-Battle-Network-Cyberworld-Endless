/* The Glitch layer's floor on a PSP and a New 3DS (LEAN_SPARSE_GLITCH,
 * docs/game/glitch-layer.md): the frame's time goes to the open cuts, the
 * pulse and the circuit itself. The sky and the undamaged floor keep their
 * own colours, and only the front of each wave is drawn past the diamond
 * at the copy's feet. */
#include "glitch_cuts.h"

#include <stdlib.h>

#define FLOOR 1
#define VOID  3      /* gba_field_mask's */

typedef struct {
	const GlitchField *f;
	PictureInk *px;
	const uint8_t *mask;
	int x0, w, dy;   /* the row's first pixel on the frame, its length, and how far it is below the copy's feet */
} Row;

static void lay(PictureInk *p, uint32_t hue, unsigned w) { *p = picture_ink(mix(picture_colour(*p), hue, w)); }

/* The other area's tiles in a cut, between its two edges */
static void open_cut(const Row *r, const Cut *cut, int x0, int x1) {
	const GlitchField *f = r->f;
	int shift = f->sx - r->x0;   /* (from the copy's feet to the row) */
	if (cut->left >= cut->right) return;
	if (x0 < cut->left + shift - 1) x0 = cut->left + shift - 1;
	if (x1 > cut->right + shift + 2) x1 = cut->right + shift + 2;
	const PictureInk *colours = cut->look >= 0 ? f->colours + 256 * cut->look : NULL;
	int aligned = f->x + r->x0 + (f->n ? 4 * f->looks->tw : 0), slip = (r->dy & 8) ? f->slip : 0;
	for (int x = x0; x < x1;) {
		int at = (aligned + x) & 7, stop = x + 8 - at;
		if (stop > x1) stop = x1;
		uint8_t tile[8];
		int dx = x - shift;
		bool lent = colours && dx <= cut->right && dx + 8 > cut->left &&
			look_row(&f->looks[cut->look], f->x + r->x0 + x - at + slip, r->dy + f->sy + f->y, tile);
		for (; x < stop; ++x, ++at, ++dx) {
			if (r->mask[x] != FLOOR) continue;
			if (dx <= cut->left + 1 || dx >= cut->right - 1) r->px[x] = picture_ink(cut_seam(picture_colour(r->px[x]), cut, dx, r->dy));
			else if (lent && tile[at] && colours[tile[at]]) r->px[x] = colours[tile[at]];
		}
	}
}

static void crest(const Row *r) {
	const GlitchField *f = r->f;
	int centre = f->sx - r->x0, dy = r->dy;
	int edge = (int)(f->tick * 2 & 255) - 2 * abs(dy);
	for (int d = edge; d < HEART_REACH - 2 * abs(dy); d += 256) {
		if (d < 0) continue;
		for (int sign = -1; sign <= 1; sign += 2)
			for (int k = 0; k < 5; ++k) {
				int x = centre + sign * (d - k);
				if (x >= 0 && x < r->w && r->mask[x] == FLOOR) lay(&r->px[x], k < 2 ? CYAN : PINK, 10);
			}
	}
	int reach = 53 - 2 * abs(dy), start = centre - reach;
	for (int x = start > 0 ? start : 0; x <= centre + reach && x < r->w; ++x)
		if (r->mask[x] == FLOOR) r->px[x] = picture_ink(glitch_pulse(f, picture_colour(r->px[x]), x - centre, dy));
}

static void arms(const Row *r) {
	const GlitchField *f = r->f;
	for (int k = 0; k < 2; ++k) {
		int y = r->dy - f->tip[k].y;
		if (y > 10 || y < -90) continue;
		int centre = f->sx + f->tip[k].x - r->x0, reach = y < -10 ? 11 : 20, start = centre - reach;
		for (int x = start > 0 ? start : 0; x < r->w && x <= centre + reach; ++x)
			if (r->mask[x] == FLOOR || r->mask[x] == VOID)
				r->px[x] = picture_ink(glitch_shaft(picture_colour(r->px[x]), k ? PINK : CYAN, x - centre, y, f->tick));
	}
}

static void spark(const void *to, int x, int y, uint32_t hue, unsigned light) {
	const GlitchPicture *on = to;
	x -= on->x0;
	y -= on->y0;
	if (x < 0 || x >= on->w || y < 0 || y >= on->h) return;
	int i = y * on->stride + x;
	if (on->mask[i] == FLOOR || on->mask[i] == VOID) lay(&on->px[i], hue, light);
}

void glitch_sparse_draw(const GlitchField *f, const GlitchPicture *on) {
	for (int j = 0; j < on->h; ++j) {
		int dy = on->y0 + j - f->sy, row = cut_row(dy), start = cut_start(f, row, on->x0);
		Row r = { f, on->px + j * on->stride, on->mask + j * on->stride, on->x0, on->w, dy };
		for (int x = 0; x < on->w;) {
			int col = (x + start) >> 7, end = (col + 1) * 128 - start;
			Cut cut = cut_at(f, col, row, dy);
			open_cut(&r, &cut, x, end < on->w ? end : on->w);
			x = end;
		}
		crest(&r);
		if (f->arms) arms(&r);
	}
	for (int k = 0; f->arms && k < 2; ++k) glitch_charge(f, k, spark, on);
}
