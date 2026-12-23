/* keynote_slides.h. A slide is W x H pixels in memory (gfx_draw_into),
 * then its colours are counted into the few the screen has. */
#include "keynote_slides.h"

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "achievement_view.h"
#include "bn6.h"
#include "buttons.h"
#include "controls_prompt.h"
#include "emblem_art.h"
#include "gfx.h"
#include "hall_map.h"
#include "keynote_cast.h"
#include "keynote_words.h"
#include "looks.h"
#include "pet_look.h"
#include "rom_text.h"

enum { W = HALL_SCREEN_W, H = HALL_SCREEN_H, INKS = HALL_SCREEN_INKS };

/* BN6's own PET, as its corner of the picture shows it (docs/rom/pet-and-second-screen.md): 2 x 4 tiles and their colours */
enum { PET_ART = 0x6BEC6C, PET_COLOURS = 0x6BEA6C, PET_W = 16, PET_H = 19 };

enum { EVERY = 1 << 15 };   /* the colours there are */

static struct Screen {
	uint32_t px[H * W], under[H * W];   /* the slide, and what a thing drawn on it stands on */
	uint8_t out[2][H * W];              /* its colours' numbers, and the slide's before it, */
	int now;                            /* ... which of them is which */
	uint16_t ink[INKS];                 /* the screen's colours by their numbers */
	uint8_t number[EVERY];              /* any colour's number from 1 on, where `known` has its bit this frame */
	uint8_t known[EVERY / 8];
} *scr;
static uint32_t *px;   /* its slide */

bool slides_open(void) {
	scr = calloc(1, sizeof *scr);
	px = scr ? scr->px : NULL;
	return scr;
}

void slides_close(void) {
	free(scr);
	scr = NULL;
}

/* ---- the picture's colours ---- */

static uint16_t ink_of(uint32_t c) { return (uint16_t)((c >> 27 & 31) | (c >> 19 & 31) << 5 | (c >> 11 & 31) << 10); }

/* Whether the colour has been met this frame: it has from now on */
static bool met(uint16_t c) {
	uint8_t bit = (uint8_t)(1u << c % 8);
	bool was = scr->known[c / 8] & bit;
	scr->known[c / 8] |= bit;
	return was;
}

static bool is_ink(uint16_t c) { return scr->number[c] && scr->ink[scr->number[c] - 1] == c; }

/* The first INKS colours the slide has are the screen's; how many it has of them. One the screen had keeps its number:
 * only what moved is written again, and with BN6's copy of the colours a frame late the rest still looks right */
static int pick(uint16_t *of) {
	bool kept[INKS] = { false };
	int n = 0, at = 0;
	for (int i = 0; i < H * W && n < INKS; ++i) {
		uint16_t c = ink_of(px[i]);
		if (met(c)) continue;
		if (is_ink(c)) kept[scr->number[c] - 1] = true;
		of[n++] = c;
	}
	for (int k = 0; k < n; ++k) {
		if (is_ink(of[k])) continue;
		while (kept[at]) ++at;
		scr->ink[at] = of[k];
		scr->number[of[k]] = (uint8_t)++at;
	}
	return n;
}

static int apart(uint16_t a, uint16_t b) {
	int d = 0;
	for (int k = 0; k < 15; k += 5) d += ((a >> k & 31) - (b >> k & 31)) * ((a >> k & 31) - (b >> k & 31));
	return d;
}

static uint8_t nearest(const uint16_t *of, int n, uint16_t c) {
	int at = 0;
	for (int k = 1; k < n; ++k) if (apart(of[k], c) < apart(of[at], c)) at = k;
	return scr->number[of[at]];
}

static void show(void) {
	uint16_t of[INKS];
	uint8_t *out = scr->out[scr->now];
	memset(scr->known, 0, sizeof scr->known);
	int n = pick(of);
	for (int i = 0; i < H * W; ++i) {
		if (i && px[i] == px[i - 1]) { out[i] = out[i - 1]; continue; }
		uint16_t c = ink_of(px[i]);
		if (!met(c)) scr->number[c] = nearest(of, n, c);
		out[i] = (uint8_t)(scr->number[c] - 1);
	}
	hall_screen(out, scr->out[!scr->now], scr->ink);
	scr->now = !scr->now;
}

/* ---- its pieces ---- */

#define NONE rgba(0, 0, 0, 0)
#define PALE rgba(150, 200, 240, 255)

/* `t` of `n` frames as 0 to 256, quick at first */
static int eased(int t, int n) {
	if (t >= n) return 256;
	if (t <= 0) return 0;
	int left = n - t;
	return 256 - 256 * left * left / (n * n);
}

/* The slides' ground: a colour, lighter towards its foot by `r`, `g`, `b` a step of four rows */
static void ground(SDL_Color top, int r, int g, int b) {
	for (int y = 0, k = 0; y < H; y += 4, ++k) fill_rect(0, y, W, 4, rgba(top.r + r * k, top.g + g * k, top.b + b * k, 255));
}

static void blue(void) { ground(rgba(8, 16, 56, 255), 3, 7, 10); }

/* `s` in the chat box's letters `size` times as large, over their shadow, from x or about it */
static int big_width(const char *s, int size) {
	int x = 0;
	for (int ch, w; (ch = text_next(&s)) != 0; x += w * size) rom_chat_letter(ch, &w);
	return x;
}

static void big(int x, int y, const char *s, int size, SDL_Color c) {
	for (int ch; (ch = text_next(&s)) != 0;) {
		int w;
		const uint8_t *g = rom_chat_letter(ch, &w);
		for (int i = 0; g && i < 12 * 16; ++i) {
			int gx = i % 16, gy = i / 16, v = g[gy * 8 + gx / 2] >> (gx & 1 ? 4 : 0) & 15;
			if (gx < w && v == 3) fill_rect(x + gx * size, y + gy * size, size, size, rgba(0, 0, 24, 160));
			if (gx < w && v == 1) fill_rect(x + gx * size, y + gy * size, size, size, c);
		}
		x += w * size;
	}
}

static void middle(int y, const char *s, int size, SDL_Color c) { big((W - big_width(s, size)) / 2, y, s, size, c); }

/* A slide's name and where to find it, at its foot */
static void title(int y, const char *s) {
	text_draw(W / 2 + 1, y + 1, s, rgba(0, 0, 24, 255), TEXT_CENTER);
	text_draw(W / 2, y, s, WHITE, TEXT_CENTER);
}

/* `s` in the PET's capitals from x on, an arrow for each " > " in it; its width */
static int path(int x, int y, const char *s, SDL_Color c) {
	enum { GAP = 4, ARROW = 3 };
	for (char part[24];; s += 3) {
		const char *end = strstr(s, " > ");
		size_t n = end ? (size_t)(end - s) : strlen(s);
		SDL_strlcpy(part, s, n + 1 < sizeof part ? n + 1 : sizeof part);
		look_caps(x, y, part, c, NONE);
		x += look_caps_width(part);
		if (!end) return x;
		for (int i = 0; i < ARROW; ++i) fill_rect(x + GAP + i, y + i, 1, 5 - 2 * i, c);
		x += 2 * GAP + ARROW;
		s += n;
	}
}

static int path_width(const char *s) { return path(0, 2 * H, s, NONE); }   /* (below the slide: nothing of it is drawn) */

static void where(const char *s) { path((W - path_width(s)) / 2, 48, s, PALE); }

/* ... or the button that does it beside its name */
static void key_title(int y, uint32_t button, const char *s) {
	int kw = control_key_width(button), x = (W - kw - 5 - text_width(s)) / 2;
	control_key(x, y, button, false);
	text_draw(x + kw + 6, y + 1, s, rgba(0, 0, 24, 255), TEXT_LEFT);
	text_draw(x + kw + 5, y, s, WHITE, TEXT_LEFT);
}

void keynote_pet(int x, int y) { rom_tiles(PET_ART, PET_COLOURS, x, y, 2, 4, 0); }

/* ---- the slides ---- */

/* The PET, twice its size; `bluer`: 0 to 256, what was not blue in its blue gone */
static void pet(int t, int bluer) {
	int up = (256 - eased(t, 14)) * 40 / 256, x = 16;
	blue();
	for (int r = 26; r > 0; r -= 3) fill_rect(x + PET_W - r, 29 - r, 2 * r, 2 * r, rgba(120, 190, 255, 14));
	memcpy(scr->under, px, sizeof scr->under);
	rom_tiles_scaled(PET_ART, PET_COLOURS, x, 29 - PET_H + up, 2, 4, 2);
	for (int i = 0; bluer && i < H * W; ++i) {
		uint32_t c = px[i], r = c >> 24, g = c >> 16 & 255, b = c >> 8 & 255;
		if (c == scr->under[i] || b < 150 || r > 180) continue;
		px[i] = (r - r * (uint32_t)bluer / 300) << 24 | (g - g * (uint32_t)bluer / 420) << 16 | (b + (255 - b) * (uint32_t)bluer / 256) << 8 | 255;
	}
	big(62, 4, slide_pet, 2, WHITE);
	big(62, 28, slide_number, 2, WHITE);
}

static void fast(int t) {
	blue();
	for (int i = 0; i < 9; ++i) {
		int x = W - (t * (5 + i % 3) + i * 47) % (W + 60);
		fill_rect(x, 3 + (i * 13) % 31, 22 + 6 * (i % 4), 1, rgba(120, 190, 255, 90));
	}
	for (int i = 0; i < 3; ++i) look_cursor_scaled(30 + 20 * i + (t / 4 + i) % 3 * 2, 2, 3, 255);
	key_title(37, BTN_FAST, slide_fast);
}

/* The hall as the PET's map draws a layer (docs/engine/ui.md): blue floors in the dark, a mark for everybody */
static void plan_dot(int x, int y, int w, SDL_Color c) { fill_rect(70 + (x + y) / 4 - w / 2, 14 + (y - x) / 8 - w / 2, w, w, c); }

/* ... its floor as far as `reach` from the stage's middle, the stage with a bright edge */
static uint32_t plan_floor(int x, int y) {
	int off = abs(x) > abs(y) ? abs(x) : abs(y);
	if (off <= HALL_STAGE) return off > HALL_STAGE - 6 ? 0x7BDEFFFFu : 0x2994DEFFu;
	return x < -HALL_STAGE - 8 || y > HALL_STAGE + 8 ? 0x105A94FFu : 0x0C4470FFu;
}

static void plan_room(int reach) {
	fill_rect(0, 0, W, H, rgba(4, 12, 28, 255));
	for (int x = 8; x < W; x += 12) fill_rect(x, 0, 1, H, rgba(12, 32, 56, 255));
	for (int y = 4; y < H; y += 12) fill_rect(0, y, W, 1, rgba(12, 32, 56, 255));
	for (int i = 0; i < H * W; ++i) {
		int u = 4 * (i % W - 70), v = 4 * (i / W - 14), x = u / 2 - v, y = u / 2 + v;
		if (x <= 56 && y >= -56 && x >= -212 && y <= 212 && abs(u) + abs(v) <= reach) px[i] = plan_floor(x, y);
	}
	for (int i = 0; i < 2 * HALL_ROWS && reach > 220; ++i) {
		const HallRow *r = &hall_rows[i / 2];
		for (int k = 0; k <= HALL_SEAT * r->seats; k += 4) plan_dot(i & 1 ? -r->y - k : r->x, i & 1 ? -r->x : r->y + k, 1, rgba(74, 165, 222, 255));
	}
}

static void plan_people(int t, bool who) {
	for (int i = 0; i < CAST_COUNT; ++i) {
		CastPlace p = cast_place(i);
		if (i == CAST_VIRUS || i == CAST_MEGAMAN) continue;
		if (i == CAST_WILY) {
			if (who && t / 8 % 2) plan_dot(p.x, p.y, 4, rgba(255, 64, 48, 255));
		} else plan_dot(p.x, p.y, 2, i == CAST_DAD ? LOOK_PANEL_GOLD : rgba(99, 247, 115, 255));
	}
}

static void plan(int t, bool who) {
	int reach = 24 + t * 10;   /* (it draws itself from the stage outwards) */
	plan_room(reach);
	if (reach > 300) plan_people(t, who);
	int kw = control_key_width(BTN_SELECT);
	control_key(3, H - 15, BTN_SELECT, false);
	look_caps(3 + kw + 3, H - 11, slide_map, WHITE, NONE);
}

/* Every colour there is, a palette a row, and one of them after another looked at */
static void colours(int t) {
	fill_rect(0, 0, W, H, rgba(8, 16, 56, 255));
	for (int i = 0; i < LOOK_PALETTES * LOOK_COLOURS; ++i) {
		int p = i / LOOK_COLOURS, k = i % LOOK_COLOURS;
		uint16_t c = looks_colour(p, k);
		if (p + k > t) continue;
		fill_rect(16 + 6 * k, 4 + 3 * p, 5, 2, rgba((c & 31) << 3, (c >> 5 & 31) << 3, (c >> 10 & 31) << 3, 255));
	}
	int at = (t / 12 * 37) % (LOOK_PALETTES * LOOK_COLOURS), x = 15 + 6 * (at % LOOK_COLOURS), y = 3 + 3 * (at / LOOK_COLOURS);
	if (t > 30) {
		fill_rect(x, y, 7, 1, WHITE);
		fill_rect(x, y + 3, 7, 1, WHITE);
		fill_rect(x, y, 1, 4, WHITE);
		fill_rect(x + 6, y, 1, 4, WHITE);
	}
	where(slide_colours_where);
}

static void den(int t) {
	ground(rgba(90, 190, 240, 255), 4, 3, 0);
	fill_rect(0, 27, W, H - 27, rgba(66, 173, 66, 255));
	fill_rect(0, 27, W, 2, rgba(140, 222, 90, 255));
	int hop = t / 6 % 6;
	sprite_draw_into(sprite_get(BN6_SPRITES_VIRUSES, 1), 0, 0, 64, 27 - (hop < 3 ? hop * 2 : (5 - hop) * 2), 0, 1);
	fill_rect(0, 31, W, H - 31, rgba(8, 40, 40, 170));
	title(33, slide_den);
	where(slide_den_where);
}

/* The songs counted, and what their sound does */
static void songs(int t, const char *words) {
	char n[8];
	keynote_counted(n, sizeof n, words, KEYNOTE_SONGS);
	blue();
	for (int b = 0; b < 16; ++b) {
		int h = 3 + abs((t * (5 + b * 7 % 5) / 6 + 11 * b) % 34 - 17);
		fill_rect(1 + 8 * b, 46 - h, 6, h, rgba(24 + 6 * b, 90 + 5 * b, 200, 255));
	}
	int w = big_width(n, 2);
	big((W - w - 6 - text_width(slide_songs)) / 2, 8, n, 2, WHITE);
	text_draw((W + w + 6 - text_width(slide_songs)) / 2, 18, slide_songs, LOOK_PANEL_GOLD, TEXT_LEFT);
	where(slide_songs_where);
}

/* The Navi Log's first page, one after another */
static void emblems(int t) {
	blue();
	for (int i = 0; i < achievement_rows(0) && t > 5 * i; ++i) {
		AchievementRow r = achievement_row(0, i);
		r.earned = true;
		r.pinned = r.fresh = false;
		int drop = (256 - eased(t - 5 * i, 9)) * 12 / 256;
		emblem_slot(4 + 24 * (i % 5), 1 + 23 * (i / 5) - drop, r, false, 0);
	}
	where(slide_emblems_where);
}

/* The Net Square: MegaMen in what each of them wears */
static void square(int t) {
	static const uint8_t swap[5][3] = { { 24, 16, 8 }, { 8, 16, 24 }, { 16, 24, 8 }, { 8, 24, 16 }, { 16, 8, 24 } };
	blue();
	for (int i = 0; i < 5; ++i) {
		int from = 12 + 21 * i, hop = (t / 5 + 3 * i) % 8;
		sprite_draw_into(sprite_get(6, BN6_OW_MEGAMAN), BN6_OW_ANIM_ARMS_UP * (hop < 4), 0, from + 10, 31 - (hop < 4 ? 2 : 0), 0, 1);
		for (int y = 0; i && y < 36; ++y)
			for (int x = from; x < from + 21; ++x) {
				uint32_t c = px[y * W + x], was = px[y * W];
				if (c != was) px[y * W + x] = (c >> swap[i][0] & 255) << 24 | (c >> swap[i][1] & 255) << 16 | (c >> swap[i][2] & 255) << 8 | 255;
			}
	}
	title(33, slide_square);
	where(slide_square_where);
}

/* A small thing on a card of its own, the next one pushing it out */
static void card(int i, int in) {
	int x = (256 - eased(in, 8)) * W / 256;
	fill_rect(x, 0, W, H, i & 1 ? rgba(0, 90, 74, 255) : rgba(24, 57, 132, 255));
	fill_rect(x, 34, W, 1, rgba(255, 255, 255, 90));
	text_draw(x + W / 2 + 1, 19, slide_cards[i][0], rgba(0, 0, 24, 255), TEXT_CENTER);
	text_draw(x + W / 2, 18, slide_cards[i][0], WHITE, TEXT_CENTER);
	path(x + (W - path_width(slide_cards[i][1])) / 2, 39, slide_cards[i][1], rgba(255, 230, 140, 255));
}

static void small_things(int t) {
	enum { SHOWN = 34 };
	int i = t / SHOWN % (SLIDE_CARDS - 1);
	if (t >= SHOWN) card((t / SHOWN - 1) % (SLIDE_CARDS - 1), SHOWN);
	card(i, t % SHOWN);
}

static void night(void) {
	ground(rgba(4, 4, 24, 255), 2, 2, 6);
	for (int i = 0; i < 24; ++i) fill_rect(i * 53 % W, i * 29 % H, 1, 1, rgba(200, 220, 255, 60 + 7 * (i % 20)));
	middle(4, slide_good, 2, WHITE);
	middle(27, slide_night, 2, WHITE);
}

static void one_more(int t) { middle(21, slide_thing, 1, rgba(255, 255, 255, eased(t, 40) * 255 / 256)); }

/* A bar with round ends about the slide's middle: `half` as wide, 2 * `r` high */
static void pill(int half, int y, int r, SDL_Color c) {
	for (int k = 0; k < 2 * r; ++k) {
		int off = 2 * k + 1 - 2 * r, in = 0;   /* (half pixels from its middle) */
		while (4 * (r - in) * (r - in) + off * off > 4 * r * r + 2 * r) ++in;
		fill_rect(W / 2 - half + in, y + k, 2 * (half - in), 1, c);
	}
}

static void capsule_slide(int t) {
	int half = 14 + eased(t - 10, 14) * 24 / 256;
	blue();
	pill(half, 7, 11, LOOK_EDGE);
	pill(half - 2, 9, 9, LOOK_NAVY);
	for (int b = 0; b < 5; ++b) {
		int h = 2 + abs((t * (3 + b) / 7 + 4 * b) % 20 - 10);
		fill_rect(W / 2 - 14 + 6 * b, 18 - h / 2, 4, h, LOOK_PANEL_GOLD);
	}
	key_title(37, BTN_CAPSULE, slide_capsule);
}

static void price(int t, bool gone) {
	blue();
	int w = big_width(slide_price, 2), cut = gone ? eased(t, 9) * (w + 12) / 256 : 0;
	if (gone && t > 26) {
		int up = (256 - eased(t - 26, 10)) * 30 / 256;
		middle(16 + up, slide_free, 2, LOOK_PANEL_GOLD);
		return;
	}
	middle(16, slide_price, 2, WHITE);
	fill_rect((W - w) / 2 - 6, 28, cut, 3, rgba(255, 49, 33, 255));
}

void slide_draw(Slide s, int t) {
	if (s == SLIDE_NONE && t) return;   /* (dark since its first frame) */
	gfx_draw_into(px, W, H, W * 4);
	fill_rect(0, 0, W, H, BLACK);
	switch (s) {
	case SLIDE_PET: pet(t, 0); break;
	case SLIDE_BLUER: pet(100, eased(t, 30)); break;
	case SLIDE_FAST: fast(t); break;
	case SLIDE_MAP: plan(t, false); break;
	case SLIDE_WHO: plan(100 + t, true); break;
	case SLIDE_COLOURS: colours(t); break;
	case SLIDE_DEN: den(t); break;
	case SLIDE_THOUSAND: songs(t, slide_thousand); break;
	case SLIDE_COUNTED: songs(t, slide_counted); break;
	case SLIDE_EMBLEMS: emblems(t); break;
	case SLIDE_SQUARE: square(t); break;
	case SLIDE_SMALL: small_things(t); break;
	case SLIDE_JACK: card(SLIDE_CARDS - 2, W); card(SLIDE_CARDS - 1, t); break;
	case SLIDE_NIGHT: night(); break;
	case SLIDE_THING: one_more(t); break;
	case SLIDE_CAPSULE: capsule_slide(t); break;
	case SLIDE_PRICE: price(t, false); break;
	case SLIDE_FREE: price(t, true); break;
	default: break;
	}
	gfx_draw_into(NULL, 0, 0, 0);
	show();
}
