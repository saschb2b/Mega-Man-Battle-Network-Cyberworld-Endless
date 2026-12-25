/* camp_words.h. The voices are docs/voice/rules.md's: a box is a breath,
 * and no one here says what is going on, only what they see. */
#include "camp_words.h"

#include <stdio.h>

#include "camp.h"
#include "camp_dreamt.h"
#include "dream_land.h"
#include "dream_words.h"
#include "run.h"
#include "save.h"
#include "season.h"

static const char *const said[CAMP_LINES] = {
	[SAY_BREAKFAST] = "@F Go home,Doctor! You promised your boys breakfast.|" "@D+ ...Five more minutes.",
	[SAY_DOCTOR] = "@S DOCTOR!!!",
	[SAY_TWO_AREAS] = "@S There's two of them!|" "@F With the same name!?|" "@D? ...That can't be right.",
	[SAY_SAME_PROGS] = "@D? Same Mr.Progs...",
	[SAY_SAME_WARPS] = "@D? ...Same warps...",
	[SAY_PATHS] = "@D? ...The paths won't hold still.",
	[SAY_SENDING] = "@S My Navi's right there! I'll send him in!",
	[SAY_KEEP_OUT] = "@D! NO! Keep him out!!",
	[SAY_ANSWER] = "@S Hey! Say something!",
	[SAY_HES_OUT] = "@F There! He's out!|" "@S Don't scare me like that!",
	[SAY_MADE_IT] = "@1 Sir! I made it out!",
	[SAY_WHICH] = "@S ...Which one's mine?",
	[SAY_I_AM] = "@1 I am,sir!",
	[SAY_CUT_IT] = "@D! Cut the line!!",
	[SAY_NO] = "@S NO! He's still in there!!",
	[SAY_ON_THE_FLOOR] = "@F DOCTOR!!",
	[SAY_ALL_RIGHT] = "@D~ ...I'm all right.",
	[SAY_ALL_DARK] = "@F The whole city's dark...",
	[SAY_TOOK_HIM] = "@S ...It took them both.",
	[SAY_GET_BACK] = "@D? We'll get him back.|" "@S How!? It'll copy anyone we send!",
	[SAY_SAME_NAME] = "@F L.Hikari... L.Hikari...|" "@F It's the same name every time!|" "@S Hikari!? Doctor,is that YOU?",
	[SAY_MY_SON] = "@D? ...My son. He's in sixth grade.|" "@S SIXTH GRADE!?",
	[SAY_HIS_NAVI] = "@F But it'll copy his Navi,too!",
	/* (as the man had to; the crew asks it for him in SAY_BOTH_BACKUPS) */
	[SAY_WONT_ASK] = "@D+ ...Lan won't have to ask which one's his.",

	/* (what his dad says in the evening, too) */
	[SAY_WAKE_UP] = "@M Lan! Wake up! It's your dad!",
	[SAY_FIVE_MORE] = "@Z ...Five more minutes...",
	[SAY_LAN] = "@M LAN!!!",
	[SAY_IT_IS_SIX] = "@L! I'M UP!! ...Is it breakfast?|" "@D+ ...Not today,Lan.",
	[SAY_COPYING] = "@D? Something's copying the Net. It's got one of our Navis.",
	[SAY_EVERYONE] = "@M It's all over the boards! They call it the Endless Net!|" "@D? Its paths never stay the same.",
	/* (SAY_REACH_IT names how deep: camp_line) */
	[SAY_LEAVE_IT] = "@L Leave it to us,Dad!",
	[SAY_WHAT_STAYS] = "@L Can we keep the chips we find!?|" "@D? They vanish after a dive. The Zenny,too.|" "@M Our Library keeps their data,though!|"
		"@D+ ...Stay close,you two.",
	[SAY_FROM_PC] = "@M Let's jack in from your PC,Lan!",

	[SAY_ONE_AGAIN] = "@F Doctor! There's only one again!",
	[SAY_HES_HOME] = "@S My Navi! He's home!|" "@F ...Just one of him?|" "@S Just one!!",
	[SAY_MY_BOYS] = "@D+ ...That's my boys.",
	/* (one of the two it had is home: which one, nobody there can say) */
	[SAY_NOBODY_THERE] = "@S He says nobody was in there!",
	[SAY_WHICH_SAYS] = "@F ...Which one says that?|" "@S ......",
	[SAY_LET_GO] = "@S It let go of CentralArea!|" "@F That's good... right?",
	[SAY_WHAT_NOW] = "@D? Then what's it copying now?",
	[SAY_CHAUD] = "@D? Chaud? It's Dr.Hikari.|" "@C ...ProtoMan's already on his way.|" "@D? Don't tell Lan I asked.|" "@C I wasn't going to.",

	[SAY_GO_HOME] = "@F Go home,Doctor. I'll call you.|" "@D+ ...Five more minutes.",
	/* (on a run that has come this far in a day it was that morning: first_time) */
	[SAY_YESTERDAY] = "@F You said that yesterday.",
	[SAY_ONE_NIGHT] = "@D? It copied a whole area in one night...",
	[SAY_ALL_DAY] = "@D? This one's taken it all day.",
	/* (home, and nobody there is to worry; then the first of Lan's friends) */
	[SAY_LATE_AGAIN] = "@D~ It's me. I'll be late again.",
	[SAY_HES_FINE] = "@D+ ...He's fine. They both are.",
	[SAY_MAYL] = "@D? Mayl? It's Lan's dad.",
	[SAY_A_MINUTE] = "@D? ...Do you have a minute?",
	/* (and at home, that same evening) */
	[SAY_HOME_YET] = "@L ...Is Dad home yet?",
	[SAY_NOT_YET] = "@M Not yet. Go to bed,Lan.",
	[SAY_NOT_WAITING] = "@L I'm not waiting for him!",
	[SAY_NOT_TIRED] = "@L ...I'm just not tired.",
	[SAY_GOOD_NIGHT] = "@M ...Good night,Lan.",

	[SAY_BACKUP] = "@D? Is MegaMan's backup ready?|" "@S Ready!",
	[SAY_CHECK_AGAIN] = "@D? ...Check it again.",
	[SAY_THIRD_TIME] = "@F That's the third time,Doctor.",
	[SAY_HUNDRED] = "@S What happens at a hundred?",
	[SAY_FIRST] = "@D? ...Lan'll be there first.",
	/* (told to go home since four that first morning; Lan finds him there: mom_words.c) */
	[SAY_DINNER] = "@D+ ...I'm going home for dinner.",
	[SAY_NEVER_HOME] = "@S He never goes home.|" "@F ...I know.",

	[SAY_GONE] = "@F MegaMan's signal is gone!!|" "@D! Run the backup!!",
	/* (at the other end of the line) */
	[SAY_NO_ANSWER] = "@L ...MegaMan?",
	[SAY_HOW_HOME] = "@M ...Lan? How'd I get home?",
	[SAY_NOT_AGAIN] = "@L ...Don't EVER do that again.",
	[SAY_HOME_SAFE] = "@S ...He's home! He's safe!",
	[SAY_GOOD] = "@D~ ......Good.",
	[SAY_MOVED] = "@F Doctor... It moved when he fell.",
	[SAY_NOTHING] = "@D? ......",

	[SAY_IT_STOPPED] = "@S It's stopped!!|" "@F They did it,Doctor!!",
	[SAY_SLEEP] = "@D+ Go home,everyone. Get some sleep.|" "@F You too,Doctor!",
	/* (he told them dinner was on him, out on the map: final_words) */
	[SAY_IS_HE_THERE] = "@D? Lan? Is MegaMan there with you?|" "@L! Huh? He's right here!|" "@M Hi,Dad! Your dinner's getting cold!|"
		"@D~ ...Start without me.",
	[SAY_WHO] = "@D? ...Then who's that?",
	[SAY_HEAR_ME] = "@E ...Lan?|" "@E Can you hear me?",
	[SAY_GROWL] = "@B Grrrrrr......",

	[SAY_TWO_SIGNALS] = "@S Two signals,Doctor.|" "@F But they're both MegaMan!",
	[SAY_TELL_THEM] = "@S Shouldn't you tell them?",
	[SAY_WHEN_SURE] = "@D~ ...When I'm sure.",
	[SAY_SECOND_MOVES] = "@S The second one's moving!|" "@F Is it running away?",
	[SAY_LOOKING] = "@D? ...No. He's looking for someone.",
	[SAY_LOOKS_FOR_HIM] = "@S ...Then what's looking for HIM?",

	/* (nobody there makes anything of it, and nobody says what it is) */
	[SAY_COME_OFF] = "@S It won't come off.|" "@F Use the other sleeve!",
	[SAY_NEW_GLASS] = "@S I put in new GLASS,and it's still there!|" "@F Then it's dust.",
	[SAY_DUST] = "@S Dust that grows when nobody's looking?|" "@F ...Then keep looking.",
	[SAY_BIGGER] = "@S ...It's bigger.|" "@F It is NOT.",

	[SAY_ALREADY] = "@F He's down,Doctor!|" "@D! The backup!|" "@S It's already running!",
	[SAY_WHO_STARTED] = "@F ...Who started it?",
	/* (or it is the first they see of a second signal: first_time) */
	[SAY_STANDS] = "@F Doctor. The other one's stopped walking.|" "@S That's where MegaMan fell!",
	[SAY_WHAT_FOR] = "@S What's he doing there?",
	[SAY_CALLING] = "@D? ...Calling.",
	/* (the question Lan never has to ask: SAY_WONT_ASK) */
	[SAY_BOTH_BACKUPS] = "@D? Get the backup ready.|" "@S ...Which one's Lan's?",
	[SAY_BOTH_HOME] = "@D+ ...Both. They're both coming home.",

	[SAY_AT_LANS] = "@F Both signals are at Lan's,Doctor!|" "@S BOTH of them!?",
	[SAY_HERE_HE_COMES] = "@L Dad! Here he comes!",
	/* (BN6's: a machine a Navi can walk about in) */
	[SAY_A_BODY] = "@S A CopyBot?|" "@D+ He'll need a body.",
	[SAY_HEAVY] = "@E Whoa!|" "@E ...Everything's so heavy up here.",
	[SAY_HIS_NAME] = "@S Doctor... What do we call him?|" "@D+ MegaMan.|" "@F And the other one?|" "@D+ ...MegaMan.",
	[SAY_STILL_DAD] = "@E ...Can I still say Dad?|" "@D+ What else would you say?",
	[SAY_REMEMBERS] = "@D? What do you remember?|" "@E Everything he does.|" "@E Then I was falling. For a long time.",
	[SAY_THAT_BATTLE] = "@E And then the battle you lost was all around me.",
	[SAY_SINCE_WHEN] = "@L ...Since WHEN did you know,Dad!?|" "@D~ ...Since the Nest.",
	[SAY_SAY_SO] = "@L Next time just SAY so!|" "@D+ ...I will.",
	[SAY_WHO_COPIES] = "@D? Who's copying everything down there?|" "@E ...The core.|" "@D? And who's in there?",
	[SAY_LOOKED] = "@E ...Nobody. I looked.",

	/* (what he said before anything else in the opening, and she to him: we stand behind him this time) */
	[SAY_SOMEBODY] = "@S Nobody!? SOMEBODY's got to be down there!",
	[SAY_OF_MINE] = "@D? ...It has something of mine.",
	[SAY_PROMISED] = "@F Go home,Doctor! You promised your boys breakfast.",
	[SAY_FIVE_MINUTES] = "@D+ ...Five more minutes.",
	[SAY_WATCH_HIM] = "@D? I was still telling it what to do.|" "@D? ...Then it was gone.",
	[SAY_TOOK_YOURS] = "@S It took yours,too!?",
	/* (SAY_WHO_STARTED: each of the two has thought it was the other) */
	[SAY_WHO_STARTS] = "@D? ...Who keeps starting the backup?",
	[SAY_SHE_DOES] = "@S SHE does!",
	[SAY_HE_DOES] = "@F HE does!",

	[SAY_EVERYWHERE] = "@M Lan! That's everywhere we've ever BEEN!",
	[SAY_HIS_LOG] = "@D+ ...Your log. I kept all I could.",
	[SAY_ACDC] = "@L Look! ACDC Area! We used to live there!",
	[SAY_GREY_PAGE] = "@F What's this grey page?",
	/* (nobody answers him) */
	[SAY_NOT_MY_LOG] = "@M ...That's not from MY log.",
	/* (call_words.c: he was thanked for it, and said so) */
	[SAY_SENT_US] = "@L And you even sent us a Mr.Prog,Dad!",
	[SAY_DID_NOT_SEND] = "@D~ ...I didn't send him,Lan.",
	[SAY_YOU_SAID] = "@L You said \"You're welcome\"!",
	[SAY_BAIT] = "@S It's bait! ALL of it!",
	[SAY_PATCHES_UP] = "@F ...What kind of bait patches you up?",

	/* (it says what the man called after his Navi that night: SAY_HES_OUT) */
	[SAY_IT_MOVES] = "@S It's moving! It's on 31! ...30!",
	[SAY_SCARE_ME] = "@V Don't scare me like that!",
	[SAY_THATS_ME] = "@S ...That's ME! I said that! That night!",
	[SAY_ONE_AREA] = "@F That night it had ONE area.|" "@S ...And the whole city went dark.",
	[SAY_HOW_MANY] = "@F How many has it got NOW?",
	[SAY_SHUT_IT_OFF] = "@S Shut it off! The backup,ALL of it!|" "@D! NO! It's all that brings him home!",
	[SAY_WANTS_ME] = "@E ...It wants me. I'll go back. It'll stop.",
	[SAY_NOT_ALONE] = "@D~ Nobody goes back down alone.",

	/* (the two of them, while Lan is asleep) */
	[SAY_IS_LAN_UP] = "@E MegaMan? Is Lan up yet?|" "@M Lan? Never. ...What's wrong?",
	[SAY_LET_IT] = "@E If it wants me... let it.|" "@M No way. Who'd I share him with?",
	/* (SAY_IT_STANDS says on which layer: camp_line. And Dad says so, as he promised) */
	[SAY_THE_WORD] = "@C One word,Dr.Hikari. And the line's cut.|" "@D! Not yet!",
	[SAY_ASK_IT] = "@L Then let's go ask it!|" "@M ...At FIVE in the morning!?|" "@L It's up,too!",

	/* (SAY_CUT_IT and SAY_NO of that first night, the other way round) */
	[SAY_AT_THE_DOOR] = "@S It's at the door!! With ALL of it!",
	[SAY_LIKE_THAT_NIGHT] = "@F The lights,Doctor! Just like that night!",
	[SAY_CUTTING_IT] = "@S I'm cutting the line!!",
	[SAY_LEAVE_OPEN] = "@D! NO!!|" "@D~ ...Leave it open.",
	[SAY_SORRY_LATE] = "@D~ ...Sorry I'm late.",
	/* (as he said it himself, of MegaMan's first deletion: SAY_HOME_SAFE, SAY_GOOD) */
	[SAY_I_HEAR_YOU] = "@V ...Can you hear me?|" "@D+ I hear you.|" "@D+ ...He's home. He's safe.",
	[SAY_ITS_GOOD] = "@V ......Good.",
	/* (SAY_LOOKED, word for word) */
	[SAY_YOUR_LAMP] = "@F Doctor... Who left your lamp on?|" "@E ...Nobody. I looked.",

	/* (that night a third time: SAY_WHICH, SAY_I_AM and SAY_CUT_IT, as it was there for them) */
	[SAY_IT_DRAWS] = "@F It's drawing! That's us!|" "@F ...Who's missing?",
	[SAY_WAS_ASLEEP] = "@M ...Me. I was asleep at Lan's.",
	[SAY_OLD_HOUSE] = "@L That's our OLD house! We MOVED,Dad!",
	[SAY_ADDRESS] = "@D~ ...I never changed the address.",
	[SAY_THAT_WAS_YOU] = "@S The second one... That was YOU!?",
	[SAY_IT_IS_SIR] = "@V I am,sir!",
	[SAY_MINES_MINE] = "@S ...Then mine's MINE!!",
	[SAY_SHUT_THE_DOOR] = "@D~ ...It was at the door. And I shut it.",
	[SAY_IS_THAT_IT] = "@L What's that? Is that Unknown,too?",
	[SAY_NOT_UNKNOWN] = "@E ...That's not Unknown.",

	/* (the first words of the game, and who has them by heart) */
	[SAY_THE_TOWN] = "@F What did the town say,Doctor?|" "@D~ I told them I'm sorry.|" "@D+ ...One lady asked if it could do it again.",
	[SAY_HER_LINE] = "@V Go home,Doctor! You promised your boys breakfast.|" "@F ...That's MY line.|" "@D+ ...Five more minutes.",
	[SAY_LOOK] = "@F ...Look.",
	[SAY_LIGHTS_ON] = "@F UNKNOWN!! Lights ON!",
	[SAY_IM_GOING] = "@D+ ...I'm going. I'm going.",
	[SAY_IN_THE_KITCHEN] = "@M LAN!!! He's in the KITCHEN!",
	[SAY_IM_UP] = "@L! I'M UP!!",
	[SAY_ITS_SMOKING] = "@O It's smoking,honey.|" "@D? ...Is it supposed to?",
	[SAY_IS_IT_BREAKFAST] = "@L ...Is it breakfast?",
	[SAY_IT_IS] = "@D+ ...It is,Lan. Sorry I'm late.",
	[SAY_OVERSLEPT] = "@L ...You're not. I overslept!",

	[SAY_ASLEEP] = "@S ...Is it asleep?|" "@E Shh. ...Yeah.",
	[SAY_WHICH_ONE] = "@S ...Which one?",

	/* (who's lost, and what his team tried: the friend it takes is the one
	 * he calls next, duty_words.c) */
	[SAY_FOR_ROLL] = "@F He hung up again!|" "@S That's nine so far!|" "@D? ...We need someone who'll wait.",
	[SAY_FOR_GUTS] = "@F There's viruses on both sides of him!|" "@S Who'd go THAT deep for a stranger?|" "@D+ ...I know a club.",
	[SAY_FOR_GLIDE] = "@S Three Navis walked in a circle!|" "@F They followed our map.|" "@D? ...Who drew that map?|" "@S You did,Doctor.",
	[SAY_FOR_MICK] = "@S HEY!! WE'RE HERE TO HELP!!|" "@F ...They hid again.|" "@D? ...I wonder why.",
	[SAY_FOR_TAB] = "@S Keep walking! You're almost home!|" "@F She can't take another step.|" "@D? ...Then we'll go to her.",
	/* (SAY_COME_OFF: "Use the other sleeve!") */
	[SAY_CAME_OFF] = "@S It came OFF!|" "@F ...Which sleeve?",
	[SAY_OTHER_SLEEVE] = "@S The OTHER one!!",
};

/* What is only said the first time: of a backup nobody has needed yet, and
 * of a signal and a number nobody at the lab has seen before. NULL: `said`
 * has it */
static const char *first_time(int line) {
	switch (line) {
	case SAY_YESTERDAY: return camp_never_fell() ? "@F You said that this morning." : NULL;
	case SAY_BACKUP: return camp_never_fell() ? "@D? Is MegaMan's backup ready?|@S Ready! ...We've never tried it." : NULL;
	case SAY_GONE: return camp_never_fell() ? "@F MegaMan's signal is gone!!|@D! Run the backup!!|@S It's never been used!|@D! RUN IT!!" : NULL;
	case SAY_MOVED: return camp_knew(CAMP_FIRST_HOME) ? NULL : "@F Doctor... That wasn't there before he fell.";
	case SAY_STANDS: return camp_knew(CAMP_TWO_SIGNALS) ? NULL : "@F Doctor! There's a second signal!|@S It's MegaMan,too!|@F ...It's right where he fell.";
	default: return NULL;
	}
}

/* The call to Chaud goes by whether Lan has heard from him yet, and the
 * Nest is as far down as the run's; and Lan's first look out of the window
 * in December is the scene's, where it stands for the town's first words
 * (docs/game/seasons/december.md) */
const char *camp_line(int line) {
	static char words[160];
	const char *first = first_time(line);
	if (first) return first;
	if ((line == SAY_CAME_OFF || line == SAY_OTHER_SLEEVE) && !camp_story_clean()) return NULL;
	if (line == SAY_MUMBLES) return dream_mumble(dream_land_last());
	if (line == SAY_TOLD_BY) return dream_land_last() && camp_story_told_by() ? dream_told_by : NULL;
	if (line == SAY_REACH_IT) {
		snprintf(words, sizeof words, "@D? We can see %d layers down. It has a Nest there.|@D? I need you two to reach it.",
			run.mode == RUN_SHORT || camp_dreamt() ? SHORT_LAYERS : CYCLE_LAYERS);
		return words;
	}
	if (line == SAY_IT_STANDS) {
		snprintf(words, sizeof words, "@D? Something came up last night,Lan.|@D? It's on layer %d.|@L What's it doing?|@D? ...Standing there. Like it's waiting.",
			camp_stands_on());
		return words;
	}
	if (line == SAY_FROM_PC && run_season() == SEASON_DECEMBER) return "@L Whoa! MegaMan,it's snowing!|@M Hehe. To your PC,before you catch a cold!";
	if (line == SAY_CHAUD && (profile.heard & HEARD_CHAUD))
		return "@D? Chaud? How's he doing down there?|@C ...He talks too much.|@D+ Is that good?|@C ...It's not bad.";
	return line >= 0 && line < CAMP_LINES && said[line] ? said[line] : "...";
}

static const char *const read[CAMP_READS] = {
	[READ_AREA] = "CENTRAL AREA 1", [READ_NAVI] = "NAVI", [READ_MADE] = "MADE", [READ_YEARS] = "YEARS AGO", [READ_PROGS] = "MR.PROGS",
	[READ_WARPS] = "WARPS", [READ_PATHS] = "PATHS", [READ_FILES] = "CLOSED FILES", [READ_SIGNED] = "L.Hikari", [READ_PAIR] = "L.HIKARI",
	[READ_FIRST_HOUR] = "4:12 A.M.", [READ_THAT_NIGHT] = "The night it all began...", [READ_NO_END_YET] = "The night it didn't end...",
	[READ_SIX] = "6:00 A.M.", [READ_NAME] = "MEGAMAN", [READ_ENDING] = ".EXE", [READ_SIGNAL] = "MEGAMAN.EXE", [READ_LOST] = "NO SIGNAL",
	[READ_NEW] = "NEW HELPER", [READ_NAME_OF] = "NAME", [READ_TELL] = "TELL IT WHAT TO DO", [READ_LISTENS] = "LISTENING", [READ_THINKS] = "THINKING", [READ_STARTS] = "STARTED",
	[READ_WATCH] = "Please watch over MegaMan.|", [READ_BRING] = "If he's lost,bring him home.|", [READ_THIRD] = "When he's home,",
	[READ_REST] = "come home.", [READ_DONE] = "DONE", [READ_FIVE] = "5:00 A.M.",
	[READ_NIGHT] = "|Good night.", [READ_ASLEEP] = "ASLEEP",
	[READ_STARTED] = "BACKUP", [READ_BY] = "STARTED BY",
	[READ_NO_END] = "--", [READ_UNKNOWN] = "UNKNOWN", [READ_ITS_NAME] = "UNKNOWN.EXE", [READ_THE] = "THE", [READ_ENDLESS] = "ENDLESS NET", [READ_SKIP] = "SKIP", [READ_CAMP] = "Dad's lab", [READ_DREAMS] = "Dream Land",
};

const char *camp_word(int word) {
	return word >= 0 && word < CAMP_READS && read[word] ? read[word] : "";
}

const char *camp_file(int k) {
	static const char *const files[CAMP_FILES] = { "WWW", "Gospel", "Alpha", "Asteroid", "Nebula" };
	return k >= 0 && k < CAMP_FILES ? files[k] : "";
}
