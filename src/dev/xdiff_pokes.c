/* xdiff_pokes.h: the differential's pokes, into the copy the spec's battle runs. */
#include "xdiff_pokes.h"

#include <stdio.h>

#include "bytes.h"
#include "chip_entry.h"
#include "emu.h"
#include "free_space.h"
#include "thumb_reloc.h"
#include "xchips_registry.h"
#include "xdiff_bn4.h"
#include "xdiff_events.h"
#include "xvirus_bn4.h"
#include "xvirus_bn5.h"

/* the veneer of family f's calls on to BN6's routine `to`, its bus address; 0 none */
static uint32_t veneer_of(const XVirusFamily *f, uint32_t to) {
	for (uint32_t at = f->home + XV_HOME_VENEERS; at + THUMB_VENEER_SIZE <= f->home + XV_HOME_SIZE; at += THUMB_VENEER_SIZE) {
		uint8_t v[THUMB_VENEER_SIZE];
		uint32_t t;
		for (uint32_t i = 0; i < THUMB_VENEER_SIZE; ++i) v[i] = emu_read8(at + i);
		if (!thumb_veneer_target(v, &t)) return 0;
		if (t == (to & ~1u)) return at;
	}
	return 0;
}

/* each family's veneer on to BN6's routine `at` aimed at `v` instead */
static void call_aim(uint32_t at, uint32_t v) {
	uint8_t b[4];
	put32(b, v | 1);
	/* (BN5's families, then BN4's where they are installed: xdiff_bn4.h's xd4_family) */
	for (int k = 0; k < xvirus_bn5_count + xd4_family_count(); ++k) {
		const XVirusFamily *f = k < xvirus_bn5_count ? xvirus_bn5[k] : xd4_family(k - xvirus_bn5_count);
		uint32_t veneer = veneer_of(f, at);
		if (!veneer) continue;
		emu_write(veneer + 8, b, 4);
		printf("xdiff: %s's call to %08x (veneer %08x) aimed at %08x\n", f->name, (unsigned)at, (unsigned)veneer, (unsigned)v);
	}
}

/* whether `to`, a moved range's copy, is in the code of a BN5 Navi none of the spec's foes is: each Navi's copy of BN5's
 * code is his own, no relocation of a routine, and its BN5 addresses lie among BN6's own code and BN4's, so a poke there is
 * not his unless the spec fights him (toadman_sea_elec's BN6 0x080C64EB lies in Meddy's copy of BN5's 0x080C6000-0x080C665C,
 * which took the poke from ToadMan's battle once Meddy was moved; BN4's WoodMan's 0x080F50E4 in SearchMan's) */
static bool another_navis(const Spec *s, uint32_t to) {
	int ids[MAX_FOES], n = 0;
	for (int k = 0; !s->bn4 && k < s->nfoes; ++k) ids[n++] = s->foes[k].id;
	return xd_navi_copy_apart(ids, n, to);
}

/* Equal source addresses in different cartridges are unrelated. MagTect's
 * copy overlaps LeaderR and a BN5 family overlaps BN4's TimeBomb. */
static bool family_copy(uint32_t to, bool bn4) {
	const XVirusFamily *const *families = bn4 ? xvirus_bn4 : xvirus_bn5;
	int count = bn4 ? xvirus_bn4_count : xvirus_bn5_count;
	for (int k = 0; k < count; ++k)
		for (int i = 0; i < families[k]->nblocks; ++i) {
			const XvBlock *b = &families[k]->blocks[i];
			if (to >= b->at && to < b->at + (b->end - b->start)) return true;
		}
	return false;
}

/* whether moved range r holds the poke's address and is a copy of the kind poke_range lets take it (below) */
static bool range_may_take(const Spec *s, const XvMoved *r, const Poke *p) {
	if (p->at < r->from || p->at >= r->from + r->len) return false;
	if (!p->bn5 && ((r->to >= FREE_CHIP_MOVED && r->to < FREE_CHIP_MOVED_END) || (r->to >= FREE_CHIP_ART && r->to < FREE_TAIL))) return false;
	if (p->bn5 && (family_copy(r->to, true) || (r->to >= FREE_BN4_NAVIS && r->to < FREE_BN4_NAVI_SPRITE))) return false;
	if ((p->bn5 || !xd_spec_bn4_code(s)) && r->to >= FREE_BN4_CHIPS && r->to < FREE_BN4_CHIPS_END) return false;
	/* (nor BN5's Souls' moved code: BN4's 0x080EBDC0 is BN5's too; nor Team ProtoMan's: MagnetSoul's block of BN5's
	 * 0x080EC7DE-0x080EC884 lies over BN4's spread chips' state, 0x080EC760-0x080EC842, and took four of its mutations) */
	return !(s->bn4 && (family_copy(r->to, false) || (r->to >= FREE_SOULS && r->to < FREE_SOULS_END) ||
	                    (r->to >= FREE_TEAM_SOULS && r->to < FREE_TEAM_SOULS_END)));
}

/* whether `to`, a moved range's copy, is in BN4's chips' code (FREE_BN4_CHIPS) */
static bool bn4_chips_code(uint32_t to) {
	return to >= FREE_BN4_CHIPS && to < FREE_BN4_CHIPS_END;
}

/* An engine-only spec with a moved BN4 chip in the folder. BlakWeap's writes at 0x080CCA72
 * and 0x080CCA7A also land in a BN5 family. Give BN4's unit precedence for a plain poke. */
static bool bn4_chip_folder(const Spec *s) {
	if (s->bn4 || s->bn5 || !s->bn6) return false;
	for (int i = 0; i < s->nfolder[1]; ++i) {
		const XChipReg4 *chip = xreg4_at((int)chip_entry_id(s->folder[1][i]));
		if (chip && chip->how == XREG_MOVED) return true;
	}
	return false;
}

/* the moved range a poke's address is in, -1 none: the family's own ranges, moved last, first (BN6's tables grown are
 * among the ranges too); the chips' moved code for a poke5 alone, its BN5 addresses lying among BN6's own attack families'
 * code; never BN4's Navis' for a poke5, BN4's addresses of their blocks lying among BN5's (ThunderMan's, WindMan's and
 * FireMan's, moved after it), nor BN4's chips' units' (PanlSht's shot's block, 0x080DCAA4-0x080DCC5C, holds BN5's
 * BlizzardMan's and CloudMan's chips' spawns' addresses); and never a BN5 Navi's copy but the spec's own foes'
 * (another_navis), nor the other cartridge's virus family (family_copy), nor a BN4 chip unit's but xd_spec_bn4_code's;
 * a BN4 Navi's copy in a spec of BN4's that fights him not either, but where no other range holds the address
 * (xd4_navi_copy_apart: 0.26.0's Navis copy the blocks of DarkBomb's and Boomer's that their units do) */
static int poke_range(const Spec *s, const XvMoved *m, int n, const Poke *p) {
	if (!p->bn5 && bn4_chip_folder(s)) {
		for (int i = n - 1; i >= 0; --i)
			if (bn4_chips_code(m[i].to) && p->at >= m[i].from && p->at < m[i].from + m[i].len) return i;
	}
	int other = -1;   /* (a poke5's) another Navi's copy holding it */
	for (int k = n - 1; k >= 0; --k)
		if (range_may_take(s, &m[k], p)) {
			bool apart4 = s->bn4 && xd4_navi_copy_apart(s, m[k].to);
			if (!another_navis(s, m[k].to) && !apart4) return k;
			if ((p->bn5 || apart4) && other < 0) other = k;
		}
	return other;
}

/* the comparator's own test: bytes written into BN6's copy after the
 * install (an address of BN5's moved, to its copy; each copy of a block more than one family copies), or a call's veneer
 * aimed at another routine; those in RAM (`ram`) once the game has booted,
 * over what it copied there (IWRAM's routines, from their image) */
void xd_pokes_put(const Spec *s, bool ram) {
	int n;
	const XvMoved *m = xvirus_moved(&n);
	for (int i = 0; i < s->npokes; ++i) {
		const Poke *p = &s->pokes[i];
		uint32_t at = p->at;
		uint8_t b[4];
		if ((p->size && (at >> 24 == 2 || at >> 24 == 3)) != ram) continue;   /* (EWRAM, IWRAM) */
		if (!p->size) {
			call_aim(p->at, p->v);
			continue;
		}
		int k = p->own ? -1 : poke_range(s, m, n, p);   /* (poke6=: BN6's own, a copy's BN4 or BN5 address though it is) */
		if (k >= 0) at = at - m[k].from + m[k].to;
		if (p->bn5 && at == p->at) {
			fprintf(stderr, "xdiff: poke5 %08x is in no moved range\n", (unsigned)p->at);
			continue;
		}
		put32(b, p->v);
		emu_write(at, b, (size_t)p->size);
		printf("xdiff: poke %08x (%08x) = %0*x\n", (unsigned)p->at, (unsigned)at, 2 * p->size, (unsigned)p->v);
		/* (a block more than one family copies, each copy: BN4's summoned appear, Mettaur's and Melody's; and each BN4 chip
		 * unit's copy holding the address, a block of one unit inside another's: ShotStar's star's spawner, which
		 * Meteors' unit copies alone, in ShotStar's own) */
		for (int j = 0; k >= 0 && j < k; ++j)
			if (((m[j].from == m[k].from && m[j].len == m[k].len) || (bn4_chips_code(m[j].to) && bn4_chips_code(m[k].to) &&
			     p->at >= m[j].from && p->at < m[j].from + m[j].len)) && m[j].to != m[k].to && range_may_take(s, &m[j], p)) {
				emu_write(p->at - m[j].from + m[j].to, b, (size_t)p->size);
				printf("xdiff: poke %08x (%08x, a copy) = %0*x\n", (unsigned)p->at, (unsigned)(p->at - m[j].from + m[j].to), 2 * p->size, (unsigned)p->v);
			}
	}
}
