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

enum { RESIDENTS = PARTNER_FAMILIES, NEARBY = 54, TOSS = 36 };
typedef struct { int u, v; } Point;
typedef struct {
	Anim anim;
	Point pos, to, home;
	int ai, wait, joy, step, activity;
	bool left, nap, called;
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
	*r = (Resident){ .ai = ai, .pos = p, .home = p, .to = p, .activity = W.n, .wait = W.n == 1 ? 135 : W.n * 26, .left = p.u > -144 };
	anim_play(&r->anim, sprite_get(SPR_VIRUS, ai), 0);
}

void den_walk_begin(void) {
	W.n = W.time = W.lead = W.nearest = W.fetch = W.gathering = 0;
	if (!partner_next(0, 1, false)) return;
	int first = partner_open(partner_run()->active) ? partner_run()->active : 1;
	add(first, (Point){ -99, 3 });
	add(first == 23 ? 1 : 23, (Point){ -81, 46 });
	/* Newcomers spread out as the tree line moves. Every family
	 * gets a place, including the ones beyond the first screen. */
	static const Point spots[] = {
		{ -32, 4 }, { 24, 42 },
		{ 88, 8 }, { 124, 54 }, { -168, 50 }, { 24, -12 }, { -44, 80 },
		{ 184, 20 }, { 184, 68 }, { 122, -36 }, { -85, -36 },
		{ -220, -4 }, { -128, 88 }, { 70, 92 }, { -14, 46 },
		{ 244, 14 }, { 264, 66 }, { 54, -18 }, { 158, 101 }, { 14, 114 },
		{ -180, 90 }, { 104, 60 }, { -62, -30 }, { 208, -40 }, { -75, 110 }
	};
	for (int ai = 1; ai <= PARTNER_FAMILIES; ++ai) {
		if (!partner_open(ai) || find(ai)) continue;
		int i = W.n >= 2 ? W.n - 2 : 0;
		if (i < (int)(sizeof spots / sizeof spots[0])) add(ai, spots[i]);
	}
	den.news = 220;
	den.guide = profile.pond == 2;
	den.bank = false;
	W.heart = sprite_get(SPR_ATTACK, BN6_BATTLE_ROLL);
	anim_play(&W.toy, sprite_get(SPR_OBJECT, 2), 0);
	anim_play(&W.glint, sprite_get(SPR_HIT, BN6_FX_SPARKLE), 8);
}

int den_nearest(void) { return W.nearest; }

int den_trait(int ai) {
	if (ai == 1) return DEN_BUILDER;
	if (ai == 23) return DEN_DANCER;
	return ai % 5;
}

static bool grass(Point p) {
	/* The core draws the speaker below us. Leave its face clear. */
	if (abs(p.u - DEN_JUKE_X - DEN_JUKE_Y) < 33 && p.v < (DEN_JUKE_Y - DEN_JUKE_X) / 2 + 12) return false;
	return abs(p.u) < 300 && abs(p.v) < 126 &&
		den_floor((p.u / 2 - p.v) >> 3, (p.u / 2 + p.v) >> 3);
}

/* Find a patch of open grass beside the caller, even on the bank.
 * A whistle seats friends in a loose circle around him. */
static Point beside(Point p, int k) {
	static const Point offsets[] = { { 42, 4 }, { -43, 4 }, { 12, 39 }, { -14, -38 }, { 72, -28 }, { -78, 35 } };
	int n = (int)(sizeof offsets / sizeof offsets[0]);
	for (int j = 0; j < n; ++j) {
		Point d = offsets[(j + k) % n];
		Point q = { p.u + d.u, p.v + d.v };
		if (grass(q)) return q;
	}
	return (Point){ p.u * 3 / 4, p.v / 2 };
}

void den_stop_play(void) {
	den.guide = false;
	W.fetch = W.lead = W.gathering = 0;
}

void den_whistle(void) {
	den_stop_play();
	W.gathering = 215;
	Point p = player();
	/* Only the closest friends join the circle. Others keep playing
	 * at the far end of the meadow. */
	for (int i = 0; i < W.n; ++i) W.pet[i].called = false;
	/* Save a place by the speaker for the favourite, even if it
	 * is coming from the other end of the meadow. */
	Resident *fan = den.concert ? find(den.ai) : NULL;
	int reserved = fan ? fan->pos.u < p.u : -1;
	for (int i = 0; i < 5; ++i) {
		if (i == reserved) continue;
		Resident *r = NULL;
		for (int j = 0; j < W.n; ++j) {
			Resident *a = &W.pet[j];
			if (a == fan) continue;
			if (!a->called && (!r || dist(p, a->pos) < dist(p, r->pos))) r = a;
		}
		if (!r) break;
		r->called = true;
		r->to = beside(p, i);
		r->wait = i * 4;
		r->nap = false;
	}
}

void den_walk_play(int ai) {
	den.guide = false;
	Resident *r = find(ai);
	if (!r) return;
	W.fetch = 0;
	if (!den.concert) W.gathering = 0;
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
	/* A fan hurries through a crowd. The other residents still
	 * give it the full space and move out of its way. */
	int weight = den.concert && r->ai == den.ai ? 1 : 32;
	int score = dist(best, r->to) + weight * crowd(r, best, p);
	for (int dy = -1; dy <= 1; ++dy) {
		for (int dx = -1; dx <= 1; ++dx) {
			Point q = { r->pos.u + dx, r->pos.v + dy };
			if (!grass(q)) continue;
			int n = dist(q, r->to) + weight * crowd(r, q, p);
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

static void destination(Resident *r, int k, Point p) {
	/* Places to visit, from the water's edge to the flower beds. */
	static const Point spots[] = {
		{ -126, 48 }, { 6, -23 }, { 166, 42 }, { -196, -18 }, { -44, 72 },
		{ 145, -46 }, { -12, 36 }, { -84, -28 }, { 86, 20 }, { -154, 12 }
	};
	int t = ++r->activity + r->ai * 3;
	r->to = spots[t % (int)(sizeof spots / sizeof spots[0])];
	if (W.n > 6 && (t % 4 || dist(r->pos, r->home) > 160 * 160))
		r->to = t % 3 ? beside(r->home, t) : r->home;
	if (!grass(r->to)) r->to = r->home;
	int trait = den_trait(r->ai);
	r->nap = W.time > 220 && t % (trait == DEN_SLEEPY ? 3 : 7) == 0;
	if (trait == DEN_DANCER && !r->nap) r->joy = 64;
	if (trait == DEN_BUILDER && t % 3 == 0) r->to = (Point){ -50, -20 };
	if (trait == DEN_CURIOUS && t % 4 == 1) r->to = beside(p, k);
	r->wait = r->nap ? 184 : 25 + t * 7 % 53;
	/* Sometimes a resident goes to a friend instead. */
	if ((t % 4 == 2 || (trait == DEN_SOCIAL && t % 2)) && W.n > 1) {
		Point friend = W.pet[(k + 1) % W.n].pos;
		if (W.n <= 6 || dist(friend, r->home) < 112 * 112) r->to = beside(friend, 1);
	}
}

static void pond_guest(Resident *r, Point p) {
	Point seat = { r->ai == profile.host ? -62 : 46, -23 };
	/* Come round the front of MegaMan to reach the opposite bank. */
	bool crossing = (seat.u - p.u) * (r->pos.u - p.u) < 0;
	if (crossing && r->pos.v < p.v + 36) r->to = (Point){ r->pos.u, p.v + 40 };
	else if (crossing || abs(r->pos.u - p.u) < 30) r->to = (Point){ seat.u, p.v + 40 };
	else r->to = seat;
	r->nap = false;
	if (den.pulse || den.smile) r->joy = 70;
	if (!step(r, p)) r->left = r->ai != profile.host;
}

static void wander(Resident *r, int k, Point p) {
	if (den.guide && r->ai == profile.host) {
		r->to = W.time < 80 ? beside(p, 0) : (Point){ -58, -24 };
		if (W.time < 80 || W.time % 90 < 15) r->joy = 48;
		step(r, p);
		if (W.time > 340) den.guide = false;
		return;
	}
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
	if (W.gathering && r->called) {
		r->left = r->pos.u > p.u;
		r->wait = 90;
		r->joy = 58;
		return;
	}
	destination(r, k, p);
}

static void follow(Resident *r, Point p) {
	r->to = beside(p, r->pos.u < p.u);
	r->left = r->pos.u > p.u;
	for (int k = 0; k < (den.concert ? 4 : 2); ++k)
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
	if (W.gathering && !den.concert) --W.gathering;
	if (W.fetch && W.flight) --W.flight;
	anim_update(&W.toy);
	if (W.time % 73 == 0 || (den.game && (den.phase == 22 || den.pulse == 24))) anim_play(&W.glint, W.glint.spr, 8);
	anim_update(&W.glint);
	Point p = player();
	den.cabinet = abs(p.u - DEN_JUKE_X - DEN_JUKE_Y) < 36 && abs(p.v - (DEN_JUKE_Y - DEN_JUKE_X) / 2) <= 23;
	if (!den.cabinet) den.dancer = 0;
	den_pond_frame(p.u, p.v);
	int best = NEARBY * NEARBY;
	W.nearest = 0;
	for (int k = 0; k < W.n; ++k) {
		Resident *r = &W.pet[k];
		anim_update(&r->anim);
		if (r->joy) --r->joy;
		if (den.game && (r->ai == 1 || r->ai == 23)) pond_guest(r, p);
		else if (r->ai == W.fetch) fetch(r, p);
		else if (r->ai == W.lead) follow(r, p);
		else wander(r, k, p);
		int d = dist(p, r->pos);
		if (den.concert && r->ai == den.ai && d < 85 * 85) den_music_remember();
		if ((!W.fetch || W.fetch == r->ai) && d < best) { best = d; W.nearest = r->ai; }
	}
}

static void draw_pet(const Resident *r, int u, int v) {
	int x = u + r->pos.u, y = v + r->pos.v;
	if (abs(x - P.core_x - 120) > 170 || abs(y - P.core_y - 80) > 150) return;
	int t = r->joy % 20, h = r->joy >= 40 ? t * (20 - t) / 9 : 0;
	if (den.concert) {
		t = (den.beat + 4 * (r->ai % 3)) % 28;
		int bounce = r->ai == den.ai ? 11 + den.loud / 26 : r->called ? 2 + den.loud / 64 : 0;
		h = t * (28 - t) * bounce / 196;
	}
	if (W.fetch == r->ai) h = (r->step / 3 % 5) * 2;
	const PartnerTrip *trip = &partner_run()->family[r->ai];
	SDL_Color shade = rgba(24, 78, 55, 116);
	fill_rect(x - 9, y - 2, 18, 4, shade);
	fill_rect(x - 6, y - 3, 12, 1, shade);
	fill_rect(x - 6, y + 2, 12, 1, shade);
	bool flip = r->ai == 1 ? r->left : !r->left;
	anim_draw(&r->anim, x, y - h, flip, trip->form, r->ai == 1 ? 0 : FX_HALF);
	if (den.concert && r->ai == den.ai) {
		int t0 = den.beat % 52;
		sprite_draw_frame(W.heart, 4, 0, x + 10, y - 22 - h - t0 / 4, false, 0, FX_HALF);
		if (t0 >= 18) sprite_draw_frame(W.heart, 4, 0, x - 9, y - 20 - h - (t0 - 18) / 2, false, 0, FX_HALF);
	} else if (!den.concert && r->joy) sprite_draw_frame(W.heart, 4, 0, x + 10, y - 24 - (80 - r->joy) / 5, false, 0, FX_HALF);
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
	if (den.concert) {
		look_panel(x - 191, y, 189, 14);
		look_text(x - 120, y + 1, den.playing->title, LOOK_TEXT, LOOK_PANEL_SHADE, TEXT_CENTER);
		if (den.turns) {
			look_arrow(x - 190, y + 3, false);
			look_arrow(x - 58, y + 3, true);
		}
		look_hint(x - 47, y + 3, "B", "STOP");
		return;
	}
	if (den.game) return;
	const char *action = den.cabinet ? "JUKEBOX" : den.bank ? den_pond_label() : (W.fetch || !W.nearest) ? "CALL" : W.lead == W.nearest ? "FETCH" : "PET";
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
	den_music_station(u + DEN_JUKE_X + DEN_JUKE_Y, v + (DEN_JUKE_Y - DEN_JUKE_X) / 2, W.time);
	den_pond_draw(u, v, &W.toy, &W.glint);
	const Resident *order[RESIDENTS];
	for (int k = 0; k < W.n; ++k) {
		int i = k;
		while (i && order[i - 1]->pos.v > W.pet[k].pos.v) { order[i] = order[i - 1]; --i; }
		order[i] = &W.pet[k];
	}
	for (int k = 0; k < W.n; ++k) draw_pet(order[k], u, v);
	hints(P.core_x + 240, P.core_y + 2);
	den_pond_hints(P.core_x, P.core_y);
	gfx_clip(NULL);
}
