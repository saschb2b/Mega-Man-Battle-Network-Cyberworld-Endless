/* op_battle_ai.h. Autonomous MegaMan controller for Operation Battle:
 * reads live BN6 battle RAM (panels, enemies, T3 attacks) and outputs virtual
 * GBA keys so BN6's own physics, panels, statuses and NaviCust programs run
 * identically to normal combat. */
#include "op_battle_ai.h"

#include <stdlib.h>

#include "bn6.h"
#include "bn6_fields.h"
#include "bn6_panels.h"
#include "buttons.h"
#include "data.h"
#include "emu.h"
#include "op_battle_state.h"

#define AI_REACT_DELAY  6     /* realistic reaction cadence (frames) on fresh threats */
#define AI_STEP_CADENCE 8     /* frames between movement inputs */
#define AI_CHARGE_TIME  112   /* hold B for charged buster shot */
#define AI_CHIP_WAIT    48    /* max frames to align for a slotted chip before firing anyway */
#define AI_BLOCK_T      24    /* frames pushing into a blocked panel marks it as obstacle */
#define AI_DANGER_ON    600
#define AI_DANGER_NEAR  150
#define AI_DANGER_FAR   20

/* The field is unchanged while the operator chooses a chip and MegaMan
 * scores his candidate panels. Keep the 18 panels once, and scan the two
 * object pools once per decision instead of once per candidate (#1130). */
static struct {
	uint8_t floor[4][7];
	bool struck[4][7];
	int front;
	struct { uint8_t x, y; } foes[BN6_T1_COUNT];
	struct { uint8_t x, y, fx, fy; } attacks[BN6_T3_COUNT];
	int nfoes, nattacks;
} field;

int op_ai_field(void) {
	int front = 1;
	field.front = 1;
	for (int y = 1; y <= 3; ++y) {
		for (int x = 1; x <= 6; ++x) {
			uint32_t p = BN6_FIELD_PANELS + (uint32_t)(y * BN6_FIELD_COLUMNS + x) * BN6_PANEL_SIZE;
			field.struck[y][x] = (emu_read32(p + BN6_PANEL_FLAGS) & BN6_PANEL_STRUCK) != 0;
			field.floor[y][x] = 0;
			if (emu_read8(p + BN6_PANEL_ALLIANCE)) continue;
			int type = emu_read8(p + BN6_PANEL_TYPE);
			if (type <= BN6_PANEL_HOLE) continue;
			if (x > front) front = x;
			if ((OP.ai_obstacles >> ((y - 1) * 6 + x - 1)) & 1u) continue;
			field.floor[y][x] = type == BN6_PANEL_POISON ? 2 : 1;
			if (x > field.front) field.front = x;
		}
	}
	return front;
}

static uint32_t read_actors(void) {
	uint32_t me = 0;
	field.nfoes = 0;
	for (uint32_t i = 0; i < BN6_T1_COUNT; ++i) {
		uint32_t o = BN6_T1_OBJECTS + i * BN6_T1_SIZE;
		if (!(emu_read8(o + BN6_T1_IN_PLAY) & 1) || !emu_read16(o + BN6_T1_HP)) continue;
		if (!emu_read8(o + BN6_T1_ALLIANCE)) {
			if (!me) me = o;
			continue;
		}
		int k = field.nfoes++;
		int x = emu_read8(o + BN6_T1_PANEL_X), y = emu_read8(o + BN6_T1_PANEL_Y);
		field.foes[k].x = x;
		field.foes[k].y = y;
		/* A charging foe like Armadill is itself the attack. As it
		 * crosses our floor, score it like a lit panel in that row. */
		if (x >= 1 && x <= 6 && y >= 1 && y <= 3 && field.floor[y][x]) field.struck[y][x] = true;
	}
	return me;
}

static void read_attacks(void) {
	field.nattacks = 0;
	for (uint32_t i = 0; i < BN6_T3_COUNT; ++i) {
		uint32_t o = BN6_T3_OBJECTS + i * BN6_T1_SIZE;
		if (!(emu_read8(o + BN6_T1_IN_PLAY) & 1) || !emu_read8(o + BN6_T1_ALLIANCE)) continue;
		uint8_t x = emu_read8(o + BN6_T1_PANEL_X);
		if (x < 1 || x > 6) continue;
		int k = field.nattacks++;
		field.attacks[k].x = x;
		field.attacks[k].y = emu_read8(o + BN6_T1_PANEL_Y);
		field.attacks[k].fx = emu_read8(o + BN6_T1_FUTURE_X);
		field.attacks[k].fy = emu_read8(o + BN6_T1_FUTURE_Y);
	}
}

/* Threat score on panel (x, y): BN6's lit danger panels and active T3 attacks. */
static int panel_danger(int x, int y) {
	if (field.struck[y][x]) return AI_DANGER_ON;
	int d = 0;
	for (int ax = x + 1; ax <= 6; ++ax) {
		if (field.struck[y][ax]) {
			d = ax - x <= 2 ? AI_DANGER_NEAR : AI_DANGER_FAR;
			break;
		}
	}
	for (int i = 0; i < field.nattacks; ++i) {
		int ox = field.attacks[i].x, oy = field.attacks[i].y;
		int fx = field.attacks[i].fx, fy = field.attacks[i].fy;
		if ((ox == x && oy == y) || (fx == x && fy == y)) return AI_DANGER_ON;
		int near = ox < x ? 0 : oy == y ? (ox - x <= 2 ? AI_DANGER_NEAR : AI_DANGER_FAR) :
			(abs(oy - y) == 1 && ox - x <= 1 ? AI_DANGER_NEAR : 0);
		if (near > d) d = near;
	}
	return d;
}

/* Reach bounds of a chip kind (false = instant/field/Navi/recovery, no aim needed). */
static bool chip_reach_of(int id, int *lo, int *hi, int *rows) {
	const ChipDef *d = chip_def(id);
	ChipInfo ci;
	int kind = d->rom_id == id ? d->kind : (chip_info(id, &ci), ci.power > 0 ? CK_CANNON : CK_COUNT);
	*lo = 1; *hi = 5; *rows = 0;
	switch (kind) {
	case CK_SWORD:     *hi = 1; return true;
	case CK_WIDESWORD: *hi = 1; *rows = 1; return true;
	case CK_LONGSWORD: *hi = 2; return true;
	case CK_TORNADO:   *lo = *hi = 2; return true;
	case CK_BOMB:      *lo = *hi = 3; return true;
	case CK_FLAME:     *hi = 3; return true;
	case CK_CANNON: case CK_AIRSHOT: case CK_VULCAN: case CK_SPREADER: case CK_WAVE: case CK_CROSSGUN: return true;
	default: return false;
	}
}

static bool hits_foe(int x, int y, int lo, int hi, int rows, bool *in_row) {
	bool hit = false;
	*in_row = false;
	for (int i = 0; i < field.nfoes; ++i) {
		int dx = field.foes[i].x - x, dy = field.foes[i].y - y;
		if (dy == 0) *in_row = true;
		if (dx >= lo && dx <= hi && abs(dy) <= rows) hit = true;
	}
	return hit;
}

typedef struct {
	int mx, my, want_col;
	bool has_chip, aims;
	int lo, hi, rows;
} AiGoal;

static int panel_cost(const AiGoal *g, int x, int y, int p, bool *hit_out) {
	bool in_row = false;
	bool hit = g->has_chip && g->aims && hits_foe(x, y, g->lo, g->hi, g->rows, &in_row);
	if (OP.mode && OP.mode != XREG4_FINAL_GUN && field.nfoes && OP.pending_chip == 0xFFFF) hit = field.foes[0].y == y;
	if (!g->aims) hits_foe(x, y, 1, 5, 0, &in_row);
	*hit_out = hit;
	int d = panel_danger(x, y);
	int col_w = (g->has_chip && g->aims) ? 18 : 75;
	int cost = d + (p == 2 ? 900 : 0) + (abs(x - g->mx) + abs(y - g->my)) * 6 + abs(x - g->want_col) * col_w;
	if (g->has_chip && g->aims) return cost + (hit ? 0 : 260);
	if (OP.col_order == OP_COL_FRONT) return cost + (in_row ? -30 : 25);
	if (OP.col_order == OP_COL_MID) return cost + (in_row ? -12 : 10);
	return cost + (d >= AI_DANGER_NEAR ? 80 : 0) + (in_row ? -6 : 6);
}

/* Choose target panel (tx, ty) balancing tactical column order, dodging, and pending chip reach. */
static bool pick_panel(const AiGoal *g, int *tx, int *ty) {
	int best = 1 << 30;
	bool can_hit = false;
	*tx = g->mx; *ty = g->my;
	for (int y = 1; y <= 3; ++y) {
		for (int x = 1; x <= 6; ++x) {
			int p = field.floor[y][x];
			if (!p) continue;
			bool hit = false;
			int cost = panel_cost(g, x, y, p, &hit);
			if (cost < best) { best = cost; *tx = x; *ty = y; can_hit = hit; }
		}
	}
	return can_hit;
}

static void record_obstacle(int mx, int my, uint32_t dir) {
	int bx = mx + (dir == KEY_RIGHT) - (dir == KEY_LEFT);
	int by = my + (dir == KEY_DOWN) - (dir == KEY_UP);
	if (bx >= 1 && bx <= 6 && by >= 1 && by <= 3) OP.ai_obstacles |= 1u << ((by - 1) * 6 + bx - 1);
}

/* Step direction toward (tx, ty), recording obstacles if a step repeatedly fails. */
static uint32_t step_toward(int mx, int my, int tx, int ty) {
	if (mx == tx && my == ty) { OP.ai_move_dir = 0; OP.ai_move_t = 0; return 0; }
	int dx = tx - mx, dy = ty - my;
	uint32_t vdir = dy > 0 ? KEY_DOWN : KEY_UP, hdir = dx > 0 ? KEY_RIGHT : KEY_LEFT;
	uint32_t dir = (dy && field.floor[my + (dy > 0 ? 1 : -1)][mx]) ? vdir
		: (dx && field.floor[my][mx + (dx > 0 ? 1 : -1)]) ? hdir : dy ? vdir : hdir;
	if ((int)dir == OP.ai_move_dir && mx == OP.ai_last_x && my == OP.ai_last_y) {
		if (++OP.ai_move_t >= AI_BLOCK_T) { record_obstacle(mx, my, dir); OP.ai_move_t = 0; }
	} else {
		OP.ai_move_dir = (int)dir;
		OP.ai_move_t = 0;
	}
	return dir;
}

void op_ai_reset(void) {
	OP.ai_react_t = OP.ai_threat_pos = OP.ai_step_cd = OP.ai_charge = 0;
	OP.ai_last_x = OP.ai_last_y = OP.ai_stuck = 0;
	OP.ai_obstacles = 0;
	OP.ai_move_dir = OP.ai_move_t = 0;
}

static void track_threat(int mx, int my, int cur_d) {
	int pos_key = (my << 4) | mx;
	if (cur_d >= AI_DANGER_ON) {
		if (OP.ai_threat_pos != pos_key) { OP.ai_threat_pos = pos_key; OP.ai_react_t = 0; }
		++OP.ai_react_t;
	} else {
		OP.ai_threat_pos = OP.ai_react_t = 0;
	}
}

static uint32_t buster_keys(int mx, int my, bool has_chip, bool ready) {
	if (has_chip) { OP.ai_charge = 0; return 0; }
	bool in_row = false;
	hits_foe(mx, my, 1, 5, 0, &in_row);
	if (in_row && OP.ai_charge >= AI_CHARGE_TIME && ready) { OP.ai_charge = 0; return 0; }
	if (OP.ai_charge < AI_CHARGE_TIME) ++OP.ai_charge;
	return KEY_B;
}

/* BN4's operating AI aims at the first opponent's row. For SwrdMode it advances to the
 * edge of its own territory. FinalGun backs off while it charges and needs no row. */
static bool mode_order(AiGoal *g, bool ready) {
	if (!OP.mode || g->has_chip) return false;
	if (OP.mode == XREG4_FINAL_GUN) {
		g->want_col = 1;
		if (OP.mode_ticks || !ready || !field.nfoes) return false;
		op_mode_shot(XREG4_FINAL_GUN);
		return true;
	}
	if (!field.nfoes) return false;
	bool sword = OP.mode == XREG4_SWRD_MODE;
	g->has_chip = g->aims = true;
	if (sword) {
		g->want_col = field.front;
		g->hi = 2;
	}
	if (!ready || field.foes[0].y != g->my) return false;
	if (sword) {
		if (g->mx >= 6) return false;
		uint32_t p = BN6_FIELD_PANELS + (uint32_t)(g->my * BN6_FIELD_COLUMNS + g->mx + 1) * BN6_PANEL_SIZE;
		if (!emu_read8(p + BN6_PANEL_ALLIANCE)) return false;
	}
	op_mode_shot(sword ? OP_LONG_SWORD : BN6_CHIP_CANNON);
	return true;
}

uint32_t op_ai_keys(void) {
	uint32_t me = read_actors();
	if (!me) return 0;
	int mx = emu_read8(me + BN6_T1_PANEL_X), my = emu_read8(me + BN6_T1_PANEL_Y);
	if (mx < 1 || mx > 6 || my < 1 || my > 3) return 0;
	read_attacks();
	int cur_d = panel_danger(mx, my);
	track_threat(mx, my, cur_d);
	AiGoal g = { mx, my, op_ordered_col(field.front), OP.pending_chip != 0xFFFF, false, 1, 5, 0 };
	g.aims = g.has_chip && OP.pending_chip != XREG4_FINAL_GUN && chip_reach_of(OP.pending_chip, &g.lo, &g.hi, &g.rows);
	bool ready = emu_read8(me + BN6_T1_ACTION) == BN6_MEGAMAN_READY, in_row = false;
	if (mode_order(&g, ready)) return KEY_A;
	if (OP.pending_chip != 0xFFFF && ready) {
		bool fire = !g.aims || hits_foe(mx, my, g.lo, g.hi, g.rows, &in_row) || OP.pending_frames >= AI_CHIP_WAIT;
		if (fire && (cur_d < AI_DANGER_ON || OP.pending_frames >= AI_CHIP_WAIT)) {
			OP.ai_last_x = mx; OP.ai_last_y = my;
			return KEY_A;
		}
	}
	int tx = mx, ty = my;
	pick_panel(&g, &tx, &ty);
	uint32_t out = buster_keys(mx, my, g.has_chip || OP.mode, ready);
	bool reacting = cur_d >= AI_DANGER_ON && OP.ai_react_t < AI_REACT_DELAY;
	if (!reacting && (tx != mx || ty != my) && OP.ai_step_cd <= 0) {
		out |= step_toward(mx, my, tx, ty);
		OP.ai_step_cd = AI_STEP_CADENCE;
	} else if (OP.ai_step_cd > 0) --OP.ai_step_cd;
	OP.ai_last_x = mx; OP.ai_last_y = my;
	return out;
}
