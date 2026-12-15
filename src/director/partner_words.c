/* What MegaMan sees as the result screen clears. */
#include "director_folder.h"

#include "data.h"
#include "partner.h"
#include "talk.h"

void partner_words(void) {
	PartnerRun *p = partner_run();
	if (!p->notice || !partner_current()) return;
	if (p->notice != PET_HURT) { p->notice = 0; return; }
	char name[32], line[144];
	enemy_name(partner_id(p->active, PET_V1), name, sizeof name);
	snprintf(line, sizeof line, "@M %s! Hang on!|@L Back to the den,buddy. Rest up till we get home!", name);
	if (talk_start(line, FACE_MEGAMAN)) p->notice = 0;
}
