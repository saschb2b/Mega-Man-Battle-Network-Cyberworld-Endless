/* What the lost Navis say into the phone while Tab packs, what they say to
 * each thing and on the way up, and what Tab's Navi makes of it
 * (docs/game/friend-duties/rescue-pack.md). A line on the phone has room
 * for about thirty letters. */
#include "duty_tab.h"

#include <stdio.h>

#include "duty.h"

/* ---- on the phone ---- */

const char *tab_name(int thing) {
	static const char *const names[THINGS] = {
		[THING_LAMP] = "LAMP", [THING_UMBRELLA] = "UMBRELLA", [THING_CAKE] = "CAKE", [THING_BLANKET] = "BLANKET", [THING_TEA] = "TEA",
		[THING_ROPE] = "ROPE", [THING_BEAR] = "TEDDY", [THING_RADIO] = "RADIO", [THING_YARN] = "YARN", [THING_COMIC] = "COMIC",
		[THING_STOOL] = "CHAIR", [THING_GIFT] = "PRESENT"
	};
	return names[thing];
}

/* Who they are, and how somebody got through to them before (a friend's
 * number and one) */
const char *tab_hello(int navi, int n, int voice) {
	static const char *const say[LOST_COUNT][2] = {
		[LOST_CIRCLES] = { "I know this sign. I put it up!", "...Twice." },
		[LOST_WHISPERS] = { "Shhh! My operator's asleep!", "...He snores. It's cute." },
		[LOST_LATE] = { "The present comes,too!", "...It's only a year late." },
		[LOST_MAP] = { "A kid drew this map for me.", "It says there's a DRAGON!" },
		[LOST_THERE_YET] = { "Are we there yet?", "...How about now?" },
		[LOST_SITTER] = { "I'll just sit down a minute.", "...I said that an hour ago." },
		[LOST_CAMERA] = { "Say cheese! ...It's just me.", "At least my flash still works!" },
		[LOST_ONE_MORE] = { "Ooh,what's that shiny thing?", "Just one more! Then I'll go!" },
		[LOST_BROTHERS] = { "My brother's down here,too!", "If he gets cake,I get cake!" },
		[LOST_SINGER] = { "La la! I sing when I'm scared!", "...My throat's kind of dry." },
		[LOST_HEEL] = { "Heh heh! I need NOTHING!", "...You're still there,right?" },
		[LOST_GUIDE] = { "Welcome to... Where are we?", "First stop,first thing out!" }
	};
	if (n == 2 && voice == FRIEND_ROLL + 1) return "A nice girl called me before!";
	if (n == 2 && voice == FRIEND_MICK + 1) return "I was hiding SO well before!";
	return say[navi][n % 2];
}

/* One thing, and then what they mean by it. HeelNavis never mean it. */
const char *tab_afraid(const TabDeal *d, int place, int n) {
	static const char *const say[PLACE_KINDS + 1][2][2] = {
		[PLACE_DARK] = { { "I'm not afraid of the dark!", "...Is it dark up there?" }, { "Something blinked at me!", "...I blinked back." } },
		[PLACE_WIND] = { { "It's only a breeze!", "...My hat's gone." }, { "Did a hat just fly by?", "...It was a nice hat." } },
		[PLACE_STAIRS] = { { "Stairs? No problem!", "...How MANY stairs?" }, { "One,two,three,four...", "...I'm counting stairs." } },
		[PLACE_GAP] = { { "I can jump that!", "...I could last year." }, { "Who took the floor?", "...I was going to use that!" } },
		[PLACE_COLD] = { { "My teeth aren't chattering!", "...Th-That's a s-song." }, { "I built a snowman!", "...He's warmer than me." } },
		[PLACE_DRAGON] = { { "Do dragons like cake?", "...Do I look like cake?" }, { "The dragon's smiling at me!", "...I can see his teeth." } }
	};
	static const char *const heel[PLACE_KINDS][2] = {
		[PLACE_DARK] = { "I LOVE the dark!", "...Leave the light on." }, [PLACE_WIND] = { "Wind? It fixes my hair!", "...It took my hair." },
		[PLACE_STAIRS] = { "I could do twice as many!", "...Please don't add any." }, [PLACE_GAP] = { "I'm not looking down!", "...I looked down." },
		[PLACE_COLD] = { "I'm not cold! I'm COOL!", "...S-So c-cool." }
	};
	if (place == PLACES) return n % 2 ? "...Was that ME?" : "La la... *cough*";
	int kind = d->place[place];
	if (d->navi == LOST_HEEL && kind < PLACE_KINDS) return heel[kind][n % 2];
	return say[kind][(d->room >> 2 ^ place) & 1][n % 2];
}

/* It's good for that place. */
const char *tab_answer(const TabDeal *d, int thing, int place, bool alone) {
	static const char *const say[THINGS][PLACE_KINDS] = {
		[THING_LAMP] = { [PLACE_DARK] = "Ooh! ...Not that I'm scared!", [PLACE_COLD] = "...Ooh. It's warm,too!" },
		[THING_UMBRELLA] = { [PLACE_WIND] = "Ha! Let it blow!", [PLACE_GAP] = "...Could I FLY with that?" },
		[THING_CAKE] = { [PLACE_STAIRS] = "CAKE!? I'll run up there!" },
		[THING_BLANKET] = { [PLACE_COLD] = "Ooh... It's so fluffy!", [PLACE_WIND] = "Nothing blows through THAT!" },
		[THING_TEA] = { [PLACE_COLD] = "Is it hot? Please be hot!", [PLACE_STAIRS] = "One cup and I'm off!" },
		[THING_ROPE] = { [PLACE_GAP] = "I can reach the other side!", [PLACE_STAIRS] = "I'll pull myself up!" },
		[THING_BEAR] = { [PLACE_DARK] = "Can he hold my hand?", [PLACE_COLD] = "He's warm! ...I mean,dumb!" },
		[THING_RADIO] = { [PLACE_DARK] = "Ooh! We'll scare the dark!", [PLACE_STAIRS] = "Left,right! Left,right!" }
	};
	if (place == PLACES) return "Tea! My voice is saved!";
	if (alone) return "...Just one? For BOTH of us?";
	if (thing == THING_STOOL) return "Is that a CHAIR!?";
	const char *s = say[thing][d->place[place]];
	return s ? s : "Ooh!";
}

/* It isn't. */
const char *tab_shrug(const TabDeal *d, int thing, int n) {
	static const char *const say[] = { "...What's THAT for?", "...Um. Thanks?", "...Is that yours?" };
	if (d->navi == LOST_WHISPERS && thing == THING_UMBRELLA) return "Shhh! That goes FWUMP!";
	if (d->navi == LOST_WHISPERS && thing == THING_RADIO) return "Shhh! You'll wake him up!";
	if (d->navi == LOST_CIRCLES && thing == THING_YARN) return "Then I'll see where I've been!";
	if (d->navi == LOST_THERE_YET && thing == THING_COMIC) return "I haven't read that one yet!";
	if (d->navi == LOST_CAMERA && thing == THING_UMBRELLA) return "I need both hands for this!";
	if (d->navi == LOST_GUIDE) return "...Not at the next stop.";
	if (d->navi == LOST_MAP) return "...Do dragons like that?";
	return say[(thing + n) % 3];
}

/* The pack's all right. `room` what's left for what they find */
const char *tab_ready(const TabDeal *d, int room, int n) {
	if (n % 2) return d->navi == LOST_HEEL ? "...Is that all for ME?" : "I think I can make it!";
	return room ? "OK! There's even room left!" : "...And where do I put a find?";
}
const char *tab_not_the_box(void) { return "Not the box! It's fragile!!"; }
const char *tab_leaving(void) { return "...Hello? Still there?"; }

/* Whoever is home by now has signed it. */
const char *tab_opens(bool note) {
	bool signed_it = false;
	for (int i = 0; i < LOST_COUNT; ++i) signed_it |= duty_home(i);
	return !note ? "There's cake under the lid!" : signed_it ? "Ooh! A note! Everybody signed!" : "Ooh! A note! \"You can do it!\"";
}

/* ---- on the way up ---- */

static const char *with(const TabDeal *d, int thing, int place) {
	static const char *const say[THINGS][PLACE_KINDS] = {
		[THING_LAMP] = { [PLACE_DARK] = "...Oh. You're kind of cute!", [PLACE_COLD] = "Ahh! My hands are back!" },
		[THING_UMBRELLA] = { [PLACE_WIND] = "FWUMP! Ha! Missed me!", [PLACE_GAP] = "I'm flying! I'M FLYING!!" },
		[THING_CAKE] = { [PLACE_STAIRS] = "*munch* Here I gooo!" },
		[THING_BLANKET] = { [PLACE_COLD] = "I'm never taking this off!", [PLACE_WIND] = "Can't get in! Can't get in!" },
		[THING_TEA] = { [PLACE_COLD] = "*slurp* ...Ahhh!", [PLACE_STAIRS] = "*slurp* OK,stairs! Let's go!" },
		[THING_ROPE] = { [PLACE_GAP] = "Don't look down. Don't look-", [PLACE_STAIRS] = "Heave... ho! Heave... ho!" },
		[THING_BEAR] = { [PLACE_DARK] = "Don't be scared,Teddy!", [PLACE_COLD] = "...Nobody saw that,right?" },
		[THING_RADIO] = { [PLACE_DARK] = "Come on! Dance with me!", [PLACE_STAIRS] = "One,two! One,two!" }
	};
	if (thing == THING_STOOL) return "Ahhh... ...OK! All better!";
	const char *s = place < PLACES ? say[thing][d->place[place]] : NULL;
	return s ? s : "Here I go!";
}

static const char *without(const TabDeal *d, int place) {
	static const char *const say[PLACE_KINDS] = {
		[PLACE_DARK] = "...I'll just close my eyes.", [PLACE_WIND] = "It keeps blowing me back!", [PLACE_STAIRS] = "...Just a short break.",
		[PLACE_GAP] = "...I'm climbing THAT!?", [PLACE_COLD] = "B-Brrr! Just a minute!"
	};
	return place == PLACES ? "La... *cough,cough*" : d->place[place] < PLACE_KINDS ? say[d->place[place]] : "...I'm fine. Really.";
}

const char *tab_cheers(const TabDeal *d, int what, int thing, int place) {
	static const char *const shiny[] = { "Ooh! Shiny!", "Finders keepers!", "Is this a chip!?" };
	switch (what) {
	case STEP_SHINE: return shiny[place % 3];
	case STEP_NO_ROOM: return "Aww... It won't fit!";
	case STEP_SWAP: return "Just one more!";
	case STEP_AGAIN: return "...Wasn't I just here?";
	case STEP_SNACK: return "...I couldn't wait!";
	case STEP_HOARSE: return "*gulp* ...La! It's back!";
	case STEP_SIT: return without(d, place);
	case STEP_FREE: return d->place[place] == PLACE_DRAGON ? "...Oh. It's a drawing." : d->navi == LOST_CAMERA ? "Everybody say cheese!" : "La la! La la LAAA!";
	default: return with(d, thing, place);
	}
}

const char *tab_home(const TabDeal *d) {
	static const char *const say[LOST_COUNT] = {
		[LOST_CIRCLES] = "THIS WAY UP! It was right!", [LOST_WHISPERS] = "...(I made it!!)...", [LOST_LATE] = "Happy birthday! ...Almost!",
		[LOST_MAP] = "X marks the spot! I'm HOME!", [LOST_THERE_YET] = "Are we there yet? WE ARE!!", [LOST_SITTER] = "...Can I sit down now?",
		[LOST_CAMERA] = "THAT one's going on the wall!", [LOST_ONE_MORE] = "OK! NOW I'm going home!", [LOST_BROTHERS] = "We did it! ...He helped,too.",
		[LOST_SINGER] = "LAAAA! Thank you! Thank you!", [LOST_HEEL] = "...Thanks. Don't tell anyone.", [LOST_GUIDE] = "Last stop! Everybody off!"
	};
	return say[d->navi];
}
const char *tab_stays(bool blanket) { return blanket ? "OK. It's a really nice blanket." : "...OK. I'll wait right here."; }

/* ---- at the entrance ---- */

static int last_one(void) { return friendship.duty[FRIEND_TAB].own[TAB_WHO]; }

const char *tab_ask(bool again) {
	const DutyMemory *m = &friendship.duty[FRIEND_TAB];
	if (again) return "The pack's still open. Ready?";
	if (m->last == DUTY_SHORT) return "GutsMan carried the last one up.|We'll pack a better one! Ready?";
	if (!m->times) return "Somebody down there can't walk home!|We deliver! Help me pack?";
	return m->times % 2 ? "Another call! They sound REALLY tired.|What do we send down this time?"
		: "I folded the pack myself!|...It's still too small. Help me?";
}
const char *const tab_rows[] = { "Let's pack!", "Not now" };

/* What the pack brought, and what one of them costs */
const char *tab_tell(int how, bool back, const TabPrize *z) {
	static char say[200];
	if (how != DUTY_WELL) return "GutsMan's on his way down there!|@M We forgot something,didn't we?|...Lunch for GutsMan.";
	if (!z->n) return back ? "Nothing left but crumbs!" : "They made it! On their own two feet!|...The pack was too full for a find.";
	if (z->purse < z->price) {
		snprintf(say, sizeof say, "%s|They're %d Zenny each. ...Next time!|I'll keep them right here!",
			back ? "Your finds are still here!" : "They made it! And look at these!", z->price);
		return say;
	}
	const char *why = z->sits > 1 ? "That's for the next pack!" : z->sits ? "I took a bit off!" : "They never even sat down! A third off!";
	snprintf(say, sizeof say, "%s|%s|%d Zenny for one!", back ? "Your finds are still here!" : "They made it! And look what they found!", why, z->price);
	return say;
}

DutyGift tab_give(const TabPrize *z) {
	static char say[80];
	snprintf(say, sizeof say, "%d Zenny! That fills the next pack!", z->price);
	return (DutyGift){ say, "We deliver!|...I always wanted to say that.", z->price };
}
const char *tab_small(int how) { return how == DUTY_WELL ? "This was stuck to the lid!" : "This fell out of the pack!"; }
const char *tab_bye(void) { return "The next one gets it with cake!"; }

/* ---- afterwards ---- */

const char *tab_news(void) {
	static const char *const say[LOST_COUNT] = {
		[LOST_CIRCLES] = "The guy with the sign walked home!|@M In a straight line?|...He waved at me four times.",
		[LOST_WHISPERS] = "He tiptoed the whole way up!|@M Is his operator awake now?|...Why are YOU whispering?",
		[LOST_LATE] = "That present got there!|@M In one piece?|It smells like lunch now.",
		[LOST_MAP] = "He drew our pack on his map!|@M That's us?|...That's the dragon.",
		[LOST_THERE_YET] = "He asked me forty times!|@M Are we there yet?|...Forty-one.",
		[LOST_SITTER] = "He walked home! He won't sit down now!|@M Why not?|He says he missed standing.",
		[LOST_CAMERA] = "She sent a picture of her lunch!|@M I don't see any lunch.|She was hungry.",
		[LOST_ONE_MORE] = "He sent the pack back!|@M Empty?|There's a note. \"Just one more?\"",
		[LOST_BROTHERS] = "Both brothers got home!|@M Did they share the cake?|...They're still measuring.",
		[LOST_SINGER] = "She sang all the way home!|@M How was it?|...I'm out of tea.",
		[LOST_HEEL] = "That HeelNavi sent the pack back!|@M He didn't like it?|There's a cake in it. He BAKED it!",
		[LOST_GUIDE] = "He gives tours of our pack now!|@M What's there to see?|And on your left... Crumbs!"
	};
	int who = last_one();
	if (friendship.duty[FRIEND_TAB].last == DUTY_WELL) return say[(who ? who - 1 : 0) % LOST_COUNT];
	return "GutsMan carried the last one up.|@M What did we forget?|He won't say. He has crumbs on his face.";
}

const char *tab_town(void) {
	return friendship.duty[FRIEND_TAB].last == DUTY_WELL ? "My Navi says MegaMan packs like a pro!|@L He never packs for ME!|@M You ate my last one,Lan."
		: "My Navi's making a bigger pack!|@L How big?|...GutsMan big.";
}
