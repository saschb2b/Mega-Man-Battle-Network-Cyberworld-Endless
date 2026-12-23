/* The original maps' panels laid on a generated floor (panels.h) before
 * its tiles are picked one by one: whole where a map has the floor's panel,
 * else piece by piece, each tile from a panel like the floor's as far as
 * the tile shows. */
#include "panels.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NO_TILE PANEL_NO_TILE
#define WALL_BAND 8   /* pixels over a floor's upper edge a wall on it may stand (tiles_learn.c) */

/* Its first whole panel of `shape` (they lie together), p->n none. */
static int first_of(const TilePanels *p, uint32_t shape) {
	int lo = 0, hi = p->n;
	while (lo < hi) {
		int mid = (lo + hi) / 2;
		if (p->panel[mid].shape < shape) lo = mid + 1; else hi = mid;
	}
	return lo;
}

/* A panel laid piece by piece: per slot, the panel its tile is from. */
typedef struct { int8_t book[PANEL_TILES]; uint16_t index[PANEL_TILES]; } Pieced;

/* What a tile shows, by its slot: the panels (bit k, as a shape's) it lies
 * on or beside, those within a tile of it (off the floor, where a map's art
 * may reach past its panel's edge: a walkway's end cap, a rounded turn),
 * those whose side faces could reach it from above, and those a wall on
 * whose upper edge could. */
#define REACH 8
typedef struct { uint16_t near, wide, up, down, on; } View;   /* (on: the panels it lies on, none beside) */

/* A panel that lends a shape tiles (book, panel, the slots they suit;
 * `ends`: only where the floor ends too, LAY_NO_END_ART), and a shape's list
 * of them (likes_of) */
typedef struct { int8_t k; bool ends; uint16_t c, like; } Liked;
struct Likes { uint32_t shape; int n; Liked *e; };

/* The floor's panels a map shows, w x h from (A0, B0), each with its shape
 * (0: no floor in or around it) and the panel laid on it (book, index; book
 * -1 none), or its pieces (`pieced`, -1 none; book and index then its first
 * piece's). */
typedef struct {
	const TileBook *books;
	const TileSeams *seams;
	const TileGrid *g;
	int A0, B0, w, h;
	uint32_t *shape;
	int8_t *book;
	uint16_t *index;
	int16_t *pieced;
	uint8_t *apart;   /* whether a piece drawn apart lies in or round the panel */
	Pieced *pieces;
	int npieces, cap;
	View view[PANEL_TILES];   /* what each slot's tile shows */
	int8_t slot[64];          /* a phase's slot on this map, -1 none */
	bool *lend;               /* per book: whether its panels are laid here */
	struct Likes *likes;      /* the panels each shape's slots suit (likes_of) */
	int nlikes, caplikes;
	int *tile_first, *tile_list;   /* each of the floor's panels' tiles, from tile_first[i] to [i + 1] (tiles_index), NULL until asked */
} Laid;

/* Whether a rule of the thin books' laying holds on grid g. */
static bool rule(const TileGrid *g, unsigned r) { return g->thin || g->rules & r; }

static uint32_t shape_at(const Laid *d, int A, int B) {
	return A < d->A0 || B < d->B0 || A >= d->A0 + d->w || B >= d->B0 + d->h ? 0 : d->shape[(size_t)(B - d->B0) * d->w + A - d->A0];
}

/* The panels round one: its sides, then its corners. */
static const int round8[8][2] = { { -1, 0 }, { 0, -1 }, { 1, 0 }, { 0, 1 }, { -1, -1 }, { 1, -1 }, { -1, 1 }, { 1, 1 } };

/* Whether a panel draws on both layers in some tile. */
static bool two_layers(const TilePanels *p, const TilePanel *t) {
	for (int k = 0; k < PANEL_TILES; ++k)
		if (t->tile[k] != NO_TILE && (p->tile[t->tile[k]].e0 & 0x3FF) && (p->tile[t->tile[k]].e1 & 0x3FF)) return true;
	return false;
}

/* The tile laid at slot s of the floor's panel i, NULL none. */
static const PanelTile *slot_tile(const Laid *d, size_t i, int s) {
	int k = d->book[i], c = d->index[i];
	if (k < 0) return NULL;
	if (d->pieced[i] >= 0) {
		k = d->pieces[d->pieced[i]].book[s];
		c = d->pieces[d->pieced[i]].index[s];
		if (k < 0) return NULL;
	}
	const TilePanels *p = &d->books[k].panels;
	return p->panel[c].tile[s] == NO_TILE ? NULL : &p->tile[p->panel[c].tile[s]];
}

/* What a panel laid beside another draws along the edge the two share: the
 * tiles of its slots that touch the other. (n -1: it lacks one of them, or
 * they draw nothing.) */
typedef struct { int n; uint8_t slot[PANEL_TILES]; const PanelTile *tile[PANEL_TILES]; } Edge;

static void edge_of(const Laid *d, size_t i, int way, Edge *e) {
	int bit = (round8[way][1] + 1) * 3 + round8[way][0] + 1;
	bool draws = false;
	e->n = 0;
	for (int s = 0; s < PANEL_TILES; ++s) {
		if (!(d->view[s].near >> bit & 1)) continue;
		const PanelTile *t = slot_tile(d, i, s);
		if (!t) { e->n = -1; return; }
		draws |= t->mask != 0;
		e->slot[e->n] = (uint8_t)s;
		e->tile[e->n++] = t;
	}
	if (!draws) e->n = -1;
}

/* Whether a book's panel t is drawn along that edge so too: the very tiles,
 * whatever map each is from. (A map and its mirror image set the same tile
 * where the art is the same on both sides: a platform's rim.) */
static bool same_edge(const Edge *e, const TilePanels *p, const TilePanel *t) {
	for (int k = 0; k < e->n; ++k) {
		if (t->tile[e->slot[k]] == NO_TILE) return false;
		const PanelTile *a = e->tile[k], *b = &p->tile[t->tile[e->slot[k]]];
		if (a->e0 != b->e0 || a->e1 != b->e1 || a->mask != b->mask) return false;
	}
	return e->n > 0;
}

/* What lies round the floor's panel a panel is sought for: those laid
 * beside it (which way, round8's, their book and panel, and what they draw
 * along the edge they share with it), and the shapes on its nine places. */
typedef struct {
	int n;
	struct { int way, k, c; Edge edge; } laid[8];
	uint32_t shape[9];
} Beside;

/* (`corners`: those that touch it corner to corner too, and the edges) */
static void beside_of(const Laid *d, int A, int B, bool corners, Beside *b) {
	b->n = 0;
	for (int s = 0; s < (corners ? 8 : 4); ++s) {
		int nA = A + round8[s][0], nB = B + round8[s][1];
		if (nA < d->A0 || nB < d->B0 || nA >= d->A0 + d->w || nB >= d->B0 + d->h) continue;
		size_t ni = (size_t)(nB - d->B0) * d->w + nA - d->A0;
		if (d->book[ni] < 0) continue;
		b->laid[b->n].way = s;
		b->laid[b->n].k = d->book[ni];
		b->laid[b->n].c = d->index[ni];
		/* (round8[s ^ 2], or its corner from there) */
		if (corners) edge_of(d, ni, s < 4 ? s ^ 2 : 11 - s, &b->laid[b->n].edge);
		else b->laid[b->n].edge.n = -1;
		++b->n;
	}
	for (int j = 0; j < 9; ++j) b->shape[j] = shape_at(d, A + j % 3 - 1, B + j / 3 - 1);
}

/* How well panel c of book k suits that place by what is laid beside it:
 * most where it lies beside those panels as its map lays them (16 a side),
 * or beside one drawn as they are, or piece by piece drawn alike along the
 * edge the two share (12), and half that corner to corner. */
#define BESIDE 16
#define ALIKE 12
static int goes_with(const Beside *b, const TilePanels *p, int k, int c) {
	const TilePanel *t = &p->panel[c];
	int score = 0;
	for (int i = 0; i < b->n; ++i) {
		int way = b->laid[i].way, at = panels_at(p, t->A + round8[way][0], t->B + round8[way][1]), worth = 0;
		if (at < 0) continue;
		if (b->laid[i].k == k && at == b->laid[i].c) worth = BESIDE;
		else if (b->laid[i].k == k && !memcmp(p->panel[at].tile, p->panel[b->laid[i].c].tile, sizeof t->tile)) worth = ALIKE;
		else if (same_edge(&b->laid[i].edge, p, &p->panel[at])) worth = ALIKE;
		score += way < 4 ? worth : worth / 2;
	}
	return score;
}

/* ... and by the panels round it having the floor's neighbourhoods too: how
 * many of the eight. */
#define ROUND_MOST 8
static int alike_round(const Beside *b, const TilePanels *p, int c) {
	const TilePanel *t = &p->panel[c];
	int n = 0;
	for (int j = 0; j < 9; ++j) {
		if (j == 4) continue;
		int at = panels_at(p, t->A + j % 3 - 1, t->B + j / 3 - 1);
		n += at >= 0 ? p->panel[at].shape == b->shape[j] : !b->shape[j];
	}
	return n;
}

/* The books whose panels this map can take: their floor drawn where it
 * draws its own (their faces may be another height: BN4's Town Area's
 * squares stand 17 pixels tall, its walkways 10). */
static bool lends(const TileBook *b, const TileGrid *g) {
	return b->panels.n && b->dv == g->dv;
}

/* What a panel's tiles show on this map, by their slots (a phase's place
 * among the map's phases in order, as a book numbers its own); and the
 * books that lend it panels: drawn as it draws its floor, on its lattice. */
static void views(const TileBook *books, int nbooks, const TileGrid *g, Laid *d) {
	View by_phase[64];
	bool seen[64] = { false };
	/* (faces and what hangs under them, as deep as any lending book's) */
	int reach = g->face + g->hang;
	for (int k = 0; k < nbooks; ++k)
		if (lends(&books[k], g) && books[k].face + books[k].hang > reach) reach = books[k].face + books[k].hang;
	/* (every phase lies within a panel's width and height of the middle) */
	for (int ty = g->th / 2 - 4; ty < g->th / 2 + 4; ++ty)
		for (int tx = g->tw / 2 - 8; tx < g->tw / 2 + 8; ++tx) {
			int phase, A, B;
			tile_class(g, tx, ty, &phase, &A, &B);
			if (seen[phase]) continue;
			seen[phase] = true;
			unsigned near = tl_tile_panels(g, tx, ty, TILE_OUT, 0, 0);
			by_phase[phase] = (View){ (uint16_t)near, (uint16_t)tl_tile_panels(g, tx, ty, REACH, 0, 0),
				(uint16_t)(tl_tile_panels(g, tx, ty, 0, reach + TILE_OUT, 0) & ~near),
				(uint16_t)(tl_tile_panels(g, tx, ty, 0, 0, WALL_BAND) & ~near), (uint16_t)tl_tile_panels(g, tx, ty, 0, 0, 0) };
		}
	int slots = 0;
	for (int phase = 0; phase < 64; ++phase) {
		d->slot[phase] = (int8_t)(seen[phase] && slots < PANEL_TILES ? slots : -1);
		if (d->slot[phase] >= 0) d->view[slots++] = by_phase[phase];
	}
	for (int k = 0; k < nbooks; ++k)
		d->lend[k] = lends(&books[k], g) && !memcmp(books[k].panels.slot, d->slot, sizeof d->slot);
}

/* The panels a map shows and their shapes; false without memory. */
static bool laid_open(Laid *d, const TileBook *books, int nbooks, const TileGrid *g, TileFloor floor, const void *ctx) {
	tl_panels_box(g, 0, &d->A0, &d->B0, &d->w, &d->h);
	size_t n = (size_t)d->w * d->h;
	d->shape = malloc(n * sizeof *d->shape);
	d->book = malloc(n);
	d->index = malloc(n * sizeof *d->index);
	d->pieced = malloc(n * sizeof *d->pieced);
	d->apart = calloc(n, 1);
	d->lend = calloc((size_t)nbooks + 1, sizeof *d->lend);
	if (!d->shape || !d->book || !d->index || !d->pieced || !d->apart || !d->lend) return false;
	memset(d->book, -1, n);
	memset(d->pieced, -1, n * sizeof *d->pieced);
	for (size_t i = 0; i < n; ++i) {
		unsigned oa = 0, ob = 0, op = 0;
		for (int k = 0; k < 9; ++k) {
			int m = floor(d->A0 + (int)(i % d->w) + k % 3 - 1, d->B0 + (int)(i / d->w) + k / 3 - 1, ctx);
			if (TILE_MATERIAL(m) == TILE_A) oa |= 1u << k;
			if (TILE_MATERIAL(m) == TILE_B) ob |= 1u << k;
			if (TILE_MATERIAL(m) && m & TILE_PAD) op |= 1u << k;
			if (TILE_MATERIAL(m) && m & TILE_APART) d->apart[i] = 1;
			/* (a walkway's end at a room, and what lies round it: none laid) */
			if (m & TILE_JOINS) oa = ob = 0x200;
		}
		d->shape[i] = oa & 0x200 ? 0 : PANEL_SHAPE(oa, ob, op);
	}
	views(books, nbooks, g, d);
	return true;
}

static void laid_close(Laid *d) {
	free(d->shape);
	free(d->book);
	free(d->index);
	free(d->pieced);
	free(d->apart);
	free(d->pieces);
	free(d->lend);
	for (int i = 0; i < d->nlikes; ++i) free(d->likes[i].e);
	free(d->likes);
	free(d->tile_first);
	free(d->tile_list);
}

/* The panel that suits the floor's panel i best, of the books' with its
 * shape (the first book's first, then the first found); false none. */
static bool lay_one(const TileBook *books, int nbooks, const TileGrid *g, Laid *d, size_t i) {
	int best = -1;
	Beside round;
	beside_of(d, d->A0 + (int)(i % d->w), d->B0 + (int)(i / d->w), false, &round);
	for (int k = 0; k < nbooks; ++k) {
		const TilePanels *p = &books[k].panels;
		if (!d->lend[k]) continue;
		for (int c = first_of(p, d->shape[i]); c < p->n && p->panel[c].shape == d->shape[i]; ++c) {
			if (p->panel[c].rare || (g->single && two_layers(p, &p->panel[c]))) continue;
			int score = goes_with(&round, p, k, c) + alike_round(&round, p, c);
			if (score <= best) continue;
			best = score;
			d->book[i] = (int8_t)k;
			d->index[i] = (uint16_t)c;
		}
	}
	return best >= 0;
}

/* The slots of panel t whose tiles a floor's panel of `shape` can take:
 * those that show nothing of where the two neighbourhoods differ. A tile
 * shows the panels it lies on or beside; and with void among them, those
 * whose faces or walls could reach it there. */
static unsigned slots_like(const View view[PANEL_TILES], const TilePanel *t, uint32_t shape, bool tight) {
	uint32_t x = t->shape ^ shape;
	unsigned differ = ((x >> 18 | x >> 9 | x) & 0x1FF) | t->no, voids = ~(shape >> 18 | shape >> 9) & 0x1FF, like = 0;
	if (differ & 0x10) return 0;
	for (int s = 0; s < PANEL_TILES; ++s) {
		unsigned near = voids & 0x10 ? view[s].wide : view[s].near;
		/* (`tight`, lay_more: only the panels the tile lies on, where what
		 * differs beside it is something the map has and the floor has not:
		 * the tile then shows its own panel's art and none of a join) */
		if (tight && !(near & differ & ~voids)) near = view[s].on;
		/* (floor of another kind is drawn as it likes: none of it anywhere near) */
		if ((view[s].wide | view[s].up | view[s].down) & t->no) continue;
		if (!(t->has >> s & 1) || near & differ) continue;
		if (near & voids && (view[s].up | view[s].down) & differ) continue;
		like |= 1u << s;
	}
	return like;
}

/* Room for one more panel in pieces, all its slots empty; -1 without memory. */
static int pieced_new(Laid *d) {
	if (d->npieces == d->cap) {
		int cap = d->cap ? d->cap * 2 : 32;
		Pieced *t = cap <= INT16_MAX ? realloc(d->pieces, (size_t)cap * sizeof *t) : NULL;
		if (!t) return -1;
		d->pieces = t;
		d->cap = cap;
	}
	memset(d->pieces[d->npieces].book, -1, sizeof d->pieces->book);
	return d->npieces++;
}

/* The floor's panel i laid piece by piece: of every panel that is like it
 * in some of its tiles, the one lying most as its map lays it beside what is
 * laid already, then the one with the most tiles still missing; and so on
 * for the tiles then missing, as far as any has them; of a panel laid in
 * pieces already, the tiles it still misses. False where none has any. */
#define MOST 9   /* a tile more outweighs every neighbourhood alike */
/* Whether a shape is a floor's end: floor on one of its four sides at most. */
static bool is_end(uint32_t shape) {
	unsigned f = (shape >> 18 | shape >> 9) & 0x1FF;
	return f & 0x10 && __builtin_popcount(f & 0xAA) <= 1;
}

/* Whether the book's panel c is an end or lies beside one in its map. */
static bool ends_near(const TilePanels *p, int c) {
	for (int k = 0; k < 9; ++k) {
		int n = k == 4 ? c : panels_at(p, p->panel[c].A + k % 3 - 1, p->panel[c].B + k / 3 - 1);
		if (n >= 0 && is_end(p->panel[n].shape)) return true;
	}
	return false;
}

/* ... the floor's panel (A, B). */
static bool ends_here(const Laid *d, int A, int B) {
	for (int k = 0; k < 9; ++k)
		if (is_end(shape_at(d, A + k % 3 - 1, B + k / 3 - 1))) return true;
	return false;
}

/* Whether panel c of book p, some of whose tiles suit a floor's panel of
 * `shape`, may lend it any. */
static bool lends_pieces(const TileGrid *g, const TilePanels *p, int c, uint32_t shape) {
	const TilePanel *t = &p->panel[c];
	if (t->rare || (g->single && two_layers(p, t))) return false;
	/* (LAY_RIM_OWN: a room's rim is no walkway, and a panel with platform
	 * floor beside it takes no piece of one with none. CopyBot Comp's pools
	 * stood in the walkways' pattern, where its maps frame them in stone) */
	return !(g->rules & LAY_RIM_OWN && shape >> 18 & 0x1FF && !(t->shape >> 18 & 0x1FF));
}

/* For one shape, the panels that lend it a tile, in the books' order, and
 * the slots they suit (slots_like, not tight): what the pieces' search
 * tried of every panel of every book for each panel of the floor, for each
 * of its slots still open and round after round, depends on the shape alone
 * (the slots' views and the books lent are the map's). Asked once a shape:
 * in BN5's Undernet the trying was a quarter of making a layer
 * (docs/devtools/profiling.md). NULL without memory for it. */
static const struct Likes *likes_of(Laid *d, int nbooks, uint32_t shape) {
	for (int j = 0; j < d->nlikes; ++j)
		if (d->likes[j].shape == shape) return &d->likes[j];
	if (d->nlikes == d->caplikes) {
		int cap = d->caplikes ? 2 * d->caplikes : 16;
		struct Likes *more = realloc(d->likes, (size_t)cap * sizeof *more);
		if (!more) return NULL;
		d->likes = more;
		d->caplikes = cap;
	}
	struct Likes l = { shape, 0, NULL };
	int cap = 0;
	for (int k = 0; k < nbooks; ++k) {
		const TilePanels *p = &d->books[k].panels;
		const TilePanel *last = NULL;
		unsigned like = 0;
		for (int c = 0; d->lend[k] && c < p->n + p->npart; ++c) {
			const TilePanel *t = &p->panel[c];
			/* (a shape's whole panels lie together, and suit alike) */
			if (!last || t->shape != last->shape || t->no != last->no || t->has != last->has) like = slots_like(d->view, t, shape, false);
			last = t;
			if (!like || !lends_pieces(d->g, p, c, shape)) continue;
			if (l.n == cap) {
				Liked *more = realloc(l.e, (size_t)(cap = cap ? 2 * cap : 64) * sizeof *more);
				if (!more) { free(l.e); return NULL; }
				l.e = more;
			}
			/* (thin books, a road's: its ends are arrows' heads, wider than
			 * their panel; an end and the panels round it lend nothing where
			 * the floor has no end) */
			l.e[l.n++] = (Liked){ (int8_t)k, rule(d->g, LAY_NO_END_ART) && ends_near(p, c), (uint16_t)c, (uint16_t)like };
		}
	}
	d->likes[d->nlikes] = l;
	return &d->likes[d->nlikes++];
}

/* The pieces' search for a floor's panel: what lies round it, whether it
 * takes a panel that goes with nothing laid there (its own floor, and
 * lay_pieces' `loose`) or an end's, the slots still open; and its best so
 * far: its score (-1 none) and slots. */
typedef struct { const Beside *round; bool alone, ends; unsigned left; int score; Liked best; } Search;

/* A lender tried: kept where it scores higher. */
static void consider(const Laid *d, const Liked *l, Search *q) {
	unsigned like = l->like & q->left;
	if (!like || (l->ends && !q->ends)) return;
	const TilePanels *p = &d->books[l->k].panels;
	int with = goes_with(q->round, p, l->k, l->c), score = with * 64 + __builtin_popcount(like) * MOST;
	/* (off the floor, only as a map lays it beside what is laid) */
	if ((!with && !q->alone) || score + ROUND_MOST <= q->score) return;
	score += alike_round(q->round, p, l->c);
	if (score > q->score) { q->score = score; q->best = *l; q->best.like = (uint16_t)like; }
}

static bool lay_pieces(int nbooks, Laid *d, size_t i, bool loose) {
	int at = d->pieced[i], A = d->A0 + (int)(i % d->w), B = d->B0 + (int)(i / d->w);
	uint32_t shape = d->shape[i];
	bool any = false;
	Beside round;
	Search q = { .round = &round, .alone = loose || (shape >> 18 | shape >> 9) & 0x10, .left = 0xFFFF };
	for (int s = 0; at >= 0 && s < PANEL_TILES; ++s)
		if (d->pieces[at].book[s] >= 0) q.left &= ~(1u << s);
	if (!q.left) return false;
	const struct Likes *likes = likes_of(d, nbooks, shape);
	if (!likes) return false;
	q.ends = rule(d->g, LAY_NO_END_ART) && ends_here(d, A, B);
	beside_of(d, A, B, true, &round);
	while (q.left) {
		q.score = -1;
		for (int j = 0; j < likes->n; ++j) consider(d, &likes->e[j], &q);
		if (q.score < 0) break;
		if (at < 0) {
			if ((at = pieced_new(d)) < 0) return false;
			d->pieced[i] = (int16_t)at;
			d->book[i] = q.best.k;
			d->index[i] = q.best.c;
		}
		for (int s = 0; s < PANEL_TILES; ++s)
			if (q.best.like >> s & 1) {
				d->pieces[at].book[s] = q.best.k;
				d->pieces[at].index[s] = q.best.c;
			}
		q.left &= ~(unsigned)q.best.like;
		any = true;
	}
	return any;
}

/* A panel laid in pieces and still short of tiles takes more of the pieces
 * it has: a tile is lent on the first round only where it lies clear of
 * every panel that differs, by a margin for art that reaches past its
 * panel; of a panel laid here already that art is in the picture, and its
 * tiles that merely lie beside a panel that differs, not on it, are taken
 * too. Only for a piece drawn apart: every floor its map sets beside it is
 * away by design, and its own art is wanted bare; where floors join, a
 * panel's own art turns with its neighbour (a rim opens into a junction),
 * and Town Area's walkways took the lattice's. (BN4's Park Area's one
 * bottom corner has a walkway joined to its right: the tip's left tile is
 * clean in the map, its right one in the map's mirror image, each within
 * the margin of the walkway's panel.) */
static void lay_more(Laid *d, size_t i) {
	Pieced *pc = &d->pieces[d->pieced[i]];
	for (int s = 0; s < PANEL_TILES; ++s) {
		if (pc->book[s] >= 0) continue;
		for (int q = 0; q < PANEL_TILES && pc->book[s] < 0; ++q) {
			if (q == s || pc->book[q] < 0) continue;
			const TilePanel *t = &d->books[pc->book[q]].panels.panel[pc->index[q]];
			if (!(slots_like(d->view, t, d->shape[i], true) >> s & 1)) continue;
			pc->book[s] = pc->book[q];
			pc->index[s] = pc->index[q];
		}
	}
}

/* The tile a laid panel sets at (tx, ty), NULL none; its panel in *at, and
 * in *from the panel of a map it is from. */
/* A slot laid with nothing, and left so (keep_to_whole): not picked alone. */
#define NOTHING (-2)
static const PanelTile nothing;

static const PanelTile *laid_tile(const TileBook *books, const TileGrid *g, const Laid *d, int tx, int ty, size_t *at, uint32_t *from) {
	if (tx < 0 || ty < 0 || tx >= g->tw || ty >= g->th) return NULL;
	int phase, A, B;
	tile_class(g, tx, ty, &phase, &A, &B);
	if (A < d->A0 || B < d->B0 || A >= d->A0 + d->w || B >= d->B0 + d->h) return NULL;
	*at = (size_t)(B - d->B0) * d->w + A - d->A0;
	int k = d->book[*at], c = d->index[*at], s = d->slot[phase];
	if (k < 0 || s < 0) return NULL;
	if (d->pieced[*at] >= 0) {
		const Pieced *pc = &d->pieces[d->pieced[*at]];
		if (pc->book[s] == NOTHING) { *from = 0; return &nothing; }
		if (pc->book[s] < 0) return NULL;
		k = pc->book[s];
		c = pc->index[s];
	}
	const TilePanels *p = &books[k].panels;
	if (p->panel[c].tile[s] == NO_TILE) return NULL;
	*from = (uint32_t)k << 16 | (uint32_t)c;
	return &p->tile[p->panel[c].tile[s]];
}

/* The tile at (tx, ty) of the floor's panel `at` taken up again: with its
 * whole panel, or where the panel is laid in pieces, alone. */
static void lift(const TileGrid *g, Laid *d, size_t at, int tx, int ty) {
	if (d->pieced[at] < 0) { d->book[at] = -1; return; }
	int phase, A, B;
	tile_class(g, tx, ty, &phase, &A, &B);
	d->pieces[d->pieced[at]].book[d->slot[phase]] = -1;
}

/* A piece's tiles are like the floor as far as its panels say; what a map
 * draws past a panel's edge they do not (BN4's Park Area ends a walkway at
 * its platform's corner in a cap a tile beyond its panel). So each is held
 * to the floor as a picked tile is: drawn on it and its faces, not away from
 * them, but for a wall on an upper edge. */
static void lift_strays(const TileBook *books, const TileGrid *g, TileFloor floor, const void *ctx, Laid *d) {
	for (int ty = 0; ty < g->th; ++ty)
		for (int tx = 0; tx < g->tw; ++tx) {
			size_t i = 0;
			uint32_t from = 0;
			const PanelTile *t = laid_tile(books, g, d, tx, ty, &i, &from);
			if (!t || d->pieced[i] < 0) continue;
			int phase, A, B;
			tile_class(g, tx, ty, &phase, &A, &B);
			if (books[from >> 16].panels.panel[from & 0xFFFF].edge >> d->slot[phase] & 1) continue;   /* (a border's overhang, the learner's to judge) */
			uint64_t must, never, deep;
			tl_expect(g, tx, ty, floor, ctx, TILE_A, &must, &never, &deep);
			if (tl_misses(t->mask, must, never) <= SLACK) continue;
			if (tl_misses(t->mask, must, never & ~tl_above_floor(g, tx, ty, floor, ctx, WALL_BAND)) > SLACK) lift(g, d, i, tx, ty);
		}
}

/* Whether two tiles side by side are each other's mirror image: no map
 * sets them so, and no line shows between them (a corner's tip, its left
 * half from a map and its right from the map's mirror image). */
static bool mirrored(const PanelTile *left, const PanelTile *right) {
	return ((left->e0 ^ right->e0) == 0x400 || !((left->e0 | right->e0) & 0x3FF)) &&
		((left->e1 ^ right->e1) == 0x400 || !((left->e1 | right->e1) & 0x3FF)) && left->mask;
}

/* (thin books, a road's) Whether one of two panels is an end: a road's end
 * lies two panels under the floor it meets (tilemap.c), never drawn, and
 * how the panel before it meets it is nothing to take a panel up for. */
static bool hidden_end(const TileGrid *g, const Laid *d, size_t i, size_t j) {
	return g->thin && (is_end(d->shape[i]) || is_end(d->shape[j]));
}

/* Two tiles laid side by side that no map lays so must still meet as the
 * maps' tiles do: where a strip across their edge is one no map shows, the
 * later of the two is taken up again (picked one by one, to meet what
 * stays): its whole panel, or the tile alone in a panel laid in pieces.
 * (Once over the map: what is taken up leaves no new pair behind.) */
static void take_up(const TileBook *books, const TileSeams *seams, const TileGrid *g, Laid *d) {
	for (int ty = 0; ty < g->th; ++ty)
		for (int tx = 0; tx < g->tw; ++tx) {
			size_t i = 0, j = 0;
			uint32_t fi = 0, fj = 0;
			const PanelTile *t = laid_tile(books, g, d, tx, ty, &i, &fi);
			if (!t || !t->mask) continue;
			for (int k = 2; k < 4; ++k) {
				const PanelTile *u = laid_tile(books, g, d, tx + (k == 2), ty + (k == 3), &j, &fj);
				if (!u || !u->mask || (j == i && fj == fi) || (k == 2 && mirrored(t, u)) || seams_strip_seen(seams, t->side[k], u->side[k ^ 2], k & 1)) continue;
				if (hidden_end(g, d, i, j)) continue;
				if (i > j) { lift(g, d, i, tx, ty); break; }
				lift(g, d, j, tx + (k == 2), ty + (k == 3));
			}
		}
}

/* Whether panel i's tiles meet those laid beside them as a map's do
 * (take_up's test). */
/* Each of the floor's panels' tiles, by where tile_class puts them: made
 * once a laying, for panel_meets. False without memory for it. */
static bool tiles_index(Laid *d) {
	if (d->tile_list) return true;
	const TileGrid *g = d->g;
	size_t n = (size_t)d->w * d->h;
	int *first = calloc(n + 1, sizeof *first), *fill = malloc(n * sizeof *fill), *list = malloc(((size_t)g->tw * g->th + 1) * sizeof *list);
	for (int pass = 0; first && fill && list && pass < 2; ++pass) {
		for (int ty = 0; ty < g->th; ++ty)
			for (int tx = 0; tx < g->tw; ++tx) {
				int phase, A, B;
				tile_class(g, tx, ty, &phase, &A, &B);
				if (A < d->A0 || B < d->B0 || A >= d->A0 + d->w || B >= d->B0 + d->h) continue;
				size_t at = (size_t)(B - d->B0) * d->w + A - d->A0;
				if (pass) list[fill[at]++] = ty * g->tw + tx; else ++first[at + 1];
			}
		for (size_t k = 0; !pass && k < n; ++k) first[k + 1] += first[k];
		if (!pass) memcpy(fill, first, n * sizeof *fill);
	}
	free(fill);
	if (!first || !fill || !list) { free(first); free(list); return false; }
	d->tile_first = first;
	d->tile_list = list;
	return true;
}

/* Whether the tile at (tx, ty) meets the one beside it (k: 2 to its right,
 * 3 under it) as the maps' do: true where neither is panel i's, either is
 * not laid, or the edge between them is one no map draws. */
static bool pair_meets(const Laid *d, size_t i, int tx, int ty, int k) {
	size_t a = 0, b = 0;
	uint32_t fa = 0, fb = 0;
	const PanelTile *t = laid_tile(d->books, d->g, d, tx, ty, &a, &fa);
	if (!t || !t->mask) return true;
	const PanelTile *u = laid_tile(d->books, d->g, d, tx + (k == 2), ty + (k == 3), &b, &fb);
	if (!u || !u->mask || (a != i && b != i) || (b == a && fb == fa) || (k == 2 && mirrored(t, u)) || hidden_end(d->g, d, a, b)) return true;
	return seams_strip_seen(d->seams, t->side[k], u->side[k ^ 2], k & 1);
}

/* Whether the tiles of the floor's panel i meet those beside them as the
 * maps' do. Only a pair with one of its tiles can fail: its own tiles and
 * those left of and over them are asked, not every tile of the map (a
 * map's every tile for every panel tried was a tenth of making a layer in
 * BN5's Nebula Area; docs/devtools/profiling.md). */
static bool panel_meets(Laid *d, size_t i) {
	const TileGrid *g = d->g;
	if (!tiles_index(d)) {
		for (int ty = 0; ty < g->th; ++ty)
			for (int tx = 0; tx < g->tw; ++tx)
				if (!pair_meets(d, i, tx, ty, 2) || !pair_meets(d, i, tx, ty, 3)) return false;
		return true;
	}
	for (int j = d->tile_first[i]; j < d->tile_first[i + 1]; ++j) {
		int tx = d->tile_list[j] % g->tw, ty = d->tile_list[j] / g->tw;
		if (!pair_meets(d, i, tx, ty, 2) || !pair_meets(d, i, tx, ty, 3) || !pair_meets(d, i, tx - 1, ty, 2) || !pair_meets(d, i, tx, ty - 1, 3))
			return false;
	}
	return true;
}

/* A straight panel between two of its own shape: inside a straight run. */
static bool in_run(const Laid *d, size_t i) {
	unsigned f = (d->shape[i] >> 18 | d->shape[i] >> 9) & 0x1FF;
	int A = d->A0 + (int)(i % d->w), B = d->B0 + (int)(i / d->w);
	if (!(f & 0x10)) return false;
	if ((f & 0xAA) == 0x82) return shape_at(d, A, B - 1) == d->shape[i] && shape_at(d, A, B + 1) == d->shape[i];
	return (f & 0xAA) == 0x28 && shape_at(d, A - 1, B) == d->shape[i] && shape_at(d, A + 1, B) == d->shape[i];
}

/* Whether the book's panel c lies in the open: every panel round it in its
 * map known whole, none with floor of another kind near (its rim's tiles
 * then show nothing but its rim). */
static bool in_the_open(const TilePanels *p, int c) {
	for (int k = 0; k < 9; ++k) {
		int n = k == 4 ? c : panels_at(p, p->panel[c].A + k % 3 - 1, p->panel[c].B + k / 3 - 1);
		if (n < 0 || p->panel[n].no || p->panel[n].has != 0xFFFF) return false;
	}
	return true;
}

/* The plain panel of the shape of panel i, which lies inside a run: one
 * that meets itself on both sides, so a run of any length is laid from it;
 * of those, one in the open first. Tried on the run's three panels at i,
 * which are left as they were. False none. */
typedef struct { int8_t book; uint16_t index; } Whole;

static bool plain_panel(const TileBook *books, int nbooks, const TileSeams *seams, const TileGrid *g, Laid *d, size_t i, Whole *out) {
	bool along_b = ((d->shape[i] >> 18 | d->shape[i] >> 9) & 0xAA) == 0x82, found = false;
	size_t at[3] = { i - (along_b ? (size_t)d->w : 1), i, i + (along_b ? (size_t)d->w : 1) };
	int8_t was_book[3];
	uint16_t was_index[3];
	for (int m = 0; m < 3; ++m) { was_book[m] = d->book[at[m]]; was_index[m] = d->index[at[m]]; }
	for (int k = 0; k < nbooks; ++k) {
		const TilePanels *p = &books[k].panels;
		for (int c = d->lend[k] ? first_of(p, d->shape[i]) : p->n; c < p->n && p->panel[c].shape == d->shape[i]; ++c) {
			if (p->panel[c].rare || (g->single && two_layers(p, &p->panel[c])) || (found && !in_the_open(p, c))) continue;
			for (int m = 0; m < 3; ++m) { d->book[at[m]] = (int8_t)k; d->index[at[m]] = (uint16_t)c; }
			if (!panel_meets(d, i)) continue;
			*out = (Whole){ (int8_t)k, (uint16_t)c };
			found = true;
			if (in_the_open(p, c)) k = nbooks;   /* (the one looked for) */
			if (k == nbooks) break;
		}
	}
	for (int m = 0; m < 3; ++m) { d->book[at[m]] = was_book[m]; d->index[at[m]] = was_index[m]; }
	return found;
}

/* (thin books) The panels inside a straight run all laid from their
 * shape's plain panel. One map's road has two or three panels between a
 * joint and the next, a bend or an end, and each of those but the middle
 * ones carries the start of what follows; laid on by its map's neighbours
 * and then by whatever suited, a run longer than the map's took a panel
 * that did not meet the last at every step, and the joint's panel, which
 * meets anything across its gap, at each. */
static void lay_plain(const TileBook *books, int nbooks, const TileSeams *seams, const TileGrid *g, Laid *d) {
	uint32_t shape[4];
	Whole plain[4];
	int n = 0;
	for (size_t i = 0, cells = (size_t)d->w * d->h; seams && rule(g, LAY_PLAIN_RUNS) && i < cells; ++i) {
		if (d->pieced[i] >= 0 || d->book[i] < 0 || !in_run(d, i)) continue;
		int m = 0;
		while (m < n && shape[m] != d->shape[i]) ++m;
		if (m == n && n < 4) {
			shape[n] = d->shape[i];
			if (!plain_panel(books, nbooks, seams, g, d, i, &plain[n])) plain[n].book = -1;
			++n;
		}
		if (m < n && plain[m].book >= 0) { d->book[i] = plain[m].book; d->index[i] = plain[m].index; }
	}
}

/* The floor's panels taken up (take_up) laid again, each from another of
 * its shape's panels that meets what is laid round it.
 * Where the books are thin (TileGrid.thin: a road's, a few dozen panels of
 * one map): a road's rims lie past where a tile picked alone may draw, so a
 * panel taken up came out as plain floor, its rim a gap. */
static void lay_again(const TileBook *books, int nbooks, const TileSeams *seams, const TileGrid *g, Laid *d) {
	for (size_t i = 0, n = (size_t)d->w * d->h; i < n; ++i) {
		bool is_floor = (d->shape[i] >> 18 | d->shape[i] >> 9) & 0x10;
		if (!is_floor || d->book[i] >= 0 || d->pieced[i] >= 0) continue;
		for (int k = 0; k < nbooks && d->book[i] < 0; ++k) {
			const TilePanels *p = &books[k].panels;
			for (int c = d->lend[k] ? first_of(p, d->shape[i]) : p->n; c < p->n && p->panel[c].shape == d->shape[i] && d->book[i] < 0; ++c) {
				if (p->panel[c].rare || (g->single && two_layers(p, &p->panel[c]))) continue;
				d->book[i] = (int8_t)k;
				d->index[i] = (uint16_t)c;
				if (!panel_meets(d, i)) d->book[i] = -1;
			}
		}
	}
}

/* Whether tile u, set at the side `m` (left, above, right, below) of a
 * laid tile w, meets it in a strip a map shows. */
static bool meets(const TileSeams *seams, const PanelTile *u, const PanelTile *w, int m) {
	if (!seams || !w->mask) return true;
	/* (w lies at u's side m: the strip's first tile is the left or upper one) */
	return m < 2 ? seams_strip_seen(seams, w->side[m ^ 2], u->side[m], m & 1) : seams_strip_seen(seams, u->side[m], w->side[m ^ 2], m & 1);
}

/* Whether tile u meets every tile laid round (tx, ty) as the maps' do. */
static bool meets_all(const Laid *d, int tx, int ty, const PanelTile *u) {
	static const int side[4][2] = { { -1, 0 }, { 0, -1 }, { 1, 0 }, { 0, 1 } };
	for (int m = 0; m < 4; ++m) {
		size_t j = 0;
		uint32_t from = 0;
		const PanelTile *w = laid_tile(d->books, d->g, d, tx + side[m][0], ty + side[m][1], &j, &from);
		if (w && !meets(d->seams, u, w, m)) return false;
	}
	return true;
}

/* The pixels along a tile's left, upper, right and lower sides. */
static const uint64_t side_px[4] = { 0x0101010101010101ull, 0xFFull, 0x8080808080808080ull, 0xFFull << 56 };

/* The tile of a border's own art (TilePanel.edge) that goes on from a laid
 * tile of `from` into the tile at (tx, ty), which lies at its side k ^ 2:
 * the one its map sets there, where it meets all that lies round it; its
 * book and panel in *to. NULL none. (Any other tile of the border's art
 * that met its neighbours was tried there too: it mended fewer teeth than
 * it set pieces where none belonged.) */
static const PanelTile *goes_on(const Laid *d, int tx, int ty, int k, uint32_t from, uint32_t *to) {
	static const int side[4][2] = { { -1, 0 }, { 0, -1 }, { 1, 0 }, { 0, 1 } };
	int phase, A, B, An, Bn;
	tile_class(d->g, tx + side[k][0], ty + side[k][1], &phase, &An, &Bn);
	tile_class(d->g, tx, ty, &phase, &A, &B);
	int s = d->slot[phase];
	const TilePanels *p = &d->books[from >> 16].panels;
	const TilePanel *sp = &p->panel[from & 0xFFFF];
	int c = A == An && B == Bn ? (int)(from & 0xFFFF) : panels_at(p, sp->A + A - An, sp->B + B - Bn);
	if (c < 0 || p->panel[c].tile[s] == NO_TILE || !(p->panel[c].edge >> s & 1)) return NULL;
	const PanelTile *u = &p->tile[p->panel[c].tile[s]];
	*to = (from & 0xFFFF0000u) | (uint32_t)c;
	return u->mask && meets_all(d, tx, ty, u) ? u : NULL;
}

/* The floor's panel that tile (tx, ty) lies in, where a border may still
 * go on into that tile: nothing laid there, on a map's panel this floor
 * shows, not one laid whole (its tile is laid); its slot in *s. -1 else. */
static long open_tile(const Laid *d, int tx, int ty, int *s) {
	size_t i = 0;
	uint32_t from = 0;
	int phase, A, B;
	if (laid_tile(d->books, d->g, d, tx, ty, &i, &from)) return -1;
	tile_class(d->g, tx, ty, &phase, &A, &B);
	if (A < d->A0 || B < d->B0 || A >= d->A0 + d->w || B >= d->B0 + d->h || d->slot[phase] < 0) return -1;
	i = (size_t)(B - d->B0) * d->w + A - d->A0;
	*s = d->slot[phase];
	return d->book[i] >= 0 && d->pieced[i] < 0 ? -1 : (long)i;
}

/* The tile (tx, ty) of the floor's panel i, slot s, laid from a tile that
 * goes on from one laid beside it; whether one did. */
static bool follow_into(Laid *d, int tx, int ty, size_t i, int s) {
	static const int side[4][2] = { { -1, 0 }, { 0, -1 }, { 1, 0 }, { 0, 1 } };
	for (int k = 0; k < 4; ++k) {
		size_t j = 0;
		uint32_t from = 0, to = 0;
		const PanelTile *w = laid_tile(d->books, d->g, d, tx + side[k][0], ty + side[k][1], &j, &from);
		if (!w || !(w->mask & side_px[k ^ 2]) || !goes_on(d, tx, ty, k, from, &to)) continue;
		if (d->pieced[i] < 0) {
			int at = pieced_new(d);
			if (at < 0) return false;
			d->pieced[i] = (int16_t)at;
			d->book[i] = (int8_t)(to >> 16);
			d->index[i] = (uint16_t)to;
		}
		d->pieces[d->pieced[i]].book[s] = (int8_t)(to >> 16);
		d->pieces[d->pieced[i]].index[s] = (uint16_t)to;
		return true;
	}
	return false;
}

/* A border's art followed across the tiles' edges. Laid panel by panel and
 * piece by piece, a border ends wherever a panel or a piece does: its band
 * runs on into the tile beside, which nothing laid, and the border shows a
 * tooth at every such tile. So where a laid tile draws up to its edge and
 * nothing is laid beyond, the tile of the border's own art that goes on
 * from it is laid there (goes_on), and so on from that one. */
static void follow_edges(Laid *d) {
	for (bool changed = true; changed;) {
		changed = false;
		for (int ty = 0; ty < d->g->th; ++ty)
			for (int tx = 0, s = 0; tx < d->g->tw; ++tx) {
				long i = open_tile(d, tx, ty, &s);
				if (i >= 0 && follow_into(d, tx, ty, (size_t)i, s)) changed = true;
			}
	}
}

/* Whether tile (tx, ty) lies on a panel of the floor. */
static bool on_floor(const Laid *d, int tx, int ty) {
	int phase, A, B;
	if (tx < 0 || ty < 0 || tx >= d->g->tw || ty >= d->g->th) return false;
	tile_class(d->g, tx, ty, &phase, &A, &B);
	return (shape_at(d, A, B) >> 18 | shape_at(d, A, B) >> 9) & 0x10;
}

/* What is drawn off the floor hangs on it: a tile laid there that no row of
 * laid tiles that draw joins to a tile of the floor's panels is taken up
 * again. (A map's panel beside a floor holds what another floor near it
 * draws there too, a walkway's shading two panels away; lent alone, it lies
 * in the void.) Nothing without memory. */
static void lift_loose(Laid *d) {
	static const int side[4][2] = { { -1, 0 }, { 0, -1 }, { 1, 0 }, { 0, 1 } };
	int tw = d->g->tw, th = d->g->th;
	uint8_t *held = calloc((size_t)tw, (size_t)th);
	if (!held) return;
	/* (swept there and back until no more are held) */
	for (bool more = true, back = false; more; back = !back) {
		more = false;
		for (int n = 0; n < tw * th; ++n) {
			int at = back ? tw * th - 1 - n : n, tx = at % tw, ty = at / tw;
			size_t i = 0;
			uint32_t from = 0;
			const PanelTile *t = held[at] ? NULL : laid_tile(d->books, d->g, d, tx, ty, &i, &from);
			if (!t || !t->mask) continue;
			for (int k = 0; k < 4 && !held[at]; ++k) {
				int x = tx + side[k][0], y = ty + side[k][1];
				held[at] = on_floor(d, tx, ty) || on_floor(d, x, y) || (x >= 0 && y >= 0 && x < tw && y < th && held[y * tw + x]);
			}
			more |= held[at];
		}
	}
	for (int at = 0; at < tw * th; ++at) {
		size_t i = 0;
		uint32_t from = 0;
		const PanelTile *t = held[at] ? NULL : laid_tile(d->books, d->g, d, at % tw, at / tw, &i, &from);
		if (t && t->mask && d->pieced[i] >= 0) lift(d->g, d, i, at % tw, at / tw);
	}
	free(held);
}

/* (thin books) A tile off the floor that lies on a panel laid whole is
 * that panel's map's own there: the tile its map sets beside the panel, and
 * nothing where its map sets none. At a road's bend the corner's tip is
 * rounded off, and a piece alike in all it shows, the side of an arrow's
 * head, filled the tip in: a block past the rim at every bend. */
static void keep_slot(Laid *d, size_t i, int s) {
	Pieced *pc = &d->pieces[d->pieced[i]];
	int x = (int)(i % d->w), y = (int)(i / d->w);
	for (int k = 0; k < 9 && pc->book[s] >= 0; ++k) {
		int nx = x + k % 3 - 1, ny = y + k / 3 - 1;
		if (k == 4 || !(d->view[s].on >> k & 1) || nx < 0 || ny < 0 || nx >= d->w || ny >= d->h) continue;
		size_t j = (size_t)ny * d->w + nx;
		if (d->book[j] < 0 || d->pieced[j] >= 0) continue;
		const TilePanels *p = &d->books[d->book[j]].panels;
		int c = panels_at(p, p->panel[d->index[j]].A - (k % 3 - 1), p->panel[d->index[j]].B - (k / 3 - 1));
		if (c < 0) pc->book[s] = NOTHING;
		else if (p->panel[c].has >> s & 1) { pc->book[s] = d->book[j]; pc->index[s] = (uint16_t)c; }
	}
}

static void keep_to_whole(const TileGrid *g, Laid *d) {
	for (size_t i = 0, n = (size_t)d->w * d->h; rule(g, LAY_KEEP_TO_WHOLE) && i < n; ++i) {
		if (d->pieced[i] < 0 || (d->shape[i] >> 18 | d->shape[i] >> 9) & 0x10) continue;
		for (int s = 0; s < PANEL_TILES; ++s) keep_slot(d, i, s);
	}
}

/* The panels round panel i to be looked at again: something was laid there. */
static void look_again(const Laid *d, size_t i, uint8_t *again) {
	int x = (int)(i % d->w), y = (int)(i / d->w);
	for (int k = 0; k < 8; ++k) {
		int nx = x + round8[k][0], ny = y + round8[k][1];
		if (nx >= 0 && ny >= 0 && nx < d->w && ny < d->h) again[(size_t)ny * d->w + nx] = 1;
	}
}

/* What lies round the floor, round after round (panels_lay); a panel round
 * which nothing was laid since would come out as it did. */
static void lay_around(int nbooks, Laid *d) {
	size_t n = (size_t)d->w * d->h;
	uint8_t *again = malloc(n);   /* (no memory: all of them, every round) */
	if (again) memset(again, 1, n);
	for (bool laid = true; laid;) {
		laid = false;
		for (size_t i = 0; i < n; ++i) {
			bool is_floor = (d->shape[i] >> 18 | d->shape[i] >> 9) & 0x10;
			if (is_floor || !(d->shape[i] >> 9) || (again && !again[i])) continue;
			if (again) again[i] = 0;
			if (!lay_pieces(nbooks, d, i, false)) continue;
			if (d->apart[i]) lay_more(d, i);
			if (again) look_again(d, i, again);
			laid = true;
		}
	}
	free(again);
}

/* Thin books (TileGrid.thin): what was taken up laid again as far as a
 * panel or a piece suits, and left so; picked alone, a road's rim is a gap. */
static void lay_thin(const TileBook *books, int nbooks, const TileSeams *seams, const TileGrid *g, Laid *d) {
	size_t n = (size_t)d->w * d->h;
	if (!seams || !rule(g, LAY_AGAIN)) return;
	lay_again(books, nbooks, seams, g, d);
	for (size_t i = 0; i < n; ++i)
		if ((d->pieced[i] >= 0 || d->book[i] < 0) && (d->shape[i] >> 18 | d->shape[i] >> 9) & 0x10) lay_pieces(nbooks, d, i, false);
	lay_around(nbooks, d);
	/* (and what is still open round the floor from any panel alike,
	 * beside what is laid as its map has it or not) */
	for (size_t i = 0; i < n; ++i)
		if (!((d->shape[i] >> 18 | d->shape[i] >> 9) & 0x10) && d->shape[i] >> 9) lay_pieces(nbooks, d, i, true);
}

/* A plain strip three panels wide has just one row of centres.
 * Keep its straight sides. A step has an extra (or missing) diagonal. */
static bool narrow_side(const Laid *d, size_t i, unsigned pads) {
	int A = d->A0 + (int)(i % d->w), B = d->B0 + (int)(i / d->w);
	switch (pads) {
	case 0x03F: B -= 2; break;
	case 0x1F8: B += 2; break;
	case 0x0DB: A -= 2; break;
	case 0x1B6: A += 2; break;
	default: return false;
	}
	return (shape_at(d, A, B) & 0x1FF) != 0x1FF;
}

/* Keep exact squares. Replace a pieced frame or a light interior as a unit. */
static void inset(Laid *d, size_t i, int nbooks, const uint16_t *on) {
	unsigned a = d->shape[i] >> 18;
	unsigned pads = d->shape[i] & 0x1FF;
	if (!(pads & 0x10) || (d->pieced[i] < 0 && (pads != 0x1FF || (a & 0x10)))) return;
	if (!(a & 0xAA) && narrow_side(d, i, pads)) return;
	uint16_t index[PANEL_TILES];
	for (int k = 0; k < nbooks; ++k) {
		if (!d->lend[k] || !panels_inset(&d->books[k].panels, pads, a, on, index)) continue;
		int at = d->pieced[i] >= 0 ? d->pieced[i] : pieced_new(d);
		if (at < 0) return;
		d->pieced[i] = (int16_t)at;
		d->book[i] = (int8_t)k;
		memset(d->pieces[at].book, k, sizeof d->pieces[at].book);
		memcpy(d->pieces[at].index, index, sizeof index);
		return;
	}
}

static void inset_pads(Laid *d, int nbooks) {
	if (!d->g->square_pads || !d->g->nwalks) return;
	uint16_t on[PANEL_TILES];
	for (int s = 0; s < PANEL_TILES; ++s) on[s] = d->view[s].on;
	for (size_t i = 0; i < (size_t)d->w * d->h; ++i) inset(d, i, nbooks, on);
}

/* (dev) Tile (tx, ty) as laid, for CYBERWORLD_TILE_AT (docs/devtools/tile-test.md). */
static void print_laid(const TileBook *books, const Laid *d, int tx, int ty, size_t i, uint32_t from, const PanelTile *t) {
	uint32_t shape = t == &nothing ? 0 : books[from >> 16].panels.panel[from & 0xFFFF].shape;
	fprintf(stderr, "tile %d,%d laid: panel %zu (shape %08x) from book %u panel %u (shape %08x)%s e0 %04x e1 %04x\n", d->g->x0 + tx, d->g->y0 + ty, i, d->shape[i],
		from >> 16, from & 0xFFFF, shape, d->pieced[i] >= 0 ? " in pieces" : "", t->e0, t->e1);
}

int panels_lay(const TileBook *books, int nbooks, const TileSeams *seams, const TileGrid *g, TileFloor floor, const void *ctx, TilePick *pick) {
	bool any = false;
	if (nbooks > 127) nbooks = 127;
	for (int k = 0; k < nbooks; ++k) any |= lends(&books[k], g);
	Laid d;
	memset(&d, 0, sizeof d);
	d.books = books;
	d.seams = seams;
	d.g = g;
	if (!any || !laid_open(&d, books, nbooks, g, floor, ctx)) { laid_close(&d); return 0; }
	size_t n = (size_t)d.w * d.h;
	/* (the floor's plain middle is the first book's to lay by its period
	 * or to scatter: tiles_pick.c) */
	bool middles = nbooks && (books[0].patch || books[0].vary);
	/* the floor's panels, whole where a map has them; then what lies round
	 * the floor (its faces, legs and walls), each by the panels laid beside
	 * it: a void's neighbourhood does not say what floor it lies under */
	for (size_t i = 0; i < n; ++i) {
		bool is_floor = (d.shape[i] >> 18 | d.shape[i] >> 9) & 0x10;
		if (!is_floor || (middles && d.shape[i] == PANEL_SHAPE(0x1FF, 0, 0))) continue;
		if (g->rules & LAY_PADS_WHOLE && !(d.shape[i] & 0x10)) continue;   /* (its pads alone) */
		if (!lay_one(books, nbooks, g, &d, i)) lay_pieces(nbooks, &d, i, false);
		if (d.pieced[i] >= 0 && d.apart[i]) lay_more(&d, i);
	}
	/* (round after round, while any tile is laid: each lies beside one laid
	 * before it, the first by a corner has none yet on its round, and one
	 * laid early takes what a later neighbour hands it: under a corner's
	 * tip, the half its map's mirror image has) */
	lay_plain(books, nbooks, seams, g, &d);
	lay_around(nbooks, &d);
	/* (thin books: beside a panel laid whole, its map's own tiles before
	 * any is judged by how it meets them) */
	keep_to_whole(g, &d);
	lift_strays(books, g, floor, ctx, &d);
	if (seams) take_up(books, seams, g, &d);
	lay_thin(books, nbooks, seams, g, &d);
	if (rule(g, LAY_AGAIN)) lift_strays(books, g, floor, ctx, &d);
	follow_edges(&d);
	lift_loose(&d);
	keep_to_whole(g, &d);
	inset_pads(&d, nbooks);
	int tiles = 0;
	for (int ty = 0; ty < g->th; ++ty)
		for (int tx = 0; tx < g->tw; ++tx) {
			size_t i = 0;
			uint32_t from = 0;
			const PanelTile *t = laid_tile(books, g, &d, tx, ty, &i, &from);
			if (!t) continue;
			size_t at = (size_t)ty * g->tw + tx;
			if (tiles_measure && tl_tile_debug(g, tx, ty)) print_laid(books, &d, tx, ty, i, from, t);
			pick[at] = (TilePick){ t->e0, t->e1, t->mask ? t->e0 : SEAM_VOID, t->mask, t->side };
			++tiles;
		}
	laid_close(&d);
	return tiles;
}
