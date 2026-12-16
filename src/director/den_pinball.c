/* Tree Pinball. Armadill is the ball. A flower stays open through a
 * drain, until a shot up the middle reaches the Judge Tree's gate. */
#include "den_game.h"

#include <math.h>
#include <stdlib.h>
#include "audio.h"
#include "bn6_families.h"
#include "emu.h"

enum { STEPS = 4, ALL_LIT = (1 << PETALS) - 1 };

static float dot(DenPinPoint a, DenPinPoint b) { return a.x * b.x + a.y * b.y; }

static DenPinPoint delta(DenPinPoint a, DenPinPoint b) {
	return (DenPinPoint){ a.x - b.x, a.y - b.y };
}

static DenPinPoint offset(DenPinPoint a, DenPinPoint b, float t) {
	return (DenPinPoint){ a.x + b.x * t, a.y + b.y * t };
}

DenPinPoint den_pin_tip(int side, int lift) {
	/* Both the rubber and the drawing sweep the same arc. */
	static const int reach[] = { 34, 36, 38, 38, 36, 34 };
	static const int rise[] = { 17, 10, 3, -4, -11, -17 };
	if (lift < 0) {
		DenPinPoint a = den_pin_tip(side, -lift / 2);
		DenPinPoint b = den_pin_tip(side, (1 - lift) / 2);
		return offset(a, delta(b, a), .5f);
	}
	if (lift > PIN_FLIP) lift = PIN_FLIP;
	int x = PIN_HINGE + reach[lift];
	return (DenPinPoint){ side ? 240 - x : x, PIN_AXIS + rise[lift] };
}

DenPinPoint den_pin_flower(const DenGame *g, int index) {
	int shape = (g->round + g->pin.gates - (g->pin.mode == PIN_GATE)) % PIN_COURTS;
	int side = index & 1;
	int stagger = !shape ? 0 : (side ? 1 : -1) * (shape == 2 ? -5 : 5);
	int x = index < 2 ? 78 + (shape == 3 ? 7 : 0) : 91 - (shape == 3 ? 8 : 0);
	int y = index < 2 ? PIN_SLOPE - 31 + stagger : PIN_TOP + 38 - stagger;
	return (DenPinPoint){ side ? 240 - x : x, y };
}

static void state(DenPinball *p, int mode) {
	p->mode = mode;
	p->tick = p->still = 0;
}

static void serve(DenGame *g) {
	DenPinball *p = &g->pin;
	state(p, PIN_SERVE);
	p->pos = (DenPinPoint){ 120, PIN_SHOOT };
	p->scroll = PIN_RISE;
	p->speed = (DenPinPoint){ 0 };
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
static bool contact(DenPinball *p, DenPinPoint point, float radius, DenPinPoint surface) {
	DenPinPoint d = delta(p->pos, point);
	float dist2 = dot(d, d);
	if (dist2 >= radius * radius || dist2 < .0001f) return false;
	float dist = sqrtf(dist2);
	DenPinPoint normal = { d.x / dist, d.y / dist };
	p->pos = offset(point, normal, radius);
	/* Use velocity relative to the bat at the contact point. At
	 * the hinge or on a held bat this reduces to a fixed wall. */
	float closing = dot(delta(surface, p->speed), normal);
	if (closing <= 0) return false;
	float lift = dot(surface, normal);
	/* A dead bat absorbs more of the impact than the wooden rail. */
	float bounce = lift > 0 ? .50f : point.y >= PIN_AXIS ? .40f : .80f;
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

static void rail(DenPinball *p, DenPinPoint a, DenPinPoint b, DenPinPoint motion) {
	DenPinPoint axis = delta(b, a);
	float t = dot(delta(p->pos, a), axis) / dot(axis, axis);
	t = fmaxf(0, fminf(1, t));
	DenPinPoint surface = { motion.x * t, motion.y * t };
	contact(p, offset(a, axis, t), PIN_RADIUS + 3, surface);
}

static const DenPinPoint fixed = { 0, 0 };

static void sides(DenPinball *p, int side, int step) {
	float x = side ? PIN_RIGHT : PIN_LEFT, dir = side ? -1 : 1;
	DenPinPoint hinge = { side ? 240 - PIN_HINGE : PIN_HINGE, PIN_AXIS };
	DenPinPoint high = { x, PIN_TOP + 20 }, low = { x, PIN_SLOPE };
	rail(p, (DenPinPoint){ x + dir * 20, PIN_TOP }, high, fixed);
	rail(p, high, low, fixed);
	rail(p, low, hinge, fixed);
	int lift = p->flip[side];
	DenPinPoint tip = den_pin_tip(side, lift);
	DenPinPoint motion = fixed;
	if (lift && lift <= PIN_FLIP) {
		DenPinPoint old = den_pin_tip(side, lift - 1);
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
		g->points += p->returned ? 60 : 50;
		++g->hits;
		audio_sfx(p->lit == ALL_LIT ? SFX_GAUGE_FULL : SFX_RECOVER);
	} else if (!p->flash[i]) audio_sfx(SFX_GUARD);
	p->returned = false;
	p->flash[i] = 14;
	float speed = sqrtf(dot(p->speed, p->speed));
	if (speed > .1f && speed < 2.8f) {
		p->speed.x *= 2.8f / speed;
		p->speed.y *= 2.8f / speed;
	}
}

DenPinPoint den_pin_post(int side) {
	return (DenPinPoint){ side ? 179 : 61, 124 };
}

/* Two mushroom bumpers divide the long sides into return lanes.
 * The rim throws the shell back into play even at low speed. */
static void post(DenPinball *p, int side) {
	DenPinPoint pt = den_pin_post(side);
	if (!contact(p, pt, PIN_RADIUS + PIN_POST, fixed)) return;
	if (!p->kick[side]) audio_sfx(SFX_HIT);
	p->kick[side] = 12;
	DenPinPoint d = delta(p->pos, pt);
	p->speed = offset(p->speed, d, .065f);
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
	rail(p, (DenPinPoint){ PIN_LEFT + 20, PIN_TOP }, (DenPinPoint){ PIN_RIGHT - 20, PIN_TOP }, fixed);
	for (int i = 0; i < PETALS; ++i) flower(g, i);
	for (int i = 0; i < 2; ++i) post(p, i);
	if (p->pos.y > PIN_AXIS + 30 || (p->pos.y > PIN_AXIS && fabsf(p->pos.x - 120) > 57)) {
		state(p, PIN_DRAIN);
		--p->balls;
		audio_sfx(SFX_WAVE);
	}
}

/* If the shell balances on a hinge or a held flipper, shake it
 * loose. Use displacement so a judder in a corner counts as rest. */
static void unstick(DenPinball *p) {
	DenPinPoint d = delta(p->pos, p->anchor);
	if (dot(d, d) > 100) {
		p->anchor = p->pos;
		p->still = 0;
	} else if (++p->still >= 72) {
		p->speed = (DenPinPoint){ p->pos.x < 120 ? 2 : -2, -3.4f };
		p->still = 0;
		audio_sfx(SFX_STEP);
	}
}

/* Scroll in table coordinates. Lead the fall so the player sees
 * both bats before the return. Filter rapid reversals at a bumper
 * and keep the shell inside the centre band between the two stops. */
static void follow(DenPinball *p) {
	float y = p->pos.y;
	float target = y - 86 + 7 * p->speed.y;
	float step = (target - p->scroll) * .2f;
	float view = p->scroll + fmaxf(-7, fminf(7, step));
	view = fmaxf(y - 108, fminf(y - 62, view));
	p->scroll = fmaxf(0, fminf(PIN_RISE, view));
}

static void rolling(DenGame *g) {
	DenPinball *p = &g->pin;
	for (int i = 4; i > 0; --i) p->trail[i] = p->trail[i - 1];
	p->trail[0] = p->pos;
	p->speed.y += .075f;
	for (int k = 1; k <= STEPS && p->mode == PIN_FREE; ++k) collide(g, k);
	follow(p);
	if (p->mode != PIN_FREE) return;
	unstick(p);
	int anim = p->speed.y < -2 ? BN6_ARMADILL_BOUNCE : BN6_ARMADILL_ROLL;
	if (g->host.anim != anim) anim_play(&g->host, g->host.spr, anim);
}

bool den_pin_play(DenGame *g, uint32_t now, uint32_t held) {
	DenPinball *p = &g->pin;
	for (int i = 0; i < PETALS; ++i) if (p->flash[i]) --p->flash[i];
	for (int i = 0; i < 2; ++i) if (p->kick[i]) --p->kick[i];
	if (p->mode <= PIN_FREE) bats(p, now, held);
	++p->tick;
	switch (p->mode) {
	case PIN_SERVE:
		if (now & KEY_A) {
			state(p, PIN_CURL);
			anim_play(&g->host, g->host.spr, BN6_ARMADILL_CURL);
			audio_sfx(SFX_CHARGE_START);
		} else {
			p->tick %= 128;
			p->aim = 32 - abs((p->tick + 32) % 128 - 64);
		}
		break;
	case PIN_CURL:
		if (g->host.done) {
			state(p, PIN_FREE);
			p->speed = (DenPinPoint){ p->aim * .0875f, -6.0f };
			p->returned = false;
			anim_play(&g->host, g->host.spr, BN6_ARMADILL_ROLL);
			audio_sfx(SFX_DASH);
		}
		break;
	case PIN_FREE: rolling(g); break;
	case PIN_GATE:
		if (p->tick == 12) anim_play(&g->host, g->host.spr, BN6_ARMADILL_OPEN);
		if (p->gates < PIN_COURTS && p->tick > PIN_BLOOM / 2) {
			float t = (float)(p->tick * 2 - PIN_BLOOM) / PIN_BLOOM;
			p->scroll = PIN_RISE * t * t * (3 - 2 * t);
		}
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
