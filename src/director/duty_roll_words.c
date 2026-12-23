/* Everything anybody says on the night phone and around it. In a call a
 * box is up for about two seconds: six words, and as few as will do. What
 * somebody lost says here has to go with what they say when GutsMan and
 * MegaMan find them (patrol_lines.c). */
#include "duty_roll.h"

#include <string.h>

typedef struct {
	const char *breath[ROLL_VERSES - 1];   /* between two verses: first a word, then why they called */
	const char *home;                      /* in the light at last */
	const char *after;                     /* Roll, once they have hung up */
} Caller;

static const Caller callers[LOST_NAVIS] = {
	[ROLL_ROUND] = {
		{ "@N ...Hello?|@N Did I hum this already?", "@N That's the same sign again...|@R Which way did you turn?" },
		"@N Left! It's always left!|@N This time I'll go RIGHT!",
		"He's going right this time!|@M Isn't that where he came from?|...Uh-oh." },
	[ROLL_WHISPER] = {
		{ "@N ...|@N Shhh!", "@N My operator fell asleep...|@N ...waiting for me." },
		"@N I'll tiptoe home.|@R Shhh! Good night!",
		"He tiptoed off...|@M Why are we whispering?|...I don't know!" },
	[ROLL_HURRY] = {
		{ "@N Sorry! Gotta run!", "@N It's for a birthday...|@N ...I'm a little late." },
		"@N I know a shortcut!|@M Is that a good idea?",
		"There he goes!|@M How late is a little?|He'll call back! ...Later." },
	[ROLL_CRAYON] = {
		{ "@N ...Is this the cafe?|@R No,this is Roll!", "@N My map's in crayon.|@N The dragon's very good!" },
		"@N There's the red dot!|@N Now I go past the dragon!",
		"@Y Did he say DRAGON!?|@M It's a kid's map,Mayl.|...Right?" },
	[ROLL_STOPS] = {
		{ "@N Are we there yet?|@R We just started!", "@N ...How about now?" },
		"@N That wasn't far at all!|@N ...Is home far?",
		"He's on his way!|@M Are we there yet?|MegaMan!" },
	[ROLL_SINKS] = {
		{ "@N Whew...|@R Long day?", "@N I've been up since Monday.|@R MONDAY!?" },
		"@N I found a soft spot to sit!|@N ...It's moving.",
		"He found a place to sit!|@M What moves and is soft?|...He hung up." },
	[ROLL_FLASH] = {
		{ "@N Hold still!|@R We're on the PHONE!", "@N It's so dark down here.|@N Perfect for my flash!" },
		"@N Got you both! Lovely!|@M ...How?",
		"The picture's here!|@M It's all black!|She signed it,too!" },
	[ROLL_ONE_MORE] = {
		{ "@N I love this song!|@R Me,too!", "@N I came to see one layer.", "@N Just one more!", "@N ...One more?" },
		"@N OK,that's it! Really!|@N ...What's down there?",
		"He's going home!|@M Really?|Right after one more layer." },
	[ROLL_BROTHERS] = {
		{ "@N Bro? Where are you?|@N I can't see a thing!", "@N It's all dark here!|@N Hey! Here,too!" },
		"@N ...!|@N BRO!!",
		"They found each other!|@M So they're going home?|One went left,one went right." },
	[ROLL_DIVA] = {
		{ "@N La la laaa!|@R Wow! What a voice!", "@N I only sing when I'm scared." },
		"@N I'm not scared anymore!|@N ...La la laaa!",
		"What a voice!|@M She's still scared,isn't she?|Only between songs." },
	[ROLL_GROWL] = {
		{ "@N Grrr... I'm NOT humming!", "@N ...Was that too high?|@R It was beautiful!" },
		"@N Don't tell anyone,OK?|@R It's our secret!",
		"He said thank you!|@M The HeelNavi!?|...Very quietly." },
	[ROLL_GUIDE] = {
		{ "@N On your right,the dark!|@N On your left,more dark!", "@N Next,my favorite part!" },
		"@N That concludes our tour!|@N ...Where is everybody?",
		"What a lovely tour!|@M We didn't go anywhere.|He did!" },
};

const char *roll_words_breath(int who, int n) { return callers[who].breath[n]; }
const char *roll_words_home(int who) { return callers[who].home; }

/* Picking up. Somebody who hung up last time gets a warmer hello. */
const char *roll_words_hello(int calls, bool again) {
	static const char *const hello[] = {
		"@R Hello? This is Roll!", "@R Night phone! Roll here!", "@R Hi! Take your time!", "@R Hello? I'm listening!"
	};
	return again ? "@R It's you! Hi again!" : hello[calls % 4];
}

/* About to hang up. What MegaMan did for the very first caller (at the
 * reunion's `sang`, else the Sunday story) helps with this one as well. */
const char *roll_words_help(bool sang) {
	return sang ? "@R Hmm,hmm,hmmm...|@M ...Hmm,hmm!" : "@M One day Lan got up early...|@N ...Ha!";
}
const char *roll_words_stop(void) { return "@N ..."; }
const char *roll_words_dead(void) { return "@N ...!|@R They hung up...|@M We'll be right here."; }

/* ---- beside the phone ---- */

typedef struct { const char *often[4], *first, *again, *known; } Ring;
static const Ring ring = {
	.first = "Shhh! It's ringing!|@M Another lost Navi?|They only hum. So let's hum along!",
	.again = "It's the one who hung up!|@M They called back!?|They're humming louder,too!",
	.known = "Hmm,hmm... Hey!|@M I know that song!|Then you know who it is!",
	.often = {
		"MegaMan! Right on time!|@Y It's ringing again!",
		"@Y Night phone! It's for you!|For me?|@Y For both of you!",
		"Hmm,hmm,hmmm...|@M Is that a caller?|No,that's me. THIS is a caller!",
		"@Y Who's awake at this hour?|Us!|...And somebody lost."
	}
};

/* (Mr.Prog stands right behind them, his Dive Gift in hand) */
const char *roll_words_ask(bool asked, int calls, bool again, bool known, RollPrize prize) {
	static char line[320];
	const char *start = asked ? "It's still ringing!" : again ? ring.again : !calls ? ring.first : known ? ring.known : ring.often[calls % 4];
	const char *deal = asked ? "" : prize == ROLL_COMES ? "|Then I'll come with you!|@P THEN MY GIFT STAYS HERE!" : "|Then I'll come with you!|@Y Or she'll patch you up!";
	snprintf(line, sizeof line, "%s%s", start, deal);
	return line;
}

const char *const *roll_words_rows(RollPrize prize) {
	static const char *const one[] = { "Let's sing!", "Not now" }, *const two[] = { "Come along!", "Patch me up!", "Not now" };
	return prize == ROLL_COMES ? one : two;
}

/* `light` how much of it they sang together, in percent; `back` when he
 * comes for what he left with her */
const char *roll_words_tell(int who, int how, int light, bool back) {
	static char line[320];
	if (back) return how == DUTY_WELL ? "There you are!|@Y I'll take the next call. Go on!" : "No calls yet...";
	if (how != DUTY_WELL) return "They hung up...|@M Will they be OK?|They'll call again. And we'll be here!";
	const char *sang = light >= ROLL_FLAWLESS ? "We didn't miss a note!" : light >= 88 ? "We hardly missed a note!"
		: light >= 65 ? "We make a good choir!" : "We got there! Together!";
	snprintf(line, sizeof line, "%s|%s", callers[who].after, sang);
	return line;
}

DutyGift roll_words_gift(RollPrize prize) {
	if (prize == ROLL_COMES)
		return (DutyGift){ "I'm all yours,MegaMan!|@Y Bring her back in one piece!", "@M Let's go,Roll!|Hmm,hmm,hmmm...", 0 };
	return (DutyGift){ "I've been practicing!|@M Your singing?|My aim!", "Careful with my hair!", 0 };
}

const char *roll_words_patch(bool after) {
	return after ? "@M Wow! Like new!|Hum if you need me!" : "Hold still,MegaMan!|@M Hehe! That tickles!";
}

/* A small thanks: `gift` something for the way, else only a word more */
const char *roll_words_small(int how, bool after) {
	if (after) return how == DUTY_WELL ? "See you,MegaMan!" : "Next time they'll stay on!";
	return how == DUTY_WELL ? "You've got Mr.Prog's gift...|...so here's a little one from me!" : "Take this for trying!";
}

/* ---- later ---- */

const char *roll_words_news(int how, int times) {
	static const char *const well[] = {
		"Our caller was here!|@M How did you know?|They ordered in tune!",
		"That song's stuck in my head!|@M Hmm,hmm...|MegaMan! Don't start!"
	};
	if (how == DUTY_WELL) return well[times % 2];
	if (how == DUTY_SHORT) return "They called back!|@M The one who hung up?|They wanted to hear the end!";
	return "The phone rang all night!|@M Sorry,Roll!|I sang for both of us!";
}

const char *roll_words_town(int how, int times) {
	static const char *const well[] = {
		"Roll came home humming!|@L What song?|...Now I can't stop,either!",
		"Three calls last night!|@M Did you get any sleep?|Roll did. On the phone!"
	};
	if (how == DUTY_WELL) return well[times % 2];
	if (how == DUTY_SHORT) return "Somebody hung up on Roll.|@M Is she OK?|She's saving them a seat!";
	return "Roll waited for you last night!|@L Uh... MegaMan was busy!|@M LAN was hungry.";
}
