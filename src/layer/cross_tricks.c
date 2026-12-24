/* Which Cross has a trick for an area's game (cross_tricks.h). */
#include "cross_tricks.h"

#include <stddef.h>

#include "net.h"
#include "run.h"

/* (the navi as powers.c numbers them, 1-10) */
static const struct { int navi; const char *name; } tricks[GAME_KINDS + 1][2] = {
	[GAME_LOOKOUTS] = { { 4, "EraseCross" }, { 10, "DustCross" } },
	[GAME_KITCHEN] = { { 3, "SlashCross" }, { 7, "TomahawkCross" } },
	[GAME_FIRESTORM] = { { 1, "HeatCross" }, { 6, "SpoutCross" } },
	[GAME_BLACKOUT] = { { 2, "ElecCross" }, { 8, "TenguCross" } },
	[TRICK_TRAIN] = { { 5, "ChargeCross" } },
};

const char *cross_trick(int game) {
	if (game <= GAME_NONE || game > TRICK_TRAIN) return NULL;
	/* (as they are now, the last guardian's among them: the snapshot a
	 * layer is planned from, layer_crosses, has it from the next one on) */
	unsigned held = run.form == RUN_FORM_CROSS ? (unsigned)run.cross_held << 1 : layer_crosses(run.depth);
	for (int i = 0; i < 2; ++i)
		if (tricks[game][i].name && held >> tricks[game][i].navi & 1) return tricks[game][i].name;
	return NULL;
}
