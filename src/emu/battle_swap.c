/* A Navi swapped for another inside one BN6 battle (battle_swap.h).
 *
 * BN6 counts the enemies a battle began with (BattleState +5, the win at
 * its 0) and lowers the count at an enemy's destroy, after its deletion's
 * flashing; an enemy spawned mid-fight by the spawn's second entry
 * (AIData +2 1) is counted by none of it and freed at its destroy
 * (docs/rom/navis.md, A Navi swapped mid-battle). So the form deleted is
 * made such an arrival as its dying begins (BN6_NAVI_DIE): neither of its
 * counts lowered, its explosion and flashing passed by (BN6_NAVI_DIE_FLASH)
 * after some frames of mosaic, off its panel and the alive list by BN6's
 * own removal. The next form is spawned on that panel by BN6's mid-fight
 * spawn (BN6_SPAWN_ENEMY_1), called from the battle's frame
 * (BN6_BATTLE_MAIN) and back through a hook in free space, as a game call
 * comes back (gamecall.c), its battle sprite put first into the battle's
 * sprite cache by BN6's own sprite_decompress (BN6_SPRITE_DECOMPRESS), as
 * the battle's start puts its starting enemies' there: a Navi whose sprite
 * is compressed drew as BN6's white dot without it (BlastMan, CircusMan); it arrives as BN6 brings a Navi into a fight
 * under way, its HP listed, in a mosaic that clears. As its arrival ends
 * it takes the first form's count (AIData +2 0, Param2 0), so that the last
 * form's deletion lowers the count to 0 and BN6 wins the battle as ever.
 * The count is the first form's from the start to the end: the battle never
 * stands at 0 between forms.
 *
 * A Navi of BN6's fights with objects of the third kind bound to him (their
 * RelatedObject1Ptr, BN6_T1_PARENT): DiveMan's torpedo launcher
 * (BN6_T3_TORPEDO_LAUNCHER), ElecMan's 0x1A, TomahawkMan's 0x40 and 0x3A,
 * TenguMan's three 0x47, ElementMan's 0x90, the first three spawning or
 * striking on their own clock and ending only at the battle's end, where
 * each update sets its own CurState to the destroy (bn6f t3_0x36_80CAB68's
 * sub_80CAB90); EraseMan with one of the fourth kind that is built so too,
 * his ghosts' caller (BN6_T4_GHOST_CALLER). Left so, the form taken
 * off fought on under the next (issue #733: DiveMan's torpedoes under
 * JudgeMan). As its dying begins they are ended as the battle's end ends
 * them, their CurState BN6_STATE_DESTROYED, each by its own destroy, and
 * what it strikes with is off the panels first, as its own update takes it
 * off (end_strike: BlastMan's flamethrower, left there, hurt MegaMan under
 * the next form for nothing seen); its attacks not bound to it finish
 * their flight (docs/game/glitch-layer.md, A form's leftovers).
 *
 * Every hook here reads `S.armed` first and does nothing without it; they
 * are set at the first arm and taken off by battle_swap_disarm. The plan is
 * the director's, set between frames; the rest of `S` is the hooks'. */
#include "battle_swap.h"

#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "bn6.h"
#include "bn6_battle_loop.h"
#include "bn6_families.h"
#include "bn6_forms.h"
#include "bn6_navis.h"
#include "bn6_panels.h"
#include "debug.h"
#include "emu.h"
#include "hook.h"

#define MOSAIC_FRAMES 24   /* a form's glitch out, and the next's in: the mosaic's frames */
#define SPAWN_TRIES   30   /* frames a spawn is retried for room before the battle is let end */
#define SIDE_ENEMY    1    /* the enemies' alliance */
#define BOUND_MAX     8    /* the objects bound to a form taken off, kept to be counted (three were the most seen, TenguMan's) */

typedef enum {
	SW_FIND,       /* the first form not yet found on the field */
	SW_FIGHT,      /* a form fighting */
	SW_OUT,        /* its dying begun, uncounted: its mosaic, then BN6's removal */
	SW_GONE,       /* off the alive list: the next form's spawn due at the battle's next frame */
	SW_ARRIVE,     /* the next form's arrival under way, its count not yet taken */
	SW_LAST,       /* the last form's deletion, BN6's own */
} Phase;

static struct {
	bool armed;
	int n;
	SwapForm form[SWAP_FORMS];
	/* (the hooks') */
	Phase phase;
	int cur, gone, fails, result;
	unsigned frames;           /* (the battle's frames seen, for the trace) */
	uint32_t obj, leaving;     /* the form fighting; the one being taken off */
	uint8_t px, py;            /* the panel it stood on */
	int out_left, in_left;     /* frames of mosaic left on the one going, and on the one come */
	bool in_call;              /* the battle's frame entered again from the spawn's return */
	bool sprite_call;          /* the call under way is the next form's sprite's, its spawn after it */
	int sprited;               /* the last form whose sprite was put in the cache (a retried spawn puts it there once) */
	uint32_t kept[4], kept_r5, kept_lr;   /* r0-r3, r5 and lr as the battle's frame met them */
	uint32_t bound[BOUND_MAX], bound_parent;   /* the objects bound to the last form taken off, and that form */
	uint8_t bound_type[BOUND_MAX];
	int nbound;
} S;

static bool hooked;

static uint32_t bstate(uint32_t off) { return BN6_BATTLE_STATE + off; }

/* whether `o` is one of side 1's alive list */
static bool alive(uint32_t o) {
	for (uint32_t k = 0; k < 4; ++k)
		if (hook_read32(bstate(BN6_STATE_ALIVE + BN6_STATE_SIDE_STEP * SIDE_ENEMY + 4 * k)) == o) return true;
	return false;
}

/* a form's HP and MaxHP, and its HP's plate where it is listed */
static void give_hp(uint32_t o, int hp) {
	if (hp <= 0) return;
	hook_write16(o + BN6_T1_HP, (uint16_t)hp);
	hook_write16(o + BN6_T1_MAX_HP, (uint16_t)hp);
	for (uint32_t k = 0; k < BN6_HP_PLATE_COUNT; ++k) {
		uint32_t p = BN6_HP_PLATES + k * BN6_HP_PLATE_SIZE;
		if ((hook_read8(p) & 1) && hook_read32(p + BN6_HP_PLATE_OBJECT) == o) hook_write16(p + BN6_HP_PLATE_SHOWN, (uint16_t)hp);
	}
}

/* an object's sprite in BN6's own mosaic, `size` 0-15 its blocks (0: none) */
static void mosaic(uint32_t o, int size) {
	uint32_t spr = o + ((uint32_t)(hook_read8(o + BN6_OBJ_SPRITE_AT) >> 4) << 4) + BN6_SPRITE_MOSAIC_AT;
	uint8_t a = hook_read8(spr);
	hook_write8(spr, (uint8_t)(size ? a | BN6_SPRITE_MOSAIC : a & ~BN6_SPRITE_MOSAIC));
	uint32_t render = hook_read32(BN6_TOOLKIT + BN6_TOOLKIT_RENDER);
	if (render < BN6_EWRAM || render >= BN6_EWRAM_END) return;
	uint16_t m = hook_read16(render + BN6_RENDER_MOSAIC);
	hook_write16(render + BN6_RENDER_MOSAIC, (uint16_t)((m & 0x00FF) | (uint32_t)(size & 15) * 0x1100u));
}

/* an object of a battle's in play bound to `form` (its RelatedObject1Ptr), not yet being destroyed */
static bool bound_to(uint32_t o, uint32_t form) {
	return (hook_read8(o + BN6_T1_IN_PLAY) & 1) && hook_read32(o + BN6_T1_PARENT) == form && hook_read8(o + BN6_T1_STATE) != BN6_STATE_DESTROYED;
}

/* An object's strike off the panels it is listed on (BN6_PANEL_STRIKES),
 * and its region none, as each of BN6's takes its own off before it ends
 * itself: the destroy frees its collision data and leaves the bits, which
 * strike for the rest of the battle */
static void end_strike(uint32_t o) {
	uint32_t c = hook_read32(o + BN6_T1_COLLISION);
	if (c < BN6_EWRAM || c >= BN6_EWRAM_END || hook_read32(c + BN6_COLL_OBJECT) != o) return;   /* (none its own: DiveMan's launcher) */
	uint32_t bit = hook_read32(c + BN6_COLL_INDEX_BIT);
	for (uint32_t k = 0; k < BN6_PANEL_STRIKES_COUNT; ++k) {
		uint32_t at = BN6_PANEL_STRIKES + 4 * k, on = hook_read32(at);
		if (on & bit) hook_write32(at, on & ~bit);
	}
	hook_write8(c + BN6_COLL_REGION, 0);
}

/* one of them ended by its own destroy, as the battle's end ends it (CurState
 * BN6_STATE_DESTROYED: each kind's state table runs its destroy the next frame) */
static void end_one(uint32_t o, const char *kind, uint32_t slot) {
	uint8_t type = hook_read8(o + BN6_T1_TYPE);
	if (S.nbound < BOUND_MAX) {
		S.bound[S.nbound] = o;
		S.bound_type[S.nbound++] = type;
	}
	if (emu_debug_on()) fprintf(stderr, "swap: form %d's object of the %s kind %02X (slot %u) ended with it\n", S.cur + 1, kind, type, (unsigned)slot);
	end_strike(o);
	hook_write32(o + BN6_T1_STATE, BN6_STATE_DESTROYED);
}

/* A form taken off: the third kind's objects bound to it ended, and of the
 * fourth kind (effects, each over by itself) the one that attacks on */
static void end_bound(uint32_t form) {
	S.nbound = 0;
	S.bound_parent = form;
	for (uint32_t k = 0; k < BN6_T3_COUNT; ++k) {
		uint32_t o = BN6_T3_OBJECTS + k * BN6_T1_SIZE;
		if (bound_to(o, form)) end_one(o, "third", k);
	}
	for (uint32_t k = 0; k < BN6_T4_COUNT; ++k) {
		uint32_t o = BN6_T4_OBJECTS + k * BN6_T4_SIZE;
		if (bound_to(o, form) && hook_read8(o + BN6_T1_TYPE) == BN6_T4_GHOST_CALLER) end_one(o, "fourth", k);
	}
}

/* the battle over: the hooks idle from here */
static bool battle_over(void) {
	uint8_t phase = hook_read8(BN6_LOOP);
	if (phase != BN6_LOOP_WON && phase != BN6_LOOP_LOST && phase != BN6_LOOP_DRAW && phase != BN6_LOOP_TIME_DRAW) return false;
	S.result = phase;
	S.armed = false;
	if (S.obj) mosaic(S.obj, 0);
	if (emu_debug_on()) fprintf(stderr, "swap: the battle over (loop phase %02x), form %d of %d, %d gone\n", phase, S.cur + 1, S.n, S.gone);
	return true;
}

/* whether the next form may stand on panel (x, y): the enemies', no hole, no one on it */
static bool free_panel(int x, int y) {
	uint32_t p = BN6_FIELD_PANELS + (uint32_t)(y * BN6_FIELD_COLUMNS + x) * BN6_PANEL_SIZE;
	return x >= 1 && x <= 6 && y >= 1 && y <= 3 && hook_read8(p + BN6_PANEL_ALLIANCE) == SIDE_ENEMY &&
		hook_read8(p + BN6_PANEL_TYPE) != BN6_PANEL_HOLE && !hook_read32(p + BN6_PANEL_RESERVER);
}

/* where the next form arrives: the panel the last stood on, where it was
 * the enemies' own (a Navi struck mid-attack may stand on MegaMan's), else
 * the first free of theirs from the middle back */
static void arrival_panel(void) {
	static const uint8_t near[][2] = { { 5, 2 }, { 5, 1 }, { 5, 3 }, { 6, 2 }, { 6, 1 }, { 6, 3 }, { 4, 2 }, { 4, 1 }, { 4, 3 } };
	if (free_panel(S.px, S.py)) return;
	for (size_t i = 0; i < sizeof near / sizeof *near; ++i)
		if (free_panel(near[i][0], near[i][1])) {
			S.px = near[i][0];
			S.py = near[i][1];
			return;
		}
}

/* a form's battle sprite: its struct1's list and number (BN6_NAVI_REF_STRUCT1, by its AI index) */
static bool form_sprite(int id, uint32_t *list, uint32_t *index) {
	uint32_t ids = hook_read32(BN6_ENEMY_IDS_REF);
	if (ids < 0x08000000u) return false;
	uint32_t s1 = hook_read32(hook_read32(BN6_NAVI_REF_STRUCT1) + 4u * hook_read8(ids + (uint32_t)id * 3 + 2));
	if (s1 < 0x08000000u) return false;
	*list = hook_read8(s1 + BN6_TRAITS_LIST);
	*index = hook_read8(s1 + BN6_TRAITS_SPRITE);
	return true;
}

/* BN6's mid-fight entry for the next form, with the panel the last stood
 * on, back through FREE_SWAP_RETURN */
static HookAct call_spawn(HookRegs *r) {
	r->r[0] = (uint32_t)S.form[S.cur + 1].id;
	r->r[1] = S.px;
	r->r[2] = S.py;
	r->r[3] = SIDE_ENEMY;
	r->r[5] = 0;   /* (AIData +0x54: no summoner whose deletion takes it along, 0x0801B9BC) */
	r->lr = FREE_SWAP_RETURN | 1;
	r->r[12] = BN6_SPAWN_ENEMY_1 | 1;
	return HOOK_JUMP;
}

/* the next form's spawn, from the battle's frame: its sprite into the
 * battle's cache first (once a form), then BN6's mid-fight entry */
static HookAct spawn_next(HookRegs *r) {
	arrival_panel();
	memcpy(S.kept, r->r, sizeof S.kept);
	S.kept_r5 = r->r[5];
	S.kept_lr = r->lr;
	uint32_t list, index;
	if (S.sprited < S.cur + 1 && form_sprite(S.form[S.cur + 1].id, &list, &index)) {
		S.sprited = S.cur + 1;
		S.sprite_call = true;
		r->r[0] = list;
		r->r[1] = index;
		r->lr = FREE_SWAP_RETURN | 1;
		r->r[12] = BN6_SPRITE_DECOMPRESS | 1;
		return HOOK_JUMP;
	}
	return call_spawn(r);
}

/* the arrival ended (its state on from the spawn's): the first form's count its own */
static void take_count(uint32_t o) {
	hook_write8(hook_read32(o + BN6_T1_AI_DATA) + BN6_AI_ARRIVAL, 0);
	hook_write8(o + BN6_T1_PARAM2, 0);
	/* (the foe finders' list as the battle began, its first form's place) */
	for (uint32_t k = 0; k < 4; ++k) {
		uint32_t at = bstate(BN6_STATE_ROSTER + BN6_STATE_SIDE_STEP * SIDE_ENEMY + 4 * k);
		if (hook_read32(at) == S.leaving) hook_write32(at, o);
	}
}

/* (CYBERWORLD_EMU_DEBUG) the form fighting: its state, HP, panel, and the counts */
static void trace(void) {
	uint32_t o = S.obj, plate = 0;
	for (uint32_t k = 0; k < BN6_HP_PLATE_COUNT; ++k)
		plate = plate << 8 | hook_read8(BN6_HP_PLATES + k * BN6_HP_PLATE_SIZE);
	fprintf(stderr, "swap: t%u form %d phase %d obj %08X state %02X/%02X/%02X hp %u panel %u,%u flags %02X coll %08X | loop %02X left %u counted %u plates %08X\n",
		(unsigned)hook_read32(BN6_BATTLE_TIMER), S.cur + 1, (int)S.phase, (unsigned)o, hook_read8(o + BN6_T1_STATE), hook_read8(o + BN6_T1_ACTION),
		hook_read8(o + BN6_T1_PHASE), hook_read16(o + BN6_T1_HP), hook_read8(o + BN6_T1_PANEL_X), hook_read8(o + BN6_T1_PANEL_Y), hook_read8(o),
		(unsigned)hook_read32(hook_read32(o + BN6_T1_COLLISION) + BN6_COLL_FLAGS), hook_read8(BN6_LOOP), hook_read8(bstate(BN6_STATE_SIDE1_LEFT)),
		hook_read8(bstate(BN6_STATE_COUNT + SIDE_ENEMY)), (unsigned)plate);
}

/* The battle's frame, every phase of it */
static HookAct frame(HookRegs *r, void *user) {
	(void)user;
	if (!S.armed) return HOOK_CONTINUE;
	if (S.in_call) {   /* (entered again from the spawn's return: its own frame already seen) */
		S.in_call = false;
		return HOOK_CONTINUE;
	}
	if (S.phase != SW_FIND && battle_over()) return HOOK_CONTINUE;
	if (emu_debug_on() && S.obj && ++S.frames % 30 == 0) trace();
	switch (S.phase) {
	case SW_FIND:
		for (uint32_t k = 0; k < 4 && !S.obj; ++k) {
			uint32_t o = hook_read32(bstate(BN6_STATE_ALIVE + BN6_STATE_SIDE_STEP * SIDE_ENEMY + 4 * k));
			if (o && hook_read16(o + BN6_T1_NAME_ID) == S.form[0].id) S.obj = o;
		}
		if (!S.obj) break;
		give_hp(S.obj, S.form[0].hp);
		S.cur = 0;
		S.phase = SW_FIGHT;
		if (emu_debug_on()) fprintf(stderr, "swap: form 1 %03X found at %08X, HP %u\n", S.form[0].id, (unsigned)S.obj, hook_read16(S.obj + BN6_T1_HP));
		break;
	case SW_OUT:
		if (S.out_left > 0) mosaic(S.leaving, 1 + (MOSAIC_FRAMES - S.out_left) * 15 / MOSAIC_FRAMES);
		if (alive(S.leaving)) break;
		S.phase = SW_GONE;   /* (and spawned in the frame it went) */
		return spawn_next(r);
	case SW_GONE:
		return spawn_next(r);
	case SW_ARRIVE:
		if (S.in_left > 0) mosaic(S.obj, --S.in_left * 15 / MOSAIC_FRAMES);
		if (hook_read8(S.obj + BN6_T1_ACTION) != 0 && S.in_left <= 0) {
			take_count(S.obj);
			S.phase = S.cur == S.n - 1 ? SW_LAST : SW_FIGHT;
			if (emu_debug_on()) fprintf(stderr, "swap: form %d arrived, its count taken (side 1 %u left, %u counted)\n", S.cur + 1,
				hook_read8(bstate(BN6_STATE_SIDE1_LEFT)), hook_read8(bstate(BN6_STATE_COUNT + SIDE_ENEMY)));
		}
		break;
	default:
		break;
	}
	return HOOK_CONTINUE;
}

/* The spawn's return: r0 the object it made, or none (no room); or the
 * sprite's (r0 1 where it was decompressed), the spawn on from it */
static HookAct returned(HookRegs *r, void *user) {
	(void)user;
	if (S.sprite_call) {
		S.sprite_call = false;
		if (emu_debug_on()) fprintf(stderr, "swap: form %d's sprite %s\n", S.cur + 2, r->r[0] ? "put in the battle's cache" : "plain, or no room in the cache");
		return call_spawn(r);
	}
	uint32_t o = r->r[0];
	int id = S.form[S.cur + 1].id;
	bool made = o >= BN6_T1_OBJECTS && o < BN6_T1_OBJECTS + BN6_T1_COUNT * BN6_T1_SIZE && (hook_read8(o + BN6_T1_IN_PLAY) & 1) &&
		hook_read16(o + BN6_T1_NAME_ID) == id;
	if (made) {
		S.cur++;
		S.gone++;
		S.obj = o;
		give_hp(o, S.form[S.cur].hp);
		S.in_left = MOSAIC_FRAMES;
		mosaic(o, 15);
		S.phase = SW_ARRIVE;
		if (emu_debug_on()) fprintf(stderr, "swap: form %d %03X spawned at %08X on %u,%u, HP %u\n", S.cur + 1, id, (unsigned)o, S.px, S.py, hook_read16(o + BN6_T1_HP));
	} else if (++S.fails >= SPAWN_TRIES) {
		/* (no room for it: the first form's count let go, and the battle won as BN6 wins it) */
		uint32_t left = bstate(BN6_STATE_SIDE1_LEFT), counted = bstate(BN6_STATE_COUNT + SIDE_ENEMY);
		if (hook_read8(left)) hook_write8(left, (uint8_t)(hook_read8(left) - 1));
		if (hook_read8(counted)) hook_write8(counted, (uint8_t)(hook_read8(counted) - 1));
		S.phase = SW_LAST;
		fprintf(stderr, "swap: form %d %03X found no room in %d frames: the battle let end\n", S.cur + 2, id, SPAWN_TRIES);
	}
	memcpy(r->r, S.kept, sizeof S.kept);
	r->r[5] = S.kept_r5;
	r->lr = S.kept_lr;
	S.in_call = true;
	r->r[12] = BN6_BATTLE_MAIN | 1;
	return HOOK_JUMP;
}

/* A Navi's dying begins (r5 its object): the form fighting, uncounted
 * where another follows; the last counted as the battle's first was */
static HookAct dying(HookRegs *r, void *user) {
	(void)user;
	uint32_t o = r->r[5];
	if (!S.armed || o != S.obj || S.phase == SW_FIND) return HOOK_CONTINUE;
	uint32_t ai = hook_read32(o + BN6_T1_AI_DATA);
	bool last = S.cur >= S.n - 1;
	hook_write8(ai + BN6_AI_ARRIVAL, last ? 0 : 1);
	hook_write8(o + BN6_T1_PARAM2, last ? 0 : 1);
	if (last) {
		S.phase = SW_LAST;
		if (emu_debug_on()) fprintf(stderr, "swap: the last form deleted, BN6's own\n");
		return HOOK_CONTINUE;
	}
	S.leaving = o;
	end_bound(o);
	S.px = hook_read8(o + BN6_T1_PANEL_X);
	S.py = hook_read8(o + BN6_T1_PANEL_Y);
	S.out_left = MOSAIC_FRAMES;
	S.phase = SW_OUT;
	if (emu_debug_on()) fprintf(stderr, "swap: form %d taken off at %u,%u\n", S.cur + 1, S.px, S.py);
	return HOOK_CONTINUE;
}

/* The dying's phase 4 (r5 its object): for the form taken off, its frames
 * of mosaic in place of the explosion and the flashing (the routine passed
 * by, before its push), then BN6's removal at once */
static HookAct flash(HookRegs *r, void *user) {
	(void)user;
	uint32_t o = r->r[5];
	if (!S.armed || o != S.leaving || S.phase != SW_OUT || hook_read8(o + BN6_T1_PHASE_INIT)) return HOOK_CONTINUE;
	if (--S.out_left > 0) {
		/* (back to the caller, which called it by mov lr,pc; bx r1: lr's
		 * Thumb bit clear, so not bx lr, HOOK_RETURN's) */
		r->r[12] = r->lr | 1;
		return HOOK_JUMP;
	}
	mosaic(o, 0);
	hook_write8(o + BN6_T1_PHASE_INIT, 4);
	hook_write16(o + BN6_T1_TIMER, 0);
	hook_write32(hook_read32(o + BN6_T1_AI_DATA) + BN6_AI_DIE_SPARKS, 0);
	return HOOK_CONTINUE;
}

/* whether a form's id is a Navi of BN6's whose state 2 is BN6's generic dying */
static bool swappable(int id) {
	uint32_t ids = emu_read32(BN6_ENEMY_IDS_REF);
	if (id <= 0 || id >= BN6_ENEMY_IDS_COUNT || ids < 0x08000000u) return false;
	uint32_t t = ids + (uint32_t)id * 3;
	if (emu_read8(t + 1) != 1) return false;   /* (actor type 1: a Navi) */
	uint32_t ai = emu_read8(t + 2), table = emu_read32(emu_read32(BN6_NAVI_REF_STATES) + ai * 4);
	uint32_t die = emu_read32(table + 8);
	return die == BN6_NAVI_DYING || die == BN6_NAVI_DYING_PROTO;
}

bool battle_swap_arm(const SwapForm *forms, int n) {
	if (n < 2 || n > SWAP_FORMS) return false;
	for (int i = 0; i < n; ++i)
		if (!swappable(forms[i].id) || forms[i].hp < 0 || forms[i].hp > 0xFFF) {
			fprintf(stderr, "swap: form %d (%03X) is no Navi of BN6's whose deletion is its generic one\n", i + 1, forms[i].id);
			return false;
		}
	if (!hooked) {
		hooked = emu_hook(BN6_BATTLE_MAIN, frame, NULL) && emu_hook(FREE_SWAP_RETURN, returned, NULL) &&
			emu_hook(BN6_NAVI_DIE, dying, NULL) && emu_hook(BN6_NAVI_DIE_FLASH, flash, NULL);
		if (!hooked) {
			fprintf(stderr, "swap: its hooks did not fit\n");
			battle_swap_disarm();
			return false;
		}
	}
	emu_sync();   /* (the hooks' frame over before the plan is written: the core's own thread, where it has one) */
	memset(&S, 0, sizeof S);
	S.n = n;
	for (int i = 0; i < n; ++i) S.form[i] = forms[i];
	S.cur = -1;
	S.phase = SW_FIND;
	S.armed = true;
	return true;
}

void battle_swap_disarm(void) {
	emu_sync();
	S.armed = false;
	emu_unhook(BN6_BATTLE_MAIN);
	emu_unhook(FREE_SWAP_RETURN);
	emu_unhook(BN6_NAVI_DIE);
	emu_unhook(BN6_NAVI_DIE_FLASH);
	hooked = false;
}

/* The panels struck on now (BN6_PANEL_STRIKES): by the objects bound to the
 * form fighting, and by collision data no object holds, a hit from nothing */
static void strikes(int *own, int *strays) {
	uint32_t pool = emu_read32(BN6_TOOLKIT + BN6_TOOLKIT_COLLISION);
	if (pool < BN6_EWRAM || pool >= BN6_EWRAM_END) return;
	for (uint32_t i = 0; i < BN6_COLL_COUNT; ++i) {
		uint32_t c = pool + i * BN6_COLL_SIZE, bit = emu_read32(c + BN6_COLL_INDEX_BIT);
		int on = 0;
		for (uint32_t k = 0; k < BN6_PANEL_STRIKES_COUNT; ++k) on += (emu_read32(BN6_PANEL_STRIKES + 4 * k) & bit) != 0;
		if (!on) continue;
		if (!emu_read8(c)) *strays += on;
		else if (emu_read32(emu_read32(c + BN6_COLL_OBJECT) + BN6_T1_PARENT) == S.obj) *own += on;
	}
}

SwapState battle_swap_state(void) {
	emu_sync();
	int left = 0, own = 0, strays = 0;
	if (S.armed && S.obj) strikes(&own, &strays);
	for (int i = 0; i < S.nbound; ++i) {
		uint32_t o = S.bound[i];
		if ((emu_read8(o + BN6_T1_IN_PLAY) & 1) && emu_read32(o + BN6_T1_PARENT) == S.bound_parent &&
			emu_read8(o + BN6_T1_STATE) != BN6_STATE_DESTROYED && emu_read8(o + BN6_T1_TYPE) == S.bound_type[i]) left++;
	}
	return (SwapState){ S.armed, S.n, S.cur, S.gone, S.fails, S.result, left, own, strays };
}
