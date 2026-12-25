/* home_places.h. Home's indoor places side by side: Lan's house and room
 * (lan_house.c), AsterLand (aster_land.c), the Cyber Academy (academy.c),
 * each BN6's own maps taken over (indoors.c). */
#include "home_places.h"

#include <stddef.h>

#include "academy.h"
#include "aster_land.h"
#include "area_src.h"
#include "bn6_fields.h"
#include "bn6_map.h"
#include "indoors.h"
#include "lan_house.h"
#include "npc.h"
#include "place_lines.h"

int home_places_at(int group, int number) {
	if (lan_house_map(group, number)) return number == LAN_ROOM ? HOME_PLACE_ROOM : HOME_PLACE_HOUSE;
	if (aster_land_map(group, number)) return HOME_PLACE_ASTER;
	if (academy_map(group, number)) return HOME_PLACE_ACADEMY;
	return HOME_PLACE_NONE;
}

bool home_places_install(int to_group, int to_number, int x, int y) {
	return lan_house_install(to_group, to_number, x, y) && aster_land_install() && academy_install();
}

void home_places_shops(void) { aster_land_shops(); }

const char *home_places_name(int group, int number) {
	static const char *const names[] = { NULL, "Lan's Room", "Lan's House", "AsterLand", "Cyber Academy" };
	return names[home_places_at(group, number)];
}

bool home_places_way(int group, int number, int *x, int *y) {
	switch (home_places_at(group, number)) {
	case HOME_PLACE_ROOM: case HOME_PLACE_HOUSE: return lan_house_way(number, bn6_player_x(), bn6_player_y(), x, y);
	case HOME_PLACE_ASTER: return aster_land_door(x, y);
	case HOME_PLACE_ACADEMY: return academy_way_out(number, x, y);
	default: return false;
	}
}

void home_places_frame(int group, int number) {
	int at = home_places_at(group, number);
	if (at == HOME_PLACE_HOUSE || at == HOME_PLACE_ROOM) lan_house_frame(number);
	else if (at == HOME_PLACE_ASTER) aster_land_frame();
	else if (at == HOME_PLACE_ACADEMY) academy_frame(number);
}

bool home_places_aster_front(int *x, int *y) { return aster_land_front(x, y); }

bool home_places_door(int group, int number, int *x, int *y) {
	return home_places_at(group, number) == HOME_PLACE_HOUSE && lan_house_door(x, y);
}

bool home_places_counter(int group, int number, int x, int y, int face, uint32_t *archive, int *script) {
	int dx, dy;
	npc_probe(face, &dx, &dy);
	/* (facing the counter, its front towards +y: not along it) */
	return dy < 0 && home_places_at(group, number) == HOME_PLACE_ASTER && indoors_counter(group, number, x + dx, y + dy, archive, script);
}

/* A check of BN6's own in Lan's house: its map, its value, and its eight
 * cells, read once, as it is first asked for. The TV's form two staggered
 * rows: a bounding box would catch the wall as well. */
typedef struct { int map, value, cells[8][2], count; } HouseCheck;
static bool on_check(HouseCheck *k, int x, int y) {
	if (!k->count) {
		AreaSrc a;
		if (!area_src_load(LAN_HOUSE_GROUP, k->map, &a)) return false;
		for (int i = 0; i < a.nsec[3] && k->count < 8; ++i) {
			const CoordCell *c = &a.sec[3][i];
			if (c->value != k->value) continue;
			k->cells[k->count][0] = c->x;
			k->cells[k->count++][1] = c->y;
		}
		area_src_free(&a);
	}
	for (int i = 0; i < k->count; ++i)
		if ((unsigned)(x - k->cells[i][0]) < 8 && (unsigned)(y - k->cells[i][1]) < 8) return true;
	return false;
}
static HouseCheck tv = { .map = LAN_HOUSE, .value = BN6_HOUSE_TV_CHECK }, bed = { .map = LAN_ROOM, .value = BN6_ROOM_BED_CHECK };

bool home_places_bed(int group, int number, int x, int y, int face) {
	int dx, dy;
	npc_probe(face, &dx, &dy);
	return group == LAN_HOUSE_GROUP && number == LAN_ROOM && on_check(&bed, x + dx, y + dy);
}

const char *home_places_check(int group, int number, int x, int y, int face, bool tv_playing) {
	int dx, dy;
	npc_probe(face, &dx, &dy);
	if (tv_playing && group == LAN_HOUSE_GROUP && number == LAN_HOUSE && on_check(&tv, x + dx, y + dy)) return place_tv;
	/* (the request board is BN6's own Request BBS, the visit's requests
	 * posted on it: request_bbs.c) */
	return aster_land_map(group, number) && aster_land_number_trader(x + dx, y + dy) ? place_number_trader : NULL;
}
