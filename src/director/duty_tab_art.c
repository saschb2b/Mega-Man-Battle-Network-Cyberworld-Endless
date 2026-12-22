/* What Tab has on his shelf and what they hold in their hands on the way
 * up. Our own pictures. A letter is a colour, a dot is nothing. */
#include "duty_tab.h"

#include "gfx.h"
#include "pet_look.h"

static const struct { char key; SDL_Color c; } ink[] = {
	{ '#', { 0, 49, 74, 255 } }, { 'o', { 247, 173, 33, 255 } }, { 'd', { 206, 107, 24, 255 } }, { 'y', { 255, 230, 90, 255 } },
	{ 'r', { 165, 49, 74, 255 } }, { 'p', { 231, 90, 107, 255 } }, { 'm', { 255, 176, 190, 255 } }, { 'w', { 255, 255, 255, 255 } },
	{ 's', { 165, 189, 214, 255 } }, { 'e', { 99, 132, 148, 255 } }, { 'b', { 16, 140, 239, 255 } }, { 'c', { 107, 222, 255, 255 } },
	{ 'g', { 8, 189, 115, 255 } }, { 'l', { 74, 231, 115, 255 } }, { 'k', { 0, 123, 74, 255 } }, { 'n', { 132, 82, 49, 255 } },
	{ 't', { 222, 173, 107, 255 } }
};
enum { INKS = sizeof ink / sizeof *ink, RUNS = 192 };

typedef struct { const char *const *row; int n; } Rows;
#define ROWS(a) { a, (int)(sizeof a / sizeof *a) }

static const char *const lamp[] = {
	".............", ".............", ".............", ".....###.....", "....#...#....", "...#.....#...",
	"...#.....#...", "....#####....", "...#swwse#...", "..#sswssse#..", ".###########.", ".#yyyywyyyo#.",
	".#yyywwwyyo#.", ".#yywwwwwyo#.", ".#yywwpwwyo#.", ".#yywwppwyo#.", ".#yywopowyo#.", ".#yyyoooyoo#.",
	".#oyyoooyod#.", ".#ooyyyyood#.", ".###########.", "..#sswssse#..", ".#sswwsssee#.", ".#sssssseee#.",
	".###########.", "............."
};
static const char *const umbrella[] = {
	".......................................", "......................##.........###...",
	".........#############yy##......#nnn#..", "........#bbbbbbbbbbbbbyybb#.....#nntn#.",
	"......##bbbbccccccccccyyccb#....###nn#.", ".###.#bbbbbbbbbcccccccyyccc#####nntnn#.",
	"#sss#bbbcccccccbbbbbbbyybbbsssssntnnn#.", ".##bbwwwwwwwwwwwwwwwwwyywwwsssssnnn##..",
	"...##bbbbbbbbbbbbbbbbbyybbb########....", ".....##bbbbbbbbbbbbbbbyybbb#...........",
	".......##bbbbbbbbbbbbbyybb#............", ".........#################.............",
	"......................................."
};
static const char *const cake[] = {
	"..............##..........", ".............#pp#.........", ".............#rp#.........",
	"............##wwww##......", "........####wwwwwwwww##...", "....####wwwwwwwwwwwwwww##.",
	".###wwwwwwwwwwwwwwwwwwwws#", "#wwwwwwwwwwwwwwwwwwwwwwws#", "#wywwyywwwyywwwyywwwywwys#",
	"#yyyyyyyyyyyyyyyyyyyyyyyo#", "#pppppppppppppppppppppppr#", "#yyyyyyyyyyyyyyyyyyyyyyyo#",
	"##########################"
};
static const char *const blanket[] = {
	"..........................", "..........................", "..........................",
	"..........................", "..........................", "..........................",
	"..####################....", ".#ccccwwccccwwccccwwcc##..", ".#bbbbwwbbbbwwbbbbwwbbcc#.",
	".#ccccwwccccwwccccwwcccc#.", ".#bbbbwwbbbbwwbbbbwwbbcc#.", ".#####################cc#.",
	".#ccccwwccccwwccccwwcc##..", ".#bbbbwwbbbbwwbbbbwwbbcc#.", ".#ccccwwccccwwccccwwcccc#.",
	".#bbbbwwbbbbwwbbbbwwbbcc#.", ".#####################cc#.", ".#ccccwwccccwwccccwwcc##..",
	".#bbbbwwbbbbwwbbbbwwbbcc#.", ".#bbbbwwbbbbwwbbbbwwbbcc#.", ".#ccccwwccccwwccccwwcccc#.",
	".#bbbbwwbbbbwwbbbbwwbbcc#.", ".#bbbbwwbbbbwwbbbbwwbbcc#.", "..######################..",
	"..ws.ws.ws.ws.ws.ws.ws....", ".........................."
};
static const char *const tea[] = {
	".............", ".............", ".............", "....#####....", "...#wwwss#...", "...#wssse#...",
	"...#wssse#...", "..#########..", "..#llgggkk#..", "..#llgggkk#..", "..#lggggkk#..", "..#wwwwwss#..",
	"..#wrprpws#..", "..#wrrrrrs#..", "..#wwrrrws#..", "..#wwwrwws#..", "..#wwwwwss#..", "..#lggggkk#..",
	"..#llgggkk#..", "..#llgggkk#..", "..#lggggkk#..", "..#lggggkk#..", "..#gggggkk#..", "..#sssssee#..",
	"...#######...", "............."
};
static const char *const rope[] = {
	"..........................", "......############........", "...#####ytntytnt#####.....",
	"..##tntytntytntytnty##....", ".#ytnty##########tytnt#...", ".#tnttt##########ttntt#...",
	".###ttntttntttntttnt#####.", ".##t####tntttntt####t#####", ".#y##ttt########ntt###tn##",
	".##nt##############n#tn###", "..####ntttntttnttt##tn###.", "...####################...",
	"......############........"
};
static const char *const bear[] = {
	"..........................", "..........................", ".....####....#............",
	"....#pppp####p##..........", "....#pmmmmmmmmpp#.........", "...#pmmmmmmmmmmp#.........",
	"...#mmmmmmmmmmmm#.........", "...#mmmmmmmmmmmm#.........", "...#mmmm#mmmm#mm#.........",
	"...#mmmm#mmmm#mm#.........", "...#mmmmmmrrrmmm#.........", "...#mmmpmmmrmmpm#.........",
	"....#mmmmmmmmmm#..........", "....##mmmmmmmm#...........", "...#pppmyydyypp#..........",
	"...#ppmmyydyyppp#.........", "..#pppmmmmmmmpppp#........", "..#ppmmmmmmmmpppp#........",
	"..#pppmmmmmmmppp#...###...", "..#pppmmmmmmmppp####mmm#..", "..#ppppmmmmmpppppppmmmmm#.",
	"...#ppppmmmppppppppmmrmm#.", "...#pppppppppppppppmmrmm#.", "....##pppppppppppppmmmmm#.",
	"......##ppp#########mmm#..", "........###.........###..."
};
static const char *const radio[] = {
	".....###############......", "....#eeeeeeeeeeeeeee#.....", ".####e#############e#####.",
	"#llllllllllllllllllllllll#", "#gggggggggggggggggggggggk#", "#gggg###ggyyyyyygg###gggk#",
	"#ggg#sss#gyyyyyyg#sss#ggk#", "#gg#ss#ss#yyyyyy#ss#ss#gk#", "#gg#sssss#gggggg#sssss#gk#",
	"#ggg#sss#gwwgppgg#sss#ggk#", "#gggg###gggggggggg###gggk#", "#kkkkkkkkkkkkkkkkkkkkkkkk#",
	".########################."
};
static const char *const yarn[] = {
	".............", "....#####....", "...#ppppp#...", "..#ppppppr#..", ".#mmmmprrpp#.", "#pmpmprppprp#",
	"#ppmmrmmrrpp#", "#pprrmmrmmmp#", ".#rppprmmmpm#", ".#pprrppmpm#.", "..#rpppppm#..", "...#ppppp#p..",
	"....#####..pp"
};
static const char *const comic[] = {
	".##########..", "#oyyyyyyyyy#.", "#oypppppppyw#", "#oypppppppyw#", "#oyyyyyyyyyw#", "#oybbbbyrryw#",
	"#oybccbyyyyw#", "#oybccbyrryw#", "#oybbbbyyyyw#", "#oyyyyyyyyyw#", "#oyoooooooyw#", "#oyyyyyyyyyw#",
	".###########."
};
static const char *const stool[] = {
	"..........................", "..###.....................", ".#ntn######...............",
	".#ntyyyyyyy#..............", ".#nnooooooo#..............", ".#nnodddddo#..............",
	".#nnodddddo#..............", ".#ntooooooo#..............", ".#ntodddddo#..............",
	".#ntodddddo#..............", ".#ntooooooo#..............", ".#ntooooooo#..............",
	".#ntn######...............", ".#ntn##################...", ".#nyyyyyyyyyyyyyyyyyyyy#..",
	".#noooooooooooooooooooo#..", ".#ndddddddddddddddddddd#..", ".#ntn###############ntn#..",
	".#ntn#.............#ntn#..", ".#ntn###############ntn#..", ".#ntntttttttttttttttntn#..",
	".#ntnnnnnnnnnnnnnnnnntn#..", ".#ntn###############ntn#..", ".#ntn#.............#ntn#..",
	"..###...............###...", ".........................."
};
static const char *const gift[] = {
	"..........................", ".......####....####.......", ".....##yyyy####yyyy##.....",
	"....#yyyyyyooooyyyyyy#....", "....#yyooooooooooooyy#....", "....#yyyooyooooyooyyy#....",
	".#####yyyyyooooyyyyy####..", "#mmmmmmmmmmyyyommmmmmmmm#.", "#ppppppppppppppppppppppp#.",
	"#ppppppppppyyyoppppppppp#.", "#rrrrrrrrrryyyorrrrrrrrr#.", ".#pppppppppyyyopppppprr#..",
	".#pppppppppyyyopppppprr#..", ".#pppppppppyyyopppppprr#..", ".#pppppppppyyyopppppprr#..",
	".#pppppppppyyyopppppprr#..", ".#pppppppppyyyopppppprr#..", ".#pppppppppyyyopppppprr#..",
	".#pppppppppyyyopppppprr#..", ".#pppppppppyyyopppppprr#..", ".#pppppppppyyyopppppprr#..",
	".#pppppppppyyyopppppprr#..", ".#pppppppppyyyopppppprr#..", ".#rrrrrrrrryyyorrrrrrrr#..",
	"..#####################...", ".........................."
};
static const char *const u_open[] = {
	"...........#s#...........", ".......####ccc####.......", ".....##wccbbbbbbww##.....", "....#bccwbbbbbbbwwwb#....",
	"...#bbwwwbbbbbbbwwwbb#...", "..#bbbwwwbbbbbbbwwwbbb#..", ".#bbbbwwwbbbbbbbwwwbbbb#.", ".#bbbbwwwbbbbbbbwwwbbbb#.",
	"#bbbbbwwwbbbbbbbwwwbbbbb#", ".###bbww####sbbb####bbbb#", "....####....s###....####.", "............s............",
	"............s............", "............s............", "...........nn............"
};
static const char *const s_bear[] = {
	".##..##..", "#pm##mp#.", "#mmmmmm#.", "#m#mm#m#.", "#mmrrmm#.", ".#pmmp#..", "#mpmmpm#.", "#pmmmmp##", ".#pmmp#m#",
	".#ppppmm#", "..######."
};
static const char *const s_radio[] = {
	".########.", "#........#", "##########", "#llllllll#", "#g##yy##g#", "#gs#yy#sg#", "#g##gg##g#", "##########"
};
static const char *const s_stool[] = {
	"###.......", "#o#.......", "#o#.......", "#o#.......", "#o#######.", "#yyyyyyyy#", "#oooooooo#", "##n####n##",
	".#n#..#n#.", ".#n#..#n#.", ".###..###."
};
static const char *const s_yarn[] = {
	".###.", "#mpp#", "#pmr#", "#rpp#", ".###."
};
static const char *const s_comic[] = {
	"####.####", "#yy#w#yy#", "#pp#w#bb#", "#yy#w#yy#", "#yy#w#pp#", ".###.###."
};
static const char *const chute[] = {
	".........#######.........", "......###wooooow###......", ".....#wyywooooowwww#.....", "....#yywwwooooowwwww#....",
	"...#owwwwwooooowwwwwo#...", "..#oowwwwwooooowwwwwoo#..", ".#ooowwwwwooooowwwwwooo#.", ".#ooowwwwwooooowwwwwooo#.",
	"#oooowwwwwooooowwwwwoooo#", "#oooowwwwwooooowwwwwoooo#", ".s######s#######s######s.", "..s.....s.......s.....s..",
	"...s.....s.....s.....s...", "....s....s.....s....s....", ".....s...s.....s...s.....", ".....s....s...s....s.....",
	"......s...s...s...s......", ".......s..s...s..s.......", "........s..s.s..s........", ".........s.s.s.s........."
};
static const char *const back[] = {
	".#####.", "#prrrr#", "#rrrrr#", "#######", "#oyyyd#", "#ooood#", "#o##od#", "#ooodd#", ".#####."
};
static const char *const slice[] = {
	".....##.....", "....#pp#....", "...##rp##...", ".##wwwwww##.", "#wwwwwwwwww#", "#yyyyyyyyyo#", "#ppppppppppr", "#yyyyyyyyyo#", ".##########."
};
static const char *const letter[] = {
	".############.", "#wwwwwwwwwwww#", "#wrrwbbwwggws#", "#wwwwwwwwwwws#", "#wbbbbwrrrwws#", "#wwwwwwwwwwws#", "#wggwoooowpps#",
	"#wwwwwwwwwwws#", "#wrrrwbbwwwws#", "#wsssssssssss#", ".############."
};
static const char *const cloak[] = {
	"....#########.....", "...#ccwwccwwc#....", "..#bbbwwbbwwbb#...", ".#ccccwwccwwccc#..", ".#cccwwwccwwwcc#..",
	"#bbbbwwbbbbwwbbb#.", "#bbbbwwbbbbwwbbb#.", "#ccccwwccccwwcccc#", "#ccccwwccccwwcccc#", "#bbbwwwbbbbwwwbbb#",
	"#bbbwwbbbbbbwwbbb#", "#cccwwccccccwwccc#", "#cccwwccccccwwccc#", ".#bbwwbbbbbbwwbb#.", ".#wswswswswswsws#.", "..##############.."
};
static const Rows picture[ARTS] = {
	[THING_LAMP] = ROWS(lamp), [THING_UMBRELLA] = ROWS(umbrella), [THING_CAKE] = ROWS(cake), [THING_BLANKET] = ROWS(blanket),
	[THING_TEA] = ROWS(tea), [THING_ROPE] = ROWS(rope), [THING_BEAR] = ROWS(bear), [THING_RADIO] = ROWS(radio),
	[THING_YARN] = ROWS(yarn), [THING_COMIC] = ROWS(comic), [THING_STOOL] = ROWS(stool), [THING_GIFT] = ROWS(gift),
	[ART_OPEN] = ROWS(u_open), [ART_BEAR] = ROWS(s_bear), [ART_RADIO] = ROWS(s_radio), [ART_STOOL] = ROWS(s_stool),
	[ART_YARN] = ROWS(s_yarn), [ART_COMIC] = ROWS(s_comic), [ART_CHUTE] = ROWS(chute), [ART_BACK] = ROWS(back),
	[ART_CLOAK] = ROWS(cloak), [ART_SLICE] = ROWS(slice), [ART_NOTE] = ROWS(letter)
};
static Rows rows_of(int art) { return picture[art]; }

int tab_art_w(int art) { return (int)SDL_strlen(rows_of(art).row[0]); }
int tab_art_h(int art) { return rows_of(art).n; }

/* Each picture's runs of one colour, sorted by it once */
typedef struct { bool cut; uint8_t from[INKS + 1]; struct { uint8_t x, y, w; } run[RUNS]; } Runs;

static const Runs *runs_of(int art) {
	static Runs all[ARTS];
	Runs *r = &all[art];
	if (r->cut) return r;
	Rows a = rows_of(art);
	int n = 0;
	for (int i = 0; i < INKS; ++i) {
		r->from[i] = (uint8_t)n;
		for (int v = 0; v < a.n; ++v)
			for (int u = 0, w; a.row[v][u]; u += w) {
				for (w = 1; a.row[v][u + w] == a.row[v][u]; ++w) {}
				if (a.row[v][u] != ink[i].key || n == RUNS) continue;
				r->run[n].x = (uint8_t)u;
				r->run[n].y = (uint8_t)v;
				r->run[n++].w = (uint8_t)w;
			}
	}
	r->from[INKS] = (uint8_t)n;
	r->cut = true;
	return r;
}

/* A ghost is what they wish they had: its outline and a pale body. */
enum { SIDEWAYS = ART_GHOST + 1 };
static void draw(int art, int x, int y, int how) {
	const Runs *r = runs_of(art);
	SDL_Rect at[RUNS];
	int foot = rows_of(art).n - 1;
	for (int i = 0; i < INKS; ++i) {
		int from = r->from[i], n = r->from[i + 1] - from;
		for (int k = 0; k < n; ++k) {
			int u = r->run[from + k].x, v = r->run[from + k].y, w = r->run[from + k].w;
			at[k] = how == SIDEWAYS ? (SDL_Rect){ x + foot - v, y + u, 1, w } : (SDL_Rect){ x + u, y + v, w, 1 };
		}
		SDL_Color c = ink[i].c;
		if (how == ART_GHOST) c = i ? LOOK_METAL_HI : LOOK_METAL_LO;
		c.a = (Uint8)gfx_obj_alpha;
		if (n) fill_rects(at, n, c);
	}
}

void tab_art(int art, int x, int y, int how) { draw(art, x, y, how); }
void tab_art_side(int art, int x, int y) { draw(art, x, y - tab_art_w(art) / 2, SIDEWAYS); }
void tab_art_foot(int art, int x, int y) { tab_art(art, x - tab_art_w(art) / 2, y - tab_art_h(art), ART_PLAIN); }
