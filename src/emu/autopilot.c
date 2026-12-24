/* The autopilot finds a path of floor panels from MegaMan's panel to the
 * exit (breadth first on the layer grid), by the layer's heal when he is
 * hurt, and holds the pad toward the next panel's centre. In battles it
 * reads the fight: the chips that go together on the Custom screen, each
 * used from a panel where it reaches an enemy, attacks stepped away from,
 * the buster charged in between; never a DarkChip (either net's: their
 * price is the run's max HP), never UNITE (a Soul costs a chip it would
 * have used: docs/multirom/). In text it taps A. Testing only. */
#include "autopilot.h"

#include "chip_entry.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "bn6.h"
#include "bn6_fields.h"
#include "bn6_forms.h"
#include "bn6_panels.h"
#include "camp.h"
#include "darkchips.h"
#include "data.h"
#include "director.h"
#include "emu.h"
#include "flags.h"
#include "layer_objs.h"
#include "liberation.h"
#include "net.h"
#include "netmap.h"
#include "run.h"
#include "lan_house.h"
#include "lanhp.h"
#include "town.h"

static bool weak(void) {
	const char *how = getenv("CYBERWORLD_AUTOPILOT");
	return how && !strcmp(how, "weak");
}
/* (weak: a scene of the story is the pad's to page, tests/scenarios/base_camp.py) */
bool autopilot_on(void) { return getenv("CYBERWORLD_AUTOPILOT") != NULL && !(weak() && camp_playing()); }

/* A battle's memory as the fight reads it: BN6's (BN5's battles on a
 * second core, which this read at their own addresses, left runs in issue
 * #82) */
typedef struct {
	uint8_t (*r8)(uint32_t);
	uint16_t (*r16)(uint32_t);
	uint32_t (*r32)(uint32_t);
	void (*w16)(uint32_t, uint16_t);
	uint32_t gamestate, phase, timer, gauge;
	uint32_t hand, cursor, picked, deck;
	uint32_t panels, panel_size, panel_flags;
	uint32_t t1, t1_count, t3, t3_count;
	int ready;             /* MegaMan's action when he can act */
} Battle;

static void bn6_write16(uint32_t a, uint16_t v) {
	uint8_t b[2] = { (uint8_t)v, (uint8_t)(v >> 8) };
	emu_write(a, b, 2);
}

static const Battle BN6_BATTLE = {
	emu_read8, emu_read16, emu_read32, bn6_write16, BN6_GAMESTATE, BN6_BATTLE_PHASE, BN6_BATTLE_TIMER, BN6_CUSTOM_GAUGE,
	BN6_CUSTOM_HAND, BN6_CUSTOM_CURSOR, BN6_CUSTOM_PICKED, BN6_BATTLE_DECK, BN6_FIELD_PANELS, BN6_PANEL_SIZE, BN6_PANEL_FLAGS,
	BN6_T1_OBJECTS, BN6_T1_COUNT, BN6_T3_OBJECTS, BN6_T3_COUNT, BN6_MEGAMAN_READY,
};
static const Battle *B = &BN6_BATTLE;

/* a solid object (a talker), or a piece of the area's game, stands on the panel */
static bool blocked(int x, int y) {
	for (int i = 0; i < layer.nobj; ++i)
		if (layer.obj[i].solid && (int)layer.obj[i].x == x && (int)layer.obj[i].y == y) return true;
	return autopilot_game_blocks(x, y);
}

static int search(int sx, int sy, int tx, int ty, bool avoid, int *nx, int *ny) {
	static int16_t prev[MAP_H][MAP_W];
	static int16_t q[MAP_W * MAP_H];
	for (int y = 0; y < MAP_H; ++y) for (int x = 0; x < MAP_W; ++x) prev[y][x] = -1;
	int h = 0, t = 0;
	q[t++] = (int16_t)(sy * MAP_W + sx);
	prev[sy][sx] = (int16_t)(sy * MAP_W + sx);
	while (h < t) {
		int c = q[h++], x = c % MAP_W, y = c / MAP_W;
		if (x == tx && y == ty) break;
		static const int d[4][2] = { { 1, 0 }, { -1, 0 }, { 0, 1 }, { 0, -1 } };
		for (int k = 0; k < 4; ++k) {
			int ax = x + d[k][0], ay = y + d[k][1];
			if (ax < 0 || ay < 0 || ax >= MAP_W || ay >= MAP_H || prev[ay][ax] >= 0 || layer.cell[ay][ax] != C_PATH || (avoid && blocked(ax, ay) && (ax != tx || ay != ty)) ||
				!layer_step_ok(x, y, ax, ay))
				continue;
			prev[ay][ax] = (int16_t)c;
			q[t++] = (int16_t)(ay * MAP_W + ax);
		}
	}
	if (prev[ty][tx] < 0) return 0;
	int c = ty * MAP_W + tx;
	while (prev[c / MAP_W][c % MAP_W] != sy * MAP_W + sx && c != sy * MAP_W + sx) c = prev[c / MAP_W][c % MAP_W];
	*nx = c % MAP_W;
	*ny = c / MAP_W;
	return 1;
}

/* The next panel towards (tx, ty): around talkers when possible, else past
 * them (MegaMan fits beside one on a panel). */
static int next_panel(int sx, int sy, int tx, int ty, int *nx, int *ny) {
	return search(sx, sy, tx, ty, true, nx, ny) || search(sx, sy, tx, ty, false, nx, ny);
}

/* CYBERWORLD_AUTOPILOT=weak: enemies keep 1 HP, so every battle is won and
 * what follows a win (a guardian's reward, the exit opening) can be tested. */
#define T1_SIZE    BN6_T1_SIZE
#define T1_MOST    BN6_T1_COUNT   /* (the most of either game's) */

/* battle object i, of the virus kind (T1) */
static uint32_t t1(uint32_t i) { return B->t1 + i * T1_SIZE; }

/* A battle object that is in play: flag bit 0 of its header, HP left. */
static bool alive(uint32_t o) { return (B->r8(o) & 1) && B->r16(o + BN6_T1_HP) > 0; }

/* Up or down to MegaMan's row towards the nearest enemy's, 0 when aligned
 * (PanelY at +0x13, Alliance at +0x16). */
static uint32_t toward_enemy_row(void) {
	int mine = -1, theirs = -1;
	for (uint32_t i = 0; i < B->t1_count; ++i) {
		uint32_t o = t1(i);
		if (!alive(o)) continue;
		int row = B->r8(o + BN6_T1_PANEL_Y);
		if (B->r8(o + BN6_T1_ALLIANCE) == 0) { if (mine < 0) mine = row; }
		else if (theirs < 0 || abs(row - mine) < abs(theirs - mine)) theirs = row;
	}
	if (mine < 0 || theirs < 0 || mine == theirs) return 0;
	return theirs < mine ? KEY_UP : KEY_DOWN;
}

/* Enemies at 1 HP, MegaMan topped up when low (HP +0x24, MaxHP +0x26, Alliance
 * +0x16), and enemies it has not hit after WEAK_FRAMES at none: what
 * follows a battle gets tested even where the autopilot fights badly
 * (planes out of its row, StarFish under water, Nightmares). */
#define WEAK_FRAMES 1200

static uint32_t battle_frames;   /* off the map in a row */

static void weaken_enemies(bool finish) {
	for (uint32_t i = 0; i < B->t1_count; ++i) {
		uint32_t o = t1(i);
		if (!(B->r8(o) & 1)) continue;
		int alliance = B->r8(o + BN6_T1_ALLIANCE), hp = B->r16(o + BN6_T1_HP), max = B->r16(o + BN6_T1_MAX_HP);
		if (alliance == 0 && hp > 0 && hp < 60) B->w16(o + BN6_T1_HP, (uint16_t)(max > hp ? max : 100));
		if (alliance == 1 && finish) B->w16(o + BN6_T1_HP, 0);
		else if (alliance == 1 && hp > 1) B->w16(o + BN6_T1_HP, 1);
	}
}

/* weak's battles and screens: a 480-frame rhythm of picking chips, OK and
 * the buster, blind to the screen (the docs' pictures and clips are timed
 * by it) */
static uint32_t rhythm_keys(uint32_t frame) {
	uint32_t t = frame % 480;
	if (t < 48) return (t % 12) < 4 ? KEY_A : 0;          /* pick chips */
	if (t < 60) return t < 52 ? KEY_START : 0;            /* to OK */
	if (t < 72) return t < 64 ? KEY_A : 0;                /* send */
	if (t % 40 < 6) return KEY_A;                          /* use a chip / advance text */
	uint32_t row = toward_enemy_row();                     /* line up, then the buster */
	if (row) return (t % 8) < 2 ? row : 0;
	return (t % 12) < 4 ? KEY_B : 0;
}

/* The fight otherwise, read from the battle's state (docs/rom/battle.md, the
 * autopilot's fight). The rhythm lost the first battles of every run: its
 * A took the hand's first chip alone (an Atk+10, say) and its B on the
 * Custom screen took that back, its START paused the fight 480 frames at a
 * time, and with no R the Custom screen never opened again, so MegaMan
 * fought on with the buster's 1 while the viruses hit him. */
#define PRESS         4     /* frames a button is held in the fight */
#define CUSTOM_PRESS  3     /* frames a press on the Custom screen is held, */
#define CUSTOM_GAP    6     /* ... and from one to the next */
#define CUSTOM_SLIDE  16    /* frames the Custom screen takes to slide in */
#define CHIP_PATIENCE 90    /* frames a chip waits for an enemy in reach before it braves attacks, and twice that before it is used where he stands */
#define CHARGE        120   /* frames B is held for a charged shot (10 times the buster's 1; it charges in 101-110 at Charge 1) */
#define BLOCKED       30    /* frames a step he can take leaves him where he stood: an obstacle on that panel (a rock of BN5's fields) */
#define SETTLED       20    /* frames an enemy stands on its panel before MegaMan goes to where he hits it */
#define CYCLE_WORTH   10    /* a chip picked: the one drawn in its place next time */
#define NAVI_HP       300   /* an enemy this strong is a navi (act 1's guardians have 400 and more, its viruses 200 at most) */

/* MegaMan's battle object, 0 if none is in play */
static uint32_t megaman(void) {
	for (uint32_t i = 0; i < B->t1_count; ++i) {
		uint32_t o = t1(i);
		if (alive(o) && B->r8(o + BN6_T1_ALLIANCE) == 0) return o;
	}
	return 0;
}

static uint32_t panel(int x, int y) { return B->panels + (uint32_t)(y * 8 + x) * B->panel_size; }

/* The panels of his side an obstacle stands on (a rock, as BN5's fields
 * place them), found by stepping there in vain: bit (y - 1) * 6 + x - 1,
 * for the battle */
static uint32_t obstacles;

/* Panel (x, y) for MegaMan: 0 not his side's, a hole or blocked, 1 his, 2
 * his and poison, which drains him while he stands on it */
static int panel_of(int x, int y) {
	if (x < 1 || x > 6 || y < 1 || y > 3 || B->r8(panel(x, y) + BN6_PANEL_ALLIANCE) != 0) return 0;
	if (obstacles >> ((y - 1) * 6 + x - 1) & 1) return 0;
	int type = B->r8(panel(x, y) + BN6_PANEL_TYPE);
	return type <= BN6_PANEL_HOLE ? 0 : type == BN6_PANEL_POISON ? 2 : 1;
}

/* A chip's reach by its kind (src/core/data.c): an enemy lo to hi columns
 * ahead, `rows` rows either side; false for one that hits no one panel (a
 * recovery, a grab, a Navi), used where MegaMan stands. The buster is a
 * shot. */
static bool chip_reach(int kind, int *lo, int *hi, int *rows) {
	*lo = 1; *hi = 5; *rows = 0;
	switch (kind) {
	case CK_SWORD: *hi = 1; return true;
	case CK_WIDESWORD: *hi = 1; *rows = 1; return true;
	case CK_LONGSWORD: *hi = 2; return true;
	case CK_TORNADO: *lo = *hi = 2; return true;
	case CK_BOMB: *lo = *hi = 3; return true;
	case CK_FLAME: *hi = 3; return true;
	case CK_CANNON: case CK_AIRSHOT: case CK_VULCAN: case CK_SPREADER: case CK_WAVE: case CK_CROSSGUN: return true;
	default: return false;
	}
}

/* The frames each battle object has stood on its panel */
static uint16_t foe_still[T1_MOST];
static uint8_t foe_at[T1_MOST];

static void watch_still(void) {
	for (uint32_t i = 0; i < B->t1_count; ++i) {
		uint32_t o = t1(i);
		uint8_t at = (uint8_t)(B->r8(o + BN6_T1_PANEL_Y) << 4 | B->r8(o + BN6_T1_PANEL_X));
		foe_still[i] = at == foe_at[i] && alive(o) ? (uint16_t)(foe_still[i] < 0xFFFF ? foe_still[i] + 1 : foe_still[i]) : 0;
		foe_at[i] = at;
	}
}

/* The way MegaMan faces in the fight: 1 right, as BN6 always has him,
 * -1 left, turned round on a Surrounded field (turn_round); a chip's reach
 * runs that way (the autopilot lost act 5's Surrounded panels by time up:
 * turned to the foes behind him, it read every reach as to his right, so
 * its charged shot was never let go and its chips waited their patience
 * out) */
static int facing = 1;

/* Whether a chip with that reach hits an enemy from (x, y), counting only
 * those settled on their panel where `settled` (DiveMan, changing rows,
 * was gone before MegaMan got there); *in_row, whether one stands in row y */
static bool reaches(int x, int y, int lo, int hi, int rows, bool settled, bool *in_row) {
	bool hit = false;
	*in_row = false;
	for (uint32_t i = 0; i < B->t1_count; ++i) {
		uint32_t o = t1(i);
		if (!alive(o) || B->r8(o + BN6_T1_ALLIANCE) == 0) continue;
		int dx = (B->r8(o + BN6_T1_PANEL_X) - x) * facing, dy = B->r8(o + BN6_T1_PANEL_Y) - y;
		if (dy == 0) *in_row = true;
		if (dx >= lo && dx <= hi && abs(dy) <= rows && (!settled || foe_still[i] >= SETTLED)) hit = true;
	}
	return hit;
}

/* What standing on panel (x, y) risks: an enemy's attack on it (the panel
 * BN6 lights), or a thrown one coming down on it (a mine), DANGER_ON; one
 * coming at it down the row (a wave, a torpedo) two panels off or nearer,
 * or beside it and not past it (a bubble turns onto him), DANGER_NEAR; one
 * further off, DANGER_FAR. Attacks past the panel, moving off, do not
 * count. */
#define DANGER_ON   600
#define DANGER_NEAR 150
#define DANGER_FAR  20

static int danger(int x, int y) {
	if (B->r32(panel(x, y) + B->panel_flags) & BN6_PANEL_STRUCK) return DANGER_ON;
	int d = 0;
	for (int ax = x + 1; ax <= 6; ++ax)
		if (B->r32(panel(ax, y) + B->panel_flags) & BN6_PANEL_STRUCK) { d = ax - x <= 2 ? DANGER_NEAR : DANGER_FAR; break; }
	for (uint32_t i = 0; i < B->t3_count; ++i) {
		uint32_t o = B->t3 + i * T1_SIZE;
		int ox = B->r8(o + BN6_T1_PANEL_X), oy = B->r8(o + BN6_T1_PANEL_Y);
		if (!(B->r8(o) & 1) || B->r8(o + BN6_T1_ALLIANCE) == 0 || ox < 1 || ox > 6) continue;
		if ((ox == x && oy == y) || (B->r8(o + BN6_T1_FUTURE_X) == x && B->r8(o + BN6_T1_FUTURE_Y) == y)) return DANGER_ON;
		int near = ox < x ? 0 : oy == y ? (ox - x <= 2 ? DANGER_NEAR : DANGER_FAR) : abs(oy - y) == 1 && ox - x <= 1 ? DANGER_NEAR : 0;
		if (near > d) d = near;
	}
	return d;
}

/* A step's risk, never taken from a panel that has less: poison (1), an
 * attack on the panel (2) */
static int risk(int x, int y) { return (panel_of(x, y) == 2 ? 1 : 0) + (danger(x, y) >= DANGER_ON ? 2 : 0); }

/* Where MegaMan goes with the chip of `kind` he holds (-1 none): his own
 * panel where it hits from there, else the panel of his side nearest him
 * from which it hits an enemy settled on its panel; where none does (a
 * sword's enemy in the back row) or he holds none, the nearest panel out
 * of the enemies' rows, the further back the better. Never poison where he
 * has a choice, a panel that is not plain (a conveyor carries him off it)
 * only where it pays, and away from attacks unless `bold` (a chip that has
 * waited long enough). True when he can strike from (*tx, *ty). */
static bool spot(int kind, int col, int row, bool bold, int *tx, int *ty) {
	int lo = 0, hi = 0, rows = 0, best = -1;
	bool aims = kind >= 0 && chip_reach(kind, &lo, &hi, &rows), strike = false;
	*tx = col; *ty = row;
	if (kind >= 0 && !aims) return true;
	for (int y = 1; y <= 3; ++y)
		for (int x = 1; x <= 6; ++x) {
			int p = panel_of(x, y);
			if (!p) continue;
			bool in_row, hit = aims && reaches(x, y, lo, hi, rows, x != col || y != row, &in_row);
			if (!aims) reaches(x, y, 1, 5, 0, false, &in_row);
			int d = danger(x, y), cost = abs(x - col) + abs(y - row) + (bold && hit && d < DANGER_ON ? 0 : d);
			cost += p == 2 ? 1000 : B->r8(panel(x, y) + BN6_PANEL_TYPE) != BN6_PANEL_PLAIN ? 200 : 0;
			if (!hit) cost += 100 + (in_row ? 40 : 0) + x * 2;
			if (best < 0 || cost < best) { best = cost; *tx = x; *ty = y; strike = hit; }
		}
	return strike;
}

/* A chip's kind (src/core/data.c's table); one it lacks is a shot where
 * it does damage, else used where MegaMan stands (BusterUp, a capsule) */
static int chip_kind(int id) {
	const ChipDef *d = chip_def(id);
	ChipInfo ci;
	if (d->rom_id == id) return d->kind;
	chip_info(id, &ci);
	return ci.power > 0 ? CK_CANNON : CK_COUNT;
}

/* What a chip is worth to the autopilot: its damage where it hits from any
 * column; half that where it needs a column of its own (a sword, a bomb)
 * and an enemy stands where it reaches from his side, a quarter while none
 * does; a recovery its HP when MegaMan is down that much; a grab a little,
 * anything else 1 */
static int chip_worth(int id, int hurt) {
	int kind = chip_kind(id), lo, hi, rows;
	ChipInfo ci;
	chip_info(id, &ci);
	if (kind == CK_RECOVER) return hurt >= chip_def(id)->param ? chip_def(id)->param : 1;
	if (kind == CK_AREAGRAB) return 10;
	if (kind == CK_ATKPLUS) return 0;
	if (ci.power <= 0) return 1;
	if (!chip_reach(kind, &lo, &hi, &rows) || hi >= 5) return ci.power;
	for (int y = 1; y <= 3; ++y)
		for (int x = 1; x <= 6; ++x) {
			bool in_row;
			if (panel_of(x, y) == 1 && reaches(x, y, lo, hi, rows, false, &in_row)) return ci.power / 2;
		}
	return ci.power / 4;
}

/* The hand's slots to pick, in order: of the groups the game takes
 * together (chips of one code, * going with any, or copies of one chip),
 * the one worth the most, each chip picked worth CYCLE_WORTH more (one
 * left on the Custom screen stays in the hand: a hand of swords the
 * enemies never came near for stood a whole battle); a grab first, then
 * the attacks (those that hit from anywhere before those that need a
 * column), the Atk+ after them, a recovery last */
/* The hand's chip i (chip | code << 9), 0xFFFF for none, and for a
 * DarkChip of either net's (BN6's own, the registry's of BN5's: every kind,
 * darkchips.h) or a dark chip of BN4's, never picked, as it costs the run
 * max HP (docs/game/meta/) */
static bool dark_chip(int id) { return dark_chip_kind(id) >= 0 || dark_bn6_kind(id) >= 0 || dark_bn4_is(id); }

static int hand_chip(int i) {
	int c = B->r16(B->deck + 2 * (uint32_t)i);
	return c == 0xFFFF || dark_chip((int)chip_entry_id(c)) ? 0xFFFF : c;
}

static int plan_picks(int *slots) {
	int n = B->r8(B->hand), hurt = 0, best = 0, nbest = 0;
	uint32_t me = megaman();
	if (n > 5) n = 5;   /* (the top row) */
	if (me) hurt = B->r16(me + BN6_T1_MAX_HP) - B->r16(me + BN6_T1_HP);
	for (int g = 0; g < 26 + n; ++g) {
		int bucket[5][5], k[5] = { 0 }, value = 0, plus = 0, lo, hi, rows;
		int name = g < 26 ? -1 : (int)chip_entry_id(hand_chip(g - 26));
		for (int i = 0; i < n; ++i) {
			int c = hand_chip(i), id = (int)chip_entry_id((uint16_t)c), code = (int)chip_entry_code((uint16_t)c), kind = chip_kind(id), at;
			if (c == 0xFFFF || (g < 26 ? code != g && code != 26 : id != name)) continue;
			if (kind == CK_ATKPLUS) { plus += chip_def(id)->param; at = 3; }
			else if (kind == CK_AREAGRAB) at = 0;
			else if (kind == CK_RECOVER) at = 4;
			else at = chip_reach(kind, &lo, &hi, &rows) && hi < 5 ? 2 : 1;
			value += chip_worth(id, hurt) + CYCLE_WORTH;
			bucket[at][k[at]++] = i;
		}
		if (k[1] + k[2]) value += plus;
		else k[3] = 0;
		if (value <= best) continue;
		best = value;
		nbest = 0;
		for (int a = 0; a < 5; ++a)
			for (int j = 0; j < k[a]; ++j) slots[nbest++] = bucket[a][j];
	}
	return nbest;
}

/* On the Custom screen: the planned chips, the cursor read to each (left
 * and right along the top row), then OK. A pick the game refuses twice is
 * left. */
static uint32_t custom_keys(uint32_t n) {
	static int plan[5], nplan, next, tries, picked;
	static uint32_t key;
	if (n < CUSTOM_SLIDE) return 0;
	if ((n - CUSTOM_SLIDE) % CUSTOM_GAP) return (n - CUSTOM_SLIDE) % CUSTOM_GAP < CUSTOM_PRESS ? key : 0;
	if (n == CUSTOM_SLIDE) {
		nplan = plan_picks(plan);
		next = tries = 0;
		picked = B->r8(B->picked);
	}
	int now = B->r8(B->picked);
	if (now > picked || tries >= 2) { ++next; tries = 0; }
	picked = now;
	int target = next < nplan ? plan[next] : BN6_CUSTOM_OK, cursor = B->r8(B->cursor);
	if (cursor == target) { key = KEY_A; ++tries; }
	else key = cursor > target ? KEY_LEFT : KEY_RIGHT;
	return key;
}

/* A navi in the fight: the charged shot's 10 is not worth a step into his
 * row, where his attacks go */
static bool navi_fight(void) {
	for (uint32_t i = 0; i < B->t1_count; ++i) {
		uint32_t o = t1(i);
		if (alive(o) && B->r8(o + BN6_T1_ALLIANCE) != 0 && B->r16(o + BN6_T1_MAX_HP) >= NAVI_HP) return true;
	}
	return false;
}

/* A step from (col, row) toward (tx, ty), the row first, onto a panel no
 * riskier than his own; where the row's step is blocked in his own
 * column, a step aside to go round it. *nx, *ny the panel it goes to. */
static uint32_t step_toward(int col, int row, int tx, int ty, int *nx, int *ny) {
	int dy = ty > row ? 1 : ty < row ? -1 : 0, dx = tx > col ? 1 : tx < col ? -1 : 0, here = risk(col, row);
	*nx = col; *ny = row;
	if (dy && panel_of(col, row + dy) && risk(col, row + dy) <= here) { *ny = row + dy; return dy > 0 ? KEY_DOWN : KEY_UP; }
	if (dy && !dx && !panel_of(col, row + dy)) dx = col < 3 ? 1 : -1;
	if (dx && panel_of(col + dx, row) && risk(col + dx, row) <= here) { *nx = col + dx; return dx > 0 ? KEY_RIGHT : KEY_LEFT; }
	return 0;
}

/* A step toward (tx, ty) from his panel (col, row) on this frame (`pulse`
 * its press); a step he could take all along that never moved him marks
 * the panel blocked, and the way goes round it */
static uint32_t step_on(int col, int row, int tx, int ty, bool ready, bool pulse) {
	static uint32_t tried;
	static int at_col, at_row;
	if (col != at_col || row != at_row) { at_col = col; at_row = row; tried = 0; }
	int nx, ny;
	uint32_t step = step_toward(col, row, tx, ty, &nx, &ny);
	if (step && ready && ++tried > BLOCKED) { obstacles |= 1u << ((ny - 1) * 6 + nx - 1); tried = 0; }
	return pulse ? step : 0;
}

/* Surrounded (a liberation's battle, liberation_field.c): where every foe
 * left stands behind him, L turns MegaMan round to them, once he can act */
static bool turn_round(uint32_t me) {
	uint32_t ai = B->r32(me + BN6_T1_AI_DATA);
	int col = B->r8(me + BN6_T1_PANEL_X);
	if (!ai || !(B->r32(ai + BN6_AI_MODES) & BN6_AI_TURNS) || B->r8(me + BN6_T1_ACTION) != B->ready) return false;
	bool left = B->r8(me + BN6_T1_FLIP) != 0;
	int ahead = 0, behind = 0;
	for (uint32_t i = 0; i < B->t1_count; ++i) {
		uint32_t o = t1(i);
		if (!alive(o) || B->r8(o + BN6_T1_ALLIANCE) == 0) continue;
		int c = B->r8(o + BN6_T1_PANEL_X);
		if (c == col) continue;
		if ((c < col) == left) ++ahead;
		else ++behind;
	}
	return behind && !ahead;
}

/* A frame of the fight, MegaMan's object `me`: B held without a chip, the
 * charged shot let go where a shot hits */
static uint32_t charge;   /* frames B has been held */

static uint32_t fight_frame(uint32_t me, uint32_t frame) {
	static uint32_t held_for;
	static int held = -1, hp;
	watch_still();
	int chip = B->r16(me + BN6_T1_CHIP), col = B->r8(me + BN6_T1_PANEL_X), row = B->r8(me + BN6_T1_PANEL_Y), tx, ty;
	if (chip != held) { held = chip; held_for = 0; }
	facing = B->r8(me + BN6_T1_FLIP) ? -1 : 1;
	if (B->r16(me + BN6_T1_HP) < hp) charge = 0;   /* (a hit ends the charge) */
	hp = B->r16(me + BN6_T1_HP);
	/* (A and R once he can act: an A pressed in a step was taken as the
	 * step ended, wherever that left him) */
	bool has = chip != 0xFFFF, ready = B->r8(me + BN6_T1_ACTION) == B->ready, pulse = frame % (2 * PRESS) < PRESS;
	if (!has && B->r16(B->gauge) >= 0x4000) { charge = 0; return ready && pulse ? KEY_R : 0; }
	bool waited = has && ++held_for > CHIP_PATIENCE;
	int kind = has ? chip_kind(chip) : charge >= CHARGE && !navi_fight() ? CK_CANNON : -1;
	bool strike = spot(kind, col, row, waited, &tx, &ty);
	if (has && held_for > 2 * CHIP_PATIENCE && !strike) { strike = true; tx = col; ty = row; }
	uint32_t buster = has ? 0 : KEY_B;
	charge = buster ? charge + 1 : 0;
	if (tx != col || ty != row) return step_on(col, row, tx, ty, ready, pulse) | buster;
	if (has) return strike && ready && pulse ? KEY_A : 0;
	if (strike) { charge = 0; return 0; }
	return buster;
}

static uint32_t fight_keys(uint32_t frame) {
	static uint32_t custom, clock;
	if (B->r8(B->gamestate) != BN6_SUB_BATTLE) { custom = 0; obstacles = 0; return frame % 20 < PRESS ? KEY_A : 0; }
	if (B->r8(B->phase) == BN6_PHASE_CUSTOM) {
		charge = 0;
		return custom_keys(custom++);
	}
	custom = 0;
	/* (the clock holds through BATTLE START!, the results and a chat: A) */
	uint32_t was = clock, me = megaman();
	clock = B->r32(B->timer);
	if (clock == was || !me) { charge = 0; return frame % 20 < PRESS ? KEY_A : 0; }
	if (turn_round(me)) { charge = 0; return frame % (2 * PRESS) < PRESS ? KEY_L : 0; }
	return fight_frame(me, frame);
}

/* On the Custom screen, no A on a DarkChip (the rhythm's blind picks: it
 * steps past it) nor on UNITE or the Beast Out emblem under OK (the fight
 * keeps its chips: a Soul would take the last one picked) */
static uint32_t custom_guard(uint32_t keys) {
	if (!(keys & KEY_A) || B->r8(B->gamestate) != BN6_SUB_BATTLE || B->r8(B->phase) != BN6_PHASE_CUSTOM) return keys;
	int cursor = B->r8(B->cursor);
	if (cursor == BN6_CUSTOM_EMBLEM) return (keys & ~KEY_A) | KEY_UP;
	if (cursor < B->r8(B->hand) && cursor < 10 && hand_chip(cursor) == 0xFFFF && B->r16(B->deck + 2u * (uint32_t)cursor) != 0xFFFF)
		return (keys & ~KEY_A) | KEY_RIGHT;
	return keys;
}

/* The layer's heal when MegaMan is hurt; once he has been healed on a
 * layer, only when he is down to half his HP or the guardian is next:
 * walked back to after every scratch, a heal far from the exit met new
 * battles both ways (seed 12 fought eight on its second layer). A Prog's
 * one patch a layer given (issue #71), never again: the Heals helper's
 * heal as often as asked. */
static bool heal_panel(bool guardian, int *x, int *y) {
	static int healed_on = -1, going = -1;
	if (!(run.helpers & HELP_HEALS) && flag_get(LAYER_HEAL_TOLD_FLAG)) return false;
	int hp = emu_read16(BN6_NAVI_HP), max = emu_read16(BN6_NAVI_MAX_HP);
	if (hp >= max) {
		if (going == run.depth) healed_on = run.depth;
		going = -1;
		return false;
	}
	if (healed_on == run.depth && hp * 2 > max && !guardian) return false;
	if (autopilot_game_heal(x, y)) { going = run.depth; return true; }
	for (int i = 0; i < layer.nobj && layer.game.kind != GAME_KITCHEN; ++i)
		if (layer.obj[i].type == OBJ_HEAL) {
			*x = (int)layer.obj[i].x;
			*y = (int)layer.obj[i].y;
			going = run.depth;
			return true;
		}
	return false;
}

/* At home: in Lan's room onto the PC, then R there, in his house up the
 * stairs, in the town along the streets to its jack-in (home's: its front
 * door), R at a jack-in; in Lan's HP onto the first way's portal */
enum { AWAY, HOME_WALK, HOME_KEYS };
/* (CYBERWORLD_AUTOPILOT_BACK=N: N trips back first, through the older
 * portals, docs/world/home/) */
static int trips_wanted(void) {
	const char *v = getenv("CYBERWORLD_AUTOPILOT_BACK");
	return v ? atoi(v) : 0;
}

/* (CYBERWORLD_AUTOPILOT_ROUTE: a dark layer's special route sought on its
 * board, liberation_auto.c, and its way taken at home: docs/game/liberation/special-routes.md,
 * Special routes) */
static bool route_wanted(void) {
	static int want = -1;
	if (want < 0) want = getenv("CYBERWORLD_AUTOPILOT_ROUTE") != NULL;
	return want;
}

/* The ROUTE panel's keys (docs/game/ways-on.md): its first row, the act's
 * own way or its second layer as it is; in Lan's HP the special route's
 * where it is sought, and a trip back first where one is wanted (the ways
 * back's page, its first row) */
static uint32_t route_keys(uint32_t frame) {
	static int alt = -1;   /* (CYBERWORLD_AUTOPILOT_ALT: an act's risked layer taken at its first layer's exit pad, the second row) */
	if (alt < 0) alt = getenv("CYBERWORLD_AUTOPILOT_ALT") != NULL;
	bool hp = director_in_hp(), back = hp && run.clock < trips_wanted() && director_older_portal() >= 0;
	if (frame % 32 >= 2) return 0;
	if (back != (director_fork_page() == 1)) return KEY_R;
	int want = alt;
	if (back) want = 0;
	else if (hp) want = route_wanted() && director_route_portal() > 0 ? director_route_portal() : 0;
	return director_fork_row() != want ? KEY_DOWN : KEY_A;
}

static int home_goal(int px, int py, uint32_t frame, int *wx, int *wy, uint32_t *keys) {
	/* (a liberation's board, docs/game/liberation/: its own play) */
	if (lib_on()) { *keys = lib_auto_keys((int)frame); return HOME_KEYS; }
	if (autopilot_game_keys(frame, keys)) return HOME_KEYS;
	/* (a reward pick's screen: its first row taken, as the chat box's
	 * options were, A after a rest, as its keys want: reward_pick_state.h) */
	if (director_pick_shown()) { *keys = frame % 32 < 2 ? KEY_A : 0; return HOME_KEYS; }
	if (director_radio_at()) { *keys = frame % 12 == 0 ? KEY_A : 0; return HOME_KEYS; }
	if (director_fork_shown()) { *keys = route_keys(frame); return HOME_KEYS; }
	if (director_in_hp()) {
		lanhp_portal_spot(0, wx, wy);
		return HOME_WALK;
	}
	if (!director_in_town()) return AWAY;
	int number = emu_read8(BN6_MAP_NUMBER);
	if (lan_house_map(emu_read8(BN6_MAP_GROUP), number)) {
		if (number == LAN_ROOM && lan_room_on_pc(px, py)) { *keys = frame % 16 < 2 ? KEY_R : 0; return HOME_KEYS; }
		return lan_house_way(number, px, py, wx, wy) ? HOME_WALK : AWAY;
	}
	const TownInfo *ti = town_info();
	if (town_is_home()) { *wx = ti->port_x; *wy = ti->port_y; return HOME_WALK; }
	if (abs(px - ti->port_x) + abs(py - ti->port_y) < 6) { *keys = frame % 16 < 2 ? KEY_R : 0; return HOME_KEYS; }
	if (!town_route(px, py, wx, wy)) { *wx = ti->port_x; *wy = ti->port_y; }
	return HOME_WALK;
}

/* A chat paged with A; the route's link's question, the cursor on No: one
 * press across to Yes first, as LEFT goes round the two; and a way back's
 * while a trip is still wanted (its question came with issue #110, and
 * the autopilot's A answered No to it for good: tests/scenarios/home_hp.py) */
static uint32_t chat_keys(uint32_t frame) {
	static int asked;
	if ((route_wanted() || run.clock < trips_wanted()) && director_in_hp() && emu_read8(BN6_CHATBOX_OPTIONS) >= 2) {
		if (++asked < 20) return asked >= 8 && asked < 10 ? KEY_LEFT : 0;
	} else asked = 0;
	return (frame / 4) & 1 ? KEY_A : 0;
}

/* The panel he makes for on a layer, `talk` where somebody stands on it;
 * false while he stays where he is */
static bool layer_goal(int *x, int *y, bool *talk) {
	if (!director_goal_panel(x, y, talk)) return false;
	/* (weak walks as its pictures were timed, hurt or not) */
	if (!weak() && heal_panel(*talk, x, y)) *talk = true;
	bool there;
	if (!autopilot_game_shelter(x, y, &there)) return true;
	*talk = false;
	return !there;
}

uint32_t autopilot_keys(void) {
	static uint32_t frame;
	++frame;
	int mode = emu_read8(emu_read32(BN6_TOOLKIT));
	if (mode != BN6_MODE_GAME || emu_read8(BN6_GAMESTATE) != BN6_SUB_MAP) {
		if (!weak()) return custom_guard(fight_keys(frame));
		weaken_enemies(++battle_frames > WEAK_FRAMES);
		return custom_guard(rhythm_keys(frame));
	}
	battle_frames = 0;
	if (emu_read8(BN6_CHATBOX)) return chat_keys(frame);
	int px = bn6_player_x(), py = bn6_player_y();
	int cx, cy, ex, ey, nx, ny;
	bool talk = false;
	int wx, wy;
	uint32_t home_keys = 0;
	int home = home_goal(px, py, frame, &wx, &wy, &home_keys);
	if (home == HOME_KEYS) return home_keys;
	if (home == AWAY) {
		if (!netmap_panel(px, py, &cx, &cy) || !layer_goal(&ex, &ey, &talk)) return 0;
		if (cx < 0 || cy < 0 || cx >= MAP_W || cy >= MAP_H || !next_panel(cx, cy, ex, ey, &nx, &ny)) { nx = ex; ny = ey; }
		netmap_world(nx, ny, &wx, &wy);
	}
	/* the pad direction whose world motion best follows the path (UP moves
	 * +X -Y, RIGHT +X +Y, DOWN -X +Y, LEFT -X -Y; diagonals one axis) */
	static const struct { int x, y; uint32_t k; } dirs[8] = {
		{ 7, -7, KEY_UP }, { 10, 0, KEY_UP | KEY_RIGHT }, { 7, 7, KEY_RIGHT }, { 0, 10, KEY_DOWN | KEY_RIGHT },
		{ -7, 7, KEY_DOWN }, { -10, 0, KEY_DOWN | KEY_LEFT }, { -7, -7, KEY_LEFT }, { 0, -10, KEY_UP | KEY_LEFT },
	};
	/* beside the guardian or the heal: face him and talk (A also answers Yes) */
	if (talk) {
		int gx, gy;
		netmap_world(ex, ey, &gx, &gy);
		if (abs(gx - px) + abs(gy - py) < 40) {
			if (frame % 8 < 2) return KEY_A;
			wx = gx; wy = gy;   /* walk into him: MegaMan faces him */
		}
	}
	/* stuck on something (a Mystery Data, an NPC, a corner): take it, then
	 * try each direction in turn */
	static int last_x, last_y, still, unstick, tries;
	still = px == last_x && py == last_y ? still + 1 : 0;
	last_x = px; last_y = py;
	if (still > 45) { still = 0; unstick = 30; ++tries; }
	if (unstick > 0) {
		--unstick;
		if (unstick > 24) return unstick & 1 ? KEY_A : 0;
		return dirs[tries % 8].k;
	}
	int dx = wx - px, dy = wy - py;
	if (abs(dx) + abs(dy) < 3) return 0;
	uint32_t k = 0;
	long best = -1000000;
	for (int i = 0; i < 8; ++i) {
		long d = (long)dirs[i].x * dx + (long)dirs[i].y * dy;
		if (d > best) { best = d; k = dirs[i].k; }
	}
	return k;
}
