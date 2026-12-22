/* Mick, his Navi and the ones who hide. He whispers, and he is worse at it
 * than he thinks. */
#include "duty_mick_draw.h"

#include <stddef.h>

const char *mick_line(const MickRoom *m) {
	static const char *const call[MICK_WAYS] = {
		[WAY_ASLEEP] = "Zzz...", [WAY_GONE] = "Are they gone yet?", [WAY_MORE] = "Hee hee!", [WAY_GUIDE] = "On your left... nobody!"
	};
	switch (m->say) {
	case SAY_EEK: return "EEK!";
	case SAY_FOUND: return "Found me! One more!";
	case SAY_CALL: return m->who < 0 ? NULL : call[m->shy[m->who].way];
	case SAY_SAFE: return "...Hi.";
	case SAY_ROAR: return "GRAAAH!";
	case SAY_LAUGH: return "Heh heh!";
	case SAY_NOT_AT: return "Not AT them!";
	case SAY_HOLD: return "Hold still...";
	case SAY_SLOWLY: return "Slowly!";
	case SAY_LOW: return "The light's going!";
	default: return NULL;
	}
}
