/* BN6's lookouts on a layer (lookouts.h). The class's enter call stands
 * them from its tables, its map object turns them, draws the bracket and
 * tells what it sees; the tables get this layer's map and places, and its
 * two scenes are ours, so nothing of the class's story runs
 * (docs/rom/field-games.md, EraseMan's class). */
#include "lookouts.h"

#include <string.h>

#include "bn6.h"
#include "bn6_field_games.h"
#include "bytes.h"
#include "claims.h"
#include "emu.h"
#include "flags.h"
#include "layer_objs.h"
#include "mapslot.h"
#include "net.h"
#include "netmap.h"

/* Frames he keeps his line and turns from it, an even beat: a run (B)
 * takes MegaMan across four panels in 64 of them, a walk in 128. */
#define WAIT 88

static bool mark;   /* the mark over one who sees MegaMan has its sprite's room */

void lookouts_sprites(NpcList *npcs) {
	mark = layer.game.kind == GAME_LOOKOUTS && npc_need_sprite(npcs, 7, BN6_GAZE_MARK_SPRITE);
}

/* His panel's way (DIR_*) as BN6 counts them */
static int way_of(int dir) { return (dir + 1) % 4; }

static int put_call(uint8_t *s, int n, int op, uint32_t fn) {
	s[n] = (uint8_t)op;
	put32(s + n + 1, fn);
	return n + 5;
}

static int put_flag(uint8_t *s, int n, int op, int flag) {
	s[n] = (uint8_t)op;
	s[n + 1] = 0xFF;
	put16(s + n + 2, (uint32_t)flag);
	return n + 4;
}

/* He has seen MegaMan: they face each other, his mark, his sound. MegaMan
 * is let go two frames after the flag, once lookouts_call has ended the
 * look: held, he stood there for good after the battle; let go with it, he
 * was seen again. */
static uint32_t seen_scene(void) {
	uint8_t s[32] = { BN6_CS_PLAYER, 0 };
	int n = put_call(s, 2, BN6_CS_CALL, BN6_GAZE_TURN);
	if (mark) n = put_call(s, n, BN6_CS_CALL, BN6_GAZE_MARK);
	else { s[n++] = BN6_CS_SOUND; s[n++] = BN6_GAZE_MARK_SOUND; s[n++] = 0; }
	s[n++] = BN6_CS_PAUSE; s[n++] = 0xFF; s[n++] = 24;
	n = put_flag(s, n, BN6_CS_SET_FLAG, LOOKOUT_SEEN_FLAG);
	s[n++] = BN6_CS_PAUSE; s[n++] = 0xFF; s[n++] = 2;
	s[n++] = BN6_CS_PLAYER; s[n++] = 4;
	s[n++] = BN6_CS_END;
	return mapslot_alloc(s, n);
}

/* MegaMan has him: he blinks out */
static uint32_t touched_scene(void) {
	uint8_t s[32] = { BN6_CS_PLAYER, 0, BN6_CS_SOUND, 0xBC, 0 };
	int n = put_call(s, 5, BN6_CS_CALL, BN6_GAZE_BLINK);
	s[n++] = BN6_CS_PAUSE; s[n++] = 0xFF; s[n++] = 24;
	n = put_flag(s, n, BN6_CS_CLEAR_FLAG, 0x1731);
	n = put_flag(s, n, BN6_CS_SET_FLAG, LOOKOUT_TOUCHED_FLAG);
	s[n++] = BN6_CS_PLAYER; s[n++] = 4;
	s[n++] = BN6_CS_END;
	return mapslot_alloc(s, n);
}

/* His record: his line, then a turn away and back, in an even beat a
 * player can count */
static uint32_t record_of(const GameSpot *p, int ox, int oy) {
	uint8_t r[BN6_GAZE_RECORD];
	memset(r, 0, sizeof r);
	int wx, wy;
	netmap_world(p->x, p->y, &wx, &wy);
	r[0] = (uint8_t)(((wx - 16 + ox) >> 5) + 0x80);
	r[1] = (uint8_t)(((wy - 16 + oy) >> 5) + 0x80);
	put16(r + 2, (uint32_t)way_of(p->dir));
	put16(r + BN6_GAZE_FIRST_WAIT, WAIT);
	r[6] = 0xFF;
	for (int d = 0; d < 4; ++d) {
		uint8_t *w = r + BN6_GAZE_WAYS + way_of(d) * BN6_GAZE_WAY;
		for (int to = 0; to < 4; ++to) {
			bool turns = p->reach[to] != GAME_BLIND && to != d && (d == p->dir || to == p->dir);
			w[way_of(to)] = turns ? 0x20 : 0;
			put16(w + 4 + 2 * way_of(to), WAIT);
		}
		w[12] = p->reach[d] == GAME_BLIND ? 0 : p->reach[d];
		w[13] = 0xFF;
	}
	return mapslot_alloc(r, sizeof r);
}

bool lookouts_install(int group, int number) {
	if (layer.game.kind != GAME_LOOKOUTS) return true;
	int wx, wy;
	netmap_world(0, 0, &wx, &wy);
	int ox = -(wx - 16) & 31, oy = -(wy - 16) & 31;
	uint8_t list[4 * (GAME_SPOTS + 1)];
	for (int i = 0; i < layer.game.n; ++i) put32(list + 4 * i, record_of(&layer.game.spot[i], ox, oy));
	put32(list + 4 * layer.game.n, 0);
	static const uint8_t none[8] = { 0 };
	uint32_t at = mapslot_alloc(list, 4 * (layer.game.n + 1)), exits = mapslot_alloc(none, sizeof none), seen = seen_scene(), touched = touched_scene();
	if (!at || !exits || !seen || !touched) return false;
	claims_begin("the lookouts (lookouts.c)");
	emu_write32(BN6_GAZE_LISTS, at);
	emu_write32(BN6_GAZE_EXITS, exits);
	emu_write(BN6_GAZE_OFFSETS, (const uint8_t[]){ (uint8_t)ox, (uint8_t)oy }, 2);
	emu_write(BN6_GAZE_MAPS, (const uint8_t[]){ (uint8_t)group, (uint8_t)number }, 2);
	emu_write8(BN6_GAZE_SPRITE, (uint8_t)layer_objs_bystander);
	emu_write32(BN6_GAZE_SEEN_AT1, seen);
	emu_write32(BN6_GAZE_SEEN_AT2, seen);
	emu_write32(BN6_GAZE_TOUCHED_AT1, touched);
	emu_write32(BN6_GAZE_TOUCHED_AT2, touched);
	/* (MegaMan walking into him touches him too, not his A alone: he is no
	 * wall, and MegaMan ran through him) */
	static const uint8_t any[4] = { 0x00, 0x28, 0xC0, 0x46 };   /* cmp r0, #0; nop */
	emu_write(BN6_GAZE_TOUCH_TEST, any, sizeof any);
	claims_end();
	/* (no random battles here: BN6 clears the flag as it enters a map) */
	uint8_t enter[16];
	int n = put_flag(enter, 0, BN6_MS_SET_FLAG, BN6_FLAG_NO_ENCOUNTERS);
	n = put_call(enter, n, BN6_MS_CALL, BN6_GAZE_ENTER);
	put32(enter + n, 0);
	n += 4;
	enter[n++] = 0;
	return mapslot_scripts(group, number, enter, n, NULL, 0);
}

void lookouts_begin(void) {
	flag_clear(BN6_FLAG_GAZE_DONE);
	flag_clear(BN6_FLAG_GAZE_BATTLE);
	flag_clear(LOOKOUT_SHOUT_FLAG);
	lookouts_over();
	for (int i = 0; i < 16; ++i) flag_clear(BN6_FLAG_GAZE_GONE + i);
}

static uint32_t count_of(int i) { return BN6_GAZE_STATE + BN6_GAZE_STANDS * (uint32_t)i + BN6_GAZE_COUNT; }

bool lookouts_call(bool *touched) {
	*touched = flag_get(LOOKOUT_TOUCHED_FLAG);   /* (his gone flag BN6's own touch has set) */
	if (!*touched && !flag_get(LOOKOUT_SEEN_FLAG)) return false;
	/* (who saw him, by his count as his scene began; back to nothing, or
	 * his next look has MegaMan again) */
	for (int i = 0; i < layer.game.n; ++i)
		if (emu_read8(count_of(i)) >= BN6_GAZE_SEES) {
			flag_set(BN6_FLAG_GAZE_GONE + i);
			emu_write8(count_of(i), 0);
		}
	return !emu_read32(BN6_CUTSCENE_POS);
}

void lookouts_over(void) {
	flag_clear(LOOKOUT_SEEN_FLAG);
	flag_clear(LOOKOUT_TOUCHED_FLAG);
}

void lookouts_blind(void) {
	for (int i = 0; i < layer.game.n; ++i)
		if (emu_read8(count_of(i)) < BN6_GAZE_SEES) emu_write8(count_of(i), 0);
}

void lookouts_describe(FILE *f) {
	static const char ways[4] = { 'E', 'S', 'W', 'N' };
	int away = 0;
	for (int i = 0; i < layer.game.n; ++i) {
		const GameSpot *p = &layer.game.spot[i];
		uint32_t at = BN6_GAZE_STATE + BN6_GAZE_STANDS * (uint32_t)i;
		bool gone = flag_get(BN6_FLAG_GAZE_GONE + i);
		int looks = (emu_read8(at) & 3) + 3;   /* (BN6's way back to DIR_*) */
		int side = 0;
		while (side < 3 && (side == p->dir || p->reach[side] == GAME_BLIND)) ++side;
		fprintf(f, "lookout %d at %d %d keeps %c %d turns %c %d looks %c seen %d %s\n", i + 1, p->x, p->y, ways[p->dir & 3], p->reach[p->dir & 3],
			ways[side], p->reach[side], ways[looks % 4], emu_read8(count_of(i)), gone ? "gone" : "there");
		away += gone;
	}
	fprintf(f, "lookouts %d\nlookoutsgone %d\n", layer.game.n, away);
}
