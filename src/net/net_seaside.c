/* Seaside's waterfront (docs/world/level-design/generator.md). One
 * stretch of blue floor, with Seaside 1's comb boardwalks folded
 * round a pad or a walk along a stepped coast as in Seaside 3. */
#include "net_layouts.h"

#include "game.h"
#include "net_shapes.h"
#include "net_signature.h"

/* Work outwards from opposite corners of the same field. Mirroring
 * across x = y changes which way the coast runs on the screen. */
typedef struct {
	int side;       /* +1 to the bottom of the screen, -1 to the top */
	int edge, rim;  /* the last column and row of the central field */
	bool mirror;
} Bank;

static int grid_x(const Bank *bank, int x, int y) { return WIN_C + bank->side * (bank->mirror ? y : x); }
static int grid_y(const Bank *bank, int x, int y) { return WIN_C + bank->side * (bank->mirror ? x : y); }

static void deck(const Bank *bank, int x, int y, int w, int h, int kind) {
	if (bank->side < 0) { x += w - 1; y += h - 1; }
	int i = grid_x(bank, x, y), j = grid_y(bank, x, y);
	int width = bank->mirror ? h : w, height = bank->mirror ? w : h;
	carve_shape(SHAPE_RECT, i, j, width, height);
	if (kind >= 0) add_room(i, j, width, height, kind);
}

static void jetty(const Bank *bank, int x, int y, int length) {
	int dir = (bank->mirror ? DIR_S : DIR_E) + (bank->side < 0 ? 2 : 0);
	pad_spur(grid_x(bank, x, y), grid_y(bank, x, y), dir, length);
}

/* Enter the pad straight from the field. The longer way winds round
 * three sides of it and returns to the next landing. Leave a strip of
 * open water between the two paths. */
static void harbour(const Bank *bank, int end) {
	int b = bank->rim, x = rng_range(3, bank->edge - 1);
	int reach = rng_range(3, 4), y = b + reach;
	int right = rng_range(x + 3, end - 1), left = x - 3;
	deck(bank, x, b + 1, 1, reach - 2, -1);
	deck(bank, x - 1, y - 1, 3, 3, ROOM_PAD);
	deck(bank, right, b + 1, 1, reach + 3, -1);
	deck(bank, left, y + 3, right - left, 1, -1);
	deck(bank, left, y, 1, 3, -1);
	deck(bank, left + 1, y, 1, 1, -1);
	for (int i = right - 1; i >= left && y + 4 - i <= WIN_U; i -= 2) deck(bank, i, y + 4, 1, 1, -1);
	for (int j = b + 2; j <= y + 2; j += 2) deck(bank, right + 1, j, 1, 1, -1);
}

/* A stepped boardwalk follows both shelves of the bay. Each end
 * meets a straight coast square on. A framed pad faces out to sea. */
static void headland(const Bank *bank, int end, int tip) {
	int start = rng_range(-2, 1), turn = bank->edge - 2, finish = end - rng_range(1, 2);
	int y = bank->rim + 2, last = tip + 2;
	deck(bank, start, bank->rim + 1, 1, 1, -1);
	deck(bank, start, y, turn - start, 1, -1);
	deck(bank, turn, y, 1, last - y, -1);
	deck(bank, turn, last, finish - turn + 1, 1, -1);
	deck(bank, finish, tip + 1, 1, 1, -1);
	for (int i = turn + 1; i <= finish; i += 2) deck(bank, i, last + 1, 1, 1, -1);
	jetty(bank, end, tip - 2, rng_range(1, 2));
}

/* Shorter on one bank. A comb along the straight edge of the
 * field with a landing on one end, its teeth towards open water. */
static void pier(const Bank *bank, int end) {
	int y = bank->rim + rng_range(2, 3), finish = end - rng_range(1, 2);
	/* The pad reaches four beyond the pier and one to its left. */
	int start = rng_range(y + 5 - WIN_U, 1);
	deck(bank, start, y, finish - start + 1, 1, -1);
	deck(bank, finish, bank->rim + 1, 1, y - bank->rim - 1, -1);
	for (int x = finish - 1; x >= start + 3; x -= 2) deck(bank, x, y + 1, 1, 1, -1);
	deck(bank, start, bank->rim + 1, 1, y - bank->rim + 1, -1);
	deck(bank, start - 1, y + 2, 3, 3, ROOM_PAD);
}

static void shore(const Bank *bank, bool route, bool short_bank, bool dock) {
	bool stepped = route && !short_bank;
	int end = bank->edge + 3 + stepped + rng_range(0, 1);   /* at most WIN_U - 2 */
	int near = rng_range(-2, 1);
	int tip = bank->rim + (stepped ? rng_range(2, 3) : 0);
	deck(bank, bank->edge + 1, near, end - bank->edge, tip - near + 1, ROOM_PLATFORM);
	if (short_bank) pier(bank, end);
	else if (route) headland(bank, end, tip);
	else harbour(bank, end);
	/* Where the shelf stops short, let the field's edge break into
	 * short fingers, as on the rims of Seaside 2. */
	if (dock)
		for (int y = near - 2; y >= -bank->rim; y -= 2) deck(bank, bank->edge + 1, y, 1, 1, -1);
}

/* Keep at least three panels to walk on round a rectangular pool.
 * Place the room's anchor only after the floor has its final shape. */
static void basin(int a, int b, int size) {
	int w = rng_range(2, 4), h = 2 + size;
	int x = WIN_C + rng_range(3 - a, a - w - 2);
	int y = WIN_C + rng_range(3 - b, b - h - 2);
	carve_void(x, y, w, h);
}

/* Half widths up to seven leave both far corners in the window.
 * The signature is the open middle. Its two wings are part of the
 * same floor, each a room for the dealer or the other services. */
void layout_seaside(bool route, int size, int sig) {
	int a = 5 + rng_range(0, 1) + (size > 0);
	int b = size == 2 ? 7 : (route ? 5 : 6) + rng_range(0, 1);
	bool mirror = rng_range(0, 1) != 0;
	int x = mirror ? b : a, y = mirror ? a : b;
	carve_shape(SHAPE_RECT, WIN_C - x, WIN_C - y, 2 * x + 1, 2 * y + 1);
	if (sig == SIG_LAGOON) basin(x, y, size);
	layer.sig_room = add_room(WIN_C - x, WIN_C - y, 2 * x + 1, 2 * y + 1, ROOM_FIELD);
	Bank bank = { rng_range(0, 1) ? 1 : -1, a, b, mirror };
	bool pair = !layer.boss_layer && rng_range(0, 2) == 0;
	bool dock = rng_range(0, 1) != 0;
	shore(&bank, route, false, dock);
	bank.side = -bank.side;
	shore(&bank, route, !pair, !dock);
}
