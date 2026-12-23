/* A look's colours for one of MegaMan's arts (look_apply.h's
 * look_palette_of; docs/game/looks.md, How a pick colours a ramp), from
 * BN6's own bytes in the player's ROM image (R.data, never the core's copy
 * a look was written to): pure, so the Square's peers and a NetBattle's two
 * sides take the same bytes on any system.
 *
 * A pick sets a channel's average: the ramp's mean hue, saturation and
 * value (of BN6's plain palette) become the pick's, and each shade keeps
 * its place around that mean: its hue offset; its saturation scaled by the
 * pick's over the mean's; its value levelled (below the mean scaled toward
 * 0, above it toward full, so a light pick keeps its highlights). So a
 * blue pick near BN6's own gives BN6's ramp back, a pale one a pale ramp,
 * and a grey, white or black pick (no saturation) a shaded grey, white or
 * black: its saturation and value come from the pick, its shading from
 * BN6. The arithmetic is integer. */
#include "look_apply.h"

#include <string.h>

#include "bn6.h"
#include "rom.h"

#define ONE 4096                 /* fixed point: saturation and value 0 .. ONE, hue 0 .. 6 * ONE */
#define HUES (6 * ONE)
#define GBA_ROM 0x08000000u

typedef struct { uint8_t first, last; } Span;   /* a ramp's indexes, {0, 0} none (index 0 is clear) */
typedef struct { int h, s, v; } Hsv;

/* Each art's indexes by channel (armour, suit, accent), and the palette its
 * means are taken from (battle palettes 1 and 4 follow palette 0's) */
static const struct {
	Span ramp[LOOK_CHANNELS];
} arts[LOOK_SPRITE_COUNT] = {
	[LOOK_SPRITE_BATTLE] = { { { BN6_LOOK_ARMOUR_FIRST, BN6_LOOK_ARMOUR_LAST }, { BN6_LOOK_SUIT_FIRST, BN6_LOOK_SUIT_LAST }, { BN6_LOOK_GOLD, BN6_LOOK_GOLD } } },
	[LOOK_SPRITE_BATTLE_PALE] = { { { BN6_LOOK_ARMOUR_FIRST, BN6_LOOK_ARMOUR_LAST }, { BN6_LOOK_SUIT_FIRST, BN6_LOOK_SUIT_LAST }, { BN6_LOOK_GOLD, BN6_LOOK_GOLD } } },
	[LOOK_SPRITE_BATTLE_SYNCHRO] = { { { BN6_LOOK_ARMOUR_FIRST, BN6_LOOK_ARMOUR_LAST }, { BN6_LOOK_SUIT_FIRST, BN6_LOOK_SUIT_LAST }, { BN6_LOOK_GOLD, BN6_LOOK_GOLD } } },
	[LOOK_SPRITE_FIELD] = { { { BN6_LOOK_FIELD_BLUE_FIRST, BN6_LOOK_FIELD_SUIT_FIRST - 1 }, { BN6_LOOK_FIELD_SUIT_FIRST, BN6_LOOK_FIELD_BLUE_LAST }, { BN6_LOOK_FIELD_GOLD, BN6_LOOK_FIELD_GOLD } } },
	[LOOK_SPRITE_MUGSHOT] = { { { BN6_LOOK_MUGSHOT_BLUE_FIRST, BN6_LOOK_MUGSHOT_BLUE_LAST }, { 0, 0 }, { BN6_LOOK_MUGSHOT_GOLD, BN6_LOOK_MUGSHOT_GOLD } } },
	[LOOK_SPRITE_FACE] = { { { BN6_LOOK_FACE_BLUE_FIRST, BN6_LOOK_FACE_BLUE_LAST }, { 0, 0 }, { 0, 0 } } },
};

/* ---- colour arithmetic, integer ---- */

static int up(int c5) { return c5 * ONE / 31; }
static int down(int x) { return (x * 31 + ONE / 2) / ONE; }

static Hsv hsv_of(uint16_t c) {
	int r = up(c & 31), g = up(c >> 5 & 31), b = up(c >> 10 & 31);
	int mx = r > g ? (r > b ? r : b) : (g > b ? g : b), mn = r < g ? (r < b ? r : b) : (g < b ? g : b), d = mx - mn;
	Hsv o = { 0, mx ? d * ONE / mx : 0, mx };
	if (!d) return o;
	if (mx == r) o.h = (g - b) * ONE / d;
	else if (mx == g) o.h = 2 * ONE + (b - r) * ONE / d;
	else o.h = 4 * ONE + (r - g) * ONE / d;
	if (o.h < 0) o.h += HUES;
	return o;
}

static uint16_t rgb_of(Hsv c) {
	int h = ((c.h % HUES) + HUES) % HUES, i = h / ONE, f = h % ONE, v = c.v, s = c.s;
	int p = v * (ONE - s) / ONE, q = v * (ONE - s * f / ONE) / ONE, t = v * (ONE - s * (ONE - f) / ONE) / ONE;
	int rgb[6][3] = { { v, t, p }, { q, v, p }, { p, v, t }, { p, q, v }, { t, p, v }, { v, p, q } };
	return (uint16_t)(down(rgb[i][0]) | down(rgb[i][1]) << 5 | down(rgb[i][2]) << 10);
}

/* A hue's offset from `from`, wrapped into half a turn either way */
static int hue_off(int h, int from) {
	int d = h - from;
	while (d >= HUES / 2) d -= HUES;
	while (d < -HUES / 2) d += HUES;
	return d;
}

/* x placed around the mean m as t places the mean (0 and ONE stay) */
static int level(int x, int m, int t) {
	if (m <= 0) return t;
	if (m >= ONE) return x * t / ONE;
	return x <= m ? x * t / m : t + (x - m) * (ONE - t) / (ONE - m);
}

/* x scaled as t scales the mean, held at ONE: a saturation, which a grey
 * pick (t 0) takes to none in every shade, its hue then meaningless */
static int scale(int x, int m, int t) {
	if (m <= 0) return t;
	int y = x * t / m;
	return y > ONE ? ONE : y;
}

/* A shade at its place around the mean, the mean now the pick */
static Hsv placed(Hsv o, Hsv mean, Hsv pick) {
	return (Hsv){ pick.h + hue_off(o.h, mean.h), scale(o.s, mean.s, pick.s), level(o.v, mean.v, pick.v) };
}

/* ---- BN6's own palettes ---- */

static bool rom_pal(uint32_t at, uint16_t out[16]) {
	if (!R.data || at < GBA_ROM || at + 32 > GBA_ROM + ROM_SIZE) return false;
	const uint8_t *p = R.data + (at - GBA_ROM);
	for (int i = 0; i < 16; ++i) out[i] = (uint16_t)(p[2 * i] | p[2 * i + 1] << 8);
	return true;
}

uint32_t look_palette_at(int which) {
	switch (which) {
	case LOOK_SPRITE_BATTLE: return BN6_LOOK_BATTLE_PALS + BN6_LOOK_PAL_PLAIN * BN6_LOOK_PAL_SIZE;
	case LOOK_SPRITE_BATTLE_PALE: return BN6_LOOK_BATTLE_PALS + BN6_LOOK_PAL_PALE * BN6_LOOK_PAL_SIZE;
	case LOOK_SPRITE_BATTLE_SYNCHRO: return BN6_LOOK_BATTLE_PALS + BN6_LOOK_PAL_SYNCHRO * BN6_LOOK_PAL_SIZE;
	case LOOK_SPRITE_FIELD: return BN6_LOOK_FIELD_PALS;
	case LOOK_SPRITE_MUGSHOT: return BN6_LOOK_MUGSHOT_PAL;
	case LOOK_SPRITE_FACE: return BN6_FACE_PALS;
	default: return 0;
	}
}

/* The palette a sprite's means are taken from: battle's plain one for its three */
static int base_of(int which) {
	return which == LOOK_SPRITE_BATTLE_PALE || which == LOOK_SPRITE_BATTLE_SYNCHRO ? LOOK_SPRITE_BATTLE : which;
}

/* One channel's ramp in `pal` coloured by pick `c`, its means from `base` */
static void colour_ramp(uint16_t pal[16], const uint16_t base[16], Span sp, uint16_t c) {
	int n = sp.last - sp.first + 1, first_h = hsv_of(base[sp.first]).h, dh = 0, s = 0, v = 0;
	for (int i = sp.first; i <= sp.last; ++i) {
		Hsv o = hsv_of(base[i]);
		dh += hue_off(o.h, first_h);
		s += o.s;
		v += o.v;
	}
	Hsv mean = { first_h + dh / n, s / n, v / n }, pick = hsv_of(c);
	for (int i = sp.first; i <= sp.last; ++i) pal[i] = rgb_of(placed(hsv_of(pal[i]), mean, pick));
}

bool look_palette_of(const Look *look, int which, uint16_t out16[16]) {
	uint16_t pal[16], base[16];
	if (which < 0 || which >= LOOK_SPRITE_COUNT || !rom_pal(look_palette_at(which), pal) || !rom_pal(look_palette_at(base_of(which)), base))
		return false;
	for (int ch = 0; look && look_valid(look) && ch < LOOK_CHANNELS; ++ch) {
		Span sp = arts[which].ramp[ch];
		if (!sp.first || look->palette[ch] == LOOK_NONE) continue;
		colour_ramp(pal, base, sp, looks_colour(look->palette[ch], look->colour[ch]));
	}
	memcpy(out16, pal, sizeof pal);
	return true;
}

/* ---- a picture of him that none of BN6's palettes colours ---- */

#define DEG(x) ((x) * ONE / 60)
#define PCT(x) ((x) * ONE / 100)

static int least(int a, int b) { return a < b ? a : b; }
static int most(int a, int b) { return a > b ? a : b; }
static int held(int x) { return most(0, least(x, ONE)); }
/* None of it at `from`, all of it at `to`, straight between */
static int between(int x, int from, int to) { return held((x - from) * ONE / (to - from)); }

/* What share of a colour each channel has. The colours stand in no order
 * and run from one part of him into the next, so none is wholly one
 * channel's while its neighbour is another's: two shades side by side stay
 * so in any look. Armour is the blue that keeps its colour in shadow, the
 * suit black and navy, gold runs from amber to cream. Skin, eyes and red
 * have none, and an outline stays dark whatever he wears. */
static void shares_of(Hsv o, int share[LOOK_CHANNELS]) {
	int drawn = between(o.v, PCT(3), PCT(13)), pale = most(o.v - PCT(50), 0) / 2;
	int blue = least(between(o.h, DEG(185), DEG(195)), between(o.h, DEG(276), DEG(266)));
	int plate = held((o.s - PCT(64) + pale) * 25 / 3 + least(DEG(224) - o.h, DEG(8)) * 6);
	int navy = least(between(o.s, PCT(12), PCT(22)), between(o.v, PCT(68), PCT(56)));
	int black = least(between(o.s, PCT(20), PCT(12)), between(o.v, PCT(24), PCT(18)));
	int warm = least(between(o.h, DEG(9), DEG(14)), between(o.h, DEG(68), DEG(62)));
	int amber = least(between(o.s, PCT(66), PCT(74)), between(o.v, PCT(30), PCT(45)));
	int cream = least(between(o.h, DEG(37), DEG(42)), least(between(o.s, PCT(12), PCT(20)), between(o.v, PCT(75), PCT(90))));
	share[LOOK_ARMOUR] = least(drawn, blue * plate / ONE);
	share[LOOK_SUIT] = least(drawn, most(blue * least(ONE - plate, navy) / ONE, black));
	share[LOOK_ACCENT] = least(drawn, warm * most(amber, cream) / ONE);
}

/* A colour as its channel's ramp has it: the suit's black has no hue to
 * turn, so it is taken for the navy it stands beside */
static Hsv as_of(Hsv o, int channel) {
	const int hue = 4 * ONE - ONE / 8, full = ONE / 2;
	if (channel != LOOK_SUIT) return o;
	return (Hsv){ hue + hue_off(o.h, hue) * least(o.s, full) / full, most(o.s, full), o.v };
}

void look_picture(const Look *look, uint16_t *colours, int n) {
	Hsv mean[LOOK_CHANNELS];
	int share[LOOK_CHANNELS];
	if (!look || !look_valid(look)) return;
	for (int ch = 0; ch < LOOK_CHANNELS; ++ch) {
		static const int about[LOOK_CHANNELS] = { DEG(212), DEG(232), DEG(42) };
		int all = 0, h = 0, s = 0, v = 0;
		for (int i = 0; i < n; ++i) {
			Hsv o = as_of(hsv_of(colours[i]), ch);
			shares_of(hsv_of(colours[i]), share);
			int part = share[ch] / 64;
			all += part;
			h += hue_off(o.h, about[ch]) * part;
			s += o.s * part;
			v += o.v * part;
		}
		mean[ch] = all ? (Hsv){ about[ch] + h / all, s / all, v / all } : (Hsv){ about[ch], ONE, ONE };
	}
	for (int i = 0; i < n; ++i) {
		int left = ONE, sum[3] = { ONE / 2, ONE / 2, ONE / 2 };
		shares_of(hsv_of(colours[i]), share);
		for (int ch = 0; ch <= LOOK_CHANNELS; ++ch) {
			bool rest = ch == LOOK_CHANNELS;
			if (!rest && look->palette[ch] == LOOK_NONE) continue;
			int part = rest ? left : share[ch];
			uint16_t c = rest ? colours[i] : rgb_of(placed(as_of(hsv_of(colours[i]), ch), mean[ch], hsv_of(looks_colour(look->palette[ch], look->colour[ch]))));
			for (int k = 0; k < 3; ++k) sum[k] += (c >> 5 * k & 31) * part;
			left -= part;
		}
		colours[i] = (uint16_t)(sum[0] / ONE | sum[1] / ONE << 5 | sum[2] / ONE << 10);
	}
}
