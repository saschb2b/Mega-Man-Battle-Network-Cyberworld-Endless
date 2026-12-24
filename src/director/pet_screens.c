/* pet_screens.h. The colours screen (Colours) shows nothing on a second
 * screen: the second screen keeps what it shows under the PET. */
#include "pet_screens.h"

#include "bn5_gba.h"
#include "bn6.h"
#include "director_folder.h"
#include "effects_ds.h"
#include "emu.h"
#include "flags.h"
#include "jukebox.h"
#include "keynote_mail.h"
#include "library.h"
#include "looks_screen.h"
#include "music_ds.h"
#include "pet.h"
#include "pet_forms.h"
#include "pet_menu.h"
#include "pet_options.h"
#include "run_music.h"
#include "shop.h"

const char *pet_screens_update(bool visiting) {
	pet_forms_update();
	return keynote_mail_frame(visiting);
}

bool pet_screens_holds(void) {
	bool forms = pet_forms_holds(), looks = looks_screen_update();
	return forms || looks;
}

bool pet_screens_second(void) { return pet_forms_shown(); }

void pet_screens_draw(void) {
	pet_forms_draw();
	looks_screen_draw();
}

void pet_screens_leave(void) {
	pet_forms_leave();
	looks_screen_shut();
}

void pet_describe(FILE *f) {
	int mails = (int)emu_read32(BN6_MAIL_COUNT), unread = 0;
	mails = mails < 0 || mails > BN6_MAIL_MAX ? 0 : mails;
	for (int i = 0; i < mails; ++i) unread += flag_get(BN6_FLAG_MAIL_NEW + emu_read8(BN6_MAIL_LIST + (uint32_t)i));
	folder_describe(f);
	uint32_t items = emu_read32(BN6_TOOLKIT + BN6_TOOLKIT_KEY_ITEMS);
	if (items >= BN6_EWRAM && items < BN6_EWRAM_END) {
		fprintf(f, "subchips minienrg %d fullenrg %d sneakrun %d untrap %d\n", emu_read8(items + SUB_MINI_ENERGY),
			emu_read8(items + SUB_FULL_ENERGY), emu_read8(items + SUB_SNEAK_RUN), emu_read8(items + SUB_UNTRAP));
		fprintf(f, "halfenrg %d\n", emu_read8(items + SUB_HALF_ENERGY));
	}
	fprintf(f, "mail %d unread %d\n", mails, unread);
	jukebox_describe(f);
	run_music_describe(f);
	music_ds_describe(f);
	bn5_gba_describe(f);
	effects_ds_describe(f);
	library_describe(f);
	pet_menu_describe(f);
	pet_options_describe(f);
	pet_forms_describe(f);
	looks_screen_describe(f);
}
