/* GutsMan steps onto the other middle column of the real
 * Surrounded field. The practice battle owns the animation clock. */
#include "patrol_crew.h"

#include <stdlib.h>
#include "bn6.h"
#include "cafe_game.h"
#include "director.h"
#include "gfx.h"
#include "pet_look.h"
#include "platform.h"
#include "rom.h"
#include "text.h"

static void pulse(int x, int y, int t);

/* Gregar alone has the Navi portrait and punch machine, as
 * in Guts Quake. Bring the fist down on the same beat. */
static void punch(int x, int y, bool left, int t) {
	int lift = t < 0 ? 0 : t < 18 ? t : t < 26 ? (26 - t) * 18 / 8 : 0;
	int strike = t < 18 ? 0 : t < 26 ? (t - 18) * 3 : 24;
	int bounce = t >= 26 && t < 32 ? (32 - t) / 2 : 0;
	look_box(x - 22, y - 86 + bounce, 44, 52, LOOK_NAVY);
	Anim face = { .spr = sprite_get(SPR_MUGSHOT, FACE_GUTS) };
	sprite_draw_scaled(&face, x, y - 60 + bounce, 1, !left, 255);
	Sprite *fist = sprite_get(SPR_ATTACK, 98);
	if (fist) sprite_draw_frame(fist, 0, 0, x + (left ? -1 : 1) * (strike + 4), y + 4 - lift / 2, left, 0, FX_HALF);
}

static void hammer(int x, int y, bool left, int t) {
	const XRom *z = &XR[XROM_BN4_RED_SUN_US];
	Sprite *s = z->data ? sprite_get_rom(z->data, z->layout->sprite_lists, SPR_NAVI, 2) : NULL;
	if (sprite_frame_count(s, 6) < 6) {
		punch(x, y, left, t);
		return;
	}
	bool swing = t >= 0 && t < 35;
	int frame = t < 6 ? 0 : t < 12 ? 1 : t < 16 ? 2 : t < 20 ? 3 : t < 26 ? 4 : 5;
	sprite_draw_frame(s, swing ? 6 : 0, swing ? frame : 0, x, y, left, 0, 0);
}

void patrol_hammer_draw(const Patrol *p) {
	int t = p->swing, d = p->side ? 1 : -1;
	int x = P.core_x + 120 + 20 * d, y = P.core_y + 110;
	SDL_Rect clip = { P.core_x, P.core_y, 240, 160 };
	gfx_clip(&clip);
	int fly = t < 9 ? 9 - t : t > 44 ? t - 44 : 0;
	hammer(x, y - fly * fly, d < 0, t - 5);
	pulse(x, y - 18, t - 6);
	int wave = t - (HAMMER_HIT - 6);
	if (wave >= 0 && wave < 14) {
		Sprite *s = sprite_get(SPR_EFFECT, 8);
		int n = sprite_frame_count(s, 0);
		if (n) sprite_draw_frame(s, 0, wave % n, x + d * (30 + wave * 7), y, d < 0, 0, 0);
	}
	cafe_burst(x + 78 * d, y - 10, t - HAMMER_HIT, false);
	gfx_clip(NULL);
}

/* A short amber link. The eight directional jack-out animations are
 * present even though GutsMan's walking slots hold one pose apiece. */
static void glint(int x, int y, int r) {
	fill_rect(x - r, y - 1, r * 2 + 1, 3, rgba(252, 121, 24, 235));
	fill_rect(x - 1, y - r, 3, r * 2 + 1, rgba(255, 202, 44, 250));
	fill_rect(x - r + 1, y, r * 2 - 1, 1, WHITE);
	fill_rect(x, y - r + 1, 1, r * 2 - 1, WHITE);
}

/* The same little burst opens from the centre or closes onto it.
 * The white core stays one pixel wide at native scale. */
static void pulse(int x, int y, int t) {
	static const int dx[] = { 0, 3, 4, 3, 0, -3, -4, -3 };
	static const int dy[] = { -4, -3, 0, 3, 4, 3, 0, -3 };
	if (t < 0 || t > 11) return;
	for (int i = 0; i < 8; ++i) {
		int u = x + dx[i] * (t + 1) / 2, v = y + dy[i] * (t + 1) / 2;
		fill_rect(u - 1, v - 1, 3, 3, rgba(255, 171, 33, 248 - t * 19));
		fill_rect(u, v, 1, 1, WHITE);
	}
	if (t < 7) glint(x, y, 7 - t);
}

/* Gregar's standing poses start at zero, jack-in at 25 and
 * jack-out at 33. At the end of the flash only the beam remains. */
static void beam(int who, int pose, int x, int y, int t, bool arriving) {
	if (t < 0) { cafe_actor(who, pose, 0, x, y, 0); return; }
	if (t > 19) return;
	Sprite *body = sprite_get(SPR_NPC, who);
	if (t < 9 && body) {
		int anim = pose + (arriving ? 25 : 33);
		int frame = t < 4 ? 0 : 1;
		if (arriving) frame = 2 - frame;
		if (sprite_frame_count(body, anim) <= frame) { anim = pose; frame = 0; }
		sprite_draw_frame(body, anim, frame, x, y, false, t >= 5 ? SPRITE_WHITE : 0, FX_NO_SHADOW);
	}
	int r = t < 8 ? t + 1 : (20 - t) / 2;
	if (r) {
		fill_rect(x - r, y - 30 + t, 2 * r + 1, 34 - t, rgba(255, 168, 32, 113));
		fill_rect(x - r / 2, y - 34 + t, 2 * (r / 2) + 1, 36 - t, rgba(255, 242, 122, 200));
		fill_rect(x, y - 37 + t, 1, 39 - t, WHITE);
	}
	pulse(x, y - 14, t - 5);
}

static void link_arc(int from_x, int from_y, int to_x, int to_y, int t) {
	for (int i = 5; i >= 0; --i) {
		int k = t - i * 2;
		if (k < 0 || k > 18) continue;
		int x = from_x + (to_x - from_x) * k / 18;
		int y = from_y + (to_y - from_y) * k / 18 - k * (18 - k) / 4;
		if (!i) glint(x, y, 5);
		else {
			int r = 1 + (5 - i) / 2;
			fill_rect(x - r, y - r, r * 2, r * 2, rgba(255, 125 + 19 * (5 - i), 23, 255 - i * 29));
			fill_rect(x, y, 1, 1, WHITE);
		}
	}
	pulse(to_x, to_y, t - 18);
}

static void line_up(const Patrol *p, int x, int y, bool chat) {
	int gap = p->x - p->px;
	int side = p->sign;
	int face = gap < 0 ? 3 : 5;
	bool pair = p->scene != BEND && p->scene != JOINING;
	int u = x + p->x - (pair ? side * 11 : 0), v = y + p->y + (pair ? 3 : 0);
	if (abs(u - x - p->px) < 18 && abs(p->py - p->y) < 22) u = x + p->px + side * 18;
	if (p->scene == LEAVING && p->age) {
		beam(FACE_NAVI, face, u + side * 23, v - 6, p->age - 1, false);
		beam(FACE_GUTS, 8 - face, u, v, p->age - 25, false);
		return;
	}
	int jump = p->scene == COUNTING && p->age < 16 ? p->age * (16 - p->age) / 8 : 0;
	if (pair) cafe_actor(FACE_NAVI, p->tick % 120 < 32 ? 4 : face, p->tick, u + side * 23, v - 6, jump);
	int mx = x + p->px, my = y + p->py - 17;
	if (p->scene == ARRIVING) {
		link_arc(mx, my, u, v - 14, p->age - 2);
		beam(FACE_GUTS, face, u, v, 32 - p->age, true);
	} else if (p->scene == LINKING || (p->scene == JOINING && p->age)) {
		beam(FACE_GUTS, face, u, v, p->age, false);
		link_arc(u, v - 14, mx, my, p->age - 7);
	} else cafe_actor(FACE_GUTS, pair && !p->near && p->tick % 120 < 42 ? 8 - face : face, p->tick, u, v, 0);
	if (!chat && p->near) cafe_key(u, v - 42, true);
}

void patrol_crew_draw(const Patrol *p) {
	int cover = director_cover();
	bool chat = cover == COVER_CHAT;
	if (cover != COVER_NONE && !chat) return;
	int x = P.core_x, y = P.core_y;
	SDL_Rect clip = { x, y, 240, chat ? 99 : 160 };
	gfx_clip(&clip);
	if (p->x > -52 && p->x < 292 && p->y >= 0 && p->y < 202)
		line_up(p, x, y, chat);
	gfx_clip(NULL);
}
