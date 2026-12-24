/* BN6's EvilSpirits on a layer (spirits.h). The last chapter's enter call
 * stands them from its tables, darkens the floor and starts its song; its
 * frame call opens the aim and plays a strike through. The tables get this
 * layer's map and places as their first floor, and the scene round the aim
 * is ours with a text archive of its own, so nothing of the chapter's
 * story runs (docs/rom/field-games.md). */
#include "spirits.h"

#include <stdlib.h>

#include "bn6.h"
#include "bn6_field_games.h"
#include "bn6_fields.h"
#include "bytes.h"
#include "claims.h"
#include "emu.h"
#include "flags.h"
#include "mapslot.h"
#include "net.h"
#include "net_spirits.h"
#include "netmap.h"
#include "scene_bytes.h"
#include "spirits_words.h"

#define BITE_PART 20   /* a bite takes this part of MegaMan's max HP for each level of the spirit's, never his last */
#define NEAR      4    /* the panels from one of them, each way, A opens the aim within */

static int bite;   /* the max HP the bites in the ROM's copy are for */

/* What the aim says */
static uint32_t words(void) {
	static TextArchive t;
	static uint8_t bytes[TEXT_ARCHIVE_MAX];
	ta_begin(&t);
	ta_spirits(&t);
	int len = ta_build(&t, bytes);
	return t.full || t.n != BN6_SPIRITS_LINES ? 0 : mapslot_alloc(bytes, len);
}

/* A strike, from the aim to the last word */
static uint32_t strike_scene(uint32_t says) {
	uint8_t s[24] = { BN6_CS_PLAYER, 0 };
	int n = scene_word(s, 2, BN6_CS_TEXTS, says);
	n = scene_bytes(s, n, (const uint8_t[]){ BN6_CS_PAUSE, 0xFF, 1 }, 3);
	n = scene_word(s, n, BN6_CS_CALL, BN6_SPIRITS_AIM);
	n = scene_bytes(s, n, (const uint8_t[]){ BN6_CS_PLAYER, 4, BN6_CS_END }, 3);
	return mapslot_alloc(s, n);
}

/* As the map is entered: the strikes' counter once, before a fresh field's
 * are counted into it. Random battles go on while they are out, which
 * BN6's call ends, and are over with them, which it doesn't know. */
static uint32_t enter_script(uint8_t *s, int *len) {
	int n = scene_flag(s, 0, BN6_MS_SET_FLAG, BN6_FLAG_NO_ENCOUNTERS);
	s[n++] = BN6_MS_COUNTER_OFF;
	s[n++] = 0;
	uint32_t quiet = mapslot_alloc(s, n);
	n = scene_start(s, 0, BN6_MS_CALL, BN6_SPIRITS_ENTER);
	n = scene_flag(s, n, BN6_MS_UNLESS_FLAG, BN6_FLAG_SPIRITS_UP);
	put32(s + n, quiet);
	n = scene_flag(s, n + 4, BN6_MS_CLEAR_FLAG, BN6_FLAG_NO_ENCOUNTERS);
	s[n++] = 0;
	uint32_t haunted = mapslot_alloc(s, n);
	n = scene_flag(s, 0, BN6_MS_UNLESS_FLAG, BN6_FLAG_SPIRITS_NEW);
	put32(s + n, haunted);
	n = scene_bytes(s, n + 4, (const uint8_t[]){ BN6_MS_COUNTER, 0 }, 2);
	*len = scene_word(s, n, BN6_MS_GOTO, haunted);
	return quiet && haunted ? quiet + 5 : 0;   /* (an end) */
}

/* ... and each frame: an A opens the aim near them alone */
static bool scripts(int group, int number) {
	uint8_t s[24], each[20];
	int n;
	uint32_t end = enter_script(s, &n);
	int m = scene_flag(each, 0, BN6_MS_UNLESS_FLAG, SPIRITS_NEAR_FLAG);
	put32(each + m, end);
	m = scene_start(each, m + 4, BN6_MS_CALL, BN6_SPIRITS_CHECK);
	each[m++] = 0;
	return end && mapslot_scripts(group, number, s, n, each, m);
}

/* Their places, BN6's four bytes each; (ox, oy) sets its tiles on the
 * layer's panels */
static uint32_t places(int ox, int oy) {
	uint8_t list[4 * (GAME_SPOTS + 1)];
	for (int i = 0; i < layer.game.n; ++i) {
		const GameSpot *p = &layer.game.spot[i];
		int wx, wy;
		netmap_world(p->x, p->y, &wx, &wy);
		list[4 * i] = (uint8_t)(((wx - 16 + ox) >> 5) + 0x80);
		list[4 * i + 1] = (uint8_t)(((wy - 16 + oy) >> 5) + 0x80);
		list[4 * i + 2] = (uint8_t)bn6_way(p->dir);
		list[4 * i + 3] = p->what;
	}
	put32(list + 4 * layer.game.n, 0xFFFF0000u);
	return mapslot_alloc(list, 4 * (layer.game.n + 1));
}

bool spirits_install(int group, int number) {
	bite = 0;
	if (layer.game.kind != GAME_SPIRITS) return true;
	int wx, wy;
	netmap_world(0, 0, &wx, &wy);
	int ox = -(wx - 16) & 31, oy = -(wy - 16) & 31;
	uint32_t says = words(), scene = says ? strike_scene(says) : 0, at = places(ox, oy);
	if (!scene || !at || !scripts(group, number)) return false;
	claims_begin("the spirits (spirits.c)");
	emu_write(BN6_SPIRITS_MAPS, (const uint8_t[]){ (uint8_t)group, (uint8_t)number }, 2);
	emu_write32(BN6_SPIRITS_LISTS, at);
	emu_write8(BN6_SPIRITS_COUNTS, (uint8_t)layer.game.n);
	emu_write(BN6_SPIRITS_USES, layer.game.strikes, 4);
	emu_write(BN6_SPIRITS_OFFSETS, (const uint8_t[]){ (uint8_t)ox, (uint8_t)oy }, 2);
	emu_write32(BN6_SPIRITS_SCENE_AT, scene);
	emu_write32(BN6_SPIRITS_PANS, BN6_SPIRITS_PAN_BACK);
	/* (movs r4, #1: a bite leaves him his last HP) */
	emu_write8(BN6_SPIRITS_LEAST_HP, 1);
	claims_end();
	return true;
}

void spirits_begin(void) {
	for (int f = SPIRITS_NEAR_FLAG; f <= SPIRITS_DONE_FLAG; ++f) flag_clear(f);
	flag_clear(BN6_FLAG_SPIRITS_ASKED);
	flag_clear(BN6_FLAG_SPIRITS_ASKED + 1);
	flag_clear(BN6_FLAG_SPIRITS_UP);
	if (layer.game.kind != GAME_SPIRITS) return;
	flag_set(BN6_FLAG_SPIRITS_UP);
	flag_set(BN6_FLAG_SPIRITS_NEW);
	flag_set(BN6_FLAG_SPIRITS_ARMED);
}

bool spirits_out(void) { return layer.game.kind == GAME_SPIRITS && flag_get(BN6_FLAG_SPIRITS_UP); }

bool spirits_stands(int i, int *x, int *y) {
	if (!spirits_out() || i >= layer.game.n || flag_get(BN6_FLAG_SPIRIT_GONE + i)) return false;
	*x = layer.game.spot[i].x;
	*y = layer.game.spot[i].y;
	return true;
}

int spirits_strikes(void) {
	int n = 0;
	for (uint32_t w = 0; w < 4; ++w) n += emu_read8(BN6_SPIRITS_USES_LEFT + w);
	return n;
}

int spirits_aims(void) {
	if (layer.game.kind != GAME_SPIRITS || !emu_read32(BN6_CUTSCENE_POS) || emu_read8(BN6_CUTSCENE) != BN6_SPIRITS_AIMS) return -1;
	return emu_read8(BN6_SPIRITS_WEAPON) & 3;
}

/* (the square of how far from MegaMan the i-th hovers) */
static int off(int i) {
	int wx, wy;
	netmap_world(layer.game.spot[i].x, layer.game.spot[i].y, &wx, &wy);
	wx -= bn6_player_x();
	wy -= bn6_player_y();
	return wx * wx + wy * wy;
}

/* ... of those a strike from panel (x, y) towards `dir` could take */
static int ahead(int x, int y, int dir) {
	int best = 0, sx, sy;
	for (int k = 0; k < 4; ++k) {
		int at[SOUL_REACH][2], n = emu_read8(BN6_SPIRITS_USES_LEFT + (uint32_t)k) ? layer_soul_reach(k, x, y, dir, at) : 0;
		for (int i = 0; n && i < layer.game.n; ++i) {
			bool hit = false;
			for (int j = 0; spirits_stands(i, &sx, &sy) && j < n; ++j) hit |= sx == at[j][0] && sy == at[j][1];
			if (hit && (!best || off(i) < best)) best = off(i);
		}
	}
	return best;
}

int spirits_ahead(void) {
	int x, y;
	if (!spirits_out() || !netmap_panel(bn6_player_x(), bn6_player_y(), &x, &y)) return 0;
	/* (facing a panel's corner he may strike to either side of it) */
	int face = emu_read8(BN6_PLAYER_FACING), a = ahead(x, y, (face / 2 + 3) & 3), b = face & 1 ? a : ahead(x, y, ((face + 7) / 2 + 3) & 3);
	return !a || (b && b < a) ? b : a;
}

static bool near_one(void) {
	int px, py, x, y;
	if (!netmap_panel(bn6_player_x(), bn6_player_y(), &px, &py)) return false;
	for (int i = 0; i < layer.game.n; ++i)
		if (spirits_stands(i, &x, &y) && abs(x - px) <= NEAR && abs(y - py) <= NEAR) return true;
	return false;
}

/* A bite by the spirit's level, of MegaMan's max HP */
static void bites(void) {
	int max = emu_read16(BN6_NAVI_MAX_HP);
	if (max == bite) return;
	bite = max;
	uint8_t hp[4] = { 0 };
	for (int l = 1; l < 4; ++l) hp[l] = (uint8_t)(max * l / BITE_PART > 255 ? 255 : max * l / BITE_PART);
	claims_begin("a spirit's bite (spirits.c)");
	emu_write(BN6_SPIRITS_BITE, hp, sizeof hp);
	claims_end();
}

/* The BugFrags they broke up into, one each, with what BN6 gives, one a
 * strike left */
static void reckon(void) { emu_write32(BN6_SPIRITS_PAY, emu_read32(BN6_SPIRITS_PAY) + (uint32_t)layer.game.n); }

void spirits_update(bool free) {
	if (!spirits_out()) {
		if (flag_get(SPIRITS_DONE_FLAG)) return;
		flag_set(SPIRITS_DONE_FLAG);
		reckon();
		return;
	}
	bites();
	bool near = free && near_one() && spirits_strikes() > 0;
	if (emu_read32(BN6_CUTSCENE_POS)) return;
	if (near) { flag_set(SPIRITS_NEAR_FLAG); return; }
	flag_clear(SPIRITS_NEAR_FLAG);
	flag_clear(BN6_FLAG_SPIRITS_ASKED);
	flag_clear(BN6_FLAG_SPIRITS_ASKED + 1);
}

bool spirits_met(void) { return flag_get(SPIRITS_NEAR_FLAG) && !flag_get(SPIRITS_SAID_FLAG); }

void spirits_describe(FILE *f) {
	static const char ways[4] = { 'E', 'S', 'W', 'N' };
	static const char *const weapons[4] = { "knife", "sword", "axe", "gun" };
	const SoulStrike *way;
	int left = 0;
	for (int i = 0; i < layer.game.n; ++i) {
		const GameSpot *p = &layer.game.spot[i];
		int x, y;
		bool there = spirits_stands(i, &x, &y);
		fprintf(f, "spirit %d at %d %d looks %c level %d\n", i + 1, p->x, p->y, ways[p->dir & 3], there ? emu_read8(BN6_SPIRITS_NOW + 8 * (uint32_t)i + 2) : 0);
		left += there;
	}
	int aims = spirits_aims();
	fprintf(f, "aim %s\n", aims < 0 ? "none" : weapons[aims]);
	fprintf(f, "spirits %d\nhaunted %d\nstrikes %d %d %d %d\n", left, spirits_out(), emu_read8(BN6_SPIRITS_USES_LEFT), emu_read8(BN6_SPIRITS_USES_LEFT + 1),
		emu_read8(BN6_SPIRITS_USES_LEFT + 2), emu_read8(BN6_SPIRITS_USES_LEFT + 3));
	for (int i = 0, n = layer_soul_way(&way); i < n; ++i)
		fprintf(f, "strike %d %s from %d %d to %c\n", i + 1, weapons[way[i].weapon & 3], way[i].x, way[i].y, ways[way[i].dir & 3]);
}
