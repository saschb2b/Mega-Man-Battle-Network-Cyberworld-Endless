/* The tournament's bracket, its draw, the run's record and its entrants (bracket.h). */
#include "bracket.h"

#include <string.h>

#include "chips.h"
#include "data.h"
#include "flags.h"
#include "guardians.h"
#include "loot.h"
#include "pacing.h"
#include "rom.h"
#include "xbracket.h"
#include "xguardian.h"

/* A BN6 or BN5 Navi's plate on BN4's screen: XBR_PLATE_NAVI(n), the faces
 * composed for it at install (src/emu/xbracket_faces.c;
 * docs/multirom/bn4-tournament.md, Faces for every entrant), so BN4's screen
 * shows every entrant (the owner's call 6) */
#define BRACKET_PLATE(n, place) XBR_PLATE_NAVI(n)
/* ... and BN4's own Navis' plates, BN4's ids (GutsMan's 0x00) */
static int plate_of(int navi) { return guardian_bn4(navi) ? xguardian_bn4_plate(navi) : BRACKET_PLATE(navi, 0); }

/* ---- the run's record, in BN6's event flags ---- */

static int flags_read(int first, int bits) {
	int v = 0;
	for (int k = 0; k < bits; ++k) v |= (int)flag_get(first + k) << k;
	return v;
}

static void flags_write(int first, int bits, int v) {
	for (int k = 0; k < bits; ++k) {
		if (v >> k & 1) flag_set(first + k);
		else flag_clear(first + k);
	}
}

int bracket_rank(void) {
	if (run_debug_tourney_rank >= 0) return run_debug_tourney_rank > 3 ? 3 : run_debug_tourney_rank;
	return flags_read(TOURNEY_RANK_FLAG, 2);
}

int bracket_rematch(void) { return flags_read(TOURNEY_REMATCH_FLAG, 7); }

void bracket_record_won(int final) {
	int rank = flags_read(TOURNEY_RANK_FLAG, 2);
	flags_write(TOURNEY_RANK_FLAG, 2, rank < 3 ? rank + 1 : 3);
	flags_write(TOURNEY_REMATCH_FLAG, 7, final > 0 && final < 128 ? final : 0);
}

/* BN4's proved Navis (xguardian_bn4.h's list) where its ROM brings them into BN6's engine, the older nets on: each at his
 * four versions, held to a round's top as BN5's are */
static void pool_bn4(BracketPool *p) {
	for (int k = 0; k < xguardian_bn4_count() && p->n < BRACKET_POOL; ++k) {
		int navi = xguardian_bn4_navi(k);
		if (!xguardian_bn4_fightable(navi)) continue;
		p->navi[p->n] = (uint8_t)navi;
		p->older[p->n] = p->stand_in[p->n] = true;   /* (a BN6 Navi chip for his round till his own comes: the owner's call) */
		for (int v = 0; v < 4; ++v) p->hp[p->n][v] = (int16_t)xguardian_bn4_hp(navi, v);
		++p->n;
	}
}

/* The Navis moved of the games present (The entrants): BN6's guardians but
 * ProtoMan (Chaud's own), navi 17 and the super bosses; BN5's six where
 * its ROM brings them into BN6's engine, the older nets on; BN4's as each
 * is moved and proved (pool_bn4, docs/multirom/bn4-navis.md). Never the
 * Darkloids or Duo. */
static const uint8_t pool_bn6[] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 12, 13, 14, 15, 16, 18 };
/* (the pool never drops a moved Navi: room for BN6's, every older guardian and every BN4 seat, whichever are proved) */
_Static_assert(BRACKET_POOL >= sizeof pool_bn6 + (GUARDIAN_OLDER_LAST - GUARDIAN_OLDER_FIRST + 1) + (GUARDIAN_BN4_LAST - GUARDIAN_BN4_FIRST + 1),
               "BRACKET_POOL drops a moved Navi: raise it (src/core/run.h)");

static void pool_make(BracketPool *p) {
	const uint8_t *bn6 = pool_bn6;
	memset(p, 0, sizeof *p);
	for (unsigned i = 0; i < sizeof pool_bn6; ++i) {
		p->navi[p->n] = bn6[i];
		for (int v = 0; v < 4; ++v) p->hp[p->n][v] = (int16_t)(v < 3 ? navi_hp(bn6[i], v) : -1);
		++p->n;
	}
	if (!run_extra(EXTRA_OLDER)) return;
	for (int navi = GUARDIAN_OLDER_FIRST; navi <= GUARDIAN_OLDER_LAST && p->n < BRACKET_POOL; ++navi) {
		if (!xguardian_fightable(navi)) continue;
		p->navi[p->n] = (uint8_t)navi;
		p->older[p->n] = true;
		for (int v = 0; v < 4; ++v) p->hp[p->n][v] = (int16_t)xguardian_hp(navi, v);
		++p->n;
	}
	pool_bn4(p);
}

void bracket_draw(int depth, int rank, int rematch, RunBracket *b) {
	BracketPool p;
	pool_make(&p);
	run_bracket_draw(depth, rank, rematch, &p, b);
}

int bracket_chip(int navi, int version, int depth, int *code) {
	*code = 26;
	if (guardian_older(navi) || guardian_team(navi)) return xguardian_chip(navi, depth, code);
	/* (BN4's own: his Navi chip is no prize yet, though GutsMan's plays; his round pays a stand-in's, RunBracket.prize) */
	if (guardian_bn4(navi)) return 0;
	int chip = navi_chip(navi, version);
	if (chip <= 0) return 0;
	/* (its letter where the folder holds it, else its *, as a guardian's
	 * Navi chip comes: guardian_objs.c) */
	ChipInfo ci;
	chip_info(chip, &ci);
	char c = ci.ncodes ? ci.codes[0] : '*';
	bool held = false;
	for (int k = 0; k < 3 && run.codes[k]; ++k) held |= c == 'A' + run.codes[k] - 1;
	if (!held && memchr(ci.codes, '*', (size_t)ci.ncodes)) c = '*';
	*code = c == '*' ? 26 : c - 'A';
	return chip;
}

int bracket_tournament(int rank) {
	return rank >= 3 ? BN4_TOURNAMENT_FREE : rank == 2 ? BN4_TOURNAMENT_RED_SUN : rank == 1 ? BN4_TOURNAMENT_EAGLE : BN4_TOURNAMENT_DEN;
}

const char *bracket_title(int rank) {
	static const char *const titles[4] = { "The Den Battle Tournament", "The Eagle Tournament", "The Red Sun Tournament", "The Free Tournament" };
	return titles[rank < 0 ? 0 : rank > 3 ? 3 : rank];
}

void bracket_entrants(const RunBracket *b, int won, bool out, XbrEntrant e[BN4_ENTRANTS]) {
	/* (the places in bracket order, a first round's pairs 0-1, 2-3, 4-5 and
	 * 6-7, and the rounds each wins: MegaMan all three, the second round's
	 * Navi one, the final's two, the other half's best one; where MegaMan
	 * fell, his `won` and no more, and the Navi he fell to one more than
	 * his own) */
	const int navi[BN4_ENTRANTS] = { 0, b->navi[0], b->navi[1], b->others[0], b->navi[2], b->others[1], b->others[2], b->others[3] };
	int wins[BN4_ENTRANTS] = { 3, 0, 1, 0, 2, 0, 1, 0 };
	/* (the rounds settled on the screen: those MegaMan won, and the one he lost) */
	int settled = won + (out ? 1 : 0);
	if (out) {
		static const int foe[3] = { 1, 2, 4 };
		wins[0] = won;
		wins[foe[won > 2 ? 2 : won]] = won + 1;
	}
	for (int i = 0; i < BN4_ENTRANTS; ++i) {
		int rounds = 0;
		for (int r = 0; r < settled && r < wins[i]; ++r) rounds |= 1 << r;
		int in = wins[i] >= settled ? BN4_ENTRANT_IN : wins[i] == settled - 1 ? BN4_ENTRANT_OUT : 0;
		uint8_t id = i == 0 ? BN4_ENTRANT_MEGAMAN : navi[i] > 0 ? (uint8_t)plate_of(navi[i]) : 0xFF;
		e[i] = (XbrEntrant){ id, (uint8_t)(rounds | in), (uint8_t)(3 - wins[i]) };
	}
}
