#include "square_lights.h"

#include <stdlib.h>

#include "bn6_fields.h"
#include "gfx.h"
#include "map_label.h"
#include "online_square.h"
#include "pet_look.h"
#include "platform.h"
#include "square_life_words.h"

/* Lights stay small in the 240 x 160 picture. Keep them out of the
 * HUD, and cut them out behind a Navi as he walks over them. */
typedef struct { int x, y; } Point;
static struct {
	Point centre, feet[ONLINE_MAX_PLAYERS + SQUARE_WALKERS];
	int nfeet, part, landmark;
	Point gem[SQUARE_GUIDES];
	int to[SQUARE_GUIDES], n;
	bool lit[SQUARE_GUIDES];
	SquareShow show;
} view;

SDL_Color square_route_colour(int to) {
	switch (to) {
	case SQ_PART_TRADE: case SQ_COUNTER: return LOOK_EDGE_HI;
	case SQ_PART_ARENA: case SQ_STANDS: return rgba(255, 145, 90, 255);
	case SQ_PART_STAGE: case SQ_APRON: return rgba(140, 255, 123, 255);
	case SQ_DOCK: return rgba(231, 173, 255, 255);
	default: return LOOK_GOLD;
	}
}

static Point project(int x, int y, int z, const int camera[3]) {
	Point p;
	map_label_floor(x, y, z, camera, &p.x, &p.y);
	return p;
}

void square_lights_update(const SquareGuide *guides, int n, const int camera[3], const OnlineSnapshot *shown) {
	view.n = n;
	if (!n) return;
	square_life_show(&view.show);
	view.nfeet = 0;
	view.feet[view.nfeet++] = project(bn6_player_x(), bn6_player_y(), bn6_player_z(), camera);
	for (size_t i = 0; i < shown->peer_count && i < SQUARE_PEERS; ++i) {
		const OnlinePeer *peer = &shown->peers[i];
		view.feet[view.nfeet++] = project(peer->x, peer->y, peer->z, camera);
	}
	for (int k = 0; k < SQUARE_WALKERS; ++k)
		view.feet[view.nfeet++] = project(view.show.walker[k][0], view.show.walker[k][1], 0, camera);
	for (int i = 0; i < n; ++i) {
		view.gem[i] = project(guides[i].x, guides[i].y, guides[i].z, camera);
		view.lit[i] = guides[i].lit;
		view.to[i] = guides[i].to;
	}
	view.part = view.show.part;
	view.landmark = online_square_plan()->landmark;
	static const int place[SQ_PARTS] = { SQ_CENTER, SQ_TRADE, SQ_RING, SQ_STAGE };
	int x, y, z;
	online_square_place(place[view.part], &x, &y, &z);
	view.centre = project(x, y, z, camera);
}

static bool visible(int x, int y) {
	if (x < 7 || x >= EMU_W - 7 || y < 7 || y >= EMU_H - 7 || (x < 53 && y < 22) || (x > 145 && y > 141)) return false;
	for (int k = 0; k < view.nfeet; ++k) {
		int h = view.feet[k].y - y;
		if (h >= -5 && h <= 36 && abs(view.feet[k].x - x) <= 14) return false;
	}
	return true;
}

/* A recessed lamp, diamond in plan. The glint runs from the plinth
 * out to the paired lamps beside the gem. A visitor speeds it up. */
static void lamp(int x, int y, SDL_Color c, bool on) {
	if (!visible(x, y)) return;
	x += P.core_x; y += P.core_y;
	SDL_Rect well[] = { { x - 6, y, 13, 1 }, { x - 4, y - 1, 9, 3 }, { x - 2, y - 2, 5, 5 } };
	fill_rects(well, 3, LOOK_NAVY_LO);
	SDL_Rect lens[] = { { x - 4, y, 9, 1 }, { x - 2, y - 1, 5, 3 } };
	fill_rects(lens, 2, c);
	if (on) {
		fill_rect(x - 1, y - 2, 3, 5, WHITE);
		fill_rect(x - 3, y, 7, 1, WHITE);
	}
}

static void approach(int i) {
	int to = view.to[i];
	if (to >= SQ_COUNTER) return;
	SDL_Color c = square_route_colour(to);
	int phase = (int)(view.show.frame / (view.lit[i] ? 6u : 12u) % 8u);
	Point p = view.gem[i];
	int w = to == SQ_DOCK ? 38 : 32;
	lamp(p.x - w, p.y, c, phase == 4);
	lamp(p.x + w, p.y, c, phase == 4);
	if (to <= SQ_PART_PLAZA || to >= SQ_PARTS) return;
	for (int j = 2; j <= 4; ++j) {
		int x = (p.x - view.centre.x) * j / 6, y = (p.y - view.centre.y) * j / 6;
		if (y < 0 && abs(x) < (view.landmark == LOOK_GIANT_TREE ? 80 : 54)) continue;
		lamp(view.centre.x + x, view.centre.y + y, c, phase == j - 2);
	}
}

/* Two teams of lights chase each other around the ring. At the theatre
 * the same beat travels along the lip of the stage like footlights. */
static void footlights(void) {
	Point p = view.centre;
	int beat = (int)(view.show.frame / 8u % 12u);
	if (view.part == SQ_PART_ARENA) {
		for (int side = -1; side <= 1; side += 2)
			for (int k = -3; k <= 3; ++k) {
				int x = k * 16, y = side * 32;
				lamp(p.x + x - y - 16, p.y + (x + y) / 2 + 8, side < 0 ? LOOK_EDGE_HI : LOOK_ORANGE, beat == 3 + side * k);
			}
	} else if (view.part == SQ_PART_STAGE) {
		for (int k = -5; k <= 5; ++k)
			lamp(p.x + k * 16 - 40, p.y + k * 8 + 20, k % 2 ? LOOK_GOLD : LOOK_GREEN_HI, beat == k + 5);
	}
}

/* A few points of light lift away from the landmark. On parade they
 * take the four destinations' colours. A shared cheer sends up a burst
 * over the stage and the plaza together, one fan per voice. */
static void sparks(void) {
	if (view.part != SQ_PART_PLAZA && view.part != SQ_PART_STAGE) return;
	int n = view.show.cheers ? 5 * view.show.cheers : view.show.parade ? 18 : 6;
	int span = view.part == SQ_PART_STAGE ? 86 : view.landmark == LOOK_MONUMENT ? 30 : 54;
	for (int k = 0; k < n; ++k) {
		int t = (int)((view.show.frame + (unsigned)k * 29u) % 96u);
		int dx = k * 43 % (span * 2) - span;
		int x = view.centre.x + dx + (dx < 0 ? -1 : 1) * (t / 8);
		int y = view.centre.y + (view.part == SQ_PART_STAGE ? dx / 2 : 9) - t * 3 / 4;
		if (!visible(x, y)) continue;
		SDL_Color c = view.show.cheers || view.show.parade ? square_route_colour(1 + k % 4) : LOOK_GOLD;
		x += P.core_x; y += P.core_y;
		int r = t < 18 || t > 76 ? 1 : 2;
		fill_rect(x - r, y, 2 * r + 1, 1, c);
		fill_rect(x, y - r - 1, 1, 2 * r + 3, c);
		fill_rect(x, y, 1, 1, WHITE);
	}
}

void square_lights_draw(void) {
	for (int i = 0; i < view.n; ++i) approach(i);
	footlights();
	sparks();
}
