/* lan_house.h. Lan's house (Central Town's map 0x01:01) and his room
 * (0x01:02) as BN6 has them (indoors.c): the house's front door to Central
 * Town and its stairs up (warp entries 1 and 3; 2 the bathroom's), the
 * room's stairs down (1) and the PC before the desk, jack-in point 0x40,
 * which BN6's own table sends to Lan's HP (docs/rom/world.md, Lan's HP),
 * with a line of its story's. */
#include "lan_house.h"

#include <stdint.h>

#include "indoors.h"
#include "mapslot.h"
#include "town.h"

#define FRONT_DOOR 1
#define STAIRS_UP 3          /* the house's */
#define STAIRS_DOWN 1        /* the room's */
#define PC_POINT 0x40
#define JACK_IN_FACE 1       /* +x in Lan's HP: out of the blue pad's alcove, the way on (BN6's faced the camera, session 73) */
#define HOUSE_DOORS (1u << FRONT_DOOR | 1u << STAIRS_UP)   /* (the bathroom's shut) */
/* The house's furniture between its front door and the stairs up, in world
 * units, found by walking into it: the shoe cabinet beside the door (its
 * front at y 32), the sofa past it (its front along y -24 from x -58 to its
 * end at x -1). The straight line from the door to the stairs runs into
 * both (sessions 72 and 73: about 3 calls each). While Lan stands in front
 * of them, short of the column up to the stairs that clears the sofa's
 * end, the way leads to a spot past that end first, straight up the screen
 * from the door (on its line, x + y -8). The spot lies a little beyond the
 * column, so the arrow holds steady as he reaches it. */
#define SOFA_FRONT_Y (-24)
#define SOFA_CLEAR_X 4
#define PAST_SOFA_X 8
#define PAST_SOFA_Y (-16)

static struct {
	bool read;
	uint32_t warps[3];        /* BN6's own lists: the town's, the house's, the room's */
	int pc_x, pc_y;           /* the middle of the PC's jack-in cells */
	int pc_box[4];            /* ... and their bounds: x0, y0, x1, y1 */
	int up_x, up_y;           /* ... of the house's stairs up */
	int door_x, door_y;       /* ... of its front door */
} L;

static bool read_spots(void) {
	if (L.read) return true;
	/* (BN6's lists, read before the run's first install takes the maps
	 * over) */
	for (int n = 0; n < 3; ++n)
		if (!(L.warps[n] = indoors_bn6_warps(LAN_HOUSE_GROUP, n))) return false;
	if (!indoors_spot(LAN_HOUSE_GROUP, LAN_ROOM, PC_POINT, &L.pc_x, &L.pc_y, L.pc_box) ||
		!indoors_spot(LAN_HOUSE_GROUP, LAN_HOUSE, STAIRS_UP, &L.up_x, &L.up_y, NULL) ||
		!indoors_spot(LAN_HOUSE_GROUP, LAN_HOUSE, FRONT_DOOR, &L.door_x, &L.door_y, NULL)) return false;
	L.read = true;
	return true;
}

bool lan_house_install(int to_group, int to_number, int x, int y) {
	if (!read_spots()) return false;
	int hx, hy, rx, ry, face;
	indoors_dest(L.warps[0], FRONT_DOOR, &hx, &hy, &face);   /* (in at the front door) */
	indoors_dest(L.warps[LAN_HOUSE], STAIRS_UP, &rx, &ry, &face);   /* (up the stairs) */
	mapslot_house(true);
	/* (the PC through the town's destination, Lan's plain "Jack in!": BN6's
	 * own, destination 1, runs a line of its story's that turns him back,
	 * "Lan,let's check out the town first!") */
	uint32_t house = indoors_take_over(LAN_HOUSE_GROUP, LAN_HOUSE, hx, hy, HOUSE_DOORS, 1, LAN_HOUSE_SONG);
	bool ok = house && indoors_take_over(LAN_HOUSE_GROUP, LAN_ROOM, rx, ry, 1u << STAIRS_DOWN, 2, LAN_HOUSE_SONG) &&
		mapslot_jack_in(LAN_HOUSE_GROUP, LAN_ROOM, to_group, to_number, x, y, JACK_IN_FACE);
	mapslot_house(false);
	/* (out of the front door where the planned town has it: BN6's place is
	 * the original's) */
	const TownInfo *ti = town_info();
	if (ok && town_is_home()) indoors_door_to(house, FRONT_DOOR, ti->start_x, ti->start_y);
	return ok;
}

bool lan_house_map(int group, int number) { return group == LAN_HOUSE_GROUP && (number == LAN_HOUSE || number == LAN_ROOM); }

void lan_room_start(int *x, int *y, int *face) {
	*x = *y = *face = 0;
	if (read_spots()) indoors_dest(L.warps[LAN_HOUSE], STAIRS_UP, x, y, face);
}

bool lan_house_goal(int number, int *x, int *y) {
	if (!read_spots()) return false;
	if (number == LAN_ROOM) { *x = L.pc_x; *y = L.pc_y; return true; }
	if (number == LAN_HOUSE) { *x = L.up_x; *y = L.up_y; return true; }
	return false;
}

bool lan_house_way(int number, int px, int py, int *x, int *y) {
	if (!lan_house_goal(number, x, y)) return false;
	if (number == LAN_HOUSE && py > SOFA_FRONT_Y && px < SOFA_CLEAR_X) { *x = PAST_SOFA_X; *y = PAST_SOFA_Y; }
	return true;
}

bool lan_house_door(int *x, int *y) {
	if (!read_spots()) return false;
	*x = L.door_x;
	*y = L.door_y;
	return true;
}

/* (BN6 cuts the corner cells across: R on their outer half is no jack-in,
 * docs/rom/net-maps.md) */
bool lan_room_on_pc(int x, int y) {
	enum { CELL = 8 };
	if (!read_spots()) return false;
	const int *b = L.pc_box;
	if (x < b[0] || y < b[1] || x >= b[2] || y >= b[3]) return false;
	return !((x < b[0] + CELL || x >= b[2] - CELL) && (y < b[1] + CELL || y >= b[3] - CELL));
}

static int clamp(int v, int lo, int hi) { return v < lo ? lo : v > hi ? hi : v; }

/* (the spot a cell in from the cells' ends, where its row allows: BN6's
 * real-world triggers have their corner cells cut, docs/rom/net-maps.md) */
int lan_room_pc_near(int x, int y, int *cx, int *cy) {
	if (!read_spots()) return -1;
	const int *b = L.pc_box;
	int in = b[2] - b[0] >= 24 ? 12 : 4;
	*cx = clamp(x, b[0] + in, b[2] - in);
	*cy = clamp(y, b[1] + 4, b[3] - 4);
	int dx = clamp(x, b[0], b[2] - 1) - x, dy = clamp(y, b[1], b[3] - 1) - y;
	return dx * dx + dy * dy;
}

void lan_house_frame(int number) {
	if (number == LAN_HOUSE) indoors_shut(HOUSE_DOORS);
	else if (number == LAN_ROOM) indoors_shut(1u << STAIRS_DOWN);
}
