/* What the lost Navis say into the phone while Tab packs, what they say to
 * each thing, and on the way up (docs/game/friend-duties/rescue-pack.md).
 * One line each, forty letters at most. */
#include "duty_tab.h"

static const char *const names[THINGS] = {
	[THING_LAMP] = "LAMP", [THING_UMBRELLA] = "UMBRELLA", [THING_CAKE] = "CAKE", [THING_BLANKET] = "BLANKET", [THING_TEA] = "TEA",
	[THING_ROPE] = "ROPE", [THING_BEAR] = "TEDDY", [THING_RADIO] = "RADIO", [THING_YARN] = "YARN", [THING_COMIC] = "COMIC",
	[THING_STOOL] = "CHAIR", [THING_GIFT] = "PRESENT"
};
const char *tab_name(int thing) { return names[thing]; }

const char *tab_hello(int navi, int n) {
	static const char *const say[LOST_COUNT][2] = {
		[LOST_CIRCLES] = { "I know this sign. I put it up!", "...Twice." },
		[LOST_WHISPERS] = { "Shhh...! My operator's asleep.", "...He snores. It's nice." },
		[LOST_LATE] = { "The box comes with me!", "It's a birthday present. It's late." },
		[LOST_MAP] = { "There's a dragon on this map!", "...The kid can't draw stairs." },
		[LOST_THERE_YET] = { "Are we there yet?", "...I haven't even stood up." },
		[LOST_SITTER] = { "I'll just sit here a minute.", "...Or two." },
		[LOST_CAMERA] = { "Say cheese! ...Oh. It's only me.", "At least my flash still works!" },
		[LOST_ONE_MORE] = { "Ooh,what's that shiny thing?", "Just one more. Then I'll go home." },
		[LOST_BROTHERS] = { "My brother's here,too!", "...He's asleep on my foot." },
		[LOST_SINGER] = { "La la... I sing when it's dark.", "...It's very dark." },
		[LOST_HEEL] = { "I don't need ANYTHING!", "...You still there?" },
		[LOST_GUIDE] = { "Welcome to... where are we?", "One thing at a time,please!" }
	};
	return say[navi][n % 2];
}

const char *tab_afraid(const TabDeal *d, int place, int n) {
	static const char *const say[PLACE_KINDS + 1][2] = {
		[PLACE_DARK] = { "I'm not afraid. ...Is it dark up there?", "Something blinked at me." },
		[PLACE_WIND] = { "It's just a breeze. ...My hat's gone.", "Hold on to your- ...Never mind." },
		[PLACE_STAIRS] = { "How many steps? ...Don't tell me.", "My legs say no." },
		[PLACE_GAP] = { "I could jump that. ...Last year.", "Who took the floor?" },
		[PLACE_COLD] = { "My teeth aren't ch-chattering.", "Is that snow? ...In the Net?" },
		[PLACE_DRAGON] = { "What do dragons eat?", "What do dragons eat?" }
	};
	if (place == PLACES) return "La la... *cough* ...my throat.";
	return say[d->place[place]][n % 2];
}

const char *tab_answer(const TabDeal *d, int thing, int place, int n) {
	(void)n;
	static const char *const say[THINGS][PLACE_KINDS] = {
		[THING_LAMP] = { [PLACE_DARK] = "Ooh! Light!", [PLACE_COLD] = "...It's warm,too!" },
		[THING_UMBRELLA] = { [PLACE_WIND] = "Ooh! Blow all you want!", [PLACE_GAP] = "...Could I fly with that?" },
		[THING_CAKE] = { [PLACE_STAIRS] = "CAKE!? I'll RUN up there!" },
		[THING_BLANKET] = { [PLACE_COLD] = "Ooh... It's so fluffy...", [PLACE_WIND] = "Nothing gets through that!" },
		[THING_TEA] = { [PLACE_COLD] = "Is that tea? Is it HOT?", [PLACE_STAIRS] = "One cup,and up I go!" },
		[THING_ROPE] = { [PLACE_GAP] = "Ooh! I can throw that across!", [PLACE_STAIRS] = "I'll pull myself up!" },
		[THING_BEAR] = { [PLACE_DARK] = "...Can I hold him in there?", [PLACE_COLD] = "...He's warm." },
		[THING_RADIO] = { [PLACE_DARK] = "Nobody's scared with music on!", [PLACE_STAIRS] = "One,two! One,two! Up,up!" }
	};
	if (thing == THING_STOOL) return "Is that a CHAIR!?";
	const char *s = say[thing][d->place[place]];
	return s ? s : "Ooh!";
}

const char *tab_shrug(const TabDeal *d, int thing, int n) {
	static const char *const say[] = { "...What's THAT for?", "...Um. Thanks?", "...Is that yours?" };
	if (d->navi == LOST_WHISPERS && thing == THING_UMBRELLA) return "Shhh! That goes FWUMP!";
	if (d->navi == LOST_WHISPERS && thing == THING_RADIO) return "Shhh! You'll wake him up!";
	if (d->navi == LOST_CIRCLES && thing == THING_YARN) return "Ooh! Then I'll know where I've been!";
	if (d->navi == LOST_THERE_YET && thing == THING_COMIC) return "Ooh! Something to do!";
	return say[(thing + n) % 3];
}

const char *tab_ready(const TabDeal *d, int n) {
	(void)d;
	return n % 2 ? "...I can do this." : "...I think I can walk!";
}
const char *tab_not_the_box(void) { return "Not the box! It's fragile!!"; }
const char *tab_leaving(void) { return "...Are you still there?"; }
const char *tab_opens(const TabDeal *d, bool light) { (void)d; return light ? "Ooh! It's so light!" : "Ooh! It's so HEAVY!"; }

const char *tab_cheers(const TabDeal *d, int what, int thing, int place) {
	(void)d; (void)place;
	switch (what) {
	case STEP_SHINE: return "Ooh! Shiny!";
	case STEP_NO_ROOM: return "Aww... No room!";
	case STEP_SWAP: return "Just one more!";
	case STEP_AGAIN: return "...Wasn't I just here?";
	case STEP_SNACK: return "I'm hungry NOW!";
	case STEP_HOARSE: return "Ahh... La la la!";
	case STEP_FREE: return "I can do this one!";
	case STEP_SIT: return "...I'm fine. Really.";
	default: return thing == THING_CAKE ? "*munch,munch*" : thing == THING_TEA ? "*slurp* Ahh!" : thing == THING_LAMP ? "Let there be light!" :
		thing == THING_UMBRELLA ? "FWUMP!" : thing == THING_ROPE ? "Hup!" : thing == THING_STOOL ? "Ahh... OK! I'm up!" : "Here we go!";
	}
}
const char *tab_home(const TabDeal *d, int sits) { (void)d; return sits ? "I made it!" : "Is there more cake!?"; }
const char *tab_stays(const TabDeal *d, bool blanket) { (void)d; return blanket ? "OK. It's a really nice blanket." : "OK. I'll wait right here."; }
