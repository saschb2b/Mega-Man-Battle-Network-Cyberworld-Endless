/* Lan's nap and his waking, a beat a line, as any scene of the base camp's
 * (camp.h): he falls asleep where he stands, more or less, and between the
 * two is Dream Land (dream_land.h). Both are in his room, in the hour's
 * light, and begin and end in BN6's own. */
#include "camp_stage.h"

#include <stddef.h>

#include "camp.h"
#include "camp_places.h"
#include "camp_words.h"

/* Nobody rings: his PET is on by itself. */
static const CampBeat nap[] = {
	{ CB_LULL, 256, 330 },
	{ CB_LAN, LAN_TO_BED }, { CB_PAN, BED_X, BED_Y, 60 }, { CB_WAIT, LAN_JUMP },
	{ CB_SHAKE, 10, 1 }, { CB_LAN, LAN_NODS }, { CB_OWN, 0, 150 }, { CB_WAIT, 120 },
	{ CB_LAN, LAN_ASLEEP }, { CB_WAIT, 60 },
	{ CB_FADE, 110 }, { CB_WAIT, 40 },
	{ CB_RING, PET_ON }, { CB_WAIT, 50 },
	{ CB_DARK, 60 },
	{ CB_END },
};

/* What he wakes from he still has a word of */
static const CampBeat dreams[] = {
	{ CB_ROOM, CAMP_NOW },
	{ CB_HOME },
	{ CB_SHOT, SHOT_DREAMS },
	{ CB_SONG, CAMP_LULLABY },
	{ CB_LIGHT, 50 },
	{ CB_DREAMS },
	{ CB_WAKES },
	{ CB_FADE, 50 }, { CB_DARK, 50 },
	{ CB_SHOT, SHOT_NONE },
	{ CB_SONG, CAMP_HUSH },
	{ CB_PAN, BED_X, BED_Y, 0 }, { CB_OWN, 0 }, { CB_DAWN, CAMP_NOW }, { CB_RING, PET_ON },
	{ CB_WAIT, 20 },
	{ CB_LIGHT, 40 }, { CB_WAIT, 50 },
	{ CB_SAY, SAY_MUMBLES }, { CB_WAIT, 14 },
	{ CB_SHAKE, 12, 2 }, { CB_LAN, LAN_UP }, { CB_OWN, 256, 60 }, { CB_SONG, SONG_HOME },
	{ CB_SAY, SAY_IM_UP }, { CB_WAIT, 10 },
	{ CB_LAN, LAN_JUMPS }, { CB_RING, PET_DARK }, { CB_WAIT, LAN_JUMP + 4 },
	{ CB_LAN, LAN_LISTENS }, { CB_WAIT, 34 },
	{ CB_SAY, SAY_TOLD_BY },
	{ CB_LAN, LAN_HERE }, { CB_PAN, CAMP_BESIDE_X, CAMP_BESIDE_Y, 40 }, { CB_WAIT, 40 },
	{ CB_END },
};

const CampBeat *camp_nap_beats(int scene) { return scene == CAMP_NAP ? nap : scene == CAMP_DREAMS ? dreams : NULL; }
