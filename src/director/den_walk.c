/* Companions move in the clearing's screen plane. MegaMan walks the
 * game's own map. Nothing here rolls the run's RNG or steers his feet. */
#include "den.h"

#include <stdlib.h>
#include "audio.h"
#include "bn6.h"
#include "bn6_fields.h"
#include "bn6_families.h"
#include "bn6_expression.h"
#include "controls_prompt.h"
#include "den_game.h"
#include "den_habitat.h"
#include "director_hold.h"
#include "emu.h"
#include "hp_garden.h"
#include "pet_look.h"
#include "platform.h"
#include "save.h"

enum { RESIDENTS = PARTNER_FAMILIES, NEARBY = 54, TOSS = 36 };
typedef DenPoint Point;
typedef struct {
	Anim anim;
	Point pos, to, home;
	DenTrail trail;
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
	*r = (Resident){ .ai = ai, .pos = p, .home = den_home(ai), .to = p, .activity = W.n, .wait = W.n == 1 ? 135 : W.n == 2 ? 52 : 78 + ai * 17 % 120, .left = p.u > -144 };
	anim_play(&r->anim, sprite_get(SPR_VIRUS, ai), 0);
}

void den_walk_begin(void) {
	W.n = W.time = W.lead = W.nearest = W.fetch = W.gathering = 0;
	if (!partner_next(0, 1, false)) return;
	int first = partner_open(partner_run()->active) ? partner_run()->active : 1;
	/* The travelling partner comes to greet MegaMan. Everyone keeps
	 * their own bed, even the one meeting him at the ring. */
	add(first, den_home(1));
	if (first != 1) add(1, (Point){ -42, 8 });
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

static bool step(Resident *r, Point p) {
	Point best = r->pos;
	/* Give a chasing pet the same right of way as a fan coming
	 * to dance. Otherwise a wanderer at the landing can pin it
	 * just outside handoff range while it brings the toy back. */
	bool priority = r->ai == W.fetch || (den.concert && r->ai == den.ai);
	if (r->trail.left && dist(r->to, r->trail.goal) > 48 * 48) r->trail.left = 0;
	if (r->trail.left && den_follow(&r->trail, &r->pos)) {
		if (best.u != r->pos.u) r->left = r->pos.u < best.u;
		++r->step;
		return true;
	}
	Point aim = r->to;
	int weight = priority ? 1 : 32;
	int score = dist(best, aim) + weight * crowd(r, best, p);
	for (int dy = -1; dy <= 1; ++dy) {
		for (int dx = -1; dx <= 1; ++dx) {
			Point q = { r->pos.u + dx, r->pos.v + dy };
			if (!den_roam(q)) continue;
			int n = dist(q, aim) + weight * crowd(r, q, p);
			if (n < score) { score = n; best = q; }
		}
	}
	if (best.u != r->pos.u) r->left = best.u < r->pos.u;
	if (!dist(best, r->pos)) return dist(best, aim) > 36 * 36 && den_route(&r->trail, best, aim);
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
		partner_care(r->ai, CARE_FETCH);
		r->joy = 80;
		audio_sfx(SFX_RECOVER);
	}
}

/* Neighbours share their corner of the garden. A visitor stops beside
 * the other family, then makes its way back to its own clearing. */
static Point visit(const Resident *r, int t) {
	const Resident *friend = NULL;
	for (int i = 0; i < W.n; ++i) {
		const Resident *other = &W.pet[(i + t) % W.n];
		if (other == r || dist(r->home, other->pos) > 140 * 140) continue;
		friend = other;
		if (den_native(other->ai) == den_native(r->ai)) break;
	}
	if (!friend) return beside(r->home, t);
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
	if (t % 3 && dist(r->home, r->pos) < 144 * 144) {
		r->to = outing(r, t);
		if (t % 4 == 2 || (trait == DEN_SOCIAL && t % 2)) r->to = visit(r, t);
		if (trait == DEN_CURIOUS && t % 4 == 1 && dist(p, r->home) < 104 * 104) r->to = beside(p, k);
		if (r->ai == DIG && t % 2) r->to = (Point){ -50, -20 };
	}
	if (!can_rest(r->to)) r->to = r->home;
	r->nap = W.time > 220 && t % (trait == DEN_SLEEPY ? 3 : 7) == 0;
	if (trait == DEN_DANCER && !r->nap) r->joy = 64;
	r->wait = r->nap ? 184 : 25 + t * 7 % 53;
}

/* SELECT is a shortcut to the same Play option on a resident's
 * card. Fetch, the cabinet and the bank keep their own controls. */
int den_near_game(void) {
	if (W.fetch || den.cabinet || den.bank || !den_game_name(W.nearest)) return 0;
	return W.nearest;
}

/* A quick bow when petted. At the bank an invited host gives a
 * single demonstration, with no score or controls on the grass. */
static int visitor_pose(const Resident *r, bool greet) {
	const Anim *a = &r->anim;
	if (r->ai == MANOR && (greet || r->joy >= 60 || (den.guide && profile.host == r->ai && W.time > 178 && W.time < 201)))
		return BN6_CANDLE_BURN;
	if (r->ai == SCHOOL) {
		if (greet) return BN6_FISH_AIM;
		if (a->anim == BN6_FISH_AIM) return a->done ? BN6_FISH_RECOVER : BN6_FISH_AIM;
		if (a->anim == BN6_FISH_RECOVER && !a->done) return BN6_FISH_RECOVER;
	}
	if (r->ai == CASTLE) {
		if (greet || (a->anim == BN6_SWORD_LIFT && !a->done)) return BN6_SWORD_LIFT;
		if ((a->anim == BN6_SWORD_LIFT || a->anim == BN6_SWORD_HOLD) && r->joy >= 53) return BN6_SWORD_HOLD;
	}
	return 0;
}

static int greeting(const Resident *r) {
	const Anim *a = &r->anim;
	bool guide = den.guide && profile.host == r->ai && W.time == 178;
	if (r->ai == 1) {
		if (guide || (a->anim == BN6_MET_SWING && !a->done)) return BN6_MET_SWING;
		if (r->joy == 79) return BN6_MET_PEEK;
	} else if (r->ai == 23) {
		if (guide || r->joy == 79) return BN6_GUN_AIM;
		if (a->anim == BN6_GUN_AIM) return a->done ? BN6_GUN_REST : BN6_GUN_AIM;
		if (a->anim == BN6_GUN_REST && !a->done) return BN6_GUN_REST;
	} else return visitor_pose(r, guide || r->joy == 79);
	return 0;
}

/* A Mettaur actually pulls its helmet down for a nap. A whistle
 * interrupts the nap with the same peek as waking on its own. */
static void garden_pose(Resident *r) {
	Anim *a = &r->anim;
	int pose = greeting(r);
	if (r->ai == 1) {
		if (r->nap) {
			pose = a->anim == BN6_MET_COVER || (a->anim == BN6_MET_HIDE && a->done) ? BN6_MET_COVER : BN6_MET_HIDE;
		} else if (a->anim == BN6_MET_HIDE || a->anim == BN6_MET_COVER || (a->anim == BN6_MET_PEEK && !a->done)) {
			pose = BN6_MET_PEEK;
		}
	} else if (!den_game_name(r->ai)) return;
	if (pose != a->anim) anim_play(a, a->spr, pose);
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
	if (!can_rest(r->pos)) {
		r->wait = 0;
		r->nap = false;
	}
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
		anim_update(&r->anim);
		if (r->joy) --r->joy;
		if (r->ai == W.fetch) fetch(r, p);
		else if (r->ai == W.lead) follow(r, p);
		else wander(r, k, p);
		garden_pose(r);
		int d = dist(p, r->pos);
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

static void draw_pet(const Resident *r, int u, int v) {
	int x = u + r->pos.u, y = v + r->pos.v;
	if (abs(x - P.core_x - 120) > 170 || abs(y - P.core_y - 80) > 150) return;
	int t = r->joy % 20, h = r->joy >= 40 ? t * (20 - t) / 9 : 0;
	if (den.concert) {
		t = (den.beat + 4 * (r->ai % 3)) % 28;
		int bounce = r->ai == den.ai ? 11 + den.loud / 26 : r->called ? 2 + den.loud / 64 : 0;
		h = t * (28 - t) * bounce / 196;
	}
	if (!r->nap && !r->joy && !den.concert && den_native(r->ai) == DEN_SKY && !r->wait)
		h = 4 - abs(r->step % 32 - 16) / 4;
	if (W.fetch == r->ai) h = (r->step / 3 % 5) * 2;
	SDL_Color shade = rgba(24, 78, 55, 116);
	fill_rect(x - 9, y - 2, 18, 4, shade);
	fill_rect(x - 6, y - 3, 12, 1, shade);
	fill_rect(x - 6, y + 2, 12, 1, shade);
	bool flip = r->ai == 1 ? r->left : !r->left;
	int pal = virus_palette(r->ai, partner_form_now(r->ai));
	anim_draw(&r->anim, x, y - h, flip, pal, r->ai == DIG ? 0 : FX_HALF);
	if (r->ai == CASTLE) {
		int pose = BN6_BLADE_IDLE + r->anim.anim;
		int frame = pose == BN6_BLADE_IDLE ? W.time / 7 % 4 : r->anim.frame;
		sprite_draw_frame(r->anim.spr, pose, frame, x, y - h, flip, pal, FX_HALF);
	}
	if (den.concert && r->ai == den.ai) {
		int t0 = den.beat % 52;
		sprite_draw_frame(W.heart, 4, 0, x + 10, y - 22 - h - t0 / 4, false, 0, FX_HALF);
		if (t0 >= 18) sprite_draw_frame(W.heart, 4, 0, x - 9, y - 20 - h - (t0 - 18) / 2, false, 0, FX_HALF);
	} else if (!den.concert && r->joy) sprite_draw_frame(W.heart, 4, 0, x + 10, y - 24 - (80 - r->joy) / 5, false, 0, FX_HALF);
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
		hints(P.core_x + 240, P.core_y + 2);
		den_pond_hints(P.core_x, P.core_y);
	}
	gfx_clip(NULL);
}
