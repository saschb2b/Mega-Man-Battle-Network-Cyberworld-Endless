/* Layer shops on the game's own shop screen: a shop's stock is rewritten in
 * the game's shop data, and its keeper opens it with ts_start_shop. */
#ifndef CW_SHOP_H
#define CW_SHOP_H

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

/* One stock entry in the game's format: kind 1 item (0x70 HPMemory, 0x80+
 * SubChips), 2 chip (code index, '*' is 26), 3 NaviCust program (code is
 * its color); stock 0xFF never runs out; price in hundreds of zenny. */
typedef struct {
	uint8_t kind, stock;
	uint16_t id;
	uint8_t code;
	uint16_t price;
} ShopItem;

#define SHOP_DEALER   0   /* shops the layers take over */
#define SHOP_PROGRAMS 3   /* (its keeper's face made the vendor's: shop_install) */
#define SHOP_SUBS_HOME 0x0F   /* home's: Central Town's SubChip seller */
#define SHOP_ORDER    0x12    /* ... and AsterLand's counter, the Order Service */
#define SHOP_MAX_ITEMS 8
/* A shop descriptor's currency (its u32 at +0, BN6_SHOP_DESCS): zenny, the
 * prices hundreds of it; BugFrags, the prices a count of them (BN6's shops
 * 6 and 7, Undernet 2's, and the NaviCust vendor's: docs/rom/) */
#define SHOP_ZENNY    0
#define SHOP_BUGFRAGS 1
/* An order made at AsterLand's counter this visit: one a visit (docs/
 * docs/world/home/home-shop.md), its keeper's script checks it. */
#define HOME_ORDER_FLAG 0x146B
#define ORDER_LEAST 1000   /* the Order Service's least price: a 500-zenny chip at twice a Net Dealer's (shop_order_install) */

/* SubChips (item ids, per the initial shops' prices: MiniEnrg 100 zenny,
 * FullEnrg 1000, SneakRun 500, Untrap 800, LocEnemy 7000, Unlocker 4000) */
#define SUB_MINI_ENERGY 0x80
#define SUB_FULL_ENERGY 0x81
#define SUB_SNEAK_RUN   0x82
#define SUB_UNTRAP      0x83
#define SUB_HALF_ENERGY 0x84   /* LocEnemy's slot, never sold in a run */
#define SUB_UNLOCKER    0x85   /* opens a purple Mystery Data (issue #41) */
#define ITEM_RUSH_FOOD  0x2C   /* calls Rush across a gap: as many held as its panels, one eaten (issue #14) */
#define ITEM_WWW_ID     0x44   /* opens the Undernet's skull doors, every one of a run (issue #47) */

/* The three heals share one sale. The PET and the second screen use the
 * same names. NULL for any other item. */
const char *shop_heal_name(int id);
bool shop_dealer_has_heal(void);
void shop_heal_frame(void);
void shop_home_new_act(void);

/* Writes the stock of shop `shop`; false before the game has set up its
 * data. `kept`: over a saved state's list in RAM, an entry it holds keeps
 * its stock there (what was bought stays bought). */
bool shop_install(int shop, const ShopItem *items, int n, bool kept);

/* A layer's stock at `depth` (the rng decides the picks): first two of
 * the hardest hitting chip of element `counter` (ELEM_*), or of any element
 * for -1 (a guardian with none), 0 for no such chip; with -1, a chip of
 * element `viruses` (ELEM_*, the act's viruses' weakness) second. */
int shop_dealer_stock(int depth, int counter, int viruses, ShopItem out[SHOP_MAX_ITEMS]);
/* The Net Dealer's price of one HPMemory at `depth`, in hundreds of zenny, as his list shows it (threat 3's half again
 * among it) */
int shop_hp_memory_price(int depth);
/* The chip a Net Dealer lists first at `depth` for the element `counter`
 * (-1: a guardian of none, the hardest hitter), as a layer's roll picks it
 * (the pacing report samples it); -1 for none found. */
int shop_dealer_answer(int depth, int counter, char *code);
int shop_program_stock(int depth, ShopItem out[SHOP_MAX_ITEMS]);
/* Whether MegaMan has had `program` in any run (profile.programs_found). */
bool shop_program_found(int program);
/* A start gift program. On a reroll exclude the first ShopItem id. */
void shop_pick_gift_program(ShopItem *out, int exclude);

/* Home's SubChip seller's stock at the visit before layer `depth`: the
 * keys the act ahead's locks want, then the useful SubChips. */
int shop_home_subs(int depth, ShopItem out[SHOP_MAX_ITEMS]);
/* BN6's Order Service as a run has it (docs/world/home/home-shop.md): each
 * chip's code the folder's where it comes in one, its price twice the Net
 * Dealers', the Library's chips owned as BN6 marks a chip it gives; and
 * the copies left to order, -1 before the game has set up its data. */
int shop_order_install(void);
int shop_order_left(void);
/* The copies its list can order, as BN6 makes the list as the screen
 * opens (BN6_ORDER_HELD_FLAGS): an entry whose chip one of BN6's three
 * flags holds, with stock left; -1 before the game has set up its data.
 * ORDER_NONE_FLAG is set while it is none (aster_land.c keeps it), which
 * the counter asks before the screen: BN6's ts_check_shop_stock counts
 * every entry's stock, the chips the list leaves out among them. */
int shop_order_orderable(void);
#define ORDER_NONE_FLAG 0x14F4

/* The shops the layers and home write, each entry's kind, id and code in
 * the core's ROM copy as in the shop data, where they are not (BN6's
 * screen empties a list the ROM's initial data does not hold whole: issue
 * #929): the entries set, each said in the log. */
int shop_keep_in_step(void);

/* BN6's shop screen, for a state (director_describe; tests/scenarios reads
 * them): `shoprows` the entries it lists, and of the one under the cursor
 * `price` as the screen shows it (zenny, or BugFrags) and `stock`; no line
 * off that screen, nothing changed */
void shop_describe(FILE *f);

#endif
