/* How a partner responds to a visit. */
#include "den.h"

const char *den_reaction(int ai, int visits) {
	if (ai == 1) {
		static const char *const met[] = {
			"It hides under its hat.|One eye peeks out...",
			"Tap,tap...|It taps your hand back!",
			"It tips its hat.|There's room for two!"
		};
		return met[(visits + 2) % 3];
	}
	if (ai == 23) {
		static const char *const gun[] = {
			"It turns to follow you.|Left... Right... Left!",
			"Click,click,click!|It keeps time with you.",
			"It leans against you.|Its barrel feels warm."
		};
		return gun[(visits + 2) % 3];
	}
	static const char *const more[] = {
		"A race to the edge!|You almost had it!",
		"It curls up beside you.|Just a little longer...",
		"It nudges your hand.|One more round?",
		"It scampers over to you.|It knows your step!"
	};
	return more[(ai + visits) % 4];
}
