/* title_version.h. Drawing changes nothing. */
#include "title_version.h"

#include <stdio.h>
#include <string.h>

#include "channel.h"
#include "gfx.h"
#include "minifont.h"
#include "options_news.h"
#include "platform.h"
#include "save.h"
#include "update.h"
#include "update_text.h"
#include "version.h"   /* CW_VERSION, from the build (Makefile) */

#define LINE_Y 138   /* the line's top in the picture: over the copyright */

void title_version_tick(bool menu) {
	update_tick();
	if (menu) news_box_offer();
}

/* The build, for a report (v0.5.0 beta, v0.5.0+12 a dozen commits on; 0.1
 * to 0.4 were alphas; a nightly's v0.25.0+37 nightly, channel.h) */
static const char *version_words(char *v, size_t n) {
	const char *cw = CW_VERSION;
	if (!strncmp(cw, "dev", 3) || !strncmp(cw, "0.0.1+git", 9)) snprintf(v, n, "dev");
	else {
		const char *g = strstr(cw, ".g");
		snprintf(v, n, "v%.*s%s", g ? (int)(g - cw) : (int)strlen(cw), cw, CHANNEL_NIGHTLY ? " nightly" : !strncmp(cw, "0.", 2) ? " beta" : "");
	}
	return v;
}

bool title_version_note(char *s, size_t n) {
	if (update_installed()[0]) snprintf(s, n, "%s v%s", update_word(UW_UPDATED), update_installed());
	else if (update_missed()[0]) snprintf(s, n, "v%s %s", update_missed(), update_word(UW_MISSED));
	else return false;
	return true;
}

void title_version_draw(int x0, int y0, int saved_depth, bool menu) {
	char v[40];
	minifont_draw(x0 + 4, y0 + LINE_Y, version_words(v, sizeof v), rgba(150, 160, 190, 255), 1);
	/* (a newer version found, beside it, in the PET's green, until the menu's
	 * rows come over it: then the hints' SELECT: Update says where, title_menu.c) */
	if (update_version()[0] && !menu) {
		int at = x0 + 4 + minifont_width(v, 1) + 6;
		snprintf(v, sizeof v, "%s v%s", update_word(UW_NEW), update_version());
		minifont_draw(at, y0 + LINE_Y, v, rgba(120, 230, 140, 255), 1);
	}
	/* (with a saved run too: CONTINUE's word is where that run stands, this
	 * the record; hiding it there left a playtester's Layer 7 unsaid,
	 * session 76) */
	int depth = profile.best_depth > saved_depth ? profile.best_depth : saved_depth;
	if (depth > 0) {
		snprintf(v, sizeof v, "Best: Layer %d", depth);
		minifont_draw(x0 + CORE_W - 4 - minifont_width(v, 1), y0 + LINE_Y, v, rgba(255, 230, 90, 255), 1);
	}
}
