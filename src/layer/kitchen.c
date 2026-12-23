/* BN6's vegetables on a layer (kitchen.h). The class's enter call stands
 * them from its tables and its scene's call plays the game; the tables get
 * this layer's map and places, and the scene round the call is ours, with
 * a text archive of its own, so nothing of the class's story runs and what
 * is cut heals (docs/rom/field-games.md, SlashMan's vegetables). */
#include "kitchen.h"

#include <string.h>

#include "bn6.h"
#include "bn6_field_games.h"
#include "bytes.h"
#include "claims.h"
#include "cross_tricks.h"
#include "emu.h"
#include "flags.h"
#include "kitchen_words.h"
#include "layer_objs.h"
#include "mapslot.h"
#include "net.h"
#include "net_shapes.h"
#include "netmap.h"
#include "pacing.h"
#include "rom.h"
#include "run.h"
#include "scene_bytes.h"
#include "text.h"

#define WHOLE    40    /* grams a vegetable gives, all six keys in time */
#define PER_HP   120   /* ... and of these MegaMan's max HP: a whole one is a third of it */
/* (the scripts of the scene's archive, past the sixteen BN6's game knows) */
enum { SAY_READY, SAY_ATE = 16, SAY_FULL, SAY_BAD, SAY_NOT_HUNGRY, SAYS };

static HealSpot meal;            /* where the scene's archive holds the HP it gives, */
static uint32_t archive, said;   /* ... that archive's scripts, and the scene's word for which of them is said */
static uint32_t eaten;           /* the grams on the map before this cut */

void kitchen_sprites(NpcList *npcs) {
	static const uint8_t own[] = { BN6_COOK_SPRITE, BN6_COOK_PIECES, BN6_COOK_5G };
	for (int i = 0; layer.game.kind == GAME_KITCHEN && i < (int)(sizeof own / sizeof *own); ++i) npc_need_sprite(npcs, 7, own[i]);
}

/* The class's map the layer is: its keys and its clock, harder the farther
 * the run is */
static int stage(void) { return pacing_loop(run.depth) ? 2 : layer.game.level; }

/* What the scene says: BN6's game asks for its script 0 and, after the
 * cut, for one of 10 to 15 where more is left, which say nothing here */
static uint32_t words(void) {
	static TextArchive t;
	static uint8_t bytes[TEXT_MAX_SCRIPTS * 2 + TEXT_MAX_BYTES];
	ta_begin(&t);
	ta_kitchen_ready(&t);
	while (t.n < SAY_ATE) { ta_script(&t); ta_end(&t); }
	ta_kitchen_ate(&t, &meal);
	int len = ta_build(&t, bytes);
	uint32_t at = t.full || t.n != SAYS ? 0 : mapslot_alloc(bytes, len);
	archive = at + (uint32_t)t.n * 2;
	return at;
}

/* At full HP he leaves it standing */
static uint32_t fed_scene(uint32_t says) {
	uint8_t s[24] = { BN6_CS_PLAYER, 0 };
	int n = scene_word(s, 2, BN6_CS_TEXTS, says);
	const uint8_t rest[] = { BN6_CS_SAY, 0xFF, SAY_NOT_HUNGRY, BN6_CS_BOX_SHUT, 0x80, BN6_CS_PLAYER, 4, BN6_CS_END };
	n = scene_bytes(s, n, rest, sizeof rest);
	return mapslot_alloc(s, n);
}

/* The cut: BN6's own scene, the NPCs away and MegaMan set beside the
 * vegetable in the black, its game, and back; what it gave is said and
 * heals once kitchen_update has written it down */
static uint32_t cut_scene(uint32_t says, uint32_t fed) {
	uint8_t s[72];
	int n = scene_flag(s, 0, BN6_CS_IF_FLAG, LAYER_HP_FULL_FLAG);
	put32(s + n, fed);
	n += 4;
	const uint8_t out[] = { BN6_CS_PLAYER, 0, BN6_CS_FADE, 0xFF, 0x0C, 8, BN6_CS_FADED };
	n = scene_bytes(s, n, out, sizeof out);
	n = scene_word(s, n, BN6_CS_TEXTS, says);
	const uint8_t stage_set[] = { BN6_CS_OBJECTS, 5, BN6_CS_PLAYER, 0x1C };
	n = scene_bytes(s, n, stage_set, sizeof stage_set);
	n = scene_word(s, n, BN6_CS_CALL, BN6_COOK_GAME);
	n = scene_flag(s, n, BN6_CS_SET_FLAG, KITCHEN_CUT_FLAG);
	const uint8_t in[] = { BN6_CS_OBJECTS, 3, BN6_CS_PAUSE, 0xFF, 8, BN6_CS_FADE, 0xFF, 0x08, 8, BN6_CS_FADED, BN6_CS_SAY, 0xFF };
	n = scene_bytes(s, n, in, sizeof in);
	int word = n;
	const uint8_t end[] = { SAY_BAD, BN6_CS_BOX_SHUT, 0x80, BN6_CS_PLAYER, 0x18, BN6_CS_PLAYER, 4, BN6_CS_END };
	n = scene_bytes(s, n, end, sizeof end);
	uint32_t at = mapslot_alloc(s, n);
	said = at + (uint32_t)word;
	return at;
}

/* Their places, BN6's eight bytes each */
static uint32_t places(void) {
	static const uint8_t side[4] = { 1, 3, 5, 7 };
	uint8_t list[8 * GAME_SPOTS + 2];
	for (int i = 0; i < layer.game.n; ++i) {
		const GameSpot *p = &layer.game.spot[i];
		uint8_t *r = list + 8 * i;
		int wx, wy, ax, ay;
		netmap_world(p->x, p->y, &wx, &wy);
		netmap_world(p->x + dir_dx[p->dir], p->y + dir_dy[p->dir], &ax, &ay);
		r[0] = (uint8_t)i;
		r[1] = side[ax > wx ? 0 : ay > wy ? 1 : ax < wx ? 2 : 3];
		put16(r + 2, (uint32_t)wx & 0xFFFF);
		put16(r + 4, (uint32_t)wy & 0xFFFF);
		put16(r + 6, (uint32_t)(layer.level[p->y][p->x] ? layer.rise : 0) & 0xFFFF);
	}
	list[8 * layer.game.n] = 0xFF;
	list[8 * layer.game.n + 1] = (uint8_t)layer.game.n;
	return mapslot_alloc(list, 8 * layer.game.n + 2);
}

/* The clock of the class's map `k`, half as long again for a Navi who cuts
 * for a living: the frames it starts from and the two it goes bad at */
static uint32_t clock_of(uint32_t k) {
	uint32_t at = get32(R.data + rom_off(BN6_COOK_TIMES) + 4 * k);
	if (!cross_trick(GAME_KITCHEN)) return at;
	uint8_t times[12];
	for (int i = 0; i < 3; ++i) put32(times + 4 * i, get32(R.data + rom_off(at) + 4 * i) * 3 / 2);
	return mapslot_alloc(times, sizeof times);
}

bool kitchen_install(int group, int number) {
	if (layer.game.kind != GAME_KITCHEN) return true;
	static const uint8_t none[8] = { 0 };
	uint32_t says = words(), fed = says ? fed_scene(says) : 0, cut = fed ? cut_scene(says, fed) : 0;
	uint32_t k = (uint32_t)stage(), at = places(), exits = mapslot_alloc(none, sizeof none), times = clock_of(k);
	if (!cut || !at || !exits || !times) return false;
	claims_begin("the vegetables (kitchen.c)");
	/* (the map found at its place alone: the ones before it name no map) */
	for (uint32_t i = 0; i <= k; ++i)
		emu_write(BN6_COOK_MAPS + 2 * i, (const uint8_t[]){ i < k ? 0xFF : (uint8_t)group, i < k ? 0xFF : (uint8_t)number }, 2);
	emu_write32(BN6_COOK_PLACES + 4 * k, at);
	emu_write32(BN6_COOK_EXITS + 4 * k, exits);
	emu_write32(BN6_COOK_GOALS + 4 * k, (uint32_t)(WHOLE * layer.game.n));
	emu_write32(BN6_COOK_TIMES + 4 * k, times);
	emu_write32(BN6_COOK_SCENE_AT, cut);
	/* (what is cut stays cut: BN6 begins afresh for whoever comes from
	 * another map, a CONTINUE among them) */
	static const uint8_t nops[4] = { 0xC0, 0x46, 0xC0, 0x46 };
	emu_write(BN6_COOK_AFRESH, nops, sizeof nops);
	/* (two of 40 grams, whatever the place: movs r0, 0 its first goal) */
	static const uint8_t first[4] = { 0x00, 0x20, 0xC0, 0x46 };
	emu_write(BN6_COOK_GAUGE, first, sizeof first);
	claims_end();
	uint8_t enter[12];
	int n = scene_start(enter, 0, BN6_MS_CALL, BN6_COOK_ENTER);
	enter[n++] = 0;
	return mapslot_scripts(group, number, enter, n, NULL, 0);
}

void kitchen_begin(void) {
	flag_clear(KITCHEN_CUT_FLAG);
	for (int k = 0; k < 3; ++k) {
		flag_clear(BN6_FLAG_COOK_DONE + k);
		for (int i = 0; i < GAME_SPOTS; ++i) flag_clear(BN6_FLAG_COOK_GONE + 16 * k + i);
	}
	/* (BN6 starts its gauge as it begins afresh, which it doesn't here) */
	uint8_t state[BN6_COOK_STATE_BYTES] = { 0 };
	if (layer.game.kind == GAME_KITCHEN) memcpy(state, (const uint8_t[]){ 1, BN6_COOK_HUD, 1, 1 }, 4);
	if (layer.game.kind == GAME_KITCHEN || emu_read8(BN6_COOK_KIND) == BN6_COOK_HUD) emu_write(BN6_COOK_STATE, state, sizeof state);
}

static bool gone(int i) { return flag_get(BN6_FLAG_COOK_GONE + 16 * stage() + i); }

static int left(void) {
	int n = 0;
	for (int i = 0; i < layer.game.n; ++i) n += !gone(i);
	return n;
}

/* The heal is given: no vegetable stands (a patch taken against a vow, on
 * a layer built again without it, among the ways there), and BN6's gauge
 * goes with them */
static void all_cut(void) {
	for (int i = 0; i < layer.game.n; ++i) flag_set(BN6_FLAG_COOK_GONE + 16 * stage() + i);
	flag_set(BN6_FLAG_COOK_DONE + stage());
	flag_set(LAYER_HEAL_TOLD_FLAG);
}

void kitchen_update(void) {
	if (flag_get(BN6_FLAG_COOK_DONE + stage())) return;
	uint32_t grams = emu_read32(BN6_COOK_GRAMS);
	if (!emu_read32(BN6_CUTSCENE_POS)) {
		eaten = grams;
		/* (the arrow and L lead nowhere now) */
		if (!left() || flag_get(LAYER_HEAL_TOLD_FLAG)) all_cut();
	}
	if (!flag_get(KITCHEN_CUT_FLAG)) return;
	flag_clear(KITCHEN_CUT_FLAG);
	int max = emu_read16(BN6_NAVI_MAX_HP), hp = emu_read16(BN6_NAVI_HP);
	int got = grams > eaten ? (int)(grams - eaten) * max / PER_HP : 0;
	if (got) {
		uint8_t a[2], line[HEAL_GOT_LEN];
		ta_heal_bytes(got, a, line);
		emu_write(archive + (uint32_t)meal.amount_at, a, sizeof a);
		emu_write(archive + (uint32_t)meal.got_at, line, sizeof line);
	}
	emu_write8(said, (uint8_t)(!got ? SAY_BAD : hp + got >= max ? SAY_FULL : SAY_ATE));
}

int kitchen_talk(int i, int *x, int *y) {
	if (i >= layer.game.n || gone(i)) return 0;
	netmap_world(layer.game.spot[i].x, layer.game.spot[i].y, x, y);
	return BN6_COOK_RING;
}

int kitchen_asks(void) {
	if (!emu_read32(BN6_CUTSCENE_POS) || !emu_read32(BN6_COOK_CLOCK)) return -1;
	for (uint32_t k = 0; k < 6; ++k)
		if (emu_read8(BN6_COOK_CUT + k) == 0xFF) return emu_read8(BN6_COOK_KEYS + k) < 8 ? emu_read8(BN6_COOK_KEYS + k) : -1;
	return -1;
}

void kitchen_describe(FILE *f) {
	static const char *const keys[8] = { "A", "B", "L", "R", "UP", "RIGHT", "DOWN", "LEFT" };
	static const char ways[4] = { 'E', 'S', 'W', 'N' };
	for (int i = 0; i < layer.game.n; ++i) {
		const GameSpot *p = &layer.game.spot[i];
		fprintf(f, "vegetable %d at %d %d from %c %s\n", i + 1, p->x, p->y, ways[p->dir & 3], gone(i) ? "gone" : "there");
	}
	int next = kitchen_asks();
	fprintf(f, "vegetables %d\ngrams %u\ncutnext %s\ncutclock %u\n", left(), (unsigned)emu_read32(BN6_COOK_GRAMS), next < 0 ? "none" : keys[next], (unsigned)emu_read32(BN6_COOK_CLOCK));
}
