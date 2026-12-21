/* Shared internal state for Operation Battle (op_battle.c, op_battle_ai.c,
 * op_battle_draw.c; docs/game/real-op.md). */
#ifndef CW_OP_BATTLE_STATE_H
#define CW_OP_BATTLE_STATE_H

#include <stdbool.h>
#include <stdint.h>

#include "bn6_chips.h"
#include "xchips_registry.h"

#define OP_MODE_TIME    480     /* BN4's side timer for a Cannon or Sword order */
#define OP_FINAL_CHARGE 120     /* FinalGun's wind-up, in running battle frames */
#define OP_LONG_SWORD   73      /* BN6's LongSwrd, fired at BN4's power */

#define OP_SLOTS        3       /* live chips shown along the bottom bar */
#define OP_COST_STD     0x2000  /* 50% Custom gauge: Standard / support chip */
#define OP_COST_BIG     0x4000  /* 100% Custom gauge: Mega / Giga / Program Advance */
#define OP_COST_MOD     0x1000  /* 25% Custom gauge: modifier chip (+10/+30/Navi+20/etc.) or 1-slot cycle */
#define OP_CYCLE_LOCK   15      /* frames between B cycles to prevent accidental double-taps */
#define OP_OVERCLOCK_ADD 0x1000 /* Protocol 3 counter-hit gauge restore (25%) */

enum { OP_COL_BACK = 0, OP_COL_MID = 1, OP_COL_FRONT = 2 };

typedef struct {
	bool armed;                     /* next / current battle runs as Operation Battle */
	bool overclock;                 /* Protocol 3: FastGauge + counter-hit gauge restore */
	bool lab_exit_allowed;          /* Battle Lab test fight: START then SELECT leaves */
	bool live;                      /* inside BN6's fight phase with deck loaded */
	bool deck_ready;                /* deck read from BN6_BATTLE_DECK for this battle */
	bool lab_leave_req;             /* player pressed SELECT while paused in Lab Real-Op */
	uint16_t deck[BN6_DECK_SIZE];   /* shuffled deck entries (chip_entry.h), 0xFFFF spent */
	uint16_t spent[BN6_DECK_SIZE];  /* used Standard chips held for deck recycle */
	int deck_pos, deck_len, nspent;
	uint16_t slot[OP_SLOTS];        /* 3 live chip entries (0xFFFF empty) */
	int cursor;                     /* highlighted slot 0..2 */
	int col_order;                  /* OP_COL_BACK, OP_COL_MID, OP_COL_FRONT */
	int pa_id;                      /* > 0 when all 3 live slots form a Program Advance */
	enum { OP_POWER_SET, OP_POWER_NEEDED, OP_POWER_RUNNING } power;
	uint16_t pending_chip;          /* chip currently injected in BN6_BATTLE_HAND, 0xFFFF none */
	int mode, mode_ticks;           /* Lab order and its time left (FinalGun fires at zero) */
	int pending_frames;             /* frames waiting for MegaMan AI to execute pending_chip */
	int boost_atk;                  /* armed Atk+10/30 boost waiting for next compatible attack */
	int boost_navi;                 /* armed Navi+20 boost waiting for next Navi chip */
	int cycle_cd;                   /* cooldown frames after a B cycle */
	int hud_front;                 /* frontmost owned column in the finished frame, 0 outside the fight */
	int hud_gauge;                 /* its gauge, less any chip just ordered */
	int gauge_last;                 /* last frame's Custom gauge (for overclock) */
	uint8_t mood_last;              /* last frame's MegaMan mood (for counter-hit Full Synchro) */
	uint32_t prev_keys;             /* player's raw keys last frame */
	int flash_t;                    /* brief HUD feedback flash (slot-in / PA / cycle) */
	int flash_slot;                 /* which slot flashed (-1 all for PA) */
	int col_flash;                  /* brief column-bracket highlight pulse on L/R */
	/* AI runtime state (owned by op_battle_ai.c) */
	int ai_react_t;                 /* frames since a new threat appeared on MegaMan's panel */
	int ai_threat_pos;              /* encoded panel of that threat */
	int ai_step_cd;                 /* frames until next step press */
	int ai_charge;                  /* frames B held for charged shot */
	int ai_last_x, ai_last_y;
	int ai_stuck;
	uint32_t ai_obstacles;
	int ai_move_dir;                /* step direction held to verify obstacle */
	int ai_move_t;
} OpBattleState;

extern OpBattleState OP;

/* The AI has lined up its next shot. Queue it once, with the held order's power. */
void op_mode_shot(int id);

/* The player's order relative to the front of the field. The HUD shows
 * owned ground even where MegaMan has found an obstacle. */
static inline int op_ordered_col(int front) {
	if (OP.col_order == OP_COL_BACK) return 1;
	if (OP.col_order == OP_COL_FRONT) return front;
	return front > 3 ? front - 1 : front >= 2 ? 2 : 1;
}

/* Gauge cost for slot `i` (or PA when OP.pa_id > 0). */
int op_slot_cost(int i);
/* Whether chip `id` is a 25%-cost modifier chip (Atk+10, Atk+30, Navi+20). */
bool op_chip_is_mod(int id);

#endif
