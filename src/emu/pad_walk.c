/* The pad's eight ways and a walk along them in straight lines (pad_walk.h). */
#include "pad_walk.h"

#include <stdlib.h>

#include "emu.h"

static const struct { int x, y; uint32_t keys; } ways[WAYS] = {
	{ 7, -7, KEY_UP }, { 10, 0, KEY_UP | KEY_RIGHT }, { 7, 7, KEY_RIGHT }, { 0, 10, KEY_DOWN | KEY_RIGHT },
	{ -7, 7, KEY_DOWN }, { -10, 0, KEY_DOWN | KEY_LEFT }, { -7, -7, KEY_LEFT }, { 0, -10, KEY_UP | KEY_LEFT },
};

uint32_t way_keys(int way) { return way < 0 ? 0 : ways[way].keys; }

static long long along(int way, int dx, int dy) { return (long long)ways[way].x * dx + (long long)ways[way].y * dy; }

int way_best(int dx, int dy) {
	int best = 0;
	for (int i = 1; i < WAYS; ++i)
		if (along(i, dx, dy) > along(best, dx, dy)) best = i;
	return best;
}

bool way_ahead(int way, int dx, int dy) { return way >= 0 && along(way, dx, dy) > 0; }

static long long squared(int dx, int dy) { return (long long)dx * dx + (long long)dy * dy; }

/* `way` leads to (dx, dy) within 40 degrees (their cosine squared: 0.587) */
static bool leads(int way, int dx, int dy) {
	if (!way_ahead(way, dx, dy)) return false;
	long long at = along(way, dx, dy);
	return at * at * 1000 > squared(ways[way].x, ways[way].y) * squared(dx, dy) * 587;
}

uint32_t walk_free(PadWalk *w, int dx, int dy, int near) {
	if (squared(dx, dy) <= squared(near, 0)) return 0;
	if (!leads(w->way, dx, dy)) w->way = way_best(dx, dy);
	w->aside = 0;
	return way_keys(w->way);
}

/* how far (ox, oy) lies along one of the four ways that keep to an axis */
static int on_axis(int way, int ox, int oy) { return way == 1 ? ox : way == 3 ? oy : way == 5 ? -ox : -oy; }

uint32_t walk_panels(PadWalk *w, int ox, int oy, int step, int off) {
	bool turns = w->way >= 0 && (w->way & 1) && w->way != step && w->way != (step + 4) % WAYS;
	bool corner = turns && on_axis(w->way, ox, oy) < -1;   /* his stretch ends on this panel's middle, still ahead */
	if (corner) step = w->way;
	if (w->way != step) w->aside = 0;
	w->way = step;
	int right = on_axis((step + 2) % WAYS, ox, oy);
	/* (not before a corner: what he walks beside this stretch lies along the next) */
	if (!w->aside && !corner && abs(right) > off) w->aside = right < 0 ? 1 : -1;
	else if (w->aside * right >= -1) w->aside = 0;
	return way_keys((step + w->aside + WAYS) % WAYS);
}
