/* The closing fight's facts for the summary's Cause of Defeat showcase
 * (director_state.h -> game.h's title_end). Watches BN6's T1 battle objects
 * each frame of a battle (BN6_T1_OBJECTS) so a deletion carries the exact
 * culprit (even in virus squads, Servers, Navi Gates, Glitch copies and dark
 * layers), its remaining HP, and a 1:1 crop of the live GBA battle frame
 * centred on the culprit's panel before BN6's white deletion flash and GAME
 * OVER wipe the field. */
#include "director_state.h"

#include <stdio.h>
#include <string.h>

#include "bn6.h"
#include "bn6_panels.h"
#include "boss.h"
#include "data.h"
#include "emu.h"
#include "game.h"
#include "glitch.h"
#include "guardians.h"
#include "liberation.h"
#include "net.h"
#include "patrol.h"
#include "run.h"
#include "super_boss.h"

#define PROTOMAN_NAVI 11   /* guardians.h: ProtoMan's index for the rival's duel */

static struct {
	bool active;
	bool frozen;
	int kind;                  /* END_* locked at defeat */
	int navi;                  /* guardian/boss/duel navi, 0 none */
	int name_id;               /* primary culprit's BN6_T1_NAME_ID */
	int foe_hp, foe_max_hp;
	int foes_alive, foes_total;
	int mm_hp, mm_max_hp;
	uint32_t frames;
	bool has_snap;
	uint32_t snap[END_SNAP_W * END_SNAP_H];
} W;

void defeat_battle_start(void) {
	memset(&W, 0, sizeof W);
	W.active = true;
}

/* Captures an END_SNAP_W x END_SNAP_H 1:1 crop of emu_video() centred on
 * battle panel (col 1-6, row 1-3): BN6's 6x3 panels are 40px wide each and
 * 24px tall from y 84, an enemy's body standing above its feet. Clamped to
 * y 24..144 so neither the top HP/Custom bar nor the bottom chip-name bar
 * bleeds into the portrait slot. */
static void capture_panel(int col, int row) {
	const uint32_t *vid = emu_video();
	if (!vid) return;
	if (col < 1 || col > 6) col = 5;
	if (row < 1 || row > 3) row = 2;
	int cx = (col - 1) * 40 + 20;
	int cy = 78 + (row - 1) * 24 - 10;
	int sx = cx - END_SNAP_W / 2, sy = cy - END_SNAP_H / 2;
	if (sx < 0) sx = 0;
	if (sx > EMU_W - END_SNAP_W) sx = EMU_W - END_SNAP_W;
	if (sy < 24) sy = 24;
	if (sy > 144 - END_SNAP_H) sy = 144 - END_SNAP_H;
	for (int y = 0; y < END_SNAP_H; ++y)
		for (int x = 0; x < END_SNAP_W; ++x)
			W.snap[y * END_SNAP_W + x] = vid[(sy + y) * EMU_W + (sx + x)] | 0xFF000000u;
	W.has_snap = true;
}

/* Picks the primary culprit among active enemy T1 objects: a Navi (NameID >
 * 0xFF) takes precedence over a virus, then a living foe over a fallen one,
 * then higher max HP. Returns false when no enemy stands in play yet. */
static bool scan_enemies(int *name_id, int *hp, int *max_hp, int *col, int *row, int *alive, int *seen) {
	int best_score = -1;
	int b_id = 0, b_hp = 0, b_max = 0, b_col = 5, b_row = 2;
	int n_alive = 0, n_seen = 0;
	for (uint32_t k = 0; k < BN6_T1_COUNT; ++k) {
		uint32_t o = BN6_T1_OBJECTS + k * BN6_T1_SIZE;
		if (!(emu_read8(o + BN6_T1_IN_PLAY) & 1) || emu_read8(o + BN6_T1_ALLIANCE) != 1) continue;
		int id = (int)emu_read16(o + BN6_T1_NAME_ID);
		int ehp = (int)emu_read16(o + BN6_T1_HP);
		int emax = (int)emu_read16(o + BN6_T1_MAX_HP);
		if (!id && !emax) continue;
		++n_seen;
		if (ehp > 0) ++n_alive;
		int score = (id > 0xFF ? 1000000 : 0) + (ehp > 0 ? 100000 : 0) + emax;
		if (score > best_score) {
			best_score = score;
			b_id = id;
			b_hp = ehp;
			b_max = emax;
			b_col = (int)emu_read8(o + BN6_T1_PANEL_X);
			b_row = (int)emu_read8(o + BN6_T1_PANEL_Y);
		}
	}
	if (best_score < 0) return false;
	*name_id = b_id; *hp = b_hp; *max_hp = b_max;
	*col = b_col; *row = b_row;
	*alive = n_alive; *seen = n_seen;
	return true;
}

void defeat_battle_frame(void) {
	if (!W.active || W.frozen || D.battler || D.lab) return;
	int mm_hp = -1, mm_max = 0;
	for (uint32_t k = 0; k < BN6_T1_COUNT; ++k) {
		uint32_t o = BN6_T1_OBJECTS + k * BN6_T1_SIZE;
		if (!(emu_read8(o + BN6_T1_IN_PLAY) & 1) || emu_read8(o + BN6_T1_ALLIANCE) != 0) continue;
		mm_hp = (int)emu_read16(o + BN6_T1_HP);
		mm_max = (int)emu_read16(o + BN6_T1_MAX_HP);
		break;
	}
	if (mm_max > 0) W.mm_max_hp = mm_max;
	if (mm_hp > 0) W.mm_hp = mm_hp;

	uint32_t t = emu_read32(BN6_BATTLE_TIMER);
	if (t > W.frames) W.frames = t;

	int id, hp, max_hp, col, row, alive, seen;
	if (scan_enemies(&id, &hp, &max_hp, &col, &row, &alive, &seen)) {
		W.name_id = id;
		W.foe_hp = hp;
		W.foe_max_hp = max_hp;
		W.foes_alive = alive;
		if (seen > W.foes_total) W.foes_total = seen;
		int phase = emu_read8(BN6_BATTLE_PHASE);
		bool stop = (emu_read16(BN6_BATTLE_FLAGS) & BN6_TIME_STOP) != 0;
		/* (capture only during active combat while MegaMan still stands, so
		 * the crop never catches the Custom screen, a time-stop dim, or BN6's
		 * white deletion explosion) */
		if (phase == BN6_PHASE_FIGHT && mm_hp > 0 && !stop) capture_panel(col, row);
	}
	/* (freeze once MegaMan hits 0 HP so the GAME OVER transition keeps the
	 * exact foe HP and the clean combat crop) */
	if (mm_hp == 0 && W.mm_max_hp > 0) W.frozen = true;
}

static int current_kind(int navi) {
	if (navi) return super_grand(navi) || guardian_legend(navi) ? END_SUPER_BOSS : END_GUARDIAN;
	if (D.lost_duel || D.duel) return END_DUEL;
	if (D.gate_fight) return END_GATE;
	if (glitch_copy_fighting()) return END_COPY;
	if (D.challenge && !D.red_fight && !patrol_fighting()) return END_SERVER;
	if (lib_on()) return END_DARKLOID;
	return END_VIRUS;
}

void defeat_freeze(void) {
	W.frozen = true;
	int navi = boss_fighting() ? boss_foe() : D.lost_to;
	W.kind = current_kind(navi);
	W.navi = navi ? navi : (D.lost_duel || D.duel) ? PROTOMAN_NAVI : 0;
}

void defeat_freeze_crew(const Encounter *e) {
	memset(&W, 0, sizeof W);
	W.active = W.frozen = true;
	W.kind = END_CREW;
	if (!e) return;
	W.foes_total = W.foes_alive = e->nfoes;
	int best = -1;
	for (int i = 0; i < e->nfoes; ++i) {
		if (e->foes[i].id > best) best = e->foes[i].id;
	}
	if (best > 0) W.name_id = best;
}

void defeat_record(bool won) {
	memset(&title_end, 0, sizeof title_end);
	int b = run.side_kind == LAYER_UNDERNET ? BIOME_UNDERNET : run.side_kind == LAYER_SECRET ? BIOME_SECRET : run.biome;
	snprintf(title_end.area, sizeof title_end.area, "%s", guardian_area_name(b));
	if (won) {
		title_end.kind = END_WON;
		title_end.mm_hp = (int)emu_read16(BN6_NAVI_HP);
		title_end.mm_max_hp = (int)emu_read16(BN6_NAVI_MAX_HP);
		return;
	}
	int navi = D.lost_to ? D.lost_to : W.navi;
	if (!navi && D.lost_duel) navi = PROTOMAN_NAVI;
	title_end.kind = W.kind ? W.kind : current_kind(navi);
	title_end.navi = navi;
	title_end.foe_id = W.name_id;
	if (W.name_id > 0) enemy_name(W.name_id, title_end.foe_name, sizeof title_end.foe_name);
	if (!title_end.foe_name[0] && navi) snprintf(title_end.foe_name, sizeof title_end.foe_name, "%s", guardian(navi)->name);
	title_end.foe_hp = W.foe_hp;
	title_end.foe_max_hp = W.foe_max_hp;
	title_end.foes_alive = W.foes_alive;
	title_end.foes_total = W.foes_total;
	title_end.mm_hp = W.mm_hp;
	title_end.mm_max_hp = W.mm_max_hp;
	title_end.battle_frames = W.frames;
	title_end.has_snap = W.has_snap;
	if (W.has_snap) memcpy(title_end.snap, W.snap, sizeof title_end.snap);
	memset(&W, 0, sizeof W);
}
