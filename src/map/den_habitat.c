/* One clearing per family. The routes to neighbouring clearings overlap,
 * opening a walk around the pond. A late arrival never takes a spot from
 * an old friend. Both the walls and the scenery read this same plan. */
#include "den_habitat.h"

#include <stdlib.h>
#include <string.h>
#include "hp_tiles.h"
#include "xchips_partner.h"

typedef struct {
	enum DenLand land;
	DenPoint home;
} Site;

/* Clockwise from the return ring. The starters stay near the landing. */
static const Site sites[PARTNER_FAMILIES + 1] = {
	[1]  = { DEN_GREEN, { -99, 3 } },     /* Mettaur */
	[23] = { DEN_GREEN, { -81, 46 } },    /* Gunner */
	[6]  = { DEN_ROCK, { -272, -32 } },   /* Quaker */
	[28] = { DEN_ROCK, { -264, -88 } },   /* Cragger */
	[27] = { DEN_ROCK, { -200, -136 } },  /* Armadill */
	[2]  = { DEN_TIDE, { -128, -144 } },  /* Piranha */
	[14] = { DEN_TIDE, { -64, -160 } },   /* Puffy */
	[15] = { DEN_TIDE, { 0, -160 } },     /* StarFish */
	[9]  = { DEN_SKY, { 64, -160 } },     /* WindBox */
	[24] = { DEN_SKY, { 128, -152 } },    /* FgtrPlne */
	[17] = { DEN_SKY, { 192, -136 } },    /* ScarCrow */
	[18] = { DEN_SKY, { 248, -104 } },    /* PulsBulb */
	[7]  = { DEN_SKY, { 272, -64 } },     /* Catack */
	[5]  = { DEN_SHADE, { 272, -16 } },   /* KillrEye */
	[25] = { DEN_SHADE, { 272, 32 } },    /* DarkMech */
	[26] = { DEN_SHADE, { 264, 80 } },    /* SnakeArm */
	[3]  = { DEN_SHADE, { 224, 120 } },   /* HeadyA */
	[29] = { DEN_SHADE, { 168, 152 } },   /* Nghtmare */
	[19] = { DEN_SHADE, { 104, 160 } },   /* BigHat */
	[4]  = { DEN_COAL, { 40, 160 } },     /* Swordy */
	[16] = { DEN_COAL, { -24, 160 } },    /* ErthDrgn */
	[12] = { DEN_COAL, { -88, 160 } },    /* HntdCndl */
	[11] = { DEN_COAL, { -152, 152 } },   /* OldStov */
	[8]  = { DEN_COAL, { -208, 128 } },   /* Champy */
	[20] = { DEN_FRUIT, { -256, 104 } },   /* BombCorn */
	[21] = { DEN_FRUIT, { -280, 64 } },   /* Shrubby */
	[22] = { DEN_FRUIT, { -280, 16 } }    /* HonyBmbr */
};

static const DenLandmark landmarks[] = {
	{ DEN_FRUIT, { -240, 56 } },
	{ DEN_ROCK, { -232, -64 } },
	{ DEN_SHADE, { 128, 40 } },
	{ DEN_SHADE, { 208, 56 } },
	{ DEN_SHADE, { 152, 120 } },
	{ DEN_COAL, { -104, 120 } },
	{ DEN_COAL, { 0, 144 } }
};
enum { LANDMARKS = sizeof landmarks / sizeof landmarks[0] };
static uint8_t standing[LANDMARKS];
static int features;

const DenLandmark *den_landmark(int index) {
	return (unsigned)index < (unsigned)features ? &landmarks[standing[index]] : NULL;
}

static uint32_t present;
static uint8_t ground[HP_TH][HP_TW];

bool den_lives_here(int ai) { return partner_family(ai) && (present & (1u << ai)); }
DenPoint den_home(int ai) { return sites[ai].home; }
enum DenLand den_native(int ai) { return sites[ai].land; }

const char *den_land_name(enum DenLand land) {
	static const char *const names[DEN_LANDS] = {
		"Virus Den", "Virus Den", "Quarry", "Tide Pools", "Wind Ridge",
		"Night Grove", "Ember Vale", "Orchard", "Virus Den"
	};
	return names[land];
}

bool den_water(int u, int v) {
	int x = u - 32, y = 2 * (v + 88);
	int a = u + 40, b = 2 * (v + 84);
	return x * x + y * y < 11236 || a * a + b * b < 3600;
}

enum DenLand den_land(int u, int v) {
	int x = (u + HP_TW * 4 + 4) >> 3, y = (v + HP_TH * 4 + 4) >> 3;
	return (unsigned)x < HP_TW && (unsigned)y < HP_TH ? ground[y][x] : DEN_WOODS;
}

bool den_floor(int cx, int cy) {
	int u = (cx + cy) * 8 + 8, v = (cy - cx) * 4;
	if (abs(u - DEN_JUKE_X - DEN_JUKE_Y) < 17 && abs(v - (DEN_JUKE_Y - DEN_JUKE_X) / 2) < 10) return false;
	enum DenLand land = den_land(u, v);
	if (land == DEN_WOODS || land == DEN_LAKE) return false;
	for (int i = 0; i < features; ++i) {
		DenPoint p = landmarks[standing[i]].foot;
		if (abs(p.u - u) < 14 && abs(p.v - v - 4) < 8) return false;
	}
	return true;
}

/* Brush broad paths up from the lawn. A family's own stop gets a
 * wider bank. Keep the land already there where two paths meet. */
static void clearing(DenPoint p, int radius, enum DenLand land) {
	for (int v = -radius; v <= radius; v += 8) {
		for (int u = -radius; u <= radius; u += 8) {
			if (u * u + 2 * v * v > radius * radius) continue;
			int x = (p.u + u + HP_TW * 4 + 4) / 8, y = (p.v + v + HP_TH * 4 + 4) / 8;
			if (abs(x - HP_TW / 2) > 38 || abs(y - HP_TH / 2) > 23) continue;
			if (!ground[y][x]) ground[y][x] = (uint8_t)land;
		}
	}
}

static void path(DenPoint a, DenPoint b, int width, enum DenLand land) {
	int du = b.u - a.u, dv = b.v - a.v;
	int steps = (abs(du) + abs(dv)) / 16 + 1;
	for (int i = 0; i <= steps; ++i)
		clearing((DenPoint){ a.u + du * i / steps, a.v + dv * i / steps }, width, land);
}

/* Both shores are reachable even when the first arrival lives on the
 * far side. Each new site cuts its own stretch of forest beyond them. */
static void open_bank(int ai) {
	DenPoint p = sites[ai].home;
	enum DenLand land = sites[ai].land;
	static const DenPoint roots[] = {
		[DEN_ROCK] = { -192, -48 }, [DEN_TIDE] = { -128, -72 }, [DEN_SKY] = { 152, -40 },
		[DEN_SHADE] = { 104, 32 }, [DEN_COAL] = { -72, 80 }, [DEN_FRUIT] = { -208, 64 }
	};
	DenPoint root = roots[land];
	if (land == DEN_TIDE) {
		/* Leave a route to the left of the Jukebox for pets heading
		 * to a song, even before the quarry has opened. */
		path((DenPoint){ -176, -40 }, root, 48, land);
		path(root, (DenPoint){ -120, -120 }, 48, land);
		root = (DenPoint){ -120, -120 };
	} else if (land == DEN_SKY) {
		path((DenPoint){ 40, 8 }, root, 56, land);
		if (p.u < 184) {
			path(root, (DenPoint){ 152, -104 }, 56, land);
			root = (DenPoint){ 152, -104 };
		}
	} else if (land == DEN_SHADE) {
		path((DenPoint){ 32, 24 }, root, 56, land);
	}
	/* Keep the path a little inland. Each family has a piece of
	 * the outer bank to open, even when it arrives last. */
	DenPoint near = { p.u * 4 / 5, p.v * 4 / 5 };
	path(root, near, 48, land);
	path(near, p, 32, land);
	clearing(p, 40, land);
}

/* Fill the odd sliver of woods between two joined paths, including
 * where the inland path touches the shore. Only add ground. */
static void join_banks(void) {
	for (int j = 1; j < HP_TH - 1; ++j) {
		for (int i = 1; i < HP_TW - 1; ++i) {
			if (ground[j][i]) continue;
			uint8_t north = ground[j - 1][i], south = ground[j + 1][i];
			uint8_t west = ground[j][i - 1], east = ground[j][i + 1];
			if (north && south) ground[j][i] = north == DEN_LAKE ? south : north;
			else if (west && east) ground[j][i] = west == DEN_LAKE ? east : west;
		}
	}
}

void den_habitat_begin(uint32_t residents) {
	present = residents;
	features = 0;
	memset(ground, 0, sizeof ground);
	if (!present) return;
	path((DenPoint){ -184, 8 }, (DenPoint){ 8, 8 }, 72, DEN_GREEN);
	path((DenPoint){ -136, 32 }, (DenPoint){ -112, 56 }, 64, DEN_GREEN);
	path((DenPoint){ -112, 56 }, (DenPoint){ -48, 24 }, 64, DEN_GREEN);
	path((DenPoint){ -48, 24 }, (DenPoint){ 0, 48 }, 64, DEN_GREEN);
	clearing((DenPoint){ -128, -16 }, 64, DEN_GREEN);
	clearing((DenPoint){ -80, -24 }, 48, DEN_GREEN);
	for (int ai = 1; ai <= PARTNER_FAMILIES; ++ai)
		if (den_lives_here(ai) && sites[ai].land != DEN_GREEN) open_bank(ai);
	for (int j = 0; j < HP_TH; ++j)
		for (int i = 0; i < HP_TW; ++i)
			if (den_water(i * 8 - HP_TW * 4, j * 8 - HP_TH * 4)) ground[j][i] = DEN_LAKE;
	join_banks();
	for (int i = 0; i < LANDMARKS; ++i) {
		DenPoint p = landmarks[i].foot;
		if (den_land(p.u, p.v) == landmarks[i].land) standing[features++] = (uint8_t)i;
	}
}

/* A resident's feet must clear the whole Jukebox sprite. Work in the
 * same native cells as the walls, even between two steps of a chase. */
static bool open_cell(int x, int y) {
	int u = (x + y) * 8 + 8, v = (y - x) * 4;
	if (abs(u - DEN_JUKE_X - DEN_JUKE_Y) < 33 && abs(v - (DEN_JUKE_Y - DEN_JUKE_X) / 2 + 8) < 20) return false;
	return den_floor(x, y);
}

bool den_roam(DenPoint p) {
	return open_cell((p.u / 2 - p.v) >> 3, (p.u / 2 + p.v) >> 3);
}

/* At the extremes x and y are bounded by (304/2 + 184)/8. */
enum { SIDE = 88, MID = SIDE / 2, CELLS = SIDE * SIDE };

static int cell(DenPoint p) {
	return (((p.u / 2 + p.v) >> 3) + MID) * SIDE + ((p.u / 2 - p.v) >> 3) + MID;
}

static DenPoint centre(int k) {
	int x = k % SIDE - MID, y = k / SIDE - MID;
	return (DenPoint){ (x + y) * 8 + 8, (y - x) * 4 };
}

/* Only a resident stopped by a bend takes a detour. Flood the same
 * banks from the destination. One scratch buffer for the garden, never
 * one per pet. No map searches on an unobstructed walk. */
bool den_route(DenTrail *trail, DenPoint from, DenPoint goal) {
	static const int delta[] = { -1, 1, -SIDE, SIDE };
	static uint16_t queue[CELLS];
	static int8_t back[CELLS];
	trail->left = trail->next = trail->progress = 0;
	if (!den_roam(goal) || !den_roam(from)) return false;
	memset(back, -1, sizeof back);
	int end = cell(goal), start = cell(from), n = 1;
	queue[0] = (uint16_t)end;
	back[end] = 4;
	for (int i = 0; i < n && back[start] == -1; ++i) {
		for (int d = 0; d < 4; ++d) {
			int next = queue[i] + delta[d];
			if ((unsigned)next >= CELLS || back[next] != -1) continue;
			if (!open_cell(next % SIDE - MID, next / SIDE - MID)) continue;
			back[next] = (int8_t)d;
			queue[n++] = (uint16_t)next;
		}
	}
	if (back[start] == -1 || start == end) return false;
	trail->goal = goal;
	int k = start;
	do {
		trail->cell[trail->left++] = (uint16_t)k;
		if (k == end) break;
		k -= delta[back[k]];
	} while ((size_t)trail->left < sizeof trail->cell / sizeof trail->cell[0]);
	return true;
}

static DenPoint along(DenPoint start, DenPoint delta, int step, int length) {
	return (DenPoint){ start.u + delta.u * step / length, start.v + delta.v * step / length };
}

/* Aim at the next bend. A rolled-up Armadill should travel in one
 * continuous line past a tree.
 * Test the very pixels the stride will use before skipping a corner. */
static void bend(DenTrail *trail, DenPoint start) {
	trail->start = start;
	trail->length = 0;
	while (trail->left) {
		DenPoint p = centre(trail->cell[trail->next]);
		DenPoint d = { p.u - start.u, p.v - start.v };
		int length = abs(d.u) > abs(d.v) ? abs(d.u) : abs(d.v);
		for (int k = 1; k < length; ++k)
			if (!den_roam(along(start, d, k, length))) return;
		trail->delta = d;
		trail->length = length;
		++trail->next;
		--trail->left;
	}
}

bool den_follow(DenTrail *trail, DenPoint *pos) {
	if (!trail->progress) {
		bend(trail, *pos);
		if (!trail->length) { trail->left = 0; return false; }
		/* Count the current leg until the resident lands on its end. */
		++trail->left;
	}
	*pos = along(trail->start, trail->delta, ++trail->progress, trail->length);
	if (trail->progress == trail->length) {
		--trail->left;
		trail->progress = 0;
	}
	return true;
}
