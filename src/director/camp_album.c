/* Everywhere MegaMan has ever been, a page each on the lab's great display
 * (camp_stage.h's WALL_ALBUM; docs/game/unknown-caller.md, After he's home):
 * the areas of the player's own three games, read one after the other, each
 * laid down as it is there, the sunny ones on top. One page more is grey,
 * all of them laid over each other, and it has no edge. It is in another
 * place each time somebody speaks, and the page that was there is at the
 * end. */
#include "camp_stage.h"

#include <stdlib.h>
#include <string.h>

#include "camp_screens.h"
#include "camp_words.h"
#include "emu.h"
#include "net_picture.h"
#include "rom.h"

enum { ACROSS = 5, DOWN = 4, PLACES = ACROSS * DOWN, AREAS = CAMP_PAGES, GREY = AREAS };
enum { PAGE_W = CAMP_PAGE_W, PAGE_H = CAMP_PAGE_H, SMALL_W = CAMP_SLIP_W, SMALL_H = CAMP_SLIP_H };      /* a page as large as the picture has it, its edge with it, and on the wall */
_Static_assert(PLACES == AREAS + 1, "A place for each of them and one more");
enum { QUARTER = 65536 / 4, A_TILE = 65536 / 8, SPAN_W = PAGE_W / 2, SPAN_H = PAGE_H / 2 };   /* a pixel to four of the map's; to a tile of it, and a page in those */
enum { FIRST_IN = 24, EACH_IN = 11, FALLS_IN = 5, GREY_IN = 90 };  /* frames: the first page, the least to the next, and how long one is on its way down; and that one */

/* The sky under each is ours: a map has none (rgb) */
static const struct { NetPictureOf map; uint8_t sky[3]; } areas[AREAS] = {
	{ { SLOT_BN5, 0x90, 0, 0 }, { 184, 232, 255 } },          /* ACDC */
	{ { SLOT_BN6, 0x90, 0, 0 }, { 150, 214, 248 } },          /* Central */
	{ { SLOT_BN6, 0x91, 0, 0 }, { 72, 176, 232 } },           /* Seaside */
	{ { SLOT_BN6, 0x92, 0, 0 }, { 196, 240, 160 } },          /* Green */
	{ { SLOT_BN6, 0x94, 1, 0 }, { 176, 224, 255 } },          /* Sky */
	{ { SLOT_BN4, 0x91, 2, 0 }, { 248, 216, 152 } },          /* Town */
	{ { SLOT_BN4, 0x92, 0, 0 }, { 168, 232, 200 } },          /* Park */
	{ { SLOT_BN6, 0x88, 1, 0 }, { 255, 236, 176 } },          /* ACDC's homepage */
	{ { SLOT_BN5, 0x90, 5, 0 }, { 200, 212, 232 } },          /* SciLab */
	{ { SLOT_BN4, 0x93, 2, 0 }, { 232, 184, 136 } },          /* ... and of the countries' one */
	{ { SLOT_BN6, 0x80, 1, 0 }, { 208, 196, 240 } },          /* the robots' computer */
	{ { SLOT_BN6, 0x81, 2, 0 }, { 40, 96, 176 } },            /* the Aquarium's */
	{ { SLOT_BN6, 0x82, 2, 0 }, { 120, 72, 48 } },            /* the JudgeTree's */
	{ { SLOT_BN6, 0x83, 2, 0 }, { 168, 176, 216 } },          /* Mr. Weather's */
	{ { SLOT_BN5, 0x90, 3, 0x524231 }, { 120, 152, 200 } },   /* Oran */
	{ { SLOT_BN5, 0x90, 7, 0 }, { 72, 64, 112 } },            /* End */
	{ { SLOT_BN6, 0x95, 0, 0 }, { 40, 24, 64 } },             /* the Undernet */
	{ { SLOT_BN5, 0x90, 13, 0 }, { 56, 16, 56 } },            /* Nebula */
	{ { SLOT_BN6, 0x96, 1, 0 }, { 24, 32, 48 } },             /* the Graveyard */
};

typedef struct { uint32_t large[PAGE_H][PAGE_W], small[SMALL_H][SMALL_W]; } Page;   /* RGBA8888 */
static struct Album {
	Page page[AREAS + 1];
	uint32_t px[EMU_W * EMU_H];
	NetPicture *map;
	int at;        /* the area that is being read */
	int laid, t;   /* the pages laid down, and the frames since the last */
} *A;

static uint32_t rgba8888(int r, int g, int b) { return (uint32_t)r << 24 | (uint32_t)g << 16 | (uint32_t)b << 8 | 0xFF; }

/* ---- made ---- */

enum { NONE = 0xFF };
static int floor_at(int x, int y) { return A->px[y * EMU_W + x] >> 24 != NONE; }

/* The part of the map a page shows: about three fifths of it floor, so that
 * its paths can be told from what they lead over, and near its middle. How
 * much of it is floor is summed as the page goes by, a row and a column at a
 * time: counted anew for each place it held a PSP up for five frames */
static void look_for(int *u, int *v) {
	enum { FLOOR = SPAN_W * SPAN_H * 3 / 5 };
	int least = 1 << 20, column[EMU_W] = { 0 };
	memset(A->px, NONE, sizeof A->px);
	net_picture_draw(A->px, &(NetFloor){ A->map, 0, 0, A_TILE, 0, 0 }, 1, 0, 0);
	net_picture_gap(A->map, u, v);
	for (int y = 1 - SPAN_H; y + SPAN_H <= EMU_H; ++y) {
		for (int x = 0; x < EMU_W; ++x) column[x] += floor_at(x, y + SPAN_H - 1) - (y > 0 ? floor_at(x, y - 1) : 0);
		if (y < 0 || y & 1) continue;
		int floor = 0;
		for (int x = 1 - SPAN_W; x + SPAN_W <= EMU_W; ++x) {
			floor += column[x + SPAN_W - 1] - (x > 0 ? column[x - 1] : 0);
			if (x < 0 || x & 1) continue;
			int off = abs(floor - FLOOR) * 4 + abs(x + SPAN_W / 2 - 72) / 4 + abs(y + SPAN_H / 2 - 46) / 2;
			if (off >= least) continue;
			least = off;
			*u = (x + SPAN_W / 2) * 8;
			*v = (y + SPAN_H / 2) * 8;
		}
	}
}

/* A page's small picture out of its large one, each pixel all it covers */
static void make_small(Page *p) {
	for (int y = 0; y < SMALL_H; ++y) for (int x = 0; x < SMALL_W; ++x) {
		int sum[3] = { 0 }, n = 0;
		for (int j = 1 + y * (PAGE_H - 2) / SMALL_H; j < 1 + (y + 1) * (PAGE_H - 2) / SMALL_H; ++j)
			for (int i = 1 + x * (PAGE_W - 2) / SMALL_W; i < 1 + (x + 1) * (PAGE_W - 2) / SMALL_W; ++i, ++n)
				for (int c = 0; c < 3; ++c) sum[c] += (int)(p->large[j][i] >> (24 - 8 * c) & 0xFF);
		p->small[y][x] = rgba8888(sum[0] / n, sum[1] / n, sum[2] / n);
	}
}

static void take(int k) {
	Page *p = &A->page[k];
	const uint8_t *sky = areas[k].sky;
	uint32_t under = sky[0] | (uint32_t)sky[1] << 8 | (uint32_t)sky[2] << 16;   /* (the core's order, as net_picture_draw's) */
	int u = 0, v = 0;
	if (A->map) look_for(&u, &v);
	for (int i = 0; i < EMU_W * EMU_H; ++i) A->px[i] = under;
	if (A->map) net_picture_draw(A->px, &(NetFloor){ A->map, u, v, QUARTER, 0, 0 }, 1, PAGE_W / 2, PAGE_H / 2);
	for (int y = 0; y < PAGE_H; ++y) for (int x = 0; x < PAGE_W; ++x) {
		uint32_t c = A->px[y * EMU_W + x];
		bool edge = !x || !y || x == PAGE_W - 1 || y == PAGE_H - 1;
		p->large[y][x] = edge ? rgba8888(236, 244, 248) : rgba8888((int)(c & 0xFF), (int)(c >> 8 & 0xFF), (int)(c >> 16 & 0xFF));
	}
	make_small(p);
}

/* The one that is none of his: every page at once, and no colour left */
static void take_grey(void) {
	Page *p = &A->page[GREY];
	for (int y = 0; y < PAGE_H; ++y) for (int x = 0; x < PAGE_W; ++x) {
		int light = 0;
		for (int k = 0; k < AREAS; ++k) {
			uint32_t c = A->page[k].large[y][x];
			light += (int)(c >> 24) * 3 + (int)(c >> 16 & 0xFF) * 6 + (int)(c >> 8 & 0xFF);
		}
		light = 26 + light / (10 * AREAS) * 5 / 8;
		p->large[y][x] = rgba8888(light * 15 / 16, light * 31 / 32, light);
	}
	make_small(p);
}

/* Where the grey one is, by what was said last: while someone speaks, where
 * the box leaves it in the picture */
static int grey_place(void) {
	static const int8_t at[] = { 13, 6, 9, 2, 8, 0, 7, 5, 16, 3 };
	int line = camp.line - SAY_EVERYWHERE;
	return at[line >= 0 && line < (int)sizeof at ? line : 0];
}
/* How many are laid down before that place has its own: that one is the last */
static int turn_of(int place) { return place == grey_place() ? AREAS : place - (place > grey_place()); }
/* (the one page all the others made room for lies at the end) */
static int page_at(int place) { return place == grey_place() ? GREY : place == PLACES - 1 ? grey_place() : place; }

/* The next page, as soon as it is there */
static void lay(void) {
	if (camp.wall != WALL_ALBUM || camp.wall_t < FIRST_IN) return;
	if (A->laid && ++A->t < EACH_IN) return;
	for (int place = 0; place < PLACES; ++place) {
		int page = page_at(place);
		if (turn_of(place) != A->laid || (page == GREY ? A->at < AREAS : page >= A->at)) continue;
		++A->laid;
		A->t = 0;
		return;
	}
}

bool camp_album_make(void) {
	if (!A && !(A = calloc(1, sizeof *A))) return true;
	lay();
	if (A->at == AREAS) return true;
	if (!A->map && (A->map = net_picture_begin(&areas[A->at].map))) return false;
	if (A->map && !net_picture_step(A->map)) return false;
	/* (an area not to be had is a page with nothing on it) */
	take(A->at++);
	net_picture_free(A->map);
	A->map = NULL;
	if (A->at == AREAS) take_grey();
	return A->at == AREAS;
}

void camp_album_drop(void) {
	if (A) net_picture_free(A->map);
	free(A);
	A = NULL;
}

const uint32_t *camp_album_page(int page, bool large) {
	return !A || page < 0 || page >= A->at ? NULL : large ? A->page[page].large[0] : A->page[page].small[0];
}

/* ---- shown ---- */

/* (that one makes no sound) */
bool camp_album_lands(void) { return A && A->t == FALLS_IN && A->laid <= AREAS; }

static uint32_t mixed(uint32_t under, uint32_t over, int k) {
	uint32_t out = 0xFF;
	for (int shift = 24; shift; shift -= 8) {
		int a = (int)(under >> shift & 0xFF), b = (int)(over >> shift & 0xFF);
		out |= (uint32_t)(a + (b - a) * k / 256) << shift;
	}
	return out;
}

/* (the grey one's edge: how much of it is there `x` pixels in from a side) */
static int soft(int x, int over) { return x >= over ? 256 : 256 * (x + 1) / (over + 1); }

void camp_album_paint(uint32_t *to, bool large) {
	int w = large ? EMU_W : SCI_LAB_GLASS_W, pw = large ? PAGE_W : SMALL_W, ph = large ? PAGE_H : SMALL_H, gap = large ? 4 : 1;
	int left = (w - ACROSS * pw - (ACROSS - 1) * gap) / 2, top = large ? 2 : 1;
	if (!A) return;
	for (int place = 0; place < PLACES; ++place) {
		int turn = turn_of(place), k = page_at(place), t = turn == A->laid - 1 ? A->t : GREY_IN;
		if (turn >= A->laid) continue;
		int x0 = left + place % ACROSS * (pw + gap), y0 = top + place / ACROSS * (ph + gap), down = k != GREY && t < FALLS_IN ? FALLS_IN - t : 0;
		int here = k == GREY ? (150 + camp_breath(camp.time) * 90 / 256) * camp_ease(t, GREY_IN) / 256 : 256 - 32 * down;
		const uint32_t *from = large ? A->page[k].large[0] : A->page[k].small[0];
		for (int y = 0; y < ph; ++y, from += pw) {
			if (y0 + y - down < 0) continue;
			uint32_t *row = &to[(y0 + y - down) * w + x0];
			if (here == 256) { memcpy(row, from, (size_t)pw * sizeof *row); continue; }   /* (it lies there) */
			for (int x = 0; x < pw; ++x) {
				int in = here;
				if (k == GREY) {
					int across = x < pw - 1 - x ? x : pw - 1 - x, along = y < ph - 1 - y ? y : ph - 1 - y;
					in = here * soft(across, pw / 7) / 256 * soft(along, ph / 5) / 256;
				}
				row[x] = mixed(row[x], from[x], in);
			}
		}
	}
}
_Static_assert(ACROSS * PAGE_W + (ACROSS - 1) * 4 <= EMU_W && 2 + DOWN * PAGE_H + (DOWN - 1) * 4 <= EMU_H, "The pages reach out of the picture");
_Static_assert(ACROSS * SMALL_W + ACROSS - 1 <= SCI_LAB_GLASS_W && 1 + DOWN * SMALL_H + DOWN - 1 <= SCI_LAB_GLASS_H, "The pages reach off the glass");
