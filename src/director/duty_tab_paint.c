/* What stands still in the rescue pack's pictures, painted once: Tab's
 * counter under its awning, every thing of the box in its carton all four
 * ways round, and the places of the game's own where the boxes land. */
#include "duty_tab.h"

#include <stdlib.h>
#include <string.h>

#include "area_src.h"
#include "backdrop.h"
#include "gfx.h"
#include "lcd_canvas.h"
#include "platform.h"
#include "run.h"

enum { W = 240, H = 160, FAR = 2, SHEET_W = 256, SHEET_H = 320, TALL = 128, BARE = 256 };

typedef struct {
	SDL_Texture *counter, *sheet, *place;
	TabBox box;                     /* whose things are on the sheet, */
	int call;                       /* ... and the call it's for and one */
	const TabPlace *at;
	int lost;
	unsigned generation;
	Backdrop sky;
	uint32_t ground[W * H], pixel[SHEET_W * SHEET_H];
} Painting;
static Painting *painting;

/* ---- the counter ---- */

static void box(int x, int y, int w, int h, uint32_t c) {
	for (int v = y < 0 ? 0 : y; v < y + h && v < H; ++v)
		for (int u = x < 0 ? 0 : x; u < x + w && u < W; ++u) painting->pixel[v * W + u] = 0xFF000000u | c;
}

static uint32_t blend(uint32_t a, uint32_t b, int k, int of) {
	uint32_t c = 0;
	for (int s = 0; s < 24; s += 8) c |= (uint32_t)((int)(a >> s & 255) + ((int)(b >> s & 255) - (int)(a >> s & 255)) * k / of) << s;
	return c;
}

static void wall(void) {
	for (int y = 0; y < EDGE_Y; ++y) box(0, y, W, 1, blend(0x0A3A50, 0x15637B, y * 9 / EDGE_Y, 8));
	for (int x = 8; x < W; x += 22) {
		box(x, 0, 1, EDGE_Y, 0x18738C);
		for (int v = 14 + x * 7 % 13; v < EDGE_Y; v += 21) {
			box(x, v, 7, 1, 0x18738C);
			box(x + 7, v - 1, 3, 3, 0x4AADC6);
		}
	}
	/* a shop is a shop: stripes over it, round at their ends */
	for (int i = 0; i < W / 16; ++i) {
		uint32_t c = i % 2 ? 0xFFF7E7 : 0xE74A39, low = i % 2 ? 0xCEC6D6 : 0xA5293A;
		box(16 * i, 0, 16, 7, c);
		box(16 * i, 7, 16, 2, low);
		box(16 * i + 2, 9, 12, 1, low);
		box(16 * i + 4, 10, 8, 1, low);
		box(16 * i, 9, 2, 1, 0x062A3C);
		box(16 * i + 14, 9, 2, 1, 0x062A3C);
		box(16 * i + 2, 10, 2, 1, 0x062A3C);
		box(16 * i + 12, 10, 2, 1, 0x062A3C);
		box(16 * i + 4, 11, 8, 1, 0x062A3C);
	}
}

static void wood(void) {
	box(0, EDGE_Y, W, 1, 0x522918);
	box(0, EDGE_Y + 1, W, H, 0xDEB573);
	box(0, EDGE_Y + 1, W, 2, 0xFFDE9C);
	for (int i = 0; i < 3; ++i) {
		int y = 78 + 27 * i;
		box(0, y, W, 1, 0xBD8C52);
		box(0, y + 1, W, 1, 0xEFCE8C);
	}
	for (int i = 0; i < 4; ++i)
		for (int x = 26 + i * 61 % 97; x < W; x += 104) box(x, 53 + 27 * i - (i ? 1 : 0), 1, i ? 26 : 25, 0xC6945A);
	for (int i = 0; i < 26; ++i) box(i * 97 % 231, 56 + i * 41 % 101, 5 + i % 4 * 2, 1, 0xD6AA66);
}

/* ---- the cartons ---- */

/* Four columns of what lies flat, eight of what stands, and under them the
 * bare things */
static SDL_Rect cell(int i, int turn) {
	const TabForm *f = tab_form(painting->box.thing[i], turn);
	int n = 2 * i + turn / 2;
	return (SDL_Rect){ turn % 2 ? n % 8 * 2 * SQUARE : n % 4 * 4 * SQUARE, turn % 2 ? TALL + n / 8 * 4 * SQUARE : n / 4 * 2 * SQUARE, f->w * SQUARE, f->h * SQUARE };
}

static SDL_Rect bare(int i) {
	const TabForm *f = tab_form(painting->box.thing[i], 0);
	return (SDL_Rect){ i % 4 * 4 * SQUARE, BARE + i / 4 * 2 * SQUARE, f->w * SQUARE, f->h * SQUARE };
}

static void sheet(void) {
	memset(painting->pixel, 0, sizeof painting->pixel);
	for (int i = 0; i < painting->box.n; ++i)
		for (int turn = 0; turn < 5; ++turn) {
			SDL_Rect r = turn < 4 ? cell(i, turn) : bare(i);
			for (int v = 0; v < r.h; ++v)
				for (int u = 0; u < r.w; ++u)
					painting->pixel[(r.y + v) * SHEET_W + r.x + u] = turn < 4 ? tab_carton(painting->box.thing[i], turn, u, v) : tab_picture(painting->box.thing[i], u, v);
		}
}

/* ---- the textures ---- */

void tab_paint_end(void) {
	if (!painting) return;
	SDL_Texture *all[] = { painting->counter, painting->sheet, painting->place };
	for (int i = 0; i < 3; ++i)
		if (all[i] && painting->lost == P.textures_lost) SDL_DestroyTexture(all[i]);
	free(painting);
	painting = NULL;
}

static bool ready(void) {
	if (painting && (painting->lost != P.textures_lost || painting->generation != lcd_canvas_gen())) tab_paint_end();
	if (painting) return true;
	painting = calloc(1, sizeof *painting);
	if (!painting) return false;
	painting->lost = P.textures_lost;
	painting->generation = lcd_canvas_gen();
	return true;
}

static SDL_Texture *texture(int w, int h, bool moves) {
	SDL_Texture *t = SDL_CreateTexture(P.renderer, SDL_PIXELFORMAT_ARGB8888, moves ? SDL_TEXTUREACCESS_STREAMING : SDL_TEXTUREACCESS_STATIC, w, h);
	if (t && !moves) {
		lcd_canvas_pixels(painting->pixel, w * h);
		SDL_UpdateTexture(t, NULL, painting->pixel, w * 4);
		SDL_SetTextureBlendMode(t, SDL_BLENDMODE_BLEND);
	}
	return t;
}

bool tab_paint_counter(int x, int y) {
	if (!ready()) return false;
	if (!painting->counter) {
		wall();
		wood();
		painting->counter = texture(W, H, false);
	}
	SDL_Rect to = { x, y, W, H };
	if (painting->counter) SDL_RenderCopy(P.renderer, painting->counter, NULL, &to);
	return painting->counter != NULL;
}

static bool sheet_ready(void) {
	if (!ready()) return false;
	if (painting->call == tab.call + 1) return painting->sheet != NULL;
	painting->call = tab.call + 1;
	painting->box = tab.box;
	sheet();
	if (!painting->sheet) painting->sheet = texture(SHEET_W, SHEET_H, false);
	else {
		lcd_canvas_pixels(painting->pixel, SHEET_W * SHEET_H);
		SDL_UpdateTexture(painting->sheet, NULL, painting->pixel, SHEET_W * 4);
	}
	return painting->sheet != NULL;
}

void tab_paint_carton(int i, int turn, SDL_Point at, int angle, int how) {
	if (!sheet_ready()) return;
	SDL_Rect from = cell(i, turn), to = { at.x, at.y, from.w, from.h };
	Uint8 shade = how == CARTON_SHADE ? 0 : 255;
	SDL_SetTextureColorMod(painting->sheet, shade, shade, shade);
	SDL_SetTextureAlphaMod(painting->sheet, how == CARTON_SHADE ? 74 : 255);
	if (angle) SDL_RenderCopyEx(P.renderer, painting->sheet, &from, &to, angle, NULL, SDL_FLIP_NONE);
	else SDL_RenderCopy(P.renderer, painting->sheet, &from, &to);
	SDL_SetTextureColorMod(painting->sheet, 255, 255, 255);
	SDL_SetTextureAlphaMod(painting->sheet, 255);
}

void tab_paint_thing(int i, int x, int y) {
	if (!sheet_ready()) return;
	SDL_Rect from = bare(i), to = { x - from.w / 2, y - from.h / 2, from.w, from.h };
	SDL_RenderCopy(P.renderer, painting->sheet, &from, &to);
}

/* ---- a place down there ---- */

static bool place_ready(void) {
	const TabPlace *t = tab_place();
	if (!ready()) return false;
	if (painting->place && painting->at == t) return true;
	AreaSrc a = { 0 };
	if (!backdrop_load(&painting->sky, biome_backdrop(t->biome, 0)) || !area_src_load(t->group, t->map, &a)) return false;
	for (int y = 0; y < H; ++y)
		for (int x = 0; x < W; ++x) {
			int u = t->x + x, v = t->y + y;
			bool on = u >= 0 && v >= 0 && u < a.tw * 8 && v < a.th * 8;
			painting->ground[y * W + x] = on ? area_src_px(&a, (size_t)(v * a.tw * 8 + u)) : 0;
		}
	area_src_free(&a);
	painting->at = t;
	if (!painting->place) painting->place = texture(W, H, true);
	return painting->place != NULL;
}

bool tab_paint_place(int x, int y) {
	if (!place_ready()) return false;
	uint8_t dim[H];
	memset(dim, FAR, sizeof dim);
	backdrop_draw(&painting->sky, tab.tick, 0, 0, dim, 1, painting->pixel);
	for (int i = 0; i < W * H; ++i)
		if (painting->ground[i]) painting->pixel[i] = painting->ground[i];
	lcd_canvas_pixels(painting->pixel, W * H);
	SDL_UpdateTexture(painting->place, NULL, painting->pixel, W * 4);
	SDL_Rect to = { x, y, W, H };
	SDL_RenderCopy(P.renderer, painting->place, NULL, &to);
	return true;
}

void tab_paint_ahead(void) {
	if (tab.part <= PART_CALL) sheet_ready();
	else if (tab.part == PART_JACK && tab.age > JACK_TYPES) place_ready();
}
