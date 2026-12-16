/* Tree Pinball. Armadill is the ball. A flower stays open through a
 * drain, until a shot up the middle reaches the Judge Tree's gate. */
#include "den_game.h"

#include <math.h>
#include <stdlib.h>
#include "audio.h"
#include "bn6_families.h"
#include "emu.h"

enum { STEPS = 4, ALL_LIT = (1 << PETALS) - 1 };

static float dot(DenPoint a, DenPoint b) { return a.x * b.x + a.y * b.y; }

static DenPoint delta(DenPoint a, DenPoint b) {
	return (DenPoint){ a.x - b.x, a.y - b.y };
}

static DenPoint offset(DenPoint a, DenPoint b, float t) {
	return (DenPoint){ a.x + b.x * t, a.y + b.y * t };
}

DenPoint den_pin_tip(int side, int lift) {
	/* Both the rubber and the drawing sweep the same arc. */
	static const int reach[] = { 34, 36, 38, 38, 36, 34 };
	static const int rise[] = { 17, 10, 3, -4, -11, -17 };
	if (lift < 0) {
		DenPoint a = den_pin_tip(side, -lift / 2);
		DenPoint b = den_pin_tip(side, (1 - lift) / 2);
		return offset(a, delta(b, a), .5f);
	}
	if (lift > PIN_FLIP) lift = PIN_FLIP;
	int x = PIN_HINGE + reach[lift];
	return (DenPoint){ side ? 240 - x : x, PIN_AXIS + rise[lift] };
}

DenPoint den_pin_flower(const DenGame *g, int index) {
	int shape = (g->round + g->pin.gates - (g->pin.mode == PIN_GATE)) % PIN_COURTS;
	int side = index & 1;
	int stagger = !shape ? 0 : (side ? 1 : -1) * (shape == 2 ? -5 : 5);
	int x = index < 2 ? 68 + (shape == 3 ? 5 : 0) : 94 - (shape == 3 ? 5 : 0);
	int y = index < 2 ? 85 + stagger : 49 - stagger;
	return (DenPoint){ side ? 240 - x : x, y };
}

static void state(DenPinball *p, int mode) {
	p->mode = mode;
	p->tick = p->still = 0;
}

static void serve(DenGame *g) {
	DenPinball *p = &g->pin;
	state(p, PIN_SERVE);
	p->pos = (DenPoint){ 120, 118 };
	p->speed = (DenPoint){ 0 };
	p->aim = 0;
	p->flip[0] = p->flip[1] = 0;
	anim_play(&g->host, g->host.spr, 0);
}

void den_pin_start(DenGame *g) {
	g->pin.balls = PIN_BALLS;
	serve(g);
}

/* A tap winds the whole spring. Holding a flipper up can cradle the
 * shell but only a moving bat can supply the energy for a new shot. */
static void bats(DenPinball *p, uint32_t now, uint32_t held) {
	for (int side = 0; side < 2; ++side) {
		uint32_t key = side ? KEY_R : KEY_L;
		int *lift = &p->flip[side];
		if (!*lift && (now & key)) {
			*lift = 1;
			audio_sfx(SFX_CHIP_CURSOR);
		} else if (*lift > 0 && *lift <= PIN_FLIP) ++*lift;
		else if (*lift > PIN_FLIP && !(held & key)) *lift = 1 - 2 * PIN_FLIP;
		else if (*lift < 0) ++*lift;
	}
}

/* Resolve a circle against the closest point of a rail or paddle.
 * Separating contacts need only the positional correction. */
static bool contact(DenPinball *p, DenPoint point, float radius, DenPoint surface) {
	DenPoint d = delta(p->pos, point);
	float dist2 = dot(d, d);
	if (dist2 >= radius * radius || dist2 < .0001f) return false;
	float dist = sqrtf(dist2);
	DenPoint normal = { d.x / dist, d.y / dist };
	p->pos = offset(point, normal, radius);
	/* Use velocity relative to the bat at the contact point. At
	 * the hinge or on a held bat this reduces to a fixed wall. */
	float closing = dot(delta(surface, p->speed), normal);
	if (closing <= 0) return false;
	float lift = dot(surface, normal);
	float bounce = lift > 0 ? .50f : .78f;
	p->speed = offset(p->speed, normal, (1 + bounce) * closing);
	if (lift > 0) {
		p->returned = true;
		float speed = sqrtf(dot(p->speed, p->speed));
		if (speed > 6.6f) {
			p->speed.x *= 6.6f / speed;
			p->speed.y *= 6.6f / speed;
		}
	}
	return true;
}

static void rail(DenPinball *p, DenPoint a, DenPoint b, DenPoint motion) {
	DenPoint axis = delta(b, a);
	float t = dot(delta(p->pos, a), axis) / dot(axis, axis);
	t = fmaxf(0, fminf(1, t));
	DenPoint surface = { motion.x * t, motion.y * t };
	contact(p, offset(a, axis, t), PIN_RADIUS + 3, surface);
}

static const DenPoint fixed = { 0, 0 };

static void sides(DenPinball *p, int side, int step) {
	float x = side ? PIN_RIGHT : PIN_LEFT, dir = side ? -1 : 1;
	DenPoint hinge = { side ? 240 - PIN_HINGE : PIN_HINGE, PIN_AXIS };
	DenPoint high = { x, PIN_TOP + 20 }, low = { x, PIN_SLOPE };
	rail(p, (DenPoint){ x + dir * 20, PIN_TOP }, high, fixed);
	rail(p, high, low, fixed);
	rail(p, low, hinge, fixed);
	int lift = p->flip[side];
	DenPoint tip = den_pin_tip(side, lift);
	DenPoint motion = fixed;
	if (lift && lift <= PIN_FLIP) {
		DenPoint old = den_pin_tip(side, lift - 1);
		motion = delta(tip, old);
		tip = offset(old, motion, (float)step / STEPS);
	}
	rail(p, hinge, tip, motion);
}

static void flower(DenGame *g, int i) {
	DenPinball *p = &g->pin;
	if (!contact(p, den_pin_flower(g, i), PIN_RADIUS + PIN_BUD, fixed)) return;
	int bit = 1 << i;
	if (!(p->lit & bit)) {
		p->lit |= bit;
		g->points += 50;
		++g->hits;
		audio_sfx(p->lit == ALL_LIT ? SFX_GAUGE_FULL : SFX_RECOVER);
	} else if (!p->flash[i]) {
		if (p->returned) g->points += 10;
		audio_sfx(SFX_GUARD);
	}
	p->returned = false;
	p->flash[i] = 14;
	float speed = sqrtf(dot(p->speed, p->speed));
	if (speed > .1f && speed < 3.0f) {
		p->speed.x *= 3.0f / speed;
		p->speed.y *= 3.0f / speed;
	}
}

static void collide(DenGame *g, int step) {
	DenPinball *p = &g->pin;
	p->pos = offset(p->pos, p->speed, 1.0f / STEPS);
	sides(p, 0, step);
	sides(p, 1, step);
	if (p->pos.y <= PIN_TOP + PIN_RADIUS + 3 && p->lit == ALL_LIT && fabsf(p->pos.x - 120) <= 14) {
		state(p, PIN_GATE);
		++p->gates;
		g->points += 200;
		audio_sfx(SFX_WARP);
		return;
	}
	rail(p, (DenPoint){ PIN_LEFT + 20, PIN_TOP }, (DenPoint){ PIN_RIGHT - 20, PIN_TOP }, fixed);
	for (int i = 0; i < PETALS; ++i) flower(g, i);
	if (p->pos.y > 151 || (p->pos.y > PIN_AXIS && fabsf(p->pos.x - 120) > 57)) {
		state(p, PIN_DRAIN);
		--p->balls;
		audio_sfx(SFX_WAVE);
	}
}

/* If the shell balances on a hinge or a held flipper, shake it
 * loose. Use displacement so a judder in a corner counts as rest. */
static void unstick(DenPinball *p) {
	DenPoint d = delta(p->pos, p->anchor);
	if (dot(d, d) > 100) {
		p->anchor = p->pos;
		p->still = 0;
	} else if (++p->still >= 72) {
		p->speed = (DenPoint){ p->pos.x < 120 ? 2 : -2, -3.4f };
		p->still = 0;
		audio_sfx(SFX_STEP);
	}
}

static void rolling(DenGame *g, uint32_t now, uint32_t held) {
	DenPinball *p = &g->pin;
	bats(p, now, held);
	for (int i = 4; i > 0; --i) p->trail[i] = p->trail[i - 1];
	p->trail[0] = p->pos;
	p->speed.y += .127f;
	for (int k = 1; k <= STEPS && p->mode == PIN_FREE; ++k) collide(g, k);
	if (p->mode != PIN_FREE) return;
	unstick(p);
	int anim = p->speed.y < -2 ? BN6_ARMADILL_REBOUND : BN6_ARMADILL_ROLL;
	if (g->host.anim != anim) anim_play(&g->host, g->host.spr, anim);
}

bool den_pin_play(DenGame *g, uint32_t now, uint32_t held) {
	DenPinball *p = &g->pin;
	for (int i = 0; i < PETALS; ++i) if (p->flash[i]) --p->flash[i];
	++p->tick;
	switch (p->mode) {
	case PIN_SERVE:
		if (now & KEY_A) {
			state(p, PIN_CURL);
			anim_play(&g->host, g->host.spr, BN6_ARMADILL_CURL);
			audio_sfx(SFX_CHARGE_START);
		} else p->aim = 32 - abs((p->tick + 32) % 128 - 64);
		break;
	case PIN_CURL:
		if (g->host.done) {
			state(p, PIN_FREE);
			p->speed = (DenPoint){ p->aim * .0875f, -5.3f };
			p->returned = false;
			anim_play(&g->host, g->host.spr, BN6_ARMADILL_ROLL);
			audio_sfx(SFX_DASH);
		}
		break;
	case PIN_FREE: rolling(g, now, held); break;
	case PIN_GATE:
		if (p->tick == 12) anim_play(&g->host, g->host.spr, BN6_ARMADILL_UNCURL);
		if (p->tick == PIN_BLOOM) {
			if (p->gates == PIN_COURTS) return true;
			p->lit = 0;
			serve(g);
		}
		break;
	case PIN_DRAIN:
		if (p->tick == PIN_LOST) {
			serve(g);
			return p->balls == 0;
		}
		break;
	}
	return false;
}
