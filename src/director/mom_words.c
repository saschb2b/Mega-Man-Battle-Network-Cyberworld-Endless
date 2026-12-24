/* mom_words.h. Her voice is BN6's (docs/voice/rules.md, The cast): she
 * takes care of the house, nothing surprises her, and she says the driest
 * thing in it. She knows who MegaMan is, and speaks to him as to a son. */
#include "mom_words.h"

#include <stdio.h>
#include <string.h>

#include "town.h"

#define LINES 2   /* of each chore: which comes first goes by the dives so far, the other at the next asking */

/* What she says of what she is at */
static const char *const chore_lines[MOM_CHORES][LINES] = {
	[MOM_SINK] = { "@O Did you wash your hands,Lan?|@L ...Yes.|@O With water?",
		"@O Your father's plate is clean again.|@O He ate at his desk. I just know it." },
	[MOM_WINDOW] = { "@O Such nice weather! I'll do the laundry.|@O Lan,there was a chip in your pocket.|@L Is it OK!?|@O It's very clean.",
		"@O I want to plant something out there.|@L You said that when we moved in!|@O The garden's in no hurry." },
	[MOM_PLANT] = { "@O Look! Two new leaves!|@L How do you do that?|@O I talk to it.|@O It listens better than you do.",
		"@O Say good morning,Lan.|@L To a plant!?|@M Good morning,plant!|@O MegaMan has such nice manners." },
	[MOM_TV] = { "@O This TV records what we like.|@O It has nine hours of NetBattles.|@L Hehe...|@O I wonder who that was.",
		"@O So much dust!|@L It looks clean to me.|@O You say that about your room,too." },
	[MOM_FRIDGE] = { "@O Eggs,milk,leeks...|@L Pudding!|@O We have pudding.|@L ...Had.",
		"@O I'm going shopping. Need anything?|@L A GigaChip!|@O They only had leeks last time." },
	[MOM_SHOES] = { "@O Shoes go in the rack,Lan.|@L They're right next to it!|@O So close...",
		"@O These are your father's slippers.|@L They look brand new!|@O He's never home to wear them." },
	/* (BN6 calls it "Smile", and it is easily taken for a duck) */
	[MOM_PICTURE] = { "@L Nice duck,Mom!|@O That's you,Lan.|@L ...|@M I can see it!",
		"@O Does it look crooked to you?|@L It's straight,Mom.|@O Then it's the smile." },
	[MOM_STOVE] = { "@O Ten more minutes!|@L You said that ten minutes ago!|@O And it's still true.",
		"@O Doesn't it smell good?|@M What does it smell like?|@O ...Like everybody's home." },
	[MOM_COUNTER] = { "@O You're just in time! Set the table.|@L I think MegaMan's calling!|@M No,I'm not.",
		"@O I'll keep a plate warm for your father.|@L Is he coming?|@O He always says so." },
	[MOM_DOOR] = { "@O Shh... I thought I heard your father.|@L It was just me.|@O ...Shoes,Lan.",
		"@O He said he'd be home at seven.|@L Which day?|@O ...I didn't ask." },
};

/* Evenings: what is in the fridge is dinner, the steak BN6's own check of the stove has in the pan; December's is a
 * cake, and the mail has said so (looks_words.c) */
static const char fridge_evening[] = "@O Onions,steak...|@L STEAK!?|@O It was going to be a surprise.";
static const char *const cake_lines[LINES] = {
	"@O Don't open the oven!|@L What's in there?|@O Nothing.|@M It's a cake!",
	"@O Hands off the frosting,Lan!|@L I didn't touch it!|@O It's on your nose." };

/* On her way from one thing to the next */
static const char *const walking_lines[LINES] = {
	"@O One more thing,then I'll sit down.|@L You said that this morning!",
	"@O Now,where did I put it...|@L Put what?|@O I'll know when I see it." };

/* The TV on her husband's keynote, which it recorded; and the price he asked for */
static const char recorded_line[] = "@O The TV recorded it by itself.|@O Four times.|@L It must like Dad.|@O It has good taste.";
static const char kitchen_line[] = "@O He gave it away for free,Lan.|@O Do you know what this kitchen cost?";

const char *mom_chore_words(const MomKnows *m, MomChore chore, int nth) {
	if (chore == MOM_WATCHING || (chore == MOM_TV && m->recorded)) return recorded_line;
	if (m->hour == MOM_EVENING) {
		if (m->december && (chore == MOM_STOVE || chore == MOM_COUNTER)) return cake_lines[chore == MOM_COUNTER];
		if (chore == MOM_FRIDGE) return fridge_evening;
	}
	return chore_lines[chore][(m->runs + nth) % LINES];
}

const char *mom_walking_words(int nth) { return walking_lines[nth % LINES]; }

/* ---- the dives, as his mother hears of them ---- */

#define TURNS 4

/* A dive ended with MegaMan deleted, and they are going again */
static const char *const again_lines[TURNS] = {
	"@O I heard about last time...|@M I'm fine! Dad had a backup!|@O I don't like that word,MegaMan.",
	"@O Going back in already?|@L The Net's changed again,Mom!|@O How nice. The dishes haven't.",
	"@O MegaMan,are you eating enough?|@M I'm a Navi,Mom...|@O That's not an answer.",
	"@O Try again tomorrow,Lan.|@L We'll get it this time!|@O Your father says that every night." };

/* One guardian down */
static const char *const first_lines[TURNS] = {
	"@L Mom! We beat %s's copy!|@O That's nice! Did you eat?",
	"@O Is everybody in one piece?|@M We're fine,Mom!|@O Good. Wash your hands.",
	"@O Lan! You were on the news!|@L We beat %s's copy!|@O You could have combed your hair.",
	"@L %s's copy is gone,Mom!|@O And so is my umbrella,Lan.|@L ...I'll look for it." };

/* ... and more of them */
static const char *const second_lines[TURNS] = {
	"@L We got another one,Mom!|@O And your homework?|@L ...|@M ...",
	"@O Your father called. He saw it all!|@L What did he say?|@O \"Wow.\" Then he hung up.",
	"@O You two look worn out.|@M Lan did all the shouting!|@O He gets that from his father.",
	"@L We beat %s's copy!|@O Is that the loud one?|@L They're all loud,Mom." };

static const char first_dive[] = "@O So you're going into that new Net?|@L Dad said it's OK!|@O He says that about everything.|@O ...Be careful,you two.";
static const char nest_down[] = "@O Your father called from the lab!|@O He was shouting. I didn't get a word.|@L We beat the Nest!|@O Oh! THAT's what it was.";

/* The base camp's story as it is heard at home (docs/game/base-camp.md): Lan shouted awake at six, his father ringing up
 * in the evening, and the morning after he told them to start without him. She asks what he did not say. */
static const char *const calls[] = {
	[TOWN_CALL_MORNING] = "@O I heard you're up,Lan.|@L ...You heard that?|@O The whole street heard that.",
	[TOWN_CALL_HOME] = "@O Your father called. He says you're fine.|@L We ARE fine,Mom!|@O Then why did he call?",
	[TOWN_CALL_DEEPER] = "@O Your father's dinner is still on the table.|@L He said to start without him.|@O It's breakfast time,Lan.",
	[TOWN_CALL_FED] = "@O Your father made breakfast.|@L He burned the eggs!|@O I know. I had two." };

/* Before the mail of his keynote, which was last week, and once it is there and nobody watched it */
static const char mirror_line[] = "@O Your father practiced a speech all week.|@O In front of the bathroom mirror.|@L Was it any good?|@O The mirror liked it.";
static const char front_row[] = "@O Did you watch your father's video?|@L Um... Almost!|@O I'm in the front row,Lan.";

/* Dream Land: once, whether he has tried his bed yet or not */
const char mom_nap[] = "@O You were up at six,Lan. Take a nap.|@L MOM! I'm in SIXTH GRADE!|@O You still talk in your sleep.|@L What did I say!?|@O \"Five more minutes.\"";

/* Small things she wonders about (docs/game/unknown-caller.md, For whoever talks to people) */
static const char letters_line[] = "@O Another letter went to our old house.|@L Who still writes there?|@O Your father.";
static const char watered_line[] = "@O Lan? Did you water my plant?|@L Yeah! Every hour!|@O ...Every hour.|@L You never said when to stop!";

const char mom_copies[] = "@L Mom? What copies everything it sees?|@O You did. When you were two.";
const char mom_rang[] = "@O You rang,Lan. You asked when I'd be home.|@L I didn't ring!|@O I know. I asked if you'd washed your hands.|@O You said yes right away.";
/* (chore_lines' picture) */
const char mom_letter[] = "@O A letter came. To the RIGHT house.|@L It's a drawing! Nice duck!|@O That's your father,Lan.";

/* `line` with his name in it, where it has room for one */
static const char *named(const char *line, const char *name) {
	static char w[200];
	const char *at = strstr(line, "%s");
	if (!at) return line;
	snprintf(w, sizeof w, "%.*s%s%s", (int)(at - line), line, name, at + 2);
	return w;
}

static const char *dive_words(const MomKnows *m) {
	int turn = (m->runs + m->beaten) % TURNS;
	if (m->hour == MOM_NIGHT) return NULL;
	if (!m->guardian) return !m->runs ? first_dive : m->won ? nest_down : again_lines[turn];
	return named((m->beaten > 1 ? second_lines : first_lines)[turn], m->guardian);
}

const char *mom_mind(const MomKnows *m, int k) {
	const char *mind[6];
	int n = 0;
	if (m->call > TOWN_CALL_NONE && m->call < (int)(sizeof calls / sizeof *calls) && calls[m->call]) mind[n++] = calls[m->call];
	if (m->copies || m->rang || m->letter || m->nap) mind[n++] = m->copies ? mom_copies : m->rang ? mom_rang : m->letter ? mom_letter : mom_nap;
	if (dive_words(m)) mind[n++] = dive_words(m);
	if (!m->seen && m->hour != MOM_NIGHT) mind[n++] = m->mailed ? front_row : mirror_line;
	else if (m->recorded) mind[n++] = kitchen_line;
	if (m->hour != MOM_NIGHT) mind[n++] = m->moved || (m->runs + m->beaten) % 2 ? watered_line : letters_line;
	return k < n ? mind[k] : NULL;
}

/* ---- all of them at the table ---- */

static const char four_plates[] = "@O There you are,Lan! It's steak!|@D I made it home for dinner!|@D ...It is dinner,right?|@O It's dinner,honey.|"
	"@L Who's the fourth plate for?|@O For MegaMan,of course.|@M ...Thanks,Mom.";
static const char five_plates[] = "@O There you are,Lan! It's steak!|@D I made it home for dinner!|@L ...Five plates?|@O Your father said BOTH of them.|"
	"@M He's still up at the lab,Mom...|@O Then your father can carry it up there.|@D ...Yes,dear.";
/* (the last to come home has a place, too, and he hears of what he did) */
static const char six_plates[] = "@L ...SIX plates!?|@O For Unknown,of course.|@O Your father got you a sitter.|@O To the wrong house.|"
	"@D? ......|@O Eat your steak,dear.";
static const char *const dinner_lines[] = {
	"@L Dad!? What happened?|@D Nothing! I just came home!|@O I put it on the calendar.",
	"@L Dad! You're home!|@D I was in the neighborhood.|@L You LIVE here!",
	"@O Look who found the house!|@D It's bigger than I remember.|@O You were here on Sunday,honey." };
static const char cake_dinner[] = "@O Just in time,Lan! There's cake!|@D I came home for the cake!|@L And for us!|@D ...And for you!";
static const char *const late_lines[] = {
	"@O You ate all your carrots.|@O Something big is coming,isn't it?|@L ...How did you know!?|@O I'm your mother.",
	"@O Come home in one piece,you two.|@M We will,Mom!" };
static const char *const husband_lines[] = {
	"@D This is delicious!|@D I want to measure it.|@O Eat it,honey.",
	"@D My PET's right here,just in case.|@O Not at the table.|@D ...Yes,dear." };

/* The morning he is home, too, asked how they were */
static const char *const breakfast_lines[] = {
	"@D+ How were they,Lan?|@L ...Black.|@D The next ones will be better!",
	"@D+ Unknown just called. \"Is it breakfast?\"|@L What did you say?|@D+ ...\"It is.\"" };
const char *mom_breakfast_words(int nth) { return breakfast_lines[nth % 2]; }

const char *mom_dinner_words(const MomKnows *m, bool first) {
	if (m->five) return five_plates;
	if (m->six) return six_plates;
	if (first) return four_plates;
	return m->december ? cake_dinner : dinner_lines[m->runs % (int)(sizeof dinner_lines / sizeof *dinner_lines)];
}

const char *mom_late_words(int nth) { return late_lines[nth > 0]; }
const char *mom_husband_words(int nth) { return husband_lines[nth % 2]; }

/* ---- unasked ---- */

const char mom_calls[] = "@O Laaan! Come downstairs!|@L Coming,Mom!";
const char mom_keynote[] = "@O Lan! I was in the front row!|@L You told Dad it was evening.|@O Well,somebody had to.|"
	"@L And then he said \"homework\"!|@L In front of everybody!|@O Oh,that?|@O That was my idea.";
const char mom_dinner_calls[] = "@O Laaan! Dinner!|@L Coming!";
const char mom_running[] = "@O No running in the house!|@L Sorry,Mom!";
const char mom_fridge[] = "@O I can hear the fridge,Lan!|@L ...How!?";
const char mom_pan[] = "@O Lan! Don't touch that pan!|@L I'm just looking!";

const char mom_recording[] = "@L Dad's on TV!|@M Does he know what time it is yet?";
