/* The Judge Tree stands on its own base, in front of the red court in
 * its map. Keep that whole piece off the walkable floor on a layer.
 * docs/world/level-design/side-pieces.md, The Judge Tree. */
#include "judge_tree.h"

#include <stdlib.h>
#include <string.h>

#include "bn6_map.h"
#include "debug.h"

enum { WIDTH = BN6_JUDGE_TREE_W, HEIGHT = BN6_JUDGE_TREE_H, ENTRIES = BN6_JUDGE_TREE_TILES, RIM = 3 };

struct JudgeTree { uint16_t tile[HEIGHT][WIDTH]; };

/* On the second plane a blank row separates the roots from the first
 * walkway's panel middles. Take no court tiles from the plane behind it. */
JudgeTree *judge_tree_learn(const AreaSrc *a) {
	if (a->layers < 2) return NULL;
	int left = a->tw, right = -1, top = -1, n = 0, y;
	for (y = 0; y < a->th; ++y) {
		int before = n;
		for (int x = 0; x < a->tw; ++x) {
			if (!(a->tile[1][y * a->tw + x] & 0x3FF)) continue;
			if (top < 0) top = y;
			if (x < left) left = x;
			if (x > right) right = x;
			++n;
		}
		if (n && before == n) break;
	}
	if (y == a->th || n != ENTRIES || right - left + 1 != WIDTH || y - top != HEIGHT) return NULL;
	JudgeTree *tree = malloc(sizeof *tree);
	if (tree)
		for (int k = 0; k < HEIGHT; ++k)
			memcpy(tree->tile[k], &a->tile[1][(top + k) * a->tw + left], sizeof tree->tile[k]);
	return tree;
}

typedef struct { int x, y; bool mirror; } Site;

/* Prefer the edge of a room to a catwalk. The console runs down-right
 * for three panels, or down-left with the whole tree mirrored. */
static int rim(const NetLayout *lay, int x, int y, bool mirror) {
	int across = mirror ? lay->gw : 1, down = mirror ? 1 : lay->gw;
	if (x + (mirror ? 1 : RIM - 1) >= lay->gw || y + (mirror ? RIM - 1 : 1) >= lay->gh) return 0;
	int score = 1;
	for (int k = 0; k < RIM; ++k) {
		int i = y * lay->gw + x + k * across;
		if (lay->cell[i] != C_PATH || lay->cell[i - down] || (lay->level && lay->level[i])) return 0;
		score += lay->cell[i + down] == C_PATH;
	}
	return score;
}

/* Validate all the way to the roots before writing even one tile. */
static bool fits(const JudgeTree *tree, const uint16_t *map, int tw, int th, Site s) {
	if (s.x < 0 || s.y < 0 || s.x + WIDTH > tw || s.y + HEIGHT > th) return false;
	for (int y = 0; y < HEIGHT; ++y)
		for (int x = 0; x < WIDTH; ++x) {
			if (!(tree->tile[y][x] & 0x3FF)) continue;
			int at = (s.y + y) * tw + s.x + (s.mirror ? WIDTH - 1 - x : x);
			if ((map[at] | map[tw * th + at]) & 0x3FF) return false;
		}
	return true;
}

bool judge_tree_place(const JudgeTree *tree, const NetLayout *lay, uint16_t *map, int tw, int th) {
	Site best = { 0 };
	int score = 0;
	for (int y = 1; y < lay->gh; ++y)
		for (int x = 1; x < lay->gw; ++x)
			for (int mirror = 0; mirror < 2; ++mirror) {
				int candidate = rim(lay, x, y, mirror);
				if (candidate <= score) continue;
				int X, Y;
				netmap_world(x, y, &X, &Y);
				/* The panel's top vertex, then the console's left end
				 * 13 tile rows below the top of the stamp with its gap. */
				int u = area_px(tw, X, Y), v = area_py(th, X, Y) - 12;
				Site s = { u / 8 - (mirror ? WIDTH : 0), v / 8 - 13, mirror };
				if (!fits(tree, map, tw, th, s)) continue;
				best = s;
				score = candidate;
			}
	if (!score) return false;
	for (int y = 0; y < HEIGHT; ++y)
		for (int x = 0; x < WIDTH; ++x) {
			uint16_t e = tree->tile[y][x];
			if (!(e & 0x3FF)) continue;
			int at = (best.y + y) * tw + best.x + (best.mirror ? WIDTH - 1 - x : x);
			map[tw * th + at] = e ^ (best.mirror ? 0x400 : 0);
		}
	if (emu_debug_on()) fprintf(stderr, "judge tree at tile %d,%d mirror %d\n", best.x, best.y, best.mirror);
	return true;
}
