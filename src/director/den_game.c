/* Play belongs to a resident. Calling one from the card or following
 * a pond invitation never changes the partner in the folder. */
#include "den_game.h"

#include <stdlib.h>
#include "audio.h"
#include "bn6_families.h"
#include "emu.h"
#include "save.h"

static DenGame G;

static void start(int ai, bool replay) {
	bool mirror = replay && !G.mirrored;
	G = (DenGame){ .ai = ai, .lane = 1, .target = mirror ? 2 : 0, .mirrored = mirror,
		.travel = 78, .phase = replay ? -20 : -INTRO, .time = replay ? INTRO : 0 };
	anim_play(&G.host, sprite_get(SPR_VIRUS, ai), 0);
	anim_play(&G.gem, sprite_get(SPR_OBJECT, 2), 0);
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
	if (G.won) den_walk_play(G.ai);
}

bool den_game_window(const DenGame *g) {
	return !g->won && g->ai == DIG && !g->hit && abs(g->phase - BEAT) <= GRACE;
}

static void score(void) {
	G.hit = PRIZE;
	G.miss = 0;
	audio_sfx(SFX_SELECT);
	if (++G.hits != GOAL) return;
	G.won = 1;
	uint8_t bit = G.ai == DIG ? 1 : 2;
	bool fresh = !(profile.keepsakes & bit);
	profile.keepsakes |= bit;
	if (!(profile.growth[G.ai].care & CARE_POND)) partner_care(G.ai, CARE_POND);
	else if (fresh) profile_save();
}

/* The pick always swings. The player's tap shakes a gem loose. */
static void dig(uint32_t now) {
	if ((now & KEY_A) && !G.hit && !G.won && G.phase >= 0) {
		if (den_game_window(&G)) score();
		else { G.miss = 12; audio_sfx(SFX_CURSOR); }
	}
	if (++G.phase == PERIOD) G.phase = 0;
	int windup = BEAT - BN6_MET_IMPACT;
	Anim *a = &G.host;
	if (!G.won && (G.phase == windup || G.phase == PERIOD + windup))
		anim_play(a, a->spr, BN6_MET_SWING);
	else if (a->anim && a->done) anim_play(a, a->spr, 0);
	if (G.phase == BEAT && (!G.won || G.won <= GRACE)) audio_sfx(SFX_PICKAXE);
}

/* Gunner moves between three currents. Stay in the gem's lane at
 * the crossing to volley it. A missed gem repeats the same lane. */
static void paddle(void) {
	Anim *a = &G.host;
	if (a->anim == BN6_GUN_BURST && G.phase == G.travel + 14) anim_play(a, a->spr, BN6_GUN_REST);
	if (a->anim == BN6_GUN_REST && a->done) anim_play(a, a->spr, 0);
	if (G.won) return;
	if (G.phase == G.travel - 24) anim_play(a, a->spr, BN6_GUN_AIM);
	if (G.phase != G.travel) return;
	if (G.lane == G.target) {
		G.glide = 0;
		anim_play(a, a->spr, BN6_GUN_BURST);
		audio_sfx(SFX_BUSTER);
		score();
	} else {
		G.miss = RETURN;
		anim_play(a, a->spr, BN6_GUN_REST);
		audio_sfx(SFX_WAVE);
	}
}

bool den_game_move(const DenGame *g, int dir) {
	return g->ai == RALLY && !g->won && !g->close && g->time >= WIPE && dir &&
		g->lane + dir >= 0 && g->lane + dir < 3;
}

static void rally(uint32_t now) {
	int dir = now & KEY_DOWN ? 1 : now & KEY_UP ? -1 : 0;
	if (den_game_move(&G, dir)) {
		G.lane += dir;
		G.glide -= dir * LANE;
		audio_sfx(SFX_CURSOR);
	}
	if (abs(G.glide) <= 6) G.glide = 0;
	else G.glide += G.glide > 0 ? -6 : 6;
	if (G.phase < G.travel + RETURN) ++G.phase;
	paddle();
	if (G.phase == G.travel + RETURN && !G.won) {
		G.target = G.hits == 1 ? 2 : G.hits == 2 ? 1 : 0;
		if (G.mirrored) G.target = 2 - G.target;
		G.travel = 78 - G.hits * 9;
		G.phase = 0;
	}
}

void den_game_keys(uint32_t now) {
	if (G.close) {
		if (++G.close >= WIPE) leave();
		return;
	}
	if (now & KEY_B) {
		G.close = G.time < WIPE ? WIPE - G.time : 1;
		audio_sfx(SFX_CANCEL);
		return;
	}
	if (G.won >= AGAIN && (now & KEY_A)) { start(G.ai, true); return; }
	if (G.hit) --G.hit;
	if (G.miss) --G.miss;
	if (G.won && G.won < AGAIN && ++G.won == PRIZE) audio_sfx(SFX_GOT);
	if (++G.time == 4096) G.time = 1024;
	anim_update(&G.gem);
	anim_update(&G.host);
	if (G.ai == DIG) dig(now);
	else rally(now);
}

void den_game_draw(int x, int y) { den_game_picture(&G, x, y); }

void den_game_describe(FILE *f) {
	bool on = den.game;
	fprintf(f, "pond %d host %d bank %d game %d hits %d phase %d keepsakes %d pose %d frame %d\n",
		profile.pond, profile.host, den.bank, on, on ? G.hits : 0, on ? G.phase : den.phase,
		profile.keepsakes, on ? G.host.anim : 0, on ? G.host.frame : 0);
	if (on) fprintf(f, "play %d window %d miss %d replay %d lane %d target %d up %d down %d\n",
		G.ai, den_game_window(&G), G.miss, G.won >= AGAIN, G.lane, G.target,
		den_game_move(&G, -1), den_game_move(&G, 1));
}
