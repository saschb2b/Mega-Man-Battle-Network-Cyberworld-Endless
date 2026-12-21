/* A visit to Lan's HP. Read the same facts the talkers use, before
 * their scripts and appearance flags are installed. */
#include "director_home.h"

#include "archive.h"
#include "bn6_fields.h"
#include "btlr_card.h"
#include "den_habitat.h"
#include "director.h"
#include "director_state.h"
#include "lab_keeper.h"
#include "lanhp.h"
#include "npc.h"
#include "save.h"

bool home_hp_install(int acts) {
	HpVisit visit = { acts, save_slot_weekly() ? -1 : archive_pack(), lab_there(), card_held(), profile.btlr_data, friend_known(FRIEND_ROLL), friends_day() };
	return lanhp_install(&visit, D.group, D.number) && friends_furnish();
}

int director_hp_height(int x, int y) { return hp_height(x, y); }

const char *home_hp_label(void) {
	int x = bn6_player_x(), y = bn6_player_y();
	if (home_in_cafe()) {
		int dx, dy;
		npc_probe(emu_read8(BN6_PLAYER_FACING), &dx, &dy);
		return hp_cafe_pad(x + 2 * dx, y + 2 * dy, true) ? "To Lan's HP" : "NetCafe";
	}
	if (home_in_den()) {
		/* Read the exit on approach, never over the arrival. */
		int dx, dy;
		npc_probe(emu_read8(BN6_PLAYER_FACING), &dx, &dy);
		return hp_den_pad(x + 2 * dx, y + 2 * dy, true) ? "To Lan's HP" : den_land_name(den_land(x + y, (y - x) / 2));
	}
	switch (hp_at(x, y)) {
	case HP_CAFE: return "To NetCafe";
	case HP_LAWN: return card_held() && x > 0 ? "To Virus Den" : "Lan's HP";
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
