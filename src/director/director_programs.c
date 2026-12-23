/* What BN6's programs do on the net, on a run's layers (docs/game/navicust.md,
 * 12): BN6 sets their bytes as the board runs, and reads them where a
 * layer has put the engine's own in the place of BN6's.
 * - OilBody, Fish, Battery and Jungle: BN6's roll keeps the map's records
 *   that hold a virus of their element. A layer's battles are the engine's,
 *   so its rolls keep them so (loot.h's loot_lure).
 * - Millions: BN6 takes a green Mystery Data's zenny entry. A layer's data
 *   holds one content eight times over (mapslot.h), and BN6's walk for the
 *   entry runs round and round where none is zenny: its branch there is
 *   made a nop in the core's copy, and the layer's green data hold zenny
 *   while Millions is on the board, their own again without it.
 * - Humor and Poem: L's words. The engine takes L for MegaMan's briefing,
 *   and has BN6's own said after it (program_talk.h).
 * The encounter bug (BN6_NAVI_ENCOUNTER_BUG) and the emotion window's are
 * BN6's alone, on its own walk and in its own battle. */
#include "director_programs.h"

#include <string.h>

#include "bn6.h"
#include "bn6_forms.h"
#include "data.h"
#include "director_layer.h"
#include "director_state.h"
#include "director_way.h"
#include "emu.h"
#include "encounter.h"
#include "flags.h"
#include "liberation.h"
#include "loot.h"
#include "mapslot.h"
#include "navicust.h"
#include "net.h"
#include "program_talk.h"
#include "run.h"
#include "talk.h"

/* ---- the elements' viruses ---- */

int programs_lure(void) {
	/* (a bit an element, all of them set on a board with none of the four) */
	uint8_t mask = emu_read8(BN6_NAVI_STATS + BN6_NAVI_LURE);
	for (int e = ELEM_FIRE; e <= ELEM_WOOD; ++e)
		if (mask == 1 << e) return e;
	return 0;
}

static void lure_frame(void) {
	static int was;
	static uint32_t layer_was;
	int now = programs_lure();
	/* (the layer's own first roll reads the board itself) */
	if (layer_was != run.layer_seed) {
		layer_was = run.layer_seed;
		was = now;
	}
	if (now == was || emu_battle_forcing()) return;
	was = now;
	roll_encounter();
}

/* ---- Millions ---- */

/* A green data's own content or its zenny, as the board has it; the red
 * one, once green, keeps what it stole (red_data.c) */
static void millions_frame(void) {
	bool on = emu_read8(BN6_NAVI_STATS + BN6_NAVI_MILLIONS) != 0;
	if (emu_read16(BN6_MILLIONS_WALK) == BN6_MILLIONS_WALK_OP) {
		static const uint8_t nop[2] = { 0xC0, 0x46 };
		emu_write(BN6_MILLIONS_WALK, nop, sizeof nop);
	}
	for (int k = 0; k < D.objs.nmd && k < 16; ++k) {
		const uint8_t *own = D.objs.md_green[k];
		int zenny = D.objs.md_zenny[k];
		if (!zenny || own[0] == MD_KIND_ZENNY || D.objs.md_colour[k] != MYSTERY_GREEN || flag_get(MAPSLOT_MD_FLAG + k)) continue;
		const uint8_t z[8] = { MD_KIND_ZENNY, 0x20, 0xFF, 0xFF, (uint8_t)zenny, (uint8_t)(zenny >> 8), 0, 0 };
		md_hold(k, on ? z : own);
	}
}

/* ---- Humor and Poem ---- */

#define AGAIN 600   /* frames after one, the arrow's own, in which L asked again is MegaMan's briefing */

static struct {
	uint32_t layer;   /* the layer they were said on */
	unsigned said;
	int until;        /* D.frame till which L is the briefing's; 0 none */
	bool open;        /* one is being said */
} T;

static bool said_here(void) { return T.layer == run.layer_seed; }

bool programs_talk(void) {
	bool humor = emu_read8(BN6_NAVI_STATS + BN6_NAVI_HUMOR) == 1, poem = emu_read8(BN6_NAVI_STATS + BN6_NAVI_POEM) == 1;
	if ((!humor && !poem) || D.town || lib_on() || run.side_kind == LAYER_CROSSTALK) return false;
	D.layer_told |= flag_get(LAYER_TOLD_FLAG);
	if (!D.layer_told) return false;
	if (!said_here()) {
		memset(&T, 0, sizeof T);
		T.layer = run.layer_seed;
	}
	if (D.frame < T.until) {
		T.until = 0;
		return false;
	}
	/* (BN6 draws one of the six: here they come round, from one the layer names) */
	static TextArchive words;
	if (!program_talk_script(!humor, emu_read8(BN6_MAP_GROUP), emu_read8(BN6_MAP_NUMBER), run.layer_seed % 6 + T.said, &words) ||
		!talk_archive(&words, 0))
		return false;
	++T.said;
	T.open = true;
	/* (as the briefing's: the heal named again, and the arrow's way) */
	heal_turn_reset();
	goal_way();
	return true;
}

static void talk_frame(void) {
	if (!T.open) return;
	T.until = D.frame + AGAIN;
	if (!talk_busy()) T.open = false;
}

void programs_frame(void) {
	if (D.town) return;
	lure_frame();
	millions_frame();
	talk_frame();
}

/* ---- the state's lines ---- */

/* The board's bugs, by BN6's count of each kind (navicust_bug_words' names) */
static void bugs_describe(FILE *f) {
	static const char *const kind[NAVICUST_BUGS] = {
		[1] = "moving", [2] = "emotion", [3] = "panel", [4] = "custom", [5] = "encounter", [6] = "reward", [7] = "buster", [9] = "hp",
	};
	int n = 0;
	fprintf(f, "ncpbugs");
	for (int t = 1; t < NAVICUST_BUGS; ++t) {
		int count = emu_read8(BN6_NAVICUST_BUGS + (uint32_t)t);
		if (!count) continue;
		if (kind[t]) fprintf(f, " %s:%d", kind[t], count);
		else fprintf(f, " %d:%d", t, count);
		++n;
	}
	fprintf(f, n ? "\n" : " none\n");
}

/* In a battle, MegaMan's emotion as BN6's window has it (its getter's order) */
static void emotion_describe(FILE *f) {
	uint32_t me = on_map() ? 0 : emu_read32(BN6_BATTLE_PLAYERS), ai = me ? emu_read32(me + BN6_T1_AI_DATA) : 0;
	if (!ai) return;
	int mood = emu_read8(BN6_BATTLE_MOOD);
	fprintf(f, "emotion %s\n", !mood ? "dark" : emu_read16(ai + BN6_AI_ANGER) ? "angry" : emu_read16(ai + BN6_AI_WORRY) ? "worried" :
		mood == BN6_MOOD_SYNCHRO ? "synchro" : "calm");
}

void programs_describe(FILE *f) {
	static const char *const names[] = { [ELEM_FIRE] = "fire", [ELEM_AQUA] = "aqua", [ELEM_ELEC] = "elec", [ELEM_WOOD] = "wood" };
	bugs_describe(f);
	emotion_describe(f);
	int lure = programs_lure(), green = 0, zenny = 0;
	fprintf(f, "lure %s\nnextelements", lure ? names[lure] : "none");
	for (int e = ELEM_FIRE; e <= ELEM_WOOD; ++e)
		if (loot_holds(&D.next, e)) fprintf(f, " %s", names[e]);
	for (int k = 0; k < D.objs.nmd && k < 16; ++k) {
		uint32_t at = mapslot_md_content(k);
		if (!at || D.objs.md_colour[k] != MYSTERY_GREEN || flag_get(MAPSLOT_MD_FLAG + k)) continue;
		++green;
		zenny += emu_read8(at) == MD_KIND_ZENNY;
	}
	fprintf(f, "\ngreenzenny %d/%d\nlwords %u\n", zenny, green, said_here() ? T.said : 0);
}
