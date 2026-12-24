/* Companions move in the clearing's screen plane. MegaMan walks the
 * game's own map. Nothing here rolls the run's RNG or steers his feet. */
#include "den.h"

#include <stdlib.h>
#include "audio.h"
#include "bn6.h"
#include "bn6_fields.h"
#include "bn6_families.h"
#include "bn6_expression.h"
#include "capsule.h"
#include "controls_prompt.h"
#include "den_game.h"
#include "den_habitat.h"
#include "den_motion.h"
#include "director_hold.h"
#include "emu.h"
#include "hp_garden.h"
#include "pet_look.h"
#include "platform.h"
#include "save.h"

enum { RESIDENTS = PARTNER_FAMILIES, NEARBY = 54, TOSS = 36 };
typedef DenPoint Point;
typedef struct {
	DenMotion motion;
	Point pos, to, home;
	DenTrail trail;
	int ai, wait, joy, activity, visit, reply, reaction, meeting;
	bool left, nap, called, noticed;
} Resident;

static struct {
	Resident pet[RESIDENTS];
	int n, lead, nearest, time, gathering;
	Sprite *heart;
	Anim toy, glint;
	Point from, target, camera;
	int fetch, flight, patience;
	bool carrying, prompts;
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
	int wait = W.n == 1 ? 135 : W.n <= 3 ? W.n * 26 : 48 + W.n * 43 % 137;
	*r = (Resident){ .ai = ai, .pos = p, .home = den_home(ai), .to = p, .activity = W.n, .wait = wait, .left = p.u > -144 };
	den_motion_begin(&r->motion, ai);
}

void den_walk_begin(void) {
	W.n = W.time = W.lead = W.nearest = W.fetch = W.gathering = 0;
	if (!partner_next(0, 1, false)) return;
	int first = partner_open(partner_run()->active) ? partner_run()->active : 1;
	/* The travelling partner comes to greet MegaMan. Everyone keeps
	 * their own bed, even the one meeting him at the ring. */
	add(first, den_home(1));
	if (first != 1) add(1, (Point){ -42, 8 });
	if (first != RALLY) add(RALLY, den_home(RALLY));
	for (int ai = 1; ai <= PARTNER_FAMILIES; ++ai)
		if (den_lives_here(ai)) add(ai, den_home(ai));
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

/* Pets can cross the ring. Choose a place MegaMan can actually
 * approach when they settle down or come to a whistle. */
static bool can_rest(Point p) {
	return den_roam(p) && !hp_den_pad(p.u / 2 - p.v, p.u / 2 + p.v, true);
}

/* Find a patch of open grass beside the caller, even on the bank.
 * A whistle seats friends in a loose circle around him. */
static Point beside(Point p, int k) {
	static const Point offsets[] = { { 42, 4 }, { -43, 4 }, { 12, 39 }, { -14, -38 }, { 72, -28 }, { -78, 35 } };
	int n = (int)(sizeof offsets / sizeof offsets[0]);
	for (int j = 0; j < n; ++j) {
		Point d = offsets[(j + k) % n];
		Point q = { p.u + d.u, p.v + d.v };
		if (can_rest(q)) return q;
	}
	return p;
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
		r->trail.left = 0;
		r->visit = r->reply = r->meeting = 0;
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
	r->trail.left = 0;
	r->visit = r->reply = r->meeting = 0;
	r->reaction = DEN_DELIGHT;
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
	if (!r || ai != W.lead) { den_walk_play(ai); partner_care(ai, CARE_PET); return; }
	Point p = player();
	int dir = p.u > 0 ? -1 : 1;
	W.from = p;
	r->trail.left = 0;
	W.target = (Point){ p.u + dir * 90, p.v / 2 + 16 };
	if (!can_rest(W.target)) W.target = beside(p, dir < 0);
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

/* Only Piranha can cross the shallows. Include the stepped edge
 * where the floor rounds to whole tiles. MegaMan's map stays intact. */
static bool shallows(const Resident *r, Point q) {
	return r->ai == SCHOOL && (den_water(q.u, q.v) || den_land(q.u, q.v) == DEN_LAKE);
}

static int crowd_near(const Point *near, int nn, Point q) {
	int cost = 0;
	for (int k = 0; k < nn; ++k) {
		int du = abs(q.u - near[k].u), dv = abs(q.v - near[k].v);
		if (du < 35 && dv < 32) cost += (35 - du) * (32 - dv);
	}
	return cost;
}

static Point footfall(const Resident *r, Point p) {
	Point best = r->pos;
	/* Give a chasing pet the same right of way as a fan coming
	 * to dance. Otherwise a wanderer at the landing can pin it
	 * just outside handoff range while it brings the toy back. */
	bool priority = r->ai == W.fetch || (den.concert && r->ai == den.ai);
	/* Leave a crowded bank as soon as the swim is over. Otherwise
	 * crowd avoidance can keep the fish out in the water forever. */
	int weight = shallows(r, r->pos) && !den_roam(r->pos) ? 0 : priority ? 1 : 32;
	Point near[RESIDENTS + 1];
	int nn = 0;
	if (weight) {
		if (abs(best.u - p.u) < 36 && abs(best.v - p.v) < 33) near[nn++] = p;
		for (int k = 0; k < W.n; ++k) {
			if (&W.pet[k] == r) continue;
			Point a = W.pet[k].pos;
			if (abs(best.u - a.u) < 36 && abs(best.v - a.v) < 33) near[nn++] = a;
		}
	}
	int score = dist(best, r->to) + weight * crowd_near(near, nn, best);
	for (int dy = -1; dy <= 1; ++dy) {
		for (int dx = -1; dx <= 1; ++dx) {
			if (!dx && !dy) continue;
			Point q = { r->pos.u + dx, r->pos.v + dy };
			if (!den_roam(q) && !shallows(r, q)) continue;
			int n = dist(q, r->to) + (nn ? weight * crowd_near(near, nn, q) : 0);
			if (n < score) { score = n; best = q; }
		}
	}
	return best;
}

static bool step(Resident *r, Point p) {
	Point best = r->pos;
	if (r->trail.left && dist(r->to, r->trail.goal) > 48 * 48) r->trail.left = 0;
	if (!r->trail.left || !den_follow(&r->trail, &best)) best = footfall(r, p);
	if (best.u != r->pos.u) r->left = best.u < r->pos.u;
	if (!dist(best, r->pos)) return dist(best, r->to) > 36 * 36 && den_route(&r->trail, best, r->to);
	r->pos = best;
	return true;
}

/* A pause within a stride is not an arrival. Still test grass and
 * the space around each footfall, even for the fastest dash. */
static bool travel(Resident *r, Point p, int pace) {
	if (!dist(r->pos, r->to)) return false;
	if (pace == DEN_ROAM && den_stationary(r->ai)) {
		if (can_rest(r->pos)) return false;
		pace = DEN_COME;
	}
	if (!r->motion.stride && !r->trail.left && !dist(footfall(r, p), r->pos)) {
		if (dist(r->pos, r->to) <= 36 * 36 || !den_route(&r->trail, r->pos, r->to)) return false;
	}
	int n = den_stride(&r->motion, pace);
	for (int i = 0; i < n; ++i) {
		if (step(r, p)) continue;
		r->motion.travelling = i > 0;
		return i > 0;
	}
	return true;
}

static void fetch(Resident *r, Point p) {
	/* A missed throw or a crowded shore must never strand a resident. */
	if (!--W.patience) { W.fetch = W.lead = 0; return; }
	r->to = W.carrying ? beside(p, r->pos.u < p.u) : W.target;
	travel(r, p, DEN_FETCH);
	if (W.flight) return;
	if (!W.carrying && dist(r->pos, W.target) < 35 * 35) {
		W.carrying = true;
		r->joy = 36;
	} else if (W.carrying && dist(r->pos, p) < 64 * 64) {
		W.fetch = 0;
		partner_care(r->ai, CARE_FETCH);
		r->reaction = DEN_DELIGHT;
		r->joy = 80;
		audio_sfx(SFX_RECOVER);
	}
}

/* Neighbours share their corner of the garden. A visitor stops beside
 * the other family, then makes its way back to its own clearing. */
static Point visit(Resident *r, int t) {
	const Resident *friend = NULL;
	for (int i = 0; i < W.n; ++i) {
		const Resident *other = &W.pet[(i + t) % W.n];
		if (other == r || dist(r->home, other->pos) > 140 * 140) continue;
		friend = other;
		if (den_native(other->ai) == den_native(r->ai)) break;
	}
	if (!friend) return beside(r->home, t);
	r->visit = friend->ai;
	return beside(friend->pos, friend->pos.u > r->home.u);
}

/* Follow a shore, ride the wind along the ridge or stop beneath the
 * nearest canopy. With a single family even a short branch has a visit
 * to make. The player's calls always take precedence. */
static Point outing(const Resident *r, int t) {
	enum DenLand land = den_native(r->ai);
	Point q = r->home;
	if (land == DEN_TIDE) {
		q.u = q.u < -90 ? -108 : q.u + (t % 2 ? 26 : -26);
		while (q.v < -80 && den_roam((Point){ q.u, q.v + 8 })) q.v += 4;
	} else if (land == DEN_SKY) {
		q.u += q.u < 152 ? 72 : -72;
		q.v += 16;
	} else {
		const DenLandmark *near = NULL;
		for (int i = 0; den_landmark(i); ++i) {
			const DenLandmark *m = den_landmark(i);
			if (m->land != land || dist(m->foot, q) > 112 * 112) continue;
			if (!near || dist(m->foot, q) < dist(near->foot, q)) near = m;
		}
		if (near) return beside(near->foot, t % 2);
		return beside(q, t);
	}
	return can_rest(q) ? q : beside(r->home, t);
}

static void destination(Resident *r, int k, Point p) {
	int t = ++r->activity + r->ai * 3, trait = den_trait(r->ai);
	r->to = r->home;
	r->nap = W.time > 220 && t % (trait == DEN_SLEEPY ? 3 : 7) == 0;
	if (den_stationary(r->ai) && can_rest(r->pos)) {
		r->to = r->pos;
		r->wait = r->nap ? 184 : 135 + t * 7 % 91;
		if (!r->nap) r->reaction = DEN_NOTICE;
		return;
	}
	if (t % 3 && dist(r->home, r->pos) < 144 * 144) {
		r->to = outing(r, t);
		if (t % 4 == 2 || (trait == DEN_SOCIAL && t % 2)) r->to = visit(r, t);
		if (trait == DEN_CURIOUS && t % 4 == 1 && dist(p, r->home) < 104 * 104) r->to = beside(p, k);
		if (r->ai == DIG && t % 2) r->to = (Point){ -50, -20 };
	}
	if (!can_rest(r->to)) r->to = r->home;
	if (r->ai == SCHOOL && t % 3 == 1 && !r->nap) {
		r->visit = 0;
		r->to = (Point){ -64, -96 };
	}
	if (trait == DEN_DANCER && !r->nap) r->joy = 64;
	r->wait = r->nap ? 184 : 25 + t * 7 % 53;
}

/* SELECT is a shortcut to the same Play option on a resident's
 * card. Fetch, the cabinet and the bank keep their own controls. */
int den_near_game(void) {
	if (W.fetch || den.cabinet || den.bank || !den_game_name(W.nearest)) return 0;
	return W.nearest;
}

/* A visitor turns to the friend it actually reached. Give the
 * neighbour a moment to notice before it answers. */
static bool hello(Resident *r) {
	Resident *other = find(r->visit);
	r->visit = 0;
	if (!other || other->nap || !other->wait || other->ai == W.lead) return false;
	if (dist(r->pos, other->pos) > 62 * 62 || !can_rest(r->pos)) return false;
	r->left = r->pos.u > other->pos.u;
	other->left = !r->left;
	r->reaction = DEN_NOTICE;
	r->meeting = other->meeting = 56;
	other->reply = 14;
	r->wait = 64;
	if (other->wait < 64) other->wait = 64;
	return true;
}

static void pause_here(Resident *r, Point p) {
	if (!--r->wait) r->nap = false;
	if (r->nap || r->meeting) return;
	if (!den_stationary(r->ai) && crowd(r, r->pos, p)) step(r, p);
	else if (dist(p, r->pos) < 90 * 90) r->left = r->pos.u > p.u;
}

static void wander(Resident *r, int k, Point p) {
	if (den.guide && r->ai == profile.host) {
		r->to = W.time < 80 ? beside(p, 0) : (Point){ -58, -24 };
		if (W.time < 80 || W.time % 90 < 15) r->joy = 48;
		if (W.time == 178) r->reaction = DEN_DEMO;
		step(r, p);
		if (W.time > 340) den.guide = false;
		return;
	}
	if (r->wait > 0) {
		pause_here(r, p);
		return;
	}
	bool called = W.gathering && r->called;
	if (travel(r, p, called ? DEN_COME : DEN_ROAM)) return;
	if (called) {
		r->left = r->pos.u > p.u;
		r->wait = W.gathering;
		r->joy = 58;
		r->reaction = DEN_NOTICE;
		return;
	}
	if (r->visit && hello(r)) return;
	/* Dip at the turn and swim back to a reachable patch on the bank.
	 * A whistle, a pat or a throw can take over on any stroke. */
	if (shallows(r, r->pos) && !den_roam(r->pos)) {
		r->to = r->to.u == -64 && r->to.v == -96 ? (Point){ -12, -84 } : (Point){ -110, -112 };
		r->reaction = DEN_NOTICE;
		return;
	}
	destination(r, k, p);
	if (!can_rest(r->pos)) {
		r->wait = 0;
		r->nap = false;
	}
}

static void follow(Resident *r, Point p) {
	r->to = beside(p, r->pos.u < p.u);
	if (!travel(r, p, den.concert ? DEN_FAN : DEN_FOLLOW)) r->left = r->pos.u > p.u;
}

static void respond(Resident *r, int d) {
	if (r->meeting) --r->meeting;
	if (r->reply && !--r->reply) r->reaction = DEN_NOTICE;
	/* One look on approach, with room to walk around the same friend
	 * without starting the pose over on the edge of petting range. */
	if (d > 85 * 85) r->noticed = false;
	if (!r->noticed && d < NEARBY * NEARBY && !r->nap && r->wait && !r->reaction && !r->meeting) {
		r->noticed = true;
		r->reaction = DEN_NOTICE;
	}
	den_motion_frame(&r->motion, r->nap, r->reaction);
	r->reaction = DEN_QUIET;
}

/* A threaded core may already be on the next frame when we draw.
 * Take this frame's camera with its residents, even in a quiet garden. */
static void read_camera(void) {
	uint32_t cam = emu_read32(BN6_TOOLKIT + BN6_TOOLKIT_CAMERA);
	if (cam < BN6_EWRAM || cam > BN6_EWRAM_END - 80) return;
	int x = (int32_t)emu_read32(cam + BN6_CAMERA_RENDER_X) >> 16;
	int y = (int32_t)emu_read32(cam + BN6_CAMERA_RENDER_Y) >> 16;
	W.camera = (Point){ x + y, (y - x) / 2 };
	/* The clearing fades in before MegaMan's link finishes. */
	den.visible = !bn6_screen_faded();
}

void den_walk_frame(void) {
	if (den.up || den.game) return;
	read_camera();
	bool departing = emu_read8(BN6_WARP_PENDING) != 0;
	W.prompts = den.concert || !bn6_held();
	if (departing) return;   /* leave the residents on the lawn through the beam */
	W.time = (W.time + 1) % 100000;
	if (W.gathering && !den.concert) --W.gathering;
	if (W.fetch && W.flight) --W.flight;
	anim_update(&W.toy);
	if (W.time % 73 == 0) anim_play(&W.glint, W.glint.spr, 8);
	anim_update(&W.glint);
	Point p = player();
	den.cabinet = abs(p.u - DEN_JUKE_X - DEN_JUKE_Y) < 36 && abs(p.v - (DEN_JUKE_Y - DEN_JUKE_X) / 2) <= 23;
	if (!den.cabinet) den.dancer = 0;
	den_pond_frame(p.u, p.v);
	int best = NEARBY * NEARBY;
	W.nearest = 0;
	for (int k = 0; k < W.n; ++k) {
		Resident *r = &W.pet[k];
		if (r->joy) --r->joy;
		if (r->ai == W.fetch) fetch(r, p);
		else if (r->ai == W.lead) follow(r, p);
		else wander(r, k, p);
		int d = dist(p, r->pos);
		respond(r, d);
		if (den.concert && r->ai == den.ai && d < 85 * 85) den_music_remember();
		if ((!W.fetch || W.fetch == r->ai) && d < best) { best = d; W.nearest = r->ai; }
	}
}

static void ready_star(const Resident *r, int x, int y) {
	int phase = (W.time + r->ai * 9) % 70;
	if (phase >= 36 || !partner_ready(r->ai, den_goal(r->ai))) return;
	int f = phase / 3;
	Sprite *star = sprite_get(SPR_HIT, BN6_FX_SPARKLE);
	if (f < sprite_frame_count(star, 8)) sprite_draw_frame(star, 8, f, x - 12, y - 25, false, 0, FX_HALF);
}

static void footprint(const Resident *r, int x, int y, int h) {
	if (shallows(r, r->pos)) {
		int t = r->motion.clock % 24;
		SDL_Color water = rgba(188, 246, 254, 200 - 7 * t);
		int w = 5 + t / 2;
		SDL_Rect rs[3] = {
			{ x - w, y, 4, 1 },
			{ x + w - 4, y, 4, 1 },
			{ x - w / 2, y + 2 + t / 8, w, 1 },
		};
		fill_rects(rs, 3, water);
		return;
	}
	int w = 9 - (h > 12 ? 3 : h / 4);
	SDL_Color shade = rgba(24, 78, 55, 116);
	SDL_Rect rs[3] = {
		{ x - w, y - 2, 2 * w, 4 },
		{ x - w + 3, y - 3, 2 * w - 6, 1 },
		{ x - w + 3, y + 2, 2 * w - 6, 1 },
	};
	fill_rects(rs, 3, shade);
}

static void draw_pet(const Resident *r, int u, int v) {
	int x = u + r->pos.u, y = v + r->pos.v;
	if (abs(x - P.core_x - 120) > 155 || abs(y - P.core_y - 80) > 130) return;
	int h = r->motion.lift;
	if (den.concert) {
		int t = (den.beat + 4 * (r->ai % 3)) % 28;
		int bounce = r->ai == den.ai ? 11 + den.loud / 26 : r->called ? 2 + den.loud / 64 : 0;
		h += t * (28 - t) * bounce / 196;
	} else if (r->joy >= 40 && !r->motion.stride) {
		int t = r->joy % 20;
		h += t * (20 - t) / (den_stationary(r->ai) ? 42 : 16);
	}
	footprint(r, x, y, h);
	int pal = virus_palette(r->ai, partner_form_now(r->ai));
	den_motion_draw(&r->motion, x, y - h, r->left, pal);
	if (den.concert && r->ai == den.ai) {
		int t0 = den.beat % 52;
		sprite_draw_frame(W.heart, 4, 0, x + 10, y - 22 - h - t0 / 4, false, 0, FX_HALF);
		if (t0 >= 18) sprite_draw_frame(W.heart, 4, 0, x - 9, y - 20 - h - (t0 - 18) / 2, false, 0, FX_HALF);
	} else if (!den.concert && r->joy) sprite_draw_frame(W.heart, 4, 0, x + 10, y - h - 24 - (80 - r->joy) / 5, false, 0, FX_HALF);
	else if (r->nap) look_caps(x + 6, y - 28 - W.time / 5 % 15, "Z", LOOK_PAGE, LOOK_GREEN_LO);
	if (!den.concert && !den.game) ready_star(r, x, y - h);
	if (W.fetch == r->ai && W.carrying) anim_draw(&W.toy, x + (r->left ? -12 : 12), y - 10 - h, false, 0, FX_HALF);
}

static void lights(int u, int v) {
	for (int i = 0; den_landmark(i); ++i) {
		const DenLandmark *m = den_landmark(i);
		int x = u + m->foot.u, y = v + m->foot.v;
		if (abs(x - P.core_x - 120) > 148 || abs(y - P.core_y - 80) > 130) continue;
		int t = W.time + i * 33;
		if (m->land == DEN_COAL) {
			sprite_draw_frame(sprite_get(SPR_OBJECT, BN6_FLAME_SPRITE), 0, t / 5 % 4, x + 7, y - 22, false, 0, FX_HALF);
		} else {
			int frame = t % (m->land == DEN_SHADE ? 101 : 177) / 3;
			if (frame >= 16) continue;
			Sprite *star = sprite_get(SPR_HIT, BN6_FX_SPARKLE);
			int dx = t / 101 * 13 % 34 - 17, dy = m->land == DEN_ROCK ? 19 : 21 + frame;
			if (frame < sprite_frame_count(star, 8)) sprite_draw_frame(star, 8, frame, x + dx, y - dy, false, 0, FX_HALF);
		}
	}
}

static void scenery(int u, int v) {
	lights(u, v);
	if (!W.glint.done) anim_draw(&W.glint, u + W.time / 73 * 41 % 124 - 52, v - 68 - W.time / 73 * 17 % 35, false, 0, 0);
	if (!W.fetch || W.carrying) return;
	int a = W.flight, b = TOSS - a;
	int x = (W.from.u * a + W.target.u * b) / TOSS, y = (W.from.v * a + W.target.v * b) / TOSS;
	anim_draw(&W.toy, u + x, v + y - a * (b + 6) / 11, false, 0, FX_HALF);
}

static void hints(int x, int y) {
	if (den.concert) {
		int w = control_hint_width(BTN_B, "STOP");
		int left = x - 176, span = 156 - w;
		int over = look_text_width(den.playing->title) - span;
		look_panel(x - 191, y, 189, 16);
		if (over <= 0) look_text(left + span / 2, y + 2, den.playing->title, LOOK_TEXT, LOOK_PANEL_SHADE, TEXT_CENTER);
		else {
			int scroll = W.time / 3 % (over + 44) - 22;
			SDL_Rect title = { left, y, span, 16 };
			gfx_clip(&title);
			look_text(left - (scroll < 0 ? 0 : scroll > over ? over : scroll), y + 2, den.playing->title, LOOK_TEXT, LOOK_PANEL_SHADE, TEXT_LEFT);
			gfx_clip(NULL);
		}
		if (den.turns) {
			look_arrow(x - 188, y + 4, false);
			look_arrow(x - w - 18, y + 4, true);
		}
		control_hint(x - w - 6, y + 2, BTN_B, "STOP");
		return;
	}
	if (den.game) return;
	const char *action = den.cabinet ? "JUKEBOX" : den.bank ? den_pond_label() : (W.fetch || !W.nearest) ? "CALL" : W.lead == W.nearest ? "FETCH" : "PET";
	int w = control_hint_width(BTN_A, action), l = control_hint_width(BTN_L, "CARD"), r = control_hint_width(BTN_R, "EXIT");
	int play = den_near_game() ? control_hint_width(BTN_SELECT, "PLAY") : 0;
	bool can_play = play && w + l + play + 22 <= 190;
	bool exit_fits = !can_play && w + l + r + 22 <= 190;
	int width = w + l + 15 + (can_play ? play + 7 : exit_fits ? r + 7 : 0);
	x -= width + 2;
	look_panel(x, y, width, 16);
	control_hint(x + 4, y + 2, BTN_A, action);
	control_hint(x + w + 11, y + 2, BTN_L, "CARD");
	if (can_play) control_hint(x + w + l + 18, y + 2, BTN_SELECT, "PLAY");
	else if (exit_fits) control_hint(x + w + l + 18, y + 2, BTN_R, "EXIT");
}

void den_walk_describe(FILE *f) {
	for (int i = 0; i < W.n; ++i) {
		const Resident *r = &W.pet[i];
		const DenMotion *m = &r->motion;
		fprintf(f, "resident%d at %d %d %s pose %d frame %d part %d stride %d lift %d nap %d swim %d\n",
			r->ai, r->pos.u, r->pos.v, r->left ? "left" : "right", m->body.anim, m->body.frame,
			m->part.spr ? m->part.anim : -1, m->stride, m->lift, r->nap, shallows(r, r->pos));
	}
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
	if (W.prompts) {
		if (!capsule_alerts()) hints(P.core_x + 240, P.core_y + 2);   /* (an Emblem's notice takes the same corner) */
		den_pond_hints(P.core_x, P.core_y);
	}
	gfx_clip(NULL);
}
