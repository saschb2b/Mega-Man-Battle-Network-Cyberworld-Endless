/* Lan's room at six in the morning (camp.h): dark, the window going from
 * the night to the dawn, his PET ringing on the headboard, and Lan asleep;
 * and as a scene comes by later, him before his PC or at that window.
 * The room is BN6's own. Its picture is lit a pixel at a time, by the hour,
 * by what the window lets in onto the floor and by the PET; the sky behind
 * the window is painted. Lan lies and sits as the game's own sprite of him
 * does, under his blanket: the bed's own pixels, raised where he is, which
 * rise and fall as he breathes. On one morning somebody is up before him,
 * and there is light on the stairs. Places are the room's picture's (u, v),
 * where +x of the world goes up to the right and +y down to the right. */
#include "camp_stage.h"

#include <stdlib.h>
#include <string.h>

#include "camp.h"
#include "chat_box.h"
#include "emu.h"
#include "gfx.h"
#include "run.h"
#include "season.h"

#define PEOPLE 5      /* (sprite list 5: the real world's people) */
#define LAN    0x20
enum { LIES = 44, SITS = 42, LEAPS = 43, TAKES_PET = 26, HOLDS_PET = 27 };   /* his animations */

#define RGB(r, g, b) ((r) | (g) << 5 | (b) << 10)
/* the room's colours that are the window's view, the sky's first and then
 * a tree's, and those that are the blanket's */
static const uint16_t outside[] = { RGB(25, 27, 25), RGB(20, 28, 18), RGB(12, 22, 16), RGB(24, 31, 19), RGB(16, 25, 17), RGB(8, 19, 16) };
static const uint16_t cloth[] = { RGB(0, 18, 27), RGB(2, 11, 24), RGB(1, 14, 25), RGB(0, 20, 29), RGB(26, 28, 10), RGB(23, 23, 2) };
enum { OUTSIDE = sizeof outside / sizeof *outside, CLOTH = sizeof cloth / sizeof *cloth };

/* By night and in the morning, red, green and blue: the room's light and
 * what the window adds to it (256ths), the sky's top, middle and foot, the
 * tree, and the dark behind the map */
static const int16_t room_by[2][3] = { { 66, 76, 136 }, { 214, 176, 178 } };
static const int16_t window_by[2][3] = { { 26, 34, 66 }, { 150, 84, 20 } };
static const int16_t pet_by[3] = { 118, 140, 136 };
static const int16_t sky_of[3][2][3] = {
	{ { 22, 26, 78 }, { 120, 150, 220 } }, { { 66, 60, 120 }, { 206, 172, 186 } }, { { 190, 110, 130 }, { 255, 190, 130 } } };
static const int16_t tree_of[2][3] = { { 12, 16, 52 }, { 70, 74, 100 } };
static const int16_t dark_of[3] = { 14, 18, 54 };
enum { SKY_TOP = 72, SKY_MIDDLE = 89, SKY_FOOT = 100 };

/* The PET on the headboard, and how far it lights; and in his hands, where
 * he stands before his PC */
enum { PET_U = 238, PET_V = 122, PET_REACH = 64 };
enum { PC_U = 142, PC_V = 132, HANDS_UP = 14 };

static int pet_u, pet_v;   /* where it is, this frame */
static int by_room[3], by_window[3], by_pet[3], by_stairs[3], breath, white;   /* this frame's */

static int mix(int a, int b, int k) { return a + (b - a) * k / 256; }
static int least(int a, int b) { return a < b ? a : b; }
static uint32_t pixel(int r, int g, int b) { return (uint32_t)(r > 255 ? 255 : r) | (uint32_t)(g > 255 ? 255 : g) << 8 | (uint32_t)(b > 255 ? 255 : b) << 16; }
static int member(const uint16_t *set, int n, uint16_t c) {
	for (int i = 0; i < n; ++i) if (set[i] == c) return i;
	return -1;
}

/* ---- the light ---- */

/* World (x, y), twice as large, of the floor at (u, v) */
static int twice_x(int u, int v) { return u - CAMP_ROOM_U - 2 * (v - CAMP_ROOM_V); }
static int twice_y(int u, int v) { return u - CAMP_ROOM_U + 2 * (v - CAMP_ROOM_V); }

/* The window's light where it falls on the floor, 0 to 256: its own shape,
 * its middle bar's shadow in it */
static int window_light(int u, int v) {
	int x = twice_x(u, v), y = twice_y(u, v);
	if (x <= -112 || x >= 16 || y <= -28 || y >= 64) return 0;
	int k = least(least(x + 112, 16 - x) * 9, least(y + 28, 64 - y) * 25);
	k = least(k, 256);
	return y > 14 && y < 22 ? k * 90 / 256 : k;
}

static int pet_light(int u, int v) {
	int du = u - pet_u, dv = (v - pet_v) * 13 / 10, k = PET_REACH * PET_REACH - du * du - dv * dv;
	return k <= 0 ? 0 : k * k >> 16;
}

/* What comes up the stairs, where someone is in the kitchen already */
enum { STAIRS_U = 170, STAIRS_V = 203, STAIRS_REACH = 104 };
static const int16_t downstairs[3] = { 168, 118, 54 };
static int stairs_light(int u, int v) {
	int du = u - STAIRS_U, dv = 2 * (v - STAIRS_V), k = STAIRS_REACH * STAIRS_REACH - du * du - dv * dv;
	return k <= 0 ? 0 : k / 64 * (k / 64) / (STAIRS_REACH * STAIRS_REACH / 64 * (STAIRS_REACH * STAIRS_REACH / 64) / 256);
}

/* How far BN6 has the room gone white (a jack-in's way in), 0 to 256: by the
 * red of the dark behind it, which is BEHIND as the room stands */
enum { BEHIND = 0x772F, BEHIND_RED = BEHIND & 31 };
static int whiteness(void) {
	int red = camp.behind & 31;
	return red <= BEHIND_RED ? 0 : (red - BEHIND_RED) * 256 / (31 - BEHIND_RED);
}

/* The room's light at (u, v), and a colour of the room as it looks in it */
static uint32_t light_at(int u, int v) {
	int w = window_light(u, v) & -CAMP_LIT_STEP, p = camp.pet_glow ? pet_light(u, v) & -CAMP_LIT_STEP : 0, s = by_stairs[0] ? stairs_light(u, v) & -CAMP_LIT_STEP : 0, by[3];
	for (int i = 0; i < 3; ++i) by[i] = by_room[i] + (by_window[i] * w + by_pet[i] * p + by_stairs[i] * s) / 256;
	return camp_light_of(by[0], by[1], by[2]);
}
/* ... for what is drawn over the room, a pixel after its neighbour: that of
 * its block of the picture's (camp_light), the one last asked for kept */
typedef struct { int x, y; uint32_t by; } LightNear;
#define NO_LIGHT_YET { -EMU_W, 0, 0 }
static uint32_t light_near(LightNear *l, int u, int v) {
	int x = (u + camp.left) & -CAMP_LIT_W, y = (v + camp.top) & -CAMP_LIT_H;
	if (x != l->x || y != l->y) *l = (LightNear){ x, y, light_at(x + CAMP_LIT_W / 2 - camp.left, y + CAMP_LIT_H / 2 - camp.top) };
	return l->by;
}
static uint32_t lit(uint32_t c, uint32_t by) {
	if (!white) return camp_lit(c, by);
	int out[3];
	for (int i = 0; i < 3; ++i) {
		int was = (int)(c >> (8 * i) & 0xFF);
		out[i] = mix(was * (int)(by >> (10 * i) & 0x3FF) >> 8, was, white);
	}
	return pixel(out[0], out[1], out[2]);
}

/* The window's two panes, and what each pixel of them showed when the room
 * last stood, BEHIND behind it: a member of outside[] and 1, 0 their frame.
 * (BN6 fades a room by its palette: its colours are only themselves while it
 * does not, and on the way the frame comes past some of the sky's.) */
enum { PANE_U = 187, PANE_V = 73, PANE_W = 35, PANE_H = 28 };
static uint8_t pane[PANE_H][PANE_W];

static int seen_outside(int u, int v, uint32_t c) {
	bool in = (u >= PANE_U && u <= 200 && v >= PANE_V && v <= 98) || (u >= 204 && u < PANE_U + PANE_W && v >= 82 && v < PANE_V + PANE_H);
	if (!in || !camp_of_map(c)) return -1;
	uint8_t *shows = &pane[v - PANE_V][u - PANE_U];
	if (camp.behind == BEHIND) *shows = (uint8_t)(member(outside, OUTSIDE, camp_rgb555(c)) + 1);
	return *shows - 1;
}

/* The last stars */
static bool star_at(int u, int v) {
	static const uint8_t at[][2] = { { 190, 79 }, { 197, 83 }, { 193, 88 }, { 199, 77 }, { 207, 86 }, { 213, 90 }, { 218, 85 } };
	for (int i = 0; i < (int)(sizeof at / sizeof *at); ++i) if (u == at[i][0] && v == at[i][1]) return true;
	return false;
}

/* What the window shows at (u, v), where the room's own picture `c` has the
 * `kind`th of outside[]: as far faded as that is */
static uint32_t view(int kind, int u, int v, uint32_t c) {
	int out[3], dawn = camp.dawn.now;
	bool upper = v < SKY_MIDDLE;
	int k = upper ? (v - SKY_TOP) * 256 / (SKY_MIDDLE - SKY_TOP) : (v - SKY_MIDDLE) * 256 / (SKY_FOOT - SKY_MIDDLE);
	const int16_t (*from)[3] = sky_of[upper ? 0 : 1], (*to)[3] = sky_of[upper ? 1 : 2];
	bool star = !kind && star_at(u, v);
	for (int i = 0; i < 3; ++i) {
		out[i] = kind ? mix(tree_of[0][i], tree_of[1][i], dawn) + kind * 3 : mix(mix(from[0][i], to[0][i], k), mix(from[1][i], to[1][i], k), dawn);
		if (star) out[i] = mix(out[i], 230, (256 - dawn) * 3 / 4);
		int now = camp_rgb555(c) >> (5 * i) & 31, was = outside[kind] >> (5 * i) & 31;
		out[i] = mix(now < was ? out[i] * now / was : out[i], now * 255 / 31, white);
	}
	return pixel(out[0], out[1], out[2]);
}

static uint32_t behind(void) {
	int c[3];
	for (int i = 0; i < 3; ++i) {
		int was = (camp.behind >> (5 * i) & 31) * 255 / 31;
		c[i] = mix(mix(dark_of[i], was * room_by[1][i] / 256, camp.dawn.now), was, white);
	}
	return pixel(c[0], c[1], c[2]);
}

static void put(PictureInk *px, int u, int v, uint32_t c) {
	int x = u + camp.left, y = v + camp.top;
	if (x < 0 || x >= EMU_W || y < 0 || y >= EMU_H || chat_box_has(px[y * EMU_W + x], x, y)) return;
	px[y * EMU_W + x] = picture_ink((picture_colour(px[y * EMU_W + x]) & 0xFF000000u) | c);
}

static uint32_t dark;   /* (behind(), this frame's) */

static void light_row(uint32_t *row, int y) {
	for (int x = CAMP_LIT_W / 2; x < EMU_W; x += CAMP_LIT_W) *row++ = light_at(x - camp.left, y - camp.top);
}

static uint32_t look(uint32_t c, uint32_t by, int x, int y, bool *here) {
	(void)x; (void)y; (void)here;
	return camp_rgb555(c) == camp.behind ? dark : lit(c, by);
}

static void window(PictureInk *px, const PictureInk *v) {
	for (int w = PANE_V; w < PANE_V + PANE_H; ++w) for (int u = PANE_U; u < PANE_U + PANE_W; ++u) {
		int x = u + camp.left, y = w + camp.top;
		if (x < 0 || x >= EMU_W || y < 0 || y >= EMU_H) continue;
		uint32_t c = picture_colour(v[y * EMU_W + x]);
		int kind = chat_box_has(v[y * EMU_W + x], x, y) ? -1 : seen_outside(u, w, c);
		if (kind >= 0) put(px, u, w, view(kind, u, w, c));
	}
}

/* December's snow behind the window (docs/game/seasons/december.md) */
static void snow(PictureInk *px) {
	enum { FLAKES = 16 };
	if (white == 256) return;   /* (BN6's own window has none) */
	uint32_t flake = pixel(mix(116, 244, camp.dawn.now), mix(128, 236, camp.dawn.now), mix(184, 246, camp.dawn.now));
	for (int i = 0; i < FLAKES; ++i) {
		int u = (i * 11 + camp_breath(camp.time / 2 + i * 50) / 48) % PANE_W, v = (camp.time * (2 + i % 3) / 9 + i * 37) % PANE_H;
		if (pane[v][u]) put(px, PANE_U + u, PANE_V + v, flake);
	}
}

/* ---- the blanket over him ---- */

/* The bed's part of the picture, and its blanket's pixels there */
enum { BED_U = 176, BED_V = 114, BED_W = 80, BED_H = 58, HIGHEST = 9, PULL = 12 };
static uint32_t blanket[BED_H][BED_W];             /* 0 where there is none */
static int16_t height[BED_H + HIGHEST][BED_W];     /* how high he raises it there, in 16ths of a pixel */
static uint8_t highest[BED_W];                     /* ... and at most in a column, in whole ones */

/* The blanket's upper end, along the pillow */
static int upper_end(int u) { return CAMP_ROOM_V + 2 + (u - 220) / 2; }

static void find_blanket(const PictureInk *v) {
	PictureInk was = 0;
	uint32_t of_it = 0;   /* (what `was` is of the blanket: a colour's neighbour is mostly the same) */
	for (int j = 0; j < BED_H; ++j) for (int i = 0; i < BED_W; ++i) {
		int u = BED_U + i, w = BED_V + j, x = u + camp.left, y = w + camp.top;
		blanket[j][i] = 0;
		if (x < 0 || x >= EMU_W || y < 0 || y >= EMU_H || w < upper_end(u) - 1) continue;
		PictureInk k = v[y * EMU_W + x];
		if (k != was) {
			uint32_t c = picture_colour(k);
			was = k;
			of_it = c && member(cloth, CLOTH, camp_rgb555(c)) >= 0 ? c | 0xFF000000u : 0;
		}
		blanket[j][i] = of_it;
	}
}
static uint32_t blanket_at(int u, int v) {
	int i = u - BED_U, j = v - BED_V;
	return i < 0 || i >= BED_W || j < 0 || j >= BED_H ? 0 : blanket[j][i];
}

/* How far the blanket is pulled over his head */
static int pulled(void) { return camp.lan != LAN_HIDES ? 0 : least(camp.lan_t / 2 * 2, PULL); }

/* How high he raises it at world (x, y), both twice as large, in 16ths of
 * a pixel: from his feet to his shoulders, or to his lap where he sits */
static int raised(int x, int y) {
	static const int16_t lying[][2] = { { -4, 0 }, { 8, 80 }, { 20, 58 }, { 36, 67 }, { 52, 80 }, { 60, 64 }, { 68, 24 }, { 80, 0 }, { 999, 0 } };
	static const int16_t sitting[][2] = { { -4, 0 }, { 8, 80 }, { 20, 58 }, { 32, 61 }, { 44, 48 }, { 60, 0 }, { 999, 0 } };
	/* (from his middle to his sides) */
	static const uint16_t round[24] = { 256, 255, 251, 245, 237, 226, 214, 201, 186, 170, 154, 137, 119, 102, 86, 70, 55, 42, 30, 19, 11, 5, 1, 0 };
	int off = abs(y - 100), high = 0;
	if (off >= 24 || x < -4 || camp.lan >= LAN_JUMPS) return 0;   /* (nobody in it) */
	const int16_t (*p)[2] = camp.lan >= LAN_UP ? sitting : lying;
	while (x >= p[1][0]) ++p;
	high = p[0][1] + (p[1][1] - p[0][1]) * (x - p[0][0]) / (p[1][0] - p[0][0]);
	if (high && camp.lan < LAN_UP) high += breath * (x > 24 ? 20 : 5) / 256;
	/* (his head under it) */
	if (pulled() && x > 60) high += 56 * least(x - 60, 12) / 12 * (400 - least((y - 98) * (y - 98), 400)) / 400;
	return high * round[off] / 256;
}

/* The blanket as it lies over him: at each pixel the nearest of it that is
 * high enough to be seen there, bright on the window's side of him */
static void blanket_draw(PictureInk *px) {
	int pull = pulled();
	LightNear near = NO_LIGHT_YET;
	memset(highest, 0, sizeof highest);
	for (int j = 0; j < BED_H + HIGHEST; ++j) for (int i = 0; i < BED_W; ++i) {
		int high = raised(twice_x(BED_U + i, BED_V + j), twice_y(BED_U + i, BED_V + j));
		height[j][i] = (int16_t)high;
		if (high + 8 >= 16 * (highest[i] + 1)) highest[i] = (uint8_t)least((high + 8) / 16, HIGHEST);
	}
	for (int v = BED_V; v < BED_V + BED_H; ++v) for (int u = BED_U; u < BED_U + BED_W; ++u) for (int h = highest[u - BED_U]; h >= 0; --h) {
		if (height[v + h - BED_V][u - BED_U] + 8 < 16 * h) continue;
		int x = twice_x(u, v + h), y = twice_y(u, v + h);
		bool over = pull && x > 60;
		if (over && (y < 68 || y > 132 || x > 68 + 2 * pull)) continue;
		uint32_t c = over ? blanket_at(u - pull, v + h + pull / 2) : blanket_at(u, v + h);
		if (!c) continue;
		int k = 256 + 2 * (raised(x, y + 2) - raised(x, y - 2));
		put(px, u, v, lit(pixel((int)(c & 0xFF) * k >> 8, (int)(c >> 8 & 0xFF) * k >> 8, (int)(c >> 16 & 0xFF) * k >> 8), light_near(&near, u, v)));
		break;
	}
}

/* ---- Lan ---- */

enum { FIGURE_W = 64, FIGURE_H = 64, FEET_X = 32, FEET_Y = 44, NECK_Y = 27 };
static uint32_t figure[FIGURE_H * FIGURE_W];   /* RGBA8888, gfx_draw_into's */

typedef struct {
	int anim, frame, u, v;   /* his feet at (u, v) */
	bool flip;
	int from;                /* the first column of him from his feet's, what is before it under the blanket */
	int under;               /* hidden from this many rows under the blanket's upper end on, 0 none of him */
	int nods;                /* his head, so many pixels lower */
} Pose;

static void pose_draw(PictureInk *px, const Pose *p) {
	Sprite *s = sprite_get(PEOPLE, LAN);
	LightNear near = NO_LIGHT_YET;
	if (!s) return;
	memset(figure, 0, sizeof figure);
	gfx_draw_into(figure, FIGURE_W, FIGURE_H, FIGURE_W * 4);
	sprite_draw_into(s, p->anim, p->frame, FEET_X, FEET_Y, 0, 1);
	gfx_draw_into(NULL, 0, 0, 0);
	for (int j = 0; j < FIGURE_H; ++j) for (int i = p->from + FEET_X < 0 ? 0 : p->from + FEET_X; i < FIGURE_W; ++i) {
		uint32_t c = figure[j * FIGURE_W + (p->flip ? 2 * FEET_X - 1 - i : i)];
		int u = p->u + i - FEET_X, v = p->v + j - FEET_Y + (j < NECK_Y ? p->nods : 0);
		if (!c || (p->under && v >= upper_end(u) + p->under)) continue;
		put(px, u, v, lit(pixel((int)(c >> 24), (int)(c >> 16 & 0xFF), (int)(c >> 8 & 0xFF)), light_near(&near, u, v)));
	}
}

/* His PET in his hand: taken out, then looked at, a blink now and then, and
 * put away */
static void listening(Pose *p) {
	int t = camp.lan == LAN_HERE ? LAN_PUT - 1 - camp.lan_t : camp.lan_t;
	if (t < 20) { p->anim = TAKES_PET; p->frame = t < 6 ? 0 : t < 10 ? 1 : 2; return; }
	t = (t - 20) % 140;
	p->anim = HOLDS_PET;
	p->frame = t < 50 ? 0 : t < 55 ? 1 : t < 115 ? 2 : t < 120 ? 3 : t < 135 ? 4 : 5;
}

enum { STANDS_U = CAMP_ROOM_U + CAMP_BESIDE_X + CAMP_BESIDE_Y, STANDS_V = CAMP_ROOM_V + (CAMP_BESIDE_Y - CAMP_BESIDE_X) / 2 + 2 };
enum { WINDOW_U = 190, WINDOW_V = 121, FACES_WINDOW = 1, FACES_BED = 2 };
enum { SITS_U = 231, SITS_V = 142, LEAP_HIGH = 5, LET_GO = 3 };   /* (the leap's own picture is over its shadow already) */

/* At the window his head goes down bit by bit, and starts up again once */
static int nods(void) {
	int t = camp.lan == LAN_DOZES ? camp.lan_t : 0;
	return t < 24 ? 0 : t < 44 ? 1 : t < 52 ? 2 : t < 84 ? 0 : t < 110 ? 1 : 2;
}

static void lan_draw(PictureInk *px) {
	Pose p = { LIES, 0, 229, 136, false, 3, 4 };
	int t = camp.lan_t;
	if (camp.lan == LAN_UP || camp.lan == LAN_NODS) {
		/* (up from under it, or his head sinking and starting up again) */
		int sinks = camp.lan == LAN_NODS ? (camp_breath(t) + 64) / 128 : t < 10 ? (10 - t) * (10 - t) / 8 : 0;
		p = (Pose){ SITS, 0, SITS_U, SITS_V + sinks, false, -4, 4 };
	} else if (camp.lan == LAN_JUMPS) {
		t = least(t, LAN_JUMP);
		p = (Pose){ LEAPS, 0, SITS_U + (STANDS_U - SITS_U) * t / LAN_JUMP, SITS_V + (STANDS_V - SITS_V) * t / LAN_JUMP
			- 4 * LEAP_HIGH * t * (LAN_JUMP - t) / (LAN_JUMP * LAN_JUMP), true, -FEET_X, 0 };
	} else if (camp.lan == LAN_TO_BED) {
		/* (the game's own is out of the picture two frames later) */
		if (t < LET_GO) return;
		t = least(t - LET_GO, LAN_JUMP - LET_GO);
		p = (Pose){ LEAPS, 0, camp.leap_u + (SITS_U - camp.leap_u) * t / (LAN_JUMP - LET_GO), camp.leap_v + (SITS_V - camp.leap_v) * t / (LAN_JUMP - LET_GO)
			- 4 * LEAP_HIGH * t * (LAN_JUMP - LET_GO - t) / ((LAN_JUMP - LET_GO) * (LAN_JUMP - LET_GO)), false, -FEET_X, 0 };
	} else if (camp.lan == LAN_AT_PC) {
		/* (held tight, until it is on: then he looks at who is there) */
		bool on = camp.pet == PET_ON;
		p = (Pose){ on ? HOLDS_PET : TAKES_PET, on ? 0 : 1, PC_U, PC_V, false, -FEET_X, 0 };
	} else if (camp.lan >= LAN_AT_WINDOW && camp.lan <= LAN_DOZES) {
		p = (Pose){ camp.lan == LAN_LOOKS_ROUND ? FACES_BED : FACES_WINDOW, 0, WINDOW_U, WINDOW_V, false, -FEET_X, 0, nods() };
	} else if (camp.lan >= LAN_LISTENS) {
		p = (Pose){ HOLDS_PET, 0, STANDS_U, STANDS_V, false, -FEET_X, 0 };
		listening(&p);
	}
	pose_draw(px, &p);
}

/* ---- the PET, and his sleep ---- */

static void pet_draw(PictureInk *px) {
	static const char *const art[] = { ".kkkk.", "kbbbbk", "kbsssk", "kbsssk", "kbbbbk", "kbrrbk", "kbbbbk", ".kkkk." };
	int on = 90 + camp.pet_glow * 166 / 256;
	for (int j = 0; j < 8; ++j) for (int i = 0; i < 6; ++i) {
		int u = PET_U - 3 + i, v = PET_V - 4 + j;
		char c = art[j][i];
		if (c == '.') continue;
		put(px, u, v, c == 's' ? pixel(mix(30, 226, camp.pet_glow), mix(64, 255, camp.pet_glow), mix(110, 255, camp.pet_glow))
			: c == 'k' ? pixel(10, 14, 40) : c == 'b' ? pixel(44 * on / 256, 96 * on / 256, 200 * on / 256) : pixel(210 * on / 256, 60 * on / 256, 50 * on / 256));
	}
}

/* A Z, `n` pixels wide and high, at strength `a` */
static void zed(PictureInk *px, int u, int v, int n, int a) {
	for (int i = 0; i < n; ++i) for (int k = 0; k < 3; ++k) {
		int at = u + (k == 2 ? n - 1 - i : i), w = v + (k == 0 ? 0 : k == 1 ? n - 1 : i), x = at + camp.left, y = w + camp.top;
		if (x < 0 || x >= EMU_W || y < 0 || y >= EMU_H) continue;
		uint32_t c = picture_colour(px[y * EMU_W + x]);
		put(px, at, w, pixel(mix((int)(c & 0xFF), 200, a), mix((int)(c >> 8 & 0xFF), 226, a), mix((int)(c >> 16 & 0xFF), 255, a)));
	}
}
static void sleep_draw(PictureInk *px) {
	enum { LIFE = 108, LAST = 86 };
	static const short from[][2] = { { 232, 126 }, { 226, 119 }, { WINDOW_U + 9, WINDOW_V - 32 } };
	int how = camp.lan == LAN_NODS && camp.lan_t > 30 ? 1 : camp.lan == LAN_DOZES && camp.lan_t > 110 ? 2 : 0;
	if (!how && camp.lan != LAN_ASLEEP) return;
	for (int i = 0; i < 3; ++i) {
		int t = (camp.time + i * LIFE / 3) % LIFE;
		if (t >= LAST) continue;
		int a = least(least(t * 24, (LAST - t) * 20), 230), sway = camp_breath(t * 2 + i * 40) / 64;
		zed(px, from[how][0] - t / 7 + sway, from[how][1] - t * 32 / LIFE, 3 + t / 26, a);
	}
}

void camp_bed_picture(PictureInk *px, const PictureInk *v) {
	int dawn = camp.dawn.now;
	for (int i = 0; i < 3; ++i) {
		by_room[i] = mix(room_by[0][i], room_by[1][i], dawn);
		by_window[i] = mix(window_by[0][i], window_by[1][i], dawn);
		by_pet[i] = pet_by[i] * camp.pet_glow / 256;
		by_stairs[i] = camp.scene == CAMP_BREAKFAST ? downstairs[i] * (320 - dawn) / 320 : 0;
	}
	pet_u = camp.lan == LAN_AT_PC ? PC_U : PET_U;
	pet_v = camp.lan == LAN_AT_PC ? PC_V - HANDS_UP : PET_V;
	breath = camp_breath(camp.time * 3 / 5);
	white = whiteness();
	if (white < camp.own.now) white = camp.own.now;
	dark = behind();
	camp_light(px, v, light_row, look);
	window(px, v);
	if (run_season() == SEASON_DECEMBER) snow(px);
	if (camp.morning || (camp.lan == LAN_HERE && camp.lan_t >= LAN_PUT)) return;
	if (camp.lan >= LAN_JUMPS) {
		if (camp.lan > LAN_AT_PC && camp.lan != LAN_TO_BED) pet_draw(px);
		lan_draw(px);
		sleep_draw(px);
		return;
	}
	find_blanket(v);
	pet_draw(px);
	lan_draw(px);
	blanket_draw(px);
	sleep_draw(px);
}
