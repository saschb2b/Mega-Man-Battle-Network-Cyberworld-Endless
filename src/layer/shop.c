/* Shops, the layers' and home's (bn6f shop data; addresses in bn6.h and
 * docs/rom/).
 *
 * Each shop has a 16-byte descriptor (currency, keeper's text, offset into
 * the shop data, entries); the shop data itself lives in EWRAM, copied from
 * the ROM at a new game. The shop screen lists only entries that match the
 * ROM's, so a layer writes its stock to both. The initial shops (up to the
 * Chip Order list) hold the programs and SubChips a layer can offer. */
#include "shop.h"

#include "bn6.h"
#include "chip_pool.h"
#include "chips.h"
#include "emu.h"
#include "flags.h"
#include "game.h"
#include "data.h"
#include "loot.h"
#include "loot_souls.h"
#include "save.h"
#include "navicust.h"
#include "net.h"
#include "pacing.h"
#include "rom.h"
#include "run.h"
#include "text.h"
#include "trader.h"

#define ORDER_SHOP SHOP_ORDER   /* the Chip Order list: one entry per chip */

static uint32_t desc(int shop) { return BN6_SHOP_DESCS + (uint32_t)shop * 16; }

/* An entry of the initial shops as the player's ROM has it (the core's
 * copy carries the layers' stock), so the picks and their prices never
 * depend on the layers built before. */
static void read_item(uint32_t a, ShopItem *it) {
	uint32_t o = a - 0x08000000u;
	it->kind = R.data[o];
	it->stock = R.data[o + 1];
	it->id = rom_u16(o + 2);
	it->code = R.data[o + 4];
	it->price = rom_u16(o + 6);
}

/* The NaviCust vendor's shop window with her own face: BN6's shop 3 is
 * kept by the orange technician navi (face 0x42), and the window showed
 * him beside her chat's GirlNavi (0x45) and her sprite on the map (a
 * playtester asked twice, sessions 1 and 2 of a first-time player). One
 * literal byte of the keeper's compressed text, which its other six faces
 * copy, in the core's copy of the ROM (docs/rom/). */
static void vendor_face(void) {
	uint32_t o = BN6_VENDOR_FACE - 0x08000000u;
	if (R.data[o - 2] == 0xF5 && R.data[o - 1] == 0x00 && R.data[o] == 0x42) emu_write8(BN6_VENDOR_FACE, FACE_TECH);
}

/* ... and his shop paid in BugFrags (docs/game/navicust.md, 4: the NaviCust's
 * currency, as BN6's own BugFrag shop 7 sells programs): its descriptor's
 * currency 1 in the core's copy, where the player's ROM has 0, zenny.
 * BN6's shop screen then shows and takes BugFrags, each price a count of
 * them where zenny's are hundreds (docs/rom/scripts-and-shops.md). */
static void vendor_bugfrags(void) {
	uint32_t at = desc(SHOP_PROGRAMS), o = at - 0x08000000u;
	if (rom_u32(o) == SHOP_ZENNY) emu_write8(at, SHOP_BUGFRAGS);
}

void shop_describe(FILE *f) {
	if (emu_read8(emu_read32(BN6_TOOLKIT)) != BN6_MODE_SHOP) return;
	uint32_t e = BN6_SHOP_LIST + BN6_SHOP_ENTRY * (uint32_t)(emu_read16(BN6_SHOP_ROW) + emu_read16(BN6_SHOP_SCROLL));
	bool zenny = emu_read32(emu_read32(BN6_SHOP_DESC)) == SHOP_ZENNY;
	fprintf(f, "shoprows %d\nprice %d\nstock %d\n", emu_read16(BN6_SHOP_COUNT), emu_read16(e + 6) * (zenny ? 100 : 1), emu_read8(e + 1));
}

bool shop_install(int shop, const ShopItem *items, int n, bool kept) {
	uint32_t data = emu_read32(BN6_TOOLKIT + BN6_TOOLKIT_SHOP_DATA);
	if (data < BN6_EWRAM || data >= BN6_EWRAM_END) return false;
	if (shop == SHOP_PROGRAMS) { vendor_face(); vendor_bugfrags(); }
	uint32_t at = data + emu_read32(desc(shop) + 8);
	int slots = (int)emu_read32(desc(shop) + 12);
	uint8_t was[16][8] = { { 0 } };
	for (int i = 0; kept && i < slots && i < 16; ++i)
		for (int b = 0; b < 8; ++b) was[i][b] = emu_read8(at + 8u * (uint32_t)i + (uint32_t)b);
	for (int i = 0; i < slots; ++i, at += 8) {
		uint8_t e[8] = { 0 };
		if (i < n) {
			e[0] = items[i].kind; e[1] = items[i].stock;
			e[2] = (uint8_t)items[i].id; e[3] = (uint8_t)(items[i].id >> 8);
			e[4] = items[i].code;
			e[6] = (uint8_t)items[i].price; e[7] = (uint8_t)(items[i].price >> 8);
		}
		/* (the ROM copy as a fresh list has it: the screen checks the list
		 * against its ids and codes, never its stock) */
		emu_write(BN6_SHOP_INIT + (at - data), e, 8);
		for (int k = 0; kept && i < n && k < 16; ++k)
			if (was[k][0] == e[0] && was[k][2] == e[2] && was[k][3] == e[3] && was[k][4] == e[4]) {
				/* A legacy unlimited heal becomes one sale. A hidden half
				 * still counts as unsold. */
				if (e[0] == BN6_SHOP_KIND_ITEM && shop_heal_name(items[i].id))
					e[1] = was[k][1] || was[k][5];
				else e[1] = was[k][1];
				was[k][0] = 0;   /* (each once) */
				break;
			}
		emu_write(at, e, 8);
	}
	return true;
}

/* The shops the layers and home write (shop_install), each a list BN6's
 * screen empties whole where an entry's id or code is not among the ROM's
 * initial data (issue #929: a dealer's list opened empty) */
static const uint8_t written[] = { SHOP_DEALER, SHOP_PROGRAMS, SHOP_SUBS_HOME };

int shop_keep_in_step(void) {
	uint32_t data = emu_read32(BN6_TOOLKIT + BN6_TOOLKIT_SHOP_DATA);
	if (data < BN6_EWRAM || data >= BN6_EWRAM_END) return 0;
	int set = 0;
	for (size_t s = 0; s < sizeof written; ++s) {
		uint32_t off = emu_read32(desc(written[s]) + 8);
		int slots = (int)emu_read32(desc(written[s]) + 12), apart = 0;
		uint8_t ram[16 * 8];
		if (slots > 16) slots = 16;
		emu_read_bytes(data + off, ram, 8u * (uint32_t)slots);
		for (int i = 0; i < slots; ++i) {
			uint8_t *e = ram + 8 * i;
			uint32_t r = BN6_SHOP_INIT + off + 8u * (uint32_t)i;
			if (emu_read8(r) == e[0] && emu_read8(r + 2) == e[2] && emu_read8(r + 3) == e[3] && emu_read8(r + 4) == e[4]) continue;
			/* (as shop_install writes it: the spare byte BN6's entries leave 0) */
			e[5] = 0;
			emu_write(r, e, 8);
			++apart;
		}
		if (!apart) continue;
		printf("shop: shop %d's entries out of step with the ROM copy's, %d of %d: the ROM copy's set to them (issue #929)\n", written[s], apart,
			slots);
		set += apart;
	}
	return set;
}

/* A random entry of `kind` (items: id at least min_id) from the game's
 * initial shops. */
static bool pick(int kind, int min_id, ShopItem *out) {
	uint32_t end = BN6_SHOP_INIT + emu_read32(desc(ORDER_SHOP) + 8);
	int count = 0;
	ShopItem it;
	for (uint32_t a = BN6_SHOP_INIT; a < end; a += 8) {
		read_item(a, &it);
		if (it.kind == kind && it.id >= min_id) ++count;
	}
	if (!count) return false;
	int k = rng_range(0, count - 1);
	for (uint32_t a = BN6_SHOP_INIT; a < end; a += 8) {
		read_item(a, &it);
		if (it.kind == kind && it.id >= min_id && k-- == 0) {
			*out = it;
			return true;
		}
	}
	return false;
}

/* The game's own entry for item `id` of `kind` in its initial shops. */
static bool find_item(int kind, int id, ShopItem *out) {
	uint32_t end = BN6_SHOP_INIT + emu_read32(desc(ORDER_SHOP) + 8);
	for (uint32_t a = BN6_SHOP_INIT; a < end; a += 8) {
		read_item(a, out);
		if (out->kind == kind && out->id == id) return true;
	}
	return false;
}

static bool listed(const ShopItem *items, int n, const ShopItem *it) {
	/* (a chip once, whatever its code: ElcPuls3 A at 700 zenny, the pick,
	 * stood beside ElcPuls3 S at 2000 on a playtester's list) */
	for (int i = 0; i < n; ++i)
		if (items[i].kind == it->kind && items[i].id == it->id && (it->kind == 2 || items[i].code == it->code)) return true;
	return false;
}

/* The first of a Net Dealer's list: of the element that answers the act,
 * the hardest hitting of the first eight found (the cheapest was IceSeed, 10
 * damage against a Fire guardian), but a hit of at most a third of the
 * act's guardian (AquaSwrd's 160 doubled took 320 of BlastMan's 400 in the
 * first hand: he never had a turn; with four found, half of act 1's Elec
 * answers were over it); a Standard chip, as he brings two (a folder takes
 * one DiveMan); rolled on until one is found, as he names the element.
 * `id` and `code` the roll it starts from, the answer returned. */
/* The most an answer may hit for: a third of the act's guardian (an
 * element's answer hits for double) */
static int answer_most(int depth, int counter) {
	int lo, hi;
	pacing_guardian_band(pacing_act(depth), &lo, &hi);
	return counter > 0 ? lo / 6 : lo / 3;
}

/* The Undernet's skull doors the act holds from layer `depth` on (issue
 * #47): one WWW-ID opens them all, as BN6's HeelNavi sells one in the
 * Undernet. */
static int skull_doors_ahead(int depth) {
	int doors = 0, kind, last = layer_keys_last(depth, &kind);
	for (int d = depth; d <= last && (d == depth || layer_in_act(d) > 0); ++d) {
		int b = biome_for_depth(d);
		doors += (layer_pieces(d, b, kind) & PIECE_CUBE) && layer_cube_kind(d, b, kind) == BLOCK_SKULL;
	}
	return doors;
}

/* The Rush gaps the act holds from layer `depth` on, and the longest's
 * panels in `longest`. */
static int rush_gaps_ahead(int depth, int *longest) {
	int gaps = 0, kind, last = layer_keys_last(depth, &kind);
	*longest = 0;
	for (int d = depth; d <= last && (d == depth || layer_in_act(d) > 0); ++d) {
		int b = biome_for_depth(d);
		if (!(layer_pieces(d, b, kind) & PIECE_RUSH)) continue;
		++gaps;
		if (layer_rush_len(d, b) > *longest) *longest = layer_rush_len(d, b);
	}
	return gaps;
}

/* The keys for the set pieces the act holds from here on, at about a
 * layer's zenny each (BN6's 4000 for an Unlocker and 3000 for RushFood
 * would keep them out of a run's reach, keys priced past their use):
 *   an Unlocker for each purple data (issue #41);
 *   RushFood for each Rush gap, as many more as the longest needs held
 *   (Rush comes for as many as its panels, and eats one: issue #14);
 *   a WWW-ID where a skull door lies ahead (one opens them all, at about
 *   two layers' zenny: issue #47).
 * The stock's new count. */
static int add_keys(ShopItem *out, int n, int depth) {
	int act = pacing_act(depth) + 7 * pacing_loop(depth);
	ShopItem key;
	int locks = layer_pieces_ahead(depth, PIECE_PURPLE);
	if (locks && n < SHOP_MAX_ITEMS && find_item(1, SUB_UNLOCKER, &key)) {
		key.stock = (uint8_t)locks;
		key.price = (uint16_t)(6 + 3 * act);
		out[n++] = key;
	}
	int longest, gaps = rush_gaps_ahead(depth, &longest);
	if (gaps && n < SHOP_MAX_ITEMS) {
		ShopItem food = { 1, (uint8_t)(longest + gaps - 1), ITEM_RUSH_FOOD, 0xFF, (uint16_t)(3 + act) };
		out[n++] = food;
	}
	if (skull_doors_ahead(depth) && n < SHOP_MAX_ITEMS) {
		ShopItem id = { 1, 1, ITEM_WWW_ID, 0xFF, (uint16_t)(10 + 3 * act) };
		out[n++] = id;
	}
	return n;
}

/* Whether chip `id` answers `counter` (-1: a guardian of no element,
 * answered by the hardest hit): a Standard chip of that element that
 * strikes outright, and reaches, not only beside MegaMan (CircusMan kept
 * to his back column, and two AquaSwrd never touched him; EraseMan holds
 * still at the back), but a sword where swords are the answer (TenguMan
 * hovers right in front between his dashes, and a Sword's 80 took 160 of
 * his HP); nor TankCan's line, which fires after a wind-up (CircusMan
 * hopped out of the row during it, and 200 went off on nothing). */
static bool answers(int id, const ChipInfo *ci, int counter) {
	if (counter >= 0 && chip_hits_with(id) != counter) return false;
	if (chip_melee(id) && counter != ELEM_SWORD) return false;
	return ci->power > 0 && chip_direct(id) && chip_standard(id) && chip_family(id) != CHIP_FAMILY_TANKCAN;
}

static int answer(int depth, int counter, int id, char *code) {
	int most = answer_most(depth, counter);
	int best = -1, best_power = 0, found = 0;
	bool best_fits = false;
	char best_code = *code, c = *code;
	for (int tries = 0; tries < 400 && (best < 0 || (tries < 80 && (found < 8 || (!best_fits && found < 16)))); ++tries) {
		ChipInfo ci;
		chip_info(id, &ci);
		if (answers(id, &ci, counter)) {
			/* (not one the folder holds as many of as it may: a playtester's
			 * pick, two ElcPuls1 S beside the three his folder had, was no
			 * use at all) */
			if (loot_folder_full(id) && tries < 390) { id = roll_chip(depth + 2, tries < 90 ? tries / 30 : 3, &c); continue; }
			++found;
			/* the hardest under the most, else the lightest over it; one
			 * that comes in the folder's codes or * counted a quarter
			 * harder (a playtester's pick, WideSht Q beside a folder of S
			 * and *, paired with nothing in two fights; preferred outright,
			 * act 1's picks fell from 120 to Cannon's 40: loot_folder_code) */
			bool under = ci.power <= most, best_under = best >= 0 && best_power <= most;
			bool fits = loot_folder_code(id, true) != 0;
			int eff = ci.power * (fits ? 5 : 4), best_eff = best_power * (best_fits ? 5 : 4);
			bool better = best < 0 || (under && !best_under) ||
				(under && best_under && (eff > best_eff || (eff == best_eff && chip_price(id) < chip_price(best)))) ||
				(!under && !best_under && (ci.power < best_power || (ci.power == best_power && fits && !best_fits)));
			if (better) { best = id; best_power = ci.power; best_code = c; best_fits = fits; }
		}
		id = roll_chip(depth + 2, tries < 90 ? tries / 30 : 3, &c);
	}
	if (best < 0) return -1;
	*code = best_code;
	return best;
}

int shop_dealer_answer(int depth, int counter, char *code) {
	*code = '*';
	int id = roll_chip(depth + 2, 0, code);
	return answer(depth, counter, id, code);
}

/* Act one keeps its 100z heal beside the 800z HPMemory. From act two
 * a full heal costs one HPMemory, held at the last regular act for the
 * Nest and later cycles. Keep this roll independent of current HP. */
static int heal_act(int depth) {
	if (run_short_nest(depth)) return 2;
	int act = pacing_act(depth);
	return pacing_loop(depth) || act > 5 ? 5 : act;
}

static int add_sub(ShopItem *out, int n, int id, int act) {
	if (n >= SHOP_MAX_ITEMS || (id == SUB_HALF_ENERGY && !act)) return n;
	ShopItem it;
	if (!find_item(1, id, &it)) return n;
	if (shop_heal_name(id)) {
		int small = act + 2;
		it.stock = 1;
		it.price = (uint16_t)(id == SUB_MINI_ENERGY ? (act ? small : 1) :
			id == SUB_HALF_ENERGY ? small * 2 : (act ? small * 4 : 10));
	}
	out[n++] = it;
	return n;
}

/* Keys first. Keep the one draw even if the eight rows are full. */
static int add_subs(ShopItem *out, int n, int depth) {
	static const uint16_t subs[] = { SUB_FULL_ENERGY, SUB_SNEAK_RUN, SUB_UNTRAP, SUB_HALF_ENERGY };
	int act = heal_act(depth), pick = rng_range(0, act ? 3 : 2);
	n = add_keys(out, n, depth);
	n = add_sub(out, n, SUB_MINI_ENERGY, act);
	return add_sub(out, n, subs[pick], act);
}

/* one HPMemory, dearer act by act (800 zenny in the first: about what
 * a layer's battles and Mystery Data bring) */
static int hp_memory_base(int depth) { return 8 + 4 * (pacing_act(depth) + 7 * pacing_loop(depth)); }

int shop_hp_memory_price(int depth) {
	int p = hp_memory_base(depth);
	return run.threat >= 3 ? p + p / 2 : p;
}

int shop_dealer_stock(int depth, int counter, int viruses, ShopItem out[SHOP_MAX_ITEMS]) {
	int n = 0;
	for (int i = 0; i < 4; ++i) {
		char code = '*';
		ShopItem it = { 2, 1, 0, 0, 0 };
		it.id = (uint16_t)roll_chip(depth + 2, 0, &code);
		for (int t = 0; t < 8 && loot_folder_full(it.id); ++t) it.id = (uint16_t)roll_chip(depth + 2, 0, &code);
		/* the first: the act's answer, two of it (one in 30 chips missed a
		 * whole guardian fight), one where it hits harder than the most (act
		 * 1's Elec answers: Thunder the only one under it, ElcPuls1 two
		 * times 200 of DiveMan's 500) */
		if (i == 0 && counter != 0) {
			/* (none of the element found, which a few layers' rolls of
			 * Cursor chips came to: the hardest hit, and the dealer says so) */
			int c = counter, a = answer(depth, c, it.id, &code);
			if (a < 0 && c > 0) a = answer(depth, c = -1, it.id, &code);
			if (a >= 0) {
				ChipInfo ci;
				chip_info(a, &ci);
				it.id = (uint16_t)a;
				it.stock = ci.power > answer_most(depth, c) ? 1 : 2;
			}
		}
		/* the second, where the first is the hardest hit for a guardian of
		 * no element: a chip of the element the act's viruses can't stand,
		 * which he names (a playtester heard "Fire" beside a list of none) */
		if (i == 1 && counter < 0 && viruses > 0) {
			int a = answer(depth, viruses, it.id, &code);
			if (a >= 0) it.id = (uint16_t)a;
		}
		/* the last, where the run holds a Soul: a chip of its kind, of the
		 * roll's tier or under, not one on the list already (loot_souls.h;
		 * a run's starting folder holds almost none, and it cannot farm) */
		for (int t = 0; i == 3 && t < 4; ++t) {
			char c = '*';
			ShopItem k = { 2, 1, 0, 0, 0 };
			int s = loot_soul_stock(chip_pool_tier(it.id), &c);
			if (s <= 0) break;
			k.id = (uint16_t)s;
			if (listed(out, n, &k)) continue;
			it.id = k.id;
			code = c;
			break;
		}
		/* (in the folder's codes where the chip comes in them: a playtester's
		 * rewards, each in its own code, left him hands of five codes) */
		code = loot_fit_code(it.id, code, true);
		it.code = (uint8_t)(code == '*' ? 26 : code - 'A');
		it.price = (uint16_t)(chip_price(it.id) / 100);
		/* (the answer at a price a run has by then: 400 zenny in act 1, 300
		 * more an act) */
		int cap = 4 + 3 * (pacing_act(depth) + 7 * pacing_loop(depth));
		if (i == 0 && counter != 0 && it.price > cap) it.price = (uint16_t)cap;
		if (!listed(out, n, &it)) out[n++] = it;
	}
	ShopItem hp = { 1, 1, 0x70, 0xFF, 0 };
	hp.price = (uint16_t)hp_memory_base(depth);
	out[n++] = hp;
	n = add_subs(out, n, depth);
	/* (threat 3, docs/game/meta/: half again for everything) */
	if (run.threat >= 3)
		for (int i = 0; i < n; ++i) out[i].price = (uint16_t)(out[i].price + out[i].price / 2);
	return n;
}

/* The gift's programs: those that change how a first act plays at once
 * (the names' index is the program; a playtester offered MegFldr1 on
 * layer 1, room for a Mega chip beside a starting folder, took it only to
 * see the PET) */
void shop_pick_gift_program(ShopItem *out, int exclude) {
	/* SuperArmor, Custom1, Attack+1 and Charge+1. A reroll changes
	 * the program itself even if another colour is available. */
	static const int gifts[] = { 1, 2, 35, 37 };
	int n = 0, pool[sizeof gifts / sizeof *gifts];
	for (int i = 0; i < (int)(sizeof gifts / sizeof *gifts); ++i)
		if (gifts[i] * 4 != exclude) pool[n++] = gifts[i];
	int program = pool[rng_range(0, n - 1)];
	int color = navicust_color(program);
	if (!color) { pick(3, 0, out); return; }
	*out = (ShopItem){ 3, 1, (uint16_t)(program * 4), (uint8_t)color, 0 };
}

#define PROGRAM_HP_200 0xAC   /* its id in the game's shops (4200 zenny there) */

bool shop_program_found(int program) {
	return program > 0 && program < 64 && (profile.programs_found[program / 8] >> (program % 8) & 1);
}

/* Program `id`'s price in BugFrags at `depth`, from `base`, the game's
 * shop price in hundreds of zenny (0: the first the game's shops ask for
 * it; by its tier as they price theirs where they don't sell it): a fifth
 * of it, 2 more, and 2 more an act. An act's Mystery Data bring 4 to 10
 * BugFrags and a guardian's draft skipped 10, 5 more an act, so the skip
 * buys one of the act's programs at the next vendor and the data alone
 * about half of one (docs/game/navicust.md, 4; build.py economy's BugFrag
 * table) */
static uint16_t program_price(int id, int base, int depth) {
	int step = pacing_act(depth) + 7 * pacing_loop(depth);
	uint32_t end = BN6_SHOP_INIT + emu_read32(desc(ORDER_SHOP) + 8);
	ShopItem it;
	for (uint32_t a = BN6_SHOP_INIT; a < end && !base; a += 8) {
		read_item(a, &it);
		if (it.kind == 3 && it.id / 4 == id / 4) base = it.price;
	}
	if (!base) {
		static const uint8_t by_tier[8] = { 25, 25, 40, 40, 55, 55, 60, 70 };   /* hundreds */
		int t = navicust_tier(id / 4);
		base = by_tier[t < 0 ? 0 : t > 7 ? 7 : t];
	}
	/* (HP+200 the dearest of its act: at a fifth it tripled a first
	 * cycle's HP for one draft skipped) */
	if (id == PROGRAM_HP_200) return (uint16_t)(16 + 4 * step);
	return (uint16_t)(base / 5 + 2 + 2 * step);
}

/* The BugFrag Trader's trade at the vendor (docs/game/navicust.md, 4): a
 * chip of its pool on his list, named and priced, where BN6's machine
 * rolls one for 10 BugFrags: 10 for 3 stars, 5 more a star, 2 more an
 * act; in the folder's codes where it comes in them */
static bool bugfrag_chip(int depth, ShopItem *out) {
	char code = '*';
	int id = trader_bugfrag_offer(&code);
	const uint8_t *rec = id > 0 ? chips_record(id) : NULL;
	if (!rec) return false;
	code = loot_fit_code(id, code, true);
	int stars = rec[5] + 1, step = pacing_act(depth) + 7 * pacing_loop(depth);
	*out = (ShopItem){ 2, 1, (uint16_t)id, (uint8_t)(code == '*' ? 26 : code - 'A'), 0 };
	out->price = (uint16_t)(10 + 5 * (stars > 3 ? stars - 3 : 0) + 2 * step);
	return true;
}

int shop_program_stock(int depth, ShopItem out[SHOP_MAX_ITEMS]) {
	int n = 0;
	/* first, two at most of the programs MegaMan has had in earlier runs
	 * that the act may offer (docs/game/navicust.md, 7: the draft finds, the
	 * vendor keeps), but those he has now (run.programs, kept with the
	 * run as the layer is made) */
	int found[64], nfound = 0;
	for (int p = 1; p < 64; ++p) {
		bool has = false;
		for (int i = 0; i < (int)sizeof run.programs && run.programs[i]; ++i) has |= run.programs[i] / 4 == p;
		if (!has && shop_program_found(p) && navicust_offerable(p, depth)) found[nfound++] = p;
	}
	for (int i = nfound - 1; i > 0; --i) { int j = rng_range(0, i), t = found[i]; found[i] = found[j]; found[j] = t; }
	for (int i = 0; i < nfound && n < 2; ++i) {
		int color = navicust_color(found[i]);
		if (!color) continue;
		ShopItem it = { 3, 1, (uint16_t)(found[i] * 4), (uint8_t)color, 0 };
		it.price = program_price(it.id, 0, depth);
		out[n++] = it;
	}
	/* then those of the game's shops the act may offer, each once, in a
	 * random order, to four (ten random draws of their twelve had brought
	 * two or three in the first two acts, and none one time in sixty) */
	uint32_t end = BN6_SHOP_INIT + emu_read32(desc(ORDER_SHOP) + 8);
	ShopItem offer[32];
	int noffer = 0;
	for (uint32_t a = BN6_SHOP_INIT; a < end && noffer < (int)(sizeof offer / sizeof *offer); a += 8) {
		ShopItem it;
		read_item(a, &it);
		/* (the NaviCust's pool and its tiers, docs/game/navicust.md: HP+400 at
		 * 2300 zenny in act 2 beside the dealer's 20-HP HPMemory at 1200;
		 * SneakRun judged the game's battles, not the engine's) */
		if (it.kind != 3 || !navicust_offerable(it.id / 4, depth)) continue;
		bool again = false;   /* (a program once, whatever its colour) */
		for (int k = 0; k < n; ++k) again |= out[k].id / 4 == it.id / 4;
		for (int k = 0; k < noffer; ++k) again |= offer[k].id / 4 == it.id / 4;
		if (!again) offer[noffer++] = it;
	}
	for (int i = noffer - 1; i > 0; --i) { int j = rng_range(0, i); ShopItem t = offer[i]; offer[i] = offer[j]; offer[j] = t; }
	for (int i = 0; i < noffer && n < 4; ++i) {
		offer[i].stock = 1;
		offer[i].price = program_price(offer[i].id, offer[i].price, depth);
		out[n++] = offer[i];
	}
	/* last, the BugFrag Trader's chip: BugFrags a board too full for a
	 * program still spends */
	if (n < SHOP_MAX_ITEMS && bugfrag_chip(depth, &out[n])) ++n;
	return n;
}

/* ---- home's (docs/world/home/home-shop.md) ---- */

int shop_home_subs(int depth, ShopItem out[SHOP_MAX_ITEMS]) {
	static const uint16_t subs[] = { SUB_MINI_ENERGY, SUB_HALF_ENERGY, SUB_FULL_ENERGY, SUB_SNEAK_RUN, SUB_UNTRAP };
	int n = add_keys(out, 0, depth);
	for (size_t k = 0; k < sizeof subs / sizeof *subs; ++k)
		n = add_sub(out, n, subs[k], heal_act(depth));
	return n;
}

/* the Chip Order list's entry `i`: in the shop data, and in the core's ROM
 * copy that a CONTINUE copies its codes and prices from again */
static uint32_t order_entry(int i, bool rom) {
	uint32_t at = emu_read32(desc(ORDER_SHOP) + 8) + 8u * (uint32_t)i;
	return rom ? BN6_SHOP_INIT + at : emu_read32(BN6_TOOLKIT + BN6_TOOLKIT_SHOP_DATA) + at;
}

int shop_order_install(void) {
	uint32_t data = emu_read32(BN6_TOOLKIT + BN6_TOOLKIT_SHOP_DATA), marks = emu_read32(BN6_TOOLKIT + BN6_TOOLKIT_CHIP_MARKS);
	if (data < BN6_EWRAM || data >= BN6_EWRAM_END || marks < BN6_EWRAM || marks >= BN6_EWRAM_END) return -1;
	int slots = (int)emu_read32(desc(ORDER_SHOP) + 12);
	for (int i = 0; i < slots; ++i) {
		ShopItem it;
		read_item(order_entry(i, true), &it);
		uint32_t ram = order_entry(i, false);
		if (it.kind != 2 || !it.stock || emu_read8(ram) != 2 || emu_read16(ram + 2) != it.id) continue;
		/* in the folder's codes where the chip comes in them, at twice the
		 * Net Dealers' price: the sure thing, dearer than the gamble */
		char c = loot_fit_code(it.id, it.code == 26 ? '*' : (char)('A' + it.code), true);
		uint8_t code = (uint8_t)(c == '*' ? 26 : c - 'A');
		uint16_t price = (uint16_t)(chip_price(it.id) * 2 / 100);
		uint8_t e[4] = { code, 0, (uint8_t)price, (uint8_t)(price >> 8) };
		emu_write(ram + 4, e, sizeof e);
		emu_write(order_entry(i, true) + 4, e, sizeof e);
		/* (a chip the Library holds owned as BN6 marks one it gives: the
		 * order checks the mark, and an unmarked chip's emptied the list) */
		if (flag_get(BN6_FLAG_LIBRARY + it.id)) emu_write8(marks + it.id, (uint8_t)(emu_read8(BN6_CHIP_KEYS + it.id) ^ BN6_CHIP_KEY_XOR));
	}
	return shop_order_left();
}

int shop_order_orderable(void) {
	uint32_t data = emu_read32(BN6_TOOLKIT + BN6_TOOLKIT_SHOP_DATA);
	if (data < BN6_EWRAM || data >= BN6_EWRAM_END) return -1;
	static const int held[] = BN6_ORDER_HELD_FLAGS;
	int slots = (int)emu_read32(desc(ORDER_SHOP) + 12), left = 0;
	for (int i = 0; i < slots; ++i) {
		uint32_t ram = order_entry(i, false);
		int id = emu_read16(ram + 2), stock = emu_read8(ram + 1);
		if (!emu_read8(ram) || !stock) continue;
		for (size_t k = 0; k < sizeof held / sizeof *held; ++k)
			if (flag_get(held[k] + id)) { left += stock; break; }
	}
	return left;
}

int shop_order_left(void) {
	uint32_t data = emu_read32(BN6_TOOLKIT + BN6_TOOLKIT_SHOP_DATA);
	if (data < BN6_EWRAM || data >= BN6_EWRAM_END) return -1;
	int slots = (int)emu_read32(desc(ORDER_SHOP) + 12), left = 0;
	for (int i = 0; i < slots; ++i) {
		uint32_t ram = order_entry(i, false);
		if (emu_read8(ram) == 2) left += emu_read8(ram + 1);
	}
	return left;
}
