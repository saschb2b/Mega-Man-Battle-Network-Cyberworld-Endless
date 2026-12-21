/* No run clock, battle RNG, inventory, stats or awards. Every puzzle
 * waits for input. Guts Quake and Energy Converter start moving on the first input. */
#include "cafe_game.h"

#include "audio.h"
#include "barista.h"
#include "cafe_radio.h"
#include "converter.h"
#include "director.h"
#include "emu.h"

static CafeGame game;

void cafe_game_end(void) {
	if (game.up && game.who == FRIEND_GUTS) cafe_radio_break(false);
	game.up = false;
	cafe_scene_end();
}
const CafeGame *cafe_game_view(void) { return game.up ? &game : NULL; }
bool cafe_game_playing(void) { return game.up; }
int cafe_game_result(void) { return game.result; }
bool director_cafe_playing(void) { return game.up && !game.result; }

/* Tab's Navi takes the first parcel. The two other players at
 * the table pick up the next two. The last customer speaks after
 * the shop closes, while the scene is already back on the field. */
int cafe_shop_customer(void) { return game.shop.customer; }

static int customer(int round) {
	int turn = round % FRIEND_SEATS;
	if (turn) {
		for (int i = 0; i < FRIEND_SEATS; ++i) {
			int who = friend_seated(i);
			if (who >= 0 && who != FRIEND_TAB && !--turn) return who;
		}
	}
	return FRIEND_TAB;
}

/* One step from where MegaMan actually is, even after a miss.
 * Each bit chooses an exit from the middle on a trip out and back. */
static int safe_lane(const CafeGame *g) {
	static const unsigned patterns[] = { 2, 5, 1, 6, 3, 4, 0, 7 };
	if (g->lane != 1) return 1;
	return patterns[g->round % 8] & (1u << (g->turn / 2)) ? 2 : 0;
}

void cafe_game_start(int who, int round, unsigned beat) {
	game = (CafeGame){ .up = true, .who = who, .face = friend_face(who), .was = ~0u,
		.round = round % 18, .lane = 1 };
	CafeGame *g = &game;
	int r = g->round;
	switch (who) {
	case CAFE_CONVERTER:
		g->face = friend_face(FRIEND_TAB);
		converter_start(round, beat);
		break;
	case CAFE_BARISTA:
		barista_start(round, beat);
		break;
	case FRIEND_ROLL:
		g->lane = g->tag.tell = r % 2;
		g->tag.route = beat % 5 < 3 ? g->lane : beat % 5 == 3 ? 1 - g->lane : 2;
		g->tag.watch = (g->lane + r) % 3;
		break;
	case FRIEND_GUTS:
		cafe_radio_break(true);
		g->quake.safe = safe_lane(g);
		break;
	case FRIEND_GLIDE:
		for (int i = 0; i < 3; ++i) g->patrol.at[i] = 2 + (i + r) % 3;
		break;
	case FRIEND_MICK:
		g->crew.dx = 1;
		g->crew.fire = r % 2 ? (1u << 4 | 1u << 7 | 1u << 11) : (1u << 3 | 1u << 7 | 1u << 14);
		break;
	case FRIEND_TAB:
		g->shop.customer = customer(r);
		g->face = friend_face(g->shop.customer);
		for (int i = 0; i < SHELF; ++i) g->shop.order[i] = (2 + r + (r % 2 ? 2 : 1) * i) % SHELF;
		break;
	}
	audio_sfx(SFX_CUSTOM_OPEN);
}

static void finish(int result) {
	game.finish = result;
	game.age = 0;
	audio_sfx(result == WON ? SFX_CONFIRM : result == DRAWN ? SFX_SELECT : SFX_CANCEL);
}

bool cafe_can_shift(int at, int dir, int count) {
	return at + dir >= 0 && at + dir < count;
}

static void cursor(int *at, uint32_t press, int prev, int next, int n) {
	int was = *at;
	if ((press & prev) && cafe_can_shift(*at, -1, n)) --*at;
	if ((press & next) && cafe_can_shift(*at, 1, n)) ++*at;
	if (*at != was) audio_sfx(SFX_CURSOR);
}

static void tag(CafeGame *g, uint32_t press) {
	if (!g->age) {
		int prev = g->lane;
		if (press & KEY_LEFT) g->lane = 0;
		if (press & KEY_RIGHT) g->lane = 1;
		if (press & (KEY_DOWN | KEY_UP)) g->lane = 2;
		if (prev != g->lane) audio_sfx(SFX_CURSOR);
		if (press & KEY_A) { g->age = 1; audio_sfx(SFX_STEP); }
		return;
	}
	bool caught = g->lane == (g->turn ? g->tag.watch : g->tag.route);
	if (++g->age == CONTACT) audio_sfx(caught ? SFX_GRAB : SFX_DASH);
	if (g->age < CHASE + REST) return;
	if (g->turn) {
		g->result = MISSED + g->tag.caught + !caught;
		return;
	}
	g->tag.caught = caught;
	g->turn = 1;
	g->age = 0;
	g->released = false;
	g->lane = 2;
	audio_sfx(SFX_SELECT);
}

int quake_phase(const CafeGame *g) { return g->age - Q_COUNT - g->turn * QUAKE; }
bool quake_window(int t) { return t >= HIT - Q_GRACE && t <= HIT + Q_GRACE; }

static void dodge(CafeGame *g, int t, uint32_t press) {
	/* A fresh tap commits the attempt. Holding through the count-in
	 * or drumming both directions cannot answer the next punch. */
	if (t > HIT + Q_GRACE) g->quake.judge = Q_LATE;
	else if (!(press & (KEY_UP | KEY_DOWN))) return;
	else if (!quake_window(t)) g->quake.judge = Q_EARLY;
	else if ((g->was & (KEY_UP | KEY_DOWN)) != (g->quake.safe < g->lane ? KEY_UP : KEY_DOWN))
		g->quake.judge = Q_WRONG;
	else {
		g->quake.judge = Q_DODGE;
		g->lane = g->quake.safe;
	}
	g->quake.step = t;
	if (g->quake.judge != Q_DODGE) {
		++g->quake.strikes;
		g->quake.hits |= 1u << g->turn;
	}
}

static void quake(CafeGame *g, uint32_t press) {
	if (!g->age && !(press & KEY_A)) return;
	++g->age;
	int t = quake_phase(g);
	if (t > QUAKE) {
		++g->turn;
		g->quake.safe = safe_lane(g);
		g->quake.judge = Q_WAIT;
		g->quake.step = 0;
		t = quake_phase(g);
	}
	if (t <= 1 && (g->age - 1) % Q_BEAT == 0) audio_sfx(SFX_PICKAXE);
	if (t <= 0) return;
	if (t == SLAM) audio_sfx(SFX_SHOCKWAVE);
	if (!g->quake.judge) dodge(g, t, press);
	/* Keep the third beat fixed even if the tap is a few frames late. */
	if (t == HIT) audio_sfx(g->quake.judge > Q_DODGE ? SFX_HURT : SFX_DASH);
	if (t > HIT && t == g->quake.step && g->quake.judge != Q_DODGE) audio_sfx(SFX_HURT);
	if (t == QUAKE && g->turn == WAVES - 1) finish(g->quake.strikes ? MISSED : WON);
}

/* Glide's advice on the BBS. The chosen tank is pushed three panels.
 * Every other tank advances one panel. Think as long as you like. */
static void patrol(CafeGame *g, uint32_t press) {
	if (!g->age) {
		/* A short negative count steps between rows, a positive
		 * count gives Glide time to react to the last gust. */
		if (g->turn < 0) ++g->turn;
		else if (g->turn > 0) --g->turn;
		int lane = g->lane;
		cursor(&g->lane, press, KEY_UP, KEY_DOWN, 3);
		if (lane != g->lane) g->turn = -6;
		if (!(press & KEY_A)) return;
		if (g->patrol.at[g->lane] > BAYS) { audio_sfx(SFX_ERROR); return; }
		for (int i = 0; i < 3; ++i) {
			int d = g->patrol.at[i];
			g->patrol.to[i] = d > BAYS ? d : d + (i == g->lane ? 3 : -1);
		}
		g->turn = 0;
		g->age = 1;
		audio_sfx(SFX_WIND);
		return;
	}
	if (++g->age < GUST) return;
	g->turn = 32;
	g->age = 0;
	int left = 0;
	for (int i = 0; i < 3; ++i) g->patrol.at[i] = g->patrol.to[i];
	for (int i = 0; i < 3; ++i) {
		int d = g->patrol.at[i];
		if (!d) { finish(MISSED); return; }
		if (d <= BAYS) ++left;
	}
	if (!left) finish(WON);
}

bool crew_crate(int x, int y) { return y == 1 && (x == 1 || x == 3); }
static bool inside(int x, int y) { return (unsigned)x < BAYS && (unsigned)y < 3; }

bool crew_clear(const CafeGame *g, int x, int y) {
	return inside(x, y) && !crew_crate(x, y) && !(g->crew.fire & (1u << (y * BAYS + x)));
}

int crew_ray(const CafeGame *g, int *target) {
	int x = g->crew.col, y = g->lane, range = 0;
	*target = -1;
	while (inside(x += g->crew.dx, y += g->crew.dy) && !crew_crate(x, y)) {
		++range;
		if (g->crew.fire & (1u << (y * BAYS + x))) {
			*target = y * BAYS + x;
			break;
		}
	}
	return range;
}

static void spray(CafeGame *g) {
	int target;
	g->turn = 0;
	g->crew.step = 0;
	g->crew.range = crew_ray(g, &target);
	g->crew.last = target;
	g->age = 1;
	audio_sfx(g->crew.range ? SFX_WAVE : SFX_ERROR);
}

static void crew(CafeGame *g, uint32_t press) {
	if (g->turn) --g->turn;
	if (g->age) {
		if (++g->age < SPRAY) return;
		g->age = 0;
		g->turn = 36; /* The pump operator reacts while MegaMan moves. */
		if (g->crew.last >= 0) g->crew.fire &= ~(1u << g->crew.last);
		if (!g->crew.fire) finish(WON);
		return;
	}
	if (g->crew.step) --g->crew.step;
	if (press & KEY_A) { spray(g); return; }
	if (!(press & (KEY_UP | KEY_DOWN | KEY_LEFT | KEY_RIGHT))) return;
	int dx = !!(press & KEY_RIGHT) - !!(press & KEY_LEFT);
	int dy = dx ? 0 : !!(press & KEY_DOWN) - !!(press & KEY_UP);
	if (!dx && !dy) return;
	if (g->crew.last < 0) g->turn = 0;
	g->crew.dx = dx;
	g->crew.dy = dy;
	int x = g->crew.col + dx, y = g->lane + dy;
	if (!crew_clear(g, x, y)) {
		g->crew.step = 0;
		return;
	}
	g->crew.col = x;
	g->lane = y;
	g->crew.step = 6;
	audio_sfx(SFX_STEP);
}

static void order(CafeGame *g, uint32_t press) {
	if (!g->shop.covered) {
		if (press & KEY_A) {
			g->shop.covered = true;
			g->shop.fold = 12;
			audio_sfx(SFX_DESC_CLOSE);
		}
		return;
	}
	if (g->shop.fold) --g->shop.fold;
	if (g->age) {
		if (++g->age < PACK) return;
		g->age = 0;
		if (g->shop.choice != g->shop.order[g->shop.packed]) finish(MISSED);
		else if (++g->shop.packed == SHELF) finish(WON);
		else audio_sfx(SFX_CHIP_OK);
		return;
	}
	if (g->shop.reach) --g->shop.reach;
	int prev = g->shop.choice;
	cursor(&g->shop.choice, press, KEY_LEFT, KEY_RIGHT, SHELF);
	if (prev != g->shop.choice) g->shop.reach = 8;
	if (!(press & KEY_A)) return;
	g->shop.fold = g->shop.reach = 0;
	g->age = 1;
	audio_sfx(SFX_CHIP_SELECT);
}

void director_cafe_keys(uint32_t keys) {
	uint32_t press = keys & ~game.was;
	game.was = keys;
	game.tick = (game.tick + 1) % 28800;
	if (press & KEY_B) { game.result = WALK_AWAY; audio_sfx(SFX_CANCEL); return; }
	if (game.finish) {
		if (++game.age >= REST) game.result = game.finish;
		return;
	}
	if (!(keys & KEY_A)) game.released = true;
	if (!game.released) return;
	switch (game.who) {
	case CAFE_CONVERTER:
		converter_keys(keys, press);
		game.result = converter_result();
		break;
	case CAFE_BARISTA:
		barista_keys(press);
		game.result = barista_result();
		break;
	case FRIEND_ROLL: tag(&game, press); break;
	case FRIEND_GUTS: quake(&game, press); break;
	case FRIEND_GLIDE: patrol(&game, press); break;
	case FRIEND_MICK: crew(&game, press); break;
	case FRIEND_TAB: order(&game, press); break;
	}
}

void cafe_game_describe(FILE *f) {
	const CafeGame *g = &game;
	if (!g->up) return;
	switch (g->who) {
	case CAFE_BARISTA: barista_describe(f); break;
	case CAFE_CONVERTER: converter_describe(f); break;
	case FRIEND_ROLL: fprintf(f, "tag %s lane %d age %d caught %d\n", g->turn ? "run" : "guard", g->lane, g->age, g->tag.caught); break;
	case FRIEND_GUTS: {
		static const char *const result[] = { "wait", "dodge", "early", "wrong", "late" };
		fprintf(f, "quake wave %d lane %d safe %d age %d hits %d %s\n", g->turn, g->lane,
			g->quake.safe, g->age, g->quake.strikes, result[g->quake.judge]);
		break;
	}
	case FRIEND_GLIDE: fprintf(f, "wind lane %d tanks %d %d %d\n", g->lane, g->patrol.at[0], g->patrol.at[1], g->patrol.at[2]); break;
	case FRIEND_MICK: fprintf(f, "crew at %d %d fire %u\n", g->crew.col, g->lane, g->crew.fire); break;
	case FRIEND_TAB: fprintf(f, "packgame cover %d packed %d choice %d customer %d\n", g->shop.covered, g->shop.packed, g->shop.choice, g->shop.customer); break;
	}
}
