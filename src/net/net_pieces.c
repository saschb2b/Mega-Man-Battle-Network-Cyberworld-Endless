/* Set pieces: which of BN6's own interactables a layer holds (epic #49,
 * docs/world/level-design/set-pieces.md). Each area repeats the few its
 * originals hold; a layer takes one or two by its place in the act, from
 * the run's seed and the depth alone, so a Net Dealer earlier in the act
 * knows which keys to stock. Where each stands is net_gen.c's. */
#include "net.h"
#include "pacing.h"
#include "run.h"

/* What each area's original maps hold, as weights (BN6's own placements:
 * the epic's Research 1): purple data in every area but the Secret Area,
 * the most in the Graveyard and the Undernet; Rush's bone gaps in
 * Central, Seaside, Green, Sky, the Undernet and ACDC's homepage, the
 * longest in Sky; teleport pairs where their gem marks them, Green's four
 * in Green Area 1, Sky's three, Central's one; security cubes in every
 * comp and homepage, Central and Seaside; the Link Navis' obstacles
 * of the area's own kinds (Seaside's water and cyclone, Green's trees,
 * Sky's clouds, flames and water, the Underground's under the Nest, all
 * five in the Graveyard, which keeps nearly all its data behind them;
 * none in Central); arrow lanes where BN6's maps lay arrow panels, the
 * most in Seaside, whose second area is a field of them, few in Sky, whose
 * layers seldom leave a short gap from a far floor back to the way (one
 * in ten found room), none in Robot Control's (two ways drawn, its
 * layers too close); invisible paths where BN6's maps hide one (Seaside
 * 1, Sky 2, Underground 1, Undernet 2), from the second act on. */
static const struct { uint8_t purple, rush, rush_len, teleport, obstacle, kinds, cube, arrow, hidden; } area_pieces[BIOME_COUNT] = {
	[BIOME_CENTRAL] = { 2, 3, 2, 1, 0, 0, 2 },
	[BIOME_SEASIDE] = { 2, 2, 1, 0, 2, 1 << BLOCK_WATER | 1 << BLOCK_CYCLONE, 1, 3, 1 },
	[BIOME_SKY] = { 2, 3, 3, 3, 3, 1 << BLOCK_CLOUD | 1 << BLOCK_FLAMES | 1 << BLOCK_WATER, 0, 1, 1 },
	[BIOME_GREEN] = { 2, 3, 1, 4, 2, 1 << BLOCK_TREE, 0, 2 },
	[BIOME_GRAVEYARD] = { 4, 0, 0, 0, 4, 0x1F },
	[BIOME_UNDERNET] = { 4, 2, 2, 0, 0, 0, 2, 2, 2 },
	[BIOME_SECRET] = { 0, 0, 0 },
	[BIOME_NEST] = { 1, 0, 0, 0, 3, 1 << BLOCK_CLOUD | 1 << BLOCK_CYCLONE | 1 << BLOCK_FLAMES, 0, 2, 2 },
	[BIOME_COMP] = { 1, 0, 0, 0, 0, 0, 3 },
	[BIOME_HOMEPAGE] = { 2, 0, 0, 0, 0, 0, 3 },
	[BIOME_COMP_B] = { 1, 0, 0, 0, 0, 0, 3 },
	[BIOME_ROBOT_COMP] = { 1, 0, 0, 0, 0, 0, 3 },
	[BIOME_AQUARIUM_COMP] = { 1, 0, 0, 0, 0, 0, 3 },
	[BIOME_JUDGE_COMP] = { 1, 0, 0, 0, 0, 0, 3, 2 },
	[BIOME_WEATHER_COMP] = { 1, 0, 0, 0, 0, 0, 3 },
	[BIOME_COPYBOT_COMP] = { 1, 0, 0, 0, 0, 0, 3 },
	[BIOME_ACDC_HP] = { 2, 2, 1, 0, 0, 0, 3 },
	[BIOME_GREEN_HP] = { 2, 0, 0, 0, 0, 0, 3 },
	[BIOME_SKY_HP] = { 2, 0, 0, 0, 0, 0, 3 },
};

static uint32_t piece_hash(int depth, uint32_t salt) {
	uint32_t h = (run.seed ^ (uint32_t)depth * 0x9E3779B9u ^ salt) * 2654435761u;
	h ^= h >> 15;
	return h * 2246822519u;
}

/* A cube's lock: Seaside's a toll, as its Area 2 takes 100 zenny a pass;
 * the Undernet's its own doors (issue #47), a number door on an act's
 * first layer and on a dark warp's (its answer on the layer itself), else
 * a skull door half the time, which the act's Net Dealer's WWW-ID opens;
 * elsewhere a P-Code told on the layer, as BN6's comps and homepages ask. */
int layer_cube_kind(int depth, int biome, int kind) {
	if (biome == BIOME_SEASIDE) return BLOCK_TOLL;
	if (biome != BIOME_UNDERNET) return BLOCK_PCODE;
	if (kind != LAYER_NORMAL || layer_in_act(depth) == 0) return BLOCK_NUMBER;
	return piece_hash(depth, 0x5C011u) >> 9 & 1 ? BLOCK_SKULL : BLOCK_NUMBER;
}

/* A layer's pieces (PIECE_* bits): none on the run's first layer or in the
 * Secret Area; else, as the act goes, one on its first layer (half of
 * them), two on its middle one (the dealer's: a choice of where to spend),
 * one of them a lock, one on the guardian's (four in ten), one on a dark
 * warp's layer (six in ten); each of the area's, picked by its weight,
 * never twice. */
unsigned layer_pieces_forced;

/* The pieces an area has at all (a weight of its own). */
static unsigned area_has(int biome) {
	return (area_pieces[biome].purple ? PIECE_PURPLE : 0) | (area_pieces[biome].rush ? PIECE_RUSH : 0) |
		(area_pieces[biome].teleport ? PIECE_TELEPORT : 0) | (area_pieces[biome].obstacle ? PIECE_OBSTACLE : 0) |
		(area_pieces[biome].cube ? PIECE_CUBE : 0) | (area_pieces[biome].arrow ? PIECE_ARROW : 0) | (area_pieces[biome].hidden ? PIECE_HIDDEN : 0);
}

static unsigned rolled_pieces(int depth, int biome, int kind);

unsigned layer_pieces(int depth, int biome, int kind) {
	if (depth <= 1 || kind == LAYER_SECRET || biome < 0 || biome >= BIOME_COUNT) return 0;
	/* (--dev pieces=MASK: those of the area's every layer, for captures;
	 * no Rush before a guardian still) */
	unsigned forced = layer_pieces_forced & area_has(biome) & (kind == LAYER_NORMAL && is_boss_depth(depth) ? ~(unsigned)PIECE_RUSH : ~0u);
	return rolled_pieces(depth, biome, kind) | forced;
}

/* The locks a player opens or finds his way past: what the act's middle
 * layer holds one of (an arrow lane is a shortcut, a teleport pair most
 * often one too, a purple data a lock on one thing alone) */
#define PIECE_LOCKS (PIECE_RUSH | PIECE_OBSTACLE | PIECE_CUBE | PIECE_HIDDEN)

/* Weight w[i] in a pick: none for a piece already got, nor where the pick
 * must be a lock, for any other or for an obstacle no Cross the run holds
 * opens (a lesson for the next run's Cross is no lock on this one). */
static int pick_weight(int i, const int *w, const unsigned *bits, unsigned got, bool lock, bool openable) {
	if (got & bits[i]) return 0;
	if (lock && (!(bits[i] & PIECE_LOCKS) || (bits[i] == PIECE_OBSTACLE && !openable))) return 0;
	return w[i];
}

/* Whether the area's layers draw BN6's teleport gem (netmap_kit's gem):
 * none where another game's area dresses it (run_dress), nor in Sky,
 * whose maps' gem its kit does not learn (Sky's three pairs wait on it:
 * none of its layers' stood over 200 runs, docs/world/level-design/set-pieces.md, How often). */
static bool draws_gem(int biome) { return biome != BIOME_SKY && run_dress(biome) == biome; }

static unsigned rolled_pieces(int depth, int biome, int kind) {
	int in_act = layer_in_act(depth);
	/* (the act's middle layer always holds its two: the run's second
	 * layer a lock every run, where one in two runs had met none by the
	 * act's guardian, the census over 200 runs, docs/world/level-design/set-pieces.md, How often) */
	int chance = kind == LAYER_UNDERNET ? 60 : in_act == 0 ? 50 : in_act == 1 ? 100 : 40;
	int budget = kind == LAYER_NORMAL && in_act == 1 ? 2 : 1;
	bool must_lock = kind == LAYER_NORMAL && in_act == 1;
	uint32_t h = piece_hash(depth, 0x9A7B1E5Du);
	if ((int)(h % 100) >= chance) return 0;
	/* (and a weight of nothing, so an area with few of BN6's pieces keeps
	 * them rare, as its maps do: about one in two of BN6's maps holds a
	 * purple data) */
	/* (no Rush before a guardian: his cutscene restarts every NPC script on
	 * the map, the guardian's actors too) */
	/* (an invisible path from the second act on: a secret for a player who
	 * knows the net by then) */
	/* (a teleport where the layer's maps draw BN6's gem, else its weight
	 * nothing's, as none stood there: the purple data as often) */
	int tele = area_pieces[biome].teleport, gem = draws_gem(biome) ? tele : 0;
	int w[8] = { area_pieces[biome].purple, kind == LAYER_NORMAL && is_boss_depth(depth) ? 0 : area_pieces[biome].rush, gem,
		area_pieces[biome].obstacle, area_pieces[biome].cube, area_pieces[biome].arrow, depth > 3 ? area_pieces[biome].hidden : 0,
		2 + tele - gem };
	unsigned bits[8] = { PIECE_PURPLE, PIECE_RUSH, PIECE_TELEPORT, PIECE_OBSTACLE, PIECE_CUBE, PIECE_ARROW, PIECE_HIDDEN, 0 }, got = 0;
	bool openable = w[3] && layer_block_kind(depth, biome) >= 0 && block_openers(layer_block_kind(depth, biome)) & layer_crosses(depth);
	for (int k = 0; k < budget; ++k) {
		/* (the last pick a lock where none came before it) */
		bool lock = must_lock && k == budget - 1 && !(got & PIECE_LOCKS);
		int total = 0;
		for (int i = 0; i < 8; ++i) total += pick_weight(i, w, bits, got, lock, openable);
		if (!total) continue;
		int roll = (int)((h >> (8 + 8 * k)) % (uint32_t)total);
		for (int i = 0; i < 8; ++i) {
			int wi = pick_weight(i, w, bits, got, lock, openable);
			if (roll < wi) { got |= bits[i]; break; }
			roll -= wi;
		}
	}
	return got;
}

bool layer_purple(int depth, int biome, int kind) { return layer_pieces(depth, biome, kind) & PIECE_PURPLE; }

int layer_battler_forced;

/* Whether act `act` (0-based) of cycle `loop` holds a Battler, of the acts
 * 1 to `last`: a coin each, and where none came up, one of them anyway */
static bool battler_act(int loop, int act, int last) {
	bool any = false;
	for (int a = 1; a <= last; ++a) any |= piece_hash(loop * 32 + a, 0xBA771E5u) >> 11 & 1;
	if (!any) return act == 1 + (int)(piece_hash(loop * 32, 0xBA771E6u) % (uint32_t)last);
	return piece_hash(loop * 32 + act, 0xBA771E5u) >> 11 & 1;
}

/* (BN6's five in order through the acts that may hold one: the endless
 * net's second act the first, its sixth the fifth; the short net's second
 * act the first, its third the fifth; a later cycle's the fifth) */
int layer_battler(int depth, int kind) {
	if (kind != LAYER_NORMAL || is_boss_depth(depth)) return 0;
	if (layer_battler_forced) return layer_battler_forced;
	int act = pacing_act(depth), loop = pacing_loop(depth), last = run.mode == RUN_SHORT ? 2 : 5;
	if (layer_in_act(depth) != 0 || act < 1 || act > last || !battler_act(loop, act, last)) return 0;
	return loop ? 5 : 1 + (4 * (act - 1) + (last - 1) / 2) / (last - 1);
}

/* A tournament's Mr.Prog on the layer (run_tourney_at: an act's first
 * layer, rarely; docs/game/tournament.md) */
bool layer_tourney(int depth, int kind) { return kind == LAYER_NORMAL && !is_boss_depth(depth) && run_tourney_at(depth); }
bool layer_relay(int depth, int kind) { return kind == LAYER_NORMAL && !is_boss_depth(depth) && run_relay_at(depth); }

bool layer_area_hides(int biome) { return biome >= 0 && biome < BIOME_COUNT && area_pieces[biome].hidden > 0; }

int layer_keys_last(int depth, int *kind) {
	*kind = run.side_kind == LAYER_BACK ? LAYER_BACK : LAYER_NORMAL;
	return *kind == LAYER_BACK ? depth : depth + 2;
}

int layer_pieces_ahead(int depth, unsigned piece) {
	int n = 0, kind, last = layer_keys_last(depth, &kind);
	for (int d = depth; d <= last && (d == depth || layer_in_act(d) > 0); ++d)
		n += (layer_pieces(d, biome_for_depth(d), kind) & piece) != 0;
	return n;
}

/* The longest gap Rush bridges in the area (Sky's run to three panels, as
 * Sky Area 1's do); a layer's gap is one to this long, from its seed. */
int layer_rush_len(int depth, int biome) {
	int most = biome >= 0 && biome < BIOME_COUNT ? area_pieces[biome].rush_len : 1;
	if (most < 1) most = 1;
	return 1 + (int)((piece_hash(depth, 0x0B0E5u) >> 4) % (uint32_t)most);
}

/* BN6's RegUP2 (+2 MB) on each of the first act's two layers before its
 * guardian, RegUP3 (+3) on each later act's: from 4 MB, 8 after the first
 * act, 14 after the second, 20 after the third (the short net's), 38
 * after the sixth; none on a guardian's layer or the Nest's, a side
 * layer's, or past REG_MAX. A chip of the act's tier fits as the Regular
 * Chip by then: Sword and AreaGrab at 8, WideSwrd at 12, LongSwrd and
 * DolThdr1 at 24-25. */
int layer_regup(int depth, int kind) {
	int reg = REG_START;
	for (int d = 1; d <= depth; ++d) {
		if (is_boss_depth(d)) continue;
		int mb = pacing_act(d) == 0 && pacing_loop(d) == 0 ? 2 : 3;
		if (reg + mb > REG_MAX) return 0;
		if (d == depth) return kind == LAYER_NORMAL ? mb : 0;
		reg += mb;
	}
	return 0;
}

/* (as powers.c gives them: the Cross brought keeps alone, else each
 * guardian of navis 1-5 deleted before `depth` gives his) */
unsigned layer_crosses(int depth) {
	if (run.cross) return 1u << run.cross;
	/* (a trip back holds what the run holds by now, docs/world/home/) */
	if (run.side_kind == LAYER_BACK && run.home_depth) depth = run.home_depth;
	unsigned held = 0;
	for (int d = 1; d < depth; ++d)
		if (is_boss_depth(d)) {
			int navi = run_guardian(biome_for_depth(d));
			if (navi >= 1 && navi <= 5) held |= 1u << navi;
		}
	return held;
}

/* Gregar's pairs: the cyberwater and the cloud ElecMan or EraseMan, the
 * cybertree HeatMan or SlashMan, the flames HeatMan or ChargeMan, the
 * cyclone SlashMan or ChargeMan (navis 1 Heat, 2 Elec, 3 Slash, 4 Erase,
 * 5 Charge) */
unsigned block_openers(int kind) {
	static const uint8_t openers[BLOCK_KINDS] = { 1 << 2 | 1 << 4, 1 << 1 | 1 << 3, 1 << 1 | 1 << 5, 1 << 3 | 1 << 5, 1 << 2 | 1 << 4 };
	return kind >= 0 && kind < BLOCK_KINDS ? openers[kind] : 0;
}

/* The pick of n kinds among `set`, by r. */
static int nth_kind(unsigned set, uint32_t r) {
	int n = 0;
	for (int k = 0; k < BLOCK_KINDS; ++k) n += set >> k & 1;
	if (!n) return -1;
	int pick = (int)(r % (uint32_t)n);
	for (int k = 0; k < BLOCK_KINDS; ++k)
		if (set >> k & 1 && pick-- == 0) return k;
	return -1;
}

/* Mostly one the run can clear (four in five), else one it can't, a hint
 * for the next run's Cross; with no Cross that clears any of the area's,
 * one of them two layers in five, else none (a locked pocket a run can't
 * open is dead weight, one now and then a lesson). */
int layer_block_kind(int depth, int biome) {
	if (biome < 0 || biome >= BIOME_COUNT) return -1;
	unsigned kinds = area_pieces[biome].kinds, held = layer_crosses(depth), open = 0;
	for (int k = 0; k < BLOCK_KINDS; ++k)
		if (kinds >> k & 1 && block_openers(k) & held) open |= 1u << k;
	uint32_t h = piece_hash(depth, 0x0B57AC1Eu);
	if (open) return (h % 100 < 80 || open == kinds) ? nth_kind(open, h >> 8) : nth_kind(kinds & ~open, h >> 8);
	return h % 100 < 40 ? nth_kind(kinds, h >> 8) : -1;
}
