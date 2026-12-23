/* The NaviCust vendor (docs/game/navicust.md, 4): programs for BugFrags on
 * BN6's shop screen, and compression at his workbench, a screen of ours
 * (reward_pick.h's PICK_WORKSHOP). He asks which only where he has one to
 * compress. */
#include "scripts.h"

#include <stdio.h>

#include "layer_objs.h"
#include "script_kit.h"
#include "shop.h"

/* His choice, `ask` over it: in the box a page before it opened
 * (`after`), or its own */
static int choice(TextArchive *t, const char *ask, bool after, const int to[2], int leave) {
	static const char *const labels[2] = { "Programs", "Compression" };
	int i = ta_script(t);
	ta_mugshot(t, FACE_TECH);
	if (after) ta_clear(t);
	else ta_open(t);
	ta_text(t, ask);
	ta_options(t, labels, 2);
	ta_choose(t, to, 2, leave);
	return i;
}

int ta_vendor(TextArchive *t, char names[][16], int n) {
	char used[140] = "", hello[300];
	if (n == 1) snprintf(used, sizeof used, "|I hear you've used %s before!|So I brought it along!", names[0]);
	else if (n == 2) snprintf(used, sizeof used, "|I hear you've used %s and %s!|So I brought them along!", names[0], names[1]);
	snprintf(hello, sizeof hello, "NaviCust programs,for BugFrags!|Fresh from my workbench!%s", used);
	int gone = ta_say(t, FACE_TECH, "Sold out!|Everything I brought is yours!");
	int list = ta_script(t);
	ta_shop_stocked(t, SHOP_PROGRAMS, gone);
	ta_shop_open(t, SHOP_PROGRAMS);
	ta_end(t);
	int bench = ta_script(t);
	ta_workshop(t);
	const int to[2] = { list, bench };
	int leave = ta_closing(t);
	int both = choice(t, "I compress them,too!\n", true, to, leave), again = choice(t, "What'll it be?\n", false, to, leave);
	int later = ta_script(t);
	bool first = true;
	ta_if_flag(t, LAYER_WORKSHOP_FLAG, again);
	ta_shop_stocked(t, SHOP_PROGRAMS, gone);
	ta_pages(t, "More programs? Take a look!", FACE_TECH, &first);
	ta_shop_open(t, SHOP_PROGRAMS);
	ta_end(t);
	int i = ta_script(t);
	ta_if_flag(t, LAYER_VENDOR_TOLD_FLAG, later);
	first = true;
	ta_pages(t, hello, FACE_TECH, &first);
	ta_flag_set(t, LAYER_VENDOR_TOLD_FLAG);
	ta_if_flag(t, LAYER_WORKSHOP_FLAG, both);
	ta_shop_open(t, SHOP_PROGRAMS);
	ta_end(t);
	return i;
}
