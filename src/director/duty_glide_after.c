/* What stays of the way home once Glide has left
 * (docs/game/friend-duties/the-way-home.md): the player's own signs at
 * the forks of that layer, and Yai's marks on the map for its act. */
#include "duty_glide.h"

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

/* Back out of their notes, on the layer as it is made again */
static void find(void) {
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
		/* (at the panel's far corner, out of everybody's way) */
		A.world[A.n] = (SDL_Point){ wx + 12, wy - 12 };
		A.z[A.n] = layer.level[s->y][s->x] ? netmap_rise() : 0;
		A.dx[A.n] = s->dx[way];
		A.dy[A.n] = s->dy[way];
	}
}

void glide_place(void) {
	if (!here()) { A.n = 0; A.layer = 0; return; }
	if (A.layer != run.layer_seed) find();
	for (int i = 0; i < A.n; ++i) {
		A.at[i] = patrol_floor_at(A.world[i], A.z[i]);
		patrol_floor_stand(&A.world[i], 1, A.z[i], false);
	}
}

/* Those with their feet from row `from` down to before `to`, back to front */
void glide_posts(int x, int y, int from, int to) {
	for (int done = from - 1;;) {
		int next = -1;
		for (int i = 0; i < A.n; ++i)
			if (A.at[i].y > done && A.at[i].y < to && (next < 0 || A.at[i].y < A.at[next].y)) next = i;
		if (next < 0) return;
		done = A.at[next].y;
		SDL_Point p = A.at[next];
		if (p.x < -20 || p.x > 260 || p.y < 0 || p.y > 200) continue;
		patrol_floor_row(p.y);
		glide_post(x + p.x, y + p.y, A.dx[next], A.dy[next]);
	}
}
