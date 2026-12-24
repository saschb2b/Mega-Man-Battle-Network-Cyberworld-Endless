/* camp_way.h: the game sent to a scene's rooms and back, and what the
 * picture's drawing needs to know of where it stands. */
#include "camp_way.h"

#include "bn6.h"
#include "bn6_fields.h"
#include "bn6_pet.h"
#include "camp.h"
#include "camp_dreamt.h"
#include "camp_words.h"
#include "cinema.h"
#include "director.h"
#include "director_home.h"
#include "director_state.h"
#include "emu.h"
#include "gamecall.h"
#include "lan_house.h"
#include "mapslot.h"
#include "talk.h"

/* where MegaMan stood as it began (CAMP_BACK); and where Lan did as he
 * jacked in, which BN6 keeps anew on every way from the real world into the
 * net, the lab's too: its jack-out would set him down there */
enum { LANS_PLACE = 5 };   /* the words from BN6_SAVED_X: x, y, z, facing, map */
static struct { int group, number, x, y, z, face; uint32_t lan[LANS_PLACE]; bool away; } from;

/* the GBA's: the scroll of the map's layer, and the first palette colour, shown where no layer is */
#define SCROLL_X  0x04000014u
#define SCROLL_Y  0x04000016u
#define BACKDROP  0x05000000u
enum {
	SETTLE = 12,         /* frames in the room before anything shows */
	OUT_FRAMES = 24,     /* the picture going dark on the way there, and back up after it */
	BACK_FRAMES = 20,
};

/* Lan's house as he dreams of that breakfast, with all of them in it: set
 * so, and as it was again, from the lab, where the game is in none of its
 * rooms */
static bool fed;
bool camp_way_fed(void) { return fed; }
static void table(bool set) {
	if (set == fed) return;
	fed = set;
	home_mom_dreamt(set);
}

void camp_way_drop(void) { from.away = fed = false; }

static bool map_is(int group, int number) { return emu_read8(BN6_MAP_GROUP) == group && emu_read8(BN6_MAP_NUMBER) == number; }
bool camp_at_lans(void) { return camp.place == AT_HOME || camp.place == AT_HOUSE; }
static bool place_here(void) {
	if (camp_at_lans()) return map_is(LAN_HOUSE_GROUP, camp.place == AT_HOME ? LAN_ROOM : LAN_HOUSE);
	return camp.place == AT_NEST ? map_is(D.group, D.number) : camp_room_here();
}
/* (the lab's room is the game's map, the copy in the dark drawn over it) */
bool camp_in_lab(void) { return camp.place == AT_LAB || camp.place == AT_DARK; }
bool camp_here(void) { return camp_playing() && !camp.out && on_map() && place_here(); }

const char *director_place_name(void) {
	if (camp.scene == CAMP_DREAMS) return camp_word(READ_DREAMS);
	return camp_playing() && camp_in_lab() ? camp_word(READ_CAMP) : home_place_name();
}

/* ---- there ---- */

/* Lan's object out of the picture: the bit BN6's own scenes clear (bn6f
 * MakeOWPlayerInvisible), again each frame, as entering a map sets it */
void camp_lan_shown(bool on) {
	uint8_t flags = emu_read8(BN6_PLAYER);
	emu_write8(BN6_PLAYER, on ? flags | BN6_OBJECT_VISIBLE : flags & (uint8_t)~BN6_OBJECT_VISIBLE);
	/* (his PET's icon in the corner with him) */
	emu_write8(BN6_PET_ICON, on);
}

void camp_way_here(int place) {
	int x = bn6_player_x(), y = bn6_player_y();
	camp.place = place;
	camp.leap_u = CAMP_ROOM_U + x + y;
	camp.leap_v = CAMP_ROOM_V + (y - x) / 2;
	camp_cast_off();
	camp_pan_to(x, y, 0);
}

/* The game on its way to the room, the picture black till it is there */
static void enter_room(void) {
	camp.black = 256;
	emu_warp(CAMP_GROUP, CAMP_NUMBER, 0, 0, 1);
}

void camp_way_in(int then, int way) {
	from.group = emu_read8(BN6_MAP_GROUP);
	from.number = emu_read8(BN6_MAP_NUMBER);
	from.x = bn6_player_x();
	from.y = bn6_player_y();
	from.z = bn6_player_z();
	from.face = emu_read8(BN6_PLAYER_FACING);
	from.away = then == CAMP_BACK;
	for (unsigned i = 0; i < LANS_PLACE; ++i) from.lan[i] = emu_read32(BN6_SAVED_X + 4 * i);
	if (way == CAMP_FADE) { camp.out = OUT_FRAMES; cinema_input(CINEMA_HOLD); }
	else if (way == CAMP_BY_EXIT) mapslot_exit_to(CAMP_GROUP, CAMP_NUMBER, 0, 0, 1);
	else enter_room();
}

/* (MegaMan's map goes dark first) */
bool camp_way_going(void) {
	if (camp.out) {
		camp.black = 256 - camp_ease(--camp.out, OUT_FRAMES);
		if (!camp.out) enter_room();
		return true;
	}
	return !camp_here() || emu_read8(BN6_WARP_PENDING);
}

/* ---- from one of its places to the next ---- */

/* A part of the scene begins, in its place: what the last one had on the
 * lab's screens and its floor is gone */
static void clear_to(int place) {
	camp_song_ready();
	camp.place = place;
	camp.black = 256;
	camp.page = PAGE_NONE;
	camp.close = false;
	camp.alarm = camp.alarm_to = camp.hour_t = camp.copy_len = camp.speaks = camp.shake = 0;
	camp.cut = camp.city = camp.lamp = (CampRamp){ 0 };
	camp_cast_off();
}

/* To the lab at that hour, where a scene begins, back there from Lan's
 * room, or to another night (its window has the sky of the scene's first) */
static void to_lab(int hour) {
	bool away = !camp_in_lab();
	clear_to(AT_LAB);
	camp.light = hour == CAMP_NOW ? camp_hour() : hour;
	if (!away) return;
	camera_focus(0, 0, 0);
	enter_room();
}

/* To Lan's room, him in his bed: the game's own Lan stands beside it,
 * unseen till he is up. The room's song keeps out of it until the scene
 * plays it: BN6 starts none it takes for playing already. */
static void to_home(void) {
	clear_to(AT_HOME);
	camp.lan = LAN_ASLEEP;
	camp_pan_to(CAMP_BESIDE_X, CAMP_BESIDE_Y, 0);
	camera_focus(0, 0, 0);
	emu_warp(LAN_HOUSE_GROUP, LAN_ROOM, CAMP_BESIDE_X, CAMP_BESIDE_Y, CAMP_BESIDE_FACE);
	emu_write8(BN6_SONG_PLAYING, LAN_HOUSE_SONG);
}

/* Down from it into the house: the game's own Lan stands on its free
 * floor, unseen, and whoever is in the scene is the house's own (mom.h).
 * What plays goes on. */
static void to_house(void) {
	clear_to(AT_HOUSE);
	camp_pan_to(CAMP_KITCHEN_X, CAMP_KITCHEN_Y, 0);
	camera_focus(0, 0, 0);
	emu_warp(LAN_HOUSE_GROUP, LAN_HOUSE, CAMP_FLOOR_X, CAMP_FLOOR_Y, 3);
}

/* To the Nest, where the run's last guardian stood. Where the run is not
 * the one that ended there (an ending quit halfway, told again), he forms
 * in the dark. */
static void to_nest(void) {
	bool gone = camp.then != CAMP_TO_TITLE || !D.objs.guardian.navi;
	clear_to(gone ? AT_DARK : AT_NEST);
	camp.making = true;   /* (what comes after him: time enough from here) */
	if (gone) return;
	camp_pan_to(D.objs.guardian.x, D.objs.guardian.y, 0);
	camera_focus(0, 0, 0);
	emu_warp(D.group, D.number, D.objs.guardian.x, D.objs.guardian.y, 3);
}

bool camp_way_goes(const CampBeat *b) {
	if (camp.t == 1 && b->op == CB_ROOM) table(camp_dreamt() && camp.scene == CAMP_BREAKFAST && !camp.beat);
	if (camp.t) return camp.t >= SETTLE;
	switch (b->op) {
	case CB_ROOM: to_lab(b->a); return false;
	case CB_NEST: to_nest(); return false;
	case CB_HOME: to_home(); return false;
	default: to_house(); return false;
	}
}

/* ---- and back ---- */

void camp_way_back(void) { emu_warp_at(from.group, from.number, from.x, from.y, from.z, from.face); }

/* MegaMan back where he was: Lan is, too */
void camp_way_lan_back(void) {
	if (!from.away || !map_is(from.group, from.number) || !on_map() || emu_read8(BN6_WARP_PENDING)) return;
	for (unsigned i = 0; i < LANS_PLACE; ++i) emu_write32(BN6_SAVED_X + 4 * i, from.lan[i]);
	from.away = false;
}

/* The black after a scene: held till the game stands on the next map (Lan's
 * room again, where one looked back on it), then up from it (the title
 * draws its own) */
static void lift(void) {
	if (!camp.black || camp.then == CAMP_TO_TITLE) { camp.black = 0; return; }
	bool there = on_map() && !emu_read8(BN6_WARP_PENDING);
	camp.gone |= !there;
	if (!camp.gone || !there) return;
	camp.black = 256 - camp_ease(++camp.back, BACK_FRAMES);
}

int camp_morning(void) { return camp.morning && D.town && !D.home ? TOWN_DAWN : 0; }

/* Lan's room in that light: in its scene, and after it through its doors'
 * fades too, as the town's hour is (director_town.c), not under the PET's
 * menu */
static bool room_shows(void) {
	if (camp_playing()) return camp.here && camp.place == AT_HOME;
	return camp_morning() && main_mode() == BN6_MODE_GAME && emu_read8(BN6_GAMESTATE) != BN6_SUB_PET && map_is(LAN_HOUSE_GROUP, LAN_ROOM);
}

/* The scroll the picture was drawn with, near `at` (it wraps, the house's
 * after half as many rows as the others'): the camera's place a frame ago
 * while it moves */
static int drawn(uint32_t scroll, int at) { return at + ((emu_read16(scroll) - at + 128) & 255) - 128; }

/* World (0, 0) as the picture's drawing goes by it: the display's glass is
 * the lab's corner, the room's its own; the house has none */
static const struct { int16_t u, v; } corner[] = {
	[AT_LAB] = { SCI_LAB_W / 2 - SCI_LAB_GLASS_X, SCI_LAB_H / 2 - SCI_LAB_GLASS_Y }, [AT_NEST] = { 0, 0 }, [AT_DARK] = { 0, 0 },
	[AT_HOME] = { CAMP_ROOM_U, CAMP_ROOM_V }, [AT_HOUSE] = { 0, 0 },
};

void camp_see(void) {
	if (!camp_playing()) lift();
	camp.here = camp_here();
	camp.chat = emu_read8(BN6_CHATBOX) != 0;
	camp.voice = talk_voice();
	camp.room = room_shows();
	if (!camp.here && !camp.room) return;
	uint32_t cam = emu_read32(BN6_TOOLKIT + BN6_TOOLKIT_CAMERA);
	int x = (int32_t)emu_read32(cam + BN6_CAMERA_X) >> 16, y = (int32_t)emu_read32(cam + BN6_CAMERA_Y) >> 16;
	int at = camp.room ? AT_HOME : camp.place;
	camp.left = EMU_W / 2 - drawn(SCROLL_X, x + y) - corner[at].u;
	camp.top = EMU_H / 2 - drawn(SCROLL_Y, (y - x) / 2) - corner[at].v;
	camp.behind = emu_read16(BACKDROP) & 0x7FFF;
}
