/* What everybody says while the rescue box is packed: whoever is on the
 * phone, Tab's Navi, and Lan (docs/game/friend-duties/rescue-pack.md). A
 * bubble at the counter has two rows of about twenty letters. */
#include "duty_tab.h"

#include <stdio.h>

/* ---- the plate ---- */

const char *tab_name(int thing) {
	static const char *const names[THINGS] = {
		[THING_RICE] = "RICE BALL", [THING_YARN] = "YARN", [THING_COMIC] = "COMIC", [THING_COMPASS] = "COMPASS", [THING_FISH] = "GOLDFISH",
		[THING_TEA] = "TEA", [THING_LAMP] = "LAMP", [THING_FLOWER] = "FLOWER", [THING_CAKE] = "CAKE", [THING_ICE] = "ICE POP",
		[THING_RADIO] = "RADIO", [THING_CAMERA] = "CAMERA", [THING_SLIPPERS] = "SLIPPERS", [THING_UMBRELLA] = "UMBRELLA", [THING_CHAIR] = "CHAIR",
		[THING_TEDDY] = "TEDDY", [THING_BLANKET] = "BLANKET", [THING_SOUP] = "SOUP", [THING_COOLER] = "COOLER", [THING_PRESENT] = "PRESENT",
		[THING_ROPE] = "ROPE", [THING_LIGHTS] = "LIGHTS", [THING_SWEATER] = "SWEATER", [THING_SIGN] = "SIGN", [THING_SOCK] = "SOCK",
		[THING_FLAG] = "FLAG", [THING_SCARF] = "SCARF", [THING_PAN] = "PANCAKES"
	};
	return names[thing];
}

const char *tab_rule(int sticker) {
	switch (sticker) {
	case STICK_HOT: return "KEEP HOT";
	case STICK_COLD: return "KEEP COLD";
	case STICK_GLASS: return "DO NOT STACK";
	case STICK_UP: return "THIS WAY UP";
	default: return "KEEP HIDDEN";
	}
}

/* ---- on the phone ---- */

/* What's wrong with them, and how somebody got through to them before (a
 * friend's number and one) */
const char *tab_hello(int navi, int n, int voice) {
	static const char *const say[LOST_COUNT][2] = {
		[LOST_CIRCLES] = { "I know this sign! It's MINE!", "...Seven times. My poor legs!" },
		[LOST_WHISPERS] = { "Shhh! My operator's asleep!", "...And now my feet are,too." },
		[LOST_LATE] = { "It's her birthday! ...Last year.", "The present goes with it!" },
		[LOST_MAP] = { "A kid drew this map for me.", "...Is this road a noodle?" },
		[LOST_THERE_YET] = { "Are we there yet?", "...My legs say no." },
		[LOST_SITTER] = { "I only sat down for a minute.", "...That was on Tuesday." },
		[LOST_CAMERA] = { "Say cheese! ...I MISS cheese.", "I'm out of film AND legs!" },
		[LOST_ONE_MORE] = { "I'm not tired! Just one more!", "...One more STEP,I mean." },
		[LOST_BROTHERS] = { "My brother's tired! No,HE is!", "Two of us! So TWO cakes!" },
		[LOST_SINGER] = { "La la... *cough*", "I'm all out of song." },
		[LOST_HEEL] = { "I don't need help! GOT THAT!?", "...What took you so long?" },
		[LOST_GUIDE] = { "On your left,my sore feet.", "On your right,the other one." }
	};
	if (n == 2) return voice == FRIEND_MICK + 1 ? "I was hiding SO well before!" : "A nice girl called me before!";
	return say[navi][n];
}

/* What nobody but them would say about it */
static const char *own_words(int navi, int thing) {
	static const struct { int8_t navi, thing; const char *say; } own[] = {
		{ LOST_CIRCLES, THING_SIGN, "My sign! It goes THIS way up!" }, { LOST_CIRCLES, THING_YARN, "Then I'll see where I've been!" },
		{ LOST_WHISPERS, THING_SLIPPERS, "Nobody'll hear me in these!" }, { LOST_WHISPERS, THING_RADIO, "Shhh! You'll wake him up!" },
		{ LOST_LATE, THING_PRESENT, "It's only a year late!" }, { LOST_MAP, THING_COMPASS, "Does it know where dragons are?" },
		{ LOST_THERE_YET, THING_COMIC, "I haven't read that one yet!" }, { LOST_CAMERA, THING_CAMERA, "My camera! I'd LOST that!" },
		{ LOST_BROTHERS, THING_CAKE, "One for him? And one for ME!" }, { LOST_SINGER, THING_TEA, "Tea! Then I can sing again!" },
		{ LOST_HEEL, THING_TEDDY, "That's NOT mine! ...Hide him!" }, { LOST_HEEL, THING_LAMP, "I LOVE the dark! ...Pack it." },
		{ LOST_GUIDE, THING_FLAG, "My tour flag! Follow me!" }, { LOST_ONE_MORE, THING_RICE, "That's the last one! ...Maybe." }
	};
	for (unsigned i = 0; i < sizeof own / sizeof *own; ++i)
		if (own[i].navi == navi && own[i].thing == thing) return own[i].say;
	return NULL;
}

const char *tab_wants(int navi, int thing) {
	static const char *const say[THINGS] = {
		[THING_RICE] = "No lunch today! ...Or dinner.", [THING_YARN] = "I'll never get lost again!", [THING_COMIC] = "I need to know how it ends!",
		[THING_COMPASS] = "Which way's up again?", [THING_FISH] = "Finally! Somebody who listens!", [THING_TEA] = "My throat's like sandpaper.",
		[THING_LAMP] = "It's dark. ...I'm NOT scared!", [THING_FLOWER] = "It's so grey down here.", [THING_CAKE] = "No cake,no walking!",
		[THING_ICE] = "My feet are on FIRE!", [THING_RADIO] = "It's too quiet. ...I hear me.", [THING_CAMERA] = "I can't go home without it!",
		[THING_SLIPPERS] = "My feet hurt SO much!", [THING_UMBRELLA] = "Something's dripping on me!", [THING_CHAIR] = "Just for a minute! Promise!",
		[THING_TEDDY] = "It's for... a friend.", [THING_BLANKET] = "It's c-c-cold down here!", [THING_SOUP] = "I can smell it from HERE!",
		[THING_COOLER] = "Cold drinks!? For ME!?", [THING_PRESENT] = "It's only a year late!", [THING_ROPE] = "There's a hole in the road!",
		[THING_LIGHTS] = "So somebody finds me!", [THING_SWEATER] = "My operator knitted that!", [THING_SIGN] = "It goes THIS way up!",
		[THING_SOCK] = "That's where my other one is!", [THING_FLAG] = "Follow me!", [THING_SCARF] = "There's such a draft here!",
		[THING_PAN] = "Pancakes!? ...I'm up! I'm UP!"
	};
	const char *s = own_words(navi, thing);
	return s ? s : say[thing];
}

const char *tab_one_more(void) { return "Just ONE more! A small one!"; }

/* Two things that can't lie like that */
const char *tab_minds(const TabBox *b, const TabClash *c) {
	int thing = b->thing[c->a];
	if (c->what == CLASH_SEEN) return "They can SEE him! Hide him!!";
	if (c->what == CLASH_HEAT) return thing == THING_ICE || b->thing[c->b] == THING_ICE ? "The ice! It's MELTING!" : "Hot and cold!? It's steaming!";
	switch (thing) {
	case THING_CAKE: return "You're squashing the cake!!";
	case THING_FISH: return "You can't put that on Goldie!!";
	case THING_FLOWER: return "My poor flower!";
	case THING_PRESENT: return "Not on the present!!";
	default: return "Careful! That's GLASS!";
	}
}

/* It can't be turned. */
const char *tab_upright(int thing) {
	switch (thing) {
	case THING_FISH: return "You'll spill Goldie!!";
	case THING_CAKE: return "The cherry falls off!";
	case THING_LAMP: return "The oil runs out!";
	case THING_FLOWER: return "It's a flower! Not a bat!";
	case THING_SIGN: return "It says UP! UP!!";
	default: return "It says THIS WAY UP!";
	}
}

const char *tab_stays(void) { return "Don't touch the present!"; }

const char *tab_ready(int navi) {
	switch (navi) {
	case LOST_WHISPERS: return "YES!! ...I mean,yes.";
	case LOST_ONE_MORE: return "All of it!? Even the last one!?";
	case LOST_BROTHERS: return "Is my half bigger? Is it!?";
	case LOST_SINGER: return "It all fits! La... *cough*";
	case LOST_HEEL: return "...Is that all for ME?";
	case LOST_GUIDE: return "And in the middle... LUNCH!";
	default: return "It all FITS!? How!?";
	}
}

/* The lid's open, and they stand on their own two feet. */
const char *tab_opens(int navi) {
	static const char *const say[LOST_COUNT] = {
		[LOST_CIRCLES] = "I'll put this sign up at HOME!", [LOST_WHISPERS] = "Thank you! ...Shhh! I said shhh!", [LOST_LATE] = "OK! Now I'm only a year late!",
		[LOST_MAP] = "I can walk! Where's that dragon!?", [LOST_THERE_YET] = "Are we there yet? ...Let's GO!", [LOST_SITTER] = "...Can I sit down in it first?",
		[LOST_CAMERA] = "One with the bird! Say cheese!", [LOST_ONE_MORE] = "It's all there! ...Is that all?", [LOST_BROTHERS] = "Mine's bigger! ...No,MINE!",
		[LOST_SINGER] = "La la LAAA! I'm back!!", [LOST_HEEL] = "...Who told you I like it!?", [LOST_GUIDE] = "And on your left... a BIRD!"
	};
	return say[navi];
}

/* ---- behind the counter ---- */

const char *tab_too_long(void) { return "It's too long to turn!"; }
const char *tab_pilot(void) { return "That's where the pilot sits!"; }
const char *tab_leaving(void) { return "Are we closing?"; }
const char *tab_rings(int call) { return call == 1 ? "The phone! Here's another one!" : "Two down! One more call!"; }

/* `n` the frames until he has one, or how often he has had one */
const char *tab_idea(int what, int n) {
	if (what == IDEA_OFFERS) return "Psst! Want to know my idea?";
	if (what == IDEA_PUTS) return n % 2 ? "...Not bad,right?" : "That goes HERE!";
	return n > 15 * 60 ? "Hmm... Give me a minute!" : "Almost! I've ALMOST got it!";
}

const char *tab_jack_in(void) { return "Jack in! Beat,Execute!!"; }

/* ---- at the entrance ---- */

const char *tab_ask(bool again) {
	const DutyMemory *m = &friendship.duty[FRIEND_TAB];
	if (again) return "The box is still open. Ready?";
	if (!m->times) return "They can't walk home! Not one more step!|We deliver! But it won't fit. Help me pack?";
	return m->times % 2 ? "The phone won't stop ringing!|They're all SO tired. Help me pack?"
		: "I packed one all by myself!|...The lid won't close. Help me?";
}
const char *const tab_rows[] = { "Let's pack!", "Not now" };

/* What Beat brought back, and what one of them costs */
const char *tab_tell(bool back, const TabPrize *z) {
	static const char *const why[CALLS] = { "That pays for the next box!", "Two boxes! I took a bit off!", "THREE boxes! A third off!" };
	static char say[200];
	if (!z->n) return back ? "Nothing left but crumbs!" : "They're back on their feet!|...Beat ate what he found.";
	const char *first = back ? "Beat's chips are still here!" : "They're back on their feet!|And look what Beat found!";
	if (z->purse < z->price) snprintf(say, sizeof say, "%s|They're %d Zenny each. ...Next time!|I'll keep them right here!", first, z->price);
	else snprintf(say, sizeof say, "%s|%s|%d Zenny for one!", first, why[z->sent > 0 ? z->sent - 1 : 0], z->price);
	return say;
}

DutyGift tab_give(const TabPrize *z) {
	static char say[80];
	snprintf(say, sizeof say, "%d Zenny! That fills the next box!", z->price);
	return (DutyGift){ say, "We deliver!|...I always wanted to say that.", z->price };
}
const char *tab_small(void) { return "This was stuck to the lid!"; }
const char *tab_bye(void) { return "The next box gets two cakes!"; }

/* ---- afterwards ---- */

const char *tab_news(void) {
	static const char *const say[LOST_COUNT] = {
		[LOST_CIRCLES] = "The guy with the sign wrote us!|@M What's it say?|THIS WAY UP. ...It's upside down.",
		[LOST_WHISPERS] = "He whispered thank you for an hour!|@M Is his operator awake now?|...Why are YOU whispering?",
		[LOST_LATE] = "That present got there!|@M In one piece?|It smells like lunch now.",
		[LOST_MAP] = "He drew our box on his map!|@M Which one is it?|...The one with the wings.",
		[LOST_THERE_YET] = "He called me forty times!|@M Are we there yet?|...Forty-one.",
		[LOST_SITTER] = "He sent the chair back!|@M He's done sitting?|He bought a sofa.",
		[LOST_CAMERA] = "She sent a picture of the box!|@M It's empty.|\"Before\" is on the back.",
		[LOST_ONE_MORE] = "He sent the box back!|@M Empty?|There's a note. \"Just one more?\"",
		[LOST_BROTHERS] = "Both brothers got their cake!|@M Did they share?|...They're still measuring.",
		[LOST_SINGER] = "She sang to me on the phone!|@M How was it?|...I'm out of tea.",
		[LOST_HEEL] = "That HeelNavi sent the box back!|@M He didn't like it?|There's a cake in it. He BAKED it!",
		[LOST_GUIDE] = "He gives tours of our box now!|@M What's there to see?|And on your left... Crumbs!"
	};
	int who = friendship.duty[FRIEND_TAB].own[TAB_WHO];
	return say[(who ? who - 1 : 0) % LOST_COUNT];
}

const char *tab_town(void) { return "My Navi says MegaMan packs like a pro!|@L He never packs for ME!|@M You ate my last one,Lan."; }
