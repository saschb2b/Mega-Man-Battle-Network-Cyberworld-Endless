/* BN6's blackout on a layer (blackout.h). The class's enter call stands the
 * HeelNavis, the batteries and the switches from its tables, and their map
 * objects do the rest: walk a round, meet MegaMan, be taken, be stood on
 * (docs/rom/field-games.md, ElecMan's class). The tables get this layer's
 * map and places, and what a meeting starts is a scene of ours. BN6's own
 * dark, one circle round MegaMan, stays off: the engine draws it, with
 * whatever else shines (blackout_draw.c). */
#include "blackout.h"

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
#include "net_blackout.h"
#include "netmap.h"
#include "scene_bytes.h"

/* A HeelNavi's pace, in frames an 8 units (a quarter of a panel): two
 * thirds of MegaMan's walk, and as fast as it where the power is out. BN6's
 * own take 16 and more. */
#define PACE       12
#define PACE_DARK  8
#define PANEL      4    /* a panel in 8 units */
#define ABOUT      32   /* the frames he stands where he turns round, */
#define CORNER     8    /* ... and at a box's corner */
enum { WALKS = 0x21, MET = 8, PRESSED = 8 };   /* (his map object's handler; its part once he has met MegaMan, and a switch's while it is stood on) */

static bool mark;                  /* the mark over one who meets MegaMan has its sprite's room */
static uint8_t looked[GAME_SPOTS]; /* the way each of them walked in the last frame, before he turned to whom he met */

void blackout_sprites(NpcList *npcs) {
	if (layer.game.kind != GAME_BLACKOUT) return;
	mark = npc_need_sprite(npcs, 7, BN6_GAZE_MARK_SPRITE);
	if (!layer.game.level) return;
	npc_need_sprite(npcs, 7, BN6_BATTERY_SPRITE);
	npc_need_sprite(npcs, 7, BN6_SWITCH_SPRITE);
}

/* A piece's place in the world: its panel's middle and the floor's height */
static void place_of(const GameSpot *p, int *x, int *y, int *z) {
	netmap_world(p->x, p->y, x, y);
	*z = layer.level[p->y][p->x] ? layer.rise : 0;
}

static int put_place(uint8_t *at, int x, int y, int z) {
	put16(at, (uint32_t)x & 0xFFFF);
	put16(at + 2, (uint32_t)y & 0xFFFF);
	put16(at + 4, (uint32_t)z & 0xFFFF);
	return 6;
}

/* His round, over and over from the panel he starts on */
static uint32_t round_of(const GameSpot *p) {
	uint8_t r[48] = { BN6_ROUND_BEGIN };
	int x, y, z, n = 1;
	place_of(p, &x, &y, &z);
	n += put_place(r + n, x, y, z);
	put16(r + n, (uint32_t)bn6_way(p->dir));
	n += 2;
	RoundLeg leg[4];
	int legs = layer_round_legs(p, leg);
	for (int i = 0; i < legs; ++i) {
		const uint8_t walk[] = { BN6_ROUND_WAY, (uint8_t)bn6_way(leg[i].dir), layer.game.level ? PACE_DARK : PACE, (uint8_t)(PANEL * leg[i].panels),
			BN6_ROUND_WALK, BN6_ROUND_WAIT, legs == 2 ? ABOUT : CORNER };
		n = scene_bytes(r, n, walk, sizeof walk);
	}
	r[n++] = BN6_ROUND_AGAIN;
	return mapslot_alloc(r, n);
}

/* The pieces of kind `what` as their list has them, into `list`: its length */
static int pieces(int what, uint8_t *list) {
	int n = 0, k = 0;
	for (int i = 0; i < layer.game.n; ++i) {
		const GameSpot *p = &layer.game.spot[i];
		if (p->what != what) continue;
		int x, y, z;
		place_of(p, &x, &y, &z);
		if (what == SKY_ROUND) {
			put32(list + n, round_of(p));
			n += 4;
		} else if (what == SKY_BATTERY) {
			list[n++] = (uint8_t)k;
			list[n++] = 0xFF;
			n += put_place(list + n, x, y, z);
		} else {
			/* (MegaMan on its panel's middle is in the middle of what presses it) */
			const uint8_t head[4] = { 5, BN6_SWITCH_OBJECT };
			n = scene_bytes(list, n, head, sizeof head);
			put32(list + n, (uint32_t)(x - 7) << 16);
			put32(list + n + 4, (uint32_t)(y + 7) << 16);
			put32(list + n + 8, (uint32_t)z << 16);
			put32(list + n + 12, 0);
			n += 16;
		}
		++k;
	}
	if (what == SKY_ROUND) {
		put32(list + n, 0);
		return n + 4;
	}
	list[n++] = 0xFF;
	list[n++] = (uint8_t)k;
	return n;
}

static uint32_t list_of(int what) {
	uint8_t list[0x14 * GAME_SPOTS + 4];
	return mapslot_alloc(list, pieces(what, list));
}

/* He meets MegaMan, or MegaMan has him: then he goes out like a lookout,
 * his own map object fading him */
static uint32_t met_scene(void) {
	uint8_t s[40] = { BN6_CS_SOUND, 0xBC, 0 };
	uint32_t behind = mapslot_alloc(s, scene_met(s, scene_word(s, 3, BN6_CS_CALL, BN6_GAZE_BLINK), BLACKOUT_MET_FLAG));
	/* (two frames for note_meeting to say which) */
	int n = scene_bytes(s, 0, (const uint8_t[]){ BN6_CS_PLAYER, 0, BN6_CS_PAUSE, 0xFF, 2 }, 5);
	n = scene_flag(s, n, BN6_CS_IF_FLAG, BLACKOUT_BEHIND_FLAG);
	put32(s + n, behind);
	return behind ? mapslot_alloc(s, scene_met(s, scene_seen(s, n + 4, mark), BLACKOUT_MET_FLAG)) : 0;
}

bool blackout_install(int group, int number) {
	if (layer.game.kind != GAME_BLACKOUT) return true;
	static const uint8_t none[8] = { 0 };
	/* (mov pc, lr in place of the class's own dark, its two calls'; nops for
	 * the patrols begun afresh, which would bring the beaten back; and
	 * ldrb r0, [r6, #7]; tst r0, r0: he stands while blackout_hold says so) */
	static const uint8_t back[2] = { 0xF7, 0x46 }, nops[4] = { 0xC0, 0x46, 0xC0, 0x46 }, held[4] = { 0xF0, 0x79, 0x00, 0x42 };
	uint32_t rounds = list_of(SKY_ROUND), batteries = list_of(SKY_BATTERY), switches = list_of(SKY_SWITCH), exits = mapslot_alloc(none, sizeof none), met = met_scene();
	if (!rounds || !batteries || !switches || !exits || !met) return false;
	claims_begin("the blackout (blackout.c)");
	emu_write(BN6_BLACKOUT_MAPS, (const uint8_t[]){ (uint8_t)group, (uint8_t)number }, 2);
	emu_write32(BN6_BLACKOUT_PATROLS, rounds);
	emu_write32(BN6_BLACKOUT_BATTERIES, batteries);
	emu_write32(BN6_BLACKOUT_SWITCHES, switches);
	emu_write32(BN6_BLACKOUT_EXITS, exits);
	emu_write32(BN6_PATROL_SCENE_AT, met);
	emu_write(BN6_BLACKOUT_ON, back, sizeof back);
	emu_write(BN6_BLACKOUT_OFF, back, sizeof back);
	emu_write(BN6_BLACKOUT_AFRESH, nops, sizeof nops);
	emu_write(BN6_PATROL_STANDS_AT, held, sizeof held);
	claims_end();
	uint8_t enter[12];
	int n = scene_start(enter, 0, BN6_MS_CALL, BN6_BLACKOUT_ENTER);   /* (no random battles from here on) */
	enter[n++] = 0;
	return mapslot_scripts(group, number, enter, n, NULL, 0);
}

void blackout_begin(void) {
	flag_clear(BN6_FLAG_BLACKOUT_DONE);
	for (int f = BLACKOUT_MET_FLAG; f < BLACKOUT_USED_FLAG + BLACKOUT_BATTERIES; ++f) flag_clear(f);
	for (int i = 0; i < BLACKOUT_BATTERIES; ++i) flag_clear(BN6_FLAG_BATTERY + i);
	if (layer.game.kind == GAME_BLACKOUT) flag_set(BN6_FLAG_BLACKOUT_NEW);
	else if (emu_read8(BN6_COOK_KIND) == BN6_BLACKOUT_HUD) {
		/* (its HUD would come up again on the area's next guardian's layer) */
		static const uint8_t over[BN6_COOK_STATE_BYTES] = { 0 };
		emu_write(BN6_COOK_STATE, over, sizeof over);
	}
}

/* The first map object after slot *i of handler `kind`, 0 none; its first bytes in o */
static uint32_t next_thing(int kind, uint32_t *i, uint8_t o[0x18]) {
	while (*i < BN6_OW_OBJECT_SLOTS) {
		uint32_t at = BN6_OW_OBJECTS + (*i)++ * BN6_OW_OBJECT_BYTES;
		emu_read_bytes(at, o, 0x18);
		if ((o[0] & 1) && o[1] == kind) return at;
	}
	return 0;
}

static uint32_t patrol_at(int i) { return BN6_PATROL_STATE + BN6_PATROL_BYTES * (uint32_t)i; }
static int whole(uint32_t at) { return (int)emu_read32(at) >> 16; }
static bool gone(int i) { return flag_get(BN6_FLAG_PATROL + i); }

/* As he and MegaMan meet, whether it is MegaMan who has him: he came from
 * behind him, or unheard on a SneakRun */
static void note_meeting(void) {
	uint8_t o[0x18];
	uint32_t i = 0;
	while (next_thing(WALKS, &i, o)) {
		if (o[8] != MET || o[4] >= GAME_SPOTS) continue;
		int way = looked[o[4]], dx = bn6_player_x() - (int16_t)get16(o + 0x0E), dy = bn6_player_y() - (int16_t)get16(o + 0x12);
		int ahead = way & 1 ? dy : dx, aside = way & 1 ? dx : dy;
		if (way > 1) ahead = -ahead;
		if (bn6_sneaking() || (ahead < 0 && -ahead >= abs(aside))) flag_set(BLACKOUT_BEHIND_FLAG);
		else flag_clear(BLACKOUT_BEHIND_FLAG);
		return;
	}
	for (int k = 0; k < GAME_SPOTS; ++k) looked[k] = emu_read8(patrol_at(k) + 2) & 3;
}

static int count_of(int what) {
	int n = 0;
	for (int i = 0; i < layer.game.n; ++i) n += layer.game.spot[i].what == what;
	return n;
}

void blackout_hold(bool on) {
	for (int i = 0; i < count_of(SKY_ROUND); ++i) emu_write8(patrol_at(i) + BN6_PATROL_HELD, on);
}

int blackout_power(void) { return flag_get(BLACKOUT_BACK_FLAG) ? BLACKOUT_BACK : flag_get(BLACKOUT_OUT_FLAG) ? BLACKOUT_OUT : BLACKOUT_ON; }

void blackout_update(void) {
	/* (its gauge is the light's, for as long as there is only that) */
	emu_write8(BN6_BLACKOUT_HUD_OFF, blackout_power() != BLACKOUT_OUT);
	note_meeting();
	int left = count_of(SKY_BATTERY);
	bool news = false;
	for (int i = count_of(SKY_BATTERY) - 1; i >= 0; --i) {
		if (!flag_get(BN6_FLAG_BATTERY + i)) continue;
		--left;
		news |= !flag_get(BLACKOUT_USED_FLAG + i);
		flag_set(BLACKOUT_USED_FLAG + i);
	}
	if (!news) return;
	emu_write8(BN6_BLACKOUT_LIGHT, BLACKOUT_WHOLE);
	if (!left) flag_set(BLACKOUT_BACK_FLAG);
}

bool blackout_met(bool *behind) {
	*behind = flag_get(BLACKOUT_BEHIND_FLAG);
	return flag_get(BLACKOUT_MET_FLAG) && !emu_read32(BN6_CUTSCENE_POS);
}

void blackout_over(void) { flag_clear(BLACKOUT_MET_FLAG); }

bool blackout_due(void) { return layer.game.kind == GAME_BLACKOUT && layer.game.level && !flag_get(BLACKOUT_OUT_FLAG) && count_of(SKY_BATTERY) > 0; }

void blackout_out(void) {
	flag_set(BLACKOUT_OUT_FLAG);
	emu_write8(BN6_BLACKOUT_LIGHT, cross_trick(GAME_BLACKOUT) ? BLACKOUT_WHOLE : BLACKOUT_FIRST);
}

static bool switch_down(void) {
	uint8_t o[0x18];
	uint32_t i = 0;
	while (next_thing(BN6_SWITCH_OBJECT, &i, o))
		if (o[8] == PRESSED) return true;
	return false;
}

bool blackout_dark(void) {
	return layer.game.kind == GAME_BLACKOUT && blackout_power() == BLACKOUT_OUT && !switch_down();
}

int blackout_light(void) {
	int size = emu_read8(BN6_BLACKOUT_LIGHT);
	return size > BLACKOUT_WHOLE ? BLACKOUT_WHOLE : size < 1 ? 1 : size;
}

int blackout_reach(void) {
	static const uint8_t reach[BLACKOUT_WHOLE] = { 36, 50, 66, 84, 104 };
	return reach[blackout_light() - 1];
}

void blackout_dim(void) {
	int size = blackout_light();
	if (size > 1 && !cross_trick(GAME_BLACKOUT)) emu_write8(BN6_BLACKOUT_LIGHT, (uint8_t)(size - 1));
}

/* What stands on a panel shines from there, `up` its middle over the floor */
static Lamp lamp_on(int x, int y, int up, int reach) {
	Lamp l = { 0, 0, layer.level[y][x] ? layer.rise : 0, 0, up, reach };
	netmap_world(x, y, &l.x, &l.y);
	return l;
}

int blackout_lamps(Lamp out[BLACKOUT_LAMPS]) {
	int n = 0;
	for (int i = 0, battery = 0; i < layer.game.n; ++i) {
		const GameSpot *p = &layer.game.spot[i];
		if (p->what == SKY_SWITCH) out[n++] = lamp_on(p->x, p->y, 7, 20);
		if (p->what == SKY_BATTERY && !flag_get(BN6_FLAG_BATTERY + battery++)) out[n++] = lamp_on(p->x, p->y, 14, 16);
		if (p->what != SKY_ROUND || gone(i)) continue;
		/* (his lantern is in the hand he holds out, on the right of the
		 * screen where he walks up or down to it and on the left else) */
		uint32_t at = patrol_at(i);
		out[n++] = (Lamp){ whole(at + 8), whole(at + 12), whole(at + 16), (emu_read8(at + 2) & 3) < 2 ? 10 : -10, 22, 26 };
	}
	for (int i = 0; i < layer.nobj && n < BLACKOUT_LAMPS; ++i) {
		const NetObj *o = &layer.obj[i];
		bool pad = o->type == OBJ_WARP_IN || o->type == OBJ_EXIT, serves = o->type == OBJ_SHOP || o->type == OBJ_HEAL || o->type == OBJ_TRADER ||
			o->type == OBJ_BUGTRADER || o->type == OBJ_PROGRAMS || o->type == OBJ_GIFT;
		if (pad || serves) out[n++] = lamp_on((int)o->x, (int)o->y, pad ? 4 : 14, pad ? 30 : 28);
	}
	return n;
}

bool blackout_patrol(int i, int *x, int *y, int *way) {
	uint32_t at = patrol_at(i);
	*way = (emu_read8(at + 2) + 3) & 3;   /* (BN6's way back to DIR_*) */
	return !gone(i) && netmap_panel(whole(at + 8), whole(at + 12), x, y);
}

void blackout_describe(FILE *f) {
	static const char ways[4] = { 'E', 'S', 'W', 'N' };
	int away = 0, taken = 0;
	for (int i = 0, battery = 0; i < layer.game.n; ++i) {
		const GameSpot *p = &layer.game.spot[i];
		if (p->what == SKY_SWITCH) fprintf(f, "switch at %d %d\n", p->x, p->y);
		if (p->what == SKY_BATTERY) {
			bool got = flag_get(BN6_FLAG_BATTERY + battery++);
			fprintf(f, "battery %d at %d %d %s\n", battery, p->x, p->y, got ? "taken" : "there");
			taken += got;
		}
		if (p->what != SKY_ROUND) continue;
		int x = 0, y = 0, way;
		blackout_patrol(i, &x, &y, &way);
		fprintf(f, "walker %d from %d %d goes %c %d by %d at %d %d looks %c %s\n", i + 1, p->x, p->y, ways[p->dir & 3], p->reach[0], p->reach[1],
			x, y, ways[way], gone(i) ? "gone" : "there");
		away += gone(i);
	}
	fprintf(f, "walkers %d\nwalkersgone %d\nbatteries %d\nbatteriestaken %d\n", count_of(SKY_ROUND), away, count_of(SKY_BATTERY), taken);
	static const char *const states[] = { "on", "out", "back" };
	fprintf(f, "power %s\nswitched %s\nlight %d\n", states[blackout_power()], switch_down() ? "yes" : "no", blackout_light());
}
