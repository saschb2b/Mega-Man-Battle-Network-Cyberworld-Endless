/* A visit to Lan's HP. Read the same facts the talkers use, before
 * their scripts and appearance flags are installed. */
#include "director_home.h"

#include "archive.h"
#include "bn6_fields.h"
#include "btlr_card.h"
#include "director.h"
#include "director_state.h"
#include "lab_keeper.h"
#include "lanhp.h"
#include "save.h"

bool home_hp_install(int acts) {
	HpVisit visit = { acts, save_slot_weekly() ? -1 : archive_pack(), lab_there(), card_held(), card_families() };
	return lanhp_install(&visit, D.group, D.number);
}

int director_hp_height(int x, int y) { return hp_height(x, y); }

const char *home_hp_label(void) {
	switch (hp_at(bn6_player_x(), bn6_player_y())) {
	case HP_LAWN: return card_held() && bn6_player_x() > 0 ? "To Virus Den" : "Lan's HP";
	case HP_MAIL: return "Requests";
	case HP_FILES: return "Chip Archive";
	case HP_BRIDGE: case HP_TERRACE: return "Sky Garden";
	case HP_LAB: return "Battle Lab";
	case HP_RING: return "VirusBattler";
	case HP_ONLINE: return "Online Gate";
	case HP_ROUTE: return "Next Layer";
	default: return "Lan's HP";
	}
}
