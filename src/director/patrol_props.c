/* patrol_props.h. A letter is a colour, a dot is nothing. */
#include "patrol_props.h"

#include "gfx.h"
#include "pet_look.h"

#define ROWS(a) a, (int)(sizeof a / sizeof *a)

static const struct { char key; SDL_Color c; } ink[] = {
	{ '#', { 0, 49, 74, 255 } }, { 'o', { 247, 173, 33, 255 } }, { 'd', { 206, 107, 24, 255 } }, { 'y', { 255, 230, 90, 255 } },
	{ 'r', { 165, 49, 74, 255 } }, { 'p', { 231, 90, 107, 255 } }, { 'w', { 255, 255, 255, 255 } }, { 's', { 165, 189, 214, 255 } },
	{ 'b', { 16, 140, 239, 255 } }, { 'c', { 107, 222, 255, 255 } }, { 'g', { 8, 189, 115, 255 } }, { 'l', { 74, 231, 115, 255 } },
	{ 'k', { 0, 123, 74, 255 } }
};

/* A picture's foot in the middle at x, y. What is under `floor` has gone
 * down into something. */
static void art(const char *const *row, int n, int x, int y, int floor) {
	enum { RUNS = 64 };
	x -= (int)SDL_strlen(row[0]) / 2;
	y -= n;
	if (n > floor - y) n = floor - y;
	for (unsigned i = 0; i < sizeof ink / sizeof *ink; ++i) {
		SDL_Rect run[RUNS];
		int runs = 0;
		for (int v = 0; v < n; ++v)
			for (int u = 0, w; row[v][u]; u += w) {
				for (w = 1; row[v][u + w] == row[v][u]; ++w) {}
				if (row[v][u] == ink[i].key && runs < RUNS) run[runs++] = (SDL_Rect){ x + u, y + v, w, 1 };
			}
		SDL_Color c = ink[i].c;
		c.a = (Uint8)gfx_obj_alpha;
		if (runs) fill_rects(run, runs, c);
	}
}

void prop_supply(int kind, int x, int y, int floor) {
	static const char *const lamp[] = {
		"...###...", "..#...#..", "..#####..", ".#sssss#.", "#########", "#yywwwyy#", "#ywwwwwy#", "#ywwwwwy#",
		"#yywwwyo#", "#yyyyyoo#", "#########", ".#sssss#.", ".#######."
	};
	static const char *const blanket[] = {
		".###########..", "#cccwcccwccc#.", "#bbbwbbbwbb#w#", "#bbbwbbbwb#wb#", "#bbbwbbbwb#bw#", "#bbbwbbbwbb#w#",
		"#bbbsbbbsbbb#.", ".###########.."
	};
	static const char *const thermos[] = {
		"..###..", ".#www#.", ".#sss#.", ".#sss#.", "#######", "#lgggk#", "#lgggk#", "#wwwws#", "#wrrws#", "#wwwws#",
		"#lgggk#", "#lgggk#", ".#####."
	};
	static const char *const cake[] = {
		".....##.......", "....#pr#......", "....#rr###....", "..##wwwwww###.", "##wwwwwwwwwww#", "#wwwwwwwwwwws#",
		"#wyywyyywyyys#", "#yyyyyyyyyyyo#", "#ppppppppppps#", "#yyyyyyyyyyyo#", ".############."
	};
	static const char *const note[] = {
		"########...", "#wwwwww##..", "#wbbbbw#s#.", "#wwwwww####", "#wbbbbbbbw#", "#wwwwwwwww#", "#wbbbbbwww#",
		"#wwwwwwrrw#", "#wwwwwwwww#", "###########"
	};
	static const struct { const char *const *row; int n; } all[] = {
		[SUPPLY_LAMP] = { ROWS(lamp) }, [SUPPLY_BLANKET] = { ROWS(blanket) }, [SUPPLY_THERMOS] = { ROWS(thermos) },
		[SUPPLY_CAKE] = { ROWS(cake) }, [SUPPLY_NOTE] = { ROWS(note) }
	};
	art(all[kind].row, all[kind].n, x, y, floor);
}

void prop_pack_back(int x, int y) {
	static const char *const flap[] = {
		"....########....", "..##pprrrrrr##..", ".#pprrrrrrrrrr#.", ".#prrrrrrrrrrr#.", "#prrrrrrrrrrrrr#",
		"#rr##########rr#", "#r############r#"
	};
	art(ROWS(flap), x, y - PACK_FRONT, y);
}

void prop_pack_front(int x, int y, bool names) {
	static const char *const front[PACK_FRONT] = {
		"#yyyyyyyyyyyyyy#", "#oooooooooooood#", "#oo##########od#", "#oo#yyyyyyyo#od#", "#oo#yooooood#od#",
		"#oo#oo####od#od#", "#oo#oo#yy#od#od#", "#oo#oo####dd#od#", "#oo##########dd#", "#ooooooooooodd#.",
		".#############.."
	};
	static const char *const note[] = {
		"#######", "#wwwww#", "#wbbbw#", "#wwwww#", "#wrrww#", "#wwwww#", "#wkkkw#", "#wwwww#", "#wbbww#", "#wwwww#",
		"#wooow#", "#wwwww#", "#wrrrw#", "#wwwww#", "#wkkww#", "#wwwww#", "#sssss#", "#######"
	};
	art(ROWS(front), x, y, y);
	if (names) art(ROWS(note), x - 4, y + 5, y + 5);
}

void prop_signpost(int x, int y, bool fixed, int side) {
	fill_rect(x - 2, y - 25, 4, 25, LOOK_EXIT);
	fill_rect(x - 1, y - 24, 2, 23, LOOK_METAL_HI);
	for (int i = 0; i < 2; ++i) {
		int u = x + (i ? -2 : 2), v = y - 26 + 11 * i;
		look_tag(u - 8, v, 16, 11, "", LOOK_NAVY_LO);
		look_arrow(u - 4, v + 1, (fixed || !i) == (side < 0));
	}
}
