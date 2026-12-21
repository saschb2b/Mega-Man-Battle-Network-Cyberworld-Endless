/* hp_garden.h. The PC and pink pad bookend a straight walk. Three
 * crossings take MegaMan to two bays each. The north lookouts grow
 * into working rooms when their residents arrive. */
#include "hp_garden.h"

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "den_habitat.h"
#include "pad_art.h"

static const HpBay bays[] = {
	{ -7, -1, 15, 1, HP_PATH },
	{ -4, -3, 1, 5, HP_CROSSING },  /* requests and files */
	{  0, -2, 1, 3, HP_CROSSING },  /* lab and online */
	{  4, -2, 1, 4, HP_CROSSING },  /* practice and the den */

	{ -5, -6, 3, 3, HP_MAIL },
	{ -6,  2, 3, 3, HP_FILES },
	{  0, -4, 1, 2, HP_STAIR },
	{  4, -4, 1, 2, HP_STAIR },
	{ -1, -8, 3, 4, HP_LAB },
	{  2, -6, 1, 1, HP_BRIDGE },
	{  3, -8, 3, 4, HP_RING },
	{ -2,  1, 4, 4, HP_ONLINE },
	{  3,  2, 3, 3, HP_LAWN },

	{  5,  1, 2, 1, HP_CAFE },
	{  6,  2, 1, 1, HP_CAFE },
	{  7,  2, 2, 2, HP_CAFE },
	{ -10, -2, 3, 3, HP_ARRIVAL },
	{   8, -2, 3, 3, HP_ROUTE }
};
const int hp_bay_count = sizeof bays / sizeof bays[0];

static HpVisit here;

static void directions(void);

void hp_garden_begin(const HpVisit *visit) {
	here = *visit;
	den_habitat_begin(visit->spar ? visit->residents : 0);
	directions();
}

const HpBay *hp_bay(int index) {
	static const HpBay closed_lab = { 0, -6, 2, 2, HP_TERRACE };
	static const HpBay closed_ring = { 3, -6, 2, 2, HP_TERRACE };
	static const HpBay lookout = { 4, 2, 2, 2, HP_LAWN };
	static const HpBay sky = { 0 };
	const HpBay *b = &bays[index];
	if (b->kind == HP_CAFE && !here.cafe) return &sky;
	if (b->kind == HP_LAWN && !here.spar) return &lookout;
	if (b->kind == HP_LAB && !here.lab) return &closed_lab;
	if (b->kind == HP_RING && !here.spar) return &closed_ring;
	return b;
}

static bool inside(const HpBay *b, int x, int y) {
	return x >= 32 * b->x && y >= 32 * b->y && x < 32 * (b->x + b->w) && y < 32 * (b->y + b->h);
}

bool hp_raised(const HpBay *b) {
	return b->kind == HP_TERRACE || b->kind == HP_LAB || b->kind == HP_RING || b->kind == HP_BRIDGE;
}

bool hp_floor(int cx, int cy) {
	if (cx < -40 || cx >= 44 || cy < -32 || cy >= 20) return false;
	for (int k = 0; k < hp_bay_count; ++k)
		if (inside(hp_bay(k), cx * 8 + 4, cy * 8 + 4)) return true;
	return false;
}

enum HpDeck hp_at(int x, int y) {
	for (int i = 0; i < hp_bay_count; ++i) {
		const HpBay *b = hp_bay(i);
		if (!inside(b, x, y)) continue;
		if (b->kind == HP_CROSSING || b->kind == HP_STAIR) {
			y = y < -32 ? 32 * b->y - 1 : 32 * (b->y + b->h);
			continue;
		}
		if (b->kind == HP_PATH && x >= 192) return HP_ROUTE;
		if (b->kind == HP_FILES && here.pack < 0) return HP_LAWN;
		return b->kind;
	}
	return HP_PATH;
}

int hp_height(int x, int y) {
	for (int i = 0; i < hp_bay_count; ++i) {
		const HpBay *b = hp_bay(i);
		if (!inside(b, x, y)) continue;
		if (b->kind == HP_STAIR) return (32 * (b->y + b->h) - y) / 2;
		return hp_raised(b) ? HP_RISE : 0;
	}
	return 0;
}

static bool occupied(int x, int y, int ox, int oy) {
	int dx = ox - x, dy = oy - y;
	return dx * dx + dy * dy < 16 * 16;
}

/* Both portals use the same cut of Lan's blue pad. Cover the visible
 * rim with the same shoe allowance as the pink pad. */
bool hp_den_pad(int x, int y, bool in_den) {
	if (!here.spar) return false;
	PadArt ring = { in_den ? DEN_EXIT_X : HP_DEN_X, in_den ? DEN_EXIT_Y : HP_DEN_Y, 31, 21 };
	return pad_art_on(&ring, x, y, 0);
}

bool hp_cafe_pad(int x, int y, bool in_cafe) {
	if (!here.cafe) return false;
	PadArt ring = { in_cafe ? CAFE_EXIT_X : HP_CAFE_X, in_cafe ? CAFE_EXIT_Y : HP_CAFE_Y, 31, 21 };
	return pad_art_on(&ring, x, y, 0);
}

/* The entrance, counter and games table are three joined courts. */
bool cafe_floor(int cx, int cy) {
	return cx >= -20 && cx < 20 && cy >= -8 && cy < 8;
}

bool hp_standable(int x, int y, bool courier) {
	if (!hp_floor(x >> 3, y >> 3) || hp_cafe_pad(x, y, false)) return false;
	if (occupied(x, y, HP_KEEPER_X, HP_KEEPER_Y)) return false;
	if (courier && (occupied(x, y, HP_MAIL_X, HP_MAIL_Y) || occupied(x, y, HP_BOARD_X, HP_BOARD_Y))) return false;
	if (here.pack >= 0 && (occupied(x, y, HP_FILE_X, HP_FILE_Y) || occupied(x, y, HP_SLOT_X, HP_SLOT_Y))) return false;
	if (here.lab && (occupied(x, y, HP_LAB_X, HP_LAB_Y) || occupied(x, y, HP_TANK_X, HP_TANK_Y) ||
	    occupied(x, y, HP_SCOPE_X, HP_SCOPE_Y))) return false;
	return !here.spar || (!occupied(x, y, HP_SPARRING_X, HP_SPARRING_Y) &&
		!occupied(x, y, HP_GUIDE_X, HP_GUIDE_Y) && !hp_den_pad(x, y, false));
}

/* A step back to the boardwalk from every side room. Flood once per
 * visit, leaving an empty cell around the bounding box. Keep the arrow
 * clear of the backs of the desks and the online prompt. */
enum { ORIGIN_X = 41, ORIGIN_Y = 33, GRID_W = 86, GRID_H = 54, WALK = 127 };
static int8_t step[GRID_W * GRID_H];

static int index_of(int x, int y) { return (y + ORIGIN_Y) * GRID_W + x + ORIGIN_X; }

static void directions(void) {
	static const int delta[4] = { GRID_W, -GRID_W, 1, -1 };
	memset(step, 0, sizeof step);
	uint16_t *queue = malloc(GRID_W * GRID_H * sizeof *queue);
	if (!queue) return;
	int head = 0, tail = 0;
	for (int x = -28; x < 32; ++x) {
		int at = index_of(x, -2);
		step[at] = WALK;
		queue[tail++] = (uint16_t)at;
	}
	while (head < tail) {
		int at = queue[head++];
		for (int i = 0; i < 4; ++i) {
			int next = at + delta[i];
			if (step[next]) continue;
			int x = (next % GRID_W - ORIGIN_X) * 8 + 4, y = (next / GRID_W - ORIGIN_Y) * 8 + 4;
			if (!hp_standable(x, y, true) || occupied(x, y, HP_GATE_X, HP_GATE_Y)) continue;
			step[next] = (int8_t)-delta[i];
			queue[tail++] = (uint16_t)next;
		}
	}
	free(queue);
}

/* Follow just the first straight stretch. Only the arrow and L read
 * this direction. The game's movement stays entirely in its hands. */
bool hp_turn(int x, int y, int *tx, int *ty) {
	if ((x >= 256 && y < 32) || (y >= -32 && y < 0) || !hp_floor(x >> 3, y >> 3)) return false;
	int at = index_of(x >> 3, y >> 3), d = step[at];
	if (!d || d == WALK) return false;
	for (int i = 0; i < 8 && step[at] == d; ++i) at += d;
	*tx = (at % GRID_W - ORIGIN_X) * 8 + 4;
	*ty = (at / GRID_W - ORIGIN_Y) * 8 + 4;
	return true;
}
