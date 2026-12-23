/* The NaviCust as a run's second build axis (navicust.h, docs/game/navicust.md). */
#include "navicust.h"

#include "data.h"
#include "game.h"
#include "pacing.h"
#include "rom.h"
#include "xprograms.h"

/* What a program sets, as bn6f's compile runs it (applyNavicustPrograms_813C684
 * calls each placed program's own function): a flag or a value, which a
 * second copy sets again to no gain (navicust_NCP_UnderSht and the rest),
 * where Custom1, MegFldr1, Attack+1, BustPack and HP+50 add to theirs. A
 * MAX sets the Buster's stat to the cap its +1 adds up to (4), and
 * BodyPack sets the four of SuprArmr, FlotShoe, AirShoes and UnderSht. */
enum {
	SETS_ARMOR = 1 << 0, SETS_FLOAT = 1 << 1, SETS_AIR = 1 << 2, SETS_UNDER = 1 << 3, SETS_BARRIER = 1 << 4,
	SETS_SHIELD = 1 << 5, SETS_REFLECT = 1 << 6, SETS_ANTIDMG = 1 << 7, SETS_SHUFFLE = 1 << 8, SETS_COLLECT = 1 << 9,
	SETS_SLIP = 1 << 10, SETS_HEAL = 1 << 11, SETS_BUGSTOP = 1 << 12, SETS_ATTACK = 1 << 13, SETS_SPEED = 1 << 14, SETS_CHARGE = 1 << 15,
	SETS_BODY = SETS_ARMOR | SETS_FLOAT | SETS_AIR | SETS_UNDER,
	SETS_SOULT = 1 << 16,
	SETS_HAND10 = 1 << 17,   /* (NumbrOpn: the hand made ten chips, which Custom1 and Custom2 no longer add to) */
	/* (the net's programs: the four elements share one byte, and one category, so the rightmost on the command line alone
	 * runs; Humor and Poem a byte each and one category, so both together never talk) */
	SETS_LURE_FIRE = 1 << 18, SETS_LURE_AQUA = 1 << 19, SETS_LURE_ELEC = 1 << 20, SETS_LURE_WOOD = 1 << 21,
	SETS_JOKES = 1 << 22, SETS_POEMS = 1 << 23, SETS_MILLIONS = 1 << 24,
};

/* Programs of one kind, which a draft counts as one between them: the four
 * that bring an element's viruses, and the two that change what L says.
 * Each as likely as any other of the Field build, they would take six of
 * its places. */
enum { KIN_NONE, KIN_LURE, KIN_TALK, KINS };

/* The pool: BN6's programs a run can be offered, the act (0-5 of the first
 * cycle, 7 the second cycle) from which a guardian may offer each, its
 * build (what it does: navicust_words.c), what it sets and what it is
 * spent by (navicust_adds_nothing: all of `spent` set by programs held).
 * Left out: Rush, Beat and Tango (NetBattles only) and SneakRun (it judges
 * BN6's rolled battle before the engine's takes its place, and would call
 * off a layer's every battle, the battle floor's owed one too:
 * docs/multirom/bn6-gaps.md). What BN6 does on the net for OilBody, Fish,
 * Battery, Jungle, Humor, Poem and Millions the director carries on a
 * run's layers (src/director/director_programs.c). NumbrOpn makes the
 * Custom screen's hand ten chips (BN6_NUMBROPN_CHECK), a 5x5 block: the
 * whole of the act 4 guardian's board, offered where it fits. The tiers
 * follow the board: 4x4 until the act 2 guardian's ExpMemry, 5x4 until the
 * act 4 guardian's, then 5x5. */
static const struct {
	uint8_t program, tier, build;
	uint32_t sets, spent;
	uint8_t kin;
} POOL[] = {
	{ 1, 0, BUILD_GUARD, SETS_ARMOR, SETS_ARMOR },
	{ 2, 0, BUILD_HAND, 0, SETS_HAND10 },
	{ 3, 4, BUILD_HAND, 0, SETS_HAND10 },
	{ 4, 0, BUILD_HAND, 0, 0 },
	{ 5, 2, BUILD_HAND, 0, 0 },
	{ 6, 4, BUILD_HAND, 0, 0 },
	{ 7, 0, BUILD_GUARD, SETS_BARRIER, SETS_BARRIER },
	{ 8, 0, BUILD_GUARD, SETS_SHIELD, SETS_SHIELD },
	{ 9, 2, BUILD_GUARD, SETS_REFLECT, SETS_REFLECT },
	{ 10, 2, BUILD_GUARD, SETS_ANTIDMG, SETS_ANTIDMG },
	{ 11, 2, BUILD_FIELD, SETS_FLOAT, SETS_FLOAT },
	{ 12, 2, BUILD_FIELD, SETS_AIR, SETS_AIR },
	{ 13, 0, BUILD_GUARD, SETS_UNDER, SETS_UNDER },
	{ 14, 4, BUILD_HAND, SETS_SHUFFLE, SETS_SHUFFLE },
	{ 15, 4, BUILD_HAND, SETS_HAND10, SETS_HAND10 },
	{ 17, 0, BUILD_FIELD, SETS_LURE_FIRE, SETS_LURE_FIRE, KIN_LURE },
	{ 18, 0, BUILD_FIELD, SETS_LURE_AQUA, SETS_LURE_AQUA, KIN_LURE },
	{ 19, 0, BUILD_FIELD, SETS_LURE_ELEC, SETS_LURE_ELEC, KIN_LURE },
	{ 20, 0, BUILD_FIELD, SETS_LURE_WOOD, SETS_LURE_WOOD, KIN_LURE },
	{ 21, 2, BUILD_FIELD, SETS_COLLECT, SETS_COLLECT },
	{ 22, 0, BUILD_FIELD, SETS_MILLIONS, SETS_MILLIONS },
	{ 23, 0, BUILD_FIELD, SETS_JOKES, SETS_JOKES, KIN_TALK },
	{ 24, 0, BUILD_FIELD, SETS_POEMS, SETS_POEMS, KIN_TALK },
	{ 25, 0, BUILD_FIELD, SETS_SLIP, SETS_SLIP },
	{ 26, 2, BUILD_FIELD, SETS_HEAL, SETS_HEAL },
	{ 27, 2, BUILD_BUSTER, 0, SETS_ATTACK | SETS_SPEED | SETS_CHARGE },
	{ 28, 4, BUILD_GUARD, SETS_BODY, SETS_BODY },
	{ 29, 2, BUILD_HAND, 0, 0 },
	{ 30, 4, BUILD_HAND, 0, 0 },
	{ 31, 4, BUILD_FIELD, SETS_BUGSTOP, SETS_BUGSTOP },
	{ 35, 0, BUILD_BUSTER, 0, SETS_ATTACK },
	{ 36, 0, BUILD_BUSTER, 0, SETS_SPEED },
	{ 37, 0, BUILD_BUSTER, 0, SETS_CHARGE },
	{ 38, 4, BUILD_BUSTER, SETS_ATTACK, SETS_ATTACK },
	{ 39, 2, BUILD_BUSTER, SETS_SPEED, SETS_SPEED },
	{ 40, 2, BUILD_BUSTER, SETS_CHARGE, SETS_CHARGE },
	{ 41, 0, BUILD_HP, 0, 0 },
	{ 42, 0, BUILD_HP, 0, 0 },
	{ 43, 2, BUILD_HP, 0, 0 },
	{ 44, 7, BUILD_HP, 0, 0 },
	{ 45, 7, BUILD_HP, 0, 0 },
	{ 46, 7, BUILD_HP, 0, 0 },
	/* (the older Net's: SoulT+1, a Soul's turns one more for a chip of the hand given up; open only while the run holds a
	 * Soul, soult_open; a second copy is not offered: a battle seldom outlasts four turns of one) */
	{ XPROGRAM_SOULT, 0, BUILD_HAND, SETS_SOULT, SETS_SOULT },
};
#define POOL_N ((int)(sizeof POOL / sizeof *POOL))

#define PACK_MAX 10      /* programs the packing takes at once */
#define COMMAND_ROW 2    /* the command line, the board's third row */

static int find(int program) {
	for (int i = 0; i < POOL_N; ++i)
		if (POOL[i].program == program) return i;
	return -1;
}

/* SoulT+1 (navicust.h, navicust_set_soul): in the pool where BN5's ROM is
 * read, open to an offer while the run holds a Soul */
static bool soul_held, soul_lead;
void navicust_set_soul(bool held, bool lead) { soul_held = held; soul_lead = held && lead; }
static bool soult_open(void) { return soul_held && xprogram_soult(); }
/* (the four that bring an element's viruses: navicust_set_lures) */
static bool lures_open = true;
void navicust_set_lures(bool open) { lures_open = open; }
static bool open_now(int i) {
	if (POOL[i].kin == KIN_LURE) return lures_open;
	return POOL[i].program != XPROGRAM_SOULT || soult_open();
}

/* (the floor of the act to come: navicust_set_floor) */
static int floor_answer[2];
void navicust_set_floor(const int answer[2]) { for (int k = 0; k < 2; ++k) floor_answer[k] = answer[k]; }

#define FLOOR_ASKS 25   /* of a hundred battles, more than this */
void navicust_floor(int holes, int bad, int answer[2]) {
	int n = 0;
	answer[0] = answer[1] = 0;
	if (bad > FLOOR_ASKS) answer[n++] = PROGRAM_FLOTSHOE;
	if (holes > FLOOR_ASKS) answer[n++] = PROGRAM_AIRSHOES;
	if (n < 2 || bad > holes) return;
	answer[0] = PROGRAM_AIRSHOES;
	answer[1] = PROGRAM_FLOTSHOE;
}

int navicust_lure(int program) {
	int i = find(program);
	return i < 0 || POOL[i].kin != KIN_LURE ? 0 : POOL[i].sets == SETS_LURE_FIRE ? ELEM_FIRE : POOL[i].sets == SETS_LURE_AQUA ? ELEM_AQUA :
		POOL[i].sets == SETS_LURE_ELEC ? ELEM_ELEC : ELEM_WOOD;
}

bool navicust_in_pool(int program) { return find(program) >= 0 && (program != XPROGRAM_SOULT || xprogram_soult()); }
int navicust_build(int program) { int i = find(program); return i < 0 ? -1 : POOL[i].build; }
int navicust_tier(int program) { int i = find(program); return i < 0 ? -1 : POOL[i].tier; }

/* the act a guardian at `depth` closes, as the pool's tiers count it */
static int reached(int depth) { return pacing_loop(depth) > 0 ? 7 : pacing_act(depth); }

bool navicust_offerable(int program, int depth) {
	int i = find(program);
	return i >= 0 && open_now(i) && POOL[i].tier <= reached(depth);
}

int navicust_held(int program, const uint8_t *have, int nhave) {
	int n = 0;
	for (int i = 0; i < nhave; ++i) n += have[i] / 4 == program;
	return n;
}

bool navicust_adds_nothing(int program, const uint8_t *have, int nhave) {
	int p = find(program);
	if (p < 0 || !POOL[p].spent) return false;
	uint32_t set = 0;
	for (int i = 0; i < nhave; ++i) {
		int h = find(have[i] / 4);
		if (h >= 0) set |= POOL[h].sets;
	}
	return !(POOL[p].spent & ~set);
}

/* three builds of the five, in a random order: the choice is a direction,
 * not three of a kind */
static void shuffle_builds(int builds[BUILD_COUNT]) {
	for (int i = 0; i < BUILD_COUNT; ++i) builds[i] = i;
	for (int i = BUILD_COUNT - 1; i > 0; --i) {
		int j = rng_range(0, i), t = builds[i];
		builds[i] = builds[j];
		builds[j] = t;
	}
}

/* the pool's programs of `build` a guardian at act `top` may offer (their
 * indexes, into `fit`), but those a program held already gives all of (a
 * player picked UnderSht beside the one they had, more than once); how
 * many */
static int candidates(int build, int top, const uint8_t *have, int nhave, int fit[POOL_N]) {
	int n = 0;
	for (int i = 0; i < POOL_N; ++i)
		if (POOL[i].build == build && POOL[i].tier <= top && open_now(i) && !navicust_adds_nothing(POOL[i].program, have, nhave)) fit[n++] = i;
	return n;
}

/* Two of `fit`, exchanged */
static void trade(int *fit, int a, int b) {
	int t = fit[a];
	fit[a] = fit[b];
	fit[b] = t;
}

/* The candidates in the order a draft tries them, each as likely as any to
 * come first, but a kin's programs as one between them: one of each kin
 * stands among the others, the rest of it after them all, tried where none
 * of those fits. */
static void deal(int fit[POOL_N], int nfit) {
	int heads = nfit;
	for (int k = KIN_NONE + 1; k < KINS; ++k) {
		int in[POOL_N], n = 0;
		for (int i = 0; i < heads; ++i)
			if (POOL[fit[i]].kin == k) in[n++] = i;
		if (n < 2) continue;
		int keep = rng_range(0, n - 1);
		for (int j = n - 1; j >= 0; --j)
			if (j != keep) trade(fit, in[j], --heads);
	}
	for (int i = heads - 1; i > 0; --i) trade(fit, i, rng_range(0, i));
	for (int i = nfit - 1; i > heads; --i) trade(fit, i, rng_range(heads, i));
}

static int draft_any(int depth, NaviProgram out[NAVICUST_DRAFT], const uint8_t *have, int nhave) {
	int builds[BUILD_COUNT];
	shuffle_builds(builds);
	int n = 0, top = reached(depth);
	for (int b = 0; b < BUILD_COUNT && n < NAVICUST_DRAFT; ++b) {
		int fit[POOL_N], nfit = candidates(builds[b], top, have, nhave, fit);
		if (!nfit) continue;
		deal(fit, nfit);
		out[n].program = POOL[fit[0]].program;
		out[n++].color = 0;
	}
	return n;
}

int navicust_draft(int depth, NaviProgram out[NAVICUST_DRAFT]) { return draft_any(depth, out, NULL, 0); }

static uint64_t codes;
void navicust_set_codes(uint64_t programs) { codes = programs; }

/* Variant `v`'s shape as a run of this profile's has it */
static bool shape_known(int v, NaviShape *out) { return navicust_shape_as(v, codes >> (v / 4) & 1, out); }

/* A colour variant of `program` that fits beside `have`, chosen at random
 * among those that do: its colour, 0 for none. */
static int fitting_color(int program, const uint8_t *have, int nhave, int w, int h) {
	NaviShape s[PACK_MAX];
	int n = 0;
	for (int i = 0; i < nhave && n < PACK_MAX - 1; ++i)
		if (shape_known(have[i], &s[n])) ++n;
	int colors[4], ncolors = 0;
	for (int v = 0; v < 4; ++v) {
		if (!shape_known(program * 4 + v, &s[n])) continue;
		if (navicust_pack(s, n + 1, w, h)) colors[ncolors++] = s[n].color;
	}
	return ncolors ? colors[rng_range(0, ncolors - 1)] : 0;
}

/* One of `build`'s programs of a tier up to `top`, in a colour whose shape
 * fits beside `have`: the first in a random order that does; program 0
 * where none. */
static NaviProgram one_of(int build, int top, const uint8_t *have, int nhave, int w, int h) {
	int fit[POOL_N], nfit = candidates(build, top, have, nhave, fit);
	deal(fit, nfit);
	for (int i = 0; i < nfit; ++i) {
		int c = fitting_color(POOL[fit[i]].program, have, nhave, w, h);
		if (c) return (NaviProgram){ (uint8_t)POOL[fit[i]].program, (uint8_t)c };
	}
	return (NaviProgram){ 0, 0 };
}

/* The answer to the floor ahead for a draft's Field pick, one time in two
 * (always, and FlotShoe would be every run's before the Undernet, and
 * Collect or BugStop none's); program 0 for none */
static NaviProgram floor_pick(int depth, const uint8_t *have, int nhave, int w, int h) {
	if (!floor_answer[0] || rng_range(0, 1)) return (NaviProgram){ 0, 0 };
	for (int k = 0; k < 2; ++k) {
		int p = floor_answer[k];
		if (!navicust_offerable(p, depth) || navicust_adds_nothing(p, have, nhave)) continue;
		int c = fitting_color(p, have, nhave, w, h);
		if (c) return (NaviProgram){ (uint8_t)p, (uint8_t)c };
	}
	return (NaviProgram){ 0, 0 };
}

NaviProgram navicust_find(int depth, const uint8_t *have, int nhave, int w, int h) {
	int builds[BUILD_COUNT];
	NaviProgram p = { 0, 0 };
	shuffle_builds(builds);
	for (int b = 0; b < BUILD_COUNT && !p.program; ++b) p = one_of(builds[b], reached(depth), have, nhave, w, h);
	return p;
}

int navicust_draft_fitting(int depth, NaviProgram out[NAVICUST_DRAFT], const uint8_t *have, int nhave, int w, int h) {
	if (!R.data) return draft_any(depth, out, have, nhave);
	/* as navicust_draft, three builds in a random order; in each, its
	 * programs in a random order until one fits (a playtester drafted a
	 * SuprArmr that could not share his 4x4 board with the gift's Custom1,
	 * and nothing said so) */
	int builds[BUILD_COUNT];
	shuffle_builds(builds);
	int n = 0;
	for (int b = 0; b < BUILD_COUNT && n < NAVICUST_DRAFT; ++b) {
		NaviProgram p = one_of(builds[b], reached(depth), have, nhave, w, h);
		if (p.program) out[n++] = p;
	}
	for (int k = 0; k < n; ++k) {
		if (navicust_build(out[k].program) != BUILD_FIELD) continue;
		NaviProgram p = floor_pick(depth, have, nhave, w, h);
		if (p.program) out[k] = p;
		break;
	}
	/* (a guardian who gives a Soul the run has none of: SoulT+1 with it where it fits and is not held, in its build's
	 * pick's place, else the last's, else one more) */
	if (soul_lead && soult_open() && !navicust_adds_nothing(XPROGRAM_SOULT, have, nhave)) {
		int c = fitting_color(XPROGRAM_SOULT, have, nhave, w, h), at = -1;
		for (int k = 0; k < n; ++k)
			if (out[k].program == XPROGRAM_SOULT) c = 0;
		for (int k = 0; k < n && c; ++k)
			if (navicust_build(out[k].program) == BUILD_HAND) at = k;
		if (c && at < 0) at = n < NAVICUST_DRAFT ? n++ : n - 1;
		if (c) out[at] = (NaviProgram){ XPROGRAM_SOULT, (uint8_t)c };
	}
	return n;
}

int navicust_color(int program) {
	/* the program records: 16 bytes per colour variant (program * 4 + v),
	 * the colour at +3, 0 where the variant is absent */
	int colors[4], n = 0;
	for (int v = 0; v < 4; ++v) {
		int kind, c;
		if (navicust_part(program * 4 + v, &kind, &c) && c >= 1 && c <= 6) colors[n++] = c;
	}
	return n ? colors[rng_range(0, n - 1)] : 0;
}

bool navicust_code_text(const uint8_t raw[10], char out[12]) {
	/* (BN6's bytes are the offsets of its joypad masks: 0 L, 2 R, 4 A, 6 B,
	 * bn6f sub_813C334) */
	static const char letters[] = "LRAB";
	int k = 0;
	for (int i = 0; i < 10; ++i) {
		if (raw[i] > 6 || raw[i] & 1) return false;
		if (i == 5) out[k++] = ' ';
		out[k++] = letters[raw[i] / 2];
	}
	out[k] = 0;
	return true;
}

bool navicust_code(int program, char out[12]) {
	if (!R.data || !R.layout || !R.layout->navicust_codes || program <= 0 || program >= NAVICUST_PROGRAMS) return false;
	return navicust_code_text(R.data + R.layout->navicust_codes + (uint32_t)program * 10, out);
}

bool navicust_shape(int variant, NaviShape *out) { return navicust_shape_as(variant, false, out); }

/* program 48, BN5's SoulT+1: its variant `v` as BN5's ROM draws it, set in
 * BN6's grid (xprograms.h); false where the ROM is not read or the
 * variant has no colour */
static bool soult_shape(int v, bool compressed, NaviShape *out) {
	const XProgram *p = xprogram_soult();
	if (!p || !p->head[v][3]) return false;
	const uint8_t *g = compressed ? p->small : p->shape;
	for (int y = 0; y < 7; ++y)
		for (int x = 0; x < 7; ++x) out->cell[y][x] = g[y * 7 + x] != 0;
	out->kind = p->head[v][1] <= 2 ? p->head[v][1] : NAVI_EITHER;
	out->color = p->head[v][3];
	return true;
}

bool navicust_part(int variant, int *kind, int *color) {
	if (variant / 4 == XPROGRAM_SOULT) {
		const XProgram *p = xprogram_soult();
		if (!p || !p->head[variant & 3][3]) return false;
		*kind = p->head[variant & 3][1];
		*color = p->head[variant & 3][3];
		return true;
	}
	if (!R.data || !R.layout || !R.layout->navicust_programs || variant <= 0 || variant >= 47 * 4) return false;
	const uint8_t *rec = R.data + R.layout->navicust_programs + (uint32_t)variant * 16;
	*kind = rec[1];
	*color = rec[3];
	return true;
}

bool navicust_shape_as(int variant, bool compressed, NaviShape *out) {
	/* the record's +1 the kind, +3 the colour, +8 a pointer to the shape:
	 * 49 bytes, a row of seven after another, +0xC to the compressed one
	 * (docs/rom/) */
	if (variant / 4 == XPROGRAM_SOULT) return soult_shape(variant & 3, compressed, out);
	if (!R.data || !R.layout || !R.layout->navicust_programs || variant <= 0 || variant >= 47 * 4) return false;
	const uint8_t *rec = R.data + R.layout->navicust_programs + (uint32_t)variant * 16, *p = rec + (compressed ? 12 : 8);
	uint32_t at = (uint32_t)p[0] | (uint32_t)p[1] << 8 | (uint32_t)p[2] << 16 | (uint32_t)p[3] << 24;
	if (compressed && ((at >> 25) != 4 || (at & 0x1FFFFFF) + 49 > ROM_SIZE)) return navicust_shape_as(variant, false, out);
	if (rec[3] < 1 || rec[3] > 6 || (at >> 25) != 4 || (at & 0x1FFFFFF) + 49 > ROM_SIZE) return false;
	const uint8_t *g = R.data + (at & 0x1FFFFFF);
	int cells = 0;
	for (int y = 0; y < 7; ++y)
		for (int x = 0; x < 7; ++x) cells += (out->cell[y][x] = g[y * 7 + x] != 0);
	out->kind = rec[1] <= 2 ? rec[1] : NAVI_EITHER;
	out->color = rec[3];
	return cells > 0;
}

void navicust_board(int expmemry, int *w, int *h) {
	*w = expmemry >= 1 ? 5 : 4;
	*h = expmemry >= 2 ? 5 : 4;
}

/* ---- packing: every placement of every turn, depth first (a board of 25
 * cells and a handful of programs) ---- */

typedef struct { int n; int8_t x[49], y[49]; int w, h; } Turn;
typedef struct { Turn turn[4]; int nturns; int kind, color; } Piece;

static void turn_of(const NaviShape *s, int k, Turn *t) {
	/* turned k quarters clockwise, then moved to its corner */
	int n = 0, minx = 7, miny = 7, maxx = 0, maxy = 0;
	int8_t xs[49], ys[49];
	for (int y = 0; y < 7; ++y)
		for (int x = 0; x < 7; ++x) {
			if (!s->cell[y][x]) continue;
			int rx = x, ry = y;
			for (int q = 0; q < k; ++q) { int tx = 6 - ry; ry = rx; rx = tx; }
			xs[n] = (int8_t)rx; ys[n] = (int8_t)ry; ++n;
			if (rx < minx) minx = rx;
			if (ry < miny) miny = ry;
			if (rx > maxx) maxx = rx;
			if (ry > maxy) maxy = ry;
		}
	t->n = n;
	for (int i = 0; i < n; ++i) { t->x[i] = (int8_t)(xs[i] - minx); t->y[i] = (int8_t)(ys[i] - miny); }
	t->w = maxx - minx + 1;
	t->h = maxy - miny + 1;
}

static bool same_turn(const Turn *a, const Turn *b) {
	if (a->n != b->n || a->w != b->w || a->h != b->h) return false;
	for (int i = 0; i < a->n; ++i) {
		bool found = false;
		for (int j = 0; j < b->n && !found; ++j) found = a->x[i] == b->x[j] && a->y[i] == b->y[j];
		if (!found) return false;
	}
	return true;
}

static int8_t board[7][7];   /* the piece standing on each cell, -1 none */
static unsigned spins = 0x3F;

void navicust_set_spins(unsigned mask) { spins = mask & 0x3F; }
unsigned navicust_spins(void) { return spins; }

static bool place(const Piece *p, const Turn *t, int ox, int oy, int w, int h, int id) {
	bool on_line = false;
	for (int i = 0; i < t->n; ++i) {
		int x = ox + t->x[i], y = oy + t->y[i];
		if (x < 0 || y < 0 || x >= w || y >= h || board[y][x] >= 0) return false;
		on_line |= y == COMMAND_ROW;
	}
	if ((p->kind == NAVI_PART && !on_line) || (p->kind == NAVI_PLUS && on_line)) return false;
	for (int i = 0; i < t->n; ++i) board[oy + t->y[i]][ox + t->x[i]] = (int8_t)id;
	return true;
}

static void lift(const Turn *t, int ox, int oy) {
	for (int i = 0; i < t->n; ++i) board[oy + t->y[i]][ox + t->x[i]] = -1;
}

/* (two programs of one colour side by side, program or plus parts alike:
 * a bug. BN6's compile, bn6f sub_813BD24 and sub_813BE38, gathers each
 * program's neighbours and counts every one of its colour, whatever its
 * kind; plus parts were spared here, and a draft offered a blue ChargMAX
 * beside a blue HP+100 on a 5x4 board, where no placement runs clean,
 * session 64) */
static bool touches_kin(const Piece *pieces, const Turn *t, int ox, int oy, int w, int h, int id) {
	static const int d[4][2] = { { 1, 0 }, { -1, 0 }, { 0, 1 }, { 0, -1 } };
	for (int i = 0; i < t->n; ++i)
		for (int k = 0; k < 4; ++k) {
			int x = ox + t->x[i] + d[k][0], y = oy + t->y[i] + d[k][1];
			if (x < 0 || y < 0 || x >= w || y >= h) continue;
			int o = board[y][x];
			if (o >= 0 && o != id && pieces[o].color == pieces[id].color) return true;
		}
	return false;
}

static bool pack_from(const Piece *pieces, const int *order, int k, int n, int w, int h) {
	if (k == n) return true;
	int id = order[k];
	const Piece *p = &pieces[id];
	for (int r = 0; r < p->nturns; ++r) {
		const Turn *t = &p->turn[r];
		for (int oy = 0; oy + t->h <= h; ++oy)
			for (int ox = 0; ox + t->w <= w; ++ox) {
				if (!place(p, t, ox, oy, w, h, id)) continue;
				bool ok = !touches_kin(pieces, t, ox, oy, w, h, id) && pack_from(pieces, order, k + 1, n, w, h);
				lift(t, ox, oy);
				if (ok) return true;
			}
	}
	return false;
}

/* A shape as a piece, with the turns the NaviCust gives it: all four where
 * `turns` (a board laid out under another build), else only with its
 * colour's Spin, as the NaviCust's L and R (bn6f sub_8136364 checks key
 * item 0x4F + the record's colour). */
static void piece_of(const NaviShape *s, bool turns, Piece *p) {
	p->kind = s->kind;
	p->color = s->color;
	p->nturns = 0;
	for (int k = 0; k < 4; ++k) {
		if (k && !turns && !(s->color >= 1 && spins >> (s->color - 1) & 1)) break;
		Turn t;
		turn_of(s, k, &t);
		bool again = false;
		for (int j = 0; j < p->nturns && !again; ++j) again = same_turn(&t, &p->turn[j]);
		if (!again) p->turn[p->nturns++] = t;
	}
}

/* (shapes before `nfree` turn whatever their colour) */
static bool pack(const NaviShape *shapes, int n, int w, int h, int nfree) {
	if (n <= 0) return true;
	if (n > PACK_MAX || w > 7 || h > 7) return false;
	static Piece pieces[PACK_MAX];
	int order[PACK_MAX] = { 0 }, cells = 0;
	for (int i = 0; i < n; ++i) {
		piece_of(&shapes[i], i < nfree, &pieces[i]);
		cells += pieces[i].turn[0].n;
		order[i] = i;
	}
	if (cells > w * h) return false;
	/* (the biggest first: the fewest ways to place) */
	for (int i = 1; i < n; ++i)
		for (int j = i; j > 0 && pieces[order[j]].turn[0].n > pieces[order[j - 1]].turn[0].n; --j) {
			int t = order[j]; order[j] = order[j - 1]; order[j - 1] = t;
		}
	for (int y = 0; y < 7; ++y) for (int x = 0; x < 7; ++x) board[y][x] = -1;
	return pack_from(pieces, order, 0, n, w, h);
}

bool navicust_pack(const NaviShape *shapes, int n, int w, int h) {
	/* the last shape is the one to fit; those before it are the board's.
	 * A board laid out while a Spin was held that the profile lacks (a run
	 * from a build that gave all six) may hold them turned: where they fit
	 * together only so, they may turn, and the new one only with its
	 * Spin */
	int nfree = n > 1 && spins != 0x3F && !pack(shapes, n - 1, w, h, 0) ? n - 1 : 0;
	return pack(shapes, n, w, h, nfree);
}

bool navicust_fits_free(const uint8_t grid[NAVICUST_GRID * NAVICUST_GRID], const NaviPart *parts, int n, const NaviShape *shape, int w, int h) {
	static Piece pieces[NAVICUST_GRID * NAVICUST_GRID + 1];
	if (n < 0 || n >= NAVICUST_GRID * NAVICUST_GRID || w > 5 || h > 5) return false;
	for (int y = 0; y < 7; ++y) for (int x = 0; x < 7; ++x) board[y][x] = -1;
	/* the board's programs where they stand (the grid's from (1, 1)) */
	for (int y = 0; y < h; ++y)
		for (int x = 0; x < w; ++x) {
			int p = grid[(y + 1) * NAVICUST_GRID + x + 1];
			if (p && p <= n) board[y][x] = (int8_t)(p - 1);
		}
	for (int i = 0; i < n; ++i) pieces[i] = (Piece){ .kind = parts[i].kind, .color = parts[i].color };
	const Piece *p = &pieces[n];
	piece_of(shape, false, &pieces[n]);
	for (int r = 0; r < p->nturns; ++r) {
		const Turn *t = &p->turn[r];
		for (int oy = 0; oy + t->h <= h; ++oy)
			for (int ox = 0; ox + t->w <= w; ++ox) {
				if (!place(p, t, ox, oy, w, h, n)) continue;
				bool ok = !touches_kin(pieces, t, ox, oy, w, h, n);
				lift(t, ox, oy);
				if (ok) return true;
			}
	}
	return false;
}

int navicust_blocks(const NaviShape *s) {
	int n = 0;
	for (int i = 0; i < 49; ++i) n += s->cell[i / 7][i % 7] != 0;
	return n;
}

/* ---- a program compressed where it stands ---- */

#define GRID_LINE (COMMAND_ROW + 1)   /* the command line, the grid's row */

/* The grid's cells under `s` at `at` (bn6f sub_813B7A0 turns a shape, its
 * middle on the placed entry's cell); how many, none past the grid. */
static int cells_at(const NaviShape *s, const NaviSpot *at, int cell[49]) {
	int n = 0;
	for (int i = 0; i < 49; ++i) {
		int x = i % 7, y = i / 7;
		if (!s->cell[y][x]) continue;
		for (int q = 0; q < (at->turns & 3); ++q) { int t = 6 - y; y = x; x = t; }
		x += at->col - 3;
		y += at->row - 3;
		if (x >= 0 && y >= 0 && x < NAVICUST_GRID && y < NAVICUST_GRID) cell[n++] = y * NAVICUST_GRID + x;
	}
	return n;
}

static bool line_cell(const NaviBoard *b, int i) { return i / NAVICUST_GRID == GRID_LINE && i % NAVICUST_GRID >= 1 && i % NAVICUST_GRID <= b->w; }

/* Whether a program part on the cells `cell` breaks no rule: all on the
 * board, over no other program, one on the command line, none beside a
 * program of its colour. */
static bool clean_at(const NaviBoard *b, int slot, const int *cell, int n) {
	static const int side[4] = { 1, -1, NAVICUST_GRID, -NAVICUST_GRID };
	bool line = false;
	for (int i = 0; i < n; ++i) {
		int x = cell[i] % NAVICUST_GRID, y = cell[i] / NAVICUST_GRID, over = b->grid[cell[i]];
		if (x < 1 || y < 1 || x > b->w || y > b->h || (over && over != slot + 1)) return false;
		line |= line_cell(b, cell[i]);
		for (int k = 0; k < 4; ++k) {   /* (a cell of the board has all four on the grid) */
			int p = b->grid[cell[i] + side[k]];
			if (p && p != slot + 1 && p <= b->n && b->parts[p - 1].color == b->parts[slot].color) return false;
		}
	}
	return line;
}

/* The nearest place to `at` where `small` breaks no rule, its cells into
 * `cell`; false for none. */
static bool nearest_clean(const NaviBoard *b, int slot, const NaviShape *small, NaviSpot *at, int cell[49], int *n) {
	for (int reach = 1; reach < 2 * NAVICUST_GRID; ++reach)
		for (int dy = -reach; dy <= reach; ++dy)
			for (int side = -1; side <= 1; side += 2) {
				NaviSpot to = { at->col + side * (reach - (dy < 0 ? -dy : dy)), at->row + dy, at->turns };
				*n = cells_at(small, &to, cell);
				if (*n < navicust_blocks(small) || !clean_at(b, slot, cell, *n)) continue;
				*at = to;
				return true;
			}
	return false;
}

bool navicust_shrink(const NaviBoard *b, int slot, const NaviShape *small, NaviSpot *at) {
	int cell[49], n = cells_at(small, at, cell);
	bool keep[NAVICUST_GRID * NAVICUST_GRID] = { false }, was = false, line = false;
	for (int i = 0; i < NAVICUST_GRID * NAVICUST_GRID; ++i) was |= b->grid[i] == slot + 1 && line_cell(b, i);
	for (int i = 0; i < n; ++i) line |= line_cell(b, cell[i]);
	/* (where it stands, fewer of the same cells break no rule but this one) */
	bool off = b->parts[slot].kind == NAVI_PART && was && !line;
	if (!n || (off && !nearest_clean(b, slot, small, at, cell, &n))) return false;
	for (int i = 0; i < n; ++i) keep[cell[i]] = true;
	for (int i = 0; i < NAVICUST_GRID * NAVICUST_GRID; ++i) {
		if (keep[i] && !b->grid[i]) b->grid[i] = (uint8_t)(slot + 1);
		else if (!keep[i] && b->grid[i] == slot + 1) b->grid[i] = 0;
	}
	return true;
}

int navicust_skip_frags(int depth) { return 10 + 5 * (pacing_act(depth) + 7 * pacing_loop(depth)); }

bool navicust_expmemry(int depth) { return depth == 6 || depth == 12; }

/* (BN6's own rule: a program turns only where its colour's Spin is held;
 * MegaMan had said L and R turn a program, and a playtester with no Spin
 * spent twenty calls pressing them, docs/game/navicust.md 8) */
static const char *const spin_names[7] = { "", "white", "yellow", "pink", "red", "blue", "green" };

const char *navicust_color_name(int c) { return c >= 1 && c <= 6 ? spin_names[c] : ""; }
