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

#define LINE_Y 139   /* quiet metadata strip over the copyright */
#define MARGIN_X 6
#define SHADOW rgba(4, 8, 18, 220)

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

static void draw_shadowed(int x, int y, const char *s, SDL_Color c) {
	minifont_draw(x + 1, y + 1, s, SHADOW, 1);
	minifont_draw(x, y, s, c, 1);
}

void title_version_draw(int x0, int y0, int saved_depth, bool menu) {
	(void)menu;
	char v[40];
	draw_shadowed(x0 + MARGIN_X, y0 + LINE_Y, version_words(v, sizeof v), rgba(155, 170, 200, 255));
	int depth = profile.best_depth > saved_depth ? profile.best_depth : saved_depth;
	if (depth > 0) {
		snprintf(v, sizeof v, "Best: Layer %d", depth);
		draw_shadowed(x0 + CORE_W - MARGIN_X - minifont_width(v, 1), y0 + LINE_Y, v, rgba(255, 230, 100, 255));
	}
}
