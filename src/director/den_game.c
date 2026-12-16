/* Play belongs to a resident. Calling one from the card or following
 * a pond invitation never changes the partner in the folder. */
#include "den_game.h"

#include <stdlib.h>
#include "audio.h"
#include "bn6_families.h"
#include "emu.h"
#include "save.h"

static DenGame G;

/* A local pattern, rotated on replay. One opening target to learn
 * the controls. Later waves overlap and some carry a second gem. */
static void serve(void) {
	static const int order[] = { 0, 2, 1, 0, 1, 2, 0, 2, 1, 2, 0, 1 };
	int pace = G.elapsed / 360;
	int first = order[(G.wave + 3 * G.round) % 12];
	for (int i = 0; i < 3; ++i) {
		int lane = (first + i) % 3;
		if (G.round & 1) lane = 2 - lane;
		if (G.row[lane].travel) continue;
		bool pair = G.wave && (G.wave + G.round) % 4 == 2;
		G.row[lane] = (DenCrystal){ .travel = 142 - pace * 18 - (G.wave % 3) * 7, .pair = pair };
		++G.wave;
		G.next = 69 - 16 * pace;
		return;
	}
}

static uint16_t *best_score(int ai) {
	if (ai == DIG) return &profile.dig_best;
	if (ai == RALLY) return &profile.rally_best;
	int i = den_host_index(ai);
	if (i >= TRIP_FIRST) return &profile.trip_best[i - TRIP_FIRST];
	return i >= GARDEN_GAMES ? &profile.story_best[i - GARDEN_GAMES] : NULL;
}

static uint16_t *deal_number(int i) {
	if (i >= TRIP_FIRST) return &profile.trip_round[i - TRIP_FIRST];
	return &profile.story_round[i - GARDEN_GAMES];
}

int den_game_best(int ai) {
	const uint16_t *best = best_score(ai);
	return best ? *best : 0;
}

static void start(int ai, bool replay) {
	int round = replay ? (G.round + 1) % 12 : 0;
	G = (DenGame){ .ai = ai, .lane = 1, .round = round,
		.phase = replay ? -20 : -INTRO, .time = replay ? INTRO : 0 };
	if (ai == RALLY) serve();
	anim_play(&G.host, sprite_get(SPR_VIRUS, ai), 0);
	anim_play(&G.gem, sprite_get(SPR_OBJECT, 2), 0);
	int i = den_host_index(ai);
	if (i >= GARDEN_GAMES) {
		G.phase = replay ? 0 : -WIPE;
		G.round = *deal_number(i);
		den_story_start(&G);
	}
	audio_sfx(replay ? SFX_CONFIRM : SFX_CUSTOM_OPEN);
}

void den_game_open(int ai) {
	if (!den_game_name(ai) || !partner_open(ai)) return;
	den_stop_play();
	den.up = false;
	den.game = true;
	den.was = ~0u;
	den.news = 0;
	start(ai, false);
}

static void leave(void) {
	den.game = false;
	den.release = ~0u;
	if (G.finish) den_walk_play(G.ai);
}

/* Completion always earns care. Save the record, keepsake and
 * next deal in the same profile write. */
static void finish(void) {
	uint16_t *best = best_score(G.ai);
	if (!best) return;
	G.record = G.points > *best;
	if (G.record) *best = (uint16_t)G.points;
	int index = den_host_index(G.ai);
	if (index >= GARDEN_GAMES) ++*deal_number(index);
	uint8_t bit = (uint8_t)(1u << index);
	bool fresh = !(profile.keepsakes & bit);
	profile.keepsakes |= bit;
	G.finish = 1;
	if (!(profile.growth[G.ai].care & CARE_POND)) partner_care(G.ai, CARE_POND);
	else if (fresh || G.record || index >= GARDEN_GAMES) profile_save();
}

bool den_game_window(const DenGame *g) {
	return g->ai == DIG && !g->finish && !g->close && !g->tapped && abs(g->phase - BEAT) <= GRACE;
}

/* The first swing can be watched indefinitely. After the first tap
 * every swing counts. A bull's-eye after another sends a deeper wave. */
static void strike(void) {
	++G.swings;
	G.dust = 29;
	G.chain = G.tapped && G.error <= 2 ? G.chain + 1 : 0;
	G.gain = 0;
	if (G.tapped && G.error <= GRACE) {
		G.gain = G.chain ? (G.chain > 1 ? 7 : 5) : G.error <= 5 ? 3 : 1;
		G.points += G.gain;
		++G.hits;
		audio_sfx(G.chain > 1 ? SFX_SHOCKWAVE : SFX_SELECT);
	}
	G.rest = G.points >= 16 ? 22 : G.points >= 8 ? 12 : 0;
	if (G.swings == SWINGS) finish();
}

static void dig(uint32_t now) {
	if (G.dust) --G.dust;
	if (G.finish) return;
	if ((now & KEY_A) && !G.tapped && G.phase >= 0 && G.phase <= BEAT + GRACE) {
		G.started = G.tapped = true;
		G.error = abs(G.phase - BEAT);
		if (G.error > GRACE) audio_sfx(SFX_CURSOR);
	}
	/* Keep the pick's 63 native ticks intact. Rest between swings
	 * grows longer as the pick reaches the denser layers. */
	int windup = BEAT - BN6_MET_IMPACT;
	if (G.phase == PERIOD + windup - 1 && G.rest) { --G.rest; return; }
	if (++G.phase == PERIOD) { G.phase = 0; G.tapped = false; }
	if (G.phase == windup || G.phase == PERIOD + windup) anim_play(&G.host, G.host.spr, BN6_MET_SWING);
	if (G.phase == BEAT) audio_sfx(SFX_PICKAXE);
	if (G.started && G.phase == BEAT + GRACE + 1) strike();
}

int den_game_multiplier(const DenGame *g) {
	return g->chain >= 6 ? 3 : g->chain >= 3 ? 2 : 1;
}

static bool control(const DenGame *g) {
	return g->ai == RALLY && g->time >= WIPE && !g->close && !g->glide && !g->shot && g->elapsed < RALLY_TIME;
}

bool den_game_fire(const DenGame *g) {
	const DenCrystal *c = &g->row[g->lane];
	return control(g) && c->travel && !c->splash;
}

bool den_game_move(const DenGame *g, int dir) {
	return control(g) && dir && g->lane + dir >= 0 && g->lane + dir < 3;
}

/* Aiming never scores. The shot has to cross the water and hit the
 * locked crystal before the next lane can be chosen. */
static void gunner(uint32_t now) {
	Anim *a = &G.host;
	int dir = now & KEY_DOWN ? 1 : now & KEY_UP ? -1 : 0;
	if (den_game_move(&G, dir)) {
		G.lane += dir;
		G.glide -= dir * LANE;
		audio_sfx(SFX_CURSOR);
	}
	if (abs(G.glide) <= 6) G.glide = 0;
	else G.glide += G.glide > 0 ? -6 : 6;
	if (den_game_fire(&G)) {
		if (a->anim != BN6_GUN_AIM) anim_play(a, a->spr, BN6_GUN_AIM);
		if (now & KEY_A) {
			const DenCrystal *c = &G.row[G.lane];
			G.started = true;
			G.shot = 1;
			G.flight = 14 - 8 * c->age / c->travel;
			anim_play(a, a->spr, BN6_GUN_BURST);
			audio_sfx(SFX_BUSTER);
		}
	} else if (a->anim == BN6_GUN_AIM) anim_play(a, a->spr, BN6_GUN_REST);
	else if (a->anim == BN6_GUN_REST && a->done) anim_play(a, a->spr, 0);
}

static void burst(void) {
	DenCrystal *c = &G.row[G.lane];
	if (++G.shot == G.flight) {
		c->broken = true;
		c->splash = 1;
		G.points += (c->pair ? 20 : 10) * den_game_multiplier(&G);
		++G.chain;
		++G.hits;
		audio_sfx(c->pair ? SFX_RECOVER : SFX_HIT);
	}
	if (G.shot == 15) anim_play(&G.host, G.host.spr, BN6_GUN_REST);
	if (G.shot >= 23) G.shot = 0;
}

static void drift(int lane) {
	DenCrystal *c = &G.row[lane];
	if (!c->travel) return;
	if (c->splash) {
		if (++c->splash >= 22) *c = (DenCrystal){ 0 };
		return;
	}
	if (G.shot && lane == G.lane) return;
	if (!G.started && (G.time < INTRO || c->age >= c->travel / 2)) return;
	if (++c->age < c->travel) return;
	c->splash = 1;
	G.chain = 0;
	audio_sfx(SFX_WAVE);
}

static void rally(uint32_t now) {
	if (G.finish) return;
	if (G.shot) burst();
	else gunner(now);
	if (G.elapsed < RALLY_TIME) {
		for (int i = 0; i < 3; ++i) drift(i);
		if (G.started && ++G.elapsed < RALLY_TIME && --G.next <= 0) serve();
	}
	if (G.elapsed == RALLY_TIME && !G.shot) finish();
}

void den_game_keys(uint32_t keys) {
	uint32_t now = keys & ~den.was;
	if (G.close) {
		if (++G.close >= WIPE) leave();
		return;
	}
	if (now & KEY_B) {
		G.close = G.time < WIPE ? WIPE - G.time : 1;
		audio_sfx(SFX_CANCEL);
		return;
	}
	if (G.finish >= AGAIN && (now & KEY_A)) { start(G.ai, true); return; }
	if (++G.time == 4096) G.time = 1024;
	anim_update(&G.gem);
	anim_update(&G.host);
	if (G.finish && G.finish < AGAIN) {
		if (++G.finish == 24) audio_sfx(SFX_GOT);
		if (G.finish == 22) anim_play(&G.host, G.host.spr, 0);
	}
	if (G.ai == DIG) dig(now);
	else if (G.ai == RALLY) rally(now);
	else if (!G.finish && den_story_play(&G, now, keys)) finish();
}

void den_game_draw(int x, int y) { den_game_picture(&G, x, y); }

void den_game_describe(FILE *f) {
	bool on = den.game;
	fprintf(f, "pond %d host %d bank %d game %d hits %d phase %d keepsakes %d pose %d frame %d\n",
		profile.pond, profile.host, den.bank, on, on ? G.hits : 0, on ? G.phase : den.phase,
		profile.keepsakes, on ? G.host.anim : 0, on ? G.host.frame : 0);
	if (!on) return;
	fprintf(f, "play %d window %d replay %d lane %d up %d down %d fire %d shot %d\n",
		G.ai, den_game_window(&G), G.finish >= AGAIN, G.lane, den_game_move(&G, -1), den_game_move(&G, 1), den_game_fire(&G), G.shot);
	if (G.ai == DIG) fprintf(f, "dig %d swings %d rare %d best %d\n", G.points, G.swings, G.points >= RARE_DEPTH, profile.dig_best);
	else if (G.ai == RALLY) fprintf(f, "rally %d clock %d chain %d best %d\n", G.points, G.elapsed, G.chain, profile.rally_best);
	else den_story_describe(&G, f);
}
