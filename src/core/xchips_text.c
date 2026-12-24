/* Chip descriptions and partner status for the PET (xchips_text.h). */
#include "xchips_text.h"

#include <stdio.h>

#include "xchips_partner.h"
#include "xchips_registry.h"

/* Descriptions for Red Sun cards with an empty text box. */
const char *const *xchips_text_card(int id) {
	static const char *const lines[5][3] = {
		{ "Fire the", "Cannon", "for 8 sec" },
		{ "Swing the", "LongSwrd", "for 8 sec" },
		{ "Charge 2s", "then fire", "12 shots" },
		{ "Turn all", "panels to", "grass!" },
		{ "Speed 5", "Charge 5", "HP drains" },
	};
	if (id == XREG4_FIRE_PLUS) return lines[3];
	if (id == XREG4_BLAK_WEAP) return lines[4];
	return lines[id == XREG4_CANN_MODE ? 0 : id == XREG4_SWRD_MODE ? 1 : 2];
}

void xchips_text_name(int game, int chip, char *out, size_t n) { snprintf(out, n, "BN%d-%d", game, chip); }

const char *const xchips_text_desc[3] = { "Unusable", "on this", "system" };

/* BN6's own DarkChips (286-290, BN5's names) where BN5's ROM is not read: BN6 keeps no description for them (its archive's
 * entries are three empty lines), so ours, nine letters a line as BN6's are (docs/game/meta/bn6-darkchips.md: each power takes
 * a BugFrag, and without one the chip is its base chip). With BN5's ROM read, BN5's own descriptions are shown instead (chips.c). */
static const char *const bn6_dark_desc[5][3] = {
	{ "Sword 400", "with a", "BugFrag" },     /* DrkSword, 286 */
	{ "200 with", "BugFrag,", "paralyses" },  /* DarkThnd, 287 */
	{ "1000 HP", "back with", "BugFrag" },    /* DrkRecov, 288 */
	{ "Unhit for", "8 seconds", "BugFrag" },  /* DarkInvs, 289 */
	{ "Makes a", "puff and", "nothing" },     /* DarkPlus, 290 */
};

const char *const *xchips_text_bn6_dark(int bn6) { return bn6 >= 286 && bn6 <= 290 ? bn6_dark_desc[bn6 - 286] : NULL; }

const char *partner_rank(int form) {
	static const char *const names[] = { "V1", "V2", "V3", "SP", "Rare", "Rare2" };
	return form >= 0 && form < PARTNER_FORMS ? names[form] : "";
}

/* (as BN6's own cards say it: LongSwrd "Range 2") */
const char *xchips_text_reach(int reach) { return reach == PET_ANY ? "Finds foe" : reach == PET_NEAR ? "Range 2" : "Hits row"; }

/* a WindBox's, which strikes nobody */
static const char *wind(int form) { return partner_pulls(form) ? "Pulls" : "Blows"; }

/* The native Folder and Pack cards have three rows of nine cells. */
void xchips_text_partner(char lines[3][16], int chip, int hp, int max) {
	int form = partner_form(chip);
	PartnerBlow b = partner_blow(partner_ai(chip), form);
	snprintf(lines[0], 16, "%s Pet", partner_rank(form));
	if (!hp) snprintf(lines[1], 16, "Resting");
	else if (b.power) snprintf(lines[1], 16, "%s", xchips_text_reach(b.reach));
	else snprintf(lines[1], 16, "%s %ds", wind(form), partner_wind(form));
	if ((unsigned)max > 999 || (unsigned)hp > 999) snprintf(lines[2], 16, "HP %d", hp);
	else snprintf(lines[2], 16, "HP%s%d/%d", max < 100 ? " " : "", hp, max);
}

void xchips_text_call(char *out, size_t n, int ai, int form) {
	PartnerBlow b = partner_blow(ai, form);
	if (b.power) snprintf(out, n, "Power %d   %s", b.power, xchips_text_reach(b.reach));
	else snprintf(out, n, "%s %d sec.", wind(form), partner_wind(form));
}
