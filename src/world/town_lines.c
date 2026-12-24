/* The towns' people and what is said there (docs/voice/rules.md): each town's
 * folk, where they stand and what they say, its checks' words and
 * MegaMan's on arriving, and Lan's and MegaMan's as a run begins. Its plan
 * and map, town.c. */
#include "town_lines.h"

#include <stdio.h>

#include "run.h"
#include "save.h"
#include "story.h"
#include "town.h"

/* Its people: at the statue, the shop, the school gate, the bus stop, the
 * houses, the closed road to the Expo. Some have lines of the run's at
 * home (town_words.c); at each visit they stand elsewhere (town_folk.c). */
static const Folk central_folk[] = {
	{ 108, -68, FACE_SW, 5, 0x36, "Did you hear?|The Net under town copies every battle!" },
	{ 100, -52, 0, 7, 0x11, "*wag,wag* Woof! Woof!!" },   /* (the robot dog: one animation) */
	/* (the plaza's Mr.Prog calls the Net's news: town_words.c) */
	{ 60, -96, FACE_SE, 7, 0x0F, "NET NEWS! NET NEWS!|A NEW NET OPENED UNDER TOWN!" },
	{ 44, -20, FACE_NE, 5, 0x2E, "I jacked in yesterday. Today the paths were all new!|Wow... It really does go on forever!" },
	{ -172, -4, FACE_NW, 5, 0x2C, "Ooh! AsterLand got new chips in!|I could look at 'em all day..." },
	{ -108, -36, FACE_NE, 5, 0x2B, "This lot's full every Sunday!|Everybody loves AsterLand!" },
	{ 130, 150, FACE_NE, 5, 0x2F, "The Academy kids swear a GigaChip's under the LevBus!|One's waited a week for it to drive off!" },
	{ 84, -180, FACE_SE, 5, 0x34, "Hey,Lan! No class today!|You diving into the Endless Net too?" },
	{ -164, 196, FACE_NE, 5, 0x38, "Heading out,Lan?|Be careful on the Net,OK?" },
	{ 18, 290, FACE_SW, 5, 0x39, "My,my... Aren't the flowers lovely here?" },
	{ -146, -184, FACE_SE, 5, 0x3A, "Oh dear... The road to the Expo Site is closed.|And I so wanted to see the pavilions!" },
	{ 132, 180, FACE_SE, 5, 0x2D, "Phew! Long day at the lab...|Nothing beats a nice walk!", 10 },
	{ -12, -164, FACE_NE, 5, 0x31, "Ack! I'm late for the Academy's NetBattle club!|Everyone's hunting for Program Advances!", 10 },
};

/* What its checks (triggers 0xF0 + n, in front of each thing) say: the
 * houses (Lan's, the pink one, the orange one, the gray pair), the flower
 * bed, the bus stop, Aster Land's door, the Expo gates' signs and road, the
 * Academy's gate, the statue, Aster Land's window. */
static const char *const central_checks[16] = {
	"@L Home sweet home! Mom's cooking tonight!|@M Yum! Let's be back for dinner,Lan!",
	"A pink house. The curtains are drawn.",
	"Someone is watering the plants on the roof terrace.",
	"Two gray houses,side by side. It's quiet in there.",
	"The flowers are in full bloom.",
	"The LevBus stop.|\"Next bus: ACDC Town\"|No GigaChip under here. Just a gum wrapper.",
	"@L AsterLand! Best chip shop in town!|@M Let's take a look,Lan!",
	"EXPO\nThe sign lists the pavilions on show.",
	"Cyber Academy.|No class today. The clubs meet inside.",
	"A statue of a blue bird.|It looks ready to fly off.",
	"The road to the Expo Site. It's closed off today.",
	"EXPO\nA map of the site. It's huge!",
	"Chips and PETs line the shelves in the window.",
	NULL, NULL, NULL,
};

/* Its people: kids in the park, the chip shop, the Metroline, the
 * mansion, the houses, the promenade. */
static const Folk acdc_folk[] = {
	{ -196, -20, FACE_SE, 5, 0x2B, "Meet you at the squirrel!|Last one there's a Mettaur!" },
	{ -180, -4, FACE_NW, 5, 0x34, "Lan! All the way from Central Town?|The squirrel's port goes to the Endless Net too!" },
	{ -204, -4, FACE_NE, 5, 0x37, "Squirrel! Squirrel!" },
	{ -180, -44, FACE_SE, 7, 0x0F, "WELCOME! I'M THE PARK'S PORT GUIDE!" },
	{ -188, -92, FACE_NE, 5, 0x2D, "Higsby's got rare chips... but those prices!|They say his rarest never leave the back room!" },
	{ 4, -132, FACE_SW, 5, 0x30, "The Metroline goes right to Central Town. So handy!" },
	{ 252, -28, FACE_SW, 5, 0x2E, "That's the Ayanokoji mansion!|They say there's a whole garden inside!" },
	{ 100, 36, FACE_SE, 5, 0x36, "Nobody lives in that house anymore...|But somebody still waters the flowers." },
	{ 60, 164, FACE_SW, 5, 0x39, "Mr.Famous says he busted a virus pack with no chips!|Nobody's seen him do it,though! Hahaha!" },
	{ 124, -84, FACE_SW, 5, 0x38, "The boy here NetBattles day and night...|So noisy! Geez..." },
	{ -60, 164, FACE_NE, 5, 0x2C, "Every morning I walk the promenade...|Then I dive a few layers!", 12 },
};

static const char *const acdc_checks[16] = {
	"@L Our old house... Feels like only yesterday.|@M Lan,we had so many adventures here...",
	"The hedge is neatly trimmed.",
	"Mayl's house. Piano music drifts out the window.|@M Lan,Mayl's practicing again!",
	"The squirrel statue! Its port leads into the Endless Net.",
	"Higsby's chip shop.|\"Rare chips in stock!\"",
	"A blue house. The mailbox says \"Oyama.\"|@L I bet Dex is NetBattling again...",
	"A tall wall runs around the Ayanokoji mansion.",
	"The Ayanokoji mansion. The gate is shut tight.",
	"A Chip Trader. It's out of order today.",
	NULL, NULL, NULL, NULL, NULL, NULL, NULL,
};

/* Its people, on the plaza's height (they stand at 0): by the fountain,
 * the fish shop, the way down to the aquarium. */
static const Folk seaside_folk[] = {
	{ -60, -44, FACE_SW, 5, 0x31, "The mermaid fountain has a port,you know." },
	{ -44, -108, FACE_SW, 5, 0x36, "They say the mermaid's port goes to a new Net!|Ahh,the sea air! I wanna dive in!" },
	{ -92, -156, FACE_NW, 5, 0x2C, "Fish sticks,fresh from the sea!|I buy a dozen every Sunday!" },
	{ -132, -150, FACE_NW, 5, 0x2E, "The Aquarium's Net copied itself overnight!|Grandpa says it's Dr.Wily...|He says that about everything!" },
	{ -140, -60, FACE_NE, 5, 0x39, "I come here to watch the boats...|And that whale never gets old!" },
	{ -60, -20, FACE_SE, 5, 0x30, "Lan! You took the LevBus to Seaside?|Good luck down there!" },
	{ -108, -44, FACE_NE, 5, 0x2F, "The mermaid looks out over the sea...|Lovely,isn't she?", 10 },
};

/* What its checks say: the fountain (0), the fish shop (2, 3); the others
 * say nothing (1 and 7 round the plaza's east corner, 4 to 6 up on the
 * station's walkway). */
static const char *const seaside_checks[16] = {
	"A mermaid over the fountain,gazing out to sea.|Her port leads into the Endless Net.",
	NULL,
	"The fish shop.|\"FISH STICKS! Fresh every morning!\"",
	"Fish of every color swim in the shop's window.",
	NULL, NULL, NULL, NULL,
	NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
};

/* Its people, on the ground at 0: by the knight statue, up the paths to
 * the flower shop and the Judge Tree, round the pond. */
static const Folk green_folk[] = {
	{ -60, -156, FACE_SE, 5, 0x31, "The knight statue has a port,you know." },
	{ -20, -268, FACE_SW, 5, 0x36, "The flower shop's roses are in full bloom!|Take a peek before you dive in!" },
	{ -196, -172, FACE_SE, 5, 0x2C, "My friend says the right buttons shrink NaviCust programs!|But he won't tell me which ones! Hmph!" },
	{ -180, -236, FACE_NW, 5, 0x2E, "The JudgeTree was here long before the town.|They say its roots reach all the way into the Net!" },
	{ 68, -124, FACE_SW, 5, 0x30, "Lan! You took the LevBus to Green Town?|Good luck down there!" },
	{ -60, -204, FACE_SE, 5, 0x39, "I jacked in at the knight yesterday...|Today the paths were all new! It really is endless!" },
	{ -132, -108, FACE_NE, 5, 0x32, "Ahh... Green Town's air is so clean!|Even the Net feels fresher here!", 10 },
};

/* What its checks say: the stump's table of books (0, 4), the flower shop
 * (1) and its flower boxes (5), the stumps' stools (3, 6), the lily ponds
 * (7); 8, by the plaza's east arm, has nothing to see, and the knight's
 * own (2) lies under his pedestal, which keeps Lan from reaching it. */
static const char *const green_checks[16] = {
	"A table of books on a tree stump.|Someone left them out to read in the sun.",
	"The flower shop.|\"FRESH FLOWERS! Picked this morning!\"",
	NULL,
	"Stumps cut smooth for stools.|The whole town sits on its trees.",
	"A table of books on a tree stump.|Someone left them out to read in the sun.",
	"Flower boxes in rows. The whole plaza smells sweet.",
	"Stools round a stump table. A nice spot for lunch.",
	"Lilies float on the pond. A frog watches from a leaf.",
	NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
};

/* A run that brought BeastOut (issue #99): Dad's word that the PET's
 * CybeastButton is unlocked from the start, as the Cybeast's fall would
 * have had him unlock it (issue #109), the first time a profile brings it
 * (`called`: Dad on the line already); a power is told once, by whoever
 * gave it (docs/voice/rules.md, What nobody says) */
static const char *beast_words(bool called) {
	static char words[240];
	/* (in a Soul form the helper brings SoulT+1's turn, not BeastOut: the
	 * beast's power in MegaMan's Souls, issue #774) */
	if (!run_form_crosses())
		snprintf(words, sizeof words, "|@D %s MegaMan tamed the beast at the Nest before.|@D Its power's in his Souls now.|"
			"@D Each unison lasts a turn longer.|@M Leave it to me,Dad!", called ? "One more thing." : "Lan,it's Dad.");
	else snprintf(words, sizeof words, "|@D %s I've unlocked your CybeastButton.|@D MegaMan tamed the beast at the Nest before.|"
		"@D Just don't let it take over,OK?|@M Leave it to me,Dad!", called ? "One more thing." : "Lan,it's Dad.");
	return words;
}

/* Dad's call down into the endless net, where the base camp's story has it
 * (camp_story.c): what its ending let the player hear and these two did
 * not. He says that there is a voice, and not yet whose. */
static const char *const deeper_call =
	"@D Lan. There's more Net below the Nest.|@L How much more?|@D ...I can't find the bottom.|@M So it really IS endless!?|"
	"@D? I heard a voice down there.|@L Whose?|@D~ ...I'm not sure yet.|@L Then we'll go find out!|@D ...MegaMan. Stay close to Lan.|@M Huh? I always do,Dad!";

/* Who waits on the layer the last endless run was lost on: Dad has him on
 * the wall and says who it is, once, and they know from then on. */
static const char *someone_calls(void) {
	static char words[240];
	int depth = profile_loss().depth;
	if (town_call == TOWN_CALL_WAITS) snprintf(words, sizeof words, "@M He's still on layer %d,Lan.|@L Then that's where we're going!", depth);
	else snprintf(words, sizeof words, "@D? Lan? Someone's calling. From layer %d.|@L That's where we lost!|@M Who is it,Dad?|"
		"@D? ...It's you,MegaMan.|@L HUH!? But he's right HERE!|@D+ ...Bring him home.", depth);
	return words;
}

/* They have heard it call, and seen what else is down there: Lan rings his
 * dad, who had said that he would tell them (docs/game/unknown-caller.md) */
static const char scared_call[] = "@L Dad! Something down there does MegaMan's voice!|@D? ...And it has a program of mine.|@L You said you'd SAY so!|"
	"@D~ I didn't want to scare you.|@L ...That's what scares me.";

/* ... and it stands where they did not get to it, one act nearer */
static const char *closer_call(void) {
	static char words[120];
	snprintf(words, sizeof words, "@D? Lan? It's come up to layer %d. It's waiting again.|@L Good! Less running!|@M ...I do the running,Lan.", story_stands_on());
	return words;
}

/* They have seen it draw itself with one hand up, and nobody rings: it is
 * MegaMan who has thought about it */
static const char waved_call[] = "@M Lan... Before that fight,it raised its hand.|@M ...I think it was WAVING.|@L ...And we HIT it.|"
	"@E It liked that. That's how you two say hello.|@L ...Then let's go say HELLO!!";

/* The morning he made breakfast; and what the other MegaMan has to say of it
 * on the two dives after that, before anybody else is up (story.h) */
static const char *after_that_night(void) {
	switch (town_call) {
	case TOWN_CALL_FED: return "@M You had FIVE eggs,Lan!|@L Dad made them!|@M ...They were black.|@L Best breakfast EVER! Let's go!";
	case TOWN_CALL_GOING: return "@E Unknown's way down there,Lan.|@E It's building tomorrow's Net.|@M All by itself?|@E ...Dad says nobody goes down alone.|@L Then we're going,too!";
	case TOWN_CALL_BED: return "@E Lan? Unknown won't go to sleep.|@L Why not?|@E There's something under the bed.|@M ...It hasn't GOT a bed.|@E That's what I said.";
	default: return NULL;
	}
}

/* Dad's call about the Endless Net on the first dive ever, where no base
 * camp told of it. A first dive is the short net, its Nest at the bottom
 * (docs/game/progression/structure.md); the endless net's words, a Net that
 * only goes down, where a run is in it: a playtester's short run heard
 * them. What a dive leaves and what it keeps is docs/game/meta/design.md's:
 * "Nothing you find comes back out" read false to a playtester beside
 * RECORDS' Library and Lan's "battle data" (session 77). */
static const char *first_call(void) {
	static char words[800];
	char bottom[120];
	bool endless = run.mode == RUN_ENDLESS;
	if (endless) snprintf(bottom, sizeof bottom, "@D Something at the very bottom is copying it all.|");
	else snprintf(bottom, sizeof bottom, "@D My readings found a bottom,%d layers down.|@D Something there is copying it all.|", SHORT_LAYERS);
	snprintf(words, sizeof words, "@D Lan,it's Dad. Got a minute?|"
		"@D A new Net just opened up under town.|"
		"@D Its paths change every time someone jacks in.|"
		"%s"
		"@M The Endless Net... Lan,that sounds like an adventure!|"
		"@D It's all copied data down there.|"
		"@D Its chips and Zenny vanish when a dive ends.|"
		"@D Your PET's Library keeps every chip's data,though.|"
		"%s"
		"@D We call it the Nest.|"
		"@D If MegaMan's deleted,my backup brings him home.|"
		"%s"
		"@L Leave it to us,Dad!|"
		"@M Let's jack in from your PC,Lan!",
		endless ? "@D And it only goes down. They call it the Endless Net.|" : "@D They call it the Endless Net.|", bottom,
		endless ? "@D Dive as deep as you can,and send me your battle data!|" : "@D So dive down to the Nest,and send me your battle data!|");
	return words;
}

/* ... and a word about the last one, on a start nobody calls at */
static const char *last_dive(void) {
	static char words[160];
	/* (the net's name is the Endless Net, but a short run goes to its Nest:
	 * "The Endless Net again" read odd to a playtester who chose Short) */
	const char *again = run.mode == RUN_SHORT ? "@L Down to the Nest again... I wonder what's new?"
		: "@L The Endless Net again... I wonder what's new?";
	/* (the short net ends on its Nest: its goal, not a depth to beat) */
	bool nest_goal = run.mode == RUN_SHORT && profile.best_depth >= SHORT_LAYERS - 1;
	/* (the call heard, but no run over yet: no best to speak of; and Dad's
	 * backup only after a deletion: a won run's end is no rescue) */
	bool ready = profile.runs && profile.runs % 3 == 0, rescued = profile.runs % 3 == 1 && !profile.last_won;
	if (town_after_abandon) return "@L We never finished that last dive...|@M Then let's start a fresh one!|@M To the PC,Lan!";
	if (nest_goal && ready) return "@M Ready,Lan? The Nest is waiting!|@L This time we'll bring it down!";
	if (nest_goal && rescued) return "@M Dad's backup got me home safe last time.|@L Alright! Let's reach the Nest today!";
	if (ready) snprintf(words, sizeof words, "@M Ready,Lan? Our best is layer %d!|@L This time we'll go even deeper!", profile.best_depth);
	else if (rescued) snprintf(words, sizeof words, "@M Dad's backup got me home safe last time.|@L Alright! Let's beat layer %d today!", profile.best_depth);
	else snprintf(words, sizeof words, "%s|@M Let's find out,Lan!|@M To the PC!", again);
	return words;
}

/* What Lan and MegaMan say as a run begins: on the first dive ever, Dad's
 * call about the Endless Net; after that, a word about the last one; and
 * with BeastOut brought the first time, Dad's word on it. */
const char *town_intro(const char *arrival) {
	static char buf[1200];
	/* (after a win, the ending's hook: "reached" undersold it to a
	 * playtester who had won) */
	static const char *const nest_down = "@D You two brought the Nest down,Lan.|@D But something below it is still awake...|"
		"@D The Net's changed again. Be careful!|@L Got it,Dad!";
	static const char *const nest_new = "@D You two brought the Nest down,Lan.|@D+ It's made you a new one!|@L Alright! Let's go see it!";
	static const char *const nest_seen = "@D Lan,you two reached the Nest before.|@D But it's all changed again. Be careful!|@L Got it,Dad!";
	const char *of_that_night = after_that_night(), *words;
	bool someone = town_call == TOWN_CALL_SOMEONE || town_call == TOWN_CALL_WAITS, called = town_call != TOWN_CALL_WAITS && town_call != TOWN_CALL_WAVED && !of_that_night;
	if (town_call == TOWN_CALL_DEEPER) words = deeper_call;
	else if (town_call == TOWN_CALL_SCARED) words = scared_call;
	else if (town_call == TOWN_CALL_CLOSER) words = closer_call();
	else if (town_call == TOWN_CALL_WAVED) words = waved_call;
	else if (of_that_night) words = of_that_night;
	else if (someone) words = someone_calls();
	else if (!profile.seen_intro) words = first_call();
	else if (profile.nest_clears > 0 && profile.runs % 2) words = profile.short_wins <= 0 ? nest_seen : story_told(CAMP_DOOR) ? nest_new : nest_down;
	else words = last_dive(), called = false;
	/* (December's first look out of the window, docs/game/seasons/december.md) */
	const char *snow = run_season() == SEASON_DECEMBER ? "@L Whoa! MegaMan,it's snowing!|@M Hehe. Let's dive before you catch a cold,Lan!|" : "";
	const char *beast = run_beast_start() && !(profile.beast & BEAST_TAUGHT) ? beast_words(called) : "";
	snprintf(buf, sizeof buf, "%s%s%s%s", arrival ? arrival : "", snow, words, beast);
	return buf;
}

/* December's (docs/game/seasons/december.md): Central Town's checks in the
 * snow, where they change (NULL: as ever) */
static const char *const central_december[16] = {
	"@L Home sweet home! Mom's baking a cake tonight!|@M Yum! Let's be home in time,Lan!",
	NULL, NULL, NULL,
	"Snowflakes are settling on the flower bed.",
	NULL, NULL, NULL, NULL,
	"A statue of a blue bird.|Someone tied a little scarf on it!",
	NULL, NULL,
	"Holiday lights blink around the window.|The PETs inside are wrapped like presents!",
};

/* ... and its people's, by their sprites (list 5), where they say what is
 * said where they stand (town_words.c's lines of the run come first) */
static const struct { int sprite; const char *words; } folk_december[] = {
	{ 0x2E, "Brrr! It's freezing out here!|I'll warm up in the Net. Hehe!" },
	{ 0x2C, "AsterLand's all lit up for the holidays!|I want everything in the window..." },
	{ 0x2B, "My dad's buying presents at AsterLand!|I hope he got me a GigaChip!" },
	{ 0x2F, "The LevBus is late in all this snow...|The GigaChip kids are frozen solid!" },
	{ 0x34, "Hey,Lan! Winter break at last!|You diving into the Endless Net too?" },
	{ 0x38, "Heading out in the snow,Lan?|Wear something warm,OK?" },
	{ 0x39, "My,my... Snow on the flowers.|They'll be back in the spring." },
	{ 0x2D, "Phew! Even the lab's off for the holidays...|Well,except for your dad!" },
	{ 0x31, "The NetBattle club's holiday party is today!|The winner gets the last slice of cake!" },
};

const char *town_december_folk(int cat, int sprite, const char *place_line) {
	if (cat != 5) return place_line;
	for (unsigned i = 0; i < sizeof folk_december / sizeof *folk_december; ++i)
		if (folk_december[i].sprite == sprite) return folk_december[i].words;
	return place_line;
}

/* The morning after the base camp's opening, over any season's */
static const char *const door_morning = "@L There's a plate of pancakes left for Dad...|@M He'll be home for dinner,Lan!";
static const struct { int cat, sprite; const char *words; } folk_morning[] = {
	{ 7, 0x0F, "NET NEWS! NET NEWS!|I WAS SWITCHED OFF LAST NIGHT!|DID I MISS ANY NEWS?" },
	{ 5, 0x34, "Hey,Lan! No class today!|The blackout broke the school bell! Hehe!" },
	{ 5, 0x36, "Did you hear?|There's a Net under town that wasn't there last night!" },
	{ 5, 0x2E, "I've jacked in three times this morning!|The paths were all new. EVERY time!" },
	{ 5, 0x38, "You're up early,Lan!|Did your lights go out,too?" },
	{ 5, 0x39, "My,my... The whole town went dark last night.|I've never seen so many stars!" },
	{ 5, 0x2D, "Phew! What a night at the lab...|Your dad's still up there,Lan!" },
};

/* ... and the morning after they were turned off once more, for the stars:
 * the same people, who know by now who it was */
static const char *const door_breakfast = "@L Dad's slippers are gone!|@M He's wearing them,Lan!";
static const struct { int cat, sprite; const char *words; } folk_breakfast[] = {
	{ 7, 0x0F, "NET NEWS! NET NEWS!|LAST NIGHT'S BLACKOUT WAS A PRESENT!" },
	{ 5, 0x34, "Hey,Lan! No class today!|The school bell still works... Aww,man!" },
	{ 5, 0x36, "Did you hear?|It ASKED before it turned the lights off!" },
	{ 5, 0x2E, "I didn't jack in at all last night!|We were all up on the roof!" },
	{ 5, 0x38, "It asked first,Lan!|So I put my lights out myself!" },
	{ 5, 0x39, "My,my... I had my chair out already." },
	{ 5, 0x2D, "Phew! What a night at the lab...|Your dad left before I did,Lan!" },
};

const char *town_morning_folk(int cat, int sprite) {
	bool fed = town_call == TOWN_CALL_FED;
	for (unsigned i = 0; i < sizeof folk_morning / sizeof *folk_morning; ++i)
		if (folk_morning[i].cat == cat && folk_morning[i].sprite == sprite) return fed ? folk_breakfast[i].words : folk_morning[i].words;
	return NULL;
}
_Static_assert(sizeof folk_breakfast == sizeof folk_morning, "the same people on both mornings, in the same order");

#define FOLK(list) list, (int)(sizeof list / sizeof *list)

const TownLines town_lines[TOWN_LINES] = {
	{ FOLK(central_folk), central_checks, NULL },
	{ FOLK(acdc_folk), acdc_checks, "@M ACDC Town,Lan! The Metroline's so fast!|" },
	{ FOLK(seaside_folk), seaside_checks, "@M Seaside Town,Lan! Smell that sea air!|" },
	{ FOLK(green_folk), green_checks, "@M Green Town,Lan! Smell those flowers!|" },
};

const TownLines *town_lines_of(int style) {
	static const char *checks[16];
	static TownLines today;
	const TownLines *t = &town_lines[style >= 0 && style < TOWN_LINES ? style : 0];
	const char *door = town_call == TOWN_CALL_MORNING ? door_morning : town_call == TOWN_CALL_FED ? door_breakfast : NULL;
	bool december = run_season() == SEASON_DECEMBER;
	if (t != &town_lines[0] || !(december || door)) return t;
	today = *t;
	for (int n = 0; n < 16; ++n) checks[n] = december && central_december[n] ? central_december[n] : t->checks[n];
	if (door) checks[0] = door;
	today.checks = checks;
	return &today;
}

_Static_assert(sizeof central_folk / sizeof *central_folk <= MAX_FOLK && sizeof acdc_folk / sizeof *acdc_folk <= MAX_FOLK &&
	sizeof seaside_folk / sizeof *seaside_folk <= MAX_FOLK && sizeof green_folk / sizeof *green_folk <= MAX_FOLK, "at most MAX_FOLK townsfolk");
