/* Two Cyber City errands. Put out the fire around the Bot or
 * remember the customer's order at AsterLand. */
#include "cafe_game.h"
#include "bn6.h"
#include "bn6_expression.h"
#include "chips.h"
#include "chatbox.h"
#include "friend_words.h"
#include "gfx.h"
#include "pet_look.h"
#include "second_art.h"

/* Each fire on the board is one flame in the Academy Bot's
 * compartment. Mick's Navi works the pump while MegaMan aims. */
enum { FLAME = 0x0E, BOT = 0x0F, PANIC = 0x18, PUMP = 0x1D, PUDDLE = 0x1E, SPLASH = 0x48 };
enum { IMPACT = 12, LEFT = 20, TOP = 95, STEP_Y = 24 };

static void equipment(int art, int frame, int x, int y, int flags) {
	Sprite *s = sprite_get(SPR_OBJECT, art);
	int n = sprite_frame_count(s, 0);
	if (n) sprite_draw_frame(s, 0, frame % n, x, y, false, 0, flags | FX_NO_SHADOW);
}

static enum CrewCall radio(const CafeGame *g, int count) {
	if (g->finish) return CREW_SAFE;
	if (g->turn || g->age) {
		if (!g->crew.range && crew_crate(g->crew.col + g->crew.dx, g->lane + g->crew.dy)) return CREW_BLOCK;
		if (g->crew.last < 0) return CREW_MISS;
		if (g->age) return CREW_PUMP;
		return count == 2 ? CREW_ONE : CREW_TWO;
	}
	int target;
	crew_ray(g, &target);
	return target >= 0 ? CREW_AIM : CREW_READY;
}

static void operator_view(const CafeGame *g, int x, int y, int count) {
	enum CrewCall call = radio(g, count);
	int t = g->age;
	bool working = call == CREW_PUMP;
	int strain = working && t < IMPACT ? t * (IMPACT - t) / 12 : 0;
	int flinch = call == CREW_BLOCK && t && t < 16 ? 2 * (t / 2 % 2) - 1 : 0;
	int hop = g->finish ? cafe_cheer(t) / 3 : 0;
	const char *words = friend_crew(call);
	cafe_call(g->face, x + 215 + flinch - strain, y + 27 - hop, t || g->turn ? g->tick : 0);
	cafe_title(x + 142, y + 4, "Fire Crew");
	chatbox_bubble(x + 96, y + 25, 93, 24);
	chatbox_text(x + 142 - chatbox_text_width(words) / 2, y + 31, words, -1);
	if (call == CREW_BLOCK && t && t < 18) {
		Sprite *burst = sprite_get(SPR_HIT, BN6_FX_BURST);
		if (burst) sprite_draw_frame(burst, 0, t / 2, x + 196, y + 12, false, 0, FX_HALF);
	}
}

/* The class's monitor. The cannon recoils when pressure builds.
 * The Bot stops waving for help as soon as the last flame goes out. */
static void monitor(const CafeGame *g, int x, int y) {
	int count = 0;
	for (unsigned f = g->crew.fire; f; f &= f - 1) ++count;
	int t = g->finish ? 0 : g->age;
	bool hit = t && g->crew.last >= 0;
	if (hit && t >= 16) --count;
	fill_rect(x, y, 240, 55, count ? rgba(91, 29, 42, 255) : LOOK_GREEN_LO);
	fill_rect(x, y, 240, 2, LOOK_ORANGE);
	look_box(x + 2, y + 1, 93, 53, count ? rgba(85, 43, 53, 255) : LOOK_NAVY);
	for (int i = 0; i < 3; ++i) {
		int u = x + 8 + 18 * i;
		SDL_Color lamp = i < count ? (g->tick / 14 % 2 ? LOOK_ORANGE : LOOK_GOLD) : LOOK_GREEN_HI;
		fill_rect(u, y + 5, 14, 3, lamp);
		if (i < count) {
			int at = i == 0 ? 17 : i == 1 ? 51 : 33;
			equipment(FLAME, g->tick / 4 + i * 7, x + at, y + 48, FX_HALF);
		}
	}
	int jump = !count ? (g->tick / 6 % 2) * 2 : 0;
	equipment(count ? PANIC : BOT, g->tick / 7, x + 31, y + 47 - jump, 0);
	equipment(PUMP, 0, x + 76 + (hit && t < 12 ? 2 : 0), y + 37, 0);
	if (hit) {
		for (int i = 0; i < 4; ++i) {
			int k = t - i * 2;
			if (k > 0 && k <= IMPACT) {
				int u = x + 66 - 3 * k;
				fill_rect(u, y + 18 + k * k / 8, 6, 4, LOOK_EDGE);
				fill_rect(u, y + 18 + k * k / 8, 5, 2, LOOK_TEXT);
			}
		}
		if (t >= IMPACT) equipment(SPLASH, (t - IMPACT) / 3, x + 32, y + 46, 0);
	}
	operator_view(g, x, y, count);
}

/* Enclose the red and blue panels in the Bot's engine bay. */
static void deck(const CafeGame *g, int x, int y) {
	fill_rect(x, y + 55, 240, 105, g->finish ? rgba(12, 86, 122, 158) : rgba(64, 18, 38, 158));
	for (int i = 0; i < 18; ++i) {
		int d = (g->tick / 2 + i * 19) % 98;
		int u = x + (i * 43 + d / 6) % 238;
		fill_rect(u, y + 153 - d, 2, 2, g->finish ? LOOK_EDGE : LOOK_ORANGE);
	}
	int base = y + TOP - 17;
	fill_rect(x + LEFT - 4, base - 4, 208, 82, LOOK_EXIT);
	for (int i = 0; i < 2; ++i) {
		int v = base + (i ? 73 : -3);
		fill_rect(x + LEFT - 3, v, 206, 3, LOOK_METAL_LO);
		for (int k = 0; k < 17; ++k)
			for (int j = 0; j < 3; ++j) fill_rect(x + LEFT + k * 12 - j, v + j, 6, 1, LOOK_GOLD);
	}
	for (int j = 0; j < 3; ++j)
		for (int i = 0; i < BAYS; ++i)
			cafe_panel(x + LEFT + i * 40, base + STEP_Y * j, BN6_PANEL_PLAIN, i >= 2, j);
}

static void obstacles(const CafeGame *g, int x, int y, int row) {
	Sprite *block = sprite_get(SPR_EFFECT, BN6_DEBRIS_ART);
	for (int c = 0; c < BAYS; ++c) {
		int i = row * BAYS + c;
		int u = x + 40 + c * 40, v = y + TOP + row * STEP_Y;
		if (crew_crate(c, row) && block) sprite_draw_frame(block, 0, 0, u, v, false, 0, FX_NO_SHADOW);
		if (g->turn && i == g->crew.last) equipment(PUDDLE, g->tick / 6, u, v - 4, FX_HALF);
		if (!(g->crew.fire & (1u << i))) continue;
		if (i != g->crew.last || g->age < 16)
			equipment(FLAME, g->tick / 4 + i, u, v, FX_HALF);
	}
}

/* A short tap sets the aim even if the fire blocks that step.
 * Show the same line of sight that the shot will use. */
static void aim(const CafeGame *g, int x, int y) {
	int dx = g->crew.dx, dy = g->crew.dy;
	int c = g->crew.col, r = g->lane;
	int target;
	int range = crew_ray(g, &target);
	if (target < 0) {
		if (crew_clear(g, c, r - 1)) look_vertical_arrow(x - 23, y - 28, false);
		if (crew_clear(g, c, r + 1)) look_vertical_arrow(x - 23, y - 3, true);
		if (crew_clear(g, c - 1, r)) look_arrow(x - 26, y - 16, false);
		if (crew_clear(g, c + 1, r)) look_arrow(x + 18, y - 16, true);
		return;
	}
	for (int i = 1; i < range; ++i) {
		if (dx) look_arrow(x + dx * i * 40 - 4, y - 6, dx > 0);
		else look_vertical_arrow(x - 4, y + dy * i * STEP_Y - 6, dy > 0);
	}
	int u = x + range * dx * 40, v = y + range * dy * STEP_Y;
	look_corners(u - 19, v - 21, 38, 28);
	/* In the next row up MegaMan's helmet overlaps the panel's foot. */
	cafe_key(u, dy < 0 && range == 1 ? v - 19 : v + 1, true);
}

/* Animate one continuous stream. A bead takes twelve frames from
 * the hand to the flame. Later beads land in the same footprint. */
static void jet(const CafeGame *g, int x, int y, int u, int v) {
	int t = g->age;
	Sprite *bubble = sprite_get(SPR_EFFECT, 0x78);
	for (int k = 0; k <= 48; ++k) {
		if (k > t * 4 || k < (t - IMPACT) * 4) continue;
		int a = x + (u - x) * k / 48, b = y + (v - y) * k / 48;
		if (g->crew.dy) a += k * (48 - k) / 52;
		else b -= k * (48 - k) / 76;
		fill_rect(a - 2, b - 2, 5, 5, LOOK_EDGE_LO);
		fill_rect(a - 2, b - 2, 4, 4, LOOK_EDGE_HI);
		fill_rect(a - 2, b - 2, 4, 1, LOOK_TEXT);
		if (bubble && (k + t) % 12 == 0) sprite_draw_frame(bubble, 0, 0, a, b, false, 0, FX_HALF);
	}
}

static void water(const CafeGame *g, int x, int y) {
	int t = g->age, dx = g->crew.dx, dy = g->crew.dy;
	int u = x + g->crew.range * dx * 40, v = y + g->crew.range * dy * STEP_Y;
	if (!g->crew.range) {
		cafe_burst(x + 18 * dx, y + 8 * dy, t, true);
		return;
	}
	int hand = x + (dx < 0 ? -21 : 21);
	Sprite *gun = sprite_get(SPR_ATTACK, 0x18);
	if (gun && t < 14) sprite_draw_frame(gun, 0, 0, hand, y - 22, dx < 0, 0, FX_HALF);
	jet(g, hand, y - 21, u, v - 7);
	if (t >= IMPACT) {
		equipment(SPLASH, (t - IMPACT) / 3, u, v, 0);
		cafe_burst(u, v - 4, t - IMPACT, true);
	}
}

void crew_draw(const CafeGame *g, int x, int y) {
	monitor(g, x, y);
	deck(g, x, y);
	int dx = g->crew.dx;
	int u = x + 40 + g->crew.col * 40, v = y + TOP + g->lane * STEP_Y;
	for (int i = 0; i < 3; ++i) {
		obstacles(g, x, y, i);
		if (i != g->lane) continue;
		if (!g->finish && g->age && g->crew.dy < 0) water(g, u, v);
		if (g->crew.step) {
			int step = g->crew.step;
			cafe_mega(u - dx * 40 * step / 6, v - g->crew.dy * STEP_Y * step / 6, 4, (6 - step) / 2, dx < 0);
		} else if (g->age && !g->finish) cafe_mega(u, v, 12, 1, dx < 0);
		else if (g->finish) cafe_mega_cheer(u, v, g->age, dx < 0);
		else cafe_mega(u, v, 0, 0, dx < 0);
	}
	if (g->finish) cafe_burst(u, v - 10, g->age, false);
	else if (g->age && g->crew.dy >= 0) water(g, u, v);
	else if (!g->age && !g->crew.step) aim(g, u, v);
}

/* AsterLand's counter. Every shipment has three different cards.
 * Only their names, pictures and icons come off the shop shelf. */
static int stock(const CafeGame *g, int index) {
	static const int trays[FRIEND_COUNT][SHELF] = {
		[FRIEND_TAB]   = { BN6_CHIP_CANNON, 80, 28 }, /* Cannon, WindRack, BblStar2 */
		[FRIEND_ROLL]  = { 154, 178, 37 },            /* Recov10, Barrier, RskyHny1 */
		[FRIEND_GUTS]  = { 4, 60, BN6_CHIP_ROCKCUBE }, /* AirShot, BlkBomb, RockCube */
		[FRIEND_GLIDE] = { 8, 74, 51 },               /* SuprVulc, WideBlde, DrillArm */
		[FRIEND_MICK]  = { 19, 54, 20 }               /* YoYo, MiniBomb, FireBrn1 */
	};
	return trays[g->shop.customer][(index + g->round / FRIEND_SEATS) % SHELF];
}

#define BOX_KRAFT rgba(218, 147, 74, 255)
#define BOX_EDGE  rgba(116, 62, 42, 255)
#define BOX_PAPER rgba(255, 242, 207, 255)
#define BOX_FOLD  rgba(255, 197, 104, 255)
#define BOX_RED   rgba(222, 51, 65, 255)

/* Each scan advances the lights and feeds one line out of the till. */
static void register_draw(const CafeGame *g, int x, int y) {
	int lines = g->shop.packed;
	int paper = 3 + lines * 3;
	fill_rect(x + 2, y + 9, 32, 13, LOOK_NAVY_LO);
	fill_rect(x + 1, y + 8, 31, 12, LOOK_METAL_LO);
	fill_rect(x, y + 8, 30, 11, LOOK_METAL_HI);
	fill_rect(x + 2, y + 15, 26, 3, LOOK_SLOT_EDGE);
	fill_rect(x + 11, y + 15, 8, 2, LOOK_METAL);
	fill_rect(x + 15, y + 6 - paper, 12, paper + 4, LOOK_SLOT_EDGE);
	fill_rect(x + 16, y + 6 - paper, 10, paper + 4, BOX_PAPER);
	for (int j = 0; j < lines; ++j) fill_rect(x + 17, y + 2 - j * 3, 7, 1, BOX_EDGE);
	fill_rect(x + 2, y - 2, 15, 12, LOOK_EXIT);
	fill_rect(x + 3, y - 1, 13, 10, LOOK_METAL);
	fill_rect(x + 4, y, 11, 8, LOOK_EXIT);
	for (int j = 0; j < SHELF; ++j) {
		bool next = g->age && !g->finish && j == lines;
		SDL_Color c = j < lines ? LOOK_GREEN_HI : next ? LOOK_GOLD : LOOK_SLOT;
		fill_rect(x + 6 + 3 * j, y + 2, 2, 4, g->finish == MISSED ? BOX_RED : c);
	}
	for (int j = 0; j < 5; ++j) fill_rect(x + 5 + j * 5, y + 11, 3, 2, j == 4 ? BOX_RED : LOOK_NAVY);
}

/* The shop's red fascia separates the glass worktop from the stock. */
static void showcase(int x, int y) {
	fill_rect(x, y, 240, 106, LOOK_EXIT);
	fill_rect(x, y + 2, 240, 17, LOOK_METAL_HI);
	fill_rect(x, y + 3, 240, 13, LOOK_EDGE);
	for (int i = 0; i < 13; ++i) {
		for (int k = 0; k < 4; ++k) {
			int u = x + 17 + 65 * k - i;
			fill_rect(u, y + 3 + i, 9, 1, LOOK_EDGE_HI);
			fill_rect(u + 12, y + 3 + i, 3, 1, LOOK_EDGE_HI);
		}
	}
	fill_rect(x, y + 17, 240, 1, LOOK_TEXT);
	fill_rect(x, y + 19, 240, 10, BOX_EDGE);
	fill_rect(x, y + 19, 240, 8, BOX_RED);
	fill_rect(x, y + 20, 240, 1, BOX_FOLD);
	cafe_caption(x + 120, y + 20, "ASTERLAND", false);
	for (int i = 0; i < SHELF; ++i) {
		int u = x + 3 + 78 * i;
		fill_rect(u, y + 31, 78, 75, LOOK_NAVY);
		fill_rect(u + 2, y + 31, 74, 75, LOOK_NAVY_LO);
		fill_rect(u + 1, y + 31, 1, 75, LOOK_EDGE_LO);
		fill_rect(u + 76, y + 31, 1, 75, LOOK_EDGE);
	}
}

/* Hand the first chip across the till, lift the next one from
 * stock and flinch if the scanner sends it back. */
static void seller(const CafeGame *g, int x, int y) {
	int t = g->age;
	if (g->finish == MISSED && t < 14) cafe_clerk(x + 10, y + 6, CLERK_STARTLED, t / 2);
	else if (g->finish == WON && t % 40 < 16) cafe_clerk(x + 4, y + 2, CLERK_TOSS, t % 40 / 4);
	else if (g->shop.fold) cafe_clerk(x, y, CLERK_BEND, (12 - g->shop.fold) / 3);
	else if (!g->finish && t) {
		if (t < 5) cafe_clerk(x, y + 3, CLERK_BEND, 1);
		else if (t < 10) cafe_clerk(x + 1, y + 1, CLERK_REACH, 0);
		else if (t < 15) cafe_clerk(x - 6, y + 5, CLERK_TOSS, 2);
		else cafe_clerk(x, y + 3, CLERK_TOSS, 3);
	} else if (g->shop.reach) cafe_clerk(x + 1, y, CLERK_REACH, g->shop.reach > 4 ? 0 : 1);
	else if (g->tick % 168 < 16) cafe_clerk(x, y, CLERK_BEND, g->tick % 168 / 4);
	else cafe_clerk(x, y + g->tick / 27 % 2, CLERK_READY, 0);
}

static const char *recipient(const CafeGame *g) {
	static const char *const labels[FRIEND_COUNT] = {
		[FRIEND_ROLL] = "FOR MAYL", [FRIEND_GUTS] = "FOR DEX", [FRIEND_GLIDE] = "FOR YAI",
		[FRIEND_MICK] = "FOR MICK", [FRIEND_TAB] = "FOR TAB"
	};
	return labels[g->shop.customer];
}

static void clerks(const CafeGame *g, int x, int y) {
	fill_rect(x, y, 240, 55, rgba(4, 17, 47, 98));
	seller(g, x + 29, y + 44);
	showcase(x, y + 54);
	register_draw(g, x + 24, y + 46);
	int t = g->age;
	int hop = g->finish == WON ? cafe_cheer(t) : 0;
	int shake = g->finish == MISSED && t < 18 ? (t / 2 % 2 ? 3 : -3) : 0;
	int lean = !g->finish && t ? t * (PACK - t) / 16 : 0;
	cafe_call(g->face, x + 208 + shake - lean, y + 34 - hop + lean / 2, lean ? 0 : g->tick);
	const char *tag = g->finish ? friend_parcel(g->shop.customer, g->finish == WON) : recipient(g);
	cafe_caption(x + 208, y + 63, tag, true);
}

static void seal(int x, int y, int h, const char *label) {
	fill_rect(x, y, 112, h, BOX_EDGE);
	fill_rect(x + 2, y + 1, 108, h - 2, BOX_KRAFT);
	fill_rect(x + 2, y + 1, 108, 2, BOX_FOLD);
	fill_rect(x + 49, y + 1, 14, h - 2, BOX_PAPER);
	if (h >= 24) {
		fill_rect(x + 20, y + 7, 72, 16, BOX_EDGE);
		fill_rect(x + 21, y + 8, 70, 14, LOOK_GREEN_LO);
		cafe_caption(x + 56, y + 12, label, true);
	}
}

static void packing_slots(const CafeGame *g, int x, int y) {
	for (int i = 0; i < SHELF; ++i) {
		int u = x + 22 + i * 34;
		bool here = i == g->shop.packed;
		bool sent = i < g->shop.packed;
		if (g->shop.covered) {
			fill_rect(u - 15, y + 6, 30, 22, sent ? LOOK_GREEN_LO : LOOK_NAVY);
			if (here) look_corners(u - 16, y + 5, 32, 24);
		}
		if (sent || !g->shop.covered || g->finish) {
			second_chip_icon(stock(g, g->shop.order[i]), u - 8, y + 9);
			if (!g->shop.covered && i < SHELF - 1) look_arrow(u + 12, y + 12, true);
		} else {
			const char *const place[] = { "1", "2", "3" };
			cafe_caption(u, y + 14, place[i], here);
		}
	}
}

/* The invoice shows the same icons as the three cards below. Fold
 * the paper away on confirm. The next recess lights for the delivery. */
static void parcel(const CafeGame *g, int x, int y) {
	int t = g->age;
	bool wrong = g->finish == MISSED;
	if (g->finish == WON && t >= 14 && t <= 26) y -= (t - 14) * (26 - t) / 13;
	if (g->finish == WON && t > 18) x += t < 26 ? t - 18 : 7;
	if (wrong && t < 18) x += t / 2 % 2 ? 2 : -2;
	fill_rect(x + 2, y + 4, 112, 42, LOOK_EXIT);
	fill_rect(x, y, 112, 43, BOX_EDGE);
	fill_rect(x + 2, y + 2, 108, 39, BOX_KRAFT);
	fill_rect(x + 2, y + 2, 108, 2, BOX_FOLD);
	fill_rect(x + 4, y + 4, 104, 27, BOX_EDGE);
	fill_rect(x + 5, y + 5, 102, 24, g->shop.covered ? LOOK_EXIT : BOX_PAPER);
	packing_slots(g, x, y);
	if (!g->shop.covered || g->shop.fold) {
		int h = g->shop.covered ? g->shop.fold * 2 : 24;
		if (g->shop.covered) fill_rect(x + 5, y + 5, 102, h, BOX_PAPER);
		for (int k = 0; k < 17; ++k)
			fill_rect(x + 6 + k * 6, y + 4 + h, 4, 3, BOX_PAPER);
	}
	fill_rect(x + 2, y + 31, 108, 1, BOX_FOLD);
	if (g->finish == WON && t >= 5) seal(x, y, t < 15 ? (t - 4) * 3 : 32, recipient(g));
	if (!g->shop.covered) cafe_action(x + 56, y + 39, "COVER");
	else {
		const char *const step[] = { "FIRST CHIP", "NEXT CHIP", "LAST CHIP", "ALL PACKED!" };
		if (t && !g->finish) return;
		if (wrong) fill_rect(x + 3, y + 32, 106, 9, BOX_RED);
		cafe_caption(x + 56, y + 33, wrong ? "WRONG CHIP!" : step[g->shop.packed], false);
	}
}

static void shelf(const CafeGame *g, int x, int y, int i) {
	bool focus = g->shop.covered && !g->finish && i == g->shop.choice;
	int chip = stock(g, i), t = g->age;
	char name[ROM_NAME];
	chips_name(chip, name, sizeof name);
	x += 42 + i * 78;
	y += focus ? 83 + g->shop.fold / 3 : 87;
	if (focus && t) y += t < 6 ? -t : (t - 6) / 2 - 5;
	look_card(x - 33, y, 66, 72);
	fill_rect(x - 29, y + 2, 58, 50, LOOK_CARD_DARK);
	second_chip_art(chip, x - 28, y + 3, 1);
	fill_rect(x - 30, y + 52, 60, 10, focus ? LOOK_NAVY : LOOK_CARD_DARK);
	cafe_caption(x, y + 53, name, focus);
	if (!g->shop.covered || (g->finish == MISSED && i == g->shop.order[g->shop.packed])) {
		look_slot(x - 32, y + 1, 20, 20);
		second_chip_icon(chip, x - 30, y + 3);
	}
	if (!focus || t || g->shop.fold) return;
	look_corners(x - 35, y - 2, 70, 76);
	if (cafe_can_shift(i, -1, SHELF)) look_arrow(x - 42, y + 29, false);
	if (cafe_can_shift(i, 1, SHELF)) look_arrow(x + 34, y + 29, true);
	cafe_key(x - 24, y + 5, true);
}

/* Lift the chip from the case, scan it at MegaMan's hand and
 * toss it into the lit recess. A rejected chip bounces straight
 * back, leaving both symbols visible for comparison. */
static void dispatch(const CafeGame *g, int x, int y) {
	int t = g->age;
	if (g->finish == WON || (!t && !g->finish)) return;
	int from = 42 + 78 * g->shop.choice, to = 86 + 34 * g->shop.packed;
	int u, v;
	if (g->finish == MISSED) {
		int d = t < PACK ? t : PACK;
		u = from + (to - from) * (PACK - d) / PACK;
		v = 41 + 68 * d / PACK - d * (PACK - d) / 5;
		if (t > PACK && t < PACK + 10) v -= (t - PACK) * (PACK + 10 - t) / 4;
	} else if (t <= 9) {
		u = 54 + (from - 54) * (9 - t) / 9;
		v = 43 + 66 * (9 - t) * (9 - t) / 81;
	} else {
		u = 54 + (to - 54) * (t - 9) / (PACK - 9);
		v = 41 - (t - 9) * (PACK - t) / 3;
	}
	u += x;
	v += y;
	fill_rect(u - 12, v - 12, 24, 25, LOOK_EXIT);
	fill_rect(u - 11, v - 11, 22, 23, g->finish ? BOX_RED : LOOK_GOLD);
	fill_rect(u - 9, v - 9, 18, 18, BOX_PAPER);
	second_chip_icon(stock(g, g->shop.choice), u - 8, v - 8);
	for (int i = -7; i <= 7; i += 4) fill_rect(u + i, v + 10, 3, 2, BOX_EDGE);
	if (!g->finish && t >= 7 && t <= 10) {
		fill_rect(u - 13, v - 10 + (t - 7) * 5, 26, 3, LOOK_EDGE);
		fill_rect(u - 14, v - 9 + (t - 7) * 5, 28, 1, LOOK_TEXT);
	}
}

void shop_draw(const CafeGame *g, int x, int y) {
	clerks(g, x, y);
	cafe_title(x + 120, y + 2, "Rush Order");
	parcel(g, x + 64, y + 24);
	if (g->finish == WON) {
		cafe_burst(x + 67, y + 45, g->age - 14, false);
		cafe_burst(x + 173, y + 45, g->age - 14, false);
	}
	for (int i = 0; i < SHELF; ++i) shelf(g, x, y, i);
	dispatch(g, x, y);
}
