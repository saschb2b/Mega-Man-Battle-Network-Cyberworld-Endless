/* Tab and his Navi send a pack down
 * (docs/game/friend-duties/rescue-pack.md). The pad hops from thing to
 * thing on the shelf and from square to square over the pack. Nothing
 * hurries here. Then they walk home with it. */
#include "duty_tab.h"

#include <stdlib.h>

#include "audio.h"
#include "cafe_game.h"
#include "emu.h"
#include "jukebox_text.h"
#include "rom.h"

TabScene tab;

enum { LINE_TIME = 96, REPLY_TIME = 72 };
/* Something gentle to pack to, and hope once they walk. BN5 and BN4 have
 * a song of that name. */
enum { BN6 = 0, SONG_PACKING = 0x08, SONG_WALKING = 0x0E, BN5_HOPE = 0x0E, BN4_HOPE = 0x0D };
enum { SHELF_X = 4, SHELF_WIDE = 150, BOARD = 33, GAP = 7 };

/* ---- the pack ---- */

TabBag tab_bag(void) {
	TabBag b = { .n = tab.packed };
	for (int i = 0; i < tab.packed; ++i) b.put[i] = (TabPut){ tab.item[tab.order[i]].thing, tab.item[tab.order[i]].at };
	return b;
}

/* Squares left in it */
static int tab_free(void) {
	TabBag b = tab_bag();
	return tab_squares(tab.deal.room) - tab_squares(tab_taken(&b));
}

void tab_say(const char *line, int place) {
	if (tab.voice.line == line && tab.voice.place == place) return;
	tab.voice.line = line;
	tab.voice.place = place;
	tab.voice.age = 0;
}

/* The place that worries them next, PLACES none */
static int tab_worst(void) {
	TabBag b = tab_bag();
	return tab_worry(&tab.deal, &b);
}

static bool worries(int place) {
	TabBag b = tab_bag();
	TabWalk w = tab_walk(&tab.deal, &b);
	for (int i = 0; i < w.steps; ++i)
		if (w.step[i].what == STEP_SIT && w.step[i].place == place) return true;
	return false;
}

/* Where a thing's picture belongs just now */
static SDL_Point spot(const TabItem *t) {
	if (t->lies == ON_SHELF) return (SDL_Point){ t->home_x, t->home_y };
	int lift = t->lies == IN_HAND ? 6 : 0;
	return (SDL_Point){ 4 * (GRID_X + SQUARE * (t->at % PACK_W)), 4 * (GRID_Y + SQUARE * (t->at / PACK_W) - lift) };
}

static int glide(int from, int to) {
	int d = to - from;
	return abs(d) < 5 ? to : from + d / 4 + (d > 0 ? 1 : -1);
}

static void drift(void) {
	for (int i = 0; i < tab.items; ++i) {
		SDL_Point p = spot(&tab.item[i]);
		tab.item[i].x = (int16_t)glide(tab.item[i].x, p.x);
		tab.item[i].y = (int16_t)glide(tab.item[i].y, p.y);
	}
}

static void shelve(void) {
	int n = tab.deal.shelves, top = (n + 1) / 2;
	for (int row = 0; row < 2; ++row) {
		int from = row ? top : 0, to = row ? n : top, wide = -GAP;
		for (int i = from; i < to; ++i) wide += SQUARE * tab_wide(tab.item[i].thing) + GAP;
		int x = SHELF_X + (SHELF_WIDE - wide) / 2;
		for (int i = from; i < to; ++i) {
			TabItem *t = &tab.item[i];
			t->x = t->home_x = (int16_t)(4 * x);
			t->y = t->home_y = (int16_t)(4 * (SHOP_Y + 26 + BOARD * row - SQUARE * tab_tall(t->thing)));
			x += SQUARE * tab_wide(t->thing) + GAP;
		}
	}
}

/* ---- the pad ---- */

/* The thing that keeps a held one out at `at`, -1 none in the way */
static int in_the_way(int at) {
	uint16_t m = tab_mask(tab.item[tab.held].thing, at);
	for (int i = 0; i < tab.packed; ++i)
		if (m & tab_mask(tab.item[tab.order[i]].thing, tab.item[tab.order[i]].at)) return tab.order[i];
	return -1;
}

static bool inside(int thing, int at) {
	uint16_t m = tab_mask(thing, at);
	return m && (m & tab.deal.room) == m;
}

/* A free place for what's in hand, else the one with the least in the way */
static int best_spot(void) {
	int best = 0, least = 99;
	uint16_t taken = 0;
	for (int i = 0; i < tab.packed; ++i) taken |= tab_mask(tab.item[tab.order[i]].thing, tab.item[tab.order[i]].at);
	for (int at = 0; at < PACK_W * PACK_H; ++at) {
		if (!inside(tab.item[tab.held].thing, at)) continue;
		int n = tab_squares(taken & tab_mask(tab.item[tab.held].thing, at));
		if (n < least) { least = n; best = at; }
	}
	return best;
}

static void unpack(int item) {
	int n = 0;
	for (int i = 0; i < tab.packed; ++i)
		if (tab.order[i] != item) tab.order[n++] = tab.order[i];
	tab.packed = n;
}

static void take(int item) {
	TabItem *t = &tab.item[item];
	bool packed = t->lies == IN_BAG;
	if (packed) unpack(item);
	t->lies = IN_HAND;
	tab.held = item;
	if (!packed) t->at = (uint8_t)best_spot();
	audio_sfx(SFX_CHIP_SELECT);
}

static bool gift(int item) { return tab.item[item].thing == THING_GIFT; }

/* On to the next thing on the shelf, and to the hatch once it's empty */
static void look_on(int from) {
	tab.zone = AT_HATCH;
	for (int k = 0; k < tab.deal.shelves; ++k) {
		int i = (from + k) % tab.deal.shelves;
		if (tab.item[i].lies != ON_SHELF) continue;
		tab.zone = AT_SHELF;
		tab.at = i;
		return;
	}
}

/* It always goes in. Whatever was in its way hops back onto the shelf. */
static void put(void) {
	TabItem *t = &tab.item[tab.held];
	for (int other; (other = in_the_way(t->at)) >= 0;) {
		if (gift(other)) {
			tab.bump = 12;
			tab_say(tab_not_the_box(), -1);
			audio_sfx(SFX_ERROR);
			return;
		}
		unpack(other);
		tab.item[other].lies = ON_SHELF;
	}
	t->lies = IN_BAG;
	tab.order[tab.packed++] = tab.held;
	int from = tab.held;
	tab.held = -1;
	audio_sfx(SFX_CHIP_OK);
	look_on(gift(from) ? 0 : from);
}

static void put_back(int item) {
	if (tab.item[item].lies == IN_BAG) unpack(item);
	tab.item[item].lies = ON_SHELF;
	tab.held = -1;
	tab.zone = AT_SHELF;
	tab.at = item;
	audio_sfx(SFX_CANCEL);
}

/* The nearest of `n` points the way pressed, or round to the far side */
static int hop_to(const SDL_Point *p, int n, SDL_Point from, int dx, int dy) {
	int best = -1, far = -1, least = 1 << 20, most = -1;
	for (int i = 0; i < n; ++i) {
		int along = (p[i].x - from.x) * dx + (p[i].y - from.y) * dy;
		int beside = abs((p[i].x - from.x) * dy) + abs((p[i].y - from.y) * dx);
		if (along > 3 && along + 3 * beside < least) { least = along + 3 * beside; best = i; }
		if (along < -3 && -along - 3 * beside > most - 1000) { most = -along - 3 * beside + 1000; far = i; }
	}
	return best >= 0 ? best : far;
}

static void move_held(int dx, int dy) {
	TabItem *t = &tab.item[tab.held];
	SDL_Point p[PACK_W * PACK_H], from = { SQUARE * (t->at % PACK_W), SQUARE * (t->at / PACK_W) };
	int spots[PACK_W * PACK_H], n = 0;
	for (int at = 0; at < PACK_W * PACK_H; ++at) {
		if (at == t->at || !inside(t->thing, at)) continue;
		p[n] = (SDL_Point){ SQUARE * (at % PACK_W), SQUARE * (at / PACK_W) };
		spots[n++] = at;
	}
	int k = hop_to(p, n, from, dx, dy);
	if (k < 0) return;
	t->at = (uint8_t)spots[k];
	audio_sfx(SFX_CHIP_CURSOR);
}

static SDL_Point middle(const TabItem *t) {
	SDL_Point p = spot(t);
	return (SDL_Point){ p.x / 4 + SQUARE * tab_wide(t->thing) / 2, p.y / 4 + SQUARE * tab_tall(t->thing) / 2 };
}

static void move_on(int dx, int dy) {
	SDL_Point p[SHELF_MOST + 2], from = { GRID_X + 2 * SQUARE, HATCH_Y + 6 };
	int what[SHELF_MOST + 2], n = 0;
	for (int i = 0; i < tab.items; ++i) {
		if (tab.zone != AT_HATCH && i == tab.at) { from = middle(&tab.item[i]); continue; }
		p[n] = middle(&tab.item[i]);
		what[n++] = i;
	}
	if (tab.zone != AT_HATCH) {
		p[n] = (SDL_Point){ GRID_X + 2 * SQUARE, HATCH_Y + 6 };
		what[n++] = -1;
	}
	int k = hop_to(p, n, from, dx, dy);
	if (k < 0) return;
	tab.at = what[k] < 0 ? tab.at : what[k];
	tab.zone = what[k] < 0 ? AT_HATCH : tab.item[tab.at].lies == IN_BAG ? AT_BAG : AT_SHELF;
	audio_sfx(SFX_CURSOR);
}

/* ---- what they say to it ---- */

/* The `n`-th place a thing helps at, -1 none. The guide thinks of his next
 * stop alone, whoever sings of her throat as well. */
static int use_of(int thing, int n, int *uses) {
	int at[PLACES + 1];
	*uses = 0;
	if (tab.deal.navi == LOST_GUIDE) {
		int stop = tab.packed % PLACES;
		return tab_helps(&tab.deal, thing, stop) ? stop : -1;
	}
	for (int i = 0; i < PLACES; ++i)
		if (tab_helps(&tab.deal, thing, i)) at[(*uses)++] = i;
	if (tab.deal.navi == LOST_SINGER && thing == THING_TEA) at[(*uses)++] = PLACES;
	return *uses ? at[n % *uses] : -1;
}

/* The brothers want one each. */
static bool alone(int thing) {
	if (tab.deal.navi != LOST_BROTHERS || (thing != THING_CAKE && thing != THING_TEA)) return false;
	for (int i = 0; i < tab.packed; ++i) {
		int other = tab.item[tab.order[i]].thing;
		if (other == THING_CAKE || other == THING_TEA) return false;
	}
	return true;
}

/* On to what they say next once this has been read */
static void go_on(int *count, int time) {
	if (tab.voice.age <= time) return;
	++*count;
	tab.voice.line = NULL;
}

static void reply(void) {
	int thing = tab.item[tab.held].thing, n = tab.voice.beat, uses, place = use_of(thing, n, &uses);
	if (thing == THING_GIFT) tab_say(tab_not_the_box(), -1);
	else if (place >= 0) tab_say(tab_answer(&tab.deal, thing, place, alone(thing)), place);
	else tab_say(tab_shrug(&tab.deal, thing, n), tab.deal.navi == LOST_GUIDE ? tab.packed % PLACES : -1);
	if (uses > 1) go_on(&tab.voice.beat, REPLY_TIME);
}

static void worry(void) {
	int worst = tab_worst(), n = tab.voice.beat;
	if (worst < PLACES || worries(PLACES)) tab_say(tab_afraid(&tab.deal, worst, n), worst);
	else tab_say(tab_ready(&tab.deal, tab_free(), n), -1);
	go_on(&tab.voice.beat, LINE_TIME);
}

/* What there is on the kid's map gets asked about like the rest of it. */
static bool on_their_mind(int place) {
	return worries(place) || (place < PLACES && tab.deal.place[place] == PLACE_DRAGON && tab_worst() < PLACES);
}

/* First who they are, then what's on their mind, place by place */
static void chatter(void) {
	int n = tab.voice.turn, hello = duty_lost_voice() ? 3 : 2;
	if (n < hello) tab_say(tab_hello(tab.deal.navi, n, duty_lost_voice()), -1);
	else {
		n -= hello;
		int place = n / 2 % (PLACES + 1);
		for (int k = 0; k <= PLACES && !on_their_mind(place); ++k) {
			place = (place + 1) % (PLACES + 1);
			tab.voice.turn += 2;
		}
		if (on_their_mind(place)) tab_say(tab_afraid(&tab.deal, place, n % 2), place);
		else tab_say(tab_ready(&tab.deal, tab_free(), n), -1);
	}
	go_on(&tab.voice.turn, LINE_TIME);
}

static void talk(void) {
	int about = tab.held >= 0 ? 10 + tab.held : tab.zone == AT_HATCH ? 1 + tab.packed : 0;
	if (about != tab.about) tab.voice.beat = 0;
	if (about != tab.about && !tab.about && tab.voice.age > 30) ++tab.voice.turn;   /* (heard that much of it) */
	tab.about = about;
	++tab.voice.age;
	if (tab.bump) --tab.bump;
	else if (tab.held >= 0) reply();
	else if (tab.zone == AT_HATCH) worry();
	else chatter();
}

/* ---- the frames ---- */

static void send(void) {
	TabBag b = tab_bag();
	if (tab.packed == (tab.deal.fixed.thing < THINGS)) { tab.bump = 12; audio_sfx(SFX_ERROR); return; }
	tab.walk = tab_walk(&tab.deal, &b);
	tab.prize = tab_prize(tab.walk.home ? tab.walk.finds : 0, tab.walk.sits);
	tab.part = PART_SEND;
	tab.age = 0;
	tab_say(NULL, -1);
	audio_sfx(SFX_CONFIRM);
}

static void leave(void) {
	if (tab.packed > (tab.deal.fixed.thing < THINGS)) { put_back(tab.order[tab.packed - 1]); return; }
	if (tab.asked_out) { tab.end = DUTY_NEVER; duty_stage_close(); return; }
	tab.asked_out = true;
	tab_say(tab_leaving(), -1);
	tab.bump = 90;
	audio_sfx(SFX_CANCEL);
}

static void pack(uint32_t press) {
	int dx = !!(press & KEY_RIGHT) - !!(press & KEY_LEFT), dy = !!(press & KEY_DOWN) - !!(press & KEY_UP);
	if (press) tab.still = 0;
	if (press & (KEY_A | KEY_START | KEY_LEFT | KEY_RIGHT | KEY_UP | KEY_DOWN)) tab.asked_out = false;
	if (dx || dy) {
		if (tab.held >= 0) move_held(dx, dx ? 0 : dy);
		else move_on(dx, dx ? 0 : dy);
	}
	if (press & KEY_B) {
		if (tab.held < 0) leave();
		else if (gift(tab.held)) put();
		else put_back(tab.held);
	} else if (press & KEY_A) {
		if (tab.held >= 0) put();
		else if (tab.zone == AT_HATCH) send();
		else take(tab.at);
	} else if (press & KEY_START && tab.held < 0) tab.zone = AT_HATCH;
	if (tab.part == PART_PACK) talk();
}

/* (the reply MegaMan gave when they first packed one together) */
bool tab_note(void) { return friendship.project[FRIEND_TAB] > DUTY_CAFE; }

static void set_out(void) {
	if (xrom_loaded(XROM_BN5_DS_US)) duty_stage_song(JUKE_BN5, BN5_HOPE);
	else if (xrom_loaded(XROM_BN4_RED_SUN_US)) duty_stage_song(JUKE_BN4, BN4_HOPE);
	else duty_stage_song(BN6, SONG_WALKING);
}

static void sending(void) {
	int t = tab.age;
	if (t == CHUTE) set_out();
	if (t == LIDDED) audio_sfx(SFX_GUARD);
	if (t == OPENED) audio_sfx(SFX_DASH);
	if (t == CHUTE) audio_sfx(SFX_THROW);
	if (t == LANDED) audio_sfx(SFX_STEP);
	if (t == OPENS + 10) {
		audio_sfx(SFX_ITEM);
		tab_say(tab_opens(tab_note()), -1);
	}
	if (t == LIFTED) audio_sfx(SFX_CHIP_SELECT);
	if (t < OFF) return;
	tab.part = PART_WALK;
	tab.age = 0;
	tab_walk_plan();
}

bool tab_has(int thing) {
	for (int i = 0; i < tab.packed; ++i)
		if (tab.item[tab.order[i]].thing == thing) return true;
	return false;
}

static void top(void) {
	int t = tab.age;
	if (t == 4) tab_say(tab.walk.home ? tab_home(&tab.deal) : tab_stays(tab_has(THING_BLANKET)), -1);
	if (!tab.walk.home) {
		if (t == 60) duty_stage_result(DRAWN);
		if (t == STAY_CLOSE) duty_stage_close();
		return;
	}
	if (t == TOP_WAVE) audio_sfx(SFX_WARP);
	if (t == TOP_GONE) tab_say(NULL, -1);
	if (t == TOP_UP) audio_sfx(SFX_DASH);
	if (t == TOP_OPEN) duty_stage_result(WON);
	if (t == TOP_CLOSE) duty_stage_close();
}

static void play(uint32_t keys, uint32_t press) {
	(void)keys;
	++tab.tick;
	++tab.age;
	++tab.still;
	if (tab.part != PART_PACK) ++tab.voice.age;
	drift();
	switch (tab.part) {
	case PART_PACK: pack(press); break;
	case PART_SEND: sending(); break;
	case PART_WALK:
		if (press & KEY_A) tab.still = 0;
		if (tab_walk_tick()) break;
		tab.part = PART_TOP;
		tab.age = 0;
		tab.end = tab.walk.home ? DUTY_WELL : DUTY_SHORT;
		break;
	default: top();
	}
}

/* ---- the way through it ---- */

const DutyStage tab_stage = { .play = play, .draw = tab_draw, .shut = tab_draw_end, .game = BN6, .song = SONG_PACKING };

void tab_begin(int row) {
	(void)row;
	tab = (TabScene){ .deal = tab_deal(duty_here(), duty_lost()), .held = -1, .end = DUTY_NEVER };
	tab.items = tab.deal.shelves;
	for (int i = 0; i < tab.items; ++i) tab.item[i].thing = tab.deal.shelf[i];
	shelve();
	if (tab.deal.fixed.thing < THINGS) {
		TabItem *t = &tab.item[tab.items];
		*t = (TabItem){ .thing = tab.deal.fixed.thing, .lies = IN_BAG, .at = tab.deal.fixed.at };
		SDL_Point p = spot(t);
		t->x = (int16_t)p.x;
		t->y = (int16_t)p.y;
		tab.order[tab.packed++] = tab.items++;
	}
	tab.voice.place = -1;
}

/* (asked once, as the scene has closed) */
int tab_how(void) {
	if (tab.end == DUTY_WELL) duty_lost_heard();
	if (tab.end != DUTY_NEVER) tab_remember();
	return tab.end;
}

static void describe(const Patrol *p, FILE *f) {
	(void)p;
	TabPrize z = tab_prize_kept();
	fprintf(f, "rescueprize %d chips %d %d %d price %d\n", z.n, z.chip[0], z.chip[1], z.chip[2], z.price);
	if (!duty_stage_up()) return;
	static const char *const part[] = { "pack", "send", "walk", "top" };
	fprintf(f, "rescuepack %s age %d navi %d seed %u\n", part[tab.part], tab.age, tab.deal.navi, duty_here());
	fprintf(f, "rescuepad zone %d at %d held %d packed %d free %d worst %d\n", tab.zone, tab.at, tab.held, tab.packed, tab_free(), tab_worst());
	fprintf(f, "rescueway places %d%d%d%d glitter %d room %d leg %d of %d sits %d finds %d home %d\n", tab.deal.place[0], tab.deal.place[1],
		tab.deal.place[2], tab.deal.place[3], tab.deal.glitter, tab.deal.room, tab.now, tab.legs, tab.walk.sits, tab.walk.finds, tab.walk.home);
	for (int i = 0; i < tab.items; ++i) {
		SDL_Point at = middle(&tab.item[i]);
		fprintf(f, "rescuething %d is %d lies %d at %d x %d y %d\n", i, tab.item[i].thing, tab.item[i].lies, tab.item[i].at, at.x, at.y);
	}
	fprintf(f, "rescuesays %s\n", tab.voice.line ? tab.voice.line : "");
}

const Duty duty_tab = { .plan = &tab_plan, .describe = describe, .news = tab_news, .town = tab_town };
