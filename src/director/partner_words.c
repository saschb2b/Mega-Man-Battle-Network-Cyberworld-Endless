/* What MegaMan sees as the result screen clears. */
#include "director_folder.h"

#include "data.h"
#include "den.h"
#include "partner.h"
#include "talk.h"

void partner_words(void) {
	PartnerRun *p = partner_run();
	if (!p->notice || !partner_current()) return;
	const PartnerTrip *t = &p->family[p->active];
	char name[32], line[144];
	enemy_name(partner_id(p->active, PET_V1), name, sizeof name);
	if (p->notice == PET_HURT)
		snprintf(line, sizeof line, "@M %s! Hang on!|@L Back to the den,buddy. Rest up till we get home!", name);
	else
		snprintf(line, sizeof line, "@M Lan,look at %s!|@L Wow! It's grown to %s!", name, partner_rank(t->form));
	if (talk_start(line, FACE_MEGAMAN)) {
		if (p->notice == PET_GROWN) den_grown();
		p->notice = 0;
	}
}
