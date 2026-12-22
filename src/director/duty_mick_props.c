/* What stands in the corner, BN6's own map objects, and what the twelve
 * have with them (duty_mick_draw.h). */
#include "duty_mick_draw.h"

#include "cafe_game.h"
#include "gfx.h"
#include "pet_look.h"

/* BN6's objects (sprite list 7) that are about as big as a Navi */
static const struct { uint8_t sprite, top; int8_t down; } things[MICK_SPOTS] = {
	{ 0x0C, 41, 0 },    /* a steel crate */
	{ 0x1B, 25, 0 },    /* a blue chest */
	{ 0x3D, 32, 0 },    /* a capsule */
	{ 0x2B, 38, -4 },   /* a cup that says WELCOME */
	{ 0x5C, 44, 0 },    /* a terminal */
	{ 0x7F, 37, 0 },    /* a teddy bear */
	{ 0x80, 27, 0 },    /* a rubber duck */
	{ 0x7E, 38, 0 },    /* a shogi piece */
	{ 0x75, 32, 0 },    /* a little robot */
};

int mick_thing_top(int thing) { return things[thing].top - things[thing].down; }

void mick_thing(int thing, int x, int y, int tick) {
	Sprite *s = sprite_get(SPR_OBJECT, things[thing].sprite);
	int n = s ? sprite_frame_count(s, 0) : 0;
	if (n) sprite_draw_frame(s, 0, tick / 12 % n, x, y + things[thing].down, false, 0, 0);
}

void mick_words_draw(const MickRoom *m, int x, int y) {
	const char *s = mick_line(m);
	if (!s) return;
	if (m->who < 0) { cafe_caption(x + 120, y + 6, s, true); return; }
	const MickShy *t = &m->shy[m->who];
	int u = t->x / MICK_PX, half = look_caps_width(s) / 2 + 3;
	u = u < half ? half : u > 240 - half ? 240 - half : u;
	cafe_caption(x + u, y + t->y / MICK_PX - 46, s, false);
}
