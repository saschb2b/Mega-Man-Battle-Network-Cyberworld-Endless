/* Companions move in the clearing's screen plane. MegaMan walks the
 * game's own map. Nothing here rolls the run's RNG or steers his feet. */
#include "den.h"

#include <stdlib.h>
#include "audio.h"
#include "bn6_fields.h"
#include "bn6_expression.h"
#include "emu.h"
#include "hp_garden.h"
#include "pet_look.h"
#include "platform.h"
#include "save.h"

enum { RESIDENTS = 6, NEARBY = 54, TOSS = 36 };
typedef struct { int u, v; } Point;
typedef struct {
	Anim anim;
	Point pos, to;
	int ai, wait, joy, step, activity;
	bool left, nap;
} Resident;

static struct {
	Resident pet[RESIDENTS];
	int n, lead, nearest, time, gathering;
	Sprite *heart;
	Anim toy, glint;
	Point from, target, camera;
	int fetch, flight, patience;
	bool carrying;
} W;

static int dist(Point p, Point q) {
	int du = p.u - q.u, dv = p.v - q.v;
	return du * du + 2 * dv * dv;
}

static Point player(void) {
	int x = bn6_player_x(), y = bn6_player_y();
	return (Point){ x + y, (y - x) / 2 };
}

static Resident *find(int ai) {
	for (int k = 0; k < W.n; ++k)
		if (W.pet[k].ai == ai) return &W.pet[k];
	return NULL;
}

static void add(int ai, Point p) {
	if (!partner_open(ai) || find(ai) || W.n == RESIDENTS) return;
	Resident *r = &W.pet[W.n++];
	*r = (Resident){ .ai = ai, .pos = p, .to = p, .activity = W.n, .wait = W.n == 1 ? 135 : W.n * 26, .left = p.u > -144 };
	anim_play(&r->anim, sprite_get(SPR_VIRUS, ai), 0);
}

void den_walk_begin(void) {
	W.n = W.time = W.lead = W.nearest = W.fetch = W.gathering = 0;
	if (!partner_next(0, 1, false)) return;
	int first = partner_open(partner_run()->active) ? partner_run()->active : 1;
	add(first, (Point){ -99, 3 });
	add(first == 23 ? 1 : 23, (Point){ -81, 46 });
	static const Point spots[] = { { 60, 42 }, { 164, -24 }, { 8, 8 }, { -122, 74 } };
	for (int ai = 1; ai <= PARTNER_FAMILIES && W.n < RESIDENTS; ++ai)
		if (partner_open(ai) && !find(ai)) add(ai, spots[W.n >= 2 ? W.n - 2 : 0]);
	W.heart = sprite_get(SPR_ATTACK, BN6_BATTLE_ROLL);
	anim_play(&W.toy, sprite_get(SPR_OBJECT, 2), 0);
	anim_play(&W.glint, sprite_get(SPR_HIT, BN6_FX_SPARKLE), 8);
}

int den_nearest(void) { return W.nearest; }

static bool grass(Point p) {
	return abs(p.u) < 234 && abs(p.v) < 94 &&
		den_floor((p.u / 2 - p.v) >> 3, (p.u / 2 + p.v) >> 3);
}

/* Find a patch of open grass beside the caller, even on the bank.
 * A whistle seats friends in a loose circle around him. */
static Point beside(Point p, int k) {
	static const Point offsets[] = { { 42, 4 }, { -43, 4 }, { 12, 39 }, { -14, -38 }, { 72, -28 }, { -78, 35 } };
	for (int j = 0; j < RESIDENTS; ++j) {
		Point d = offsets[(j + k) % RESIDENTS];
		Point q = { p.u + d.u, p.v + d.v };
		if (grass(q)) return q;
	}
	return (Point){ p.u * 3 / 4, p.v / 2 };
}

void den_whistle(void) {
	W.fetch = W.lead = 0;
	W.gathering = 215;
	for (int i = 0; i < W.n; ++i) {
		Resident *r = &W.pet[i];
		r->to = beside(player(), i);
		r->wait = i * 4;
		r->nap = false;
	}
}

void den_walk_play(int ai) {
	Resident *r = find(ai);
	if (!r && W.n) {
		r = &W.pet[W.n - 1];
		r->ai = ai;
		anim_play(&r->anim, sprite_get(SPR_VIRUS, ai), 0);
	}
	if (!r) return;
	W.fetch = W.gathering = 0;
	W.lead = ai;
	r->nap = false;
	r->joy = 80;
	r->wait = 0;
	r->to = beside(player(), 0);
}

/* A second tap tosses a piece of Mystery Data across the lawn. The
 * partner chases it and brings it to wherever MegaMan has gone. */
void den_toss_or_pat(int ai) {
	Resident *r = find(ai);
	if (W.fetch) { den_whistle(); return; }
	if (!r || ai != W.lead) { den_walk_play(ai); return; }
	Point p = player();
	int dir = p.u > 0 ? -1 : 1;
	W.from = p;
	W.target = (Point){ p.u + dir * 90, p.v / 2 + 16 };
	if (!grass(W.target)) W.target = (Point){ p.u / 2, 20 };
	W.flight = TOSS;
	W.fetch = ai;
	W.patience = 150;
	W.carrying = false;
	r->joy = 0;
}

/* Keep each silhouette legible. Never block the player. */
static int crowd(const Resident *r, Point q, Point p) {
	int cost = 0;
	for (int k = -1; k < W.n; ++k) {
		if (k >= 0 && &W.pet[k] == r) continue;
		Point a = k < 0 ? p : W.pet[k].pos;
		int du = abs(q.u - a.u), dv = abs(q.v - a.v);
		if (du < 35 && dv < 32) cost += (35 - du) * (32 - dv);
	}
	return cost;
}

static bool step(Resident *r, Point p) {
	Point best = r->pos;
	int score = dist(best, r->to) + 32 * crowd(r, best, p);
	for (int dy = -1; dy <= 1; ++dy) {
		for (int dx = -1; dx <= 1; ++dx) {
			Point q = { r->pos.u + dx, r->pos.v + dy };
			if (!grass(q)) continue;
			int n = dist(q, r->to) + 32 * crowd(r, q, p);
			if (n < score) { score = n; best = q; }
		}
	}
	if (best.u != r->pos.u) r->left = best.u < r->pos.u;
	if (!dist(best, r->pos)) return false;
	r->pos = best;
	++r->step;
	return true;
}

static void fetch(Resident *r, Point p) {
	/* A missed throw or a crowded shore must never strand a resident. */
	if (!--W.patience) { W.fetch = W.lead = 0; return; }
	r->to = W.carrying ? beside(p, r->pos.u < p.u) : W.target;
	for (int i = 0; i < 3; ++i)
		if (!step(r, p)) break;
	if (W.flight) return;
	if (!W.carrying && dist(r->pos, W.target) < 35 * 35) {
		W.carrying = true;
		r->joy = 36;
	} else if (W.carrying && dist(r->pos, p) < 64 * 64) {
		W.fetch = 0;
		r->joy = 80;
		audio_sfx(SFX_RECOVER);
	}
}

static void wander(Resident *r, int k, Point p) {
	/* Places to visit, from the water's edge to the flower beds. */
	static const Point spots[] = {
		{ -126, 48 }, { 6, -23 }, { 166, 42 }, { -196, -18 }, { -44, 72 },
		{ 145, -46 }, { -12, 36 }, { -84, -28 }, { 86, 20 }, { -154, 12 }
	};
	if (r->wait > 0) {
		--r->wait;
		if (r->nap && !r->wait) r->nap = false;
		if (crowd(r, r->pos, p)) step(r, p);
		else if (dist(p, r->pos) < 90 * 90) r->left = r->pos.u > p.u;
		return;
	}
	if (!W.gathering && (W.time + k) % 2) return;
	if (step(r, p)) {
		if (W.gathering) step(r, p);
		return;
	}
	if (W.gathering) {
		r->left = r->pos.u > p.u;
		r->wait = 90;
		r->joy = 58;
		return;
	}
	int t = ++r->activity + r->ai * 3;
	r->to = spots[t % (int)(sizeof spots / sizeof spots[0])];
	r->nap = W.time > 220 && t % 5 == 0;
	r->wait = r->nap ? 184 : 25 + t * 7 % 53;
	/* Sometimes a resident goes to a friend instead. */
	if (t % 4 == 2 && W.n > 1) r->to = beside(W.pet[(k + 1) % W.n].pos, 1);
}

static void follow(Resident *r, Point p) {
	r->to = beside(p, r->pos.u < p.u);
	r->left = r->pos.u > p.u;
	for (int k = 0; k < 2; ++k)
		if (!step(r, p)) break;
}

/* A threaded core may already be on the next frame when we draw.
 * Take this frame's camera with its residents, even in a quiet garden. */
static void read_camera(void) {
	uint32_t cam = emu_read32(BN6_TOOLKIT + BN6_TOOLKIT_CAMERA);
	if (cam < BN6_EWRAM || cam > BN6_EWRAM_END - 80) return;
	int x = (int32_t)emu_read32(cam + BN6_CAMERA_RENDER_X) >> 16;
	int y = (int32_t)emu_read32(cam + BN6_CAMERA_RENDER_Y) >> 16;
	W.camera = (Point){ x + y, (y - x) / 2 };
	den.visible = true;
}

void den_walk_frame(void) {
	if (den.up) return;
	read_camera();
	W.time = (W.time + 1) % 100000;
	if (W.gathering) --W.gathering;
	if (W.fetch && W.flight) --W.flight;
	if (W.fetch) anim_update(&W.toy);
	if (W.time % 73 == 0) anim_play(&W.glint, W.glint.spr, 8);
	anim_update(&W.glint);
	Point p = player();
	int best = NEARBY * NEARBY;
	W.nearest = 0;
	for (int k = 0; k < W.n; ++k) {
		Resident *r = &W.pet[k];
		anim_update(&r->anim);
		if (r->joy) --r->joy;
		if (r->ai == W.fetch) fetch(r, p);
		else if (r->ai == W.lead) follow(r, p);
		else wander(r, k, p);
		int d = dist(p, r->pos);
		if (d < best) { best = d; W.nearest = r->ai; }
	}
}

static void draw_pet(const Resident *r, int u, int v) {
	int x = u + r->pos.u, y = v + r->pos.v;
	if (abs(x - P.core_x - 120) > 170 || abs(y - P.core_y - 80) > 150) return;
	int t = r->joy % 20, h = r->joy >= 40 ? t * (20 - t) / 9 : 0;
	if (W.fetch == r->ai) h = (r->step / 3 % 5) * 2;
	const PartnerTrip *trip = &partner_run()->family[r->ai];
	SDL_Color shade = rgba(24, 78, 55, 116);
	fill_rect(x - 9, y - 2, 18, 4, shade);
	fill_rect(x - 6, y - 3, 12, 1, shade);
	fill_rect(x - 6, y + 2, 12, 1, shade);
	bool flip = r->ai == 1 ? r->left : !r->left;
	anim_draw(&r->anim, x, y - h, flip, trip->form, r->ai == 1 ? 0 : FX_HALF);
	if (r->joy) sprite_draw_frame(W.heart, 4, 0, x + 10, y - 24 - (80 - r->joy) / 5, false, 0, FX_HALF);
	else if (r->nap) look_caps(x + 6, y - 28 - W.time / 5 % 15, "Z", LOOK_PAGE, LOOK_GREEN_LO);
	if (W.fetch == r->ai && W.carrying) anim_draw(&W.toy, x + (r->left ? -12 : 12), y - 10 - h, false, 0, FX_HALF);
}

static void scenery(int u, int v) {
	if (!W.glint.done) anim_draw(&W.glint, u + W.time / 73 * 41 % 124 - 52, v - 68 - W.time / 73 * 17 % 35, false, 0, 0);
	if (!W.fetch || W.carrying) return;
	int a = W.flight, b = TOSS - a;
	int x = (W.from.u * a + W.target.u * b) / TOSS, y = (W.from.v * a + W.target.v * b) / TOSS;
	anim_draw(&W.toy, u + x, v + y - a * (b + 6) / 11, false, 0, FX_HALF);
}

static void hints(int x, int y) {
	const char *action = (W.fetch || !W.nearest) ? "CALL" : W.lead == W.nearest ? "FETCH" : "PET";
	int w = look_hint_width("A", action), l = look_hint_width("L", "CARD");
	x -= w + l + look_hint_width("R", "EXIT") + 16;
	fill_rect(x - 4, y, P.core_x + 240 - x + 4, 12, LOOK_GREEN_LO);
	look_hint(x, y + 3, "A", action);
	look_hint(x + w + 6, y + 3, "L", "CARD");
	look_hint(x + w + l + 12, y + 3, "R", "EXIT");
}

void den_walk_draw(void) {
	if (!den.visible) return;
	int u = P.core_x + 120 - W.camera.u, v = P.core_y + 81 - W.camera.v;
	SDL_Rect box = { P.core_x, P.core_y, CORE_W, CORE_H };
	gfx_clip(&box);
	scenery(u, v);
	const Resident *order[RESIDENTS];
	for (int k = 0; k < W.n; ++k) {
		int i = k;
		while (i && order[i - 1]->pos.v > W.pet[k].pos.v) { order[i] = order[i - 1]; --i; }
		order[i] = &W.pet[k];
	}
	for (int k = 0; k < W.n; ++k) draw_pet(order[k], u, v);
	hints(P.core_x + 240, P.core_y + 2);
	gfx_clip(NULL);
}
