/* What MegaMan sees as the result screen clears. */
#include "director_folder.h"

#include "data.h"
#include "partner.h"
#include "talk.h"

/* whether nothing is left to do for one of its next forms but to go home */
static bool ready(int ai) {
	for (int form = PET_V2; form < PARTNER_FORMS; ++form)
		if (partner_ready(ai, form)) return true;
	return false;
}

void partner_words(void) {
	PartnerRun *p = partner_run();
	if (!p->notice || !partner_current()) return;
	int told = p->notice & PET_HURT ? PET_HURT : p->notice & PET_PROUD;
	if (!told) { p->notice = 0; return; }
	char name[32], line[144];
	enemy_name(partner_id(p->active, PET_V1), name, sizeof name);
	if (told == PET_HURT) snprintf(line, sizeof line, "@M %s! Hang on!|@L Back to the den,buddy. Rest up till we get home!", name);
	else if (ready(p->active)) snprintf(line, sizeof line, "@M Lan,did you see %s!?|@L Yeah! It's ready to grow!!", name);
	else snprintf(line, sizeof line, "@M Lan,did you see %s!?|@L Way to go,buddy! You're getting tough!", name);
	if (talk_start(line, FACE_MEGAMAN)) p->notice &= (uint8_t)~told;
}
