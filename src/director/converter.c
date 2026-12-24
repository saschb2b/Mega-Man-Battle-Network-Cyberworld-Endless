/* Energy Converter. Slide a settled jewel under an incoming one
 * to take the whole sandwich. A block stops a search for a jewel.
 * The next hit keeps the charge alive until MegaMan fires it. */
#include "converter.h"

#include "achievements.h"
#include "audio.h"
#include "cafe_game.h"
#include "emu.h"

enum { LONG_CHAIN = 10 };   /* the Navi Log's */
static Converter game;

const Converter *converter_view(void) { return &game; }
int converter_result(void) { return game.done ? MISSED : PLAYING; }

static int strength(unsigned smash) { return 30 + 20 * (int)smash; }

static unsigned knockout(int maximum) { return 100 + 2 * (unsigned)maximum; }

/* The machine has its own roll. Never move the adventure's RNG. */
static unsigned pick(int n) {
	game.seed = 1664525u * game.seed + 1013904223u;
	return (game.seed >> 8) % (unsigned)n;
}

static int stone(int kind, int round) {
	if (kind == CONV_BLOCK) return kind;
	return 1 + (kind - 1 + round % 8) % 8;
}

void converter_start(int round, unsigned beat) {
	/* The first two incoming jewels can each be caught in one
	 * swap. The colours change between attempts, the move stays. */
	static const int front[] = { 1, 2, 3, 4, 5, 6 };
	static const int col[] = { 2, 4, 1, 5 };
	static const int kind[] = { 4, 6, CONV_BLOCK, 8 };
	unsigned best = round ? game.best : 0;
	game = (Converter){ .x = 2, .y = 1, .hp = strength(0), .maximum = strength(0),
		.seed = beat ^ ((unsigned)round * 239u), .best = best };
	for (int c = 0; c < CONV_W; ++c) {
		game.stack[c][0] = CONV_BLOCK;
		game.stack[c][1] = stone(front[c], round);
		game.height[c] = 2;
	}
	for (int c = 0; c < CONV_W; c += CONV_W - 1)
		game.stack[c][game.height[c]++] = stone(c ? 8 : 7, round);
	for (int i = 0; i < CONV_DROPS; ++i)
		game.fall[i] = (ConverterDrop){ col[i], (4 + 3 * i) * CONV_UNIT, stone(kind[i], round) };
	game.follow = stone(3, round);
}

static int remove_at(int c, int row) {
	if (row >= game.height[c]) return 0;
	int kind = game.stack[c][row];
	--game.height[c];
	for (int i = row; i < game.height[c]; ++i) game.stack[c][i] = game.stack[c][i + 1];
	game.stack[c][game.height[c]] = 0;
	return kind;
}

static int insert_at(int c, int row, int kind) {
	if (!kind) return -1;
	if (row > game.height[c]) row = game.height[c];
	for (int i = game.height[c]; i > row; --i) game.stack[c][i] = game.stack[c][i - 1];
	game.stack[c][row] = kind;
	++game.height[c];
	return row;
}

static void exchange(void) {
	int x = game.x, y = game.y;
	int left = remove_at(x, y), right = remove_at(x + 1, y);
	if (!left && !right) return;
	game.destination[0] = insert_at(x, y, right);
	game.destination[1] = insert_at(x + 1, y, left);
	game.settle[x] = game.settle[x + 1] = 0;
	game.swapped = CONV_SWAP;
	game.sx = x;
	game.sy = y;
	audio_sfx(SFX_CHIP_SELECT);
}

static void move(uint32_t held, uint32_t press) {
	uint32_t dir = held & (KEY_LEFT | KEY_RIGHT | KEY_DOWN | KEY_UP);
	if (!dir) { game.repeat = 0; return; }
	if (!(press & dir) && game.repeat && --game.repeat) return;
	game.repeat = press & dir ? 12 : 4;
	int x = game.x + !!(dir & KEY_RIGHT) - !!(dir & KEY_LEFT);
	int y = game.y + !!(dir & KEY_UP) - !!(dir & KEY_DOWN);
	if (x >= 0 && x < CONV_W - 1) game.x = x;
	if (y >= 0 && y < CONV_H) game.y = y;
	if (x == game.x && y == game.y) audio_sfx(SFX_CURSOR);
}

static void fire(void) {
	if (!game.charge) return;
	unsigned amount = game.chain * game.pieces;
	game.charge = 0;
	game.pieces = 0;
	/* Overflow can cash in a fresh chain while the last virus is
	 * still disappearing. There's no target for a second knockout. */
	if (!game.hp) return;
	game.shot = CONV_SHOT;
	game.enter = 0;
	if (amount >= (unsigned)game.hp) {
		game.hp = 0;
		++game.smash;
		amount += knockout(game.maximum);
	} else game.hp -= (int)amount;
	game.score += amount;
	if (game.score > game.best) game.best = game.score;
	audio_sfx(SFX_SWORD);
}

static void clear(int c, int low, int kind) {
	int n = game.height[c] - low + 1;
	game.start[c] = low;
	game.count[c] = n;
	/* Store the actual sandwich. The player can already move a
	 * neighbour into this column while it flashes away. */
	for (int k = 0; k < n - 1; ++k) game.flash[c][k] = game.stack[c][low + k];
	game.flash[c][n - 1] = kind;
	game.settle[c] = 0;
	game.glow[c] = CONV_CLEAR;
	game.height[c] = low;
	if (!game.charge) game.chain = 0;
	if (++game.chain == LONG_CHAIN) achievement_earn(AC_CHAIN);
	game.pieces += n;
	/* A taller column takes longer to dissolve. The timer on the
	 * chain meter renews even if the previous shot is still visible. */
	game.charge = game.window = 120 + 30 * (n - 2);
	audio_sfx(game.chain == 1 ? SFX_ITEM : SFX_GAUGE_FULL);
}

static void land(int c, int kind) {
	for (int i = game.height[c] - 1; i >= 0; --i) {
		if (game.stack[c][i] == kind) { clear(c, i, kind); return; }
		if (game.stack[c][i] == CONV_BLOCK) break;
	}
	if (game.height[c] == CONV_H) {
		fire();
		game.enter = 0;
		game.over = 1;
		audio_sfx(SFX_CANCEL);
		return;
	}
	game.stack[c][game.height[c]++] = kind;
	game.settle[c] = 6;
	audio_sfx(SFX_STEP);
}

/* Equal spacing in the stream above the playfield. A turn in a
 * tall column does not pull the next piece forward. One lands before it
 * starts over: from the third knockout on they come six down at a time,
 * and most are past an empty column's floor without having been on it. */
static void stream(void) {
	int speed = 5 + (game.smash >= 9 ? 3 : (int)game.smash / 3);
	for (int i = 0; i < CONV_DROPS; ++i) {
		ConverterDrop *d = &game.fall[i];
		d->y -= speed;
		if (d->kind && d->y <= game.height[d->col] * CONV_UNIT) {
			land(d->col, d->kind);
			if (game.over) return;
			d->kind = 0;
		}
		if (d->y >= 0) continue;
		d->y += 3 * CONV_DROPS * CONV_UNIT;
		/* The next orange can take the one we just traded
		 * away, if we can bring it across in time. */
		d->col = game.follow ? 0 : (int)pick(CONV_W);
		d->kind = game.follow ? game.follow : 1 + (int)pick(CONV_BLOCK);
		game.follow = 0;
	}
}

static void effects(void) {
	if (game.swapped) --game.swapped;
	for (int c = 0; c < CONV_W; ++c) {
		if (game.glow[c]) --game.glow[c];
		if (game.settle[c]) --game.settle[c];
	}
	if (game.enter) --game.enter;
	if (game.shot) {
		if (--game.shot == CONV_SHOT - 3) audio_sfx(game.hp ? SFX_HIT : SFX_DELETE);
		if (!game.shot && !game.hp) {
			game.hp = game.maximum = strength(game.smash);
			/* The CRT stays empty after a knockout. The next virus
			 * finishes blinking in before even a two-piece chain
			 * could fire. Overflow interrupts the entrance. */
			if (!game.over) game.enter = CONV_EMPTY + CONV_BLINK - CONV_SHOT;
		}
	}
}

void converter_keys(uint32_t held, uint32_t press) {
	effects();
	if (game.over) {
		if (game.over < CONV_SHOT) ++game.over;
		else if (press & KEY_A) game.done = true;
		return;
	}
	move(held, press);
	if (press & KEY_A) {
		game.running = true;
		exchange();
	}
	if (!game.running) return;
	stream();
	if (game.charge == 1) fire();
	else if (game.charge) --game.charge;
}

void converter_describe(FILE *f) {
	const Converter *g = &game;
	const char *phase = g->over ? "over" : g->running ? "play" : "ready";
	fprintf(f, "convert %s at %d %d hp %d score %u best %u smash %u chain %u charge %d heights",
		phase, g->x, g->y, g->hp, g->score, g->best, g->smash, g->chain, g->charge);
	for (int i = 0; i < CONV_W; ++i) fprintf(f, " %d", g->height[i]);
	fputc('\n', f);
}
