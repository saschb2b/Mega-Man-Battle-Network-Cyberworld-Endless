/* Yai's map of the layer, in the colours of the PET's own
 * (docs/game/friend-duties/the-way-home.md): the floor drawn once, and on
 * it the signs, whoever walks by them and what they say. */
#include "duty_glide.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "bn6_expression.h"
#include "cafe_game.h"
#include "controls_prompt.h"
#include "director_map_art.h"
#include "gfx.h"
#include "lcd_canvas.h"
#include "pet_look.h"
#include "platform.h"
#include "run.h"
#include "text.h"

enum { LIFT = 3, WALL = 4 };                                /* a raised panel's height, the edge below it */
enum { WIDE = 240, TALL = 160, EDGE = 3, FACE_W = 46, FACE_H = 54, HIM_W = 62, HIM_H = 44 };
static int S = 6, H = 3;                                    /* half a panel across and down */

/* ---- the floor, drawn once ---- */

static struct {
	SDL_Texture *map;
	int lost, w, h;
	unsigned colours;
	bool right, low;      /* Yai's corner at the top, Glide's at the foot */
} T;

void glide_shut(void) {
	if (T.map && T.lost == P.textures_lost) SDL_DestroyTexture(T.map);
	T.map = NULL;
}

/* A panel's middle on the drawn floor */
static SDL_Point panel_at(const GlideMap *m, int x, int y) {
	return (SDL_Point){ (x - y - m->left + 1) * S, (x + y - m->top + 1) * H + LIFT - (m->floor[y][x] == 2 ? LIFT : 0) };
}

static uint32_t argb(SDL_Color c) { return 0xFF000000u | (uint32_t)c.r << 16 | (uint32_t)c.g << 8 | c.b; }

static void row(uint32_t *px, int x, int y, int w, uint32_t c) {
	for (int i = 0; i < w; ++i)
		if (x + i >= 0 && x + i < T.w && y >= 0 && y < T.h) px[y * T.w + x + i] = c;
}

static int floor_of(const GlideMap *m, int x, int y) { return x < 0 || y < 0 || x >= MAP_W || y >= MAP_H ? 0 : m->floor[y][x]; }

/* One panel with the edge below it, a lit rim where nothing is behind it */
static void panel(uint32_t *px, const GlideMap *m, const MapPalette *c, int x, int y) {
	SDL_Point at = panel_at(m, x, y);
	int up = m->floor[y][x], drop = WALL + (up == 2 ? LIFT : 0);
	uint32_t face = argb(up == 2 ? c->raise_top : c->floor_top), seam = argb(up == 2 ? c->raise_seam : c->floor_seam);
	uint32_t rim = argb(up == 2 ? c->raise_rim : c->floor_rim), hi = argb(up == 2 ? c->raise_hi : c->floor_hi);
	for (int k = 0; k < H; ++k) {
		int w = S - 2 * k;
		if (floor_of(m, x, y + 1) < up)
			for (int d = 1; d <= drop; ++d) row(px, at.x - S + 2 * k, at.y + k + d, 2, argb(d < drop ? c->floor_side : c->floor_dark));
		if (floor_of(m, x + 1, y) < up)
			for (int d = 1; d <= drop; ++d) row(px, at.x + S - 2 - 2 * k, at.y + k + d, 2, argb(c->floor_dark));
		row(px, at.x - w, at.y - k, 2 * w, seam);
		row(px, at.x - w, at.y + k, 2 * w, seam);
		if (w > 1) {
			row(px, at.x - w + 1, at.y - k, 2 * w - 2, k ? hi : face);
			row(px, at.x - w + 1, at.y + k, 2 * w - 2, face);
		}
		if (!floor_of(m, x - 1, y)) row(px, at.x - S + 2 * k, at.y - k, 2, rim);
		if (!floor_of(m, x, y - 1)) row(px, at.x + S - 2 - 2 * k, at.y - k, 2, rim);
	}
}

static const MapPalette *colours(const GlideRound *g) {
	return g->real ? map_art_palette(run.biome, run.side_kind, false) : map_art_palette(BIOME_GREEN, LAYER_NORMAL, false);
}

static bool floor_ready(const GlideRound *g) {
	const GlideMap *m = &g->map;
	if (T.map && T.lost == P.textures_lost && T.colours == lcd_canvas_gen()) return true;
	glide_shut();
	S = (m->right - m->left + 2) * 8 <= WIDE && (m->foot - m->top + 2) * 4 <= TALL - 24 ? 8 : 6;
	H = S / 2;
	T.w = (m->right - m->left + 2) * S;
	T.h = (m->foot - m->top + 2) * H + LIFT + WALL;
	uint32_t *px = calloc((size_t)(T.w * T.h), sizeof *px);
	if (!px) return false;
	for (int v = m->top; v <= m->foot; ++v)
		for (int x = 0; x < MAP_W; ++x)
			if (floor_of(m, x, v - x)) panel(px, m, colours(g), x, v - x);
	lcd_canvas_pixels(px, T.w * T.h);
	T.map = SDL_CreateTexture(P.renderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STATIC, T.w, T.h);
	T.lost = P.textures_lost;
	T.colours = lcd_canvas_gen();
	if (T.map) {
		SDL_SetTextureBlendMode(T.map, SDL_BLENDMODE_BLEND);
		SDL_UpdateTexture(T.map, NULL, px, T.w * 4);
	}
	free(px);
	return T.map != NULL;
}

/* ---- where things are ---- */

static const GlideRound *g;
static SDL_Point V;        /* the drawn floor's corner on the screen */

static SDL_Point cell_at(int c) {
	SDL_Point p = panel_at(&g->map, c % MAP_W, c / MAP_W);
	return (SDL_Point){ V.x + p.x, V.y + p.y };
}
static SDL_Point spot_at(int i) { return cell_at(g->map.spot[i].y * MAP_W + g->map.spot[i].x); }

static SDL_Point between(SDL_Point a, SDL_Point b, int t, int n) {
	t = t < 0 ? 0 : t > n ? n : t;
	return (SDL_Point){ a.x + (b.x - a.x) * t / n, a.y + (b.y - a.y) * t / n };
}

/* `at` 256 a panel along the walk */
static SDL_Point on_way(int at) {
	int k = at / 256, last = g->panels - 1;
	return k >= last ? cell_at(g->cell[last]) : between(cell_at(g->cell[k]), cell_at(g->cell[k + 1]), at % 256, 256);
}

/* Room round the floor for heads at the top and the keys at the foot */
enum { HEADS = 36, KEYS = 18, SIDES = 10, LABEL = 15 };
enum { OPENING = 40 };     /* frames on their home before she shows where they are */

static int slide(int on, int middle, int before, int room, int size) {
	int most = before, least = room - size;
	if (least >= most) return (most + least) / 2;
	return middle - on > most ? most : middle - on < least ? least : middle - on;
}

/* Where the drawn floor lies with `on` of it in the middle, or as near to
 * it as its edges let it */
static SDL_Point view(SDL_Point on) {
	const GlideSpot *h = &g->map.spot[g->map.home];
	int foot = panel_at(&g->map, h->x, h->y).y + LABEL;
	return (SDL_Point){ slide(on.x, WIDE / 2, SIDES, WIDE - SIDES, T.w), slide(on.y, 92, HEADS, TALL - KEYS, foot > T.h ? foot : T.h) };
}

/* Out over Yai's marks as they pop up and back to them, where one of them
 * lies outside the picture */
static SDL_Point over_marks(void) {
	SDL_Point there = spot_at(g->map.home), at = view(there), far = there;
	int t = g->age - MARK_FROM + 6, out = MARK_EACH * g->marks + 8;
	for (int i = 0; i < g->marks; ++i) {
		SDL_Point p = cell_at(g->mark[i].cell);
		if (at.x + p.x < 6 || at.x + p.x > WIDE - 6 || at.y + p.y < 12 || at.y + p.y > TALL - 4) far = p;
	}
	return t < out ? between(there, far, t, out) : between(far, there, t - out - 6, MARK_BACK - 14);
}

/* What the picture is about: the cursor, or whoever walks in front */
static SDL_Point focus(void) {
	SDL_Point cursor = between(spot_at(g->was), spot_at(g->cursor), g->moved, 10), start = spot_at(g->puzzle.start);
	if (g->phase == PLANNING && g->walks) return between(start, cursor, g->age, 24);
	if (g->phase == PLANNING) return g->moved < g->age || g->age > OPENING + 60 ? cursor : between(spot_at(g->map.home), cursor, g->age - OPENING, 60);
	if (g->phase == WALKING && !g->step && g->pause) return between(cursor, start, SEND_OFF - g->pause, SEND_OFF);
	return g->phase == ALL_HOME ? over_marks() : on_way(glide_walker(g, 0));
}

/* A map larger than the screen goes along with it. A fall shakes it. */
static void look_at(int x, int y) {
	V = (SDL_Point){ 0, 0 };
	SDL_Point at = view(focus());
	V = (SDL_Point){ x + at.x, y + at.y };
	if (g->phase == STUCK && g->route.end == DEAD_END && g->age < 12) V.y += g->age / 2 % 2 ? 2 - g->age / 6 : g->age / 6 - 2;
}

/* ---- on the floor ---- */

static void oval(int x, int y, int w, SDL_Color c) {
	static const int wide[] = { 6, 5, 3 };
	for (int k = -2; k <= 2; ++k) {
		int half = w * wide[abs(k)] / 6;
		fill_rect(x - half, y + k, 2 * half, 1, c);
	}
}

/* Where the last walk went, a shoe a panel */
static void footprints(void) {
	for (int y = 0; y < MAP_H; ++y)
		for (int x = 0; g->trod[y] && x < MAP_W; ++x) {
			if (!(g->trod[y] >> x & 1)) continue;
			SDL_Point p = cell_at(y * MAP_W + x);
			int side = (x + y) % 2 ? 2 : -2;
			fill_rect(p.x + side - 1, p.y - 1, 2, 1, LOOK_PAGE);
			fill_rect(p.x + side, p.y, 2, 1, LOOK_EXIT);
		}
}

/* The lane a sign sends them down, in gold, moving that way */
static void pointed(int spot) {
	const GlideSpot *s = &g->map.spot[spot];
	int way = s->way[g->puzzle.sign[spot]], n = glide_len(&g->map, way);
	for (int k = 1; k <= 6 && k < n; ++k) {
		SDL_Point p = cell_at(glide_cell(&g->map, way, k));
		bool lit = (k + 60 - g->tick / 5 % 60) % 3 == 0;
		oval(p.x, p.y, 4, LOOK_EXIT);
		oval(p.x, p.y, 3, lit ? LOOK_PAGE : LOOK_GOLD);
	}
}

/* The arrow on a sign the way (dx, dy) of the grid heads on the screen:
 * along the grid it slants, across it it stands or lies */
static void arrow(int x, int y, int dx, int dy, SDL_Color c) {
	static const uint16_t slant[9] = { 0x180, 0x1C1, 0x0E3, 0x077, 0x03F, 0x01F, 0x01F, 0x07F, 0x0FF };
	static const uint16_t up[9] = { 0x010, 0x038, 0x07C, 0x0FE, 0x1FF, 0x038, 0x038, 0x038, 0x038 };
	int a = 5 * abs(dx), b = 5 * abs(dy), sx = dx - dy, sy = dx + dy;
	bool along = a < 2 * abs(dy) || b < 2 * abs(dx);
	for (int v = 0; v < 9; ++v)
		for (int u = 0; u < 9; ++u) {
			int row, bit;
			if (along) { row = sy > 0 ? v : 8 - v; bit = sx > 0 ? u : 8 - u; }
			else if (abs(sy) > abs(sx)) { row = sy < 0 ? v : 8 - v; bit = u; }
			else { row = sx < 0 ? u : 8 - u; bit = v; }
			if ((along ? slant : up)[row] >> (8 - bit) & 1) fill_rect(x - 4 + u, y - 4 + v, 1, 1, c);
		}
}

enum { BOARD_W = 17, BOARD_H = 13, POST = 7 };
static SDL_Color tint(SDL_Color c, Uint8 a) { c.a = a; return c; }

static void board(int x, int y, int w, Uint8 a) {
	fill_rect(x - w / 2, y - BOARD_H / 2 - 1, w, BOARD_H + 2, tint(LOOK_EXIT, a));
	fill_rect(x - w / 2 - 1, y - BOARD_H / 2, w + 2, BOARD_H, tint(LOOK_EXIT, a));
	fill_rect(x - w / 2, y - BOARD_H / 2, w, BOARD_H, tint(LOOK_GOLD, a));
	fill_rect(x - w / 2, y - BOARD_H / 2, w, 1, tint(LOOK_PAGE, a));
	fill_rect(x - w / 2, y + BOARD_H / 2, w, 1, tint(LOOK_ORANGE, a));
}

/* As he holds it and as it flies, nothing written on it yet */
static void blank(int x, int y) {
	fill_rect(x - 2, y, 4, POST + 1, LOOK_EXIT);
	fill_rect(x - 1, y, 2, POST, LOOK_METAL_HI);
	board(x, y - BOARD_H / 2, BOARD_W, 255);
}

/* The way heads on the screen as it does on the floor. It spins once
 * round its post as it is turned, and lands with a bounce. */
static void sign(int spot) {
	static const int spin[] = { 5, 1, 7, 13 };
	const GlideSpot *s = &g->map.spot[spot];
	SDL_Point p = spot_at(spot);
	int way = g->puzzle.sign[spot], x = p.x, y = p.y;
	bool turning = g->phase == PLANNING && spot == g->cursor && g->turned < 8;
	fill_rect(x - 2, y - POST, 4, POST, LOOK_EXIT);
	fill_rect(x - 1, y - POST, 2, POST - 1, LOOK_METAL_HI);
	y -= POST + BOARD_H / 2;
	board(x, y, turning ? spin[g->turned / 2] : BOARD_W, 255);
	if (turning) return;
	arrow(x, y, s->dx[way], s->dy[way], LOOK_EXIT);
}

void glide_post(int x, int y, int dx, int dy) {
	Uint8 a = (Uint8)gfx_obj_alpha;
	fill_rect(x - 5, y - 1, 10, 3, rgba(47, 28, 54, 100 * a / 255));
	fill_rect(x - 2, y - 14, 4, 14, tint(LOOK_EXIT, a));
	fill_rect(x - 1, y - 14, 2, 13, tint(LOOK_METAL_HI, a));
	y -= 14 + BOARD_H / 2;
	board(x, y, BOARD_W, a);
	arrow(x, y, dx, dy, tint(LOOK_EXIT, a));
}

/* What the buttons do here, away from Glide */
typedef struct { uint32_t button; const char *what; } Key;

static int keys_now(Key *k) {
	bool them = g->cursor == g->puzzle.start, up = !them && g->puzzle.sign[g->cursor] >= 0;
	int n = 0;
	if (g->phase == PLANNING) {
		k[n++] = (Key){ BTN_A, them ? "Go!" : up ? "Turn" : "Sign" };
		if (up || g->leaving) k[n++] = (Key){ BTN_B, up ? "Take" : "Leave" };
		if (!them) k[n++] = (Key){ BTN_START, "Go!" };
	} else if (g->phase == WALKING) k[n++] = (Key){ BTN_A, "Hurry!" };
	return n;
}

static SDL_Rect keys_bar(const Key *k, int n) {
	int w = 0;
	for (int i = 0; i < n; ++i) w += control_hint_width(k[i].button, k[i].what) + 6;
	return (SDL_Rect){ P.core_x + (T.low ? 3 : WIDE - 3 - w), P.core_y + 143, w, n ? 15 : 0 };
}

static void keys(void) {
	Key k[3];
	int n = keys_now(k);
	SDL_Rect r = keys_bar(k, n);
	if (n) fill_rect(r.x, r.y, r.w, r.h, rgba(10, 38, 65, 225));
	for (int i = 0, x = r.x + 3; i < n; ++i) {
		control_hint(x, r.y + 2, k[i].button, k[i].what);
		x += control_hint_width(k[i].button, k[i].what) + 6;
	}
}

/* Where they are to go, and where they are */
static void home(void) {
	SDL_Point p = spot_at(g->map.home);
	int t = g->tick % 60;
	oval(p.x, p.y, 11, LOOK_EXIT);
	oval(p.x, p.y, 10, LOOK_EDGE_HI);
	oval(p.x, p.y, 7, LOOK_NAVY);
	oval(p.x, p.y, 1 + t / 10, LOOK_EDGE_HI);
	Key k[3];
	int n = keys_now(k);
	SDL_Rect bar = keys_bar(k, n), label = { p.x - 18, p.y + 5, 36, 10 };
	if (!SDL_HasIntersection(&bar, &label)) cafe_caption(p.x, p.y + 6, "HOME", true);
}

static void forks(void) {
	for (int i = 0; i < g->map.spots; ++i) {
		if (g->map.spot[i].ways < 3 || i == g->map.home) continue;
		SDL_Point p = spot_at(i);
		oval(p.x, p.y, 7, LOOK_EXIT);
		oval(p.x, p.y, 6, LOOK_PAGE);
		oval(p.x, p.y, 3, LOOK_EDGE);
	}
}

/* They have been there for it on this walk */
static bool had(int spot) {
	int n = g->phase == PLANNING ? 0 : g->phase == WALKING ? g->step : g->route.n;
	for (int k = 0; k < n; ++k)
		if (g->route.then[k] == FOUND_IT && glide_to(&g->map, g->route.way[k]) == spot) return true;
	return false;
}

static void parcel(int x, int y) {
	fill_rect(x - 5, y - 8, 10, 8, LOOK_EXIT);
	fill_rect(x - 4, y - 7, 8, 6, rgba(206, 148, 82, 255));
	fill_rect(x - 1, y - 7, 2, 6, LOOK_ORANGE);
	fill_rect(x - 4, y - 7, 8, 1, LOOK_PAGE);
}

/* The letter box a parcel is for */
static void address(int x, int y, bool full) {
	fill_rect(x - 2, y - 9, 4, 9, LOOK_EXIT);
	fill_rect(x - 1, y - 9, 2, 8, LOOK_METAL_HI);
	fill_rect(x - 7, y - 19, 14, 11, LOOK_EXIT);
	fill_rect(x - 6, y - 18, 12, 9, LOOK_EDGE_LO);
	fill_rect(x - 6, y - 18, 12, 2, LOOK_EDGE_HI);
	fill_rect(x - 4, y - 14, 8, 2, LOOK_EXIT);
	fill_rect(x + 7, y - (full ? 22 : 16), 2, full ? 8 : 3, LOOK_ORANGE);
	if (full) parcel(x - 12, y + 1);
}

static void treasures(void) {
	for (int i = 0; i < g->map.spots; ++i) {
		if (!(g->puzzle.shiny >> i & 1)) continue;
		SDL_Point p = spot_at(i);
		if (g->puzzle.habit == DELIVERY) address(p.x, p.y, had(i));
		else if (!had(i)) map_art_crystal(p.x - 3, p.y - 9 - (g->tick / 14 + i) % 2, LOOK_ORANGE, false, 255, true, g->tick);
	}
}

/* Yai's marks on the layer's own floor, one after another as she makes them */
static void marks(void) {
	int f = g->age - MARK_FROM;
	for (int i = 0; g->phase == ALL_HOME && i < g->marks && f >= MARK_EACH * i; ++i) {
		SDL_Point p = cell_at(g->mark[i].cell);
		int t = f - MARK_EACH * i, hop = t < 12 ? t * (12 - t) / 3 : 0;
		map_art_crystal(p.x - 3, p.y - 8 - hop, map_art_mystery(g->mark[i].colour), false, 255, true, g->tick);
		if (t < 16) sprite_draw_frame(sprite_get(SPR_HIT, BN6_FX_SPARKLE), 1, t / 2, p.x, p.y - 5, false, 0, FX_NO_SHADOW | FX_HALF);
	}
}

/* ---- what they say ---- */

enum { MARGIN = 5, WORDS_MOST = 118 };
enum { OVER, OVER_LEFT, OVER_RIGHT, AT_LEFT, AT_RIGHT, UNDER, UNDER_LEFT, UNDER_RIGHT, PLACES };
enum { THEY, HE, SHE, WHO_STAYS, SPEAKERS };

/* Whoever says it: his feet, how tall he is and half his width */
typedef struct { int x, y, tall, half; } Mouth;

static int longest_word(const char *s) {
	int most = 0;
	while (*s) {
		char word[24];
		size_t n = strcspn(s, " ");
		snprintf(word, sizeof word, "%.*s", (int)n, s);
		most = SDL_max(most, look_text_width(word));
		s += n + (s[n] == ' ');
	}
	return most;
}

/* His words in that many lines, on one side of him */
static SDL_Rect bubble_at(const Mouth *m, int place, const char *s, int lines) {
	int most = look_text_width(s), wide = lines < 2 ? most : SDL_max(most / lines + 8, longest_word(s));
	while (wide < most && wide < WIDE - 4 * MARGIN && look_wrapped_lines(s, wide + 2) > lines) wide += 4;
	int w = wide + 2 * MARGIN, h = 13 * look_wrapped_lines(s, wide + 2) + 4;
	SDL_Rect r = { m->x - w / 2, place < AT_LEFT ? m->y - m->tall - 5 - h : m->y + 9, w, h };
	if (place == OVER_LEFT || place == UNDER_LEFT) r.x = m->x - w + 4;
	if (place == OVER_RIGHT || place == UNDER_RIGHT) r.x = m->x - 4;
	if (place == AT_LEFT || place == AT_RIGHT) {
		r.x = place == AT_LEFT ? m->x - m->half - 5 - w : m->x + m->half + 5;
		r.y = m->y - m->tall + 5;
	}
	int right = P.core_x + WIDE - EDGE - w;
	r.x = r.x < P.core_x + EDGE ? P.core_x + EDGE : r.x > right ? right : r.x;
	return r;
}

static int over(const SDL_Rect *r, int x, int y, int w, int h, int weight) {
	SDL_Rect it = { x, y, w, h }, both;
	return SDL_IntersectRect(r, &it, &both) ? both.w * both.h * weight / 16 : 0;
}

/* How much a bubble there hides: whoever says it, Yai and Glide, the forks
 * with their signs, the cursor, them before they go, and what comes at the end */
static int hides(const SDL_Rect *r, const Mouth *m) {
	SDL_Point start = spot_at(g->puzzle.start), at = spot_at(g->cursor);
	int n = over(r, m->x - m->half, m->y - m->tall, 2 * m->half, m->tall, 3)
		+ over(r, P.core_x + (T.right ? WIDE - FACE_W - 3 : 0), P.core_y, FACE_W + 3, FACE_H + 3, 9)
		+ over(r, P.core_x + (T.low ? WIDE - HIM_W : 0), P.core_y + TALL - HIM_H, HIM_W, HIM_H, 2);
	if (g->phase == PLANNING) n += over(r, start.x - 24, start.y - 40, 48, 48, 3) + over(r, at.x - 12, at.y - 26, 24, 34, 6);
	for (int i = 0; i < g->map.spots; ++i) {
		SDL_Point p = spot_at(i);
		int up = g->puzzle.sign[i] < 0 ? 4 : 20;
		if (g->map.spot[i].ways > 2 || i == g->map.home) n += over(r, p.x - 9, p.y - up, 18, up + 4, g->phase == ALL_HOME ? 3 : 8);
	}
	if (g->phase == ALL_HOME) {
		/* (them, the count over their heads, and the marks she is about to make) */
		SDL_Point there = spot_at(g->map.home);
		n += over(r, there.x - 24, there.y - 38, 48, 40, 10) + over(r, there.x - 16, there.y - 74, 32, 36, 9);
		for (int i = 0; i < g->marks; ++i) n += over(r, cell_at(g->mark[i].cell).x - 9, cell_at(g->mark[i].cell).y - 16, 18, 22, 8);
	}
	return n + 400 * (r->y < P.core_y + EDGE) + 400 * (r->y + r->h > P.core_y + TALL - KEYS);
}

/* Its tail, on from its edge at (x, y) */
static void tail(int x, int y, int dx, int dy) {
	for (int k = 0; k < 7; ++k) {
		int half = k < 4 ? 4 - k : 7 - k, on = k < 4 ? k : k - 5, u = x + dx * on, v = y + dy * on;
		fill_rect(dx ? u : x - half, dx ? y - half : v, dx ? 1 : 2 * half, dx ? 2 * half : 1, k < 4 ? LOOK_EXIT : LOOK_PAGE);
	}
}

/* As wide as its words, or in two lines or three, where it hides the
 * least. It stays on that side of him until he is done. */
static void bubble(int who, const Mouth *m, const char *s) {
	static struct { const char *s; int place, lines, tick; } said[SPEAKERS];
	int first = look_text_width(s) > WORDS_MOST ? 2 : 1, least = 9999;
	SDL_Rect r = bubble_at(m, said[who].place, s, said[who].lines);
	if (said[who].s != s || (unsigned)(g->tick - said[who].tick) > 2 || (g->moved == 1 && hides(&r, m) > 60)) {
		for (int k = 0; k < PLACES * (4 - first); ++k) {
			int lines = first + k / PLACES;
			SDL_Rect it = bubble_at(m, k % PLACES, s, lines);
			int cost = 4 * (k % PLACES) + 40 * (lines - first) + hides(&it, m);
			if (cost >= least) continue;
			least = cost;
			r = it;
			said[who].place = k % PLACES;
			said[who].lines = lines;
		}
		said[who].s = s;
	}
	said[who].tick = g->tick;
	int place = said[who].place;
	if (r.y < P.core_y + EDGE) r.y = P.core_y + EDGE;
	fill_rect(r.x, r.y - 1, r.w, r.h + 2, LOOK_EXIT);
	fill_rect(r.x - 1, r.y, r.w + 2, r.h, LOOK_EXIT);
	fill_rect(r.x, r.y, r.w, r.h, LOOK_PAGE);
	look_wrapped(s, r.x + MARGIN, r.y + 2, r.w - 2 * MARGIN + 2, 3, LOOK_INK, LOOK_INK_SHADE);
	if (place == AT_LEFT) tail(r.x + r.w, r.y + 9, 1, 0);
	else if (place == AT_RIGHT) tail(r.x - 1, r.y + 9, -1, 0);
	else {
		int tip = m->x < r.x + 7 ? r.x + 7 : m->x > r.x + r.w - 7 ? r.x + r.w - 7 : m->x;
		tail(tip, place < AT_LEFT ? r.y + r.h : r.y - 1, 0, place < AT_LEFT ? 1 : -1);
	}
}

/* ---- the people ---- */

static const SDL_Point round_him[GLIDE_CROWD] = { { 0, 1 }, { -14, -3 }, { 14, -3 }, { -9, 7 }, { 10, 7 }, { 0, -9 } };
enum { LYING = 0x29, SITTING = 0x2A, STARS = 5 };           /* two more poses a Normal Navi has */

typedef struct { SDL_Point at; int pose, face, pal, hop, i; bool down; } Walker;

/* From one panel to the next: which way he faces, + 8 as he walks */
static int facing(int k, bool back) {
	int a = g->cell[k], b = k + 1 < g->panels ? g->cell[k + 1] : a;
	if (a == b && k) a = g->cell[k - 1];
	int way = b - a == 1 ? 3 : b - a == MAP_W ? 5 : b - a == -1 ? 7 : 1;
	return back ? (way + 4) % 8 : way;
}

/* It has gone wrong, and how they take it */
static void upset(Walker *w) {
	int t = g->age - 4 * w->i;
	bool can = w->face == FACE_NAVI || w->face == FACE_HEEL;
	if (g->route.end == DEAD_END) {
		if (t < 0) return;
		w->hop = t < 16 ? t * (16 - t) / 5 : 0;
		if (w->i == 0 && can && t >= 8) { w->down = true; w->pose = LYING; }
		else if (t >= 16) w->pose = 4;
	} else if (g->route.end == IN_CIRCLES) w->pose = g->age / 5 % 8;
	else if (g->route.end == SAT_DOWN) {
		w->down = w->face == FACE_NAVI && t > 0;
		w->pose = w->down ? SITTING : 4;
	} else w->pose = g->age / 20 % 2 ? 3 : 5;
}

static Walker walker(int i) {
	const GlideGroup *who = glide_group(g->group);
	Walker w = { .face = who->face[i], .pal = who->pal[i], .i = i, .pose = 4 };
	SDL_Point start = spot_at(g->puzzle.start), seat = { start.x + round_him[i].x, start.y + round_him[i].y };
	if (g->phase == PLANNING) {
		w.at = seat;
		return w;
	}
	int raw = g->at - GLIDE_GAP * i, end = g->ends[g->route.n - 1] * 256, at = glide_walker(g, i);
	bool back = g->phase == COMING_BACK, moving = back || (g->phase == WALKING && !g->pause);
	w.at = on_way(at);
	w.pose = facing(at / 256, back);
	if (raw < 0) {
		w.at = between(w.at, seat, -raw, GLIDE_GAP);
		moving = moving && raw >= -GLIDE_GAP;
	}
	if (g->phase == STUCK && g->at - GLIDE_GAP * i < end - 256 && !glide_left(g, i) && g->route.end == DEAD_END) moving = true;
	if (at >= end && !back && (g->route.end == GOT_HOME || g->route.end == NOT_ALL)) {
		SDL_Point there = { w.at.x + round_him[i].x, w.at.y + round_him[i].y };
		int over = raw - end;
		w.at = between(w.at, there, over, 400);
		moving = over < 400 && g->phase == WALKING;
		if (!moving) w.pose = 4;
		if (g->phase == ALL_HOME) w.hop = cafe_cheer(g->age + 7 * i);
	} else if (glide_left(g, i) && at < raw) moving = back;
	if (g->phase == STUCK && !glide_left(g, i)) upset(&w);
	if (moving && !w.down) w.pose = w.pose % 8 + 8;
	return w;
}

/* Little stars round a dizzy head */
static void stars(int x, int y) {
	for (int k = 0; k < STARS; ++k) {
		float a = (float)g->tick * 0.12f + (float)k * 6.2832f / STARS;
		int u = x + (int)(11 * cosf(a)), v = y + (int)(4 * sinf(a));
		fill_rect(u - 1, v, 3, 1, LOOK_GOLD);
		fill_rect(u, v - 1, 1, 3, LOOK_GOLD);
	}
}

static void asleep(int x, int y) {
	for (int k = 0; k < 3; ++k) {
		int t = (g->tick + 20 * k) % 60;
		cafe_caption(x + 8 + t / 8, y - t / 4, "Z", false);
	}
}

static void burst(int x, int y, int t) {
	Sprite *s = sprite_get(SPR_HIT, BN6_FX_BURST);
	if (t >= 0 && t / 2 < sprite_frame_count(s, 0)) sprite_draw_frame(s, 0, t / 2, x, y, false, 0, FX_NO_SHADOW | FX_HALF);
}

static void person(const Walker *w) {
	Sprite *s = sprite_get(SPR_NPC, w->face);
	int count = sprite_frame_count(s, w->pose), hold = g->phase == COMING_BACK ? 2 : g->hurry ? 3 : 5, x = w->at.x, y = w->at.y;
	if (!s || !count) return;
	cafe_blob(x, y);
	sprite_draw_frame(s, w->pose, (g->tick / hold + w->i * 2) % count, x, y - w->hop, false, w->pal ? SPRITE_PAL_GROUP + w->pal : 0, FX_NO_SHADOW);
	int top = y - w->hop - (w->down ? 20 : 36);
	if (g->puzzle.habit == DELIVERY && !had(__builtin_ctzll(g->puzzle.shiny))) parcel(x, top + 3);
	if (g->phase == STUCK && w->i == 0 && g->route.end == DEAD_END) {
		burst(x, y - 24, g->age);
		if (g->age > 20) stars(x + (w->down ? 10 : 0), top + 4);
	}
	if (g->phase == STUCK && g->route.end == IN_CIRCLES) stars(x, top + 2);
	if (g->puzzle.habit == SLEEPY && w->i == 0 && g->phase != STUCK) asleep(x, top);
	if (glide_left(g, w->i) && g->phase != PLANNING && g->phase != COMING_BACK && w->pose < 8)
		bubble(WHO_STAYS, &(Mouth){ x, y, y - top, 12 }, "?");
}

/* Who is heard: one at a time, or nobody can follow it */
static const char *them(void) {
	const GlideGroup *who = glide_group(g->group);
	switch (g->phase) {
	case PLANNING: return g->age > (g->walks ? 110 : 80) && !g->warned && !g->leaving ? who->habit_line : NULL;
	case STUCK: return g->age > 24 && g->age < 84 ? who->stuck : NULL;
	case ALL_HOME: return g->age > 6 && g->age < MARK_FROM - 2 ? who->home : NULL;
	case WALKING: break;
	default: return NULL;
	}
	if (g->quiet > (g->event == NO_SIGN ? 40 : 24) || !g->step) return NULL;
	switch (g->event) {
	case TOOK_SIGN: return "!";
	case TOOK_WRONG: case PASSED_SIGN: return who->sign;
	case NO_SIGN: return who->fork;
	case LOST_ONE: return who->fork;
	case FOUND_IT: return "!!";
	default: return NULL;
	}
}

/* He comes for them after the last walk, by the way they came, and takes
 * them all home in his beam */
static SDL_Point guts(void) {
	int at = glide_walker(g, 0) - 5 * 256;
	return on_way(at < 0 ? 0 : at);
}

static void taken(const Walker *w) {
	int t = g->age - GUTS_GOES - 2 * w->i;
	if (g->phase != GIVEN_UP || t < 0) person(w);
	else patrol_beam_draw(w->face, 4, w->at.x, w->at.y, t, false);
}

static Mouth lead;       /* the one in front, who speaks for them */

/* Everybody and every sign, from the back of the map to the front */
static void standing(void) {
	struct { int y, sign, who; } it[GLIDE_CROWD + 1 + GLIDE_SPOTS], t;
	Walker people[GLIDE_CROWD];
	int n = 0;
	for (int i = 0; i < g->crowd; ++i) {
		people[i] = walker(i);
		if (!i) lead = (Mouth){ people[i].at.x, people[i].at.y, people[i].hop + (people[i].down ? 24 : 38), g->crowd > 1 ? 24 : 12 };
		it[n].y = people[i].at.y;
		it[n].sign = -1;
		it[n++].who = i;
	}
	if (g->phase == GIVEN_UP) {
		it[n].y = guts().y;
		it[n].sign = -1;
		it[n++].who = GLIDE_CROWD;
	}
	for (int i = 0; i < g->map.spots; ++i) {
		if (g->puzzle.sign[i] < 0 || (g->fly.up && g->fly.spot == i && g->fly.age < FLIGHT)) continue;
		it[n].y = spot_at(i).y;
		it[n].who = -1;
		it[n++].sign = i;
	}
	for (int i = 1; i < n; ++i)
		for (int k = i; k > 0 && it[k].y < it[k - 1].y; --k) {
			t = it[k];
			it[k] = it[k - 1];
			it[k - 1] = t;
		}
	for (int i = 0; i < n; ++i) {
		if (it[i].who == GLIDE_CROWD) patrol_beam_draw(FACE_GUTS, 4, guts().x, guts().y, g->age < GUTS_GOES ? GUTS_COMES + 20 - g->age : g->age - GUTS_GOES, g->age < GUTS_GOES);
		else if (it[i].who >= 0) taken(&people[it[i].who]);
		else sign(it[i].sign);
	}
}

/* His corner, and where he holds sign `i` */
static SDL_Point him(void) { return (SDL_Point){ P.core_x + (T.low ? WIDE - 16 : 16), P.core_y + 153 }; }
static SDL_Point held(int i) {
	SDL_Point p = him();
	return (SDL_Point){ p.x + (T.low ? -1 : 1) * (21 + 14 * i), p.y - 9 - 2 * (i % 2) };
}

/* What is said, over everything else on the map */
static void talk(void) {
	const char *s = them();
	if (s) bubble(THEY, &lead, s);
	if (g->phase == GIVEN_UP && g->age > GUTS_COMES + 22 && g->age < GUTS_GOES) bubble(THEY, &(Mouth){ guts().x, guts().y, 44, 18 }, glide_guts());
	s = glide_yai(g);
	int right = P.core_x + (T.right ? WIDE - FACE_W / 2 - 2 : FACE_W / 2 + 2);
	if (s) bubble(SHE, &(Mouth){ right, P.core_y + 2 + FACE_H, FACE_H, FACE_W / 2 + 2 }, s);
	s = glide_says(g);
	SDL_Point p = him();
	if (s) bubble(HE, &(Mouth){ p.x + (T.low ? -4 : 4), p.y, 40, 14 }, s);
}

/* One more at home, counted out loud */
static void count(void) {
	if ((g->phase != WALKING && g->phase != ALL_HOME) || !g->in || g->came > 40) return;
	SDL_Point p = spot_at(g->map.home);
	char s[4] = { (char)('0' + g->in), g->in == g->crowd ? '!' : 0 };
	int up = g->came < 8 ? g->came : 8, high = p.y - 56 - up;
	bool room = high > P.core_y + EDGE;
	/* (beside their heads where the picture ends over them) */
	cafe_title(room ? p.x : p.x + (p.x < P.core_x + WIDE / 2 ? 38 : -38), room ? high : p.y - 30 - up, s);
}

/* ---- round the map ---- */

static void yai(int x, int y) {
	bool glad = g->phase == ALL_HOME, cross = g->phase == STUCK && g->age > 84 && g->age < 100;
	x += cross ? g->age / 2 % 2 ? 1 : -1 : 0;
	y += glad ? 0 - cafe_cheer(g->age) / 4 : 0;
	look_box(x, y, FACE_W, FACE_H, LOOK_NAVY_LO);
	int nod = glide_yai(g) && g->age < 200 ? g->tick / 7 % 2 : 0;
	Sprite *face = sprite_get(SPR_MUGSHOT, FACE_YAI);
	if (face) sprite_draw_frame(face, 0, 0, x + FACE_W / 2, y + FACE_H / 2 + nod, T.right, 0, 0);
}

static void glide(void) {
	SDL_Point p = him();
	bool write = g->phase == STUCK && g->age > 84;
	int bow = write || (g->fly.age < 8 && g->fly.up) ? 41 : T.low ? 5 : 3;
	cafe_actor(FACE_GLIDE, bow, g->tick, p.x, p.y, 0);
	bool shy = g->warned > WARN_T - 16 && g->tick / 2 % 2;
	for (int i = 0; i < g->left; ++i) {
		if (!g->fly.up && g->fly.age < FLIGHT && i == g->left - 1) continue;
		blank(held(i).x + shy, held(i).y);
	}
	if (g->empty < 40 && g->empty / 4 % 2 == 0) cafe_caption(held(0).x + 8, p.y - 14, "NO SIGNS LEFT", true);
}

static void flying(void) {
	if (g->fly.age >= FLIGHT) {
		int t = g->fly.age - FLIGHT;
		SDL_Point p = spot_at(g->fly.spot);
		if (g->fly.up && t < 16) sprite_draw_frame(sprite_get(SPR_HIT, BN6_FX_SMOKE), 0, t / 2, p.x, p.y, false, 0, FX_NO_SHADOW);
		return;
	}
	int t = g->fly.up ? g->fly.age : FLIGHT - g->fly.age;
	SDL_Point p = between(held(g->fly.up ? g->left : g->left - 1), spot_at(g->fly.spot), t, FLIGHT);
	blank(p.x, p.y - POST - t * (FLIGHT - t) / 2);
}

static void cursor(void) {
	if (g->phase != PLANNING) return;
	bool them = g->cursor == g->puzzle.start;
	SDL_Point p = between(spot_at(g->was), spot_at(g->cursor), g->moved, 6);
	int in = g->tick / 16 % 2, w = them ? 40 : 24, h = them ? 48 : g->puzzle.sign[g->cursor] >= 0 ? 34 : 16;
	int foot = them ? 10 : 8;
	look_corners(p.x - w / 2 + in, p.y + foot - h + in, w - 2 * in, h - 2 * in);
	if (g->hint >= 0 && g->tick / 10 % 4) {
		p = spot_at(g->hint);
		look_vertical_arrow(p.x - 4, p.y - 34 + g->tick / 8 % 3, true);
	}
}

/* Which walk it is, away from Yai */
static void walks(int x, int y) {
	static const char *const nth[GLIDE_WALKS] = { "WALK 1/3", "WALK 2/3", "WALK 3/3" };
	if (g->walks < GLIDE_WALKS) cafe_caption(x, y, nth[g->walks], g->walks == GLIDE_WALKS - 1);
}

/* The emptier corner at the top for Yai and at the foot for Glide */
static void corners(void) {
	int over[4] = { 0 };
	for (int y = 0; y < MAP_H; ++y)
		for (int x = 0; x < MAP_W; ++x) {
			if (!g->map.floor[y][x]) continue;
			SDL_Point p = cell_at(y * MAP_W + x);
			int u = p.x - P.core_x, v = p.y - P.core_y;
			over[0] += u < FACE_W + 2 && v < FACE_H + 2;
			over[1] += u >= WIDE - FACE_W - 2 && v < FACE_H + 2;
			over[2] += u < HIM_W && v >= TALL - HIM_H;
			over[3] += u >= WIDE - HIM_W && v >= TALL - HIM_H;
		}
	SDL_Point them = spot_at(g->puzzle.start);
	if (them.y - P.core_y < FACE_H + 40) over[them.x - P.core_x > WIDE / 2] += 40;
	SDL_Point there = spot_at(g->map.home);
	if (there.y - P.core_y > TALL - HIM_H - 24) over[there.x - P.core_x > WIDE / 2 ? 3 : 2] += 40;
	T.right = over[1] <= over[0];
	T.low = over[3] < over[2];
}

void glide_draw(int x, int y) {
	g = glide_round();
	bool fresh = !T.map;
	if (!floor_ready(g)) return;
	look_at(x, y);
	if (fresh) corners();
	MapView m = { .bx = x, .by = y, .bw = WIDE, .bh = TALL, .ox = V.x, .oy = V.y, .s = S };
	map_art_backdrop(&m, colours(g), g->tick, false, true);
	SDL_RenderCopy(P.renderer, T.map, NULL, &(SDL_Rect){ V.x, V.y, T.w, T.h });
	footprints();
	for (int i = 0; i < g->map.spots; ++i) if (g->puzzle.sign[i] >= 0) pointed(i);
	home();
	forks();
	treasures();
	marks();
	walks(x + (T.right ? 32 : WIDE - 32), y + 6);
	yai(x + (T.right ? WIDE - FACE_W - 2 : 2), y + 2);
	glide();
	standing();
	flying();
	cursor();
	count();
	keys();
	if (g->phase == ALL_HOME)
		for (int i = 0; i < 3; ++i) cafe_burst(spot_at(g->map.home).x + 24 * i - 24, spot_at(g->map.home).y - 30, g->age - 14 * i, false);
	talk();
}
