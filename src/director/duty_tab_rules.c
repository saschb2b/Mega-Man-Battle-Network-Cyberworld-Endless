/* The rescue pack's rules (duty_tab_rules.h). Nothing of the game's is
 * read here, so the unit test packs every box on its own. */
#include "duty_tab_rules.h"

#include <string.h>

/* How each lies on the counter, and what's stuck on it */
static const struct { const char *form; uint8_t stickers; } thing_of[THINGS] = {
	[THING_RICE] = { "#", 0 }, [THING_YARN] = { "#", 0 }, [THING_COMIC] = { "#", 0 }, [THING_COMPASS] = { "#", 0 },
	[THING_FISH] = { "#", STICK_UP | STICK_GLASS }, [THING_FLOWER] = { "#|#", STICK_UP | STICK_GLASS },
	[THING_TEA] = { "#|#", STICK_HOT }, [THING_LAMP] = { "#|#", STICK_UP }, [THING_CAKE] = { "##", STICK_UP | STICK_GLASS },
	[THING_ICE] = { "##", STICK_COLD }, [THING_RADIO] = { "##", 0 }, [THING_CAMERA] = { "##", STICK_GLASS }, [THING_SLIPPERS] = { "##", 0 },
	[THING_UMBRELLA] = { "###", 0 }, [THING_CHAIR] = { "#-|##", 0 }, [THING_TEDDY] = { "#-|##", 0 },
	[THING_BLANKET] = { "##|##", 0 }, [THING_SOUP] = { "##|##", STICK_HOT }, [THING_COOLER] = { "##|##", STICK_COLD },
	[THING_PRESENT] = { "##|##", STICK_UP | STICK_GLASS }, [THING_ROPE] = { "-##|##-", 0 }, [THING_LIGHTS] = { "##-|-##", 0 },
	[THING_SWEATER] = { "###|-#-", 0 }, [THING_SIGN] = { "###|-#-", STICK_UP }, [THING_SOCK] = { "###|#--", 0 },
	[THING_FLAG] = { "###|--#", 0 }, [THING_SCARF] = { "####", 0 }, [THING_PAN] = { "##-|###", STICK_HOT }
};

int tab_stickers(int thing) { return thing_of[thing].stickers; }

/* ---- cartons ---- */

static void turned(const TabForm *f, TabForm *to) {
	*to = (TabForm){ .w = f->h, .h = f->w, .n = f->n };
	for (int i = 0; i < f->n; ++i) {
		to->x[i] = (uint8_t)(f->h - 1 - f->y[i]);
		to->y[i] = f->x[i];
	}
}

/* The square furthest up, of those the one furthest left, comes first:
 * the solver fills a box in that order. */
static void sorted(TabForm *f) {
	for (int i = 0; i < f->n; ++i)
		for (int k = i + 1; k < f->n; ++k) {
			if (f->y[k] * 8 + f->x[k] >= f->y[i] * 8 + f->x[i]) continue;
			uint8_t x = f->x[i], y = f->y[i];
			f->x[i] = f->x[k];
			f->y[i] = f->y[k];
			f->x[k] = x;
			f->y[k] = y;
		}
}

const TabForm *tab_form(int thing, int turn) {
	static TabForm all[THINGS][4];
	TabForm *f = all[thing];
	if (!f->n) {
		int x = 0, y = 0;
		for (const char *c = thing_of[thing].form; *c; ++c) {
			if (*c == '|') { ++y; x = 0; continue; }
			if (*c == '#') {
				f->x[f->n] = (uint8_t)x;
				f->y[f->n++] = (uint8_t)y;
			}
			if (++x > f->w) f->w = (uint8_t)x;
		}
		f->h = (uint8_t)(y + 1);
		for (int i = 1; i < 4; ++i) turned(&f[i - 1], &f[i]);
		for (int i = 0; i < 4; ++i) {
			sorted(&f[i]);
			for (int k = 0; k < f->n; ++k) f[i].mask |= 1u << (f[i].y[k] * BOX_W + f[i].x[k]);
			for (int k = 0; k < i; ++k) f[i].again |= f[k].mask == f[i].mask;
		}
	}
	return &f[turn & 3];
}

/* ---- the box ---- */

int tab_box_x(const TabBox *b) { return 120 - b->w * SQUARE / 2; }
int tab_box_y(const TabBox *b) { return BOX_FOOT - b->h * SQUARE; }

uint32_t tab_mask(const TabBox *b, const TabPut *p) {
	const TabForm *f = tab_form(p->thing, p->turn);
	return p->at % BOX_W + f->w > b->w || p->at / BOX_W + f->h > b->h ? 0 : f->mask << p->at;
}

uint32_t tab_room(const TabBox *b) {
	uint32_t m = 0;
	for (int y = 0; y < b->h; ++y) m |= ((1u << b->w) - 1) << y * BOX_W;
	return m & ~(1u << b->socket);
}

/* Which thing lies on each square: -1 none, -2 the socket */
typedef struct { int8_t on[SQUARES]; } Plan;

static Plan plan_of(const TabBox *b, const TabPut *put, unsigned in) {
	Plan p;
	memset(p.on, -1, sizeof p.on);
	p.on[b->socket] = -2;
	for (int i = 0; i < b->n; ++i) {
		uint32_t m = in >> i & 1 ? tab_mask(b, &put[i]) : 0;
		for (int s = 0; m; ++s, m >>= 1)
			if (m & 1) p.on[s] = (int8_t)i;
	}
	return p;
}

/* What the thing at `s` has against the one beside or below it */
static int against(const TabBox *b, const Plan *p, int s, int other) {
	int a = p->on[s], c = p->on[other];
	if (a < 0 || c < 0 || a == c) return -1;
	int here = tab_stickers(b->thing[a]), there = tab_stickers(b->thing[c]);
	if ((here & STICK_HOT && there & STICK_COLD) || (here & STICK_COLD && there & STICK_HOT)) return CLASH_HEAT;
	return other == s + BOX_W && there & STICK_GLASS ? CLASH_TOP : -1;
}

static bool secret(const TabBox *b, int i) { return b->navi == LOST_HEEL && b->thing[i] == THING_TEDDY; }

/* Beat won't tell anybody, so his square covers it as well. */
static bool in_sight(const TabBox *b, const Plan *p, int s, bool full) {
	if (p->on[s] < 0 || !secret(b, p->on[s])) return false;
	return s < BOX_W || (full && p->on[s - BOX_W] == -1);
}

int tab_clashes(const TabBox *b, const TabPut *put, unsigned in, bool full, TabClash out[CLASHES]) {
	Plan p = plan_of(b, put, in);
	int n = 0;
	for (int s = 0; s < SQUARES && n < CLASHES - 2; ++s) {
		int right = s % BOX_W + 1 < b->w ? against(b, &p, s, s + 1) : -1, down = s / BOX_W + 1 < b->h ? against(b, &p, s, s + BOX_W) : -1;
		if (right >= 0) out[n++] = (TabClash){ (uint8_t)right, (uint8_t)p.on[s], (uint8_t)p.on[s + 1], (uint8_t)s, false };
		if (down >= 0) {
			bool top = down == CLASH_TOP;
			out[n++] = (TabClash){ (uint8_t)down, (uint8_t)p.on[top ? s + BOX_W : s], (uint8_t)p.on[top ? s : s + BOX_W], (uint8_t)s, true };
		}
		if (in_sight(b, &p, s, full) && n < CLASHES) out[n++] = (TabClash){ CLASH_SEEN, (uint8_t)p.on[s], (uint8_t)p.on[s], (uint8_t)s, false };
	}
	return n;
}

/* ---- the solver ---- */

typedef struct {
	const TabBox *b;
	TabPut (*out)[THINGS_MOST];
	TabPut put[THINGS_MOST];
	int n, most;
	bool free;
} Search;
/* The squares still open, those of hot things and of cold ones */
typedef struct { uint32_t open, hot, cold; } Filled;

/* The squares beside, above and below */
static uint32_t round_it(uint32_t m) {
	const uint32_t first = 0x041041u, last = first << (BOX_W - 1);
	return (m & ~last) << 1 | (m & ~first) >> 1 | m << BOX_W | m >> BOX_W;
}

/* Whether it minds what's there. The box fills from the top, so what goes
 * over it is known already. */
static bool minds(const TabBox *b, int i, uint32_t m, const Filled *f) {
	int s = tab_stickers(b->thing[i]);
	uint32_t over = m >> BOX_W & ~m, things = tab_room(b) & ~f->open;
	if ((s & STICK_HOT && round_it(m) & f->cold) || (s & STICK_COLD && round_it(m) & f->hot)) return true;
	return (s & STICK_GLASS && over & things) || (secret(b, i) && m & ((1u << BOX_W) - 1));
}

/* The first square still open has to be somebody's first square. */
static void fill(Search *f, unsigned left, Filled now) {
	const TabBox *b = f->b;
	if (!left) {
		if (now.open) return;
		if (f->out) memcpy(f->out[f->n], f->put, sizeof f->put);
		++f->n;
		return;
	}
	int s = 0;
	while (s < SQUARES && !(now.open >> s & 1)) ++s;
	for (int i = 0; i < b->n && s < SQUARES; ++i) {
		if (!(left >> i & 1)) continue;
		int stickers = tab_stickers(b->thing[i]);
		for (int turn = 0; turn < (stickers & STICK_UP ? 1 : 4); ++turn) {
			const TabForm *form = tab_form(b->thing[i], turn);
			if (form->again || s % BOX_W < form->x[0]) continue;
			TabPut p = { b->thing[i], (uint8_t)turn, (uint8_t)(s - form->x[0]) };
			uint32_t m = tab_mask(b, &p);
			if (!m || (m & now.open) != m || (!f->free && minds(b, i, m, &now))) continue;
			f->put[i] = p;
			fill(f, left & ~(1u << i), (Filled){ now.open & ~m, now.hot | (stickers & STICK_HOT ? m : 0), now.cold | (stickers & STICK_COLD ? m : 0) });
			if (f->n == f->most) return;
		}
	}
}

/* (the present that's in there already is neither hot nor cold, and what
 * goes on top of it is only seen at the end) */
int tab_ways(const TabBox *b, bool free, TabPut (*out)[THINGS_MOST], int most) {
	Search f = { .b = b, .out = out, .most = most, .free = free };
	Filled now = { .open = tab_room(b) };
	unsigned left = (1u << b->n) - 1;
	if (b->packed) {
		uint32_t m = tab_mask(b, &b->way[0]);
		if (!free && m >> BOX_W & ~m & now.open) return 0;
		f.put[0] = b->way[0];
		now.open &= ~m;
		left &= ~1u;
	}
	fill(&f, left, now);
	return f.n;
}

/* ---- the counter ---- */

typedef struct { int side, y, high, wide; } Shelf;

/* Rows to the left and to the right of the box, the tall ones first, and
 * beside each other whatever is slim enough. False: no room for them */
static bool laid_out(TabBox *b) {
	enum { GAP = 3, EDGE = 2 };
	int room = tab_box_x(b) - BOX_RIM - 2 * EDGE, order[THINGS_MOST], rows = 0, foot[2] = { COUNTER_TOP, COUNTER_TOP };
	Shelf row[THINGS_MOST];
	int in[THINGS_MOST], left[THINGS_MOST];
	for (int i = 0; i < b->n; ++i) order[i] = i;
	for (int i = 0; i < b->n; ++i)
		for (int k = i + 1; k < b->n; ++k) {
			const TabForm *a = tab_form(b->thing[order[i]], 0), *c = tab_form(b->thing[order[k]], 0);
			if (c->h * 8 + c->w <= a->h * 8 + a->w) continue;
			int t = order[i];
			order[i] = order[k];
			order[k] = t;
		}
	for (int k = 0; k < b->n; ++k) {
		int i = order[k], r = 0;
		if (b->packed && !i) continue;   /* (in the box) */
		const TabForm *f = tab_form(b->thing[i], 0);
		int w = f->w * SQUARE, h = f->h * SQUARE;
		while (r < rows && (row[r].high < h || row[r].wide + GAP + w > room)) ++r;
		if (r == rows) {
			int side = foot[1] < foot[0];
			if (w > room || foot[side] + h > COUNTER_FOOT) return false;
			row[rows++] = (Shelf){ side, foot[side], h, -GAP };
			foot[side] += h + GAP;
		}
		in[i] = r;
		left[i] = row[r].wide + GAP;
		row[r].wide += GAP + w;
	}
	for (int i = b->packed; i < b->n; ++i) {
		const Shelf *r = &row[in[i]];
		int spare = (COUNTER_FOOT + GAP - foot[r->side]) / 2, from = r->side ? tab_box_x(b) + b->w * SQUARE + BOX_RIM + EDGE : EDGE;
		b->x[i] = (int16_t)(from + (room - r->wide) / 2 + left[i]);
		b->y[i] = (int16_t)(r->y + spare + (r->high - tab_form(b->thing[i], 0)->h * SQUARE) / 2);
	}
	return true;
}

/* ---- the deal ---- */

static uint32_t mix(uint32_t h) {
	h ^= h >> 16; h *= 0x7FEB352Du;
	h ^= h >> 15; h *= 0x846CA68Bu;
	return h ^ h >> 16;
}
static uint32_t draw(uint32_t *h) { return *h = mix(*h + 0x9E3779B9u); }
static int below(uint32_t *h, int n) { return (int)(draw(h) % (uint32_t)n); }

/* What nobody but them would ask for */
static const uint8_t own[LOST_COUNT] = {
	[LOST_CIRCLES] = THING_SIGN, [LOST_WHISPERS] = THING_SLIPPERS, [LOST_LATE] = THING_PRESENT, [LOST_MAP] = THING_COMPASS,
	[LOST_THERE_YET] = THING_COMIC, [LOST_SITTER] = THING_CHAIR, [LOST_CAMERA] = THING_CAMERA, [LOST_ONE_MORE] = THING_RICE,
	[LOST_BROTHERS] = THING_CAKE, [LOST_SINGER] = THING_TEA, [LOST_HEEL] = THING_TEDDY, [LOST_GUIDE] = THING_FLAG
};
/* ... and what's on Tab's shelves for everybody */
static const uint8_t stock[] = { THING_RICE, THING_YARN, THING_FISH, THING_TEA, THING_LAMP, THING_FLOWER, THING_CAKE, THING_ICE, THING_RADIO, THING_UMBRELLA, THING_TEDDY,
	THING_BLANKET, THING_SOUP, THING_COOLER, THING_ROPE, THING_LIGHTS, THING_SWEATER, THING_SOCK, THING_SCARF, THING_PAN };
enum { STOCK = sizeof stock };

static const struct { uint8_t w, h, n, least, most; } size_of[BOX_SIZES] = { { 4, 3, 4, 4, 20 }, { 4, 4, 5, 2, 8 }, { 5, 4, 6, 1, 4 }, { 6, 4, 7, 1, 3 } };

static bool has(const TabBox *b, int stickers) {
	for (int i = 0; i < b->n; ++i)
		if (tab_stickers(b->thing[i]) & stickers) return true;
	return false;
}

static int squares(const TabBox *b) {
	int n = 0;
	for (int i = 0; i < b->n; ++i) n += tab_form(b->thing[i], 0)->n;
	return n;
}

/* Their own things, then what comes to hand, until the box is full to the
 * square. The first box is about hot and cold, the others about all of it.
 * (Two cakes are enough to think about.) */
static bool chosen(TabBox *b, int size, uint32_t *h) {
	int most = size_of[size].n, want = b->w * b->h - 1, small = 0;
	bool last = b->navi == LOST_ONE_MORE;
	b->n = 0;
	if (!last) b->thing[b->n++] = own[b->navi];
	if (b->navi == LOST_BROTHERS) b->thing[b->n++] = THING_CAKE;
	while (b->n < most - last) {
		int t = stock[below(h, STOCK)];
		bool no = memchr(b->thing, t, b->n) || (tab_form(t, 0)->n == 1 && small++) || (last && t == THING_RICE) || (size == 3 && t == THING_SCARF);
		if (!no) b->thing[b->n++] = (uint8_t)t;
	}
	if (last) b->thing[b->n++] = own[b->navi];
	if (squares(b) != want) return false;
	bool heat = b->navi == LOST_BROTHERS || (has(b, STICK_HOT) && has(b, STICK_COLD));
	return size ? has(b, STICK_GLASS) && (size == 1 || heat) : heat;
}

/* One of the ways to pack it is taken for the present that's in there
 * already, and only those with it in that place count then. */
static int counted(TabBox *b, uint32_t *h, int most) {
	TabPut way[WAYS_MOST + 1][THINGS_MOST];
	int n = tab_ways(b, false, way, most + 1);
	if (!n) return 0;
	memcpy(b->way, way[below(h, n)], sizeof b->way);
	if (b->navi != LOST_LATE) return n;
	b->packed = true;
	return tab_ways(b, false, NULL, most + 1);
}

/* How far it is from a good one: the right number of ways, and more of
 * them if it weren't for the stickers */
static int off(const TabBox *b, int size) {
	int least = size_of[size].least, most = size_of[size].most, n = b->ways;
	if (n < least) return least - n + 1;
	if (n > most) return most + 1;
	return tab_ways(b, true, NULL, n + 1) == n;
}

TabBox tab_deal(uint32_t seed, int navi, int size) {
	enum { TRIES = 6000, LOOKS = 90 };
	uint32_t h = mix(seed ^ (uint32_t)navi * 0x9E3779B9u ^ (uint32_t)size << 20);
	TabBox good = { 0 };
	int best = 1 << 8;
	for (int i = 0, looks = 0; i < TRIES && best && looks < LOOKS; ++i) {
		TabBox b = { .navi = (uint8_t)navi, .w = size_of[size].w, .h = size_of[size].h, .one_more = navi == LOST_ONE_MORE };
		if (!chosen(&b, size, &h)) continue;
		b.socket = (uint8_t)(below(&h, b.h) * BOX_W + below(&h, b.w));
		if (!laid_out(&b)) continue;
		++looks;
		int n = counted(&b, &h, size_of[size].most);
		b.ways = (uint8_t)n;
		int far = n ? off(&b, size) : best;
		if (far >= best) continue;
		best = far;
		good = b;
	}
	return good;
}
