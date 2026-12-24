/* Options' BN5 music (options.h, options_state.h): a line of the Audio page
 * for the player who has BN5's GBA version beside the three ROMs */
#include "options.h"

#include <stdio.h>

#include "bn5_gba.h"
#include "game.h"
#include "options_state.h"
#include "options_text.h"
#include "platform.h"
#include "settings_line.h"

bool options_bn5_here(void) { return bn5_gba_there(); }
bool options_bn5_gba(void) { return bn5_gba_on(); }

bool options_bn5_keep(bool gba) {
	char path[600];
	if (!bn5_gba_use(gba)) return false;
	snprintf(path, sizeof path, "%s/settings.ini", g_data_dir);
	settings_line_write(path, "bn5_music", gba ? "gba" : "ds", options_bn5_music_note());
	platform_persist();
	return true;
}
