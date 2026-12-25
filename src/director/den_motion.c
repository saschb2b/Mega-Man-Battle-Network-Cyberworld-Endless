/* The meadow borrows a family's rhythm and the poses that go with it.
 * No battle objects run here. See docs/game/virus-partner.md and
 * docs/rom/virus-families.md for the native sequences and separate parts. */
#include "den_motion.h"

#include "bn6_families.h"
#include "xchips_partner.h"

/* The BtlrCard uses the family's AI index as its sprite slot. */
enum {
	METTAUR = 1, PIRANHA, HEADY, SWORDY, KILLREYE, QUAKER, CATACK, CHAMPY, WINDBOX,
	OLDSTOV = 11, CANDLE, PUFFY = 14, STARFISH, ERTHDRGN, SCARCROW, PULSBULB,
	BIGHAT, BOMBCORN, SHRUBBY, HONYBMBR, GUNNER, FGTRPLNE, DARKMECH, SNAKEARM,
	ARMADILL, CRAGGER, NGHTMARE
};

/* In an ordinary stride, travel for 'go' frames after the windup, then
 * coast or settle until the next stride. Speed is in quarter pixels.
 * A zero speed keeps watch in one place until explicitly called. */
typedef struct {
	int speed, windup, go, period, height;
} Gait;

static const Gait gait[PARTNER_FAMILIES + 1] = {
	[METTAUR]   = {  3,  0, 12, 16,  2 },
	[PIRANHA]   = {  6,  0, 20, 32,  3 },
	[HEADY]     = { 11,  0,  8, 21,  2 },
	[SWORDY]    = {  1,  0, 32, 32,  0 },
	[KILLREYE]  = {  0,  0, 16, 20,  2 },
	[QUAKER]    = {  5, 14, 28, 65, 16 },
	[CATACK]    = {  1,  0, 50, 64,  0 },
	[CHAMPY]    = { 14,  0,  9, 41,  1 },
	[WINDBOX]   = {  0,  0, 12, 18,  0 },
	[OLDSTOV]   = {  3,  0, 24, 51,  1 },
	[CANDLE]    = {  0,  0, 16, 20,  0 },
	[PUFFY]     = {  2,  0, 24, 52,  3 },
	[STARFISH]  = {  2,  0, 28, 60,  2 },
	[ERTHDRGN]  = {  9,  0, 14, 54,  0 },
	[SCARCROW]  = {  0,  0, 18, 24,  0 },
	[PULSBULB]  = {  4,  0, 25, 46,  2 },
	[BIGHAT]    = { 12,  0,  7, 40,  4 },
	[BOMBCORN]  = {  7,  4, 12, 30,  8 },
	[SHRUBBY]   = { 10,  0, 23, 49,  2 },
	[HONYBMBR]  = {  0,  0, 16, 20,  1 },
	[GUNNER]    = {  0,  0, 14, 20,  0 },
	[FGTRPLNE]  = { 10,  0, 54, 64,  2 },
	[DARKMECH]  = {  9,  0, 10, 38,  2 },
	[SNAKEARM]  = {  4,  0, 28, 48, 11 },
	[ARMADILL]  = { 12, 18, 24, 68,  0 },
	[CRAGGER]   = {  0,  0, 14, 22,  0 },
	[NGHTMARE]  = { 13,  0,  8, 52,  2 },
};

bool den_stationary(int ai) { return !gait[ai].speed; }

static int phase(const DenMotion *m) {
	return m->stride - 1;
}

int den_stride(DenMotion *m, int pace) {
	const Gait *g = &gait[m->ai];
	m->travelling = true;
	if (pace == DEN_FETCH) m->pose = NULL;
	int ticks = pace != DEN_ROAM && g->windup ? 2 : 1;
	m->stride = (m->stride + ticks - 1) % g->period + 1;
	int t = phase(m) - g->windup;
	bool push = t >= 0 && t < g->go;
	if (pace == DEN_ROAM)
		return push ? ((t + 1) * g->speed / 4 - t * g->speed / 4) : 0;
	/* Make the handoff in the same time even for a slow friend. A
	 * call still has a little more drive on the active stroke. */
	int speed = pace == DEN_FAN ? 4 : pace == DEN_FETCH ? 3 : 2;
	if (m->ai == METTAUR) return speed;
	if (g->windup) return push ? speed + 2 : 0;
	if (g->speed >= 9) return push ? speed + 1 : speed - 1;
	return speed - (!push && pace == DEN_COME);
}

/* Zero ticks plays a finite pose to its own last frame. A timed beat
 * holds a short pose or lets a loop run for just part of the greeting. */
struct DenPose { int anim, ticks; };
typedef struct { DenPose hello[5], delight[10]; } Gesture;
static const Gesture gestures[PARTNER_FAMILIES + 1] = {
	[METTAUR] = { { { BN6_MET_HIDE }, { BN6_MET_PEEK } }, { { BN6_MET_SWING } } },
	[PIRANHA] = {
		{ { BN6_FISH_DIP }, { BN6_FISH_WATCH, 14 }, { BN6_FISH_RISE } },
		{ { BN6_FISH_AIM }, { BN6_FISH_SHOOT, 6 }, { BN6_FISH_RECOVER } }
	},
	[HEADY] = { { { BN6_HEADY_TURN }, { BN6_HEADY_WAIT, 24 } } },
	[SWORDY] = {
		{ { BN6_SWORD_LIFT }, { BN6_SWORD_HOLD, 16 } },
		{ { BN6_SWORD_HIGH }, { BN6_SWORD_WAIT, 16 }, { BN6_SWORD_CUT } }
	},
	[KILLREYE] = {
		{ { BN6_EYE_DOWN }, { BN6_EYE_LOOK_DOWN, 22 }, { BN6_EYE_RETURN } },
		{ { BN6_EYE_UP }, { BN6_EYE_LOOK_UP, 20 }, { BN6_EYE_LEVEL }, { BN6_EYE_BLINK } }
	},
	[QUAKER] = { { { BN6_QUAKE_LAND } }, { { BN6_QUAKE_LEAP, 36 }, { BN6_QUAKE_LAND } } },
	[CATACK] = { { { BN6_CATACK_LIFT }, { BN6_CATACK_RECOIL }, { BN6_CATACK_LOWER } } },
	[CHAMPY] = {
		{ { BN6_CHAMP_GUARD, 20 }, { BN6_CHAMP_JAB } },
		{ { BN6_CHAMP_DUCK, 20 }, { BN6_CHAMP_PUNCH } }
	},
	[OLDSTOV] = { { { BN6_STOVE_OPEN }, { BN6_STOVE_HOT, 16 }, { BN6_STOVE_SHUT, 12 } } },
	[CANDLE] = {
		{ { BN6_CANDLE_BOW }, { BN6_CANDLE_HOLD, 8 }, { BN6_CANDLE_RISE } },
		{ { BN6_CANDLE_BURN, 24 }, { BN6_CANDLE_FLARE, 16 }, { BN6_CANDLE_BURN, 24 } }
	},
	[PUFFY] = {
		{ { BN6_PUFF_BREATH }, { BN6_PUFF_HOLD, 10 } },
		{ { BN6_PUFF_GROW }, { BN6_PUFF_ROUND, 12 }, { BN6_PUFF_EXPAND }, { BN6_PUFF_LARGE, 16 },
		  { BN6_PUFF_BLOW }, { BN6_PUFF_PEAK, 6 }, { BN6_PUFF_INHALE }, { BN6_PUFF_FULL, 6 }, { BN6_PUFF_HOLD, 6 } }
	},
	[STARFISH] = { { { BN6_STARFISH_WIND }, { BN6_STARFISH_SPIN, 24 } } },
	[ERTHDRGN] = { { { BN6_DRAGON_REAR, 27 } } },
	[SCARCROW] = { { { BN6_SCARE_WAKE, 24 }, { BN6_SCARE_FLASH, 24 }, { BN6_SCARE_REST } } },
	[PULSBULB] = {
		{ { BN6_BULB_OPEN }, { BN6_BULB_PULSE, 24 }, { BN6_BULB_CLOSE } },
		{ { BN6_BULB_BLOOM }, { BN6_BULB_RING, 48 }, { BN6_BULB_FOLD } }
	},
	[BIGHAT] = { { { BN6_HAT_CAST } }, { { BN6_HAT_RETURN }, { BN6_HAT_FLOAT, 18 } } },
	[BOMBCORN] = { { { BN6_CORN_OPEN }, { BN6_CORN_CLOSE } } },
	[SHRUBBY] = { { { BN6_SHRUB_SHAKE, 40 } }, { { BN6_SHRUB_BLOOM } } },
	[HONYBMBR] = { { { BN6_BEE_BUZZ, 16 }, { BN6_BEE_TURN }, { BN6_BEE_DIP, 12 } } },
	[GUNNER] = {
		{ { BN6_GUN_AIM }, { BN6_GUN_REST } },
		{ { BN6_GUN_AIM }, { BN6_GUN_BURST, 14 }, { BN6_GUN_REST } }
	},
	[FGTRPLNE] = { { { BN6_PLANE_OPEN, 29 }, { BN6_PLANE_BURST, 14 }, { BN6_PLANE_CLOSE } } },
	[DARKMECH] = {
		{ { BN6_MECH_READY }, { BN6_MECH_HOLD, 16 }, { BN6_MECH_REST } },
		{ { BN6_MECH_LIFT }, { BN6_MECH_SWEEP } }
	},
	[SNAKEARM] = { { { BN6_SNAKE_RISE, 8 }, { BN6_SNAKE_TOP, 7 }, { BN6_SNAKE_TURN, 7 }, { BN6_SNAKE_DIVE, 6 } } },
	[ARMADILL] = { { { BN6_ARMADILL_RUN, 20 } }, { { BN6_ARMADILL_CURL }, { BN6_ARMADILL_BOUNCE, 18 }, { BN6_ARMADILL_OPEN } } },
	[CRAGGER] = { { { BN6_CRAG_RAISE }, { BN6_CRAG_DROP }, { BN6_CRAG_SETTLE }, { BN6_CRAG_REST } } },
	[NGHTMARE] = { { { BN6_NIGHT_RAISE }, { BN6_NIGHT_LOWER } }, { { BN6_NIGHT_RAISE }, { BN6_NIGHT_SLASH } } },
};

static void play_pose(DenMotion *m, int pose) {
	anim_play(&m->body, m->body.spr, pose);
	int part = virus_part(m->ai, pose);
	if (part >= 0) anim_play(&m->part, m->body.spr, part);
}

void den_motion_begin(DenMotion *m, int ai) {
	*m = (DenMotion){ .ai = ai, .clock = ai * 17 };
	m->body.spr = sprite_get(SPR_VIRUS, ai);
	play_pose(m, ai == NGHTMARE ? BN6_NIGHT_RISE : 0);
}

static void start(DenMotion *m, const DenPose *p) {
	m->pose = p->anim ? p : NULL;
	m->hold = p->ticks;
	if (m->pose) play_pose(m, p->anim);
}

static void greet(DenMotion *m, int reaction) {
	const Gesture *g = &gestures[m->ai];
	if (m->ai == WINDBOX) m->rush = 36; /* WindBox spins its one loop faster. */
	/* Leave the big swing for digging at the bank. */
	bool big = reaction == DEN_DEMO || (reaction == DEN_DELIGHT && m->ai != METTAUR);
	start(m, big && g->delight[0].anim ? g->delight : g->hello);
}

/* A destination can fall halfway through a stride. Finish the
 * landing there, even when the feet have no further to travel. */
static int landing_pose(const DenMotion *m) {
	int pose = m->body.anim, land;
	switch (m->ai) {
	case QUAKER: land = BN6_QUAKE_LAND; break;
	case BOMBCORN: land = BN6_CORN_LAND; break;
	case ARMADILL:
		if (pose == BN6_ARMADILL_RUN) return 0;
		land = BN6_ARMADILL_OPEN;
		break;
	default: return 0;
	}
	if (pose == land) return m->body.done ? 0 : land;
	return pose > 0 && pose < land ? land : 0;
}

static int resting_pose(const DenMotion *m, bool waking) {
	if (m->ai == METTAUR) {
		if (m->sleeping)
			return m->body.anim == BN6_MET_COVER || (m->body.anim == BN6_MET_HIDE && m->body.done) ? BN6_MET_COVER : BN6_MET_HIDE;
		if (waking || (m->body.anim == BN6_MET_PEEK && !m->body.done)) return BN6_MET_PEEK;
	}
	if (m->sleeping) return m->ai == KILLREYE ? BN6_EYE_CLOSED : 0;
	if (m->ai == SNAKEARM) return BN6_SNAKE_TOP;
	if (m->ai == NGHTMARE) {
		if (waking || (m->body.anim == BN6_NIGHT_RISE && !m->body.done)) return BN6_NIGHT_RISE;
		return BN6_NIGHT_FLOAT;
	}
	return landing_pose(m);
}

static int snake_pose(int t) {
	if (t < 8) return BN6_SNAKE_RISE;
	if (t < 15) return BN6_SNAKE_TOP;
	if (t < 22) return BN6_SNAKE_TURN;
	return t < 28 ? BN6_SNAKE_DIVE : 0;
}

static int travelling_pose(const DenMotion *m) {
	const Gait *g = &gait[m->ai];
	int t = phase(m), end = g->windup + g->go;
	switch (m->ai) {
	case QUAKER: return t < end ? BN6_QUAKE_LEAP : BN6_QUAKE_LAND;
	case CATACK: return t < end ? BN6_CATACK_DRIVE : 0;
	case CHAMPY: return t < end ? BN6_CHAMP_GUARD : 0;
	case BIGHAT: return t < end ? BN6_HAT_STEP : 0;
	case BOMBCORN: return t < g->windup ? BN6_CORN_CROUCH : t < end ? BN6_CORN_JUMP : t < end + 6 ? BN6_CORN_LAND : 0;
	case SHRUBBY: return t < end ? BN6_SHRUB_RUN : t < end + 15 ? BN6_SHRUB_STOP : 0;
	case SNAKEARM: return snake_pose(t);
	case ARMADILL: return t < g->windup ? BN6_ARMADILL_CURL : t < end ? BN6_ARMADILL_ROLL : t < end + 18 ? BN6_ARMADILL_OPEN : 0;
	default: return resting_pose(m, false);
	}
}

static int arc(int t, int span, int height) {
	if (t <= 0 || t >= span) return 0;
	return 4 * height * t * (span - t) / (span * span);
}

static int above_ground(const DenMotion *m) {
	const Gait *g = &gait[m->ai];
	if (m->sleeping) return 0;
	int t = m->clock;
	if (m->ai == QUAKER && m->pose) return m->body.anim == BN6_QUAKE_LEAP ? arc(36 - m->hold, 36, 12) : 0;
	if (m->ai == SNAKEARM && m->pose) {
		static const int end[] = { 0, 8, 15, 22, 28 };
		return arc(end[m->body.anim] - m->hold, 28, 16);
	}
	if (m->ai == SNAKEARM && !m->travelling) return 11 + arc(t % 60, 60, 2);
	if (m->ai == ARMADILL && m->body.anim == BN6_ARMADILL_BOUNCE) return 7 + arc(m->hold, 18, 8);
	if (m->ai == FGTRPLNE) return 4 + arc(t % 60, 60, 3);
	if (m->ai == KILLREYE || m->ai == PULSBULB || m->ai == BIGHAT || m->ai == NGHTMARE) return arc(t % 64, 64, 3);
	if (m->ai == PIRANHA || m->ai == PUFFY || m->ai == STARFISH) return arc(t % 40, 40, m->travelling ? 4 : 2);
	if (!m->travelling) return 0;
	return arc(phase(m) - g->windup, g->go, g->height);
}

static void advance(DenMotion *m, int reaction) {
	if (m->sleeping) {
		m->pose = NULL;
		m->rush = 0;
	} else if (reaction && (reaction != DEN_NOTICE || !m->pose)) {
		greet(m, reaction);
	} else if (m->pose) {
		bool done = m->hold ? !--m->hold : m->body.done;
		if (done) start(m, m->pose + 1);
	}
	if (m->rush) {
		--m->rush;
		anim_update(&m->body);
	}
}

void den_motion_frame(DenMotion *m, bool nap, int reaction) {
	bool waking = m->sleeping && !nap;
	m->sleeping = nap;
	m->clock = (m->clock + 1) % 9600;
	anim_update(&m->body);
	if (m->part.spr) anim_update(&m->part);
	advance(m, reaction);
	if (!m->pose) {
		int pose = resting_pose(m, waking);
		if (m->travelling && !waking) pose = travelling_pose(m);
		if (pose != m->body.anim) play_pose(m, pose);
	}
	int up = above_ground(m);
	m->lift = up < m->lift - 2 ? m->lift - 2 : up;
	if (!m->travelling) m->stride = 0;
	m->travelling = false;
}

int den_motion_fx(const DenMotion *m) { return FX_NO_SHADOW | (m->ai == METTAUR ? 0 : FX_HALF); }

void den_motion_draw(const DenMotion *m, int x, int y, bool left, int pal) {
	int fx = den_motion_fx(m);
	/* Lay the links back down the curve to the burrow, behind the
	 * moving head. These are parts of one body, not extra poses. */
	if (m->ai == SNAKEARM && m->body.anim) {
		int dir = left ? 1 : -1;
		sprite_draw_frame(m->body.spr, 0, m->clock / 6 % 2, x + dir * m->lift / 2, y + m->lift, left, pal, fx);
		const int links = 1 + (BN6_SNAKE_LINK_LAST - BN6_SNAKE_LINK);
		for (int i = m->lift; i >= 5; i -= 4) {
			int part = BN6_SNAKE_LINK + (i + m->clock / 3) % links;
			sprite_draw_frame(m->body.spr, part, 0, x + dir * i / 2, y + i, left, pal, fx);
		}
	}
	anim_draw(&m->body, x, y, left, pal, fx);
	if (m->ai == HEADY && m->body.anim == BN6_HEADY_WAIT)
		x += arc(m->hold, 24, left ? -9 : 9);
	if (m->part.spr) anim_draw(&m->part, x, y, left, pal, fx);
}
