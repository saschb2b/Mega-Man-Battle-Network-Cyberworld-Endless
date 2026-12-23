/* The maps' panels that go in a place of a generated floor (panels_laid.h):
 * the whole one of its shape that suits it best by what is laid beside it,
 * else the panels alike in some of their tiles, piece by piece. */
#include "panels_laid.h"

#include <stdlib.h>
#include <string.h>

bool pl_two_layers(const TilePanels *p, const TilePanel *t) {
	for (int k = 0; k < PANEL_TILES; ++k)
		if (t->tile[k] != NO_TILE && (p->tile[t->tile[k]].e0 & 0x3FF) && (p->tile[t->tile[k]].e1 & 0x3FF)) return true;
	return false;
}

int pl_first_of(const TilePanels *p, uint32_t shape) {
	int lo = 0, hi = p->n;
	while (lo < hi) {
		int mid = (lo + hi) / 2;
		if (p->panel[mid].shape < shape) lo = mid + 1; else hi = mid;
	}
	return lo;
}

/* ---- what a tile shows ---- */

/* What a tile shows, by its slot: the panels (bit k, as a shape's) it lies
 * on; those or beside; those within a tile of it (off the floor, where a
 * map's art may reach past its panel's edge: a walkway's end cap, a rounded
 * turn); and those whose side faces could reach it from above, or a wall on
 * whose upper edge could. */
#define REACH 8
typedef struct { unsigned on, near, wide, far; } View;

bool pl_lends(const TileBook *b, const TileGrid *g) { return b->panels.n && b->dv == g->dv; }

static void slot_shows(SlotSet *of, int slot, unsigned panels) {
	for (unsigned m = 1; m < 32; ++m) {
		if (panels & m) of->low[m] |= (uint16_t)(1u << slot);
		if (m < 16 && panels >> 5 & m) of->high[m] |= (uint16_t)(1u << slot);
	}
}

void pl_views(Laid *d) {
	const TileGrid *g = d->g;
	View by_phase[64];
	bool seen[64] = { false };
	/* (faces and what hangs under them, as deep as any lending book's) */
	int reach = g->face + g->hang;
	for (int k = 0; k < d->nbooks; ++k)
		if (pl_lends(&d->books[k], g) && d->books[k].face + d->books[k].hang > reach) reach = d->books[k].face + d->books[k].hang;
	/* (every phase lies within a panel's width and height of the middle) */
	for (int ty = g->th / 2 - 4; ty < g->th / 2 + 4; ++ty)
		for (int tx = g->tw / 2 - 8; tx < g->tw / 2 + 8; ++tx) {
			int phase, A, B;
			tile_class(g, tx, ty, &phase, &A, &B);
			if (seen[phase]) continue;
			seen[phase] = true;
			unsigned near = tl_tile_panels(g, tx, ty, TILE_OUT, 0, 0);
			by_phase[phase] = (View){ tl_tile_panels(g, tx, ty, 0, 0, 0), near, tl_tile_panels(g, tx, ty, REACH, 0, 0),
				(tl_tile_panels(g, tx, ty, 0, reach + TILE_OUT, 0) | tl_tile_panels(g, tx, ty, 0, 0, WALL_BAND)) & ~near };
		}
	int slots = 0;
	for (int phase = 0; phase < 64; ++phase) {
		d->slot[phase] = -1;
		if (!seen[phase] || slots >= PANEL_TILES) continue;
		const View *v = &by_phase[phase];
		d->on[slots] = (uint16_t)v->on;
		d->touches[slots] = (uint16_t)v->near;
		slot_shows(&d->lies, slots, v->on);
		slot_shows(&d->near, slots, v->near);
		slot_shows(&d->wide, slots, v->wide);
		slot_shows(&d->far, slots, v->far);
		slot_shows(&d->any, slots, v->wide | v->far);
		d->slot[phase] = (int8_t)slots++;
	}
	for (int k = 0; k < d->nbooks; ++k)
		d->lend[k] = pl_lends(&d->books[k], g) && !memcmp(d->books[k].panels.slot, d->slot, sizeof d->slot);
}

/* The slots of panel t whose tiles a floor's panel of `shape` can take:
 * those that show nothing of where the two neighbourhoods differ. A tile
 * shows the panels it lies on or beside (beside void, those within a tile
 * of it); and with void among them, those whose faces or walls could reach
 * it there. (Floor of another kind is drawn as it likes: none of it anywhere
 * near.) `tight`, pl_lay_more: only the panels the tile lies on, where what
 * differs beside it is something the map has and the floor has not: the tile
 * then shows its own panel's art and none of a join. */
static unsigned slots_like(const Laid *d, const TilePanel *t, uint32_t shape, bool tight) {
	unsigned differ = floors_of(t->shape ^ shape) | ((t->shape ^ shape) & 0x1FF) | t->no, voids = ~floors_of(shape) & 0x1FF, off;
	if (differ & 0x10) return 0;
	const SlotSet *near = voids & 0x10 ? &d->wide : &d->near;
	if (tight) off = slots_by(near, differ & ~voids) | slots_by(&d->lies, differ) | (slots_by(&d->lies, voids) & slots_by(&d->far, differ));
	else off = slots_by(near, differ) | (slots_by(near, voids) & slots_by(&d->far, differ));
	return t->has & ~(off | slots_by(&d->any, t->no));
}

/* ---- what lies round a place ---- */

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
		if (!(d->touches[s] >> bit & 1)) continue;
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
 * beside it (which way, round8's, their book and panel, what they draw along
 * the edge they share with it), all they could count for a panel together,
 * and the shapes on its nine places. */
#define BESIDE 16   /* a panel that lies beside one laid as its map lays the two */
#define ALIKE 12    /* ... or beside one drawn as that is (goes_with); half as much corner to corner */
typedef struct {
	int n, worth;
	struct { int way, k, c; Edge edge; } laid[8];
	uint32_t shape[9];
} Beside;

static inline int worth_of(int way, int points) { return way < 4 ? points : points / 2; }

/* (`corners`: those that touch it corner to corner too, and the edges) */
static void beside_of(const Laid *d, size_t i, bool corners, Beside *b) {
	int A = d->A0 + (int)(i % (size_t)d->w), B = d->B0 + (int)(i / (size_t)d->w);
	b->n = b->worth = 0;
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
		b->worth += worth_of(s, BESIDE);
		++b->n;
	}
	for (int j = 0; j < 9; ++j) b->shape[j] = shape_at(d, A + j % 3 - 1, B + j / 3 - 1);
}

/* How well panel c of book k suits that place by what is laid beside it:
 * most where it lies beside those panels as its map lays them, or beside one
 * drawn as they are, or piece by piece drawn alike along the edge the two
 * share. -1 where it cannot come to `least`. */
static int goes_with(const Beside *b, const TilePanels *p, int k, int c, int least) {
	const TilePanel *t = &p->panel[c];
	int score = 0, rest = b->worth;
	for (int i = 0; i < b->n; ++i) {
		int way = b->laid[i].way, at = panels_at(p, t->A + round8[way][0], t->B + round8[way][1]), points = 0;
		if (at < 0) points = 0;
		else if (b->laid[i].k == k && at == b->laid[i].c) points = BESIDE;
		else if (b->laid[i].k == k && !memcmp(p->panel[at].tile, p->panel[b->laid[i].c].tile, sizeof t->tile)) points = ALIKE;
		else if (same_edge(&b->laid[i].edge, p, &p->panel[at])) points = ALIKE;
		score += worth_of(way, points);
		rest -= worth_of(way, BESIDE);
		if (score + rest < least) return -1;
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

bool pl_lay_whole(Laid *d, size_t i) {
	int best = -1;
	Beside round;
	beside_of(d, i, false, &round);
	for (int k = 0; k < d->nbooks; ++k) {
		const TilePanels *p = &d->books[k].panels;
		for (int c = d->lend[k] ? pl_first_of(p, d->shape[i]) : p->n; c < p->n && p->panel[c].shape == d->shape[i]; ++c) {
			if (p->panel[c].rare || (d->g->single && pl_two_layers(p, &p->panel[c]))) continue;
			int score = goes_with(&round, p, k, c, best + 1 - ROUND_MOST);
			if (score < 0) continue;
			score += alike_round(&round, p, c);
			if (score <= best) continue;
			best = score;
			d->book[i] = (int8_t)k;
			d->index[i] = (uint16_t)c;
		}
	}
	return best >= 0;
}

/* ---- the panels that lend a shape tiles ---- */

/* A panel that does (book, panel, the slots they suit and how many;
 * `ends`: only where the floor ends too, LAY_NO_END_ART), and a shape's list
 * of them. */
typedef struct { int8_t k; uint8_t ends : 1, n : 7; uint16_t c, like; } Liked;
struct Likes { uint32_t shape; int n; Liked *e; };

/* Whether the book's panel c is an end or lies beside one in its map. */
static bool ends_near(const TilePanels *p, int c) {
	for (int k = 0; k < 9; ++k) {
		int n = k == 4 ? c : panels_at(p, p->panel[c].A + k % 3 - 1, p->panel[c].B + k / 3 - 1);
		if (n >= 0 && is_end(p->panel[n].shape)) return true;
	}
	return false;
}

/* Whether panel c of book k, some of whose tiles suit a floor's panel of
 * `shape`, may lend it any. */
static bool lends_pieces(const Laid *d, int k, int c, uint32_t shape) {
	const TilePanels *p = &d->books[k].panels;
	const TilePanel *t = &p->panel[c];
	if (t->rare || (d->g->single && pl_two_layers(p, t))) return false;
	/* (LAY_RIM_OWN: a room's rim is no walkway, and a panel with platform
	 * floor beside it takes no piece of one with none. CopyBot Comp's pools
	 * stood in the walkways' pattern, where its maps frame them in stone) */
	return !(d->g->rules & LAY_RIM_OWN && shape >> 18 & 0x1FF && !(t->shape >> 18 & 0x1FF));
}

/* For one shape, the panels that lend it a tile, in the books' order: what
 * the pieces' search tried of every panel of every book for each panel of
 * the floor, for each of its slots still open and round after round,
 * depends on the shape alone (what the slots show and the books lent are the
 * map's). Asked once a shape: in BN5's Undernet the trying was a quarter of
 * making a layer (docs/devtools/profiling.md). NULL without memory for it. */
static const struct Likes *likes_of(Laid *d, uint32_t shape) {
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
	for (int k = 0; k < d->nbooks; ++k) {
		const TilePanels *p = &d->books[k].panels;
		for (int c = 0; d->lend[k] && c < p->n + p->npart; ++c) {
			unsigned like = slots_like(d, &p->panel[c], shape, false);
			if (!like || !lends_pieces(d, k, c, shape)) continue;
			if (l.n == cap) {
				Liked *more = realloc(l.e, (size_t)(cap = cap ? 2 * cap : 64) * sizeof *more);
				if (!more) { free(l.e); return NULL; }
				l.e = more;
			}
			/* (thin books, a road's: its ends are arrows' heads, wider than
			 * their panel; an end and the panels round it lend nothing where
			 * the floor has no end) */
			bool ends = rule(d->g, LAY_NO_END_ART) && ends_near(p, c);
			l.e[l.n++] = (Liked){ (int8_t)k, ends, (uint8_t)__builtin_popcount(like), (uint16_t)c, (uint16_t)like };
		}
	}
	d->likes[d->nlikes] = l;
	return &d->likes[d->nlikes++];
}

void pl_likes_free(Laid *d) {
	for (int i = 0; i < d->nlikes; ++i) free(d->likes[i].e);
	free(d->likes);
}

/* ---- the search for pieces ---- */

/* For a floor's panel: what lies round it, whether it takes a panel that
 * goes with nothing laid there (its own floor, and pl_lay_pieces' `loose`)
 * or an end's, and the slots still open; the best found so far, its score
 * and slots, and the least a panel must score to be it. */
#define TILE_WORTH 9    /* a tile more outweighs every neighbourhood alike */
#define WITH_WORTH 64   /* ... and what is laid beside it every tile */
typedef struct { const Beside *round; bool alone, ends; unsigned open; int least, found; Liked best; } Search;

/* What a lender scores; -1 where it is not taken, or falls short of the least. */
static int score_of(const Laid *d, const Liked *l, const Search *q) {
	unsigned like = l->like & q->open;
	if (!like || (l->ends && !q->ends) || q->round->worth * WITH_WORTH + l->n * TILE_WORTH + ROUND_MOST < q->least) return -1;
	const TilePanels *p = &d->books[l->k].panels;
	int tiles = __builtin_popcount(like) * TILE_WORTH, short_of = q->least - tiles - ROUND_MOST;
	int with = goes_with(q->round, p, l->k, l->c, short_of > 0 ? (short_of + WITH_WORTH - 1) / WITH_WORTH : 0);
	/* (off the floor, only as a map lays it beside what is laid) */
	if (with < 0 || (!with && !q->alone)) return -1;
	return with * WITH_WORTH + tiles + alike_round(q->round, p, l->c);
}

/* What the panels lying where their maps go on from those laid there score:
 * the best will do no worse, and most others need not be weighed for that. */
static int go_on(const Laid *d, uint32_t shape, const Search *q) {
	int most = 0;
	for (int i = 0; i < q->round->n; ++i) {
		int k = q->round->laid[i].k, way = q->round->laid[i].way;
		const TilePanels *p = &d->books[k].panels;
		const TilePanel *laid = &p->panel[q->round->laid[i].c];
		int c = panels_at(p, laid->A - round8[way][0], laid->B - round8[way][1]);
		unsigned like = c >= 0 ? slots_like(d, &p->panel[c], shape, false) : 0;
		if (!like || !lends_pieces(d, k, c, shape)) continue;
		bool ends = rule(d->g, LAY_NO_END_ART) && ends_near(p, c);
		int score = score_of(d, &(Liked){ (int8_t)k, ends, (uint8_t)__builtin_popcount(like), (uint16_t)c, (uint16_t)like }, q);
		if (score > most) most = score;
	}
	return most;
}

/* Whether a lender's tiles are the best for the open slots, the first of
 * those that score alike: *q's `best`. */
static bool seek(const Laid *d, const struct Likes *likes, Search *q) {
	q->found = q->least = -1;
	q->least = go_on(d, likes->shape, q);
	for (int j = 0; j < likes->n; ++j) {
		int score = score_of(d, &likes->e[j], q);
		if (score < q->least) continue;
		q->found = score;
		q->least = score + 1;
		q->best = likes->e[j];
	}
	return q->found >= 0;
}

int pl_pieced_new(Laid *d) {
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

bool pl_lay_pieces(Laid *d, size_t i, bool loose) {
	int at = d->pieced[i];
	uint32_t shape = d->shape[i];
	bool any = false;
	Beside round;
	Search q = { .round = &round, .alone = loose || is_floor(shape), .open = 0xFFFF };
	for (int s = 0; at >= 0 && s < PANEL_TILES; ++s)
		if (d->pieces[at].book[s] >= 0) q.open &= ~(1u << s);
	if (!q.open) return false;
	const struct Likes *likes = likes_of(d, shape);
	if (!likes) return false;
	beside_of(d, i, true, &round);
	for (int k = 0; k < 9 && rule(d->g, LAY_NO_END_ART); ++k) q.ends |= is_end(round.shape[k]);
	while (q.open && seek(d, likes, &q)) {
		if (at < 0) {
			if ((at = pl_pieced_new(d)) < 0) return false;
			d->pieced[i] = (int16_t)at;
			d->book[i] = q.best.k;
			d->index[i] = q.best.c;
		}
		for (int s = 0; s < PANEL_TILES; ++s)
			if (q.best.like & q.open & 1u << s) {
				d->pieces[at].book[s] = q.best.k;
				d->pieces[at].index[s] = q.best.c;
			}
		q.open &= ~(unsigned)q.best.like;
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
void pl_lay_more(Laid *d, size_t i) {
	Pieced *pc = &d->pieces[d->pieced[i]];
	for (int s = 0; s < PANEL_TILES; ++s) {
		if (pc->book[s] >= 0) continue;
		for (int q = 0; q < PANEL_TILES && pc->book[s] < 0; ++q) {
			if (q == s || pc->book[q] < 0) continue;
			const TilePanel *t = &d->books[pc->book[q]].panels.panel[pc->index[q]];
			if (!(slots_like(d, t, d->shape[i], true) >> s & 1)) continue;
			pc->book[s] = pc->book[q];
			pc->index[s] = pc->index[q];
		}
	}
}

/* The panels round panel i to be looked at again: something was laid there. */
static void look_again(const Laid *d, size_t i, uint8_t *again) {
	int x = (int)(i % (size_t)d->w), y = (int)(i / (size_t)d->w);
	for (int k = 0; k < 8; ++k) {
		int nx = x + round8[k][0], ny = y + round8[k][1];
		if (nx >= 0 && ny >= 0 && nx < d->w && ny < d->h) again[(size_t)ny * d->w + nx] = 1;
	}
}

/* (a panel round which nothing was laid since would come out as it did) */
void pl_lay_around(Laid *d) {
	size_t n = (size_t)d->w * d->h;
	uint8_t *again = malloc(n);   /* (no memory: all of them, every round) */
	if (again) memset(again, 1, n);
	for (bool laid = true; laid;) {
		laid = false;
		for (size_t i = 0; i < n; ++i) {
			if (is_floor(d->shape[i]) || !(d->shape[i] >> 9) || (again && !again[i])) continue;
			if (again) again[i] = 0;
			if (!pl_lay_pieces(d, i, false)) continue;
			if (d->apart[i]) pl_lay_more(d, i);
			if (again) look_again(d, i, again);
			laid = true;
		}
	}
	free(again);
}
