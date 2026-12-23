/* The vegetables' words (kitchen_words.h). */
#include "kitchen_words.h"

#include "script_kit.h"

int ta_kitchen_cook(TextArchive *t, int told_flag) {
	int thanks = ta_say(t, FACE_PROG, "ALL CHOPPED!\nTHANKS,MEGAMAN!");
	int i = ta_script(t);
	bool first = true;
	ta_if_flag(t, told_flag, thanks);
	ta_pages(t, "NO PATCHES HERE!\nJUST FRESH VEGGIES!|CHOP FAST!\nMORE GRAMS,MORE HP!", FACE_PROG, &first);
	ta_end(t);
	return i;
}

int ta_kitchen_ready(TextArchive *t) { return ta_say(t, FACE_LAN, "Ready... Chop!!"); }

void ta_kitchen_ate(TextArchive *t, HealSpot *meal) {
	ta_script(t);
	*meal = ta_heal_given(t, 1);
	ta_end(t);
	ta_script(t);
	ta_bytes(t, ta_full_hp, sizeof ta_full_hp);
	ta_page(t, FACE_NONE, "MegaMan's HP was fully restored!", true);
	ta_end(t);
	ta_say(t, FACE_MEGAMAN, "Yuck... We can't eat that,Lan!");
	ta_say(t, FACE_MEGAMAN, "I'm full,Lan! Let's save it.");
}
