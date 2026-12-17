/* A call being rewritten. Two tracks of chip contacts turn edge-on,
 * pass in front of the old form and fan out as its new colours wake.
 * All movement, including the debris, follows a local clock. */
#include "den.h"

#include <math.h>
#include <stdlib.h>
#include "audio.h"
#include "bn6_expression.h"
#include "bn6_families.h"
#include "controls_prompt.h"
#include "data.h"
#include "emu.h"
#include "pet_look.h"
#include "text.h"

enum { REWRITE = 119, RELEASE = 170, LAND = 209, HELD = 245 };
#define TURN 6.2831853f

/* Let the new form finish the reveal in its own voice. Both motions
 * end at the same landing cue as the nameplate. */
static void arrival(int t) {
	int pose = -1;
	if (den.ai == 1) {
		if (t == LAND - BN6_MET_IMPACT) pose = BN6_MET_SWING;
		else if (den.pet.anim && den.pet.done) pose = 0;
	} else if (den.ai == 23) {
		if (t == RELEASE - 16) pose = BN6_GUN_AIM;
		if (t == RELEASE) pose = BN6_GUN_BURST;
		if (t == LAND - 8) pose = BN6_GUN_REST;
		if (t == LAND) pose = 0;
	}
	if (pose >= 0) anim_play(&den.pet, den.pet.spr, pose);
}

void den_evolve_keys(uint32_t now) {
	if (den.scene == HELD) {
		den.shine = (den.shine + 1) % 240;
		if (now & (KEY_A | KEY_B | KEY_START)) {
			den.page = DEN_CARD;
			den.action = DEN_STORY;
			audio_sfx(SFX_SELECT);
		}
		return;
	}
	if ((now & KEY_START) && den.scene >= 12) {
		den.scene = HELD;
		anim_play(&den.pet, den.pet.spr, 0);
		audio_sfx(SFX_GOT);
		return;
	}
	arrival(++den.scene);
	switch (den.scene) {
	case 34: audio_sfx(SFX_MATERIALIZE); break;
	case 78: audio_sfx(SFX_CHARGED); break;
	case REWRITE: audio_sfx(SFX_WARP); break;
	case RELEASE: audio_sfx(SFX_SHOCKWAVE); break;
	case LAND: audio_sfx(SFX_GOT); break;
	}
}

static int ramp(int t, int start, int end, int height) {
	if (t <= start) return 0;
	if (t >= end) return height;
	float u = (float)(t - start) / (end - start);
	return (int)(height * u * u * (3 - 2 * u));
}

static int pulse(int t, int start, int peak, int end, int height) {
	return ramp(t, start, peak, height) - ramp(t, peak, end, height);
}

static void sky(int x, int y, int t) {
	int surge = pulse(t, 48, REWRITE, LAND, 72) + pulse(t, RELEASE, RELEASE + 9, LAND, 40);
	bool rare = den.goal >= PET_RARE;
	for (int k = 0; k < 40; ++k) {
		int d = 35 - abs(k - 25);
		fill_rect(x, y + 4 * k, 240, 4, rgba(6 + surge + (rare ? d : 0), 9 + d * 2 + surge,
			55 + d * 3 + surge, 255));
	}
#if defined(__3DS__) || defined(__PSP__)
	const int s_n = 32, d_n = 24;
#else
	const int s_n = 64, d_n = 48;
#endif
	SDL_Rect streak[64];
	for (int i = 0; i < s_n; ++i) {
		int u = (i * 73 + i * i * 7) % 239;
		int v = (9999 + 173 * i - t * (i % 3 + 1)) % 201;
		streak[i] = (SDL_Rect){ x + u, y + v - 38, i % 3 + 1, 4 + i % 27 };
	}
	fill_rects(streak, s_n, rgba(97, 227, 255, 24 + surge));
	for (int i = 0; i < d_n; ++i) {
		int u = (i * 37 + i * i * 3) % 237;
		int v = (8000 + 51 * i - t * (1 + i % 4) / 3) % 160;
		int k = (t + 13 * i) / 14 % 3 + 1;
		streak[i] = (SDL_Rect){ x + u, y + v, k, k };
	}
	fill_rects(streak, d_n, rgba(158, 241, 255, 130));
}

/* The luminous ring is drawn in two banks to keep the curve smooth
 * on a 240-wide canvas. Exploit symmetry and reuse edge across i. */
static void ring(int x, int y, int w, int h, int thick, SDL_Color c) {
	SDL_Rect marks[360];
	int n = 0, span = w > 179 ? 179 : w;
	float inv_w2 = 1.0f / (float)(w * w);
	int v = h;
	for (int i = 0; i <= span; ++i) {
		int j = i + 1;
		int edge = j >= w ? 0 : (int)(h * sqrtf(1.0f - (float)(j * j) * inv_w2));
		int b = v - edge + thick;
		if (n > 356) { fill_rects(marks, n, c); n = 0; }
		marks[n++] = (SDL_Rect){ x + i, y + edge, 1, b };
		marks[n++] = (SDL_Rect){ x + i, y - v, 1, b };
		if (i > 0) {
			marks[n++] = (SDL_Rect){ x - i, y + edge, 1, b };
			marks[n++] = (SDL_Rect){ x - i, y - v, 1, b };
		}
		v = edge;
	}
	fill_rects(marks, n, c);
}

static void pedestal(int x, int y, int t) {
	int r = 62 + pulse(t, 25, 115, LAND, 29);
#if defined(__3DS__) || defined(__PSP__)
	fill_rect(x - 44, y - 10, 88, 21, rgba(24, 155, 248, 95));
	fill_rect(x - 64, y - 6, 128, 13, rgba(24, 155, 248, 95));
#else
	for (int i = 0; i < 7; ++i) {
		int w = 44 + i * 5;
		fill_rect(x - w, y - 10 + i, w * 2, 21 - 2 * i, rgba(24, 155, 248, 42));
	}
#endif
	ring(x, y + 4, r + 5, 13, 3, rgba(18, 176, 239, 160));
	ring(x, y, r, 12, 2, LOOK_EDGE_HI);
	ring(x, y, r - 9, 9, 1, WHITE);
	SDL_Rect dots[16];
	for (int i = 0; i < 16; ++i) {
		float a = TURN * (i / 16.0f + t / 240.0f);
		dots[i] = (SDL_Rect){ x + (int)(cosf(a) * (r + 9)) - 3, y + (int)(sinf(a) * 15), 6, 2 };
	}
	fill_rects(dots, 16, LOOK_GOLD);
}

typedef struct { int u, v; } Point;
typedef struct { SDL_Rect span[128]; int n; } Strips;

static void flush(Strips *s, SDL_Color c) {
	fill_rects(s->span, s->n, c);
	s->n = 0;
}

/* Scan a tilted, four-cornered contact into one strip per scanline. */
static void tile(Strips *s, const Point p[4], SDL_Color color) {
	int lo = p[0].v, hi = lo;
	for (int k = 1; k < 4; ++k) {
		if (lo > p[k].v) lo = p[k].v;
		if (hi < p[k].v) hi = p[k].v;
	}
	for (int v = lo; v < hi; ++v) {
		int l = 32000, r = -32000;
		for (int k = 0; k < 4; ++k) {
			Point a = p[k], b = p[(k + 1) % 4];
			if ((a.v > v) == (b.v > v)) continue;
			int u = a.u + (v - a.v) * (b.u - a.u) / (b.v - a.v);
			if (l > u) l = u;
			if (r < u) r = u;
		}
		if (l <= r) s->span[s->n++] = (SDL_Rect){ l, v, r - l + 1, 1 };
		if (s->n == 128) flush(s, color);
	}
}

static void ribbon(int x, int y, int t, int side, bool front) {
	if (t < 16 || t >= RELEASE + 36) return;
	int k = t < RELEASE ? t : RELEASE;
	int burst = t - k;
	float roll = side * (0.017f * k + 0.00013f * k * k + 0.3f);
	float cs = cosf(roll), sn = sinf(roll);
	float radius = 73 + pulse(k, 24, 124, RELEASE, 33) - ramp(k, 130, RELEASE, 13);
	Strips band = { .n = 0 }, edge = { .n = 0 };
	SDL_Color base = front ? LOOK_EDGE : rgba(7, 85, 188, 255);
	SDL_Color light = front ? WHITE : rgba(69, 189, 255, 255);
	int count = ramp(k, 16, 63, 64);
	float vscale = 26.0f + 12.0f * cosf(k * 0.052f);
	float wbase = (1.0f - burst / 36.0f) * (front ? 6.4f : 4.4f);
#if defined(__3DS__) || defined(__PSP__)
	const int rstep = 2;
#else
	const int rstep = 1;
#endif
	for (int i = 0; i < count; i += rstep) {
		float a = (i + side * k * 0.41f) * TURN / 64;
		float z = sinf(a);
		if ((z > 0) != front) continue;
		float ca = cosf(a);
		float u = ca * radius;
		float v = z * vscale;
		float fly = 1 + burst * (0.019f + 0.011f * (i % 7));
		float cx = x + (u * cs - v * sn) * fly;
		float cy = y + (u * sn + v * cs) * fly + burst * (i % 5 - 2);
		float angle = roll + burst * (0.23f + i % 3 * 0.1f);
		float dx = wbase * cosf(angle), dy = wbase * sinf(angle);
		float tx = -z * radius * 0.042f, ty = ca * 1.1f;
		float du = tx * cs - ty * sn, dv = tx * sn + ty * cs;
		Point p[4];
		for (int j = 0; j < 4; ++j) {
			int m = j == 0 || j == 3 ? -1 : 1, n = j < 2 ? -1 : 1;
			p[j] = (Point){ (int)(cx + m * du - n * dy), (int)(cy + m * dv + n * dx) };
		}
		tile(&edge, p, base);
		for (int j = 2; j < 4; ++j) { p[j].u += (int)(dy * 0.47f); p[j].v -= (int)(dx * 0.47f); }
		tile(&band, p, light);
	}
	flush(&edge, base);
	flush(&band, light);
}

static void scatter(int x, int y, int t) {
	if (t < RELEASE) return;
	static float sc_cos[96], sc_sin[96];
	static bool sc_ready;
	if (!sc_ready) {
		for (int i = 0; i < 96; ++i) { sc_cos[i] = cosf(i * 2.4f); sc_sin[i] = sinf(i * 2.4f); }
		sc_ready = true;
	}
	int age = t - RELEASE;
	SDL_Rect bits[96];
	if (age < 26) ring(x, y, 14 + age * 6, 12 + age * 5, 3, rgba(239, 255, 255, 240 - age * 9));
	if (age < 70) {
#if defined(__3DS__) || defined(__PSP__)
		const int b_n = 48;
#else
		const int b_n = 96;
#endif
		int drop = age * age / 45;
		for (int i = 0; i < b_n; ++i) {
			float r = 27 + age * (0.5f + i % 8 * 0.53f);
			int d = 1 + i % 3;
			bits[i] = (SDL_Rect){ x + (int)(r * sc_cos[i]), y + (int)(r * sc_sin[i]) + drop, d, d };
		}
		fill_rects(bits, b_n, rgba(255, 224, 52, 255 - 3 * age));
	}
	Sprite *star = sprite_get(SPR_HIT, BN6_FX_SPARKLE);
	int frames = sprite_frame_count(star, 8);
	for (int i = 0; i < 18; ++i) {
		int frame = ((age + i * 37) % 80) / 3;
		if (frame >= frames) continue;
		int d = 42 + i * 13 % 47;
		sprite_draw_frame(star, 8, frame, x + (int)(sc_cos[i] * d), y + (int)(sc_sin[i] * d * 0.66f), false, 0, 0);
	}
}

static void nameplate(int x, int y, int t) {
	if (t < LAND) return;
	char name[32], line[56];
	enemy_name(partner_id(den.ai, PET_V1), name, sizeof name);
	snprintf(line, sizeof line, "%s  %s", name, partner_rank(den.goal));
	int w = look_text_width(line) + 38;
	int u = x - w / 2;
	int v = y + 20 - ramp(t, LAND, LAND + 12, 20);
	look_pill(u, v, w);
	look_text(x, v + 1, line, LOOK_TEXT, LOOK_EDGE_LO, TEXT_CENTER);
	if (t >= HELD) control_key(u + w + 4, v + 2, BTN_A, false);
}

void den_evolve_draw(int x, int y) {
	int t = den.scene + den.shine;
	SDL_Rect field = { x, y, 240, 160 };
	gfx_clip(&field);
	sky(x, y, t);
	int cx = x + 120;
	int cy = y + 76 - ramp(t, 0, 56, 9) - pulse(t, 165, 184, LAND, 10)
		+ pulse(t, 195, LAND, 221, 5);
	int size = 51 + ramp(t, 0, 85, 24) + pulse(t, 66, 126, 181, 52);
	/* Leave room for the raised pick while keeping the feet on the ring. */
	if (den.ai == 1 && t >= 140 && t < HELD) {
		int wide = ramp(t, 140, RELEASE, 100) - ramp(t, LAND + 5, HELD, 100);
		size += (42 - size) * wide / 100;
		cy += (y + 89 - cy) * wide / 100;
	}
	pedestal(cx, y + 109, t);
	for (int i = -1; i <= 1; i += 2) ribbon(cx, cy, t, i, false);
	int form = t < REWRITE ? den.from : den.goal;
	int flash = ramp(t, 78, REWRITE - 4, 255);
	if (t >= REWRITE - 4) flash = 255 - ramp(t, REWRITE + 9, RELEASE, 255);
	den_pet_portrait(cx, cy, size, virus_palette(den.ai, form), 255);
	if (flash) den_pet_portrait(cx, cy, size, SPRITE_WHITE, flash);
	for (int i = -1; i <= 1; i += 2) ribbon(cx, cy, t, i, true);
	scatter(cx, cy, t);
	int glow = pulse(t, 104, 120, 139, 158);
	if (glow) fill_rect(x, y, 240, 160, rgba(185, 247, 255, glow));
	nameplate(cx, y + 132, t);
	if (t < 14) fill_rect(x, y, 240, 160, rgba(0, 15, 54, 255 - t * 18));
	gfx_clip(NULL);
}
