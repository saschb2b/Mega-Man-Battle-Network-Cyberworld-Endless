/* hp_garden.h. The PC and pink pad bookend a straight walk. Three
 * crossings take MegaMan to two bays each. The north lookouts grow
 * into working rooms when their residents arrive. */
#include "hp_garden.h"

#include <stdlib.h>

static const HpBay bays[] = {
	{ -7, -1, 15, 1, HP_PATH },
	{ -4, -3, 1, 5, HP_CROSSING },  /* requests and files */
	{  0, -2, 1, 3, HP_CROSSING },  /* lab and online */
	{  4, -2, 1, 4, HP_CROSSING },  /* practice and lookout */

	{ -5, -6, 3, 3, HP_MAIL },
	{ -6,  2, 3, 3, HP_FILES },
	{  0, -4, 1, 2, HP_STAIR },
	{  4, -4, 1, 2, HP_STAIR },
	{ -1, -8, 3, 4, HP_LAB },
	{  2, -6, 1, 1, HP_BRIDGE },
	{  3, -8, 3, 4, HP_RING },
	{ -2,  1, 4, 4, HP_ONLINE },
	{  4,  2, 2, 2, HP_LAWN },

	{ -10, -2, 3, 3, HP_ARRIVAL },
	{   8, -2, 3, 3, HP_ROUTE }
};
const int hp_bay_count = sizeof bays / sizeof bays[0];

static HpVisit here;

void hp_garden_begin(const HpVisit *visit) { here = *visit; }

const HpBay *hp_bay(int index) {
	static const HpBay closed_lab = { 0, -6, 2, 2, HP_TERRACE };
	static const HpBay closed_ring = { 3, -6, 2, 2, HP_TERRACE };
	const HpBay *b = &bays[index];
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

bool hp_standable(int x, int y) {
	if (!hp_floor(x >> 3, y >> 3)) return false;
	if (occupied(x, y, HP_MAIL_X, HP_MAIL_Y) || occupied(x, y, HP_BOARD_X, HP_BOARD_Y) ||
	    occupied(x, y, HP_KEEPER_X, HP_KEEPER_Y)) return false;
	if (here.pack >= 0 && (occupied(x, y, HP_FILE_X, HP_FILE_Y) || occupied(x, y, HP_SLOT_X, HP_SLOT_Y))) return false;
	if (here.lab && (occupied(x, y, HP_LAB_X, HP_LAB_Y) || occupied(x, y, HP_TANK_X, HP_TANK_Y) ||
	    occupied(x, y, HP_SCOPE_X, HP_SCOPE_Y))) return false;
	return !here.spar || !occupied(x, y, HP_SPARRING_X, HP_SPARRING_Y);
}

/* Leave the upper walk by the nearest stair. Approach a crossing square
 * on, then follow it to the boardwalk. Never steer the player. */
bool hp_turn(int x, int y, int *tx, int *ty) {
	if (x >= 256 || (y >= -32 && y < 0)) return false;
	*ty = -16;
	if (x < -224) { *tx = -240; return true; }
	*tx = x < -64 ? -112 : x < 80 ? 16 : 144;
	if (y < -192) {
		/* Go round the lab and the practice partner into the aisle. */
		if (abs(x - *tx) <= 16) *tx -= 28;
		*ty = -176;
	} else if (abs(x - *tx) > 10) {
		*ty = y < -128 ? -176 : y;
	}
	return true;
}
