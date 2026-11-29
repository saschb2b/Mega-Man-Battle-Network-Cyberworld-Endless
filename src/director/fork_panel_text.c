/* fork_panel_text.h. The panel speaks as the PET's own screens do: a name
 * on the band, a word in a pill, a fact a line in small capitals, never a
 * sentence (docs/voice/rules.md, the PET's text). What a way holds is its
 * kind, never its contents: no chip, no price, no count
 * (docs/world/level-design/fork-read.md). MegaMan's own words on a way
 * are his reads' (fork_words.c, home_words.c, service_words.c), shown in
 * the NAVIGATOR box. */
#include "fork_panel_text.h"

#include <stdio.h>

#include "fork_panel.h"
#include "net.h"

const char *fork_text_title(void) { return "ROUTE"; }

const char *fork_text_navigator(void) { return "NAVIGATOR"; }

void fork_text_count(char *out, size_t n, int ways) { snprintf(out, n, "%d WAYS", ways); }

const char *fork_text_pill(int kind) {
	static const char *const pills[WAY_KINDS] = { NULL, "DETOUR", "GLITCH", "DARK", "SPECIAL", "SEALED" };
	return kind >= 0 && kind < WAY_KINDS ? pills[kind] : NULL;
}

const char *fork_text_unknown(void) { return "???"; }

int fork_text_calls(char line[][36], int most, unsigned holds, bool dark, bool portal) {
	static const struct { unsigned holds; bool portal; const char *call; } calls[] = {
		{ HOLDS_GUARDIAN, false, "STRONG NAVI SIGNAL" },
		{ HOLDS_SERVER, true, "STRONG VIRUS SIGNAL" },
		{ HOLDS_PROGRAMS, true, "NAVICUST PROGRAMS" },
		{ HOLDS_TRADER, true, "CHIP TRADER" },
		{ HOLDS_BUGTRADER, true, "BUGFRAG TRADER" },
		{ HOLDS_DEALER, false, "NET DEALER" },
	};
	int n = 0;
	if (dark && n < most) snprintf(line[n++], 36, "LIBERATION MISSION");
	for (size_t i = 0; i < sizeof calls / sizeof *calls && n < most; ++i)
		if ((holds & calls[i].holds) && (!portal || calls[i].portal)) snprintf(line[n++], 36, "%s", calls[i].call);
	return n;
}

void fork_text_guardian(char *out, size_t n, const char *name, bool bracket) {
	if (bracket) snprintf(out, n, "3 NAVIS IN A ROW");
	else snprintf(out, n, "GUARDIAN %s", name ? name : "???");
}

const char *fork_text_detour(int line) { return line ? "RICHER DATA" : "TOUGHER VIRUSES"; }

const char *fork_text_glitch(void) { return "KEEPS CHANGING"; }

const char *fork_text_sealed(void) { return "CLEAR THE SECRET AREA"; }
