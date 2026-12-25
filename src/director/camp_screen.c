/* The great display's scenes of Central Area (camp_stage.h's enum CampWall):
 * the area and its copy (camp_areas.c), a Navi's signal between them, two of
 * him on the line, and the picture torn and gone. Painted flat for the glass
 * on the wall, and as large as the picture for a look from right before it.
 * What it means is not said on it: it is a machine's picture. */
#include "camp_stage.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "camp_drawing.h"
#include "camp_screens.h"
#include "camp_words.h"
#include "chat_box.h"
#include "emu.h"
#include "gfx.h"
#include "pet_look.h"
#include "text.h"

#define NAME   rgba(136, 216, 255, 255)
#define COPY   rgba(255, 136, 120, 255)
#define SIGNAL rgba(184, 255, 184, 255)
#define NONE   rgba(0, 0, 0, 0)

/* The glass on the wall, and the picture */
typedef struct { int w, h, area_w, area_h, first, second, area_y, blip; bool large; } Glass;
static const Glass glass[2] = {
	{ SCI_LAB_GLASS_W, SCI_LAB_GLASS_H, CAMP_SMALL_W, CAMP_SMALL_H, 1, 50, 6, 1, false },
	{ EMU_W, EMU_H, CAMP_AREA_W, CAMP_AREA_H, 3, 122, 36, 2, true },
};
static uint32_t *whole;   /* the picture, RGBA8888 */

/* The frames the copy takes to grow; of a Navi's way in, from when he sets
 * out until he is not heard any more; of his way out; and the note of each */
enum { GROWS = 210, SETS_OUT = 26, WAY_IN = 150, LOST = 196, NO_SIGNAL = 24, WAY_OUT = 120, WAY_HOME = 190, PING = 40, SECOND_PING = 11 };

/* ---- a Navi's signal ---- */

/* His way in the map's tiles: from the first area's near platform over to
 * its copy, and along that one's paths */
static const uint8_t way[][2] = { { 124, 46 }, { 20, 66 }, { 27, 60 }, { 34, 57 }, { 58, 67 }, { 72, 60 }, { 72, 45 } };
enum { STOPS = sizeof way / sizeof *way, INSIDE = 256, OUT_1 = 30, OUT_2 = 52 };   /* (256ths of the way: where the two of them stand) */

static void stop(const Glass *g, int k, float *x, float *y) {
	*x = (float)(k ? g->second : g->first) + (float)(way[k][0] * g->area_w) / CAMP_MAP_W;
	*y = (float)g->area_y + (float)(way[k][1] * g->area_h) / CAMP_MAP_H;
}

static void on_way(const Glass *g, int along, int *x, int *y) {
	float px[STOPS] = { 0 }, py[STOPS] = { 0 }, length = 0;
	for (int k = 0; k < STOPS; ++k) {
		stop(g, k, &px[k], &py[k]);
		if (k) length += hypotf(px[k] - px[k - 1], py[k] - py[k - 1]);
	}
	float left = length * (float)along / 256;
	int k = 1;
	for (float leg; k < STOPS - 1 && left > (leg = hypotf(px[k] - px[k - 1], py[k] - py[k - 1])); ++k) left -= leg;
	float of = left / hypotf(px[k] - px[k - 1], py[k] - py[k - 1]);
	if (of > 1) of = 1;
	*x = (int)(px[k - 1] + (px[k] - px[k - 1]) * of + .5f);
	*y = (int)(py[k - 1] + (py[k] - py[k - 1]) * of + .5f);
}

/* Where the `k`th of them is on it at this frame, -1 not to be heard */
static int along(int k) {
	int t = camp.wall_t;
	switch (camp.wall) {
	case WALL_IN: return k || t >= LOST ? -1 : INSIDE * camp_ease(t - SETS_OUT, WAY_IN) / 256;
	case WALL_OUT: return k ? -1 : INSIDE + (OUT_1 - INSIDE) * camp_ease(t, WAY_OUT) / 256;
	case WALL_SECOND: return k ? INSIDE + (OUT_2 - INSIDE) * camp_ease(t, WAY_OUT) / 256 : OUT_1;
	case WALL_GONE: return k ? -1 : INSIDE - INSIDE * camp_ease(t, WAY_HOME) / 256;
	default: return -1;
	}
}

bool camp_screen_ping(void) {
	int t = camp.wall_t % PING;
	return (t == 1 && along(0) >= 0) || (t == SECOND_PING && along(1) >= 0);
}

static void box(int x, int y, int w, int h, SDL_Color c) { fill_rect(x, y, w, h, c); }

/* The ring of a note goes out from him */
static void blip(const Glass *g, int k) {
	int at = along(k), x, y, since = (camp.wall_t + PING - (k ? SECOND_PING : 1)) % PING, n = g->blip;
	if (at < 0) return;
	on_way(g, at, &x, &y);
	if (since < 26) for (int i = 0; i < 40; ++i) {
		float r = (float)(since * (g->large ? 14 : 6)) / 26, a = (float)i * .15708f;
		box(x + (int)lroundf(r * cosf(a)), y + (int)lroundf(r * sinf(a) * .7f), 1, 1, rgba(184, 255, 184, 200 - since * 7));
	}
	box(x - n - 1, y - n - 1, 2 * n + 3, 2 * n + 3, rgba(8, 40, 56, 255));
	box(x - n, y - n, 2 * n + 1, 2 * n + 1, SIGNAL);
	box(x - n + 1, y - n + 1, 2 * n - 1, 2 * n - 1, WHITE);
	if (!g->large) return;
	const char *name = camp_word(READ_NAVI);
	/* (the one behind him under it, so that both can be read) */
	look_caps(x - look_caps_width(name) / 2, k ? y + 6 : y - 12, name, SIGNAL, rgba(8, 40, 56, 255));
}

/* ---- the areas ---- */

static void area_name(const Glass *g, int x, int letters, SDL_Color c) {
	char s[24];
	const char *name = camp_word(READ_AREA);
	int n = 0;
	for (; name[n] && n < letters && n < (int)sizeof s - 1; ++n) s[n] = name[n];
	s[n] = 0;
	if (g->large) look_caps(x + (g->area_w - look_caps_width(name)) / 2, g->area_y + g->area_h + 4, s, c, NONE);
}

static void areas(const Glass *g, uint32_t *to) {
	int t = camp.wall_t, grown = CAMP_GROWN, letters = 99;
	if (camp.wall == WALL_TWICE) { grown = t * CAMP_GROWN / GROWS; letters = (t - GROWS) / 3; }
	if (camp.wall == WALL_GONE) { grown = CAMP_GROWN - t * CAMP_GROWN / WAY_HOME; letters = 0; }
	camp_area_draw(to, g->w, g->first, g->area_y, g->large);
	area_name(g, g->first, 99, NAME);
	if (camp.wall == WALL_ONE) return;
	if (grown > 0) camp_area_copy(to, g->w, g->second, g->area_y, g->large, grown < CAMP_GROWN ? grown : CAMP_GROWN, camp_breath(t));
	area_name(g, g->second, letters, COPY);
	for (int k = 1; k >= 0; --k) blip(g, k);
	if (camp.wall != WALL_IN || t < LOST + NO_SIGNAL) return;
	const char *lost = camp_word(READ_LOST);
	if (g->large) text_draw(g->w / 2, 12, lost, COPY, TEXT_CENTER);
	else look_caps((g->w - look_caps_width(lost)) / 2, g->h - 7, lost, COPY, NONE);
}

/* ---- the two of him ---- */

enum { FACE_W = 40, FACE_H = 48, FACE_X = 28, FACE_Y = 5, FACE_SHOWN = 44 };   /* (the rows of it a window shows) */
enum { SMALL_X = 20, SMALL_Y = 9 };

static uint32_t dimmed(uint32_t c, int k) {
	return (c >> 24) * (uint32_t)k >> 8 << 24 | (c >> 16 & 0xFF) * (uint32_t)k >> 8 << 16 | (c >> 8 & 0xFF) * (uint32_t)k >> 8 << 8 | 0xFF;
}

/* A window opens from its middle row */
static bool opens(int j, int h, int t) { return abs(2 * j - h) <= t * h / 8; }

static void face_large(uint32_t *to, int k, int light) {
	int x = k ? EMU_W - FACE_X - 2 * FACE_W : FACE_X, w = 2 * FACE_W, h = 2 * FACE_SHOWN, t = camp.wall == WALL_FACES ? camp.wall_t : 99;
	Sprite *mug = sprite_get(SPR_MUGSHOT, FACE_NAVI);
	SDL_Rect r = { x, FACE_Y, w, h };
	box(x - 2, FACE_Y - 2, w + 4, h + 4, light > 256 ? WHITE : NAME);
	box(x - 1, FACE_Y - 1, w + 2, h + 2, rgba(8, 24, 48, 255));
	gfx_clip(&r);
	if (mug) sprite_draw_into(mug, 0, 0, x + FACE_W, FACE_Y + FACE_H, 0, 2);
	gfx_clip(NULL);
	for (int j = 0; j < h; ++j) for (int i = 0; i < w; ++i) {
		uint32_t *p = &to[(FACE_Y + j) * EMU_W + x + i];
		/* (a picture from a line, its rows apart) */
		*p = opens(j, h, t) ? dimmed(*p, (light > 256 ? 256 : light) - (j & 1 ? 24 : 0)) : 0x081830FF;
	}
	look_caps(x + 3, FACE_Y + 3, camp_word(READ_NAVI), WHITE, rgba(8, 24, 48, 255));
}

/* ... half as large on the wall's glass, four pixels as one */
static void face_small(const Glass *g, uint32_t *to, int k, int light) {
	static uint32_t one[FACE_H * FACE_W];
	int x = k ? g->w - SMALL_X - FACE_W / 2 : SMALL_X, h = FACE_SHOWN / 2;
	Sprite *mug = sprite_get(SPR_MUGSHOT, FACE_NAVI);
	gfx_draw_into(one, FACE_W, FACE_H, FACE_W * 4);
	box(0, 0, FACE_W, FACE_H, BLACK);
	if (mug) sprite_draw_into(mug, 0, 0, FACE_W / 2, FACE_H / 2, 0, 1);
	gfx_draw_into(to, g->w, g->h, g->w * 4);
	box(x - 1, SMALL_Y - 1, FACE_W / 2 + 2, h + 2, light > 256 ? WHITE : NAME);
	for (int j = 0; j < h; ++j) for (int i = 0; i < FACE_W / 2; ++i) {
		const uint32_t *f = &one[2 * j * FACE_W + 2 * i];
		uint32_t sum[3] = { 0 };
		for (int n = 0; n < 3; ++n) sum[n] = ((f[0] >> (8 + 8 * n) & 0xFF) + (f[1] >> (8 + 8 * n) & 0xFF) + (f[FACE_W] >> (8 + 8 * n) & 0xFF) + (f[FACE_W + 1] >> (8 + 8 * n) & 0xFF)) / 4;
		to[(SMALL_Y + j) * g->w + x + i] = dimmed(sum[2] << 24 | sum[1] << 16 | sum[0] << 8 | 0xFF, light > 256 ? 256 : light);
	}
}

static void faces(const Glass *g, uint32_t *to) {
	for (int k = 0; k < 2; ++k) {
		int light = camp.speaks >> k & 1 ? 300 : camp.speaks ? 120 : 220;
		if (g->large) face_large(to, k, light); else face_small(g, to, k, light);
	}
}

/* ---- the picture itself ---- */

static unsigned rough(int a, int b, int c) {
	unsigned h = (unsigned)(a * 374761393 + b * 668265263 + c * 69069 + 12345);
	h = (h ^ h >> 13) * 1274126177u;
	return h ^ h >> 16;
}

/* Torn: more and more of its rows dragged aside, snow over them, and what
 * is left of it red; then drawn together into a line of light, and out */
enum { TEARS = 60, SHUTS = 16, LINE = 12, BAND = 5, ROLLS = 4, DARK = 0x060A16FF };

static uint32_t row[EMU_W];   /* (one of them, as it is seen) */

static void torn(const uint32_t *from, int w, int y, int t) {
	int k = t < TEARS ? t * 256 / TEARS : 256, now = t / ROLLS;
	unsigned r = rough(y / BAND, now, 7);
	int off = (int)(r & 255) < k * 5 / 8 ? ((int)(r >> 8 & 31) - 10) * k * w / (256 * 100) : 0;
	uint32_t snow = 0, dim = (uint32_t)(256 - k * 3 / 8), red = (uint32_t)k * 65536 / 900;
	from += y * w;
	for (int x = 0; x < w; ++x) {
		int at = x - off;
		uint32_t c = from[at < 0 ? at + w : at >= w ? at - w : at];
		if (!(x & 1)) {
			uint32_t n = (int)(rough(x / 2, y, now) & 255) < k * 3 / 16 ? 40 + (rough(x / 2, y, now + 99) & 127) : 0;
			snow = n ? n << 24 | n * 3 / 5 << 16 | n * 3 / 5 << 8 | 0xFF : 0;
		}
		if (snow) c = snow;
		uint32_t lit = c >> 24;
		row[x] = (lit + ((255 - lit) * red >> 16)) << 24 | ((c >> 8 & 0xFF00) * dim & 0xFF0000) | ((c >> 8 & 0xFF) * dim & 0xFF00) | 0xFF;
	}
}

const uint32_t *camp_screen_row(const uint32_t *from, int w, int h, int y) {
	if (camp.wall == WALL_TAKEN) { torn(from, w, y, camp.wall_t); return row; }
	if (camp.wall != WALL_SHUT) return from + y * w;
	int t = camp.wall_t, high = t < SHUTS ? h - h * camp_ease(t, SHUTS) / 256 : 0, wide = t < SHUTS ? w : w - w * camp_ease(t - SHUTS, LINE) / 256;
	if (high < 1) high = 1;
	bool dark = t >= SHUTS + LINE || y < (h - high) / 2 || y >= (h - high) / 2 + high;
	if (!dark) torn(from, w, (y - (h - high) / 2) * h / high, TEARS + t);
	uint32_t k = t < SHUTS ? (uint32_t)(t * 256 / SHUTS) : 256;
	for (int x = 0; x < w; ++x) {
		uint32_t c = row[x];
		row[x] = dark || abs(2 * x - w) > wide ? DARK : ((c >> 24) + (255 - (c >> 24)) * k / 256) << 24 | ((c >> 16 & 0xFF) + (255 - (c >> 16 & 0xFF)) * k / 256) << 16
			| ((c >> 8 & 0xFF) + (255 - (c >> 8 & 0xFF)) * k / 256) << 8 | 0xFF;
	}
	return row;
}

static void paint(const Glass *g, uint32_t *to) {
	if (camp.wall == WALL_ALBUM) camp_album_paint(to, g->large);
	else if (camp.wall == WALL_DOOR || camp.wall == WALL_LETS_GO) camp_door_paint(to, g->large);
	else if (camp.wall == WALL_DRAWS) camp_drawing_paint(to, g->large);
	else if (camp.wall == WALL_FACES || camp.wall == WALL_TAKEN || camp.wall == WALL_SHUT) faces(g, to);
	else areas(g, to);
}

void camp_screen_paint(uint32_t *to) { paint(&glass[0], to); }

void camp_screen_picture(PictureInk *px, const PictureInk *v) {
	if (!whole && !(whole = malloc(sizeof *whole * EMU_W * EMU_H))) return;
	gfx_draw_into(whole, EMU_W, EMU_H, EMU_W * 4);
	camp_paint_field(EMU_W, EMU_H);
	paint(&glass[1], whole);
	gfx_draw_into(NULL, 0, 0, 0);
	/* (torn, a small handheld shows each of its rows twice) */
	const bool twice = LEAN_COARSE_LIGHT && (camp.wall == WALL_TAKEN || camp.wall == WALL_SHUT);
	for (int y = 0; y < EMU_H; y += 1 + twice) {
		const uint32_t *from = camp_screen_row(whole, EMU_W, EMU_H, y);
		PictureInk *to = px + y * EMU_W;
		for (int x = 0; x < EMU_W; ++x) to[x] = picture_painted(from[x], v[y * EMU_W + x]);
		if (twice) memcpy(to + EMU_W, to, EMU_W * sizeof *to);
	}
	for (int y = 0; y < EMU_H; ++y) chat_box_keep(px + y * EMU_W, v + y * EMU_W, y);
}

void camp_screen_drop(void) {
	free(whole);
	whole = NULL;
}
