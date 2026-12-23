/* A visit to Lan's HP. Read the same facts the talkers use, before
 * their scripts and appearance flags are installed. */
#include "director_home.h"

#include <stdlib.h>
#include "archive.h"
#include "bn6_fields.h"
#include "cafe_wash.h"
#include "den_habitat.h"
#include "director.h"
#include "director_state.h"
#include "lab_keeper.h"
#include "lanhp.h"
#include "npc.h"
#include "partner.h"
#include "save.h"

bool home_hp_install(int acts) {
	HpVisit visit = { acts, save_slot_weekly() ? -1 : archive_pack(), lab_there(), partner_card(), profile.btlr_data, friend_known(FRIEND_ROLL), friends_day(),
		D.other_comes || other_at_the_gate() };
	return lanhp_install(&visit, D.group, D.number) && friends_furnish();
}

int director_hp_height(int x, int y) { return hp_height(x, y); }

static const char *wash_label(int x, int y) {
	if (y >= WASH_EXIT_Y - 20 && abs(x - WASH_START_X) <= 16) return "To NetCafe";
	if (y <= WASH_FIXTURE_Y + 40 && abs(x - WASH_LEFT_X) <= 16) return "Cache Flush";
	if (y <= WASH_FIXTURE_Y + 40 && abs(x - WASH_RIGHT_X) <= 16) return "Hand Dryer";
	return "Washroom";
}

const char *home_hp_label(void) {
	int x = bn6_player_x(), y = bn6_player_y();
	if (home_in_washroom()) return wash_label(x, y);
	if (home_in_cafe()) {
		if (abs(x - CAFE_DOOR_X) <= 16 && y <= CAFE_DOOR_Y + 36) return "To Washroom";
		const char *shelf = cafe_books_label(x, y);
		if (shelf) return shelf;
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
	case HP_LAWN: return partner_card() && x > 0 ? "To Virus Den" : "Lan's HP";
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
