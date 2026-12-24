/* A's reach on the Net (talk_reach.h). */
#include "talk_reach.h"

#include <math.h>

#include "area_game.h"
#include "bn6_fields.h"
#include "director.h"
#include "director_keys.h"
#include "director_state.h"
#include "npc.h"
#include "talk.h"
#include "talk_line.h"

#define WALK_UP 45                              /* frames the walk up to one out of reach may take */
#define TARGETS (TALK_NPCS + AREA_GAME_TALKS)

/* (BN6's own in the real world, its checks a cell deep; the Net's map
 * groups from 0x80, bn6f INTERNET_MAP_GROUP_START, wide where the player
 * has it so) */
void talk_reach_probes(void) { npc_reach(talk_reach_wide() && emu_read8(BN6_MAP_GROUP) >= 0x80); }

/* A on the map: MegaMan turns to face what he means to talk to, so the
 * game's own check finds it (walking into a navi slides him round it, and a
 * tap of the pad can leave him facing past it): the navi or Mystery Data
 * clearly before him if there is one, out to two and a half panels, else
 * the nearest within 52 units (the probes' reach) on the side he faces,
 * else the nearest behind (a vendor a step behind turned him round from
 * Mystery Data ahead). One out of reach he
 * walks up to (a step or two short of a navi, the press did nothing).
 * None he could not walk to in a straight line (talk_line.c): across a
 * gap, off a ledge or on another walkway, BN6 makes him walk there
 * (issue #1018). */
static void probe_vectors(int vx[8], int vy[8]) {
	for (int k = 0; k < 8; ++k) {
		vx[k] = (int32_t)emu_read32(BN6_TALK_PROBES + (uint32_t)k * BN6_TALK_PROBE_SIZE) >> 16;
		vy[k] = (int32_t)emu_read32(BN6_TALK_PROBES + (uint32_t)k * BN6_TALK_PROBE_SIZE + BN6_TALK_PROBE_Y) >> 16;
	}
}

/* (an NPC's: its place and its centre's shift, bn6f OverworldNPCObject
 * +0x11-0x13: a navi behind a counter is spoken to across it; a floor
 * sprite stands further back than it shows) */
bool talk_target_at(int i, int *x, int *y, int *r) {
	if (i >= TALK_NPCS) return director_arrived() && (*r = area_game_talk(i - TALK_NPCS, x, y)) > 0;
	uint32_t o = BN6_NPC_OBJECTS + (uint32_t)i * BN6_NPC_SIZE;   /* the game's NPC objects (director_describe) */
	*r = emu_read8(o) & 1 ? emu_read8(o + BN6_NPC_RADIUS) : 0;
	*x = (int16_t)emu_read16(o + BN6_NPC_X16) + (int8_t)emu_read8(o + BN6_NPC_CENTER_X);
	*y = (int16_t)emu_read16(o + BN6_NPC_Y16) + (int8_t)emu_read8(o + BN6_NPC_CENTER_Y);
	return *r > 0;
}

/* Whether MegaMan could walk straight up to a target centred at (cx, cy)
 * till BN6's own reach meets its ring (talk_line.c); on the layer's map
 * alone, the Net Square's and BN6's own as ever. */
static bool walkable(int cx, int cy, int r) {
	return !director_arrived() || talk_line_clear(bn6_player_x(), bn6_player_y(), bn6_player_z(), cx, cy, r);
}

/* Whom of three an A means, -1 none: the one before him, `fd` off
 * (squared), the nearest on the side he faces, the nearest of all, `nd`
 * off; `piece`: how far off a piece of the area's game stands before him
 * (area_game_ahead), 0 none. */
static int meant(int front, int fd, int ahead, int near, int nd, int piece) {
	/* (a piece of the game before him is what he means, but for one nearer
	 * on his line: a Mystery Data beside him took every strike) */
	if (piece) return front >= 0 && fd < piece ? front : -1;
	/* (but one he touches beats one before him out of reach) */
	if (front >= 0 && !(near >= 0 && nd <= 24 * 24 && fd > 52 * 52)) return front;
	return ahead >= 0 ? ahead : near;
}

/* The one A means, or -1 */
static int talk_target(int piece) {
	int px = bn6_player_x(), py = bn6_player_y();
	int face = emu_read8(BN6_PLAYER_FACING) & 7, vx[8], vy[8];
	probe_vectors(vx, vy);
	double fl = sqrt((double)vx[face] * vx[face] + vy[face] * vy[face]);
	if (fl < 1) return -1;
	int front = -1, ahead = -1, near = -1, fd = 1 << 30, ad = 52 * 52 + 1, nd = 52 * 52 + 1;
	double fc = 0;
	for (int i = 0, cx, cy, r; i < TARGETS; ++i) {
		if (!talk_target_at(i, &cx, &cy, &r)) continue;
		int dx = cx - px, dy = cy - py, d = dx * dx + dy * dy;
		if (d > 80 * 80 || !walkable(cx, cy, r)) continue;
		/* before him: within 30 degrees of his facing, the one most straight
		 * ahead (the nearest in that cone took a bystander a little off his
		 * line over the Mystery Data he faced); one he faces out of reach is
		 * the one he means: no turn to another beside him */
		double c = d > 0 ? (vx[face] * dx + vy[face] * dy) / (fl * sqrt((double)d)) : 1;
		if (d <= 80 * 80 && d > 0 && c >= 0.866 && (c > fc + 0.02 || (c > fc - 0.02 && d < fd))) { fd = d; fc = c; front = i; }
		if (d <= 52 * 52 && c >= 0.2 && d < ad) { ad = d; ahead = i; }
		if (d <= 52 * 52 && d < nd) { nd = d; near = i; }
	}
	return meant(front, fd, ahead, near, nd, piece);
}

/* MegaMan where an A of his may be meant for someone: within the probes'
 * 52 units of a target (talk_target's reach), A held, or walking up to one
 * after an A. MegaMan's own words wait: the last stop's began the frame a
 * playtester reached the Net Dealer, and the A he pressed for the dealer
 * went into them (session 77). */
bool talk_in_reach(void) {
	if (D.a_held || D.walk_t > 0 || area_game_ahead()) return true;
	int px = bn6_player_x(), py = bn6_player_y();
	for (int i = 0, cx, cy, r; i < TARGETS; ++i) {
		if (!talk_target_at(i, &cx, &cy, &r)) continue;
		int dx = cx - px, dy = cy - py;
		if (dx * dx + dy * dy <= 52 * 52 && walkable(cx, cy, r)) return true;
	}
	return false;
}

/* Where target i stands from MegaMan, the facing whose probe points at it
 * best, and whether that probe reaches it. */
static bool talk_reach(int i, int *face) {
	int vx[8], vy[8], cx, cy, ring;
	int k = *face = emu_read8(BN6_PLAYER_FACING) & 7;
	if (!talk_target_at(i, &cx, &cy, &ring)) return false;
	int tx = cx - bn6_player_x(), ty = cy - bn6_player_y();
	probe_vectors(vx, vy);
	double top = -2;
	for (int f = 0; f < 8; ++f) {
		double l = sqrt((double)vx[f] * vx[f] + vy[f] * vy[f]) * sqrt((double)tx * tx + ty * ty);
		double c = l > 0 ? (vx[f] * tx + vy[f] * ty) / l : -2;
		if (c > top) { top = c; k = f; }
	}
	*face = k;
	/* (the probe's circle and its ring meet, with a little to spare) */
	int r = emu_read8(BN6_TALK_PROBES + (uint32_t)k * BN6_TALK_PROBE_SIZE + BN6_TALK_PROBE_RADIUS) + ring - 3;
	int ex = tx - vx[k], ey = ty - vy[k];
	return ex * ex + ey * ey <= r * r;
}

static void talk_turn(int k) {
	emu_write8(BN6_PLAYER_FACING, (uint8_t)k);
	emu_write8(BN6_PLAYER_ANIM, (uint8_t)k);
}

/* the pad for each facing, in the probes' order */
static const uint32_t face_pad[8] = {
	KEY_UP, KEY_UP | KEY_RIGHT, KEY_RIGHT, KEY_DOWN | KEY_RIGHT, KEY_DOWN, KEY_DOWN | KEY_LEFT, KEY_LEFT, KEY_UP | KEY_LEFT,
};

/* Two navis side by side: the game's own check takes the first whose ring
 * its probe touches (every A went to the Recovery Mr. Prog beside the Net
 * Dealer Kai faced), so while the press goes through, the others near have
 * no ring. */
static struct { int t; uint8_t r[TALK_NPCS]; } excl;

/* Each NPC near but `i` without its ring while the press goes through;
 * `blocked`: only those MegaMan could not walk to, so the Net's widened
 * probe, BN6's own check, takes none of them across a gap or a ledge
 * (issue #1018). */
static void talk_hide(int i, bool blocked) {
	int px = bn6_player_x(), py = bn6_player_y();
	for (int j = 0, cx, cy, r; j < TALK_NPCS; ++j) {
		if (j == i || excl.r[j] || !talk_target_at(j, &cx, &cy, &r)) continue;
		int dx = cx - px, dy = cy - py;
		if (dx * dx + dy * dy > 96 * 96 || (blocked && walkable(cx, cy, r))) continue;
		excl.r[j] = (uint8_t)r;
		emu_write8(BN6_NPC_OBJECTS + (uint32_t)j * BN6_NPC_SIZE + BN6_NPC_RADIUS, 0);
		excl.t = 8;   /* (the game takes a press two frames on) */
	}
}

static void talk_only(int i) {
	talk_hide(i, false);
	excl.t = 8;
}

void talk_only_update(void) {
	if (!excl.t || --excl.t) return;
	for (int j = 0; j < TALK_NPCS; ++j) {
		if (excl.r[j]) emu_write8(BN6_NPC_OBJECTS + (uint32_t)j * BN6_NPC_SIZE + BN6_NPC_RADIUS, excl.r[j]);
		excl.r[j] = 0;
	}
}

/* The walk up: towards the target until its probe reaches, then A for it.
 * The pad or B takes over; a wall ends it with the A all the same. */
uint32_t talk_walk(uint32_t keys) {
	static int last_x, last_y, still;
	int px = bn6_player_x(), py = bn6_player_y(), cx, cy, r, k;
	if (!talk_reach_wide() || (keys & (PAD_KEYS | KEY_B)) || !talk_target_at(D.walk_to, &cx, &cy, &r) || emu_read8(BN6_CHATBOX) || talk_busy()) {
		D.walk_t = 0;
		return keys;
	}
	if (D.walk_t == WALK_UP) still = 0;
	else if (px == last_x && py == last_y) ++still;
	else still = 0;
	last_x = px; last_y = py;
	bool reach = talk_reach(D.walk_to, &k);
	if (reach || still >= 6 || --D.walk_t <= 0) {
		D.walk_t = 0;
		talk_turn(k);
		talk_only(D.walk_to);
		return (keys & ~PAD_KEYS) | KEY_A;
	}
	return (keys & ~(PAD_KEYS | KEY_A)) | face_pad[k];
}

/* (the wide reach's alone; on BN6's own, the keys as they came) */
uint32_t talk_net_a(uint32_t keys, bool walk) {
	if (!talk_reach_wide()) return keys;
	talk_hide(-1, true);
	int piece = area_game_ahead(), i = talk_target(piece), k;
	/* (the widened probe reaches past it) */
	if (i < 0 && piece) talk_only(i);
	if (i >= 0 && talk_reach(i, &k)) {
		if (k != (emu_read8(BN6_PLAYER_FACING) & 7)) { talk_turn(k); keys &= ~PAD_KEYS; }
		talk_only(i);
	} else if (i >= 0 && !(keys & PAD_KEYS) && walk) {
		/* (not while he walks: the pad is his) */
		D.walk_to = i;
		D.walk_t = WALK_UP;
		keys = talk_walk(keys & ~KEY_A);
	}
	return keys;
}
