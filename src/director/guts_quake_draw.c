/* Guts Quake at the Den Dome. BN4's own GutsMan, hammer and rocks on
 * BN6's panels, all drawn from the bout's place in the song. The rocks
 * fall down the screen and MegaMan steps across it, so the two only meet
 * when one lands on him. */
#include "guts_quake.h"

#include <string.h>

#include "bn4_battle.h"
#include "bn6.h"
#include "bn6_expression.h"
#include "bn6_panels.h"
#include "cafe_game.h"
#include "controls.h"
#include "controls_prompt.h"
#include "gfx.h"
#include "pet_look.h"
#include "pixfont.h"
#include "platform.h"
#include "rom.h"
#include "touch.h"

enum { SIDE = 3, WIDE = 40, DEEP = 24, TOP = 72, FEET = 112, HIS = 180, HAMMER = 140 };

static int middle(int lane) { return WIDE / 2 + WIDE * lane; }
static int floor_of(int row) { return FEET + DEEP * (row - 1); }

/* Whole frames since `mark`, below 0 before it */
static int since(int time, int mark) { return (time - mark + 999 * QUAKE_FRAME) / QUAKE_FRAME - 999; }

/* Frames into the current beat */
static int pulse(const GutsQuake *g) { return (g->clock + QUAKE_BAR) % QUAKE_BEAT / QUAKE_FRAME; }

/* One comes down on MegaMan, one behind him and three in the other column.
 * None falls in front, where it would cross him on its way. */
static bool falls(const GutsQuake *g, int row, int lane) {
	return lane < SIDE && lane != g->safe && (lane != g->target || row < 2);
}

/* The front row lands first and the other column last, a ripple round the
 * beat. The rock over MegaMan is right on it. */
static int due(const GutsQuake *g, int row, int lane, int time) {
	return time - QUAKE_FRAME * (2 * (1 - row) + 3 * (lane != g->target));
}

static bool playing(const GutsQuake *g, int time) { return g->on && !g->over && time >= 0; }

static int shake(const GutsQuake *g, int time) {
	int bam = since(time, QUAKE_BAM), crash = since(time, QUAKE_CRASH);
	int power = bam >= 0 && bam < 20 ? 2 - bam / 10 : crash >= 0 && crash < 8;
	return !playing(g, time) ? 0 : time / QUAKE_FRAME / 2 % 2 ? power : -power;
}

static void glow(int x, int y, SDL_Color c) {
	fill_rect(x + 2, y + 1, WIDE - 4, DEEP - 2, c);
	fill_rect(x + 1, y + 2, WIDE - 2, DEEP - 4, c);
}

/* Yellow is about to be hit, as in every battle. Blue is where to step. */
static void stage(const GutsQuake *g, int x, int y, int time) {
	bool live = playing(g, time);
	int fade = 4 * pulse(g), warn = since(time, 0);
	for (int i = 0; i < 6 * SIDE; ++i) {
		int row = i / 6, lane = i % 6, u = x + WIDE * lane, v = y + TOP + DEEP * row;
		bool rock = live && falls(g, row, lane);
		bool cracked = rock ? due(g, row, lane, time) >= QUAKE_CRASH :
			lane == SIDE && row == 1 && g->on && (g->blow || time >= QUAKE_BAM);
		cafe_panel(u, v, cracked ? BN6_PANEL_CRACKED : BN6_PANEL_PLAIN, lane >= SIDE, row);
		if (rock && !cracked && (warn >= 12 || warn / 3 % 2 == 0)) glow(u, v, rgba(255, 226, 41, 190 - fade));
		if (live && lane == g->safe && row == 1 && !g->judge) glow(u, v, rgba(99, 239, 255, 230 - fade));
	}
	for (int lane = 0; lane < 2 * SIDE; ++lane)
		cafe_panel(x + WIDE * lane, y + TOP + 3 * DEEP, BN6_PANEL_LIP, lane >= SIDE, lane < SIDE ? 2 : 0);
}

/* A rock's two halves leap apart as BN4 throws them, a little sooner down
 * again so they are gone by the next bar line. Every other rock breaks the
 * other way round and wider, or a column of them would leap in step. */
static int leap(int half, int f) { return (10 + 2 * half) * f / 4 - 15 * f * f / 128; }
static int apart(int half, int f, int odd) { return (half != odd ? 1 : -1) * (5 + f * (4 + odd) / 8); }

/* BN4 marks where a rock will land with a black oval. */
static void shadows(const GutsQuake *g, int x, int y, int time) {
	if (!playing(g, time) || time < QUAKE_BAM) return;
	for (int i = 0; i < SIDE * SIDE; ++i) {
		int row = i / SIDE, lane = i % SIDE, t = due(g, row, lane, time);
		int u = x + middle(lane), v = y + floor_of(row), f = since(t, QUAKE_CRASH), grown = since(time, QUAKE_BAM);
		if (!falls(g, row, lane)) continue;
		int w = grown < 6 ? 4 + 2 * grown : 16;
		if (f < 0) cafe_shadow(u, v, w, w / 3, 0);
		else for (int half = 0; half < 2; ++half)
			if (leap(half, f) > 0 && (f < 14 || f % 2)) cafe_shadow(u + apart(half, f, (row + lane) % 2), v, 6, 2, 0);
	}
}

static void puff(int x, int y, int f) {
	if (f >= 0 && f < 16) sprite_draw_frame(sprite_get(SPR_HIT, BN6_FX_SMOKE), 1, f / 2, x, y, false, 0, 0);
}

static void broken(Sprite *s, int x, int y, int f, int odd) {
	for (int half = 0; half < 2; ++half)
		if (leap(half, f) >= 0 && (f < 14 || f % 2))
			sprite_draw_frame(s, 1, 0, x + apart(half, f, odd), y - leap(half, f), half != odd, 0, FX_NO_SHADOW);
}

static void rocks(const GutsQuake *g, int x, int y, int row, int time) {
	const XRom *bn4 = &XR[XROM_BN4_RED_SUN_US];
	Sprite *s = bn4->data ? sprite_get_rom(bn4->data, bn4->layout->sprite_lists, SPR_EFFECT, BN4_ROCK_SPRITE) : NULL;
	if (!s || !playing(g, time) || time < QUAKE_BAM) return;
	for (int lane = 0; lane < SIDE; ++lane) {
		if (!falls(g, row, lane)) continue;
		int t = due(g, row, lane, time), f = since(t, QUAKE_CRASH), loose = since(time, QUAKE_BAM);
		int u = x + middle(lane), v = y + floor_of(row), odd = (row + lane) % 2;
		if (g->struck && row == 1 && lane == g->target) broken(s, u, v - QUAKE_HELMET, g->struck, odd);
		else if (f >= 0) {
			puff(u, v - 4, f);
			broken(s, u, v, f, odd);
		} else sprite_draw_frame(s, 0, 0, u + (loose < 10 && loose / 2 % 2), v - guts_quake_height(t), false, 0, FX_NO_SHADOW);
	}
}

/* He holds the swing over his head from the call to the beat. */
static void gutsman(const GutsQuake *g, int x, int y, int time) {
	Sprite *s = cafe_gutsman();
	if (!s) return;
	int f = since(time, 0), bam = since(time, QUAKE_BAM);
	int pose = 0, frame = 0, u = x + HIS, dip = pulse(g) < 5;
	if (g->over) {
		pose = 5;
		frame = g->hits ? pulse(g) < 12 ? 0 : 1 : 3;
	} else if (g->struck > 4) {
		pose = 5;
		frame = g->struck < 8 ? 1 : g->struck < 10 ? 2 : 3;
	} else if (playing(g, time) && bam < 20) {
		pose = BN4_GUTS_SWING;
		frame = f < 2 ? 0 : f < 4 ? 1 : bam < -3 ? 2 : bam < 0 ? 3 : bam < 3 ? 4 : bam < 6 ? 5 : 6;
		dip = 0;
		if (frame == 2) u += f / 2 % 2;
	}
	sprite_draw_frame(s, pose, frame, u, y + FEET + dip, true, 0, 0);
	if (playing(g, time)) puff(x + HAMMER, y + FEET + 2, bam);
}

static void megaman(const GutsQuake *g, int x, int y, int time) {
	int u = x + middle(g->lane), v = y + FEET, f = since(time, g->tapped);
	if (g->over && !g->hits) cafe_mega_cheer(u, v, g->over, false);
	else if (g->over) cafe_mega(u, v, 0, 0, false);
	else if (g->judge == QUAKE_DODGE && f < 6) {
		cafe_mega(f < 3 ? x + middle(g->target) : u, v, 4, f / 2, false);
	} else if (g->struck) {
		if (g->struck < 12 || g->struck % 4 > 1) cafe_mega(u, v, 1, g->struck / 3, false);
		if (g->struck < 8) sprite_draw_frame(sprite_get(SPR_HIT, BN6_FX_SPARKLE), 1, g->struck / 2, u + 4, v - QUAKE_HELMET, false, 0, 0);
	} else {
		/* Off the beat he only gets as far as leaning into it. */
		if (g->judge > QUAKE_DODGE && f < 8) u += g->way * (f < 4 ? f : 8 - f) * 2;
		cafe_mega(u, v + (pulse(g) < 5), 0, 0, false);
	}
}

/* White corners, outlined to stand out on either colour */
static void corners(int x, int y, int w, int h) {
	for (int pass = 1; pass >= 0; --pass)
		for (int i = 0; i < 4; ++i) {
			int u = i % 2 ? x + w - 8 : x, v = i / 2 ? y + h - 2 : y;
			int side = i % 2 ? x + w - 2 : x, top = i / 2 ? y + h - 8 : y;
			SDL_Color c = pass ? LOOK_EXIT : LOOK_PAGE;
			fill_rect(u - pass, v - pass, 8 + 2 * pass, 2 + 2 * pass, c);
			fill_rect(side - pass, top - pass, 2 + 2 * pass, 8 + 2 * pass, c);
		}
}

/* "D-pad left" is wider than a panel, so show the pad with that arm lit. */
enum { DPAD = 13 };
static void dpad(int x, int y, bool right, bool lit) {
	SDL_Rect rim[] = { { x, y + 3, DPAD, 7 }, { x + 3, y, 7, DPAD } };
	SDL_Rect face[] = { { x + 1, y + 4, DPAD - 2, 5 }, { x + 4, y + 1, 5, DPAD - 2 } };
	fill_rects(rim, 2, LOOK_NAVY_LO);
	fill_rects(face, 2, LOOK_PAGE);
	fill_rect(right ? x + 8 : x + 1, y + 4, 4, 5, lit ? LOOK_ORANGE : LOOK_NAVY);
}

/* The bound key on the panel in front, its arrow pointing the way. Another
 * long name goes without the arrow. */
static void prompt(int x, int y, bool right, bool lit, int nudge) {
	uint32_t button = right ? BTN_RIGHT : BTN_LEFT;
	int device;
	bool pad = touch_shown() || !strncmp(controls_binding(button, &device), "D-pad", 5);
	int w = pad ? DPAD : control_key_width(button), both = w + LOOK_ARROW_W + 1;
	if (both > WIDE) {
		int u = x + (WIDE - w) / 2, most = 6 * WIDE - 1 - w;
		control_key(u < 1 ? 1 : u > most ? most : u, y, button, lit);
		return;
	}
	x += (WIDE - both) / 2;
	int key = right ? x : x + both - w;
	if (pad) dpad(key, y, right, lit);
	else control_key(key, y, button, lit);
	look_arrow(right ? x + w + 1 + nudge : x - nudge, y + 2, right);
}

/* The corners close in on the panel and meet on the beat. */
static void landing(const GutsQuake *g, int x, int y, int time) {
	if (!playing(g, time) || g->judge) return;
	int u = x + WIDE * g->safe, gap = time < QUAKE_STEP ? (QUAKE_STEP - time) * 10 / QUAKE_STEP : 0;
	corners(u + 1 - gap, y + TOP + DEEP - gap, WIDE - 2 + 2 * gap, DEEP + 2 * gap);
	prompt(u, y + floor_of(2) - 10, g->safe > g->target, time >= QUAKE_STEP - QUAKE_GRACE,
		pulse(g) < 8 ? 2 - pulse(g) / 4 : 0);
}

/* A lamp a blow, ticked when he was out from under it and crossed when not */
static void lamps(const GutsQuake *g, int x, int y, int time) {
	for (int i = 0; i < QUAKE_BLOWS; ++i) {
		int u = x + 150 + 18 * i;
		bool past = g->over || i < g->blow || (i == g->blow && playing(g, time) && time >= QUAKE_CRASH);
		bool hit = g->hits & (1u << i), live = g->on && !past && i == g->blow;
		SDL_Color c = !past ? live ? LOOK_ORANGE : LOOK_NAVY_LO : hit ? rgba(201, 49, 56, 255) :
			g->sharp & (1u << i) ? LOOK_GOLD : LOOK_GREEN;
		fill_rect(u, y + 5, 14, 10, LOOK_EXIT);
		fill_rect(u + 1, y + 4, 12, 12, LOOK_EXIT);
		fill_rect(u + 1, y + 5, 12, 10, LOOK_PAGE);
		fill_rect(u + 2, y + 6, 10, 8, c);
		if (past) pixfont_draw(u + 7, y + 6, hit ? "x" : PIXFONT_CHECK, hit ? LOOK_PAGE : LOOK_EXIT, rgba(0, 0, 0, 0), PIXFONT_CENTER, 1);
	}
}

/* The bar's four beats. The one that sounds is lit, the player's in gold. */
static void beats(const GutsQuake *g, int x, int y, int time) {
	static const char *const call[] = { "GUTS!", "BAM!", "STEP!", "CRASH!" };
	if (g->over) return;
	int beat = time >= 0 || !g->on ? (time + 99 * QUAKE_BAR) % QUAKE_BAR / QUAKE_BEAT : -1;
	for (int i = 0; i < 4; ++i) {
		int u = x + 26 + 48 * i;
		bool now = i == beat, his = i != 2;
		look_tag(u, y + 147 - now, 44, 12, "", now ? his ? LOOK_ORANGE : LOOK_GOLD : LOOK_NAVY_LO);
		look_caps(u + 22 - look_caps_width(call[i]) / 2, y + 151 - now, call[i],
			now ? LOOK_NAVY_LO : his ? LOOK_PAGE : LOOK_PANEL_GOLD, rgba(0, 0, 0, 0));
	}
}

static void words(const GutsQuake *g, int x, int y, int time) {
	static const char *const verdict[] = { "", "NICE!", "EARLY!", "WRONG WAY!", "TOO LATE!" };
	int bob = pulse(g) < 6 ? 2 - pulse(g) / 3 : 0;
	if (g->over) cafe_title(x + 120, y + 30, !g->hits ? "CLEAN!" : g->hits & (g->hits - 1) ? "OUCH!" : "SO CLOSE!");
	else if (!g->on) {
		cafe_title(x + 60, y + 8, "Guts Quake");
		cafe_action(x + 60, y + 36, "START");
	} else if (time < QUAKE_STEP) {
		int u = time < 0 ? 120 : 186;
		cafe_title(x + u, y + 30 - bob, time < -QUAKE_BEAT ? "READY..." : time < 0 ? "GO!" : time < QUAKE_BAM ? "GUTS!" : "BAM!!");
	}
	int f = since(time, g->tapped);
	if (g->over || !g->judge || f >= 30) return;
	/* Rocks fall through the air above a miss, never on the panel in front. */
	const char *said = g->sharp & (1u << g->blow) ? "PERFECT!" : verdict[g->judge];
	int half = look_caps_width(said) / 2 + 3, u = middle(g->lane), v = g->judge == QUAKE_DODGE ? FEET - 48 : FEET + DEEP;
	cafe_caption(x + (u < half ? half : u), y + v - (f < 8 ? f : 8), said, g->judge == QUAKE_DODGE);
}

void guts_quake_draw(int x, int y) {
	const GutsQuake *g = guts_quake_view();
	int time = guts_quake_time(), ground = y + shake(g, time);
	stage(g, x, ground, time);
	landing(g, x, ground, time);
	shadows(g, x, ground, time);
	for (int row = 0; row < SIDE; ++row) {
		if (row == 1) {
			gutsman(g, x, ground, time);
			megaman(g, x, ground, time);
		}
		rocks(g, x, ground, row, time);
	}
	lamps(g, x, y, time);
	beats(g, x, y, time);
	words(g, x, y, time);
}
