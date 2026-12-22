/* camp_words.h. The voices are docs/voice/rules.md's: a box is a breath,
 * and no one here says what is going on, only what they see. */
#include "camp_words.h"

#include <stdio.h>

#include "friends.h"
#include "run.h"
#include "save.h"
#include "season.h"

static const char *const said[CAMP_LINES] = {
	[SAY_SEALED] = "@S CentralArea's sealed!|@W We did it,Doctor!",
	[SAY_COUNT] = "@D ...Count them again.|@S Count what?",
	[SAY_TWO] = "@S Huh!? There's two of it!|@W But we sealed it!",
	[SAY_SEAL_TOO] = "@D It copied the seal,too.",
	[SAY_SEND_WHAT] = "@S Then what do we send in?",
	[SAY_NOT_COPY] = "@D ...Something it can't copy.",
	[SAY_SAME_NAME] = "@W The same name,every time!|@S An Official,Doctor?",
	[SAY_SIXTH] = "@D ...He's in sixth grade.|@S SIXTH GRADE!?",
	[SAY_HIS_NAVI] = "@W But it'll copy his Navi!",
	[SAY_NOT_THOSE] = "@D Not those two.",

	/* (what his dad says in the evening, too) */
	[SAY_WAKE_UP] = "@M Lan! Wake up! It's your dad!",
	[SAY_FIVE_MORE] = "@Z ...Five more minutes...",
	[SAY_LAN] = "@M LAN!!!",
	[SAY_IT_IS_SIX] = "@L I'M UP!! ...Dad? It's six in the morning!|@D ...Is it?",
	[SAY_COPYING] = "@D Something under town is copying the Net.",
	[SAY_EVERYONE] = "@M The Endless Net!? Everyone's talking about it!|@D Its paths change every time you jack in.",
	/* (SAY_REACH_IT names how deep: camp_line) */
	[SAY_LEAVE_IT] = "@L Leave it to us,Dad!",
	[SAY_WHAT_STAYS] = "@D Chips and Zenny from there vanish after a dive.|@D Your PET's Library keeps every chip's data,though.|@D ...Stay close,you two.",
	[SAY_FROM_PC] = "@M Let's jack in from your PC,Lan!",

	[SAY_ONE_AGAIN] = "@W Doctor! There's only one again!|@S They did it!!",
	[SAY_MY_BOYS] = "@D ...That's my boys.",
	[SAY_STOPPED] = "@S It's stopped copying the Net.|@W That's good... right?",
	[SAY_WHAT_NOW] = "@D Then what's it copying now?",
	[SAY_CHAUD] = "@D Chaud? It's Dr.Hikari.|@C ...ProtoMan's already on his way.|@D Don't tell Lan I asked.|@C I wasn't going to.",

	[SAY_GO_HOME] = "@W Go home,Doctor. I'll call you.|@D ...Five more minutes.",
	[SAY_YESTERDAY] = "@W You said that yesterday.",
	[SAY_ONE_NIGHT] = "@D A whole area took it one night...",
	[SAY_ALL_DAY] = "@D This one's taken it all day.",
	[SAY_ASK] = "@D It's me. I'll be late again.",
	[SAY_THANKS] = "@D ...He's fine. They both are.",

	[SAY_BACKUP] = "@D Is the backup ready?|@S Ready!",
	[SAY_CHECK_AGAIN] = "@D ...Check it again.",
	[SAY_THIRD_TIME] = "@W That's the third time,Doctor.",
	[SAY_HUNDRED] = "@S What happens at a hundred?",
	[SAY_FIRST] = "@D ...Lan'll be there first.",

	[SAY_GONE] = "@W MegaMan's signal is gone!!|@D Run the backup.",
	[SAY_HOME_SAFE] = "@S ...He's home! He's safe!",
	[SAY_GOOD] = "@D ......Good.",
	[SAY_MOVED] = "@W Doctor... It moved when he fell.",
	[SAY_NOTHING] = "@D ......",

	[SAY_IT_STOPPED] = "@S It's stopped!!|@W They did it,Doctor!!",
	[SAY_SLEEP] = "@D Go home,everyone. Get some sleep.|@W You too,Doctor!",
	/* (he told them dinner was on him, out on the map: final_words) */
	[SAY_IS_HE_THERE] = "@D Lan? Is MegaMan there with you?|@L Huh? He's right here!|@M Hi,Dad! Your dinner's getting cold!|@D ...Start without me.",
	[SAY_WHO] = "@D ...Then who's that?",
	[SAY_HEAR_ME] = "@E ...Lan?|@E Can you hear me?",
	[SAY_GROWL] = "@B Grrrrrr......",

	[SAY_TWO_SIGNALS] = "@S Two signals,Doctor.|@W But they're both MegaMan!",
	[SAY_TELL_THEM] = "@S Shouldn't you tell them?|@D ...When I'm sure.",
	[SAY_SECOND_MOVES] = "@S The second one's moving!|@W Is it running away?",
	[SAY_LOOKING] = "@D ...No. He's looking for someone.",
	[SAY_THEN_WHAT] = "@W It's not copying any more.|@S Then what's it doing?",
	[SAY_CALLING] = "@D ...Calling.",
	[SAY_BOTH_HOME] = "@D Get the backup ready.|@S For which one?|@D ...Both. They're both coming home.",

	/* (who's lost, and what his team tried: the friend it takes is the one
	 * he calls next, duty_words.c) */
	[SAY_FOR_ROLL] = "@W He hung up again!|@S That's nine tonight!|@D ...We need someone who'll wait.",
	[SAY_FOR_GUTS] = "@W There's viruses on both sides of him!|@S Who'd go THAT deep for a stranger?|@D ...I know a club.",
	[SAY_FOR_GLIDE] = "@S Three Navis walked in a circle!|@W They followed our map.|@D ...Who drew that map?|@S You did,Doctor.",
	[SAY_FOR_MICK] = "@S HEY!! WE'RE HERE TO HELP!!|@W ...They hid again.|@D ...I wonder why.",
	[SAY_FOR_TAB] = "@S Keep walking! You're almost home!|@W She can't take another step.|@D ...Then we'll go to her.",
};

/* Two calls go by who Lan has met: Chaud, once he has called himself, and
 * Mayl where the friends' preview is on (docs/game/netcafe.md). The Nest is
 * as far down as the run's; and Lan's first look out of the window in
 * December is the scene's, where it stands for the town's first words
 * (docs/game/seasons/december.md) */
const char *camp_line(int line) {
	static char words[160];
	if (line == SAY_REACH_IT) {
		snprintf(words, sizeof words, "@D There's a Nest,%d layers down. It's in there.|@D I need you two to reach it.",
			run.mode == RUN_SHORT ? SHORT_LAYERS : CYCLE_LAYERS);
		return words;
	}
	if (line == SAY_FROM_PC && run_season() == SEASON_DECEMBER) return "@L Whoa! MegaMan,it's snowing!|@M Hehe. To your PC,before you catch a cold!";
	if (line == SAY_CHAUD && (profile.heard & HEARD_CHAUD))
		return "@D Chaud? How's he doing down there?|@C ...He talks too much.|@D Is that good?|@C ...It's not bad.";
	if (friends_enabled() && line == SAY_ASK) return "@D Mayl? It's Lan's dad.";
	if (friends_enabled() && line == SAY_THANKS) return "@D ...Do you have a minute?";
	return line >= 0 && line < CAMP_LINES && said[line] ? said[line] : "...";
}

static const char *const read[CAMP_READS] = {
	[READ_FILES] = "CLOSED FILES",
	[READ_SIGNED] = "L.Hikari",
	[READ_PAIR] = "L.HIKARI",
	[READ_FIRST_HOUR] = "4:12 A.M.",
	[READ_THAT_NIGHT] = "The night it all began...",
	[READ_SIX] = "6:00 A.M.",
	[READ_NAME] = "MEGAMAN",
	[READ_ENDING] = ".EXE",
	[READ_SIGNAL] = "MEGAMAN.EXE",
	[READ_LOST] = "NO SIGNAL",
	[READ_NO_END] = "--",
	[READ_ENDLESS] = "THE ENDLESS NET",
	[READ_SKIP] = "SKIP",
};

/* (that night is looked back on where Dad's first call was heard before
 * the scenes were there to be told) */
const char *camp_word(int word) {
	if (word == READ_THAT_NIGHT && !profile.seen_intro) return "";
	return word >= 0 && word < CAMP_READS && read[word] ? read[word] : "";
}

const char *camp_file(int k) {
	static const char *const files[CAMP_FILES] = { "WWW", "Gospel", "Alpha", "Asteroid", "Nebula" };
	return k >= 0 && k < CAMP_FILES ? files[k] : "";
}
