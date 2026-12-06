/* aster_land.h. AsterLand (Central Town's map 0x01:04) as BN6 has it: its
 * door out to the town (its warp entry 1), the counter, the Request BBS on
 * the wall (BN6's own, its check 0xF6, the visit's requests posted on it:
 * request_bbs.c), its checks, and
 * BN6's Chip Trader, whose trade screen holds AsterLand's own prizes
 * (docs/rom/chips.md, Chip Traders), and home's shops (docs/world/home/home-shop.md, piece
 * 6): the counter's Order Service (its list sorted as BN6's folder editor
 * sorts, order_sort.c) and the SubChip seller beside it; in from the
 * town's warp 4. Its Number Trader is off: its codes are no secret, and
 * every run would take BN6's prizes from it (docs/world/home/asterland-and-academy.md). */
#include "aster_land.h"

#include <stdint.h>
#include <stdio.h>

#include "bn6.h"
#include "bn6_shop.h"
#include "emu.h"
#include "indoors.h"
#include "flags.h"
#include "frame_log.h"
#include "mapslot.h"
#include "order_sort.h"
#include "run.h"
#include "shop.h"
#include "town.h"
#include "trader.h"

#define SONG 0x04          /* BN6's for AsterLand, as for Lan's house */
#define DOOR_OUT 1
#define TOWN_DOOR 4        /* the town's warp entry into it */
#define MUSIC_SLOT 3       /* home's music slot (mapslot.h) */
#define NUMBER_TRADER 0xF9 /* its check */
#define NUMBER_TRADER_MAPS 0x08034E80u /* the map ids (u16, 0xFFFF ending) whose check 0xF9 BN6's Number Trader is: AsterLand's (bn6f dword_8034E80) */

static int front[2];       /* where Lan comes out in the town, before its door */
static bool front_ok;
static int numbers[4];     /* the Number Trader's check cells' bounds: x0, y0, x1, y1 */
static int orders = -1;    /* the Order Service's copies to order as the visit began */

bool aster_land_install(void) {
	uint32_t town = indoors_bn6_warps(ASTER_GROUP, 0);
	if (!town || !indoors_bn6_warps(ASTER_GROUP, ASTER_LAND)) return false;
	int x, y, face;
	indoors_dest(town, TOWN_DOOR, &x, &y, &face);   /* (in at its door) */
	mapslot_indoors(1);
	uint32_t list = indoors_take_over(ASTER_GROUP, ASTER_LAND, x, y, 1u << DOOR_OUT, MUSIC_SLOT, SONG);
	order_sort_words();
	mapslot_indoors(0);
	if (!list) return false;
	trader_home();
	aster_land_shops();
	/* (BN6's Number Trader on no map: its check then reads none, and the
	 * director says place_lines.c's word there) */
	emu_write32(NUMBER_TRADER_MAPS, 0xFFFFFFFFu);
	int nx, ny;
	if (!indoors_spot(ASTER_GROUP, ASTER_LAND, NUMBER_TRADER, &nx, &ny, numbers)) numbers[0] = numbers[2] = 0;
	/* (out where the planned town has its door) */
	int ox, oy, tx, ty;
	indoors_dest(indoors_bn6_warps(ASTER_GROUP, ASTER_LAND), DOOR_OUT, &ox, &oy, &face);
	if (town_is_home() && town_moved(ox, oy, &tx, &ty)) indoors_door_to(list, DOOR_OUT, tx, ty);
	else { tx = ox; ty = oy; }
	front[0] = tx;
	front[1] = ty;
	front_ok = true;
	return true;
}

/* (the counter's sold-out line where the order's list would order nothing:
 * kept as the visit begins and a few times a second, a chip the Chip
 * Trader gives being one the list then shows) */
static void order_none(void) {
	if (shop_order_orderable() == 0) flag_set(ORDER_NONE_FLAG);
	else flag_clear(ORDER_NONE_FLAG);
}

void aster_land_shops(void) {
	ShopItem subs[SHOP_MAX_ITEMS];
	shop_install(SHOP_SUBS_HOME, subs, shop_home_subs(run.depth, subs), true);
	orders = shop_order_install();
	order_none();
}

bool aster_land_front(int *x, int *y) {
	if (!front_ok) return false;
	*x = front[0];
	*y = front[1];
	return true;
}

bool aster_land_map(int group, int number) { return group == ASTER_GROUP && number == ASTER_LAND; }

bool aster_land_door(int *x, int *y) { return indoors_spot(ASTER_GROUP, ASTER_LAND, DOOR_OUT, x, y, NULL); }

static bool in(const int b[4], int x, int y) { return x >= b[0] && y >= b[1] && x < b[2] && y < b[3]; }

bool aster_land_number_trader(int x, int y) { return in(numbers, x, y); }


/* With the frame log on, each step of BN6's shop screen at the counter
 * in log.txt (the screen's course, its shop and rows): a freeze there
 * named by the last line, where a New 3DS froze buying chips (issue #933) */
static void counter_log(void) {
	static int was = -1;
	static unsigned frame;
	++frame;
	bool open = emu_read8(emu_read32(BN6_TOOLKIT)) == BN6_MODE_SHOP;
	int now = open ? emu_read8(BN6_SHOP_STATE) : -1;
	if (now == was) return;
	was = now;
	char line[160];
	if (!open) snprintf(line, sizeof line, "aster: the shop screen closed (frame %u)\n", frame);
	else snprintf(line, sizeof line, "aster: shop %d's screen at step 0x%02X, %d rows, %d copies left to order (frame %u)\n",
		(int)((emu_read32(BN6_SHOP_DESC) - BN6_SHOP_DESCS) / 16), now, emu_read16(BN6_SHOP_COUNT), shop_order_left(), frame);
	frame_log_note(line);
}

void aster_land_frame(void) {
	indoors_shut(1u << DOOR_OUT);
	counter_log();
	order_sort_frame();
	/* (an order made: the counter's word for the rest of the visit; looked
	 * for a few times a second, the list being long) */
	static int tick;
	if (++tick % 8) return;
	order_none();
	int left = shop_order_left();
	if (orders >= 0 && left >= 0 && left < orders) flag_set(HOME_ORDER_FLAG);
}
