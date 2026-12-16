/* Trips back to three places in Gregar. Each resident's completed
 * visits deal its own table, lunch orders or course of floats. */
#include "den_game.h"

#include <stdlib.h>
#include "audio.h"
#include "bn6_families.h"
#include "emu.h"

static unsigned next(unsigned *seed) {
	*seed = *seed * 1664525u + 1013904223u;
	return *seed >> 12;
}

static void orders(DenGame *g) {
	DenLunch *l = &g->lunch;
	/* An egg to start, then both other dishes. Use one bit per
	 * choice so all eight menus come up before any repeats. */
	l->order[0] = 0;
	l->order[1] = 2 - (g->round & 1);
	l->order[2] = 3 - l->order[1];
	l->order[3] = (l->order[2] + (g->round & 2 ? 2 : 1)) % 3;
	l->order[4] = (l->order[3] + (g->round & 4 ? 1 : 2)) % 3;
}

const int den_grade_time[4] = { 0, 36, 80, 120 };

int den_heat_target(int order) {
	static const int temperature[] = { 54, 91, 29 };
	return temperature[order];
}

int den_heat_band(const DenGame *g) {
	return 21 - 2 * g->lunch.dish;
}

bool den_stoke(const DenGame *g) {
	return !g->close && !g->finish && g->phase >= 0 && g->host.anim != BN6_STOVE_OPEN && !g->lunch.flame && g->lunch.tick < COOK;
}

/* Tap to feed the burner. Heat arrives over the length of the
 * flame. Between taps the pan sheds a degree every tick. */
static void stove(DenGame *g, uint32_t now) {
	DenLunch *l = &g->lunch;
	if (den_stoke(g) && (now & KEY_A)) {
		g->started = true;
		l->flame = FLARE;
		anim_play(&g->host, g->host.spr, BN6_STOVE_BLOW);
		audio_sfx(SFX_FLAME);
	}
	if (l->flame) {
		l->heat += 3;
		if (l->heat > HEAT) l->heat = HEAT;
		if (!--l->flame) anim_play(&g->host, g->host.spr, 0);
	}
	if (l->heat) --l->heat;
}

static bool lunch(DenGame *g, uint32_t now) {
	DenLunch *l = &g->lunch;
	if (!g->started && (now & KEY_A)) {
		g->started = true;
		anim_play(&g->host, g->host.spr, BN6_STOVE_OPEN);
		audio_sfx(SFX_CHARGE_START);
		return false;
	}
	if (!g->started) return false;
	if (g->host.anim == BN6_STOVE_OPEN && !g->host.done) return false;
	if (g->host.anim == BN6_STOVE_OPEN) {
		anim_play(&g->host, g->host.spr, 0);
		now = KEY_A;
	}
	stove(g, now);
	if (++l->tick <= COOK) {
		int distance = abs(l->heat - den_heat_target(l->order[l->dish]));
		if (distance <= den_heat_band(g)) ++l->good;
		if (l->tick == COOK) {
			int grade = 0;
			while (grade < 3 && l->good >= den_grade_time[grade + 1]) ++grade;
			l->grade[l->dish] = grade;
			g->points += l->good + 20 * grade;
			g->hits += grade == 3;
			audio_sfx(grade ? SFX_CHIP_OK : SFX_ERROR);
		}
	} else if (l->tick == COOK + SERVE) {
		if (l->dish + 1 == DISHES) return true;
		++l->dish;
		l->tick = l->good = 0;
		audio_sfx(SFX_SELECT);
	}
	return false;
}

/* The starting float is still. Once airborne the player steers
 * continuously and a landing launches the next jump. */
static void next_float(DenGame *g) {
	DenBounce *b = &g->bounce;
	b->center = b->target = b->course[g->hits];
	b->radius = 26 - (g->hits / 3) * 4;
	b->sway = g->hits < 3 ? 0 : g->hits < 7 ? 8 : 15;
	b->from = b->x;
	b->dx = 0;
}

static void tank(DenGame *g) {
	DenBounce *b = &g->bounce;
	unsigned seed = (unsigned)g->round + 7;
	int lane = (g->round & 1) ? 3 : 0;
	b->lives = 2;
	b->x = 120;
	for (int i = 0; i < FLOATS; ++i) {
		b->course[i] = 60 + 40 * lane;
		lane = (lane + 1 + (int)(next(&seed) % 3)) % 4;
	}
	next_float(g);
}

bool den_steer(const DenGame *g, int dir) {
	const DenBounce *b = &g->bounce;
	if (g->finish || g->close || g->phase < 0 || b->mode != HOP_FLY) return false;
	return dir < 0 ? b->x > TANK_LEFT : b->x < TANK_RIGHT;
}

static void jump(DenGame *g) {
	DenBounce *b = &g->bounce;
	b->mode = HOP_LIFT;
	b->tick = 0;
	anim_play(&g->host, g->host.spr, BN6_QUAKER_LIFT);
	audio_sfx(SFX_THROW);
}

static void splash(DenGame *g) {
	DenBounce *b = &g->bounce;
	int miss = abs(b->x - b->target);
	b->tick = 0;
	b->dx = 0;
	anim_play(&g->host, g->host.spr, BN6_QUAKER_LAND);
	if (miss > b->radius) {
		b->mode = HOP_MISS;
		b->gain = g->chain = 0;
		--b->lives;
		audio_sfx(SFX_WAVE);
		return;
	}
	b->mode = HOP_HIT;
	g->chain = miss <= 5 ? g->chain + 1 : 0;
	b->gain = 10 + 5 * g->chain;
	g->points += b->gain;
	++g->hits;
	audio_sfx(g->chain ? SFX_SHOCKWAVE : SFX_HIT);
}

static void fly(DenGame *g, uint32_t held) {
	DenBounce *b = &g->bounce;
	int dir = !!(held & KEY_RIGHT) - !!(held & KEY_LEFT);
	if (dir && den_steer(g, dir)) {
		if (b->dx * dir < 3) b->dx += dir;
	} else b->dx -= (b->dx > 0) - (b->dx < 0);
	b->x += b->dx;
	if (b->x <= TANK_LEFT) { b->x = TANK_LEFT; b->dx = 0; }
	if (b->x >= TANK_RIGHT) { b->x = TANK_RIGHT; b->dx = 0; }
	if (b->tick == HOP_AIR) splash(g);
}

static bool bounce(DenGame *g, uint32_t now, uint32_t held) {
	DenBounce *b = &g->bounce;
	if (b->mode != HOP_READY) ++b->tick;
	if (b->sway && (b->mode == HOP_LIFT || b->mode == HOP_FLY)) {
		int t = b->tick + (b->mode == HOP_FLY ? 18 : 0) + g->round * 7;
		b->target = b->center + (abs(t % 80 - 40) - 20) * b->sway / 20;
	}
	switch (b->mode) {
	case HOP_READY:
		if (now & KEY_A) jump(g);
		break;
	case HOP_LIFT:
		if (g->host.done) { b->mode = HOP_FLY; b->tick = 0; }
		break;
	case HOP_FLY: fly(g, held); break;
	case HOP_HIT:
		if (b->tick == HOP_LAND) {
			if (g->hits == FLOATS) return true;
			next_float(g);
			jump(g);
		}
		break;
	case HOP_MISS:
		if (b->tick == HOP_DIVE) {
			if (!b->lives) return true;
			b->x = b->from;
			b->mode = HOP_READY;
			b->target = b->center;
			b->tick = 0;
			anim_play(&g->host, g->host.spr, 0);
		}
		break;
	}
	return false;
}

void den_trip_start(DenGame *g) {
	if (g->ai == PINBALL) den_pin_start(g);
	else if (g->ai == LUNCH) orders(g);
	else tank(g);
}

bool den_trip_play(DenGame *g, uint32_t now, uint32_t held) {
	if (g->ai == PINBALL) return den_pin_play(g, now, held);
	if (g->ai == LUNCH) return lunch(g, now);
	return bounce(g, now, held);
}

void den_trip_describe(const DenGame *g, FILE *f) {
	if (g->ai == PINBALL) {
		const DenPinball *p = &g->pin;
		fprintf(f, "pinball %d balls %d lit %d gates %d flip %d %d aim %d tick %d at %d %d scroll %d\n",
			p->mode, p->balls, p->lit, p->gates, p->flip[0], p->flip[1], p->aim, p->tick, (int)p->pos.x, (int)p->pos.y, (int)(p->scroll + .5f));
	} else if (g->ai == LUNCH) {
		const DenLunch *l = &g->lunch;
		fprintf(f, "lunch %d tick %d heat %d goal %d good %d grade %d flame %d\n",
			l->dish, l->tick, l->heat, den_heat_target(l->order[l->dish]), l->good, l->grade[l->dish], l->flame);
	} else {
		const DenBounce *b = &g->bounce;
		fprintf(f, "bounce %d tick %d x %d target %d lives %d chain %d gain %d\n",
			b->mode, b->tick, b->x, b->target, b->lives, g->chain, b->gain);
	}
}
