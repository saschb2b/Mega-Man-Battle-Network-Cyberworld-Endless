/* Save me a seat (docs/game/netcafe.md). The actors and their talk
 * probes are BN6 field objects, loaded on entering the room. */
#include "friends.h"
#include "cafe_wash.h"

#include <SDL.h>
#include <stdlib.h>
#include "academy.h"
#include "achievements.h"
#include "aster_land.h"
#include "lanhp.h"
#include "npc.h"
#include "rivals.h"
#include "save_blob.h"
#include "save.h"
#include "script_kit.h"

#define FRIEND_FILE "friends.sav"
#define FRIEND_PREVIEW "friends-preview.sav"   /* (its name while they were a development preview: read on where there is no other) */
#define FRIEND_MAGIC 0x31465243u

FriendProgress friendship;

static int bits(unsigned v) {
	int n = 0;
	for (; v; v &= v - 1) ++n;
	return n;
}

/* What is known of an Emblem's goal without having watched it */
static int emblem_value(int id) {
	int close = 0;
	for (int i = 0; i < FRIEND_COUNT; ++i) close += friendship.close[i] == 4;
	switch (id) {
	case AC_DUCKS: return friendship.party;
	case AC_CONFIDE: return close > 0;
	case AC_FIVE: return close;
	case AC_PLAYED: return bits(friendship.beaten);
	case AC_DRILL: return friendship.project[FRIEND_GUTS] >= CLUB_FRONT;
	case AC_RESCUE: return friendship.rescues > 0;
	case AC_TWELVE: return bits(friendship.home);
	default: return 0;
	}
}

void friends_load(void) {
	static const FriendEmblems store = { &friendship.emblems, &friendship.emblems_seen, emblem_value, friends_save, friends_load };
	if (!save_read_blob_upto(FRIEND_FILE, FRIEND_MAGIC, &friendship, sizeof friendship) &&
	    !save_read_blob_upto(FRIEND_PREVIEW, FRIEND_MAGIC, &friendship, sizeof friendship))
		friendship = (FriendProgress){ 0 };
	/* (before `home` was kept they came home one after the other) */
	if (friendship.rescues && !friendship.home) {
		friendship.home = (uint16_t)((1u << SDL_min(friendship.rescues, LOST_NAVIS)) - 1);
		friendship.brought = friendship.out = (uint8_t)((friendship.rescues - 1) % LOST_NAVIS + 1);
	}
	achievement_friends(&store);
}

bool friends_enabled(void) { return !save_slot_weekly(); }

void friends_save(void) {
	if (!friends_enabled()) return;
	achievements_refresh(false);
	save_write_blob(FRIEND_FILE, FRIEND_MAGIC, &friendship, sizeof friendship);
}

void friends_result(int foe, int version, int result) {
	if (!friends_enabled()) return;
	if (friendship.shared && friendship.follow == foe) {
		friendship.answer = (uint8_t)result;
		if (result == RIVAL_MEGAMAN_WON) achievement_earn(AC_COMFORT);
	}
	if (result == RIVAL_NAVI_WON) {
		friendship.lost = (uint8_t)foe;
		friendship.version = (uint8_t)version;
	} else if (friendship.lost == foe) friendship.lost = 0;
	else if (friendship.follow != foe) return;
	friends_save();
}

static bool day, note;
static int table[FRIEND_SEATS];
static const struct { int x, y, face; NpcGlance glance; } chairs[] = {
	{ -40, 24, 3, { 1, 128, 62 } }, { 112, 24, 3, { 5, 76, 91 } }, { 48, 64, 5, { 1, 160, 72 } }
};

void friends_prepare(bool daytime, bool invited) {
	note = invited;
	day = invited && daytime;
}

bool friends_invited(void) { return note; }
bool friends_day(void) { return day; }

bool friend_known(int who) {
	if (!friends_enabled() || who < 0 || who >= FRIEND_COUNT || friendship.walk < 2) return false;
	if (who == FRIEND_ROLL) return true;
	int outing = who == FRIEND_GUTS || who == FRIEND_MICK ? FRIEND_CLUB : FRIEND_STORE;
	return (friendship.visits & outing) != 0;
}

int friend_face(int who) {
	static const int faces[] = { FACE_ROLL, FACE_GUTS, FACE_GLIDE, FACE_MICK_NAVI, FACE_NAVI };
	return who >= 0 && who < FRIEND_COUNT ? faces[who] : FACE_PROG;
}

int friend_seated(int place) {
	return place >= 0 && place < FRIEND_SEATS ? table[place] : -1;
}

static bool has_news(int who) { return who == FRIEND_GUTS ? friendship.news : friendship.duty[who].news; }

static int sit(int n, int who) {
	for (int i = 0; i < n; ++i)
		if (table[i] == who) return n;
	if (n < FRIEND_SEATS && friend_known(who)) table[n++] = who;
	return n;
}

static void company(void) {
	int n = sit(0, friendship.seat - 1);
	/* Leave each pair a chance to meet at the other counter. */
	static const int order[] = { FRIEND_ROLL, FRIEND_GUTS, FRIEND_MICK, FRIEND_GLIDE, FRIEND_TAB };
	/* (whoever is just back from a dive with MegaMan has something to tell) */
	for (int news = 1; news >= 0; --news)
		for (int k = 0; k < FRIEND_COUNT; ++k) {
			int i = order[(friendship.turn + k) % FRIEND_COUNT];
			if (!news || has_news(i)) n = sit(n, i);
		}
	while (n < FRIEND_SEATS) table[n++] = -1;
}

static bool guest(NpcList *npcs, int list, int sprite, int x, int y, int face, int event) {
	if (npcs->n >= 16 || !npc_need_sprite(npcs, list, sprite)) return false;
	uint32_t archive = npc_trigger(FRIEND_FLAG + event);
	if (!archive) return false;
	uint32_t at;
	if (list == 6) {
		NpcTalk navi = { .category = list, .index = sprite, .x = x, .y = y, .anim = face, .archive = archive };
		NpcGlance glance = event ? chairs[event - 1].glance : (NpcGlance){ 7, 182, 38 };
		at = npc_social_talker(&navi, glance, event ? 0 : 12);
	} else at = npc_talker(list, sprite, x, y, 0, face, archive, 0, -1, false);
	if (!at) return false;
	npcs->script[npcs->n++] = at;
	return true;
}

bool friends_bus(NpcList *npcs, int x, int y) {
	return day && guest(npcs, 5, FACE_MAYL + 0x20, x, y, 5, FRIEND_BUS);
}

/* Both checks still work on a town plan with no room at the bus. */
int friends_check(TextArchive *text, int k, const char *line) {
	if (!day || (k != 5 && k != 9)) return ta_talk(text, line, FACE_NONE);
	int sc = ta_script(text);
	ta_flag_set(text, FRIEND_FLAG + (k == 5 ? FRIEND_BUS : FRIEND_BIRD));
	ta_end(text);
	return sc;
}

void friends_indoors(NpcList *npcs, int group, int number) {
	if (!day) return;
	if (group == ACADEMY_GROUP && number == ACADEMY_CLASS_6_1) {
		guest(npcs, 5, FACE_DEX + 0x20, -112, 28, 5, FRIEND_SCHOOL);
		guest(npcs, 5, FACE_MICK + 0x20, -132, 72, 7, FRIEND_SCHOOL);
	}
	if (group == ASTER_GROUP && number == ASTER_LAND)
		guest(npcs, 5, FACE_YAI + 0x20, -42, -24, 3, FRIEND_SHOP);
}

static bool cafe_guests(NpcList *npcs) {
	if (!guest(npcs, 6, FACE_PROG, CAFE_HOST_X, CAFE_HOST_Y, 3, 0)) return false;
	for (int i = 0; i < FRIEND_SEATS; ++i) {
		if (table[i] < 0) continue;
		if (!guest(npcs, 6, friend_face(table[i]), chairs[i].x, chairs[i].y, chairs[i].face, i + 1)) return false;
	}
	return true;
}

static bool washroom(uint32_t back, int cafe) {
	int number = lanhp_wash_number();
	NpcList empty = { 0 };
	if (!mapslot_install(LANHP_GROUP, number, &empty, NULL, 0)) return false;
	uint32_t door = mapslot_own_warps(LANHP_GROUP, number, WASH_START_X, WASH_START_Y, 7);
	if (!door) return false;
	mapslot_warp(back, LANHP_WASH_WARP, LANHP_GROUP, number, WASH_START_X, WASH_START_Y, 7);
	mapslot_warp(door, LANHP_WASH_WARP, LANHP_GROUP, cafe, CAFE_DOOR_X, CAFE_RETURN_Y, 3);
	return mapslot_music_home(10, LANHP_GROUP, number, 0x13);
}

bool friends_furnish(void) {
	int number = lanhp_cafe_number();
	if (number < 0) return true;
	company();
	NpcList npcs = { 0 };
	mapslot_cafe(true);
	bool ok = cafe_guests(&npcs) && mapslot_install(LANHP_GROUP, number, &npcs, NULL, 0);
	uint32_t back = ok ? mapslot_own_warps(LANHP_GROUP, number, CAFE_START, CAFE_EXIT_Y, 1) : 0;
	if (back) lanhp_cafe_link(back);
	ok = back && mapslot_music_home(9, LANHP_GROUP, number, 0x13) && washroom(back, number);
	mapslot_cafe(false);
	return ok;
}

bool friends_safe(int x, int y) {
	if (!cafe_floor(x >> 3, y >> 3) || hp_cafe_pad(x, y, true)) return false;
	for (int i = 0; i < FRIEND_SEATS; ++i)
		if (table[i] >= 0 && abs(x - chairs[i].x) < 14 && abs(y - chairs[i].y) < 14) return false;
	return true;
}
