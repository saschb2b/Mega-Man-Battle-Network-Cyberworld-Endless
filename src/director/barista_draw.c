/* Cafe Shift. The ticket stays pinned over the NetCafe counter. The same
 * porcelain cup sits under MegaMan's hand through every change. */
#include "barista.h"

#include "bn6.h"
#include "cafe_game.h"
#include "gfx.h"
#include "pet_look.h"

#define INK    rgba(73, 41, 46, 255)
#define ROAST  rgba(116, 56, 38, 255)
#define LATTE  rgba(193, 111, 63, 255)
#define TOAST  rgba(232, 161, 98, 255)
#define CREAM  rgba(255, 227, 181, 255)
#define PAPER  rgba(255, 249, 218, 255)
#define ROSE   rgba(216, 63, 69, 255)
#define DARK   rgba(142, 41, 61, 255)
#define CLEAR  rgba(0, 0, 0, 0)

static const char *const names[BREW_STEPS][BREW_OPTIONS] = {
	{ "Espresso", "Mocha", "Decaf" }, { "No milk", "Milk", "Oat milk" },
	{ "No sugar", "1 sugar", "2 sugars" }, { "Plain", "Foam", "Cocoa" }
};

/* Half-pixel rounding keeps the top of a wide saucer flat. The
 * largest radius in height is seven. Batch its rows on handhelds. */
static void oval(int x, int y, int w, int h, SDL_Color c) {
	SDL_Rect rows[16];
	int d = 0, count = 0;
	if (h > 7) return;
	for (int k = h; k >= 0; --k) {
		int j = k ? 2 * k - 1 : 0;
		while (d < w && 4 * (d + 1) * (d + 1) * h * h + j * j * w * w <= 4 * w * w * h * h) ++d;
		rows[count++] = (SDL_Rect){ x - d, y - k, 2 * d + 1, 1 };
		if (k) rows[count++] = (SDL_Rect){ x - d, y + k, 2 * d + 1, 1 };
	}
	fill_rects(rows, count, c);
}

static void counter(int x, int y) {
	fill_rect(x, y, 240, 2, INK);
	fill_rect(x, y + 2, 240, 27, TOAST);
	for (int i = 0; i < 3; ++i) {
		fill_rect(x, y + 2 + i * 9, 240, 1, CREAM);
		fill_rect(x, y + 10 + i * 9, 240, 1, LATTE);
		for (int j = 0; j < 5; ++j) {
			int u = x + (i * 13 + j * 23) % 97;
			fill_rect(u, y + 4 + i * 9 + j, 6 + i, 1, j % 2 ? LATTE : CREAM);
		}
	}
	fill_rect(x, y + 29, 240, 7, INK);
	fill_rect(x, y + 29, 240, 2, ROSE);
	fill_rect(x, y + 31, 240, 2, DARK);
}

/* Silhouettes for the ingredient tray and the pour. */
static void bean(int x, int y) {
	oval(x, y, 7, 5, INK);
	oval(x, y - 1, 5, 3, ROAST);
	fill_rect(x - 4, y - 3, 5, 1, LATTE);
	for (int i = -4; i <= 4; ++i)
		fill_rect(x + i, y - i / 2, 2, 1, TOAST);
}

static void cube(int x, int y, bool sugar) {
	fill_rect(x - 5, y - 5, 10, 10, INK);
	fill_rect(x - 4, y - 4, 8, 8, sugar ? LOOK_METAL : ROAST);
	fill_rect(x - 4, y - 4, 6, 6, sugar ? LOOK_PAGE : LATTE);
	fill_rect(x - 3, y - 3, 4, 1, sugar ? LOOK_EDGE_HI : TOAST);
}

static void carton(int x, int y, bool oat) {
	SDL_Color band = oat ? LATTE : LOOK_EDGE_LO;
	fill_rect(x - 6, y - 5, 12, 14, INK);
	fill_rect(x - 5, y - 7, 10, 2, INK);
	fill_rect(x - 4, y - 9, 8, 2, INK);
	fill_rect(x - 5, y - 4, 10, 12, oat ? CREAM : LOOK_METAL);
	fill_rect(x - 5, y - 4, 7, 11, PAPER);
	fill_rect(x - 5, y - 4, 10, 2, band);
	fill_rect(x - 3, y - 8, 6, 2, band);
	fill_rect(x - 4, y - 6, 8, 2, PAPER);
	oval(x - 2, y + 2, 2, 3, band);
	fill_rect(x - 5, y + 6, 7, 2, band);
}

static void whipped(int x, int y, bool cocoa) {
	for (int i = 0; i < 3; ++i) {
		oval(x + i % 2, y - 3 * i, 8 - i * 2, 3, CREAM);
		oval(x + i % 2, y - 3 * i - 1, 7 - i * 2, 2, PAPER);
	}
	fill_rect(x, y - 11, 3, 3, PAPER);
	if (cocoa) {
		for (int i = 0; i < 8; ++i)
			fill_rect(x - 4 + i, y - (5 * i + 2) % 8, 2, 2, ROAST);
	}
}

static void token(int x, int y, int step, int choice) {
	if (step == BREW_BASE) {
		if (!choice) {
			bean(x + 4, y - 3);
			bean(x - 4, y + 3);
		} else if (choice == 1) {
			cube(x + 4, y - 3, false);
			bean(x - 4, y + 3);
		} else {
			bean(x - 3, y + 2);
			oval(x + 4, y - 4, 5, 3, LOOK_GREEN);
			fill_rect(x + 2, y - 5, 5, 1, LOOK_GREEN_HI);
		}
	} else if (step == BREW_MILK) carton(x, y, choice == 2);
	else if (step == BREW_SUGAR) {
		cube(x + (choice == 2 ? -4 : 0), y, true);
		if (choice == 2) cube(x + 4, y + 1, true);
	} else whipped(x, y + 4, choice == 2);
	if (!choice && step) {
		for (int i = -8; i <= 8; ++i) {
			fill_rect(x + i, y - i - 1, 1, 4, DARK);
			fill_rect(x + i, y - i - 2, 1, 3, ROSE);
		}
	}
}

static SDL_Color coffee(const Barista *b) {
	if (b->cup[BREW_MILK] == 1) return TOAST;
	if (b->cup[BREW_MILK] == 2) return LATTE;
	return b->cup[BREW_BASE] == 0 ? rgba(33, 22, 32, 255) : ROAST;
}

static void saucer(int x, int y) {
	oval(x + 1, y + 15, 20, 5, ROAST);
	oval(x, y + 14, 20, 5, LOOK_METAL);
	oval(x, y + 13, 20, 4, PAPER);
	oval(x, y + 13, 15, 3, LOOK_METAL);
}

static void topping(int x, int y, const Barista *b) {
	if (b->guest != FRIEND_ROLL || b->cup[BREW_TOP] != 2) {
		whipped(x, y, b->cup[BREW_TOP] == 2);
		return;
	}
	/* Roll drinks half the heart. The other half stays in the foam. */
	oval(x, y, 11, 3, CREAM);
	oval(x - 1, y - 1, 10, 2, PAPER);
	if (b->serve < BREW_REACT) {
		oval(x - 4, y - 2, 4, 2, ROAST);
		for (int i = 0; i < 3; ++i) fill_rect(x - 6 + 2 * i, y + i, 6 - 2 * i, 1, ROAST);
	}
	oval(x + 4, y - 2, 4, 2, ROAST);
	for (int i = 0; i < 3; ++i) fill_rect(x, y + i, 6 - 2 * i, 1, ROAST);
}

static void cup(int x, int y, const Barista *b, int tick) {
	oval(x + 13, y + 6, 6, 5, INK);
	oval(x + 13, y + 6, 5, 4, PAPER);
	oval(x + 13, y + 6, 3, 2, LATTE);
	oval(x, y + 11, 10, 4, INK);
	for (int i = 0; i < 13; ++i) {
		int w = 14 - i*i / 30;
		fill_rect(x - w, y + i, 2 * w + 1, 1, INK);
		fill_rect(x - w + 1, y + i, 2 * w - 1, 1, LOOK_EDGE_LO);
		fill_rect(x - w + 3, y + i, 2 * w - 8, 1, LOOK_EDGE);
		if (i < 10) fill_rect(x - w + 3, y + i, 2, 1, LOOK_EDGE_HI);
	}
	oval(x, y, 14, 5, INK);
	oval(x, y, 13, 4, PAPER);
	oval(x, y, 12, 3, LOOK_METAL_LO);
	oval(x, y, 11, 3, b->cup[BREW_BASE] < 0 ? LOOK_METAL_HI : coffee(b));
	oval(x, y + 9, 5, 4, LOOK_EXIT);
	oval(x, y + 9, 4, 3, PAPER);
	oval(x, y + 9, 3, 2, LATTE);
	for (int i = -1; i < 2; ++i) fill_rect(x + i, y + 9 - i, 1, 1, INK);
	if (b->cup[BREW_BASE] < 0) return;
	if (b->cup[BREW_TOP] > 0) topping(x, y, b);
	else if (b->cup[BREW_MILK] > 0) {
		oval(x - 1, y + 1, 7, 2, CREAM);
		oval(x, y + 1, 5, 1, coffee(b));
	}
	if (b->serve >= BREW_LIFT) return;
	for (int i = 0; i < 2; ++i) {
		int h = (tick / 3 + i * 14) % 27;
		int u = (h / 4) % 2 ? 2 : 0;
		fill_rect(x - 7 + i * 12 + u, y - 10 - h, 2, 5, rgba(255, 247, 215, 210 - h * 6));
		fill_rect(x - 5 + i * 12 - u, y - 13 - h, 2, 4, rgba(255, 247, 215, 190 - h * 6));
	}
}

/* A glass server. The streamer starts at its spout as MegaMan
 * raises the pot. Shake the topping over the foam at the end. */
static void pot(int x, int y, SDL_Color c) {
	oval(x - 6, y, 4, 5, INK);
	oval(x - 6, y, 2, 3, LOOK_METAL);
	oval(x, y + 2, 7, 7, INK);
	oval(x, y + 2, 6, 6, CREAM);
	oval(x, y + 3, 6, 5, c);
	fill_rect(x - 5, y - 6, 14, 3, INK);
	fill_rect(x - 4, y - 5, 11, 1, LOOK_METAL_HI);
	fill_rect(x - 2, y - 8, 4, 2, INK);
	fill_rect(x - 4, y, 2, 5, CREAM);
}

/* Each pose is a frame from MegaMan's own battle sheet. The cup and
 * the server stay at the same scale as his hand. Return the grip so
 * the prop follows that hand, including the final flick of the wrist. */
static SDL_Point prepare(int x, int y, const Barista *b) {
	int t = b->pour;
	if (t < 4 || t >= 18) {
		cafe_clerk(x, y, CLERK_BEND, 1);
		return (SDL_Point){ x + 31, y + 5 };
	}
	if (t < 6 || t >= 16) {
		cafe_clerk(x + 2, y, CLERK_REACH, 0);
		return (SDL_Point){ x + 23, y - 1 };
	}
	if (b->step == BREW_SUGAR) {
		/* Once released, both cubes fall from the same point. */
		if (t >= 13) cafe_clerk(x + 1, y + 1, CLERK_TOSS, 3);
		else cafe_clerk(x - 11, y - 2, CLERK_TOSS, 2);
		return (SDL_Point){ x + 47, y - 13 };
	}
	int shake = b->step == BREW_TOP && b->choice == 2 ? t / 2 % 2 * 3 : 0;
	int dip = b->step == BREW_MILK ? 1 : 0;
	int u = x - 8 + dip, v = y - 1 + dip - shake;
	cafe_clerk(u, v, CLERK_REACH, 1);
	return (SDL_Point){ u + 46, v - 14 };
}

static void present(int x, int y, const Barista *b) {
	int t = b->serve;
	if (t < 4) cafe_clerk(x, y, CLERK_BEND, 0);
	else if (t < 9) cafe_clerk(x + t - 3, y + 5, CLERK_TOSS, 3);
	else if (t < 14) cafe_clerk(x + 7, y + 5, CLERK_TOSS, 2);
	else if (t < BREW_LIFT) cafe_clerk(x + BREW_LIFT - t, y, CLERK_REACH, 1);
	else if (t < BREW_SIP) cafe_clerk(x, y, CLERK_READY, 0);
	else if (t < BREW_REACT) cafe_clerk(x, y - 1, CLERK_BEND, 1);
	else if (b->guest == FRIEND_GUTS && !b->refill && t < BREW_REACT + 13)
		cafe_clerk(x + 16, y + 6, CLERK_STARTLED, (t - BREW_REACT) / 2);
	else if (t < BREW_REACT + 14) cafe_clerk(x, y - 1, CLERK_REACH, 3);
	else cafe_clerk(x, y, CLERK_READY, 0);
}

static SDL_Point server(int x, int y, const Barista *b, int tick) {
	bool skip = b->pour && b->step && !b->choice;
	if (b->pour && !skip) return prepare(x, y, b);
	if (b->serve) present(x, y, b);
	else if (skip) {
		/* No milk, sugar or topping. Nod instead of reaching for it. */
		int t = b->pour;
		cafe_clerk(x, y - 2, CLERK_BEND, t / 5);
	} else if (b->reach) cafe_clerk(x + 1, y - 1, CLERK_REACH, b->reach > 5 ? 0 : 1);
	else if (tick % 168 < 16) cafe_clerk(x, y - 2, CLERK_BEND, tick % 168 / 4);
	else cafe_clerk(x, y - (tick % 60 < 30), CLERK_READY, 0);
	return (SDL_Point){ 0, 0 };
}

static void sugar(int x, int y, int t, int count) {
	for (int i = 0; i < count; ++i) {
		int d = t - 8 - i * 3;
		if (d < 0) cube(x + i * 6, y - 2 - i * 5, true);
		else if (d < 5) cube(x + 2 * d + i * 5, y + d * d * 3 / 2, true);
	}
}

static void pour(SDL_Point grip, const Barista *b) {
	int t = b->pour, k = b->step;
	if (t < 3 || t >= 18 || (k && !b->choice)) return;
	int x = grip.x + 6, y = grip.y;
	if (k == BREW_BASE) y -= 3;
	if (k == BREW_SUGAR) {
		sugar(grip.x, y, t, b->choice);
		return;
	}
	if (k == BREW_TOP && b->choice == 2) {
		cube(x, y, false);
		fill_rect(x - 5, y + 3, 10, 3, INK);
		fill_rect(x - 4, y + 4, 8, 1, PAPER);
		if (t < 6 || t >= 16) return;
		for (int i = 0; i < 7; ++i) {
			int h = (t * 3 + i * 5) % 18;
			fill_rect(x + i - 2 + h / 3, y + 6 + h, 2, 2, ROAST);
		}
		return;
	}
	if (k == BREW_BASE) pot(x, y, coffee(b));
	else if (k == BREW_MILK) carton(x, y, b->choice == 2);
	else {
		/* Piping bag, pointed down at the foam. */
		for (int i = 0; i <= 8; ++i) {
			fill_rect(x - 5 + i, y - 5 + 2 * i, 12 - i, 2, INK);
			fill_rect(x - 4 + i, y - 5 + 2 * i, 10 - i, 2, PAPER);
		}
		fill_rect(x - 4, y - 6, 9, 3, ROSE);
	}
	if (t < 6 || t >= 16) return;
	int spout = k == BREW_BASE ? -4 : k == BREW_MILK ? -7 : 12;
	SDL_Color c = k == BREW_BASE ? coffee(b) : PAPER;
	for (int i = 0; i < 8; ++i) {
		int h = t - i;
		if (h < 6 || h > 10) continue;
		int u = x + 5 + i / 2, v = y + spout + (33 - spout) * i / 8;
		fill_rect(u, v, 4, 4, c);
		fill_rect(u, v, 1, 3, CREAM);
	}
}

static void ticket(int x, int y, const Barista *b) {
	fill_rect(x + 2, y + 3, 135, 88, INK);
	fill_rect(x, y, 135, 88, PAPER);
	fill_rect(x, y, 135, 17, DARK);
	fill_rect(x, y + 1, 135, 14, ROSE);
	for (int k = 0; k < 22; ++k)
		fill_rect(x + 2 + k * 6, y + 88, 4, 2, PAPER);
	look_text(x + 44, y + 1, b->name, PAPER, DARK, TEXT_CENTER);
	for (int i = 0; i < BREW_STEPS; ++i) {
		int v = y + 20 + i * 16;
		bool match = b->cup[i] == b->want[i];
		if (i == b->step) fill_rect(x + 2, v, 85, 15, b->fix ? TOAST : CREAM);
		if (match) {
			for (int j = 0; j < 3; ++j) fill_rect(x + 4 + j, v + 7 + j, 2, 2, LOOK_GREEN_LO);
			for (int j = 0; j < 6; ++j) fill_rect(x + 7 + j, v + 9 - j, 2, 2, LOOK_GREEN_LO);
		} else if (b->cup[i] >= 0) {
			for (int j = 0; j < 6; ++j) {
				fill_rect(x + 6 + j, v + 5 + j, 2, 2, DARK);
				fill_rect(x + 6 + j, v + 10 - j, 2, 2, DARK);
			}
		} else if (i == b->step) look_arrow(x + 6, v + 7, true);
		else fill_rect(x + 7, v + 7, 3, 2, TOAST);
		look_text(x + 17, v, names[i][b->want[i]], INK, CLEAR, TEXT_LEFT);
	}
	if (b->step && !b->serve && !b->pour) look_vertical_arrow(x + 78, y + 8 + b->step * 16, false);
	look_caps(x + 97, y + 63, "ORDER", ROAST, CLEAR);
	for (int i = 0; i < BREW_STEPS; ++i)
		fill_rect(x + 95 + 9 * i, y + 73, 7, 4, b->cup[i] < 0 ? TOAST : b->cup[i] == b->want[i] ? LOOK_GREEN_LO : ROSE);
}

static void tray(int x, int y, const Barista *b) {
	fill_rect(x, y + 101, 240, 59, LOOK_EXIT);
	if (b->step < BREW_STEPS) {
		int k = b->step;
		for (int i = 0; i < BREW_OPTIONS; ++i) {
			int u = x + 42 + i * 78;
			bool lit = i == b->choice;
			look_box(u - 35, y + 106, 70, 49, lit ? LOOK_NAVY : LOOK_NAVY_LO);
			token(u, y + 124, k, i);
			cafe_caption(u, y + 140, names[k][i], lit);
			if (!lit || b->pour) continue;
			look_corners(u - 36, y + 105, 72, 51);
			cafe_key(u, y + 107, true);
			look_arrow(u - 29, y + 121, false);
			look_arrow(u + 21, y + 121, true);
		}
	} else {
		for (int i = 0; i < BREW_STEPS; ++i) {
			int u = x + 30 + 60 * i;
			token(u, y + 122, i, b->cup[i]);
			cafe_caption(u, y + 140, names[i][b->cup[i]], false);
		}
		if (!b->serve) cafe_action(x + 54, y + 98, "SERVE");
		else cafe_caption(x + 120, y + 99, b->name, true);
	}
}

static void surprise(int x, int y, int t, const Barista *b) {
	if (t >= BREW_SERVE - BREW_REACT) return;
	if (b->guest == FRIEND_ROLL) {
		Sprite *heart = sprite_get(SPR_ATTACK, BN6_BATTLE_ROLL);
		if (heart) sprite_draw_frame(heart, 4, 0, x, y - t / 2, false, 0, FX_HALF);
		return;
	}
	bool bitter = b->guest == FRIEND_GUTS && !b->refill;
	Sprite *s = sprite_get(SPR_HIT, bitter ? BN6_FX_BURST : BN6_FX_SPARKLE);
	int anim = bitter ? 0 : 8;
	int n = sprite_frame_count(s, anim);
	if (n) sprite_draw_frame(s, anim, t * n / (BREW_SERVE - BREW_REACT), x, y, false, 0, 0);
}

/* Slide the cup and saucer together. Leave the saucer on the wood
 * as the customer takes a sip, then let the first taste register. */
static void handoff(int x, int y, const Barista *b, int tick, SDL_Point grip) {
	int t = b->serve, slide = t < BREW_LIFT ? t : BREW_LIFT;
	int u = x + 76 + (slide > 6 ? (slide - 6) * 88 / (BREW_LIFT - 6) : 0);
	int v = y + 73;
	int guest = x + 214 - (slide > 8 ? (slide - 8) * 46 / (BREW_LIFT - 8) : 0);
	int face = y + 31 + slide * 2 / BREW_LIFT;
	int lift = 0;
	if (t > BREW_LIFT && t < BREW_REACT) {
		/* Briefly hold the rim at the mouth, with space for foam. */
		int d = t - BREW_SIP;
		lift = d < -4 ? (t - BREW_LIFT) * 34 / (BREW_SIP - BREW_LIFT - 4) :
			d > 4 ? (BREW_REACT - t) * 34 / (BREW_REACT - BREW_SIP - 4) : 34;
		if (b->cup[BREW_TOP] > 0 && b->guest != FRIEND_ROLL) lift = lift * 27 / 34;
	}
	if (t >= BREW_REACT) {
		int k = t - BREW_REACT;
		if (b->guest == FRIEND_GUTS && !b->refill) guest += (k / 2 % 2 ? 1 : -1) * (4 - k / 6);
		else if (b->guest == FRIEND_MICK) guest += k < 12 ? k / 2 : 12 - k / 2;
		else if (b->guest == FRIEND_GLIDE) face += k < 12 ? k / 3 : 8 - k / 3;
		else face -= k * (24 - k) / 36;
		surprise(guest + 36, y + 27, k, b);
	}
	if (t < 10) ticket(x + 102, y + 4 - 10 * t, b);
	cafe_call(b->face, guest, face, 0);
	saucer(u, v);
	Barista contents = *b;
	if (b->pour && b->pour < 10) contents.cup[b->step] = -1;
	cup(u - lift / 4, v - lift, &contents, tick);
	pour(grip, b);
}

void barista_draw(int x, int y, int tick) {
	const Barista *b = barista_view();
	fill_rect(x, y, 240, 66, rgba(89, 46, 34, 57));
	if (b->serve < 7) cafe_title(x + 53, y + 2 - 3 * b->serve, "Cafe Shift");
	SDL_Point grip = server(x + 28, y + 59, b, tick);
	counter(x, y + 66);
	handoff(x, y, b, tick, grip);
	tray(x, y, b);
}
