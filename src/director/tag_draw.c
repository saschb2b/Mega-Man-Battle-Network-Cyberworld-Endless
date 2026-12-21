/* Roll's two staircases and a bridge. Follow the runner's glance
 * across the Net, meet in the middle, then trade places. */
#include "cafe_game.h"

#include "bn6.h"
#include "bn6_expression.h"
#include "controls_prompt.h"
#include "pet_look.h"

enum { TOP = 49, MID = 83, LOW = 129 };

static int gate(int lane) { return lane == 2 ? 120 : lane ? 183 : 57; }

static void paths(int x, int y, int tick) {
	for (int k = 0; k < 2; ++k)
		for (int i = 0; i < 5; ++i)
			cafe_panel(x + 20 + i * 40, y + (k ? 117 : 37), BN6_PANEL_PLAIN, k, k * 2);
	for (int lane = 0; lane < CROSSINGS; ++lane) {
		int d = lane == 2 ? 0 : lane ? 1 : -1;
		for (int j = -2; j <= 2; ++j) {
			int u = x + gate(lane) + j * 5 * d, v = y + MID + j * 10;
			fill_rect(u - 17, v - 5, 34, 13, LOOK_EXIT);
			fill_rect(u - 16, v - 5, 32, 10, d ? LOOK_EDGE : LOOK_GREEN);
			fill_rect(u - 15, v - 4, 30, 7, d ? LOOK_NAVY : LOOK_GREEN_LO);
			fill_rect(u - 10, v - 3, 20, 1, d ? LOOK_SHADE : LOOK_GREEN);
			for (int i = -1; i <= 1; i += 2)
				fill_rect(u + i * 13 - 1, v - 3, 3, 5, (tick / 7 + j + 2) % 5 == 0 ? LOOK_PAGE : LOOK_EDGE_HI);
		}
	}
}

static void mark(const CafeGame *g, int x, int y) {
	int u = x + gate(g->lane), v = y + MID;
	look_corners(u - 19, v - 10, 38, 20);
	if (g->age) return;
	control_key(u - control_key_width(BTN_A) / 2, v - 6, BTN_A, g->tick % 40 < 20);
	look_arrow(x + 22, v, false);
	look_arrow(x + 217, v, true);
	look_vertical_arrow(x + 120, v - 16, false);
}

static int mix(int a, int b, int t, int span) { return a + (b - a) * t / span; }

static void waiting(const CafeGame *g, int x, int y, int face, bool runner, int tick) {
	int pose = runner ? 7 : 3;
	int glance = g->turn == 0 ? g->tag.tell : g->tag.watch;
	if (face != BN6_OW_MEGAMAN && tick % 96 < 64) {
		pose = glance == 2 ? 4 : glance ? 3 : 5;
		x += glance == 2 ? 0 : glance ? 4 : -4;
	}
	cafe_actor(face, pose, tick, x, y, 0);
}

static int sprint(int side, bool runner) {
	if (side == 0) return runner ? 16 : 20;
	return side < 0 ? 22 : 18;
}

/* Meet on the selected landing. A missed runner carries on up the
 * last flight. A catch puts a hand's breadth between the two Navis. */
static void player(const CafeGame *g, int x, int y, bool runner, int tick) {
	int lane = runner ? (g->turn ? g->lane : g->tag.route) : (g->turn ? g->tag.watch : g->lane);
	int face = runner == (g->turn != 0) ? BN6_OW_MEGAMAN : g->face;
	int t = g->age, side = lane == 2 ? 0 : lane ? 1 : -1;
	int sign = runner ? 1 : -1, u = 120, v = runner ? LOW : TOP;
	int end = gate(lane), bend = end + sign * 12 * side;
	bool caught = g->lane == (g->turn ? g->tag.watch : g->tag.route);
	int pose = runner ? 7 : 3;
	int jump = 0;
	if (!t) {
		waiting(g, x + u, y + v, face, runner, tick);
		return;
	}
	if (t <= 15) {
		u = mix(120, bend, t, 15);
		v = mix(v, MID + sign * 28, t, 15);
		pose = sprint(side, runner);
	} else if (t < CONTACT) {
		u = mix(bend, end, t - 15, CONTACT - 15);
		v = mix(MID + sign * 28, MID, t - 15, CONTACT - 15);
		pose = runner ? 16 : 20;
		jump = (t / 3) % 2 * 2;
	} else {
		int k = t - CONTACT;
		u = end;
		v = MID;
		if (caught) {
			u += sign * (k < 9 ? k : 9);
			pose = runner ? 5 : 3;
			if (k < 16) jump = k * (16 - k) / 6;
		} else if (runner) {
			int dt = k < CHASE - CONTACT ? k : CHASE - CONTACT;
			u -= side * dt / 2;
			v = mix(MID, TOP, dt, CHASE - CONTACT);
			pose = t < CHASE ? 16 : 4;
		}
	}
	cafe_actor(face, pose, tick, x + u, y + v, jump);
}

void tag_draw(const CafeGame *g, int x, int y) {
	paths(x, y, g->tick);
	mark(g, x, y);
	player(g, x, y, false, g->tick);
	player(g, x, y, true, g->tick);
	bool caught = g->lane == (g->turn ? g->tag.watch : g->tag.route);
	const char *hint = g->turn ? "ESCAPE!" : "CATCH ROLL!";
	if (g->age >= CONTACT) {
		if (caught) cafe_burst(x + gate(g->lane), y + MID - 21, g->age - CONTACT, false);
		hint = caught ? "TAG!" : "SAFE!";
	}
	cafe_title(x + 45, y + 4, "Net Tag");
	cafe_caption(x + 190, y + 10, hint, true);
	cafe_controls(x, y, g->age ? NULL : g->lane == 2 ? "BRIDGE" : g->lane ? "RIGHT STAIR" : "LEFT STAIR");
	if (!g->age && !g->turn) cafe_caption(x + 143, y + 149, g->tag.tell ? "EYES RIGHT" : "EYES LEFT", true);
	if (g->turn) cafe_caption(x + 143, y + 149, g->tag.caught ? "CAUGHT HER" : "SHE GOT BY", true);
}
