/* dream_words.h. What he mumbles is the scene's own (camp_words.c), and
 * tests/test_dream.c holds the two together. */
#include "dream_words.h"

#include "director_home.h"
#include "friends.h"
#include "story.h"

const char dream_land_name[] = "DREAM LAND";

static const struct { const char *title, *mumble; } dreams[CAMP_SCENES] = {
	[CAMP_OPENING] = { "Five more minutes", "@Z ...Which one's mine?|@M Which one of WHAT,Lan?" },
	[CAMP_FELL] = { "No signal", "@Z ...He's home! He's safe!|@M Who is? ...You're in BED,Lan." },
	[CAMP_FIRST_HOME] = { "One again", "@Z Just one!!|@M One what? ...Pancake?" },
	[CAMP_LATE] = { "Late again", "@Z ...They both are.|@M Both are WHAT,Lan?" },
	[CAMP_WINDOW] = { "At the window", "@Z ...It's a nice window.|@M It IS a nice window." },
	[CAMP_LAST_NIGHT] = { "The third time", "@Z What happens at a hundred?|@M ...A hundred WHAT? Mettaurs?" },
	[CAMP_ENDING] = { "Then who's that?", "@Z ...Then who's that?|@M It's ME,Lan. Who else?" },
	[CAMP_DUST] = { "Dust", "@Z Use the other sleeve!|@M What's wrong with THIS one?" },
	[CAMP_FOR_FRIEND + FRIEND_ROLL] = { "Somebody who'll wait", "@Z He hung up again!|@M On YOU? Who'd do that?" },
	[CAMP_FOR_FRIEND + FRIEND_GUTS] = { "I know a club", "@Z ...I know a club.|@M Is it one for homework?" },
	[CAMP_FOR_FRIEND + FRIEND_GLIDE] = { "Who drew that map?", "@Z ...Who drew that map?|@M Not me! I use a ruler." },
	[CAMP_FOR_FRIEND + FRIEND_MICK] = { "We're here to help", "@Z HEY!! WE'RE HERE TO HELP!!|@M Then help me wake you up!" },
	[CAMP_FOR_FRIEND + FRIEND_TAB] = { "Almost home", "@Z Keep walking! You're almost home!|@M You ARE home,Lan." },
	[CAMP_TWO_SIGNALS] = { "Two signals", "@Z But they're both MegaMan!|@M ...Which one's nicer?" },
	[CAMP_ONE_MOVES] = { "The second one", "@Z ...He's looking for someone.|@M For me? I was right here!" },
	[CAMP_CALLING] = { "Calling", "@Z What's he doing there?|@M Waiting for you to get up!" },
	[CAMP_HE_IS_HOME] = { "He's home", "@Z ...Everything's so heavy up here.|@M That's your BLANKET,Lan." },
	[CAMP_TYPED] = { "What he told it", "@Z SOMEBODY's got to be down there!|@M ...Under your bed?" },
	[CAMP_ALBUM] = { "Everywhere we've been", "@Z It's bait! ALL of it!|@M ...Not the pancakes!" },
	[CAMP_RISES] = { "It's coming up", "@Z It's on 31! ...30!|@M You're counting backwards,Lan." },
	[CAMP_STOPPED] = { "Five in the morning", "@Z One word,Dr.Hikari.|@M ...That's a GREAT Chaud,Lan." },
	[CAMP_DOOR] = { "At the door", "@Z ...Leave it open.|@M The window? It's COLD out!" },
	[CAMP_DREW] = { "What it drew", "@Z ...Then mine's MINE!!|@M Nobody's taking it,Lan." },
	[CAMP_BREAKFAST] = { "Is it breakfast?", "@Z It's smoking,honey.|@M ...HONEY!?" },
	[CAMP_SHH] = { "Which one?", "@Z Shh.|@M I didn't say ANYTHING!" },
};

static bool known(int scene) { return scene > CAMP_NONE && scene < CAMP_SCENES; }

const char *dream_title(int scene) { return known(scene) ? dreams[scene].title : ""; }

const char *dream_mumble(int scene) {
	return known(scene) ? dreams[scene].mumble : "@Z ...Twenty-one Mettaurs...|@M You count VIRUSES!?";
}

const char dream_told_by[] = "@M Your PET was on all that time,Lan.|" "@L Huh? Who called?|" "@M Nobody. ...Unknown.|" "@L ...It tells me STORIES!?";

const char *bed_words(int hour) {
	switch (hour) {
	case HOME_MORNING: return "@M You got up an HOUR ago,Lan.|@L ...Five more minutes.";
	case HOME_EVENING: return "@M Tired,Lan?|@L ...Five more minutes.";
	case HOME_NIGHT: return "@M Big day tomorrow,Lan.|@L ...Five more minutes.";
	default: return "@M Lan. It's the middle of the DAY.|@L ...Five more minutes.";
	}
}

const char bed_question[] = "Take a nap?\n";
const char bed_just_up[] = "@M You JUST got up,Lan!";
