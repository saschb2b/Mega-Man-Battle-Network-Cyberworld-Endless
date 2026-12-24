/* DarkChips on the run (docs/game/meta/): the flame of darkness on each act's
 * middle layer, the chip taken, its price in max HP
 * after a battle a dark power ran in, either net's, and the chips in the
 * Pack. */
#include "director_dark.h"

#include "chip_entry.h"

#include <stdio.h>

#include "chips.h"
#include "cinema.h"
#include "dark_words.h"
#include "darkbn6.h"
#include "darkchips.h"
#include "data.h"
#include "debug.h"
#include "director_folder.h"
#include "director_state.h"
#include "emu.h"
#include "encounter.h"
#include "gamecall.h"
#include "rom.h"
#include "soulunite.h"
#include "save.h"
#include "talk.h"
#include "xnavi.h"

static bool dark_price_told;    /* MegaMan has said all of a DarkChip's price (a new run or a CONTINUE forgets) */

/* BN5's own DarkChips play in BN6's battles: its mood and worried rule are
 * in them (soulmood.h, with the Souls where BN5's Navis are) */
static bool dark_bn5_plays(void) { return soulunite_ready(); }

/* Kind `k` played by BN6's rule (a BugFrag a use, its base chip without
 * one): BN6's four, but one whose record BN5's code plays where BN5's ROM
 * is read (darkbn6_bn5_code) */
static bool dark_bn6_rule(int k) { return dark_bn6_id(k) && !darkbn6_bn5_code(dark_bn6_id(k)); }

/* Kind `k` plays in BN6's battles: by BN6's rule, or by BN5's where its
 * mood is in (BN5's own seven, and BN6's record of a name BN5's code
 * plays: DarkPlus only so, darkchips.h) */
static bool dark_kind_plays(int k) {
	if (k >= DARK_KINDS) return k < DARK_TOTAL && !chips_sits_out(dark_chip_id(k));
	int id = dark_chip_id(k);
	if (dark_bn6_rule(k)) return true;
	return id && (k != DARK_PLUS_KIND || darkbn6_bn5_code(id)) && dark_bn5_plays();
}

/* A flame holding kind `k`, one BN6's battles play by BN6's rule (docs/game/meta/bn6-darkchips.md,
 * BN6's own DarkChips): its words naming what its dark power does, the
 * BugFrag it burns and its base chip, from the ROM; `flame` its list-7
 * sprite (BN6's blue flame turned purple, or BN5's on its acts). */
static void dark6_flame_setup(int k, int flame) {
	static char chip[ROM_NAME], base[ROM_NAME], does[100];
	static ScriptsDark6 words;
	int id = dark_bn6_id(k), from = darkbn6_base(id);
	layer_objs_dark_flame = id && from ? flame : -1;
	if (layer_objs_dark_flame < 0) return;
	ChipInfo ci;
	chip_info(id, &ci);
	snprintf(chip, sizeof chip, "%s", ci.name);
	chip_info(from, &ci);
	snprintf(base, sizeof base, "%s", ci.name);
	darkbn6_does(id, does, sizeof does);
	words = (ScriptsDark6){ chip, base, does, !(profile.dark6_taught & DARK6_FLAME_TAUGHT) };
	layer_objs_dark6 = &words;
	layer_objs_dark_chip = chip;
	if (emu_debug_on()) fprintf(stderr, "dark: BN6's flame of darkness with %s (%s without a BugFrag), list 7 %d\n", chip, base, layer_objs_dark_flame);
}

/* A flame of darkness on the middle layer of each act (docs/game/meta/darkchips.md,
 * DarkChips): a DarkChip the run lacks, from the run's seed and the act, in
 * its last bystander's place (layer_objs_dark_flame): BN5's flame on the
 * acts its areas dress, offering its kinds (BN6's
 * four among them; BlakWing and DjangoDS once the run holds a dark power
 * they can follow), BN4's offers on its own layers, BN6's four elsewhere. None where the
 * run holds every one. Its words follow the rule the chip plays by. A
 * CONTINUE on its layer finds the flame it was made with (dark_flame_of). */
void dark_flame_setup(void) {
	layer_objs_dark_flame = -1;
	layer_objs_dark6 = NULL;
	layer_objs_dark_does = "";
	D.dark_kind = -1;
	D.dark_given = false;
	if (run.side_kind != LAYER_NORMAL || layer_in_act(run.depth) != 1 || !run_extra(EXTRA_DARKCHIPS)) return;
	const NetAreaDef *area = D.layer_tiles >= NET_AREAS ? net_area_def(D.layer_tiles) : NULL;
	bool four = area && area->xrom == 1 + XROM_BN4_RED_SUN_US;
	bool five = area && area->xrom == 1 + XROM_BN5_DS_US && dark_bn5_plays();
	/* (DarkPlus by BN5's flame alone, where BN5's code plays it: the
	 * owner's call of 13 October 2026; BN6's US DarkPlus does nothing) */
	D.dark_kind = four ? dark_flame_four(run.seed, run.depth, run.side_kind) :
	              dark_flame_of(run.seed, run.depth, run.side_kind, !five, dark_kinds_offered(five, five && dark_kind_plays(DARK_PLUS_KIND), five && dark_any()));
	if (D.dark_kind < 0) return;
	int flame = five ? xnavi_object(XOBJ_DARK_FLAME) : xnavi_bn6_flame();
	if (dark_bn6_rule(D.dark_kind)) { dark6_flame_setup(D.dark_kind, flame); return; }
	static char chip[ROM_NAME];
	ChipInfo ci;
	int id = dark_chip_id(D.dark_kind);
	chip_info(id, &ci);
	if (!ci.name[0]) return;
	layer_objs_dark_flame = flame;
	snprintf(chip, sizeof chip, "%s", ci.name);
	layer_objs_dark_chip = chip;
	/* BN4's chips have the same price. Only BN5's rule waits for a
	 * worried MegaMan, so keep its first explanation for that flame. The
	 * late two have no price of their own and wait for a dark power. */
	bool late = D.dark_kind >= DARK_LATE_FIRST;
	layer_objs_dark_says = late ? DARK_FLAME_LATE : !four && !profile.dark_taught ? DARK_FLAME_FIRST : DARK_FLAME_AGAIN;
	if (emu_debug_on()) fprintf(stderr, "dark: %s flame of darkness with %s, list 7 %d\n", four ? "BN4's" : "BN5's", chip, layer_objs_dark_flame);
	if (four || late) return;
	/* (what DarkPlus does, by its record's power: BN5's +50 to the next
	 * attack chip; DarkInvs, BN5's where its ROM is read: its 600 frames
	 * under the darkness, unseen) */
	layer_objs_dark_does = dark_bn5_does(D.dark_kind == DARK_PLUS_KIND ? ci.power : 0, D.dark_kind == DARK_INVS_KIND);
}

/* ... and taken: the run holds it (its flag, from the flame's Yes), and
 * the chip in one of its own codes goes to the Pack (dark_pack: a BN6 flame's words
 * say where, and how it goes in the folder); one held already was taken
 * before a CONTINUE on its layer */
void dark_flame_watch(void) {
	if (D.dark_given || D.dark_kind < 0 || layer_objs_dark_flame < 0 || !flag_get(LAYER_DARK_TAKEN_FLAG)) return;
	D.dark_given = true;
	if (dark_count(D.dark_kind)) return;
	dark_give(D.dark_kind);
	D.dark_pack_due = true;
	if (layer_objs_dark6) profile.dark6_taught |= DARK6_FLAME_TAUGHT;
	else if (D.dark_kind < DARK_KINDS) profile.dark_taught = 1;
	profile_save();
}

/* A battle a DarkChip's dark power ran in, either net's chip: one
 * HPMemory of max HP, for the rest of the run (the owner's price,
 * docs/game/meta/), from the base the game counts HPMemory into, so the
 * NaviCust's next RUN keeps it; MegaMan says so, the whole of it the first
 * time in a session (dark_price_told), and after a profile's first such
 * battle of BN6's own (`bn6`) what BN6's darkness took besides: the
 * BugFrags it burnt, the bug gone with the battle. A DarkChip given up for
 * a Chaos Unison is none used: no price (BN5's rule). */
void dark_price(bool bn6) {
	int base = emu_read16(BN6_NAVI_BASE_MAX_HP), max = emu_read16(BN6_NAVI_MAX_HP), hp = emu_read16(BN6_NAVI_HP), v[3];
	dark_price_hp(base, max, hp, v);
	uint16_t w[3] = { (uint16_t)v[0], (uint16_t)v[1], (uint16_t)v[2] };
	emu_write(BN6_NAVI_BASE_MAX_HP, &w[0], 2);
	emu_write(BN6_NAVI_HP, &w[2], 2);
	emu_write(BN6_NAVI_MAX_HP, &w[1], 2);
	if (emu_debug_on()) fprintf(stderr, "dark: a DarkChip used: max HP %d -> %d (base %d -> %d), HP %d\n", max, v[1], base, v[0], v[2]);
	int kind = bn6 && !(profile.dark6_taught & DARK6_PRICE_TAUGHT) ? DARK_PRICE_BN6 : !dark_price_told ? DARK_PRICE_FIRST : DARK_PRICE_MORE;
	if (kind == DARK_PRICE_BN6) {
		profile.dark6_taught |= DARK6_PRICE_TAUGHT;
		profile_save();
	}
	snprintf(D.dark_words, sizeof D.dark_words, "%s", dark_price_words(kind, base - v[0]));
	dark_price_told = true;
	achievement_earn(AC_DARK);
}

/* After a battle (docs/game/meta/darkchips.md): where a DarkChip's dark power
 * ran, either net's (darkbn6.c's hook on every chip MegaMan runs: BN6's
 * where a BugFrag was paid, BN5's by its rule; one given up for a Chaos
 * Unison never runs there), its price, once a battle; else, where one of
 * BN6's ran as its base chip for want of a BugFrag, MegaMan says so, once
 * a session (a Sword's 80 where the card had read DrkSword's 400 from the
 * battle's start, or since its last BugFrag). */
static bool dark_base_told;
void dark_after_battle(void) {
	if (D.in_battle) return;
	unsigned ran = darkbn6_ran_take(), base = darkbn6_base_take();
	if (ran) { dark_price((ran & DARK_RAN_BN6) != 0); return; }
	if (!base || dark_base_told) return;
	int d = 0;
	while (d < DARK_BN6_COUNT - 1 && !(base >> d & 1)) ++d;
	ChipInfo dc, bc;
	chip_info(DARK_BN6_FIRST + d, &dc);
	chip_info(darkbn6_base(DARK_BN6_FIRST + d), &bc);
	dark_base_words(D.dark_words, sizeof D.dark_words, dc.name, bc.name);
	dark_base_told = true;
}

/* The chips of the run's DarkChips (docs/game/meta/darkchips.md): one a flame
 * gave, a dev run's, or one a run held from before its kind played in
 * BN6's battles, given to the Pack where neither it nor the folder holds
 * it; once on the map, with no chat open. A kind that sits out of BN6's
 * battles (DarkPlus; BN5's own without its mood) waits. */
void dark_pack(void) {
	if (!D.dark_pack_due || talk_busy() || emu_read8(BN6_CHATBOX) || cinema_busy()) return;
	D.dark_pack_due = false;
	for (int k = 0; k < DARK_TOTAL; ++k) {
		int id = dark_chip_id(k);
		if (!id || !dark_kind_plays(k) || !dark_count(k) || chip_copies(id) != 0) continue;
		uint32_t out[2];
		game_call_ret(BN6_GIVE_CHIPS, (uint32_t)id, (uint32_t)dark_flame_code(k), 1, out);
		if (emu_debug_on()) fprintf(stderr, "dark: DarkChip %d (kind %d) to the Pack\n", id, k);
	}
}

/* DarkChips in a state's words (director_describe; tests/scenarios'
 * extras_dark): the layer's flame (`flame` none, burning or taken; its
 * chip and whose it is, `flamechip` NAME, `flamenet` bn6 or bn5), the
 * kinds the run holds and their chips in the Pack and folder (`darkchips`,
 * `darkpack`), the max HP the game counts HPMemory into, which a
 * DarkChip's price lowers (`basehp`), and what the profile has been
 * taught of them (`darktaught` none, or flame, price, bn5 joined by +) */
void dark_describe(FILE *f) {
	bool stands = layer_objs_dark_flame >= 0 && D.dark_kind >= 0;
	fprintf(f, "flame %s\n", !stands ? "none" : flag_get(LAYER_DARK_TAKEN_FLAG) ? "taken" : "burning");
	bool four = D.dark_kind >= DARK_KINDS && D.dark_kind < DARK_LATE_FIRST;
	if (stands) fprintf(f, "flamechip %s\nflamenet %s\n", layer_objs_dark_chip, four ? "bn4" : layer_objs_dark6 ? "bn6" : "bn5");
	int kinds = 0, chips = 0;
	for (int k = 0; k < DARK_TOTAL; ++k) {
		int id = dark_chip_id(k), held = dark_count(k) && id ? chip_copies(id) : 0;
		kinds += dark_count(k) != 0;
		chips += held > 0 ? held : 0;
	}
	char taught[24];
	snprintf(taught, sizeof taught, "%s%s%s", profile.dark6_taught & DARK6_FLAME_TAUGHT ? "+flame" : "",
		profile.dark6_taught & DARK6_PRICE_TAUGHT ? "+price" : "", profile.dark_taught ? "+bn5" : "");
	fprintf(f, "darkchips %d\ndarkpack %d\nbasehp %d\ndarktaught %s\n", kinds, chips, emu_read16(BN6_NAVI_BASE_MAX_HP), taught[0] ? taught + 1 : "none");
}

/* What MegaMan has said of DarkChips this session, forgotten by a run
 * begun or continued (with the hooks' events, drop_events) */
void dark_forget(void) {
	dark_price_told = false;
	dark_base_told = false;
}
