/* A sliding steel door inside the PET rails. The dial turns a quarter
 * turn, then the two leaves retract while the pick's keys rest. */
#include "reward_pick_state.h"

#include <math.h>
#include <stdio.h>

#include "director_duel.h"
#include "director_state.h"
#include "meta.h"
#include "pet_look.h"
#include "platform.h"
#include "save.h"

static void disc(int x, int y, int r, SDL_Color c) {
	for (int k = -r; k <= r; ++k) {
		int d = (int)sqrt((double)(r * r - k * k));
		fill_rect(x - d, y + k, 1 + 2 * d, 1, c);
	}
}

/* The four grips sit in a recessed steel wheel. */
static void dial(int x, int y, int turn) {
	disc(x, y + 1, 34, LOOK_NAVY_LO);
	disc(x, y - 1, 33, LOOK_METAL_HI);
	disc(x, y, 32, LOOK_METAL_LO);
	disc(x, y, 29, LOOK_NAVY_LO);
	disc(x, y + 1, 26, LOOK_NAVY);
	double a = turn * 1.57079632679 / 16;
	double dx = cos(a), dy = sin(a);
	for (int i = 0; i < 4; ++i) {
		for (int edge = 2; edge >= 0; --edge) {
			SDL_Color ink = edge == 2 ? LOOK_NAVY_LO : edge == 1 ? LOOK_METAL_LO : LOOK_METAL_HI;
			for (int k = 9; k <= 22; ++k)
				fill_rect(x + (int)lround(dx * k) - 2 - edge, y + (int)lround(dy * k) - 2, 5 + edge * 2, 4 + edge, ink);
		}
		double was = dx;
		dx = -dy;
		dy = was;
	}
	disc(x, y + 1, 12, LOOK_NAVY_LO);
	disc(x, y - 1, 11, LOOK_METAL_HI);
	disc(x, y, 10, LOOK_METAL);
	disc(x, y, 8, LOOK_NAVY_LO);
	disc(x, y - 2, 3, LOOK_GOLD);
	fill_rect(x - 1, y, 3, 5, LOOK_GOLD);
}

static void leaf(int x, int y, int side, int h) {
	int edge = x + (side ? 0 : 111);
	fill_rect(x, y, 115, h, LOOK_NAVY_LO);
	fill_rect(x + 2, y + 2, 111, h - 4, LOOK_METAL_HI);
	fill_rect(x + 3, y + 4, 109, h - 7, LOOK_METAL_LO);
	fill_rect(x + 4, y + 4, 107, h - 10, LOOK_METAL);
	fill_rect(edge + 1, y + 2, 2, h - 4, LOOK_METAL_LO);
	for (int i = 0; i < 2; ++i) {
		int top = y + 13 + i * (h - 47);
		int l = x + (side ? 101 : 0);
		fill_rect(l, top, 14, 21, LOOK_NAVY_LO);
		fill_rect(l + 1, top + 1, 12, 18, LOOK_METAL_LO);
		fill_rect(l + 1, top + 3, 12, 5, LOOK_METAL_HI);
		fill_rect(l + 1, top + 8, 12, 6, LOOK_METAL);
		int bolt = x + (side ? 92 : 22);
		int by = y + 13 + i * (h - 27);
		disc(bolt, by + 1, 4, LOOK_METAL_HI);
		disc(bolt, by, 4, LOOK_METAL_LO);
		fill_rect(bolt - 2, by, 5, 1, LOOK_NAVY_LO);
	}
	y += h / 2 - 46;
	int bx = x + (side ? 0 : 37);
	fill_rect(bx, y + 37, 78, 20, LOOK_METAL_HI);
	fill_rect(bx, y + 36, 78, 20, LOOK_METAL_LO);
	fill_rect(bx + 1, y + 37, 76, 17, LOOK_NAVY_LO);
	fill_rect(bx + 2, y + 39, 74, 11, LOOK_NAVY);
}

/* The door is one object. Its status and the one action that changes
 * it belong on the PET's own information page, below the steel. */
static void lock_text(int x, int y) {
	char count[36] = "";
	const char *hint;
	bool local = duel_layer() && !layer_objs_duel_later;
	if (RP.kind == PICK_VAULT) {
		snprintf(count, sizeof count, "LIBRARY  %d / %d", D.objs.vault_count, meta_vault_need(run.depth));
		hint = "Collect more chip types.";
	} else if (local && duel_fought() && !profile.duel_beat) {
		hint = "Duel lost on this layer.";
	} else if (RP.kind == PICK_OFFICIAL && rival_clearance() < 2) {
		snprintf(count, sizeof count, "DUEL WINS  %d / 3", profile.duel_won);
		hint = profile.duel_won == 2 ? "Win the NetBattle." : "Win duels with ProtoMan.";
	} else {
		hint = local ? "Beat ProtoMan here." : "Win a duel with ProtoMan.";
	}
	SDL_Rect r = look_info(x + 2, y + 91, 226, 47, "LOCKED");
	if (*count) {
		int w = look_caps_width(count) + 10;
		look_tag(r.x + r.w - w - 3, y + 92, w, 7, count, LOOK_BAND);
	}
	fill_rect(r.x + 1, r.y + 1, r.w - 2, r.h - 1, LOOK_PAGE);
	look_text(r.x + 12, r.y + (r.h - LOOK_TEXT_H) / 2, hint, LOOK_INK, LOOK_INK_SHADE, TEXT_LEFT);
}

void vault_door(SDL_Rect room) {
	int t = RP.locked ? 0 : RP.t;
	if (t >= VAULT_OPEN) return;
	int x = room.x, y = room.y;
	int turn = SDL_clamp(t - (VAULT_RELEASE - 16), 0, 16);
	int p = SDL_max(0, t - VAULT_RELEASE);
	int slide = 151 * p * p / ((VAULT_OPEN - VAULT_RELEASE) * (VAULT_OPEN - VAULT_RELEASE));
	gfx_clip(&room);
	int height = RP.locked ? 86 : room.h;
	leaf(x - slide, y, 0, height);
	leaf(x + 115 + slide, y, 1, height);
	int cy = y + height / 2;
	for (int side = -1; side <= 1; side += 2) {
		int left = x + 115 - slide + (side > 0 ? 0 : -72 + turn * 2);
		fill_rect(left, cy - 6, 72 - turn * 2, 10, LOOK_METAL_LO);
		fill_rect(left, cy - 5, 72 - turn * 2, 5, LOOK_METAL_HI);
	}
	dial(x + 115 - slide, cy, turn);
	if (RP.locked) lock_text(x, y);
	gfx_clip(NULL);
}
