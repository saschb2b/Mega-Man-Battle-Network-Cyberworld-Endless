/* GroundMan, the legends and Gregar on the field. Their battle bodies have independent
 * moving parts, too many for a single NPC. The actor plays at the
 * panel's projected position with the game's own frame delays.
 * See docs/rom/graphics.md, docs/rom/bn4.md and docs/rom/navis.md. */
#include "boss_actor.h"

#include "bn4_navis.h"
#include "bn5_bass.h"
#include "bn5_nebula.h"
#include "bn6_navis.h"
#include "boss_stage.h"
#include "flags.h"
#include "gfx.h"
#include "guardian_objs.h"
#include "guardians.h"
#include "platform.h"
#include "rom.h"
#include "voxel_ours.h"
#include "xnavi_bn4_art.h"
#include "xnavi_install.h"

enum { POOL, FAR_ARM, BODY, HEAD, NEAR_ARM, SOUL, PARTS };

static const int idle[PARTS] = {
	BN5_GREY_POOL, BN5_GREY_FAR_ARM, BN5_GREY_BODY, BN5_GREY_HEAD, BN5_GREY_NEAR_ARM, BN5_GREY_SOUL,
};

static struct {
	Anim part[PARTS];
	Sprite *sprite;
	int navi, count, age, height, dy, palette;
} N;

static void beast_pose(int pose) {
	for (int i = 0; i < BN6_GREGAR_PARTS; ++i)
		anim_play(&N.part[i], N.sprite, i * BN6_GREGAR_STRIDE + pose);
}

static Sprite *older(int game, int index) {
	const XRom *x = &XR[game];
	return x->data ? sprite_get_rom(x->data, x->layout->sprite_lists, SPR_NAVI, index) : NULL;
}

/* Prepare before the beam so its script knows whether to use the map
 * actor. Grey keeps his flame even under the full body. */
static void prepare(int navi, int version) {
	N.navi = navi;
	N.palette = SPRITE_PAL_GROUP;
	/* Read the battle's own palette by record. Duo SP turns gold
	 * and Bass SP and XX have record versions 3 and 1. */
	if (guardian_bn4(navi)) N.palette += xnavi_palette(xnavi_bn4_seat(navi - GUARDIAN_BN4_FIRST), version);
	if (navi == GUARDIAN_GROUNDMAN) {
		N.sprite = sprite_get(SPR_BATTLE, BN6_GROUNDMAN_BODY);
		N.count = 2;
		anim_play(&N.part[0], sprite_get(SPR_EFFECT, BN6_GROUNDMAN_TREADS), 0);
		anim_play(&N.part[1], N.sprite, 0);
	} else if (navi == SUPER_CYBEAST) {
		N.sprite = sprite_get(SPR_BATTLE, BN6_GREGAR_SPRITE);
		N.count = BN6_GREGAR_PARTS;
		beast_pose(0);
	} else if (navi == GUARDIAN_BN4_DUO) {
		N.sprite = older(XROM_BN4_RED_SUN_US, BN4_DUO_SPRITE);
		N.count = 2;
		anim_play(&N.part[0], N.sprite, BN4_DUO_BODY);
		anim_play(&N.part[1], N.sprite, BN4_DUO_HANDS);
	} else if (navi == GUARDIAN_BN4_BASS || guardian_bn5_bass(navi)) {
		bool four = navi == GUARDIAN_BN4_BASS;
		N.sprite = four ? older(XROM_BN4_RED_SUN_US, BN4_BASS_SPRITE) : older(XROM_BN5_DS_US, BN5_BASS_SPRITE);
		N.count = 2;
		anim_play(&N.part[0], N.sprite, 0);
		anim_play(&N.part[1], N.sprite, four ? BN4_BASS_CAPE : BN5_BASS_CAPE);
	} else {
		N.sprite = older(XROM_BN5_DS_US, BN5_GREY_SPRITE);
		N.count = PARTS;
		for (int i = 0; i < PARTS; ++i) anim_play(&N.part[i], N.sprite, idle[i]);
	}
	for (int i = 0; i < N.count; ++i)
		if (sprite_anim_count(N.part[i].spr) <= N.part[i].anim) N.sprite = NULL;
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

static void grey(int phase, int t, int age) {
	if (phase == ARENA_SEAL) {
		N.height = lift(age - GREY_RISE, GREY_WIND - GREY_RISE);
		if (age == GREY_WIND) pose(1);
		if (N.part[BODY].done) pose(N.part[BODY].anim == BN5_GREY_BODY + 1 ? 2 : 0);
	} else if (phase == ARENA_AFTER) {
		N.height = lift(t - 16, 10);   /* BN6 fades the field back from black */
	} else if (phase == ARENA_FALL) {
		if (!t) pose(1);
		N.height = lift(GREY_LEAVE - t, GREY_LEAVE - GIANT_RECOIL);
	}
}

/* Duo falls from above the beam. The plates on his chest flare at
 * the impact. His hands continue to move on their own clock. */
static void duo(int phase, int t, int age) {
	if (phase == ARENA_SEAL) {
		if (age < DUO_LAND) N.dy = -144 + age * age * 144 / (DUO_LAND * DUO_LAND);
		if (age == DUO_LAND) anim_play(&N.part[0], N.sprite, BN4_DUO_FLASH);
		if (N.part[0].done) anim_play(&N.part[0], N.sprite, BN4_DUO_BODY);
	}
	if (phase == ARENA_FALL && t >= GIANT_WHITE) N.height = 0;
}

/* The ten frames of the lift lead into the roar. Leave time to
 * settle back on all fours before the name comes in. */
static void beast(int phase, int t, int age) {
	if (phase == ARENA_SEAL) {
		if (age == GREGAR_ROAR - 10) beast_pose(BN6_GREGAR_LIFT);
		if (age == GREGAR_ROAR) beast_pose(BN6_GREGAR_HOWL);
		if (age == GREGAR_ROAR + 32) beast_pose(0);
	} else if (phase == ARENA_FALL) {
		if (!t) beast_pose(BN6_GREGAR_HOWL);
		if (t >= GIANT_WHITE) N.height = 0;
	}
}

void boss_actor_frame(int navi, int version, int phase, int t) {
	if (!guardian_battle_body(navi) || phase == ARENA_OFF || phase == ARENA_DROP || phase == ARENA_OPEN) {
		N.navi = N.age = N.height = 0;
		N.sprite = NULL;
		return;
	}
	if (N.navi != navi) prepare(navi, version);
	if (!N.sprite || (phase == ARENA_SEAL && !flag_get(LAYER_BOSS_APPEAR_FLAG))) return;
	int age = N.age++;
	for (int i = 0; i < N.count; ++i) anim_update(&N.part[i]);
	N.height = 256;
	N.dy = 0;
	if (guardian_nebula_grey(navi)) grey(phase, t, age);
	else if (navi == GUARDIAN_BN4_DUO) duo(phase, t, age);
	else if (navi == SUPER_CYBEAST) beast(phase, t, age);
	else if ((phase == ARENA_SEAL && age < 8) || (phase == ARENA_FALL && t >= 8)) N.height = 0;
}

bool boss_actor_giant(void) { return N.height > 0 && guardian_giant(N.navi); }
bool boss_actor_ready(void) { return N.sprite != NULL; }
bool boss_actor_visible(void) { return N.height > 0; }

void boss_actor_describe(FILE *f, bool left) {
	fprintf(f, "fieldbody %s\n", !boss_actor_visible() ? "hidden" : left ? "left" : "right");
	if (boss_actor_visible()) fprintf(f, "fieldpalette %d\n", N.palette - SPRITE_PAL_GROUP);
}

/* A part with its pivot at x, `up` rows over the floor at `p`. A battle
 * draws the shadow into the body, or as a part of its own under a giant.
 * Depth lighting throws them another. */
static void part_draw(const Anim *a, SDL_Point p, int up, bool left, int palette) {
	bool shadow = N.navi == SUPER_CYBEAST && a == N.part;
	bool lit = voxel_ours_stands(&(VoxelFigure){ a->spr, a->anim, a->frame, left, 0, up, shadow ? -1 : 0 }, p);
	if (!lit || !shadow) anim_draw(a, p.x, p.y - up, left, palette, lit ? FX_NO_SHADOW : 0);
}

/* Clip the rising figure at the lip of the pool. BN6's chat has the
 * picture below it to itself. His soul hangs a panel in front of him. */
static void draw_grey(SDL_Point p, bool left, int top, int bottom) {
	int alpha = gfx_obj_alpha;
	if (N.height < 128) gfx_obj_alpha = alpha * N.height / 128;
	anim_draw(&N.part[POOL], p.x, p.y, left, SPRITE_PAL_GROUP, 0);
	int lip = p.y - P.core_y + 24;
	if (lip < bottom && lip > top) gfx_clip(&(SDL_Rect){ P.core_x, P.core_y + top, CORE_W, lip - top });
	gfx_obj_alpha = alpha * N.height / 256;
	int up = (N.height - 256) * 90 / 256;
	for (int i = FAR_ARM; i <= NEAR_ARM; ++i) part_draw(&N.part[i], p, up, left, SPRITE_PAL_GROUP);
	part_draw(&N.part[SOUL], (SDL_Point){ p.x + (left ? -36 : 36), p.y }, up, left, SPRITE_PAL_GROUP);
	gfx_obj_alpha = alpha;
}

void boss_actor_draw(SDL_Point p, bool left, int top, int bottom) {
	if (!boss_actor_visible()) return;
	gfx_clip(&(SDL_Rect){ P.core_x, P.core_y + top, CORE_W, bottom - top });
	if (guardian_nebula_grey(N.navi)) draw_grey(p, left, top, bottom);
	else for (int i = 0; i < N.count; ++i) part_draw(&N.part[i], p, -N.dy, left, N.palette);
	gfx_clip(NULL);
}
