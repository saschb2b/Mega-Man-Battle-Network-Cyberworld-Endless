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

static void hammer(int x, int y, bool left, int t) {
	const XRom *z = &XR[XROM_BN4_RED_SUN_US];
	Sprite *s = z->data ? sprite_get_rom(z->data, z->layout->sprite_lists, SPR_NAVI, 2) : NULL;
	if (sprite_frame_count(s, 6) < 6) {
		cafe_actor(FACE_GUTS, left ? 5 : 3, 0, x, y, t >= 0 && t < 14 ? t * (14 - t) / 5 : 0);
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
	int wave = t - (HAMMER_HIT - 6);
	if (wave >= 0 && wave < 14) {
		Sprite *s = sprite_get(SPR_EFFECT, 8);
		int n = sprite_frame_count(s, 0);
		if (n) sprite_draw_frame(s, 0, wave % n, x + d * (30 + wave * 7), y, d < 0, 0, 0);
	}
	cafe_burst(x + 78 * d, y - 10, t - HAMMER_HIT, false);
	gfx_clip(NULL);
}

/* One heads for the entrance, then the passenger follows. */
static void head_up(const Patrol *p, int face, int u, int v, int t) {
	int steps = 42;
	if (t >= steps + 9) return;
	int d = t < 0 ? 0 : t > steps ? steps : t;
	int x = u + (p->exit_x - u) * d / steps;
	int y = v + (p->exit_y - v) * d / steps;
	int pose = p->sign < 0 ? 3 : 5;
	int rise = t > steps ? t - steps : 0;
	cafe_actor(face, pose + (t > 0 ? 8 : 0), p->tick, P.core_x + x, P.core_y + y, rise * rise);
}

static void line_up(const Patrol *p, int x, int y, bool chat) {
	int gap = p->x - p->px;
	int side = p->sign;
	int face = gap < 0 ? 3 : 5;
	int u = x + p->x, v = y + p->y;
	if (p->scene == WALK_HOME && p->age) {
		cafe_actor(FACE_GUTS, p->pose, p->tick, u, v, 0);
		return;
	}
	if (p->scene == LEAVING && p->age) {
		head_up(p, FACE_GUTS, p->x - side * 11, p->y + 3, p->age);
		head_up(p, FACE_NAVI, p->x + side * 12, p->y - 3, p->age - 24);
		return;
	}
	bool pair = p->scene != BEND && p->scene != WALK_HOME;
	if (pair) {
		u -= side * 11;
		v += 3;
	}
	if (abs(u - x - p->px) < 18 && abs(p->py - p->y) < 22) u = x + p->px + side * 18;
	int jump = p->scene == COUNTING && p->age < 16 ? p->age * (16 - p->age) / 8 : 0;
	if (pair) cafe_actor(FACE_NAVI, p->tick % 120 < 32 ? 4 : face, p->tick, u + side * 23, v - 6, jump);
	cafe_actor(FACE_GUTS, pair && !p->near && p->tick % 120 < 42 ? 8 - face : face, p->tick, u, v, 0);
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
