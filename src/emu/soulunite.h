/* UNITE on BN6's Custom screen (issue #82, the Souls track's S2; docs/
 * docs/multirom/souls.md): BN5's Souls unite in BN6's battles by
 * BN5's rule, each behind the proxy form (soulproxy.h) with BN5's look,
 * abilities and passives (soullook.h, soulpower.h, soulpassive.h; the
 * track's S3-S5), its Chaos Unison's charge and BN5's DarkChip rule the
 * track's next milestones.
 * Element 0xB under OK is BN6's Beast Out emblem and BN5's UNITE button
 * in one place (docs/rom/souls.md, UNITE on BN6's Custom screen): it is
 * UNITE while the last chip picked lights a held Soul (BN5's check: the
 * chip of the Soul's kind as BN5 has it, soulkinds.h; a DarkChip of it
 * for its Chaos Unison; each once a battle), the emblem otherwise where
 * Beast Out stands, and a grey UNITE where only UNITE stands. UNITE stands
 * while the run holds a Soul and MegaMan is neither worried nor dark by
 * BN5's mood (his battle mood, opened as worried as his HP says) nor
 * beasted out; A on it runs BN5's own code for it, moved, into BN6's own
 * mode for a UNITE chosen (0x24, which Gregar keeps and never enters); B
 * gives the chip back; OK commits the proxy form with the Soul's turns (3,
 * Chaos Unison 1) and its used bit. Beast Out stays grey while a Soul is
 * united. A Soul's life from there is soullife.h's. */
#ifndef CW_SOULUNITE_H
#define CW_SOULUNITE_H

#include <stdbool.h>

/* (--dev unitebreak=N, the differential's own test: each must part BN6's
 * unison from BN5's, tests/xdiff/mutations.json) */
enum {
	SOULUNITE_BREAK_TURNS = 1,   /* a Soul committed with 4 turns where BN5 gives 3 */
	SOULUNITE_BREAK_USED = 2,    /* its used bit not set: the same Soul again in the battle */
	SOULUNITE_BREAK_KIND = 4,    /* a Soul lit by the kind after its own */
	SOULUNITE_BREAK_GREY = 8,    /* Beast Out not greyed while a Soul is united */
	SOULUNITE_BREAK_LEAVE = 16,  /* the Soul kept as MegaMan leaves the proxy form (a Cross chosen over it) */
};

/* The Souls in BN6's engine as the core starts, over the proxy form
 * (soulproxy_install first, then this): the Custom screen's hooks, a
 * Soul's life (soullife_install), BN5's A on UNITE moved and its art and
 * the Souls' pictures copied from BN5's ROM into the Souls' free space,
 * mode 0x24's pictures pointed at them; then each Soul's own code, look,
 * abilities and passives (soulcode.h, soullook.h, soulpower.h,
 * soulpassive.h). Once a core; false (nothing written) where BN5's ROM is
 * not read or a byte it stands on is not as expected. `breaks`
 * SOULUNITE_BREAK_*, 0 none. */
bool soulunite_install(int breaks, int soulbreak);
/* Whether the Souls stand in BN6's engine this session (soulunite_install
 * done): their RAM (BN6_SOULS) is theirs and read */
bool soulunite_ready(void);
/* soulbreak (--dev soulbreak=N, a differential spec's): the Souls track's
 * S3-S5 parts broken, each the differential's own test: the look's breaks
 * (soullook.h) in its low nibble, the abilities' (soulpower.h) in the
 * next, the passives' (soulpassive.h; ColonelSoul's from bit 11,
 * soulcolonel.h) from bit 8, the chips' (soulchips.h) from bit 16, the
 * mood's (soulmood.h) from bit 24, BN4's Souls' own (soulrapid.h) from
 * bit 30 */
#define SOULBREAK_LOOK(b)    ((b) & 0xF)
#define SOULBREAK_POWER(b)   ((b) >> 4 & 0xF)
#define SOULBREAK_PASSIVE(b) ((b) >> 8 & 0xFF)
#define SOULBREAK_CHIPS(b)   ((b) >> 16 & 0xFF)
#define SOULBREAK_MOOD(b)    ((b) >> 24 & 0x3F)
#define SOULBREAK_BN4(b)     ((b) >> 30 & 1)
/* The run's Souls, bit k BN5's Soul 7 + k (souls.h), then BN4's from bit
 * SOULS_HELD_BN4, Team ProtoMan's from bit 18 and DS Crosses from 24, for
 * the battles from the next Custom screen on: the director's as each
 * battle begins, the differential's from its spec. None (0) leaves BN6's
 * Custom screen as it is, byte for byte. */
void soulunite_held(unsigned souls);
/* The run's BN4 Souls by BN4's numbers (bit n - 1 its Soul n, its form:
 * souls.h's souls_held_bn4) as soulunite_held's bits of them, each moved
 * one's from SOULS_HELD_BN4 (soulbn4_held), to OR with BN5's six */
unsigned soulunite_bn4_bits(unsigned bn4);
/* ... a core of its own's (hook_core's: an Arena pair core, its player's
 * Souls), UNITE standing there in a link battle too (the Soul carried to
 * the other GBA by the pair: src/online/arena_souls.c); false where the
 * core has no table of its own */
struct mCore;
bool soulunite_held_core(struct mCore *core, unsigned souls);
/* BN5's Soul `soul` (1-12): its bit in a MegaMan's Souls held (BN5's
 * flag BN5_FLAG_SOUL + it, as BN5's ROM names it; Team ProtoMan's 1-6,
 * whose flags Team Colonel's ROM leaves 0xFF, past BN4's: soulteam.h's
 * SOULS_HELD_TEAM), -1 none */
int soulunite_held_bit(int soul);
/* The held mask of BN5's Souls `bn5` (bit k BN5's Soul k + 1, as
 * souls_held_bn5 keeps them) in the bits soulunite_held takes: Team
 * Colonel's in 0-5, Team ProtoMan's in SOULS_HELD_TEAM on, each of theirs
 * only where it stands (soulunite_has_bn5), DS starts from SOULS_HELD_DS.
 * BN4's are OR'd in apart
 * (soulunite_bn4_bits) */
unsigned soulunite_mask_bn5(unsigned bn5);
/* Whether BN5's Soul `soul` (1-12) stands in BN6's engine this session:
 * Team Colonel's six where UNITE is installed (soulunite_ready), Team
 * ProtoMan's each where its code is moved too (soulpower_team) */
bool soulunite_has_bn5(int soul);
/* The differential's Souls (src/dev/xdiff.c, a spec's souls6): where
 * `souls` names one, the proxy form and the Souls installed with the
 * spec's breaks (soulunite_install's), MegaMan holding them; each battle begun dark by BN5's
 * meter where `dark` (soulmood.h's soulmood_dev_dark). False where they
 * could not be installed. */
bool soulunite_dev(unsigned souls, int unitebreak, int soulbreak, bool dark);

#endif
