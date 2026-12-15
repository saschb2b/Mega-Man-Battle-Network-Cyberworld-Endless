/* BN5's Nebula Grey. The map NPC is his flame. His battle sprite has
 * six independent parts, too many for a single NPC (docs/rom/navis.md).
 * Raise them together from the flame, on the same pivot as in battle. */
#include "boss_grey.h"

#include "bn5_nebula.h"
#include "boss_stage.h"
#include "flags.h"
#include "gfx.h"
#include "guardian_objs.h"
#include "platform.h"
#include "rom.h"

enum { POOL, FAR_ARM, BODY, HEAD, NEAR_ARM, SOUL, PARTS };

static const int idle[PARTS] = {
	BN5_GREY_POOL, BN5_GREY_FAR_ARM, BN5_GREY_BODY, BN5_GREY_HEAD, BN5_GREY_NEAR_ARM, BN5_GREY_SOUL,
};

static struct {
	Anim part[PARTS];
	int age, height;
} N;

static void start(void) {
	const XRom *x = &XR[XROM_BN5_COLONEL_US];
	Sprite *s = x->data ? sprite_get_rom(x->data, x->layout->sprite_lists, SPR_NAVI, BN5_GREY_SPRITE) : NULL;
	if (sprite_anim_count(s) <= BN5_GREY_POOL) s = NULL;   /* the flame alone */
	for (int i = 0; i < PARTS; ++i) anim_play(&N.part[i], s, idle[i]);
}

/* The four parts of the body have matching groups of three animations.
 * Wind up once on rising and strike out. The pool and soul play on. */
static void pose(int offset) {
	for (int i = FAR_ARM; i <= NEAR_ARM; ++i)
		anim_play(&N.part[i], N.part[i].spr, idle[i] + offset);
}

static int lift(int t, int span) {
	if (t <= 0) return 0;
	if (t >= span) return 256;
	int left = (span - t) * 256 / span;
	return 256 - left * left / 256;
}

void boss_grey_frame(int phase, int t) {
	if (phase == ARENA_SEAL && !flag_get(LAYER_BOSS_APPEAR_FLAG)) return;
	if (phase != ARENA_SEAL && phase != ARENA_TITLE && phase != ARENA_AFTER && phase != ARENA_FALL) {
		N.age = N.height = 0;
		return;
	}
	if (!N.age) start();
	int age = N.age++;
	if (!N.part[BODY].spr) return;
	for (int i = 0; i < PARTS; ++i) anim_update(&N.part[i]);
	N.height = 256;
	if (phase == ARENA_SEAL) {
		N.height = lift(age - GREY_RISE, GREY_WIND - GREY_RISE);
		if (age == GREY_WIND) pose(1);
		if (N.part[BODY].done) pose(N.part[BODY].anim == BN5_GREY_BODY + 1 ? 2 : 0);
	} else if (phase == ARENA_AFTER) {
		N.height = lift(t - 16, 10);   /* BN6 fades the field back from black */
	} else if (phase == ARENA_FALL) {
		if (!t) pose(1);
		N.height = lift(GREY_LEAVE - t, GREY_LEAVE - GREY_RECOIL);
	}
}

bool boss_grey_visible(void) { return N.height > 0; }

/* Clip the rising figure at the lip of the pool. BN6's chat has the
 * picture below it to itself. His soul hangs a panel in front of him. */
void boss_grey_draw(SDL_Point p, bool left, int top, int bottom) {
	if (!boss_grey_visible() || p.y + 35 <= P.core_y + top) return;
	int alpha = gfx_obj_alpha;
	gfx_clip(&(SDL_Rect){ P.core_x, P.core_y + top, CORE_W, bottom - top });
	if (N.height < 128) gfx_obj_alpha = alpha * N.height / 128;
	anim_draw(&N.part[POOL], p.x, p.y, left, SPRITE_PAL_GROUP, 0);
	int lip = p.y - P.core_y + 24;
	if (lip < bottom && lip > top) gfx_clip(&(SDL_Rect){ P.core_x, P.core_y + top, CORE_W, lip - top });
	gfx_obj_alpha = alpha * N.height / 256;
	int y = p.y + (256 - N.height) * 90 / 256;
	for (int i = FAR_ARM; i <= NEAR_ARM; ++i)
		anim_draw(&N.part[i], p.x, y, left, SPRITE_PAL_GROUP, 0);
	anim_draw(&N.part[SOUL], p.x + (left ? -36 : 36), y, left, SPRITE_PAL_GROUP, 0);
	gfx_obj_alpha = alpha;
	gfx_clip(NULL);
}
