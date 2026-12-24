/* BN6's firestorm on a layer (firestorm.h). The Comp's enter call stands
 * the cubes and its frame call runs a storm from its first ember to the
 * floor's own colours, out of tables that get this layer's places. Three
 * things are ours (docs/rom/field-games.md, Robot Control's firestorm): a
 * storm begins at a cube and flies the way the layer has for it, a flame
 * has MegaMan where it meets him and not wherever he stands off a trigger
 * in the floor, and the embers are the engine's to draw (embers_draw.c),
 * BN6's own lying in the tile layer our floors use. */
#include "firestorm.h"

#include <stdlib.h>
#include <string.h>

#include "bn6.h"
#include "bn6_field_games.h"
#include "bn6_fields.h"
#include "bytes.h"
#include "claims.h"
#include "cross_tricks.h"
#include "emu.h"
#include "flags.h"
#include "mapslot.h"
#include "net.h"
#include "net_firestorm.h"
#include "net_games.h"
#include "net_shapes.h"
#include "netmap.h"
#include "pacing.h"
#include "run.h"
#include "scene_bytes.h"

#define BURN_PART 20   /* a flame takes this part of MegaMan's max HP, never his last */
#define ACROSS    25   /* how far aside of a flame's middle it has him: half of what lies between two rows, */
#define ALONG     12   /* ... and before and behind it, more than it flies in a frame */
#define LOW       12   /* the height its rows fly under: a raised floor is over them */
#define SHADOW    52   /* how far behind a cube's middle nothing has him, the lee's panel and a step, */
#define BREADTH   20   /* ... and how far aside of it */
#define FIRE      90   /* the frames the rows come for, BN6's, */
#define COOLS     40   /* ... and those the floor cools for */
enum { WARMS = 1, BURNS = 3, ENDS = 5 };   /* (BN6_STORM_STATE's first byte) */

static int now;   /* the cube of the storm that is on */

void firestorm_sprites(NpcList *npcs) {
	if (layer.game.kind != GAME_FIRESTORM) return;
	npc_need_sprite(npcs, 7, BN6_STORM_CUBE_SPRITE);
	npc_need_sprite(npcs, 7, BN6_STORM_FIRE_SPRITE);
}

/* The frames from the first ember to the fire: a walk to the lee and a
 * look about, and less of both the farther the run is */
static int warning(void) { return pacing_loop(run.depth) ? 90 : layer.game.level ? 120 : 150; }

/* Each frame a storm is on its course is BN6's, and the scene of a burn as
 * a flame has him; the map entered anew, one that was on is over */
static bool scripts(int group, int number) {
	static const int off[] = { BN6_FLAG_STORM, BN6_FLAG_STORM_HIT, BN6_FLAG_STORM_OVER };
	uint8_t s[40] = { 0 };
	uint32_t end = mapslot_alloc(s, 1);
	int n = scene_flag(s, 0, BN6_MS_UNLESS_FLAG, BN6_FLAG_STORM);
	put32(s + n, end);
	n = scene_start(s, n + 4, BN6_MS_CALL, BN6_STORM_COURSE);
	s[n++] = 0;
	uint32_t course = mapslot_alloc(s, n);
	uint8_t each[24];
	int m = scene_flag(each, 0, BN6_MS_UNLESS_FLAG, BN6_FLAG_STORM_HIT);
	put32(each + m, course);
	m = scene_start(each, m + 4, BN6_MS_CUTSCENE, BN6_STORM_BURNT);
	each[m++] = 0;
	n = 0;
	for (int i = 0; i < (int)(sizeof off / sizeof *off); ++i) n = scene_flag(s, n, BN6_MS_CLEAR_FLAG, off[i]);
	n = scene_start(s, n, BN6_MS_CALL, BN6_STORM_ENTER);
	s[n++] = 0;
	return end && course && mapslot_scripts(group, number, s, n, each, m);
}

/* The cubes' places, each `x` and `y` from its panel's middle: BN6 draws a
 * cube 8 aside of the place it is given, and stops a flame 8 aside of
 * another */
static uint32_t places(int x, int y) {
	uint8_t list[4 * (GAME_SPOTS + 1)];
	int n = 0;
	for (int i = 0; i < layer.game.n; ++i, n += 4) {
		int wx, wy;
		netmap_world(layer.game.spot[i].x, layer.game.spot[i].y, &wx, &wy);
		put16(list + n, (uint32_t)(wx + x) & 0xFFFF);
		put16(list + n + 2, (uint32_t)(wy + y) & 0xFFFF);
	}
	/* (the last one twice, for BN6_STORM_STOP_COUNTS) */
	memcpy(list + n, list + n - 4, 4);
	return mapslot_alloc(list, n + 4);
}

bool firestorm_install(int group, int number) {
	if (layer.game.kind != GAME_FIRESTORM) return true;
	uint32_t cubes = places(8, -8), stops = places(-8, 8), k = (uint32_t)number;
	if (number > 2 || !cubes || !stops || !scripts(group, number)) return false;
	/* (mov pc, lr: the effect's runner calls with mov lr, pc, and bx would leave Thumb) */
	static const uint8_t back[2] = { 0xF7, 0x46 };
	claims_begin("the firestorm (firestorm.c)");
	emu_write8(BN6_STORM_CUBES, (uint8_t)layer.game.n);
	emu_write32(BN6_STORM_CUBE_PLACES + 4 * k, cubes);
	emu_write32(BN6_STORM_STOP_PLACES + 4 * k, stops);
	emu_write8(BN6_STORM_STOP_COUNTS + k, (uint8_t)(layer.game.n > 1 ? layer.game.n : 2));
	emu_write(BN6_STORM_TOUCH, back, sizeof back);
	emu_write(BN6_EMBERS_FRAME, back, sizeof back);
	emu_write(BN6_EMBERS_END, back, sizeof back);
	emu_write32(BN6_STORM_COOLS_FLOOR, BN6_STORM_FADES_FLOOR);
	emu_write32(BN6_STORM_COOLS_REST, BN6_STORM_FADES_REST);
	claims_end();
	return true;
}

void firestorm_begin(void) {
	if (layer.game.kind != GAME_FIRESTORM) return;
	for (int i = 0; i < layer.game.n; ++i) flag_clear(BN6_FLAG_STORM_DONE + i);
	if (!layer.game.level) flag_clear(FIRESTORM_SAID_FLAG);
}

static bool done(int i) { return flag_get(BN6_FLAG_STORM_DONE + i); }

int firestorm_near(void) {
	int x, y;
	if (!netmap_panel(bn6_player_x(), bn6_player_y(), &x, &y) || bn6_player_z() >= LOW) return -1;
	int i = layer_fire_near(x, y);
	return i < 0 || done(i) ? -1 : i;
}

void firestorm_start(int i) {
	int burn = emu_read16(BN6_NAVI_MAX_HP) / BURN_PART;
	burn = burn < 1 ? 1 : burn > 255 ? 255 : burn;
	claims_begin("a flame's burn (firestorm.c)");
	emu_write8(BN6_STORM_BURN_MOST, (uint8_t)burn);
	emu_write8(BN6_STORM_BURN, (uint8_t)burn);
	claims_end();
	uint8_t s[BN6_STORM_STATE_BYTES] = { WARMS };
	s[BN6_STORM_WAY - BN6_STORM_STATE] = (uint8_t)bn6_way(layer.game.spot[i].dir);
	s[BN6_STORM_WARNS - BN6_STORM_STATE] = (uint8_t)warning();
	put16(s + (BN6_STORM_LEFT - BN6_STORM_STATE), (uint32_t)warning());
	put16(s + (BN6_STORM_WARNING - BN6_STORM_STATE), (uint32_t)warning());
	emu_write(BN6_STORM_STATE, s, sizeof s);
	now = i;
	flag_set(BN6_FLAG_STORM_DONE + i);
	flag_set(BN6_FLAG_STORM);
	flag_set(BN6_FLAG_NO_ENCOUNTERS);
	flag_set(BN6_FLAG_PET_OFF);   /* (nor a save: hold_save_ok) */
}

bool firestorm_on(void) { return layer.game.kind == GAME_FIRESTORM && flag_get(BN6_FLAG_STORM); }

/* Whether MegaMan at (px, py) is right behind a cube, as a fire flies
 * `way`: rows on their way past it reach a little into its lee */
static bool sheltered(int px, int py, int way) {
	for (int i = 0; i < layer.game.n; ++i) {
		int cx, cy;
		netmap_world(layer.game.spot[i].x, layer.game.spot[i].y, &cx, &cy);
		int dx = px - cx, dy = py - cy, behind = way & 1 ? dy : dx, aside = way & 1 ? dx : dy;
		if (way > 1) behind = -behind;
		if (behind > 0 && behind <= SHADOW && abs(aside) <= BREADTH) return true;
	}
	return false;
}

/* Whether a flame meets MegaMan this frame */
static bool met(void) {
	int px = bn6_player_x(), py = bn6_player_y(), way = emu_read8(BN6_STORM_WAY) & 3;
	bool down = way & 1;   /* (they fly along y) */
	if (sheltered(px, py, way)) return false;
	for (uint32_t i = 0; i < BN6_OW_OBJECT_SLOTS; ++i) {
		uint8_t o[0x14];
		emu_read_bytes(BN6_OW_OBJECTS + i * BN6_OW_OBJECT_BYTES, o, sizeof o);
		if (!(o[0] & 1) || o[1] != BN6_STORM_FLAME || !o[5]) continue;
		int dx = abs((int16_t)get16(o + 0x0E) + 16 - px), dy = abs((int16_t)get16(o + 0x12) - 16 - py);
		if ((down ? dy : dx) <= ALONG && (down ? dx : dy) <= ACROSS) return true;
	}
	return false;
}

void firestorm_update(void) {
	if (emu_read8(BN6_STORM_STATE) != BURNS || flag_get(BN6_FLAG_STORM_HIT) || flag_get(BN6_FLAG_STORM_OVER) || emu_read32(BN6_CUTSCENE_POS)) return;
	/* (HeatMan's and SpoutMan's Crosses walk through it) */
	if (bn6_player_z() < LOW && !cross_trick(GAME_FIRESTORM) && met()) flag_set(BN6_FLAG_STORM_HIT);
}

bool firestorm_lee(int *x, int *y) {
	if (!firestorm_on()) return false;
	const GameSpot *p = &layer.game.spot[now];
	*x = p->x + dir_dx[p->dir & 3];
	*y = p->y + dir_dy[p->dir & 3];
	return true;
}

Embers firestorm_embers(void) {
	Embers e = { 0 };
	if (!firestorm_on()) return e;
	int part = emu_read8(BN6_STORM_STATE), way = emu_read8(BN6_STORM_WAY) & 3, warm = emu_read8(BN6_STORM_WARNS), cooling = 0;
	if (part <= WARMS) e.flown = warm - emu_read16(BN6_STORM_WARNING);
	else if (part <= BURNS) e.flown = warm + FIRE - emu_read16(BN6_STORM_LEFT);
	else {
		cooling = COOLS - emu_read16(BN6_STORM_COOLING);
		e.flown = warm + FIRE + cooling;
	}
	e.strength = cooling > 0 ? 16 - cooling / 2 : e.flown / 2;
	e.strength = e.strength < 0 ? 0 : e.strength > 16 ? 16 : e.strength;
	/* (world +x goes up to the right of the screen, +y down to the right) */
	e.right = way < 2 ? 1 : -1;
	e.down = way == 1 || way == 2 ? 1 : -1;
	return e;
}

void firestorm_describe(FILE *f) {
	static const char ways[4] = { 'E', 'S', 'W', 'N' };
	static const char *const parts[] = { "embers", "embers", "fire", "fire", "cools", "cools" };
	int left = 0, part = emu_read8(BN6_STORM_STATE);
	for (int i = 0; i < layer.game.n; ++i) {
		const GameSpot *p = &layer.game.spot[i];
		fprintf(f, "cube %d at %d %d lee %c %s\n", i + 1, p->x, p->y, ways[p->dir & 3], done(i) ? "been" : "waits");
		left += !done(i);
	}
	fprintf(f, "storms %d\nstorm %s\nstormway %c\n", left, firestorm_on() ? parts[part > ENDS ? ENDS : part] : "none", firestorm_on() ? ways[layer.game.spot[now].dir & 3] : '-');
}
