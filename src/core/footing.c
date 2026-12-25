/* footing.h: BN6's fields as its engine has them, BN5's for its records. */
#include "footing.h"

#include "bn5.h"
#include "bn5_team_protoman.h"
#include "bn6.h"
#include "bn6_panels.h"
#include "visitor_families.h"

/* BN5's WuNote (its AI 26): bushes on MegaMan's front column, up to twenty
 * seconds each. No other family of the three games leaves a trap on his side
 * (docs/game/progression/encounter-groups.md, MegaMan's panel) */
#define FAMILY_WUNOTE 52

bool footing_sound(int type) {
	return type == BN6_PANEL_PLAIN || type == BN6_PANEL_CRACKED || type == BN6_PANEL_HOLY || type == BN6_PANEL_GRASS || type == BN6_PANEL_ICE;
}

/* The panel's type by BN6's numbers. BN5's are the same up to ice but for its magnet panel;
 * past it only its holy panel is one of BN6's */
static int type_at(const Encounter *e, int col, int row) {
	int type = visitor_panel(e, col, row);
	if (!e->xrecord) return type;
	return type == BN5_PANEL_HOLY ? BN6_PANEL_HOLY : type == BN5_PANEL_MAGNET || type > BN6_PANEL_ICE ? -1 : type;
}

bool footing_sound_at(const Encounter *e, int panel) { return footing_sound(type_at(e, (panel & 15) - 1, (panel >> 4) - 1)); }

static bool carries(int type) { return type == BN6_PANEL_ICE || (type >= BN6_PANEL_CONVEYOR && type <= BN6_PANEL_CONVEYOR_END); }

bool footing_traps(const Encounter *e) {
	bool lays = false;
	for (int i = 0; i < e->nfoes; ++i) lays |= e->foes[i].kind == FOE_VIRUS && e->foes[i].family == FAMILY_WUNOTE;
	for (int k = 0; lays && k < 9; ++k)
		if (carries(type_at(e, k % 3, k / 3))) return true;
	return false;
}
