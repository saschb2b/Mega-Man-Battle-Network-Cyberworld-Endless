/* One conversation, one memory, or just a cup. docs/game/netcafe.md */
#include "friend_words.h"

#include <stdio.h>
#include "barista.h"
#include "cafe_game.h"
#include "converter.h"
#include "rivals.h"

#define F friendship
#define LINE(f, s) ((FriendTalk){ f, s, { NULL } })
#define ASK(f, s, ...) ((FriendTalk){ f, s, { __VA_ARGS__ } })

const char *friend_name(int who) {
	static const char *const names[] = { "Roll", "GutsMan", "Glide", "Mick's Navi", "Tab's Navi" };
	return who >= 0 && who < FRIEND_COUNT ? names[who] : "Mr.Prog";
}

void friend_note(char *out, size_t n) {
	const char *place = !F.walk ? "I'll take the LevBus. Meet me at the stop in Central Town!" :
		F.walk == 1 ? "Show me the blue bird in Central Town!" :
		F.visits == 3 ? (F.party ? "I'm back at the bus stop. Come say hi!" : "Call everybody over by the ducks!") :
		(F.visits ? F.visits == FRIEND_STORE : F.walk == 2) ?
			"Dex is at the Academy. Meet us in class 6-1!" : "Yai's helping Tab at AsterLand. Come by!";
	snprintf(out, n, "%s\fI'll be in town before dark.", place);
	if (F.walk < 2) return;
	size_t used = 0;
	while (used < n && out[used]) ++used;
	if (used >= n) return;
	int guest = F.invited ? F.invited : F.told ? 0 : F.seat;
	snprintf(out + used, n - used, "\fRoll's NetCafe is down the last turn in your HP.%s%s%s",
		guest ? "\f" : "", guest ? friend_name(guest - 1) : "",
		F.invited ? " got your invite!" : guest ? " saved you a seat!" : "");
	static const char *const plans[] = { "Mayl at the LevBus", NULL, "Yai at AsterLand", "Mick in class 6-1", "Tab at AsterLand" };
	for (int i = 0; i < FRIEND_COUNT; ++i) {
		if (!plans[i] || F.close[i] != 3) continue;
		while (used < n && out[used]) ++used;
		if (used < n) snprintf(out + used, n - used, "\fMeet %s!", plans[i]);
	}
}

/* Dex writes to Lan himself. The invitation keeps its original
 * wording after the visit, even if the two change their plans. */
const char *friend_club_letter(void) {
	return "Lan! Can you get to\nclass 6-1 early?\nJust you,OK?\f"
	       "I asked this kid to\nplay. He took one\nlook at me and ran.\f"
	       "I went back for my\nPET. He was at the\nback desk again.\f"
	       "He'd pulled up a\nsecond chair.\f"
	       "Think I'm too loud?\n...\nDON'T ANSWER THAT!!";
}

static FriendTalk outing(int group) {
	if (group == FRIEND_CLUB)
		return LINE(FACE_DEX, "@K Your turn.|I was the Mettaur last time!!|@Y He's getting pretty good at it.|@L I'll do it!|Hey,Lan... If you move again...|@L I'll tell you. You too,OK?|Yeah! GutsMan's waiting at the cafe!");
	return LINE(FACE_YAI, "@T I can't leave the store...|Who said we're leaving?|@T You did.|Well,I've changed my mind!|@L I'll help with that shelf!|Glide's got us a table!");
}

static FriendTalk follow_through(int who, int plan) {
	switch (who) {
	case FRIEND_ROLL: return LINE(FACE_MAYL, plan == 1 ?
		"Read it yet,Lan?|@L Hey! That's Glide!|I asked before I printed it!|@L How'd you get him to talk?|Roll got him talking about Yai!" :
		"Listen to this!|@L Is that our song? On the radio!?|Shh! Roll's going to introduce us!");
	case FRIEND_GUTS: return LINE(FACE_DEX, plan == 1 ?
		"@L DEX!! I challenge you!!|Lan! I just told you to...|@L Everybody's looking at US now.|...Oh!|YOU'RE ON!!|@K Psst,Dex.|@K He saved me a seat.|Lan! Your dad called our club!|@L Dad!?|He put us on rescue duty! We've gotta bring lost Navis back up!|@L You said yes,right?|Of course! ...Can we practice first?" :
		"@L Mind if I sit here?|...He scooted over!|@L Dex! Partners!|Switch after every game,OK?|@K Hey! How'd you do that!?|@L Look,Dex. He's teaching Mick!|...I knew he could play.|@L Is that Dad on your PET!?|He put us on rescue duty! We've gotta bring lost Navis back up!|Lan... Can we practice first?");
	case FRIEND_GLIDE: return LINE(FACE_YAI, plan == 1 ?
		"@L I'll keep score!|Good! Now who'd like to lose to me?|@T Glide's been waiting all day." :
		"@T I can keep score from the window!|@L You've got two players already!|Me and Glide!");
	case FRIEND_MICK: return LINE(FACE_MICK, plan == 1 ?
		"Sit down,Lan! Lesson one!|@L You practiced this!?|Only about a hundred times..." :
		"@L Got a question,Mick?|Nope. I'm sitting on my hands.|@L Huh?|He figured it out! All by himself!");
	default: return LINE(FACE_CLERK, plan == 1 ?
		"@L Your window worked!|People saw the club notice!|@L What goes up next?|How about a class for beginners?" :
		"Mayl's story brought a crowd!|@L What's next,Tab?|A story about my second store!|@L Where!?|Right here on the Net!");
	}
}

static FriendTalk classmates(int who, int value) {
	if (!value) return LINE(FACE_MAYL, F.visits == 3 ? "Let's go back to the ducks!" :
		who == FRIEND_CLUB ? "Let's go see Tab at AsterLand!" : "Let's stop by class 6-1!");
	if (value == 1) return who == FRIEND_CLUB ? LINE(FACE_MICK, "Club's full!|@X Then get another desk!|That's what I meant! Help me lift it!") :
		LINE(FACE_CLERK, "It's a window on the Net!|@A I can see the back of your head.|Oops. Wrong way!");
	if (who == FRIEND_CLUB && F.rescues) return LINE(FACE_DEX, friend_rescue_count());
	if (who == FRIEND_CLUB && value >= CLUB_FRONT)
		return LINE(FACE_DEX, "Check the board,Lan!|@L That's the way back up!|@K I made a map!|@L For next time?|@K For the next Navi that gets lost!|I gave him the chalk.");
	if (who == FRIEND_CLUB && F.close[FRIEND_GUTS] < 4)
		return LINE(FACE_DEX, "Hey,Lan! Help me move this desk!|@K That one stays by the window!|@L How come?|Somebody keeps setting it up before we get here.");
	if (who == FRIEND_CLUB) return LINE(FACE_DEX, F.club == CLUB_PARTNERS ?
		"Grab a partner,Lan!|@K Wait! He's showing me a trick!|@L Who's teaching who here!?" :
		"Hey,Lan! A rematch!|@L Everybody's watching us!|Good! Now he can practice.|@K Scoot over. He needs a chair.");
	return LINE(FACE_YAI, "I took my name off the list.|@T That's the list of helpers!|Exactly! I'm playing this time!");
}

static FriendTalk town_words(enum FriendScene scene, int who, int value) {
	switch (scene) {
	case HELLO:
		if (value == 1) return LINE(FACE_MAYL, "Was I on the wrong bus!?|@L Huh? Why?|You're here first!|Show me that blue bird,Lan!");
		if (F.close[0] == 4) return LINE(FACE_MAYL, F.habit[0] == 1 ?
			"My first interview's up!|@L Am I in it?|Nope. Glide! He always keeps score.|I asked him first!" : "Roll and I picked a song!|Will you listen with me?");
		if (F.habit[0]) return LINE(FACE_MAYL, F.habit[0] == 1 ? "My first question...|@L Yeah?|...I left it on the bus!" :
			"Roll keeps humming that song.|@L What song?|Now I'm doing it,too!");
		return LINE(FACE_MAYL, "I missed this walk.|@L Want to go by the ducks?");
	case WALK:
		return ASK(FACE_MAYL, "Let's meet by the ducks!|@L There's only one bird.|I know!|Where to first?", "School", "AsterLand");
	case AT_BIRD: return LINE(FACE_LAN, "Is that Mayl's bus!?|@M Check the LevBus stop,Lan!");
	case WRONG_TURN: return LINE(who == FRIEND_CLUB ? FACE_DEX : FACE_YAI,
		value < 2 ? "Where's Mayl?|Try the LevBus stop!" : "Mayl's waiting for you guys!|Go on! I'll be here.");
	case SCHOOL_PLAN: return ASK(FACE_DEX, F.club == CLUB_READ ?
		"LAN!! OVER HE...|@L ...|...That loud,huh?|@L Where's the other chair?|Back there. He'll play if nobody's watching.|Got an idea?" :
		"Psst! Lan! See those two chairs?|That kid sets 'em out every day.|He wants somebody to play with...|But if anybody watches,he's gone.|Got an idea?", "Challenge Dex", "Sit by him");
	case SHOW_UP: return follow_through(who, value);
	case PLANS:
		if (F.visits) return LINE(FACE_MAYL, value == 1 ? "Dex said class 6-1!" : "I bet Tab's still at AsterLand!");
		return LINE(FACE_MAYL, value == 1 ?
		"Let's get Dex! Class 6-1,OK?|@R MegaMan! I opened a NetCafe!|Take the last turn down in Lan's HP!" :
		"Yai's over at AsterLand!|@R MegaMan! I opened a NetCafe!|Take the last turn down in Lan's HP!");
	case OUTING: return outing(who);
	case OUTING_AGAIN:
		return classmates(who, value);
	case BOTH: return ASK(FACE_LAN, "Hey,Mayl! I've got an idea...|@Y Well? Who are you calling?", "Everybody!", "Maybe later");
	default: return LINE(FACE_LAN, "By the ducks!|@K I'm already here!|@X Hey! Where's the other duck!?|@A Who's keeping score?|@L I am! You play,Yai!");
	}
}

static FriendTalk booking(int page, int count) {
	FriendTalk t = ASK(FACE_PROG, "SAVE A SEAT FOR...?", NULL);
	int n = 0, skip = page ? 2 : 0;
	for (int i = 0; i < FRIEND_COUNT && n < 3; ++i) {
		if (!friend_known(i)) continue;
		if (skip) { --skip; continue; }
		t.option[n++] = friend_name(i);
	}
	if (!page && count > 3) t.option[2] = "More";
	if (n == 1) t.option[1] = "Never mind";
	return t;
}

static const char *greeting(int who, bool saved) {
	if (who != FRIEND_GUTS) {
		if (F.project[who] >= DUTY_REUNION && F.project[who] < DUTY_CAFE)
			return friend_duty[who].cafe[F.project[who] - DUTY_REUNION];
		const char *news = friend_dive_news(who);
		if (news) return news;
		if (F.close[who] == 4) return "Saved you a seat!";
		if (who == FRIEND_ROLL) return "@M What'd you bring,Roll?|A head start!|@M For me?|For me!";
		return who == FRIEND_GLIDE ? "Good to see you,MegaMan." : "Hey,MegaMan!";
	}
	if (F.news) return friend_rescue_news();
	if (F.project[who] >= CLUB_HOME)
		return F.habit[who] == 2 ? "@M You waited for me.|Yeah!|@M Thanks.|...Don't make me say it again." :
			"That was a tie!!|@M We were linked,GutsMan.|That's why it was a tie!!";
	if (F.project[who] >= CLUB_FRONT)
		return F.project[who] == CLUB_FRONT ? "I looked back every ten steps.|@M Was he there?|Yeah! The last time he was ten steps AHEAD of me!" :
			"He beat me to it!|@M What,did he get the virus?|No! He yelled HAMMER before I could!";
	if (saved && F.close[who] == 4)
		return F.club == CLUB_PARTNERS ? "Guess who saved ME a seat!|@M That kid!?|Yeah! So I saved you one!" :
			"That kid challenged Dex!|@M In front of everybody!?|Yeah!|...We cheered real quiet.";
	if (F.first[who] && F.first[who] != F.habit[who])
		return F.first[who] == 1 ? "First we were rivals...|Now we're a team!" : "First we were partners!|Now I get to beat you!";
	if (F.close[who] == 4) return "@M Somebody sitting there?|Yeah!|@M Oh. Sorry...|You!!";
	return F.habit[who] == 2 ? "We're partners! Right,MegaMan?" : "C'mon! You and me!!";
}

static FriendTalk friend_chat(enum FriendScene scene, int who, int value) {
	static const char *const first[][3] = {
		{ "Mayl wants to try the school paper!|I want a radio show!|Will you help us?", "Interview me", "Let's pick music" },
		{ "How about it,MegaMan?", "Rematch!", "Same side!" },
		{ "Miss Yai put me in charge again...", "I'll keep score", "Ask Tab to help" },
		{ "Mick keeps giving the answer away!", "Let him teach", "Make him wait" },
		{ "Tab's opening a window on the Net!|What should we put up?", "Club notice", "Mayl's story" }
	};
	static const char *const reply[][2] = {
		{ "First question! What's a bad day like?|@M Can I hear about yours instead?|Ha! You're good at this!", "Talk to me again! You can pick a song!" },
		{ "I'll save the first shot for you!", "Nobody gets past us!|@M Wanna bet?" },
		{ "Then I can play!?|Ahem. Thank you,MegaMan.", "An afternoon off...|I wonder what that's like." },
		{ "OK! You're his next pupil!", "I'll tell him to sit on his hands!" },
		{ "Mick's already at the window!", "Glide's in the paper! Look!" }
	};
	static const char *const trust[] = {
		"Can I tell you about MY day?|Just us,OK?",
		"Psst... Dex needs a hand before club.|@M Why're we whispering?|I'M NOT...|...Can I tell you?",
		"May I tell you something?|I get nervous when they watch.",
		"Mick really wants to teach.|Don't laugh,OK?",
		"Tab missed another party...|Can we bring it to him?"
	};
	static const char *const thanks[] = {
		"I got Glide to play!|Ask Mayl at the bus stop how I did it!",
		"He wrote to Lan. Check the mail,OK?|@M You didn't read it?|Nope. He asked me to send it.|...Real quiet.",
		"Yai wants to play,too.|Will you go to AsterLand?",
		"Go easy on him,OK?|Class 6-1!",
		"Can Lan stop by AsterLand?|I'll mind the other window!"
	};
	static const char *const close[][2] = {
		{ "Your turn to interview me!|@M How'd you get Glide to play?|I beat his high score!", "Our song!|@M Hey! You kept my part in!" },
		{ "We were so loud the teacher came in!|@M Did she stop the game?|She took next!!", "He picked Mick for his partner!|@M And Dex?|He's waiting his turn.|...Real quiet." },
		{ "I lost count.|@M That's a first!|I was having too much fun.", "Tab sent me home early.|I came straight here!" },
		{ "Mick's working on lesson two...|@M Uh-oh!", "He waited the WHOLE minute!|@M That's a long time for Mick!" },
		{ "The beginners came back!|Now they're teaching us!", "Tab wants a third shop.|@M Already!?" }
	};
	int face = friend_face(who);
	switch (scene) {
	case FIRST_GAME: return ASK(face, first[who][0], first[who][1], first[who][2]);
	case USUAL: return LINE(face, reply[who][value]);
	case TRUST: return ASK(face, trust[who], "I'm listening", "Another time");
	case THANKS: return LINE(face, thanks[who]);
	case QUIET:
		if (who == FRIEND_GUTS && value == 3) return LINE(face, "Class 6-1! Before club!|...Was that too loud?");
		if (who == FRIEND_GUTS && value == 4) return LINE(face, close[who][F.club == CLUB_PARTNERS]);
		if (value == 4) return LINE(face, close[who][F.habit[who] - 1]);
		return LINE(face, value == 3 ? thanks[who] : reply[who][F.habit[who] - 1]);
	case CHANGE: return ASK(face, NULL, "Change our plans", "Meet next time", "About my dive");
	default: break;
	}
	return ASK(face, greeting(who, value), "Talk", "Play", "Our plans");
}

/* A regular's second cup picks up where the first one left off. */
static const char *coffee_words(const Barista *order, bool served) {
	static const char *const first[FRIEND_COUNT][2] = {
		[FRIEND_ROLL] = { "A mocha,please!|Can you draw a heart in the cocoa?",
			"Hey! Half my heart's gone!|@M Roll,it's on your nose!" },
		[FRIEND_GUTS] = { "Black!! That's how tough guys take it!|No milk,no sugar! Guts!!",
			"GAAAAH!!|@M Too bitter?|...Is Dex looking?|@M Nope.|Pass the sugar..." },
		[FRIEND_GLIDE] = { "Decaf with oat milk,please.|Just a little foam.",
			"Ahhh...|@M Is that Miss Yai calling?|...You haven't seen me." },
		[FRIEND_MICK] = { "Two sugars in my mocha!|One's for Mick.",
			"Mm!|@M How's Mick gonna drink his half?|...Guess I'd better finish it." },
		[FRIEND_TAB] = { "An espresso with oat milk!|Would you like foam with that?|@M You're the customer!|Oh! Yes,please!",
			"Mmm! Thanks for shopping at Aster...|@M You did it again!" },
	};
	static const char *const refill[FRIEND_COUNT][2] = {
		[FRIEND_ROLL] = { "Decaf this time!|I want another one of those hearts!",
			"There! How do I look?|@M You've got a cocoa mustache!" },
		[FRIEND_GUTS] = { "Psst! Milk and two sugars!|@M Still tough?|TOUGHER!!",
			"Ahhh! Now THAT'S coffee!|@M Should I tell Dex?|G-Guts!?" },
		[FRIEND_GLIDE] = { "My usual decaf,please.|...With cocoa. I'm off duty!",
			"Delicious!|I wonder if Miss Yai would like one..." },
		[FRIEND_MICK] = { "Milk in my mocha this time.|It was Mick's idea!",
			"Hmph... Mick's got pretty good taste.|@M I'll tell him!|D-Don't!!" },
		[FRIEND_TAB] = { "Decaf,please!|Tab's closing up early!",
			"Mmm...|So THIS is what a break feels like!" },
	};
	if (order->guest >= 0) return (order->refill ? refill : first)[order->guest][served];
	if (order->face == FACE_PROG)
		return served ? "AHHH! I'M ALL CHARGED UP!" : "IT'S MY BREAK!|I WROTE MINE DOWN!";
	if (order->face == FACE_HEEL)
		return served ? "Heh heh... Save me a seat,kid." : "Heh heh...|Bet you can't make THIS one!";
	return served ? "Mmm! Can I take the cup home?" : "Oh! You make coffee too,MegaMan!?";
}

const char *friend_parcel(int who, bool packed) {
	static const char *const reactions[FRIEND_COUNT][2] = {
		[FRIEND_ROLL] = { "HUH?", "TA-DA!" }, [FRIEND_GUTS] = { "GUTS!?", "GUTS!!" },
		[FRIEND_GLIDE] = { "OH DEAR", "PERFECT!" }, [FRIEND_MICK] = { "HEY!!", "PHEW!" },
		[FRIEND_TAB] = { "WAIT!!", "THANKS!" }
	};
	return reactions[who][packed];
}

/* Tab runs the game, but the friends at his table get to open the boxes. */
static FriendTalk pickup(bool packed) {
	static const char *const replies[FRIEND_COUNT][2] = {
		[FRIEND_ROLL] = { "MegaMan!|You wrapped the sample!",
			"Perfect!|@M It's for Mayl,right?|Uh-huh!|Now act surprised when she gives it to you!" },
		[FRIEND_GUTS] = { "Hey! I asked for a RockCube!|@M You ate the sample!|...I was checking it!",
			"Dex said to get a receipt!|@M It's in your hand.|Oh!|I thought it was a napkin!" },
		[FRIEND_GLIDE] = { "Miss Yai ordered three chips.|@M That's right!|These are three OTHER chips.",
			"Very good!|Miss Yai would like another.|@M Another chip?|Another shop." },
		[FRIEND_MICK] = { "Mick's gonna think I mixed 'em up!|@M I'll tell him it was me.|...Can I tell him?",
			"Quick! Seal it!|@M What's the rush?|Mick's changed his mind twice already!" },
		[FRIEND_TAB] = { "Hold it!|That's the display model!|@M Oh! That explains the string...",
			"All packed!|@M Now Tab can take a break!|Yeah! He went shopping.|@M Where?|...Here." }
	};
	int who = cafe_shop_customer();
	return ASK(friend_face(who), replies[who][packed], "Again!", "Back to the cafe");
}

/* Glide keeps his composure until a Catack gets past him. */
const char *friend_wind(enum WindCall call) {
	static const char *const report[] = {
		[WIND_READY] = "At your service!",
		[WIND_GUST] = "Wind!",
		[WIND_STEADY] = "Steady,now.",
		[WIND_CAUTION] = "Mind the gate!",
		[WIND_HIGH] = "Upper gate!",
		[WIND_MIDDLE] = "Middle gate!",
		[WIND_LOW] = "Lower gate!",
		[WIND_CLEAR] = "Safe and sound.",
		[WIND_LAST] = "Just one left!",
		[WIND_WIN] = "Splendid!!",
		[WIND_LOSS] = "M-Miss Yai!?"
	};
	return report[call];
}

const char *friend_unknown_words(int who) {
	return who == FRIEND_ROLL ? "It said UNKNOWN,so I picked up!|It asked if I had a minute!|@L What did you say?|I said sure!|...It was so happy it hung up."
		: "@L Dad forgot to change our address.|An ADDRESS!? That's THREE!|@L You're COUNTING them!?|Somebody has to!";
}

const char *friend_crew(enum CrewCall call) {
	static const char *const hose[] = {
		[CREW_READY] = "I'll pump!",
		[CREW_PUMP] = "Hang on!!",
		[CREW_BLOCK] = "It's a rock!",
		[CREW_MISS] = "Hey! Aim!",
		[CREW_AIM] = "There!",
		[CREW_ONE] = "Got one!",
		[CREW_TWO] = "One left!",
		[CREW_SAFE] = "Phew..."
	};
	return hose[call];
}

static FriendTalk games(enum FriendScene scene, int who, int value) {
	static const char *const invite[][2] = {
		{ "I'm it! No,wait. YOU are!|@M Roll!!|Pick a crossing!|@M Your hearts give you away!|Oh,yeah? See if you can catch me!", "Net Tag" },
		{ "They play my song at the Den Dome!|GUTS! BAM! Rocks come down!|@M WHAT comes down!?|You step,THEN they crash!|All five,Guts!!", "Guts Quake" },
		{ "Miss Yai put me on patrol.|@M On your day off!?|It's a game,MegaMan!|Wind pushes one Catack back three panels.|The others advance one. Shall we?", "Wind Patrol" },
		{ "The Bot's on fire!|@M Another drill for Mick?|Hmph! I'll run the pump.|Face a fire and spray it!", "Fire Crew" },
		{ "Tab left me the keys!|Pack orders from memory? Or try the arcade?", "Rush Order" }
	};
	static const char *const done[][2] = {
		{ "You fell for it!|@M You looked RIGHT at me!|I know!", "Hey! When did you get so fast!?" },
		{ "GUTS! BAM!|@M Ow!|That's not the third beat!", "All five!?|@M You always yell before you swing!|Next time I'll whisper.|...guts." },
		{ "I let one through...|@M Glide,it's a game!|A rematch,please. Immediately!", "A clean sweep!|@M Glide,what are you writing?|Miss Yai's schedule.|I just penciled in a rematch." },
		{ "I'll take the other side!", "I hardly helped!|@M Then who ran the pump?|...|@M You're soaked!|Don't tell Mick!" }
	};
	if (who == CAFE_CONVERTER) {
		if (scene == PLAY)
			return ASK(FACE_NAVI, "Tab dug up an old arcade game!|Swap two gems. Match the color falling on top!|Chain them to blast the virus!", "Let's play!", "Maybe later");
		const Converter *c = converter_view();
		static char score[128];
		snprintf(score, sizeof score, "%u points!|Our best is %u!|@M One more?|I was hoping you'd ask!", c->score, c->best);
		return ASK(FACE_NAVI, score, "Again!", "Back to the cafe");
	}
	if (who == CAFE_BARISTA) {
		if (scene == PLAY) return ASK(FACE_PROG, "MIND THE COUNTER FOR ME?|@M Me!?|I'LL DO THE DISHES!", "Take orders", "Maybe later");
		static char reaction[200];
		const Barista *order = barista_view();
		snprintf(reaction, sizeof reaction, "%s|@P GOT TIME FOR ANOTHER?", coffee_words(order, true));
		return ASK(order->face, reaction, "Next order", "All done");
	}
	int face = friend_face(who);
	if (scene == PLAY && who == FRIEND_TAB)
		return ASK(face, invite[who][0], invite[who][1], "Energy Converter", "Maybe later");
	if (who == FRIEND_TAB) return pickup(value == WON);
	if (who == FRIEND_GUTS && F.habit[who] == 2) {
		if (scene == PLAY) return ASK(face, "Hey,partner!|Dex wants us to practice!|I'll slam it five times.|You dodge,Guts!!", invite[who][1], "Maybe later");
		return ASK(face, value == WON ?
			"Five for five!!|@M You were rooting for me?|Sure! We're partners!" :
			"Too loud,partner?|@M I couldn't hear your signal!|I WAS the signal!!", "Again!", "Back to the cafe");
	}
	if (scene == PLAY) return ASK(face, invite[who][0], invite[who][1], "Maybe later");
	const char *result = value == DRAWN ? "One each! We can't leave it there!" : done[who][value == WON];
	return ASK(face, result, "Again!", "Back to the cafe");
}

static FriendTalk at_table(void) {
	static char note[96];
	if (friend_seated(1) < 0) return LINE(FACE_ROLL, "I saved this chair for MegaMan!|@M Roll... I'm right here!|Then sit down!");
	if (friend_seated(1) == FRIEND_GLIDE && friend_seated(2) == FRIEND_TAB && F.project[FRIEND_TAB] < 2)
		return LINE(FACE_NAVI, "@I One more name...|We don't have a seat left!|@I We do now.|Did you cross yourself out!?");
	if (friend_seated(1) == FRIEND_GLIDE && friend_seated(2) == FRIEND_TAB)
		return LINE(FACE_NAVI, "@I You've left me off the list.|That's the list of helpers!|@I Where's the other one?|You're playing me!|@I I should warn you...|Huh?|@I I wrote the rules.");
	if (friend_seated(1) == FRIEND_GUTS && friend_seated(2) == FRIEND_MICK)
		return LINE(FACE_MICK_NAVI, "Stop giving away the answer!|@G I didn't say anything!|You pointed!");
	snprintf(note, sizeof note, "%s AND %s!|THEY'RE ON THEIR THIRD GAME!", friend_name(friend_seated(1)), friend_name(friend_seated(2)));
	return LINE(FACE_PROG, note);
}

FriendTalk friend_words(enum FriendScene scene, int who, int value) {
	static char note[96];
	if (scene >= PLAY && scene <= GAME_END) return games(scene, who, value);
	if (scene <= GROUP) return town_words(scene, who, value);
	if (scene >= GREET && scene <= CHANGE) return friend_chat(scene, who, value);
	switch (scene) {
	case TAKE_ORDER: {
		Barista order = barista_ticket(who, (unsigned)value);
		return LINE(order.face, coffee_words(&order, false));
	}
	case RADIO: return ASK(FACE_ROLL, "Your turn to pick a song!", "Jukebox", "Just talk");
	case BOOK: return booking(who, value);
	case RESERVED:
		snprintf(note, sizeof note, "I'LL TELL %s!|NEXT TIME YOU'RE HOME!", friend_name(who));
		return LINE(FACE_PROG, note);
	case COUNTER: return ASK(FACE_PROG, "WELCOME TO THE NETCAFE!", "Coffee break", "Save a seat", "Take orders");
	case BREAK_MENU: return ASK(FACE_PROG, "WHAT CAN I GET YOU?", "Cybercoffee", "Who's here?");
	case DRINK: return LINE(FACE_PROG, value % 2 ? "THE USUAL?|@M You remembered!|I KEEP YOUR CUP RIGHT HERE!" :
		"CARE FOR A CUP?|@M Thanks!|@N ...It's still warm.");
	case CATCH_UP:
		return at_table();
	case WASH_LEFT: return LINE(FACE_PROG, "FLUSH YOUR CACHE?|@M Wait! Lan! Our Zenny!|@L It said CACHE,MegaMan.|@P ...I GET THAT A LOT.");
	case WASH_RIGHT: return LINE(FACE_PROG, "PLACE BOTH HANDS UNDER THE DRYER.|@M Both? Hang on...|@L MegaMan,don't point your Buster at it!|@P ONE HAND IS FINE!");
	case WASH_HINT: return LINE(FACE_LAN, "Back to the cafe?|The mat by the door,MegaMan!");
	case EXIT_HINT: return LINE(FACE_LAN, "The blue pad goes home,MegaMan!");
	case HELP: return ASK(friend_face(who), "Want to talk about that dive?", "I'll tell you", "Just sit with me");
	case FOLLOW: return LINE(friend_face(who), value == RIVAL_MEGAMAN_WON ?
		"How'd the rematch go?|@M I won!!|All right! I saved your seat!" :
		"How'd it go?|@M ...Maybe next time.|Move over. I'll sit with you.");
	case PRACTISE:
		if (value) return ASK(friend_face(who), "The Lab has that fight.|Would you like to practice?", "Practice", "Stay here");
		return LINE(friend_face(who), "I'll stay here with you.");
	default: return LINE(friend_face(who), "Your turn!");
	}
}
