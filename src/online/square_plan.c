#include "square_plan.h"

#include <string.h>

/* The areas a Square wears (rom.c's net areas: Central, Sky and Green
 * Area, BN6's busy daylight nets), one picked by the seed; not Seaside,
 * whose layers stand in another map's slot (rom.c's host) */
static const int areas[] = { 0, 2, 3 };

/* The welcome plaza's middle, where the landmark stands: every place
 * below is given from it, a panel a step (grid x down the screen to the
 * right, grid y down to the left) */
#define CX 17
#define CY 20

static void floor_box(SquarePlan *p, int x0, int y0, int x1, int y1) {
	for (int y = y0; y <= y1; ++y)
		for (int x = x0; x <= x1; ++x) p->cell[CY + y][CX + x] = C_PATH;
}

static void raise_box(SquarePlan *p, int x0, int y0, int x1, int y1) {
	for (int y = y0; y <= y1; ++y)
		for (int x = x0; x <= x1; ++x) p->level[CY + y][CX + x] = 1;
}

/* A prop on (x, y): in a walled hole where that is floor, else in the void
 * past a rim (docs/world/level-design/props.md: edge or hole); its index. */
static int prop(SquarePlan *p, int look, int x, int y) {
	if (p->nprops >= SQUARE_PROPS) return -1;
	p->props[p->nprops] = (NetProp){ .kind = PROP_SPRITE, .x = CX + x, .y = CY + y, .look = look };
	if (p->cell[CY + y][CX + x]) p->cell[CY + y][CX + x] = C_SOLID;
	return p->nprops++;
}

/* ... at the height of the raised floor before it */
static void prop_high(SquarePlan *p, int look, int x, int y) {
	prop(p, look, x, y);
	p->level[CY + y][CX + x] = 1;
}

static void place(SquarePlan *p, int k, int x, int y) { p->at[k][0] = CX + x; p->at[k][1] = CY + y; }

/* A raised room (the stage, the ring): its floor, and its stair two panels
 * wide on its +y side at (sx, sy), climbing towards -y as Sky's maps'
 * stairs do, its foot on the floor below (net_height.c's rules: nothing
 * else within a panel of where the room is drawn, a panel up the
 * screen). */
static void dais(SquarePlan *p, int x0, int y0, int x1, int y1, int sx) {
	floor_box(p, x0, y0, x1, y1);
	raise_box(p, x0, y0, x1, y1);
	floor_box(p, sx, y1 + 1, sx + 1, y1 + 2);
	p->stairs[p->nstairs++] = (Stair){ .x = CX + sx, .y = CY + y1 + 1, .dir = STAIR_UP_NY };
}

/* Warp k: its gem in the plaza (`hub`: x, y) and in its part (`there`),
 * each on the middle of a 3 x 3 pad, and the way MegaMan faces landing on
 * either (each one's third). BN6 lands him on the gem and steps him off it the way he faces,
 * 20 units a world axis: one of the screen's diagonals (0 up, 2 right, 4
 * down, 6 left) takes him 28 units out, past its trigger's 26; along a
 * grid axis he stopped inside it and was beamed straight back. */
static void warp(SquarePlan *p, int k, const int hub[3], const int there[3]) {
	const int *at[2] = { hub, there };
	for (int e = 0; e < 2; ++e) {
		p->gem[k][e][0] = CX + at[e][0];
		p->gem[k][e][1] = CY + at[e][1];
		p->gem_face[k][e] = at[e][2];
		for (int y = -1; y <= 1; ++y)
			for (int x = -1; x <= 1; ++x) p->pad[CY + at[e][1] + y][CX + at[e][0] + x] = 1;
	}
}

static void part(SquarePlan *p, int k, int x0, int y0, int x1, int y1) {
	p->part[k][0] = CX + x0; p->part[k][1] = CY + y0;
	p->part[k][2] = CX + x1; p->part[k][3] = CY + y1;
}

/* The second material is the area's own walkway floor. Inlaid in a
 * platform, it leads out to a gate, or sets a gathering place apart.
 * These are floor panels, never extra triggers. */
static void inlay(SquarePlan *p, int x0, int y0, int x1, int y1) {
	for (int y = y0; y <= y1; ++y)
		for (int x = x0; x <= x1; ++x) p->inlay[CY + y][CX + x] = 1;
}

/* A promenade two abreast round the plinth. The four corners have
 * different uses: open sky at the back, the keeper's balcony, a lookout
 * by the stage and the week's departure. The way home ends on its own
 * pier, clear of both the arrival and the dive. */
static void plaza(SquarePlan *p) {
	floor_box(p, -3, -3, 3, 3);
	floor_box(p, -7, -1, 4, 1);
	floor_box(p, -1, -7, 1, 7);
	floor_box(p, -2, -4, 1, -4);
	floor_box(p, -4, 2, -2, 4);
	floor_box(p, 2, -5, 5, -2);
	floor_box(p, 4, -2, 5, 0);
	floor_box(p, 6, -1, 7, 0);
	for (int y = -1; y <= 0; ++y)
		for (int x = 6; x <= 7; ++x) p->pad[CY + y][CX + x] = 1;
	floor_box(p, 2, 2, 4, 4);
	floor_box(p, 4, 3, 6, 6);
	floor_box(p, 7, 4, 7, 5);
	floor_box(p, 5, 2, 6, 2);
	part(p, SQ_PART_PLAZA, -7, -7, 7, 7);

	inlay(p, -1, -1, 1, 1);
	inlay(p, -4, 0, -2, 0);
	inlay(p, 2, 0, 5, 0);
	inlay(p, 0, -4, 0, -2);
	inlay(p, 0, 2, 0, 4);
	inlay(p, 3, 1, 3, 3);
	inlay(p, 4, 3, 6, 5);
}

/* Trade Central's counter at the head of an aisle with two side bays.
 * A visitor lands facing the clerks. The offers can be read from either
 * end of the ride without blocking the counter. */
static void exchange(SquarePlan *p) {
	floor_box(p, -16, -2, -12, 2);
	floor_box(p, -14, -4, -12, 4);
	floor_box(p, -12, -1, -10, 1);
	part(p, SQ_PART_TRADE, -16, -4, -10, 4);
	inlay(p, -14, -3, -13, 3);
	warp(p, SQ_PART_TRADE - 1, (const int[3]){ -6, 0, 2 }, (const int[3]){ -11, 0, 0 });
}

/* The stands wrap the foot of the stairs. The referee stands across
 * the aisle from the gem, the same fire at both ends of the ride. */
static void arena(SquarePlan *p) {
	floor_box(p, -3, -12, 4, -10);
	floor_box(p, 2, -14, 4, -12);
	dais(p, -2, -18, 2, -15, -1);
	floor_box(p, -3, -17, 3, -16);
	raise_box(p, -3, -17, 3, -16);
	inlay(p, -1, -17, 1, -16);
	inlay(p, 0, -11, 3, -11);
	part(p, SQ_PART_ARENA, -3, -18, 4, -10);
	warp(p, SQ_PART_ARENA - 1, (const int[3]){ 0, -6, 4 }, (const int[3]){ -2, -11, 2 });
}

/* A tree-lined stage, a wide apron for the dancers and an audience
 * across from them. The walker keeps to the front of the auditorium. */
static void theatre(SquarePlan *p) {
	dais(p, -3, 10, 3, 12, -1);
	floor_box(p, -3, 15, 3, 17);
	floor_box(p, 1, 14, 4, 16);
	floor_box(p, -2, 18, 2, 18);
	inlay(p, -2, 11, 2, 11);
	inlay(p, 0, 10, 0, 12);
	part(p, SQ_PART_STAGE, -3, 10, 4, 18);
	warp(p, SQ_PART_STAGE - 1, (const int[3]){ 0, 6, 0 }, (const int[3]){ -2, 16, 2 });
}

/* Block only the feet of the art. The beast's long pedestal runs along
 * grid x. The monument and tree stand on one panel. Keep every other
 * prop off the promenade, on the far side of a rail or on a rim. */
static void centrepiece(SquarePlan *p, uint32_t pick) {
	p->landmark = p->area == 3 ? LOOK_GIANT_TREE : pick & 1 ? LOOK_MONUMENT : LOOK_STATUE;
	prop(p, p->landmark, 0, 0);
	if (p->landmark == LOOK_STATUE) {
		p->cell[CY][CX - 1] = C_SOLID;
		p->cell[CY][CX + 1] = C_SOLID;
	}
}

static void dress(SquarePlan *p) {
	for (int k = 0; k < SQ_PARTS; ++k) p->opposite[k] = -1;
	p->sign[SQ_PART_PLAZA] = prop(p, LOOK_SIGN, 6, -2);
	prop(p, LOOK_BBS, 4, -6);
	p->sign[SQ_PART_TRADE] = prop(p, LOOK_BBS, -5, -2);
	p->opposite[SQ_PART_TRADE] = prop(p, LOOK_BBS, -13, -5);
	prop(p, LOOK_TREE, -17, -2);
	prop(p, LOOK_TREE, -17, 2);
	p->sign[SQ_PART_ARENA] = prop(p, LOOK_BRAZIER, -2, -5);
	p->opposite[SQ_PART_ARENA] = prop(p, LOOK_BRAZIER, 2, -6);
	prop(p, LOOK_BRAZIER, -2, -13);
	prop(p, LOOK_BRAZIER, 1, -13);
	prop_high(p, LOOK_BRAZIER, -3, -18);
	prop_high(p, LOOK_BRAZIER, 3, -18);
	p->sign[SQ_PART_STAGE] = prop(p, LOOK_TREE, -2, 5);
	p->opposite[SQ_PART_STAGE] = prop(p, LOOK_TREE, 2, 5);
	prop_high(p, LOOK_TREE, -3, 9);
	prop_high(p, LOOK_TREE, 1, 9);
	prop_high(p, LOOK_TREE, 3, 9);
	prop(p, LOOK_TREE, -5, 3);
	prop(p, LOOK_TREE, -4, -3);
	prop(p, LOOK_TREE, 5, -6);
	prop(p, LOOK_BRAZIER, 3, 5);
	prop(p, LOOK_BRAZIER, 7, 3);
}

/* Wind the queue round the sunny side of the plinth. The far side
 * hides a whole Navi behind the statue's wings. Eight consecutive
 * logins get different panels even before a snapshot arrives. */
void square_plan_arrival(const SquarePlan *p, uint32_t id, int *gx, int *gy) {
	static const int offset[SQUARE_ARRIVALS][2] = {
		{ 0, 0 }, { 1, 0 }, { 2, 2 }, { 2, 1 }, { 1, 1 }, { 3, 2 }, { 3, 3 }, { 2, 3 }
	};
	unsigned i = (id - 1u) % SQUARE_ARRIVALS;
	*gx = p->at[SQ_ARRIVE][0] + offset[i][0];
	*gy = p->at[SQ_ARRIVE][1] + offset[i][1];
}

static void places(SquarePlan *p) {
	place(p, SQ_ARRIVE, 0, -2);
	place(p, SQ_EXIT, 6, -1);
	place(p, SQ_SIGN, 5, -2);
	place(p, SQ_BOARD, 4, -5);
	place(p, SQ_KEEPER, 4, -3);
	place(p, SQ_GREETER, 5, 4);
	place(p, SQ_CENTER, 0, 0);
	place(p, SQ_TRADE, -14, 0);
	place(p, SQ_ARENA, 1, -11);
	place(p, SQ_RING, 0, -17);
	place(p, SQ_REFEREE, 2, -12);
	place(p, SQ_FOLDER, 2, -2);   /* beside the arrivals, inside the parade route */
	place(p, SQ_STAGE, 0, 11);
	static const int routes[SQUARE_WALKERS][SQUARE_ROUTE][3] = {
		{ { -3, -2, 5 }, { -2, -2, 0 }, { -2, 3, 5 }, { -3, 3, 2 } },
		{ { 0, 15, 6 }, { 3, 15, 0 }, { 3, 17, 6 }, { 0, 17, 0 } },
	};
	for (int w = 0; w < SQUARE_WALKERS; ++w)
		for (int k = 0; k < 4; ++k) {
			p->route[w][k][0] = CX + routes[w][k][0];
			p->route[w][k][1] = CY + routes[w][k][1];
			p->route[w][k][2] = routes[w][k][2];
		}
	p->route_len[0] = p->route_len[1] = 4;
	/* (the parade: three panels out from the landmark, inside the plaza's rim) */
	static const int parade[4][2] = { { -3, -3 }, { 3, -3 }, { 3, 3 }, { -3, 3 } };
	for (int k = 0; k < 4; ++k) { p->parade[k][0] = CX + parade[k][0]; p->parade[k][1] = CY + parade[k][1]; }
}

void square_plan(uint32_t seed, SquarePlan *out) {
	memset(out, 0, sizeof *out);
	out->area = areas[seed % (sizeof areas / sizeof *areas)];
	plaza(out);
	exchange(out);
	arena(out);
	theatre(out);
	places(out);
	uint32_t pick = seed / (sizeof areas / sizeof *areas);
	centrepiece(out, pick);
	dress(out);
}

/* A is directional even when two friends are shoulder to shoulder.
 * Keep the original radius about the probe, within a quarter turn in
 * front, and don't reach between the stalls and the raised floor. */
int square_focus(int dx, int dy, int dz, int px, int py) {
	if (dx < -40 || dx > 40 || dy < -40 || dy > 40 || dz < -12 || dz > 12) return -1;
	int ahead = dx * px + dy * py, across = dx * py - dy * px;
	if (ahead <= 0 || across > ahead || across < -ahead) return -1;
	int ex = dx - px, ey = dy - py;
	int dist = ex * ex + ey * ey;
	return dist < 24 * 24 ? dist : -1;
}

int square_plan_part(const SquarePlan *p, int x, int y) {
	for (int k = 0; k < SQ_PARTS; ++k)
		if (x >= p->part[k][0] && y >= p->part[k][1] && x <= p->part[k][2] && y <= p->part[k][3]) return k;
	return -1;
}

static uint32_t mix(uint32_t h, const uint8_t *b, int n) {
	for (int i = 0; i < n; ++i) h = (h ^ b[i]) * 16777619u;
	return h;
}

static uint32_t mix_ints(uint32_t h, const int *v, int n) {
	for (int i = 0; i < n; ++i) h = (h ^ (uint8_t)v[i]) * 16777619u;
	return h;
}

uint32_t square_plan_hash(const SquarePlan *p) {
	uint32_t h = 2166136261u;
	h = mix(h, &p->cell[0][0], SQUARE_W * SQUARE_H);
	h = mix(h, &p->pad[0][0], SQUARE_W * SQUARE_H);
	h = mix(h, &p->inlay[0][0], SQUARE_W * SQUARE_H);
	h = mix(h, &p->level[0][0], SQUARE_W * SQUARE_H);
	for (int i = 0; i < p->nstairs; ++i) h = mix_ints(h, (const int[3]){ p->stairs[i].x, p->stairs[i].y, p->stairs[i].dir }, 3);
	for (int i = 0; i < p->nprops; ++i)
		h = mix_ints(h, (const int[4]){ p->props[i].kind, p->props[i].x, p->props[i].y, p->props[i].look }, 4);
	h = mix_ints(h, &p->at[0][0], SQ_PLACES * 2);
	h = mix_ints(h, p->opposite, SQ_PARTS);
	for (uint32_t id = 1; id <= SQUARE_ARRIVALS; ++id) {
		int at[2];
		square_plan_arrival(p, id, &at[0], &at[1]);
		h = mix_ints(h, at, 2);
	}
	h = mix_ints(h, &p->gem[0][0][0], SQUARE_WARPS * 4);
	h = mix_ints(h, &p->gem_face[0][0], SQUARE_WARPS * 2);
	h = mix_ints(h, &p->part[0][0], SQ_PARTS * 4);
	h = mix_ints(h, p->sign, SQ_PARTS);
	h = mix_ints(h, &p->route[0][0][0], SQUARE_WALKERS * SQUARE_ROUTE * 3);
	h = mix_ints(h, p->route_len, SQUARE_WALKERS);
	h = mix_ints(h, &p->parade[0][0], 8);
	return (h ^ (uint8_t)p->area) * 16777619u;
}
