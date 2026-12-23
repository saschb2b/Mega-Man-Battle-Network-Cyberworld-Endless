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

#include "audio.h"
#include "bn6.h"
#include "bn6_map.h"
#include "director.h"
#include "director_state.h"
#include "emu.h"
#include "jack_in_art.h"
#include "jack_in_diver.h"
#include "lanhp.h"
#include "lean.h"
#include "mapslot.h"
#include "net.h"
#include "net_fall.h"
#include "platform.h"
#include "rom.h"
#include "run.h"

/* The maps it looks at, in the order they are made: what is not whole as
 * the tunnel begins is left out. Of the acts won the last ones, a few: more
 * would go by faster than an eye should be asked to take. */
enum { THE_NET, LANDS, NEXT, WON, MOST_WON = LEAN_FEW_AREAS_SEEN ? 1 : 2, MAPS = WON + MOST_WON, UNDER = 3, FLOORS = 1 + MOST_WON + 1 + UNDER };
enum { NET_GROUP = 0x90, NET_NUMBER = 2 };   /* (Central Area 3, the great hole's) */
/* The frames of it: out of white the ride, then his body, then the dive,
 * and white again */
enum { CLEAR = 14, BODY_FROM = JACK_RIDE, DIVE_FROM = BODY_FROM + JACK_BODY, DIVE_TO = 153, WHITE_FROM = 141, LAST = 161 };

static struct {
	bool on;                      /* a jack-in under way, from Lan's line on */
	NetPictureOf of[MAPS];
	NetPicture *map[MAPS];
	unsigned wanted, whole;       /* a bit a map: still to be made, and made */
	int land_x, land_y;           /* where he sets down (world) */
	FallFloor floor[FLOORS];
	int floors, above;            /* those there are; those he falls past before he lands */
	int t, heard;                 /* BN6's frame of its tunnel, 0 outside it; the last one heard */
	JackArt *art;
	Diver *diver;
	bool drawn;                   /* both are whole */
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
	J.diver = diver_begin(&worn);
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
	if (!J.drawn && J.art && J.diver) { J.drawn = jack_art_step(J.art) && diver_step(J.diver); return; }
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

/* `map` laid `gap` under the last one; what lies under where he lands is
 * still to come, and dark */
static void lay(int map, float gap) {
	if (!(J.whole >> map & 1) || J.floors == FLOORS) return;
	int u, v;
	if (map == LANDS) net_picture_at(J.map[map], J.land_x, J.land_y, &u, &v);
	else net_picture_gap(J.map[map], &u, &v);
	float deep = J.floors ? J.floor[J.floors - 1].deep + gap : 0;
	J.floor[J.floors++] = (FallFloor){ J.map[map], u, v, deep, map == NEXT ? .5f : 0 };
}

static void plan(void) {
	for (int k = 0; k < MAPS; ++k) {
		if (J.whole >> k & 1) continue;
		net_picture_free(J.map[k]);
		J.map[k] = NULL;
	}
	J.wanted = 0;
	if (!(J.whole >> LANDS & 1) || !J.drawn) return;
	lay(THE_NET, 0);
	for (int k = WON; k < MAPS; ++k) lay(k, FALL_GAP);
	J.above = J.floors;
	lay(LANDS, FALL_GAP);
	for (int k = 0; k < UNDER; ++k) lay(NEXT, .8f + .3f * (float)k);
}

/* How deep the eye is at frame `t`, faster as it falls: from high over the
 * first floor to where he sets down */
static float deep_at(int t) {
	float k = (float)(t - DIVE_FROM) / (DIVE_TO - DIVE_FROM), from = logf(.13f);
	k = k < 0 ? 0 : k > 1 ? 1 : k;
	k = k * k * .35f + k * .65f;
	return from + (J.floor[J.above].deep + logf(.62f) - from) * k;
}

/* What is heard of it over BN6's own rush through the tunnel, as frame
 * `to` comes after `from`: he shoots ahead of the eye and back at it, the
 * squares are thrown and he has his colours, his arm goes past, the wind
 * of the fall, and each floor he falls through */
static void hear(int from, int to) {
	static const struct { uint8_t at; uint16_t sound; } cue[] = {
		{ 3, BN6_SOUND_RUSH }, { 27, BN6_SOUND_SWELL }, { BODY_FROM + 2, BN6_SOUND_APPEAR }, { BODY_FROM + 12, BN6_SOUND_CHARGED },
		{ DIVE_FROM - 10, BN6_SOUND_SWISH }, { DIVE_FROM + 2, BN6_SOUND_GUST },
	};
	const float near = logf(.7f);   /* (a floor under him yet: its rush is loudest as he is through) */
	for (size_t i = 0; i < sizeof cue / sizeof *cue; ++i) if (from < cue[i].at && cue[i].at <= to) audio_sfx_from(SLOT_BN6, cue[i].sound);
	for (int k = 0; k < J.above; ++k) if (deep_at(from) - J.floor[k].deep < near && deep_at(to) - J.floor[k].deep >= near) audio_sfx_from(SLOT_BN6, BN6_SOUND_PASSES);
}

void jack_in_shut(void) {
	for (int k = 0; k < MAPS; ++k) net_picture_free(J.map[k]);
	jack_art_free(J.art);
	diver_free(J.diver);
	memset(&J, 0, sizeof J);
}

void jack_in_see(void) {
	J.t = 0;
	if (!J.on || main_mode() != BN6_MODE_JACK_IN || emu_read8(BN6_JACK_IN_STEP) != BN6_JACK_IN_TUNNEL) return;
	J.t = (int)emu_read32(BN6_JACK_IN_FRAME);
}

void jack_in_describe(FILE *f) {
	bool seen = J.t && J.floors;
	fprintf(f, "jackin %d\njackinfloors %d\n", seen ? J.t : 0, seen ? J.above : 0);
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
	if (J.t > J.heard && J.floors) { hear(J.heard, J.t); J.heard = J.t; }
}

/* ---- drawn (the picture's red in its low byte) ---- */

static void floors(uint32_t *px, int t, int x, int y) {
	net_fall_floors(px, J.floor, J.floors, deep_at(t), (int)(5 * sinf((float)t * .07f)), x, y);
}

/* He is past the eye, and it looks down after him: he shoots away from it
 * in mid-leap, goes over tucked up, falls head first, legs kicking, and
 * comes over onto his feet at the last. `t` from the dive's first frame. */
static DiverAt falls_at(float t) {
	enum { AWAY = 5, OVER = 19, LANDS_FROM = 44, LANDS_TO = 60, KICK = 7 };
	float away = expf(-t / AWAY), sway = smooth(t, OVER - 6, OVER + 8);
	DiverAt at = { .x = 120 - 150 * away + 3 * sway * sinf(t * .12f), .y = 76 - 88 * away + 2 * sway * sinf(t * .17f), .size = 1.5f + 1.7f * away - .003f * t - .6f * smooth(t, LANDS_FROM, 68) };
	at.turn = .25f + 2.85f * smooth(t, 1, OVER) + .09f * sway * sinf(t * .21f) + 3.2f * smooth(t, LANDS_FROM, LANDS_TO);
	at.swing = 3.4f * sway * sinf(t * .33f) * (1 - smooth(t, LANDS_FROM - 4, LANDS_FROM));
	at.pose = t < 5 ? DIVER_LEAPS : t < 12 ? DIVER_TUCKS : t < OVER ? DIVER_DIVES : t > LANDS_TO - 4 ? DIVER_LANDS : t > LANDS_FROM + 3 ? DIVER_TUCKS
		: (int)(t - OVER) / KICK & 1 ? DIVER_DIVES : DIVER_KICKS;
	return at;
}

/* The light he falls in, as BN6 sends him down: a shaft from the eye that
 * narrows to where he is, streaks running up it, and a glow about him */
static void shaft(uint32_t *px, DiverAt at, float t, float strength) {
	enum { STREAKS = 18 };
	const uint32_t edge = colour(56, 150, 255), core = colour(216, 250, 255);
	float start[STREAKS], pace[STREAKS];
	for (unsigned n = 0; n < STREAKS; ++n) { start[n] = chance(n, 0); pace[n] = .6f + .5f * chance(n, 1); }
	glow(px, at.x, at.y, 34 * at.size, colour(90, 190, 255), .5f * strength);
	for (int j = 0; j < (int)at.y && j < EMU_H; j += GRAIN) {
		float up = 1 - (float)j / at.y, wide = at.size * (8 + 12 * up);
		for (int i = (int)(at.x - wide); i <= (int)(at.x + wide); i += GRAIN) {
			float off = ((float)i - at.x) / wide, k = 1 - off * off;
			if (k <= 0) continue;
			int n = (int)((off + 1) * (STREAKS / 2));
			float flows = start[n] + pace[n] * (up * 1.4f - t * .09f);
			flows -= floorf(flows);
			k *= (.45f + 2.2f * flows * (1 - flows)) * (1 - .45f * up);
			const uint32_t c = mix(edge, core, (int)(256 * k));
			for (int p = 0; p < GRAIN * GRAIN; ++p) dot(px, i + p % GRAIN, j + p / GRAIN, c, (int)(250 * k * strength));
		}
	}
}

/* What comes off him in the wind of it: squares of the data he is made of */
static void scraps(uint32_t *px, float t) {
	enum { LIVES = 20 };
	for (int n = (int)t; n > (int)t - LIVES && n > 4; --n) {
		DiverAt was = falls_at((float)n);
		float age = t - (float)n, x = was.x + (chance((unsigned)n, 2) - .5f) * 26 * was.size * (1 + age * .03f), y = was.y - 10 - age * (2.4f + 2 * chance((unsigned)n, 3));
		int side = age < LIVES / 3 ? 3 : age < 2 * LIVES / 3 ? 2 : 1, k = (int)(230 * (1 - age / LIVES));
		uint32_t c = mix(colour(60, 160, 255), colour(224, 252, 255), (int)(256 * chance((unsigned)n, 4)));
		for (int j = 0; j < side; ++j) for (int i = 0; i < side; ++i) dot(px, (int)x + i, (int)y + j, c, k);
	}
}

/* His arm, which hid everything, is his own blue going away from the eye:
 * it draws together into him */
static void arm(uint32_t *px, DiverAt at, float t) {
	const uint32_t blue = colour(26, 62, 128);
	float r = 420 * expf(-t / 2.4f), left = 256 * (1 - smooth(t, 3, 8)), inner = .7f * r;
	const Wash whole = wash_of(blue, (int)left);
	for (int j = 0; left > 0 && j < EMU_H; ++j, px += EMU_W) {
		float dy = (float)j - at.y, wide = r * r - dy * dy;
		if (wide <= 0) continue;
		wide = sqrtf(wide);
		for (int i = (int)larger(at.x - wide, 0), to = (int)smaller(at.x + wide, EMU_W - 1); i <= to; ++i) {
			float dx = (float)i - at.x, far = dx * dx + dy * dy;
			px[i] = far <= inner * inner ? washed(px[i], whole) : mix(px[i], blue, (int)(left * larger((r - sqrtf(far)) / (r * .3f), 0)));
		}
	}
}

static void dive(uint32_t *px, int t) {
	/* (where he was a moment ago, still a little to be seen: half as often on a small handheld, and twice as well) */
	enum { LOOK_X = EMU_W / 2, LOOK_Y = 84, KEPT = 6 / GRAIN };
	float time = (float)t, on = time - DIVE_FROM;
	DiverAt at = falls_at(on);
	net_fall_dark(px, LOOK_X, LOOK_Y, 200);
	floors(px, t, LOOK_X, LOOK_Y);
	net_fall_bits(px, LOOK_X, LOOK_Y, time * time * .00018f, 150);
	shaft(px, at, on, smooth(on, 5, 20));
	arm(px, at, on);
	scraps(px, on);
	for (int k = KEPT; k > 0; --k) diver_draw(J.diver, px, falls_at(on - (float)(k * GRAIN) * .45f), GRAIN * (60 - 7 * k * GRAIN), 150);
	diver_draw(J.diver, px, at, 256, (int)(240 * (1 - smooth(on, 1, 8))));
}

/* (not its last: the frame after it is the game's) */
unsigned director_frame_how(void) { return J.t && J.floors && J.t < LAST - 1 ? EMU_FRAME_COVERED : 0; }

void director_jack_in_picture(void) {
	if (!J.t || !J.floors || (P.skip_present && !P.blend)) return;   /* (a frame nobody sees, played to catch up) */
	uint32_t *px = emu_picture_blank();
	float t = (float)J.t;
	if (J.t < BODY_FROM) jack_art_ride(J.art, px, t);
	else if (J.t < DIVE_FROM) jack_art_body(J.art, px, t - BODY_FROM);
	else dive(px, J.t);
	int white = (int)(256 * (1 - smooth(t, 1, CLEAR) + smooth(t, WHITE_FROM, LAST - 4)));
	const Wash all = wash_of(0xFFFFFF, white);
	for (int i = 0; white && i < EMU_W * EMU_H; ++i) px[i] = washed(px[i], all);
}
