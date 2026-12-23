/* The way into the Net (docs/world/home/jack-in.md), in the place of the
 * tunnel BN6 draws between Lan's PC and the map it leads to. MegaMan races
 * ahead of the eye as a comet of light, takes shape in front of it and is
 * past it; then it looks down after him: he falls, head first, through the
 * great hole in the middle of the Net, past an area for each act the run
 * has won, and down to Lan's HP, the run's next layer dark beneath it. The
 * time is BN6's own: its tunnel's frames, its song, its white before and
 * after. Where the maps or the cels cannot be had, its tunnel shows as it
 * always did. */
#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "bn6.h"
#include "bn6_map.h"
#include "director.h"
#include "director_state.h"
#include "emu.h"
#include "gfx.h"
#include "jack_in_art.h"
#include "lanhp.h"
#include "look_apply.h"
#include "mapslot.h"
#include "net.h"
#include "net_picture.h"
#include "rom.h"
#include "run.h"

/* The maps it looks at, in the order they are made: what is not whole as
 * the tunnel begins is left out. Of the acts won the last ones, a few: more
 * would go by faster than an eye should be asked to take. */
#if defined(__PSP__) || defined(CW_HEAP_PSP)
#define ACTS_SEEN 1
#else
#define ACTS_SEEN 2
#endif
enum { THE_NET, LANDS, NEXT, WON, MOST_WON = ACTS_SEEN, MAPS = WON + MOST_WON, UNDER = 3, FLOORS = 1 + MOST_WON + 1 + UNDER };
enum { NET_GROUP = 0x90, NET_NUMBER = 2 };   /* (Central Area 3, the great hole's) */
/* The frames of it: out of white the ride, then his body, then the dive,
 * and white again */
enum { CLEAR = 14, BODY_FROM = JACK_RIDE, DIVE_FROM = BODY_FROM + JACK_BODY, DIVE_TO = 153, WHITE_FROM = 141, LAST = 161 };
enum { BODY = 64 };

static struct {
	bool on;                      /* a jack-in under way, from Lan's line on */
	NetPictureOf of[MAPS];
	NetPicture *map[MAPS];
	unsigned wanted, whole;       /* a bit a map: still to be made, and made */
	int land_x, land_y;           /* where he sets down (world) */
	struct { int map, u, v; float deep; } floor[FLOORS];   /* (`deep` under the first, as the log of their sizes) */
	int floors, above;            /* those there are; those he falls past before he lands */
	int t;                        /* BN6's frame of its tunnel, 0 outside it */
	uint32_t body[BODY][BODY];    /* RGBA8888, gfx_draw_into's */
	JackArt *art;
	bool drawn;                   /* it is whole */
} J;

/* ---- its maps, made while Lan throws the plug ---- */

static void want(int slot, int rom, int group, int number, uint32_t recolour) {
	J.of[slot] = (NetPictureOf){ rom, group, number, recolour };
	J.wanted |= 1u << slot;
}

static void choose(void) {
	int group, number, facing;
	if (!mapslot_jack_original(emu_read8(BN6_CUTSCENE_ARG), &group, &number, &J.land_x, &J.land_y, &facing)) return;
	const Look worn = looks_worn();
	J.art = jack_art_begin(&worn);
	want(LANDS, NET_PICTURE_INSTALLED, group, number, 0);
	if (group != LANHP_GROUP || number != LANHP_NUMBER) return;   /* (a thing's own comp: it lies alone) */
	want(THE_NET, SLOT_BN6, NET_GROUP, NET_NUMBER, 0);
	want(NEXT, NET_PICTURE_INSTALLED, D.group, D.number, 0);
	for (int depth = run_reached() - 1, k = MOST_WON; depth > 0 && k > 0; --depth) {
		const NetAreaDef *a = layer_in_act(depth) ? NULL : net_area_def(run_dress(biome_for_depth(depth)));
		if (a) want(WON + --k, a->xrom, a->group, a->number, a->recolour);
	}
}

/* A few milliseconds' work */
static void make(void) {
	int k = 0;
	if (!J.drawn && J.art) { J.drawn = jack_art_step(J.art); return; }
	while (k < MAPS && !(J.wanted >> k & 1)) ++k;
	if (k == MAPS) return;
	if (!J.map[k]) {
		J.map[k] = net_picture_begin(&J.of[k]);
		if (!J.map[k]) J.wanted &= ~(1u << k);
	} else if (net_picture_step(J.map[k])) {
		J.wanted &= ~(1u << k);
		J.whole |= 1u << k;
	}
}

#define GAP 1.62f   /* from a floor to the one under it */

/* `map` laid `gap` under the last one */
static void lay(int map, float gap) {
	if (!(J.whole >> map & 1) || J.floors == FLOORS) return;
	int u, v;
	J.floor[J.floors].deep = J.floors ? J.floor[J.floors - 1].deep + gap : 0;
	if (map == LANDS) net_picture_at(J.map[map], J.land_x, J.land_y, &u, &v);
	else net_picture_gap(J.map[map], &u, &v);
	J.floor[J.floors].map = map;
	J.floor[J.floors].u = u;
	J.floor[J.floors++].v = v;
}

/* MegaMan as he dives, drawn once: his battle body in the look he wears,
 * without its shadow */
static void figure(void) {
	enum { DIVES = 6, FRAME = 2, FEET_X = 32, FEET_Y = 48, SHADOW = 1, MARK = 0x7C1F };
	const uint32_t MARKED = 0xFF00FFFF;
	const Look look = looks_worn();
	uint16_t colour[16];
	uint8_t pal[32];
	Sprite *body = sprite_get(SPR_BATTLE, 0);
	if (!body || !look_palette_of(&look, LOOK_SPRITE_BATTLE, colour)) return;
	colour[SHADOW] = MARK;
	for (int i = 0; i < 16; ++i) { pal[2 * i] = (uint8_t)colour[i]; pal[2 * i + 1] = (uint8_t)(colour[i] >> 8); }
	gfx_draw_into(J.body[0], BODY, BODY, BODY * 4);
	sprite_draw_into_as(body, DIVES, FRAME, FEET_X, FEET_Y, pal);
	gfx_draw_into(NULL, 0, 0, 0);
	/* (the shadow is what of that colour the outside reaches; the rest is his own) */
	for (bool more = true; more;) {
		more = false;
		for (int v = 1; v < BODY - 1; ++v) for (int u = 1; u < BODY - 1; ++u) {
			if (J.body[v][u] != MARKED || (J.body[v][u - 1] && J.body[v][u + 1] && J.body[v - 1][u] && J.body[v + 1][u])) continue;
			J.body[v][u] = 0;
			more = true;
		}
	}
	for (int v = 0; v < BODY; ++v) for (int u = 0; u < BODY; ++u) if (J.body[v][u] == MARKED) J.body[v][u] = 0x101018FF;
}

static void plan(void) {
	for (int k = 0; k < MAPS; ++k) {
		if (J.whole >> k & 1) continue;
		net_picture_free(J.map[k]);
		J.map[k] = NULL;
	}
	J.wanted = 0;
	if (!(J.whole >> LANDS & 1) || !J.drawn) return;
	figure();
	lay(THE_NET, 0);
	for (int k = WON; k < MAPS; ++k) lay(k, GAP);
	J.above = J.floors;
	lay(LANDS, GAP);
	for (int k = 0; k < UNDER; ++k) lay(NEXT, .8f + .3f * (float)k);
}

void jack_in_shut(void) {
	for (int k = 0; k < MAPS; ++k) net_picture_free(J.map[k]);
	jack_art_free(J.art);
	memset(&J, 0, sizeof J);
}

void jack_in_see(void) {
	J.t = 0;
	if (!J.on || main_mode() != BN6_MODE_JACK_IN || emu_read8(BN6_JACK_IN_STEP) != BN6_JACK_IN_TUNNEL) return;
	J.t = (int)emu_read32(BN6_JACK_IN_FRAME);
}

void jack_in_frame(void) {
	enum { REAL_WORLD = 0x80 };
	int mode = main_mode();
	bool throws = D.active && mode == BN6_MODE_GAME && emu_read8(BN6_MAP_GROUP) < REAL_WORLD && emu_read32(BN6_CUTSCENE_POS)
		&& emu_read32(BN6_CUTSCENE_POS0) == BN6_CUTSCENE_JACK_IN;
	if (throws && !J.on) { J.on = true; choose(); }
	else if (throws) make();
	else if (J.on && mode != BN6_MODE_JACK_IN) jack_in_shut();
	else if (J.on && !J.floors) plan();
}

/* ---- drawn (the picture's red in its low byte) ---- */

/* The dark between the floors, lighter about (x, y) */
static void dark(uint32_t *px, int x, int y, int most) {
	for (int j = 0; j < EMU_H; ++j) for (int i = 0; i < EMU_W; ++i) {
		int far = (i - x) * (i - x) + 2 * (j - y) * (j - y), k = far < 25600 ? most * (25600 - far) / 25600 : 0;
		px[j * EMU_W + i] = mix(colour(5, 8, 28), colour(22, 44, 128), k);
	}
}

/* Bits of the Net's light coming up from (x, y) and past the eye, `t` how
 * far they are on their way */
static void bits(uint32_t *px, float x, float y, float t, int strength) {
	enum { MANY = 52 };
	static const uint8_t hue[4][3] = { { 120, 220, 255 }, { 70, 150, 255 }, { 190, 250, 255 }, { 255, 226, 120 } };
	for (int i = 0; i < MANY; ++i) {
		float turn = (float)(i * 137 % 360) * .0174533f, near = (float)(i * 23 % MANY) / MANY + t;
		near -= floorf(near);
		float r = 7 / (1.03f - near), length = r * .16f + 1, dx = cosf(turn), dy = sinf(turn) * .8f;
		uint32_t c = colour(hue[i & 3][0], hue[i & 3][1], hue[i & 3][2]);
		for (float d = 0; d < length; d += 1) {
			int u = (int)(x + dx * (r + d)), v = (int)(y + dy * (r + d)), k = (int)((float)strength * near * (.3f + .7f * d / length));
			dot(px, u, v, c, k);
			if (r > 50) dot(px, u, v + 1, c, k);
		}
	}
}

/* The beam of light MegaMan falls in, BN6's own of his arrival: down to him
 * from where he came in, brighter bands running along it, round at its end */
static void beam(uint32_t *px, float x, float y, float size, int t, float strength) {
	const uint32_t edge = colour(50, 160, 255), core = colour(206, 248, 255);
	float wide = 16 * size, end = y + 14 * size;
	for (int j = 0; j < (int)(end + wide) && j < EMU_H; ++j) {
		float under = (float)j > end ? ((float)j - end) / wide : 0, band = .86f + .14f * sinf((float)j * .13f - (float)t * .7f);
		for (int i = (int)(x - wide); i <= (int)(x + wide); ++i) {
			float off = ((float)i - x) / wide, k = 1 - off * off - under * under;
			if (k > 0) dot(px, i, j, mix(edge, core, (int)(256 * k)), (int)(236 * k * band * strength));
		}
	}
}

/* MegaMan about (x, y), `size` times as large as in battle, turned by `roll` */
static void megaman(uint32_t *px, float x, float y, float size, float roll) {
	enum { MIDDLE_X = 32, MIDDLE_Y = 30 };
	const uint32_t light = colour(200, 246, 255);
	int reach = (int)(size * 34);
	float cs = cosf(roll) / size, sn = sinf(roll) / size;
	for (int j = (int)y - reach; j <= (int)y + reach; ++j) for (int i = (int)x - reach; i <= (int)x + reach; ++i) {
		float dx = (float)i - x, dy = (float)j - y;
		int u = (int)floorf(dx * cs + dy * sn) + MIDDLE_X, v = (int)floorf(dy * cs - dx * sn) + MIDDLE_Y;
		if (u < 1 || v < 1 || u >= BODY - 1 || v >= BODY - 1) continue;
		uint32_t s = J.body[v][u];
		if (s) dot(px, i, j, colour((int)(s >> 24), (int)(s >> 16 & 0xFF), (int)(s >> 8 & 0xFF)), 256);
		else if (J.body[v][u - 1] || J.body[v][u + 1] || J.body[v - 1][u] || J.body[v + 1][u]) dot(px, i, j, light, 170);
	}
}

/* The floors at frame `t`, `y` the look's middle down the picture */
static void floors(uint32_t *px, int t, float y) {
	NetFloor f[8];
	int n = 0;
	float k = (float)(t - DIVE_FROM) / (DIVE_TO - DIVE_FROM);
	k = k < 0 ? 0 : k > 1 ? 1 : k;
	k = k * k * .35f + k * .65f;   /* (faster as he falls) */
	float from = logf(.13f), at = from + (J.floor[J.above].deep + logf(.62f) - from) * k, sway = 5 * sinf((float)t * .07f);
	for (int i = 0; i < J.floors && n < 8; ++i) {
		float lg = at - J.floor[i].deep, size = expf(lg), deep = 1 - smooth(lg, logf(.02f), logf(.42f));
		if (size > 14 || size < .008f) continue;
		if (i > J.above) deep = deep * .5f + .5f;   /* (what is still to come lies dark) */
		f[n++] = (NetFloor){ J.map[J.floor[i].map], J.floor[i].u + (int)sway, J.floor[i].v, (int)(size * 65536), (int)(deep * 256), (int)(smooth(lg, logf(2.2f), logf(5.5f)) * 256) };
	}
	net_picture_draw(px, f, n, EMU_W / 2, (int)y);
}

/* He is past the eye, and it looks down after him: a leap across the
 * picture, big and near, that tips over into the fall */
static void dive(uint32_t *px, int t) {
	enum { LOOK_X = EMU_W / 2, LOOK_Y = 84 };
	float time = (float)t, comes = smooth(time, DIVE_FROM + 1, DIVE_FROM + 25), left = 1 - comes, goes = smooth(time, WHITE_FROM - 4, LAST);
	float x = LOOK_X + 3 * sinf(time * .09f) - 170 * left * left, y = 74 - 128 * left * comes - 26 * left + 8 * goes, size = 1 + 1.5f * left - .4f * goes;
	dark(px, LOOK_X, LOOK_Y, 200);
	floors(px, t, LOOK_Y);
	bits(px, LOOK_X, LOOK_Y, time * time * .00018f, 150);
	beam(px, x, y, size, t, comes * comes);
	megaman(px, x, y, size, 1.88f - 2.1f * left + .07f * sinf(time * .11f));
	int arm = (int)(256 * (1 - smooth(time, DIVE_FROM - 1, DIVE_FROM + 9)));   /* (his arm, still over all of it) */
	for (int i = 0; arm && i < EMU_W * EMU_H; ++i) px[i] = mix(px[i], colour(26, 62, 128), arm);
}

void director_jack_in_picture(uint32_t *px) {
	if (!J.t || !J.floors) return;
	float t = (float)J.t;
	if (J.t < BODY_FROM) jack_art_ride(J.art, px, t);
	else if (J.t < DIVE_FROM) jack_art_body(J.art, px, t - BODY_FROM);
	else dive(px, J.t);
	int white = (int)(256 * (1 - smooth(t, 1, CLEAR) + smooth(t, WHITE_FROM, LAST - 4)));
	for (int i = 0; white && i < EMU_W * EMU_H; ++i) px[i] = mix(px[i], 0xFFFFFF, white);
}
