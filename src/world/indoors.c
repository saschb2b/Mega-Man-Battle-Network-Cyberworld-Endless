/* indoors.h. A place of home is BN6's own map as it stands: its tiles,
 * walls, furniture (its map objects), checks and doors; the run's people
 * in it and none of BN6's, no map scripts (they run the story), its own
 * warp list in which BN6's doors that stay open are copied and every other
 * entry leads back to where Lan comes in. */
#include "indoors.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "area_src.h"
#include "bn6.h"
#include "emu.h"
#include "flags.h"
#include "friends.h"
#include "job_words.h"
#include "looks_routes.h"
#include "mom.h"
#include "npc.h"
#include "order_looks.h"
#include "place_lines.h"
#include "scripts.h"
#include "shop.h"
#include "story.h"
#include "text.h"

/* BN6's lists, as read before the maps were taken over */
#define LISTS 24
static struct { int group, number; uint32_t list; } bn6[LISTS];
static int nbn6;

uint32_t indoors_bn6_warps(int group, int number) {
	for (int i = 0; i < nbn6; ++i) if (bn6[i].group == group && bn6[i].number == number) return bn6[i].list;
	uint32_t list = mapslot_warps(group, number);
	if (!list || nbn6 >= LISTS) return list;
	bn6[nbn6].group = group;
	bn6[nbn6].number = number;
	bn6[nbn6++].list = list;
	return list;
}

void indoors_dest(uint32_t list, int entry, int *x, int *y, int *face) {
	uint32_t e = list + 16u * (uint32_t)(entry - 1);
	*x = (int32_t)emu_read32(e + 4) >> 16;
	*y = (int32_t)emu_read32(e + 8) >> 16;
	*face = emu_read8(e + 3);
}

/* (CYBERWORLD_TOWN_DEBUG: each trigger value's cells' bounds) */
static void debug_triggers(int group, int number) {
	AreaSrc a;
	if (!getenv("CYBERWORLD_TOWN_DEBUG") || !area_src_load(group, number, &a)) return;
	for (int v = 1; v < 256; ++v) {
		int n = 0, b[4] = { 1 << 20, 1 << 20, -(1 << 20), -(1 << 20) }, z = 0, h = 0, ty = 0;
		for (int i = 0; i < a.nsec[3]; ++i) {
			const CoordCell *c = &a.sec[3][i];
			if (c->value != v) continue;
			if (!n) { z = c->z; h = c->height; ty = c->type; }
			++n;
			if (c->x < b[0]) b[0] = c->x;
			if (c->y < b[1]) b[1] = c->y;
			if (c->x > b[2]) b[2] = c->x;
			if (c->y > b[3]) b[3] = c->y;
		}
		if (n) fprintf(stderr, "indoors %02x:%02x trigger %02x: %d cells %d,%d to %d,%d (z %d h %d type %x)\n", group, number, v, n, b[0], b[1], b[2], b[3], z, h, ty);
	}
	area_src_free(&a);
}

/* one's talk: a shop's keeper's greeting and screen (one order a visit at
 * the Order Service, MegaMan's colors beside it), an asker's request, or their words (the game's
 * people of list 5 have their sprite's face less 0x20) */
static int person_script(TextArchive *t, const PlaceFolk *p) {
	int face = p->folk.sprite - 0x20, shop = p->shop - 1;
	/* (AsterLand's clerk sells MegaMan's colors beside his orders while
	 * the profile lacks one: order_looks.h) */
	int offer[LOOKS_SHOP_COUNT], n = shop == SHOP_ORDER ? looks_shop_offer(offer) : 0;
	if (n) return order_looks_script(t, shop, face, p->folk.words, place_order_closed, offer, n);
	bool copied = shop == SHOP_SUBS_HOME && story_told(CAMP_TYPED) && !story_told(CAMP_ALBUM);
	if (p->shop) return ta_counter(t, shop, face, copied ? place_copied_shop : p->folk.words, shop == SHOP_ORDER ? HOME_ORDER_FLAG : -1, place_order_closed, place_sold_out);
	return job_script(t, p->asker - 1, face, p->folk.words);
}

/* the keepers behind counters as installed, whose talk A at the counter's
 * front runs (indoors_counter) */
#define KEEPERS 4
static struct { int group, number, x, y, front, script; uint32_t archive; } keeper[KEEPERS];
static int nkeepers;

/* a settling Bring asker keeps a text archive of its own, rewritten in place
 * whenever the Pack changes during the visit (an archived chip ordered at
 * AsterLand's counter, or moved out of a folder: issue #1097) */
#define BRING_TEXT 2048
static struct { int group, number, asker, face; uint32_t text; const char *plain; } bring_npc;

static bool is_bring_settler(const PlaceFolk *p) {
	int a = p->asker - 1;
	return a >= 0 && a < JOB_ASKERS && job_talk[a].mode == JOB_TALK_SETTLE && job_talk[a].job.kind == JOB_BRING;
}

void indoors_bring_refresh(void) {
	if (!bring_npc.text) return;
	static TextArchive t;
	static uint8_t out[TEXT_ARCHIVE_MAX];
	ta_begin(&t);
	ta_script(&t);
	uint8_t on[] = { 0xF0, 0x00, 0 };   /* ts_jump to the entry script */
	int at = t.len + 2;
	ta_bytes(&t, on, sizeof on);
	int to = job_script(&t, bring_npc.asker, bring_npc.face, bring_npc.plain);
	if (at < TEXT_MAX_BYTES) t.buf[at] = (uint8_t)to;
	int n = ta_build(&t, out);
	if (n > 0 && n <= BRING_TEXT) emu_write(bring_npc.text, out, (size_t)n);
}

static void keeper_note(int group, int number, const PlaceFolk *p, uint32_t archive, int script) {
	for (int i = 0; i < nkeepers; ++i)
		if (keeper[i].group == group && keeper[i].number == number && keeper[i].x == p->folk.x && keeper[i].y == p->folk.y) {
			keeper[i].archive = archive;
			keeper[i].script = script;
			return;
		}
	if (nkeepers >= KEEPERS) return;
	keeper[nkeepers].group = group;
	keeper[nkeepers].number = number;
	keeper[nkeepers].x = p->folk.x;
	keeper[nkeepers].y = p->folk.y;
	keeper[nkeepers].front = p->counter;
	keeper[nkeepers].archive = archive;
	keeper[nkeepers++].script = script;
}

/* the people of map (group, number) (place_lines.c) into `npcs`, their
 * words in a text archive of their own, written where allocation is */
static void people(int group, int number, NpcList *npcs) {
	if (bring_npc.text && bring_npc.group == group && bring_npc.number == number) bring_npc.text = 0;
	static TextArchive text;
	ta_begin(&text);
	int who[MAX_FOLK], script[MAX_FOLK], n = 0;
	/* (an asker's talk is several scripts, job_words.c) */
	for (int i = 0; i < place_nfolk && n < MAX_FOLK; ++i)
		if (place_folk[i].group == group && place_folk[i].number == number) {
			who[n] = i;
			script[n++] = is_bring_settler(&place_folk[i]) ? -1 : person_script(&text, &place_folk[i]);
		}
	uint32_t words = n ? ta_commit(&text) : 0;
	for (int k = 0; k < n && words && npcs->n < 16; ++k) {
		const PlaceFolk *p = &place_folk[who[k]];
		const Folk *f = &p->folk;
		if (!npc_need_sprite(npcs, f->cat, f->sprite)) continue;
		uint32_t arch = words;
		int sc = script[k];
		if (sc < 0) {
			static const uint8_t empty[BRING_TEXT] = { 2, 0, 0xE6 };
			bring_npc.text = mapslot_alloc(empty, (int)sizeof empty);
			bring_npc.group = group;
			bring_npc.number = number;
			bring_npc.asker = p->asker - 1;
			bring_npc.face = f->sprite - 0x20;
			bring_npc.plain = f->words;
			indoors_bring_refresh();
			arch = bring_npc.text;
			sc = 0;
		}
		if (!arch) continue;
		npcs->script[npcs->n++] = p->counter ? npc_counter_talker(f->cat, f->sprite, f->x, f->y, 0, f->face, arch, sc, 0, p->counter)
			: npc_talker(f->cat, f->sprite, f->x, f->y, 0, f->face, arch, sc, -1, false);
		if (p->counter) keeper_note(group, number, p, arch, sc);
	}
}

/* (how far along the counter, either way, and how far before its front A
 * still reaches a keeper, the nearest where two reach: BN6's own reach
 * answered AsterLand's clerk from 8 units of its 60, and a playtester faced
 * the counter from four places and got the showcase's text, session 69;
 * at 14 and 16, from a step before it, where the counter looks close in the
 * isometric view, he got nothing again, session 70) */
#define COUNTER_REACH 16
#define COUNTER_DEEP 32

bool indoors_counter(int group, int number, int x, int y, uint32_t *archive, int *script) {
	int best = -1;
	for (int i = 0; i < nkeepers; ++i) {
		if (keeper[i].group != group || keeper[i].number != number || !keeper[i].archive) continue;
		if (abs(x - keeper[i].x) > COUNTER_REACH || y <= keeper[i].y || y > keeper[i].y + keeper[i].front + COUNTER_DEEP) continue;
		if (best < 0 || abs(x - keeper[i].x) < abs(x - keeper[best].x)) best = i;
	}
	if (best < 0) return false;
	*archive = keeper[best].archive;
	*script = keeper[best].script;
	return true;
}

uint32_t indoors_take_over(int group, int number, int x, int y, unsigned keep, int song_k, int song) {
	debug_triggers(group, number);
	uint32_t from = indoors_bn6_warps(group, number);
	NpcList npcs;
	memset(&npcs, 0, sizeof npcs);
	people(group, number, &npcs);
	npcs.objects = mapslot_objects(group, number);
	npc_objects_sprites(&npcs);
	friends_indoors(&npcs, group, number);
	mom_indoors(&npcs, group, number);
	if (!from || !mapslot_install(group, number, &npcs, NULL, 0)) return 0;
	uint32_t list = mapslot_own_warps(group, number, x, y, 1);
	if (!list) return 0;
	for (int e = 1; e <= 16; ++e) if (keep >> e & 1) mapslot_copy_warp(list, e, from, e);
	return mapslot_music_home(song_k, group, number, song) ? list : 0;
}

void indoors_door_to(uint32_t list, int entry, int x, int y) {
	if (!list || entry < 1 || entry > 16) return;
	emu_write32(list + 16u * (uint32_t)(entry - 1) + 4, (uint32_t)x << 16);
	emu_write32(list + 16u * (uint32_t)(entry - 1) + 8, (uint32_t)y << 16);
}

bool indoors_spot(int group, int number, int value, int *x, int *y, int *box) {
	AreaSrc a;
	if (!area_src_load(group, number, &a)) return false;
	long sx = 0, sy = 0;
	int n = 0, b[4] = { 1 << 20, 1 << 20, -(1 << 20), -(1 << 20) };
	for (int i = 0; i < a.nsec[3]; ++i) {
		const CoordCell *c = &a.sec[3][i];
		if (c->value != value) continue;
		sx += c->x + 4; sy += c->y + 4; ++n;
		if (c->x < b[0]) b[0] = c->x;
		if (c->y < b[1]) b[1] = c->y;
		if (c->x + 8 > b[2]) b[2] = c->x + 8;
		if (c->y + 8 > b[3]) b[3] = c->y + 8;
	}
	area_src_free(&a);
	if (!n) return false;
	*x = (int)(sx / n);
	*y = (int)(sy / n);
	if (box) memcpy(box, b, sizeof b);
	return true;
}

void indoors_shut(unsigned keep) {
	for (int e = 1; e <= 15; ++e) if (!(keep >> e & 1)) flag_set(BN6_FLAG_WARP_OFF + e);
}
