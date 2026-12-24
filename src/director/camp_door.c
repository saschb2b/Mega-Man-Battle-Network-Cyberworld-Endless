/* It stands at the lab's door with the whole Net (camp_stage.h's WALL_DOOR;
 * docs/game/unknown-caller.md, The door): the small light at the top edge
 * of the great display, and every page of the picture book (camp_album.c)
 * on a thread of its own, more than the glass has room for. As it has heard
 * the end of that sentence it lets go of them, the lowest first, and each
 * sinks softly back to where it was. The last one it takes down itself.
 * None of them hangs where the grey spot is. */
#include "camp_stage.h"

#include <stdlib.h>

#include "camp.h"
#include "camp_screens.h"
#include "camp_words.h"
#include "emu.h"
#include "gfx.h"
#include "pet_look.h"
#include "small_light.h"

#define NAME rgba(255, 228, 132, 255)

/* How they hang, in the picture's pixels: a row's pages, the middle and the
 * top of its first, and how far it is to the next. Staggered, and the lower
 * ones out of the picture at its left and its foot. */
enum { ROWS = 6, LIGHT_X = EMU_W / 2, LIGHT_Y = 12 };
static const struct { uint8_t pages; int16_t x, y, apart; } rows[ROWS] = {
	{ 1, 120, 28, 0 }, { 3, 70, 50, 49 }, { 4, 28, 74, 46 }, { 4, 4, 98, 47 }, { 4, 27, 122, 46 }, { 3, 51, 146, 47 },
};
/* The frames it pulls them up in; and of WALL_LETS_GO the first one's, the
 * next one's after it, how long it holds on to the last, and its way down */
enum { HAUL = 150, LET_FROM = 40, LET_EACH = 13, HOLDS_ON = 60, WAY_DOWN = 120, LAST = CAMP_PAGES - 1, LAST_GOES = LET_FROM + LAST * LET_EACH + HOLDS_ON };
_Static_assert(LAST_GOES + WAY_DOWN <= CAMP_LETS_GO, "The glass is not empty as its beat ends");

/* The frames since it let go of the `k`th page, the lowest row's the first
 * ones; less than none before that, and in WALL_DOOR */
static int gone(int k) {
	return camp.wall != WALL_LETS_GO ? -1 : k == LAST ? camp.wall_t - LAST_GOES : camp.wall_t - LET_FROM - k * LET_EACH;
}

bool camp_door_lets_go(void) {
	for (int k = 0; k < LAST; ++k) if (!gone(k)) return true;
	return false;
}

int camp_door_holds(void) {
	int n = 0;
	if (camp.wall != WALL_DOOR && camp.wall != WALL_LETS_GO) return 0;
	for (int k = 0; k < CAMP_PAGES; ++k) n += gone(k) < 0;
	return n;
}

/* ---- where they are, in the picture's pixels ---- */

/* It goes down with the last of them */
static int light_down(void) {
	int t = gone(LAST);
	return t <= 0 ? 0 : t * t * 190 / (WAY_DOWN * WAY_DOWN);
}

static int swing(int row, int k) { return (camp_breath(camp.time + 22 * row + 9 * k) - 128) * (3 + row) / 256; }

/* The `k`th page's middle and top, `row` its row and `i` its place in it */
static SDL_Point hangs(int row, int i, int k) {
	int t = gone(k), x = rows[row].x + i * rows[row].apart + swing(row, k), y = rows[row].y;
	if (camp.wall == WALL_DOOR) y += 150 - 150 * camp_ease(camp.wall_t, HAUL) / 256;
	if (k == LAST) y += light_down();
	else if (t > 0) { y += t * t / 44; x += (camp_breath(t * 2) - 128) * (t < 40 ? t : 40) / 1000; }
	return (SDL_Point){ x, y };
}

/* ---- drawn ---- */

/* The picture, and the glass on the wall: its size, a page's on it, how
 * much smaller everything is there, in 256ths, and how far the light is out
 * of the middle, for its name to have room beside it */
typedef struct { int w, h, pw, ph, sx, sy, aside; bool large; } Glass;
static const Glass glass[2] = {
	{ SCI_LAB_GLASS_W, SCI_LAB_GLASS_H, CAMP_SLIP_W, CAMP_SLIP_H, SCI_LAB_GLASS_W * 256 / EMU_W, SCI_LAB_GLASS_H * 256 / EMU_H, 9, false },
	{ EMU_W, EMU_H, CAMP_PAGE_W, CAMP_PAGE_H, 256, 256, 0, true },
};
static SDL_Point on(const Glass *g, SDL_Point p) { return (SDL_Point){ p.x * g->sx / 256, p.y * g->sy / 256 }; }

static void thread(uint32_t *to, const Glass *g, SDL_Point a, SDL_Point b) {
	int dx = b.x - a.x, dy = b.y - a.y, n = abs(dx) > abs(dy) ? abs(dx) : abs(dy);
	for (int i = 1; i < n; ++i) {
		int x = a.x + dx * i / n, y = a.y + dy * i / n;
		if (x < 0 || x >= g->w || y < 0 || y >= g->h) continue;
		uint32_t *p = &to[y * g->w + x], c = *p;
		/* (half of what is behind it, and half of its own light) */
		*p = ((c >> 24) + 214) / 2 << 24 | ((c >> 16 & 0xFF) + 156) / 2 << 16 | ((c >> 8 & 0xFF) + 60) / 2 << 8 | 0xFF;
	}
}

static void page(uint32_t *to, const Glass *g, SDL_Point p, const uint32_t *from) {
	int left = p.x - g->pw / 2;
	for (int y = 0; from && y < g->ph; ++y) {
		if (p.y + y < 0 || p.y + y >= g->h) continue;
		for (int x = 0; x < g->pw; ++x) if (left + x >= 0 && left + x < g->w) to[(p.y + y) * g->w + left + x] = from[y * g->pw + x];
	}
}

/* A row of them, `k` its first: their threads, then themselves over those */
static void row_of(uint32_t *to, const Glass *g, int row, int k, SDL_Point light) {
	for (int i = 0; i < rows[row].pages; ++i) if (gone(k + i) < 0 || k + i == LAST) thread(to, g, light, on(g, hangs(row, i, k + i)));
	for (int i = 0; i < rows[row].pages; ++i) {
		/* (the first ones of the book are the sunny ones: they hang highest) */
		int from_top = LAST - (k + i), n = from_top > CAMP_PAGE_CENTRAL ? from_top : CAMP_PAGE_CENTRAL - from_top;
		page(to, g, on(g, hangs(row, i, k + i)), camp_album_page(n, g->large));
	}
}

void camp_door_paint(uint32_t *to, bool large) {
	const Glass *g = &glass[large];
	SDL_Point light = on(g, (SDL_Point){ LIGHT_X, LIGHT_Y + light_down() });
	light.x += g->aside;
	int lit = 176 + camp_breath(camp.time) * 80 / 256;
	if (large) camp_paint_spot(to, true);
	for (int row = ROWS - 1, k = 0; row >= 0; k += rows[row--].pages) row_of(to, g, row, k, light);
	if (gone(LAST) < 0) {
		const char *word = camp_word(READ_UNKNOWN);
		look_title(light.x - (large ? 12 : 7) - look_title_width(word), light.y - (large ? 4 : 3) + !large, word, NAME);
	}
	if (large) small_light(light.x, light.y, lit);
	else camp_paint_small(light.x, light.y, lit);
}
