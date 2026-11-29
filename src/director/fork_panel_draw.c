/* The ROUTE panel's picture (fork_panel.h), a PET screen as BN6's: the
 * band with the page's name and, where it has a second page, the keys
 * that turn to it; the ways in a window across the screen, a row each,
 * laid out alike in a list's letters: its kind's shape and its name, at
 * the row's right end its price in the cursor's gold or its guardian (NEW
 * for one not met, as E-Mail marks a mail), and under the name what it
 * holds or pays; at the foot STATUS's slot with the act's layers to the
 * guardian's diamond, each way's kind its shape, the way under the cursor
 * in the cursor's orange and thicker (an alternative beside the layer it
 * stands in for, a way back a loop home), and beside it the NAVIGATOR box
 * with MegaMan's read of that row, a box of his words at a time, his HP
 * on its tag. Its first layout set a row's facts in small capitals, three
 * lines and a pill; the owner and a review by players of other run-based
 * games found them hard to read and overlapping (docs/game/ways-on.md,
 * The review). Drawing changes nothing. */
#include "fork_panel.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "bn6.h"
#include "bytes.h"
#include "chips.h"
#include "director.h"
#include "fork_panel_state.h"
#include "fork_panel_text.h"
#include "gfx.h"
#include "pet_look.h"
#include "platform.h"
#include "rom.h"
#include "text.h"

#define WIN_X 6
#define WIN_Y 20
#define WIN_W (CORE_W - 2 * WIN_X)
#define NAV_Y (CORE_H - LOOK_RAIL - LOOK_NAV_H)
#define WIN_H (NAV_Y - WIN_Y - 2)
#define SLOT_X 6
#define SLOT_W 60
#define NAV_X (SLOT_X + SLOT_W + 2)
#define FACT rgba(173, 255, 189, 255)   /* a row's second line, FOLDER EDIT's light green */
#define MARK rgba(189, 107, 231, 255)   /* a dark layer's core */
#define SEALED_INK rgba(148, 189, 206, 255)   /* the sealed way's row: dimmer than a list's letters, and read */

/* ---- a kind's shape: a layer's node on the slot, and before a row's name ---- */

/* 7 x 7 round (x, y) in `c`, each kind told by its shape as by any colour:
 * a layer a square, the Undernet's a wedge down, the Glitch layer's torn
 * in two, a dark layer's a frame round a core, a special route's a plus,
 * a way back's an arrowhead, the sealed way's a barred frame: each a
 * silhouette of its own (the first set, squares told by what was inside
 * them, were one shape at a phone's size) */
static void shape(int x, int y, int kind, SDL_Color c, int tear) {
	SDL_Color in = LOOK_NAVY;
	switch (kind) {
	case WAY_UNDERNET:
		/* (a way down: a wedge) */
		for (int r = 0; r < 7; ++r) fill_rect(x - 3 + (r + 1) / 2, y - 3 + r, 7 - 2 * ((r + 1) / 2), 1, c);
		break;
	case WAY_GLITCH:
		/* (a square torn in two, its halves slipped apart; they swap as it tears) */
		fill_rect(x - 3 + 3 * tear, y - 3, 4, 3, c);
		fill_rect(x - 3 * tear, y + 1, 4, 3, c);
		break;
	case WAY_DARK:
		/* (a dark panel: a frame round a core) */
		fill_rect(x - 3, y - 3, 7, 7, c);
		fill_rect(x - 2, y - 2, 5, 5, in);
		fill_rect(x - 1, y - 1, 3, 3, MARK);
		fill_rect(x, y, 1, 1, c);
		break;
	case WAY_SPECIAL:
		fill_rect(x - 1, y - 3, 3, 7, c);
		fill_rect(x - 3, y - 1, 7, 3, c);
		break;
	case WAY_BACK:
		/* (a way back: an arrowhead to the left) */
		for (int r = 0; r < 4; ++r) { fill_rect(x - 3 + r, y - r, 2, 1, c); fill_rect(x - 3 + r, y + r, 2, 1, c); }
		fill_rect(x - 2, y - 1, 6, 3, c);
		break;
	case WAY_SEALED:
		/* (shut: an empty frame, barred) */
		fill_rect(x - 3, y - 3, 7, 7, c);
		fill_rect(x - 2, y - 2, 5, 5, in);
		fill_rect(x - 2, y - 1, 5, 2, c);
		break;
	default:
		fill_rect(x - 3, y - 3, 7, 7, c);
		break;
	}
}

/* ---- the slot: the route, drawn as BN draws a bracket ----
 *
 * BN4's tournament bracket is the series' own picture of ways that meet:
 * plates joined by lines that run straight and turn square. So the route
 * is one: where MegaMan stands at the foot, a plate a layer in STATUS's
 * pill colours with its kind's shape on it, and at the head the guardian,
 * in a slot of his own: his Navi chip's icon from the ROM where MegaMan
 * has met him, "?" where he has not. The way under the cursor is the
 * cursor's gold, its traces a pixel wider, and EQUIP's orange corners
 * stand round the guardian it leads to. (Its first drawing, squares on
 * slanted lines, the owner called amateur and not BN's.) */

#define TRACE_OFF rgba(66, 198, 231, 255)     /* a way's trace: STATUS's pill */
#define TRACE_OFF_LO rgba(16, 140, 239, 255)
#define TRACE_ON rgba(255, 206, 24, 255)      /* ... the cursor's way: the cursor's lit orange */
#define TRACE_ON_LO rgba(214, 107, 0, 255)
#define PLATE_HI rgba(107, 222, 255, 255)
#define PLATE_INK rgba(10, 58, 80, 255)

/* a trace from (x0, y0) to (x1, y1), straight along one axis: two pixels of its colour and one of its shade, the cursor's a pixel more */
static void trace(int x0, int y0, int x1, int y1, bool on, bool dashed) {
	SDL_Color c = on ? TRACE_ON : TRACE_OFF, lo = on ? TRACE_ON_LO : TRACE_OFF_LO;
	int t = on ? 3 : 2, xa = x0 < x1 ? x0 : x1, xb = x0 < x1 ? x1 : x0, ya = y0 < y1 ? y0 : y1, yb = y0 < y1 ? y1 : y0;
	bool flat = ya == yb;
	int len = flat ? xb - xa + 1 : yb - ya + 1;
	for (int i = 0; i < len; i += dashed ? 4 : len) {
		int n = dashed ? (len - i < 2 ? len - i : 2) : len;
		if (flat) { fill_rect(xa + i, ya - t / 2, n, t, c); fill_rect(xa + i, ya - t / 2 + t, n, 1, lo); }
		else { fill_rect(xa - t / 2, ya + i, t, n, c); fill_rect(xa - t / 2 + t, ya + i, 1, n, lo); }
	}
}

/* a layer's plate, 13 x 11 round (x, y): a pill's light top and dark foot, its kind's shape in ink */
static void plate(int x, int y, int kind, bool on, int tear) {
	SDL_Color c = on ? TRACE_ON : TRACE_OFF, hi = on ? rgba(255, 239, 140, 255) : PLATE_HI, lo = on ? TRACE_ON_LO : TRACE_OFF_LO;
	fill_rect(x - 7, y - 6, 15, 13, PLATE_INK);
	fill_rect(x - 6, y - 5, 13, 11, c);
	fill_rect(x - 6, y - 5, 13, 1, hi);
	fill_rect(x - 6, y + 5, 13, 1, lo);
	shape(x, y, kind, PLATE_INK, tear);
}

/* where MegaMan stands: a white plate, his place marked as the PET marks its own */
static void here(int x, int y) {
	fill_rect(x - 5, y - 5, 11, 11, PLATE_INK);
	fill_rect(x - 4, y - 4, 9, 9, WHITE);
	fill_rect(x - 2, y - 2, 5, 5, LOOK_BAND);
	fill_rect(x - 1, y - 1, 3, 3, LOOK_GREEN_HI);
}

/* a chip's icon, 16 x 16 from (x, y), as the folder's list shows it: its
 * record's tiles in the icons' palette, read from the core's copy of the
 * ROM (docs/rom/pet-and-second-screen.md; the second screen draws its own
 * so, second_art.c, a unit above this one) */
static void chip_icon(int chip, int x, int y) {
	const uint8_t *r = chip > 0 ? chips_record(chip) : NULL;
	if (!r) return;
	uint32_t at = get32(r + BN6_CHIP_ICON_PTR);
	if (chips_bytes(at, 128)) rom_tiles(at - 0x08000000u, R.layout->chip_icon_pal, x, y, 2, 2, 0);
}

/* the guardian's place, 18 x 18 round (x, y): STATUS's slot with his Navi
 * chip's icon where MegaMan knows him, "?" where he does not; the sealed
 * way's, barred; EQUIP's corners round the one the cursor's way leads to */
static void guardian_slot(int x, int y, const ForkWay *w, bool on) {
	bool sealed = w->kind == WAY_SEALED;
	fill_rect(x - 9, y - 9, 18, 18, sealed ? SEALED_INK : WHITE);
	fill_rect(x - 8, y - 8, 16, 16, LOOK_SLOT);
	if (sealed) shape(x, y, WAY_SEALED, SEALED_INK, 0);
	else if (w->known && w->boss_chip) chip_icon(w->boss_chip, x - 8, y - 8);
	else if (w->known) { for (int r = 0; r <= 4; ++r) { fill_rect(x - r, y - 4 + r, 2 * r + 1, 1, WHITE); fill_rect(x - r, y + 4 - r, 2 * r + 1, 1, WHITE); } }
	else look_text(x, y - 6, "?", LOOK_TEXT, LOOK_SHADE, TEXT_CENTER);
	if (on) look_corners(x - 11, y - 11, 22, 22);
}

/* the slot's note, a line or two: a way back's price in the price's gold */
static void slot_note(SDL_Rect s, const char *note) {
	int notes = 0;
	for (const char *l = note; *l; ++notes) {
		const char *e = strchr(l, '|');
		char line[24];
		snprintf(line, sizeof line, "%.*s", e ? (int)(e - l) : (int)strlen(l), l);
		look_caps(s.x + (s.w - look_caps_width(line)) / 2, s.y + 3 + notes * 7, line, LOOK_GOLD, LOOK_NAVY_LO);
		if (!e) break;
		l = e + 1;
	}
}

/* a way's place across the slot, `i` of `n` round its middle, `step` apart */
static int across(int cx, int i, int n, int step) {
	if (n == 1) return cx;
	return n == 2 ? cx + (i ? step : -step) : cx + (i - 1) * 19;
}

/* the ways back: a plate each, out from where he stands */
static void slot_back(SDL_Rect s, int n, int on, int cx, int foot) {
	int py = s.y + 30, bus = s.y + 39;
	for (int pass = 0; pass < 2; ++pass)
		for (int i = 0; i < n; ++i) {
			if ((i == on) != (pass == 1)) continue;
			int px = across(cx, i, n, 14);
			trace(cx, foot - 5, cx, bus, i == on, false);
			trace(cx, bus, px, bus, i == on, false);
			trace(px, bus, px, py + 6, i == on, false);
			plate(px, py, WAY_BACK, i == on, 0);
		}
}

/* an act's fork: its second layer and the layer in its place, side by side, both on to the one guardian */
static void slot_fork(SDL_Rect s, const int *at, int on, int cx, int foot) {
	int gy = s.y + 11, top = s.y + 24, py = s.y + 32, bus = s.y + 41;
	for (int pass = 0; pass < 2; ++pass)
		for (int i = 0; i < 2; ++i) {
			if ((i == on) != (pass == 1)) continue;
			int px = across(cx, i, 2, 15);
			trace(cx, foot - 5, cx, bus, i == on, false);
			trace(cx, bus, px, bus, i == on, false);
			trace(px, bus, px, py + 6, i == on, false);
			trace(px, py - 6, px, top, i == on, false);
			trace(px, top, cx, top, i == on, false);
			trace(cx, top, cx, gy + 9, i == on, false);
		}
	for (int i = 0; i < 2; ++i) {
		const ForkWay *w = &FK.o.w[at[i]];
		plate(across(cx, i, 2, 15), py, w->kind, i == on, w->kind == WAY_GLITCH && FK.t / 20 % 3 == 0);
	}
	guardian_slot(cx, gy, &FK.o.w[at[0]], on >= 0);
}

/* an act's ways: a guardian each, side by side over where he stands */
static void slot_ways(SDL_Rect s, const int *at, int n, int on, int cx, int foot) {
	int gy = s.y + 13, bus = s.y + 33;
	for (int pass = 0; pass < 2; ++pass)
		for (int i = 0; i < n; ++i) {
			if ((i == on) != (pass == 1)) continue;
			int gx = across(cx, i, n, 14);
			bool sealed = FK.o.w[at[i]].kind == WAY_SEALED;
			trace(cx, foot - 5, cx, bus, i == on, false);
			trace(cx, bus, gx, bus, i == on, sealed);
			trace(gx, bus, gx, gy + 9, i == on, sealed);
		}
	for (int i = 0; i < n; ++i) guardian_slot(across(cx, i, n, 14), gy, &FK.o.w[at[i]], i == on);
}

static void slot(int x, int y) {
	SDL_Rect s = look_slot(x, y, SLOT_W, LOOK_NAV_H);
	int at[FORK_MOST], n = fork_panel_rows(FK.page, at), cx = s.x + s.w / 2, on = -1, foot = s.y + s.h - 8;
	for (int i = 0; i < n; ++i) if (at[i] == FK.cursor) on = i;
	slot_note(s, FK.o.note[FK.page]);
	if (!n) return;
	if (FK.o.w[at[0]].kind == WAY_BACK) slot_back(s, n, on, cx, foot);
	else if (n == 2 && FK.o.w[at[1]].alt) slot_fork(s, at, on, cx, foot);
	else slot_ways(s, at, n, on, cx, foot);
	here(cx, foot);
}

/* ---- the ways ---- */

/* the Glitch layer's row: its letters break up now and then, as its warp did */
static void glitched(char *s) {
	if (FK.t / 9 % 7) return;
	for (int i = 0; s[i]; ++i)
		if ((i * 7 + FK.t / 9) % 3 == 0 && s[i] != ' ') s[i] = "#%?/"[(i + FK.t / 9) % 4];
}

/* `s` cut to `w` pixels of a list's letters, two dots where it was */
static void fitted(char *s, int w) {
	size_t n = strlen(s);
	if (look_text_width(s) <= w) return;
	while (n > 2 && look_text_width(s) > w) { s[--n] = 0; s[n - 1] = '.'; if (n > 1) s[n - 2] = '.'; }
}

/* a row's words in their ink: plain, a price in the cursor's gold, news in a list's white */
static void words(int x, int y, const char *t, int ink, SDL_Color plain, int align) {
	/* (gold is a price's alone: news stands in white, where E-Mail's own NEW is orange) */
	SDL_Color c = ink == INK_COST ? LOOK_GOLD : ink == INK_NEW ? LOOK_TEXT : plain;
	look_text(x, y, t, c, LOOK_SHADE, align);
}

/* A row, each laid out alike, in a list's letters: the cursor's arrow, its
 * kind's shape, its name, and at the row's right end its price or its
 * guardian; where two rows share the window, under the name what it holds
 * or pays. */
#define NAME_IN (LOOK_CURSOR_W + 14)
static void small_diamond(int x, int y, SDL_Color c, bool filled) {
	for (int r = 0; r <= 3; ++r) fill_rect(x - r, y - 3 + r, 2 * r + 1, 1, c);
	for (int r = 0; r < 3; ++r) fill_rect(x - r, y + 3 - r, 2 * r + 1, 1, c);
	if (!filled) { fill_rect(x - 1, y - 1, 3, 3, LOOK_NAVY); fill_rect(x, y - 2, 1, 5, LOOK_NAVY); fill_rect(x - 2, y, 5, 1, LOOK_NAVY); }
}

#define ROW_TALL 26   /* a row with room for its second line */
static void row(SDL_Rect f, int r, int way, int h, bool two) {
	const ForkWay *w = &FK.o.w[way];
	/* (a row of one line stands in its cell's middle) */
	int y = f.y + r * h + (two ? 2 : (h - LOOK_TEXT_H) / 2), x = f.x + NAME_IN, right = f.x + f.w - 4;
	bool sealed = w->kind == WAY_SEALED, tall = two;
	SDL_Color ink = sealed ? SEALED_INK : LOOK_TEXT;
	if (r) fill_rect(f.x + 2, f.y + r * h, f.w - 4, 1, LOOK_SHADE);
	if (way == FK.cursor) {
		/* (still and faded while an A would take nothing yet; on the sealed way, which no A takes, the arrow as ever) */
		if (FK.t + 1 >= FORK_SEEN && FK.rest >= FORK_REST) look_cursor(f.x + 2, y + 1);
		else look_cursor_scaled(f.x + 2, y + 1, 1, 110);
	}
	shape(f.x + LOOK_CURSOR_W + 7, y + 6, w->kind, ink, w->kind == WAY_GLITCH && FK.t / 20 % 3 == 0);
	bool side = w->side[0] != 0;
	int side_w = side ? look_text_width(w->side) + (w->side_guardian ? 12 : 5) : 0;
	char name[sizeof w->name];
	snprintf(name, sizeof name, "%s", w->name);
	fitted(name, right - side_w - x);
	if (w->kind == WAY_GLITCH) glitched(name);
	look_text(x, y, name, ink, LOOK_SHADE, TEXT_LEFT);
	if (side) words(right, y, w->side, w->side_ink, sealed ? SEALED_INK : FACT, TEXT_RIGHT);
	/* (a guardian's: the slot's diamond before it, hollow for one not met) */
	if (side && w->side_guardian)
		small_diamond(right - side_w + 2, y + 6, w->side_ink == INK_NEW ? LOOK_TEXT : w->side_ink == INK_COST ? LOOK_GOLD : FACT, w->known);
	if (tall && w->fact[0]) words(x, y + LOOK_LINE, w->fact, w->fact_ink, sealed ? SEALED_INK : FACT, TEXT_LEFT);
}

/* ---- MegaMan's read ---- */

/* box `k` of a talk's boxes ("@M ...|@M ..."), its speaker's mark left off; how many there are */
static int read_box(const char *boxes, int k, char *out, size_t n) {
	int count = 0;
	out[0] = 0;
	for (const char *b = boxes; *b; ) {
		const char *end = strchr(b, '|');
		size_t len = end ? (size_t)(end - b) : strlen(b);
		if (count == k) {
			const char *t = b;
			size_t l = len;
			if (l >= 3 && t[0] == '@' && t[2] == ' ') { t += 3; l -= 3; }
			snprintf(out, n, "%.*s", (int)l, t);
		}
		++count;
		if (!end) break;
		b = end + 1;
	}
	return count;
}

static void navigator(int x, int y, int w) {
	SDL_Rect pg = look_navigator(x, y, w, fork_text_navigator(), FACE_MEGAMAN);
	const char *read = FK.o.w[FK.cursor].read;
	char box[160];
	int n = read_box(read, 0, box, sizeof box);
	if (n > 1) read_box(read, (FK.t - FK.moved) / FORK_BOX % n, box, sizeof box);
	look_wrapped(box, pg.x + 4, pg.y + 4, pg.w - 8, 3, LOOK_INK, LOOK_INK_SHADE);
	/* (his HP, the box's tag as KeyItem's: the panel stands over the field's HP box, and a risk is weighed against it) */
	int hp = 0, max = 0;
	director_megaman_hp(&hp, &max);
	char tag[24];
	fork_text_hp(tag, sizeof tag, hp, max);
	int tw = look_caps_width(tag) + 8;
	look_tag(x + w - tw - 3, y + 1, tw, 7, tag, LOOK_BAND);
}

void director_draw_fork(void) {
	if (!FK.up) return;
	int x0 = P.core_x, y0 = P.core_y, at[FORK_MOST], other[FORK_MOST], n = fork_panel_rows(FK.page, at);
	look_screen(x0, y0, CORE_W, CORE_H, fork_text_title(FK.page));
	/* (the band's right end: where the panel has a second page, the keys
	 * that turn to it and its name, as E-Mail names START:SORT; else nothing) */
	if (fork_panel_rows(!FK.page, other) > 0) {
		/* (clear of the band's stripes, which ran through its letters) */
		int hw = look_hint_width(fork_text_turn(), fork_text_page(!FK.page));
		fill_rect(x0 + CORE_W - 10 - hw - 4, y0 + 9, hw + 8, 9, LOOK_GREEN);
		look_band_hint(x0, y0, CORE_W, fork_text_turn(), fork_text_page(!FK.page));
	}
	SDL_Rect f = look_window(x0 + WIN_X, y0 + WIN_Y, WIN_W, WIN_H, 0, false);
	int h = f.h / (n > 2 ? n : 2);
	/* (the page's rows alike: a second line where the cells have room and any row has one) */
	bool two = false;
	for (int r = 0; r < n; ++r) two |= h >= ROW_TALL && FK.o.w[at[r]].fact[0];
	for (int r = 0; r < n; ++r) row(f, r, at[r], h, two);
	slot(x0 + SLOT_X, y0 + NAV_Y);
	navigator(x0 + NAV_X, y0 + NAV_Y, CORE_W - NAV_X - LOOK_RAIL - 1);
	look_fade_in(x0, y0, CORE_W, CORE_H, FK.t);
}
