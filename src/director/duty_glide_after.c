/* What stays of the way home once Glide has left
 * (docs/game/friend-duties/the-way-home.md): whoever got home
 * beside him until he does, the player's own signs at the forks of that
 * layer, and Yai's marks on the map for its act. */
#include "duty_glide.h"

#include <stdlib.h>
#include <string.h>

#include "director_state.h"
#include "duty.h"
#include "flags.h"
#include "gfx.h"
#include "layer_objs.h"
#include "netmap.h"
#include "patrol_floor.h"
#include "pet_look.h"
#include "run.h"
#include "text.h"

/* friendship.duty[FRIEND_GLIDE].own: the run and the act it is about, what
 * it was worth and who came, the signs (a spot and a way, 9 bits each),
 * and how many walks it took */
enum { KEY, KEY_HI, WORTH, SIGNS, WALKS = 7 };
enum { ALL_ACT = 1, OPENED = 2, COUNT = 2, GROUP = 4 };

static uint8_t *own(void) { return friendship.duty[FRIEND_GLIDE].own; }

static uint16_t key(void) {
	uint32_t h = (run.seed ^ (uint32_t)(run.depth - layer_in_act(run.depth))) * 0x9E3779B1u;
	return (uint16_t)(h >> 16 | 1);
}

static bool this_act(void) {
	return friends_enabled() && run.side_kind == LAYER_NORMAL && (own()[KEY] | own()[KEY_HI] << 8) == key();
}

/* The layer they were on knows it from its own flag: a save from before
 * the scene knows nothing of it yet */
static bool here(void) { return this_act() && layer_in_act(run.depth) == 0 && flag_get(LAYER_RESCUE_WON_FLAG); }

bool glide_marked(void) { return here() || (this_act() && layer_in_act(run.depth) && own()[WORTH] & ALL_ACT); }
bool glide_opened(void) { return glide_marked() && own()[WORTH] & OPENED; }
int glide_last(void) { return (own()[WORTH] >> GROUP) - 1; }
int glide_last_walk(void) { return own()[WALKS]; }
bool glide_last_old(void) { return !(own()[WORTH] >> COUNT & 3); }

/* ---- the signs ---- */

static struct {
	uint32_t layer;
	int n, z[GLIDE_SIGNS];
	SDL_Point world[GLIDE_SIGNS], at[GLIDE_SIGNS];
	int8_t dx[GLIDE_SIGNS], dy[GLIDE_SIGNS];
} A;

void glide_keep(const GlideRound *g) {
	uint32_t bits = 0;
	int n = 0;
	for (int i = 0; g->real && i < g->map.spots && n < GLIDE_SIGNS; ++i)
		if (g->puzzle.sign[i] >= 0) bits |= (uint32_t)(i << 3 | g->puzzle.sign[i]) << 9 * n++;
	bool home = g->phase == ALL_HOME;
	uint8_t *o = own();
	o[KEY] = (uint8_t)key();
	o[KEY_HI] = (uint8_t)(key() >> 8);
	o[WORTH] = (uint8_t)((home ? ALL_ACT : 0) | (home && !g->walks ? OPENED : 0) | n << COUNT | (g->group + 1) << GROUP);
	for (int i = 0; i < 4; ++i) o[SIGNS + i] = (uint8_t)(bits >> 8 * i);
	o[WALKS] = (uint8_t)g->walks;
	A.layer = 0;
}

/* Whoever got home, beside Glide until he leaves */
static struct { uint32_t layer; int n; SDL_Point world[GLIDE_CROWD], at[GLIDE_CROWD]; } B;

/* A sign there and somebody at `who` would hide each other */
static bool hides(SDL_Point sign, SDL_Point who) {
	int du = who.x + who.y - sign.x - sign.y, dv = (who.y - who.x - sign.y + sign.x) / 2;
	return abs(du) < 24 && dv > -28 && dv < 48;
}

static bool in_the_way(const Patrol *p, SDL_Point sign) {
	bool so = p->people && hides(sign, p->spot[LEAD]);
	for (int i = 0; !so && i < B.n; ++i) so = hides(sign, B.world[i]);
	for (int i = 0; !so && i < layer.nobj; ++i) {
		SDL_Point who;
		netmap_world((int)layer.obj[i].x, (int)layer.obj[i].y, &who.x, &who.y);
		so = layer.obj[i].type != OBJ_WARP_IN && hides(sign, who);
	}
	return so;
}

/* Back out of their notes, on the layer as it is made again: at its
 * panel's far corner, or a side one where somebody stands before that */
static void find(const Patrol *p) {
	static const int corner[][2] = { { 12, 12 }, { -12, -12 }, { 12, -12 } };
	static GlideMap m;
	A.n = 0;
	A.layer = run.layer_seed;
	uint32_t bits = 0;
	for (int i = 0; i < 4; ++i) bits |= (uint32_t)own()[SIGNS + i] << 8 * i;
	int n = own()[WORTH] >> COUNT & 3;
	if (!n || !glide_map_read(&m)) return;
	for (; A.n < n; ++A.n, bits >>= 9) {
		const GlideSpot *s = &m.spot[(bits >> 3 & 63) % GLIDE_SPOTS];
		int way = (int)(bits & 7) % (s->ways ? s->ways : 1), wx, wy;
		netmap_world(s->x, s->y, &wx, &wy);
		SDL_Point at = { wx + 12, wy - 12 };
		for (int k = 0; k < 3 && in_the_way(p, at); ++k) at = (SDL_Point){ wx + corner[k][0], wy + corner[k][1] };
		A.world[A.n] = at;
		A.z[A.n] = layer.level[s->y][s->x] ? netmap_rise() : 0;
		A.dx[A.n] = s->dx[way];
		A.dy[A.n] = s->dy[way];
	}
}

static void place_signs(const Patrol *p) {
	if (!here()) { A.n = 0; A.layer = 0; return; }
	if (A.layer != run.layer_seed) find(p);
	for (int i = 0; i < A.n; ++i) {
		A.at[i] = patrol_floor_at(A.world[i], A.z[i]);
		patrol_floor_stand(&A.world[i], 1, A.z[i], false);
	}
}

/* ---- whoever got home, beside Glide until he leaves ---- */

static bool apart(SDL_Point a, SDL_Point b, int w, int h) { return abs(a.x - b.x) >= w || abs(a.y - b.y) >= h; }

/* In the picture over a chat, clear of MegaMan, Glide, his signpost and
 * the ones before, nobody right behind another as long as there is `deep` */
static bool room(const Patrol *p, SDL_Point at, int deep) {
	SDL_Point lead = p->at[LEAD], post = { lead.x + p->sign * 24, lead.y - 4 };
	bool free = at.x > 12 && at.x < 228 && at.y > 38 && at.y < 96 && apart(at, p->me, 22, 12) && apart(at, lead, 18, 10) && apart(at, post, 18, 10);
	for (int i = 0; free && i < B.n; ++i) free = apart(at, B.at[i], 16, deep);
	return free;
}

static void stand_on(const Patrol *p, int x, int y, int deep) {
	int wx, wy;
	if (!patrol_vacant(x, y, 1) || !!layer.level[y][x] != !!p->z) return;
	netmap_world(x, y, &wx, &wy);
	for (int side = -1; side <= 1 && B.n < GLIDE_CROWD; side += 2) {
		SDL_Point world = { wx + 8 * side, wy - 8 * side }, at = patrol_floor_at(world, p->z);
		if (!room(p, at, deep)) continue;
		B.world[B.n] = world;
		B.at[B.n++] = at;
	}
}

/* Places for them all, while MegaMan talks to Glide */
static void places(const Patrol *p) {
	B.n = 0;
	B.layer = run.layer_seed;
	for (int far = 1; far <= 6; ++far) {
		int r = (far - 1) % 3 + 1;
		for (int y = p->gy - r; y <= p->gy + r; ++y)
			for (int x = p->gx - r; x <= p->gx + r; ++x)
				if (abs(x - p->gx) == r || abs(y - p->gy) == r) stand_on(p, x, y, far > 3 ? 8 : 28);
	}
}

/* The group that is home, -1 while they are not (the scene closes over
 * them, and a CONTINUE knows it from the flags) */
static int back_home(const Patrol *p) {
	const GlideRound *g = glide_round();
	if (!p->people) return -1;
	if (g->phase == ALL_HOME) return g->group;
	return flag_get(LAYER_RESCUE_WON_FLAG) && !flag_get(LAYER_DUTY_SHORT_FLAG) ? glide_last() : -1;
}

void glide_place(const Patrol *p) {
	if (B.layer != run.layer_seed || (p->near && back_home(p) < 0)) places(p);
	for (int i = 0; i < B.n; ++i) B.at[i] = patrol_floor_at(B.world[i], p->z);
	place_signs(p);
}

/* They hop now and then, and leave in their beams ahead of him */
static void one_home(const Patrol *p, int group, int i, int x, int y) {
	const GlideGroup *who = glide_group(group);
	int face = who->face[i], t = p->scene == SIGN_OFF ? p->age - 1 - 3 * i : -1, pose = B.at[i].x < p->me.x ? 3 : 5;
	if (t >= 5) { patrol_beam_draw(face, pose, x, y, t, false); return; }
	Sprite *s = sprite_get(SPR_NPC, face);
	int count = sprite_frame_count(s, pose), hop = (p->tick + 37 * i) % 110;
	if (!count) return;
	hop = t < 0 && hop < 16 ? hop * (16 - hop) / 8 : 0;
	int pal = who->pal[i] + (t >= 0 && face == FACE_NAVI), frame = p->tick / 8 % count;   /* (BN6 has a lighter one after each) */
	patrol_floor_under(s, pose, frame, false, 0, (SDL_Point){ x, y }, hop);
	sprite_draw_frame(s, pose, frame, x, y - hop, false, pal ? SPRITE_PAL_GROUP + pal : 0, FX_NO_SHADOW);
}

void glide_after_describe(FILE *f) {
	fprintf(f, "wayafter marked %d opened %d home %d signs %d", glide_marked(), glide_opened(), B.n, A.n);
	for (int i = 0; i < A.n; ++i) fprintf(f, " %d,%d seen %d,%d", A.world[i].x, A.world[i].y, A.at[i].x, A.at[i].y);
	fputc('\n', f);
}

/* ---- all of it on the picture ---- */

/* Those with their feet from row `from` down to before `to`, back to front */
void glide_behind(const Patrol *p, int x, int y, int from, int to) {
	int group = back_home(p), crowd = group < 0 ? 0 : glide_group(group)->crowd;
	if (crowd > B.n) crowd = B.n;
	for (int row = from;;) {
		int next = to;
		for (int i = 0; i < A.n; ++i) if (A.at[i].y >= row && A.at[i].y < next) next = A.at[i].y;
		for (int i = 0; i < crowd; ++i) if (B.at[i].y >= row && B.at[i].y < next) next = B.at[i].y;
		if (next >= to) return;
		patrol_floor_row(next);
		for (int i = 0; i < A.n; ++i)
			if (A.at[i].y == next && A.at[i].x > -20 && A.at[i].x < 260 && next >= 0 && next <= 200) glide_post(x + A.at[i].x, y + next, A.dx[i], A.dy[i]);
		for (int i = 0; i < crowd; ++i) if (B.at[i].y == next) one_home(p, group, i, x + B.at[i].x, y + next);
		row = next + 1;
	}
}
