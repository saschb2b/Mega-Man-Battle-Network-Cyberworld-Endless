/* One conversation, one memory, or just a cup. docs/game/netcafe.md */
#include "friend_words.h"

#include <stdio.h>
#include "cafe_game.h"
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
	static const char *const plans[] = { "Mayl at the LevBus", "Dex in class 6-1", "Yai at AsterLand", "Mick in class 6-1", "Tab at AsterLand" };
	for (int i = 0; i < FRIEND_COUNT; ++i) {
		if (F.close[i] != 3) continue;
		while (used < n && out[used]) ++used;
		if (used < n) snprintf(out + used, n - used, "\fMeet %s!", plans[i]);
	}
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
		"@L Dex!! I challenge you!|You're on!!|@K Shh! He's playing...|@L They're all watching us,Dex.|Just like when Chisao came!|@K Pass me a chair." :
		"@L Mind if I sit here?|Partners,guys! Switch after each game!|@K Hey! How'd you do that!?|@L Dex! He's teaching Mick!");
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
	if (who == FRIEND_CLUB) return LINE(FACE_DEX, F.habit[1] == 2 ?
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
	case SCHOOL_PLAN: return ASK(FACE_DEX, "He only plays when nobody's looking.|Can you help me,Lan?", "Challenge Dex", "Sit by him");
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
		"Dex needs a hand after club.|One kid waits till we all go home...",
		"May I tell you something?|I get nervous when they watch.",
		"Mick really wants to teach.|Don't laugh,OK?",
		"Tab missed another party...|Can we bring it to him?"
	};
	static const char *const thanks[] = {
		"I got Glide to play!|Ask Mayl at the bus stop how I did it!",
		"Thanks! Meet Dex in class 6-1!",
		"Yai wants to play,too.|Will you go to AsterLand?",
		"Go easy on him,OK?|Class 6-1!",
		"Can Lan stop by AsterLand?|I'll mind the other window!"
	};
	static const char *const close[][2] = {
		{ "Your turn to interview me!|@M How'd you get Glide to play?|I beat his high score!", "Our song!|@M Hey! You kept my part in!" },
		{ "That kid wants the next game!|@M With me?|With ME!", "Save him the last shot,OK?|@M Sure! I'll set it up!" },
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
		if (value == 4) return LINE(face, close[who][F.habit[who] - 1]);
		return LINE(face, value == 3 ? thanks[who] : reply[who][F.habit[who] - 1]);
	case CHANGE: return ASK(face, NULL, "Change our plans", "Meet next time", "About my dive");
	default: break;
	}
	const char *hello = F.close[who] == 4 ? "Saved you a seat!" : "Hey,MegaMan!";
	if (who == FRIEND_ROLL) hello = "@M What'd you bring,Roll?|A head start!|@M For me?|For me!";
	if (who == FRIEND_GUTS) hello = F.close[who] == 4 ? "@M Somebody sitting there?|Yeah!|@M Oh. Sorry...|You!!" :
		F.habit[who] == 2 ? "We're partners! Right,MegaMan?" : "C'mon! You and me!!";
	if (who == FRIEND_GLIDE) hello = "Good to see you,MegaMan.";
	if (who != FRIEND_GUTS && F.close[who] == 4) hello = "Saved you a seat!";
	if (F.first[who] && F.first[who] != F.habit[who] && who == FRIEND_GUTS)
		hello = F.first[who] == 1 ? "First we were rivals...|Now we're a team!" : "First we were partners!|Now I get to beat you!";
	return ASK(face, hello, "Talk", "Play", "Our plans");
}

static FriendTalk games(enum FriendScene scene, int who, int value) {
	static const char *const invite[][2] = {
		{ "I'm it! No,wait. YOU are!|@M Roll!!|Pick a crossing! See if you can catch me!", "Net Tag" },
		{ "I got a new move!|@M You hit the floor again?|FIVE times! Better find a safe row!", "Guts Quake" },
		{ "Catacks! My Wind chip will push one back three panels.|The others will move up one. Which row first?", "Wind Patrol" },
		{ "The Bot's on fire!|@M You made a drill for Mick?|Hmph! Just face a fire and spray it!", "Fire Crew" },
		{ "I'm helping Tab at the shop!|Can you pack three chips from memory?|In order,OK?", "Rush Order" }
	};
	static const char *const done[][2] = {
		{ "You fell for it!|@M You looked RIGHT at me!|I know!", "Hey! When did you get so fast!?" },
		{ "Ha! Felt that one,huh?|@M So did everyone upstairs!", "All five!?|@M You still wind up the same way!" },
		{ "One got through...|@M Let's try a different row.", "The gate is clear!|I must tell Miss Yai!" },
		{ "I'll take the other side!", "See? Piece of cake.|@M Mick'll be proud of you.|Don't tell him!" },
		{ "Wait! That's my order!|@M Oh! Sorry,Tab!", "Just right!|A whole afternoon off for Tab!" }
	};
	int face = friend_face(who);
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
	case RADIO: return ASK(FACE_ROLL, "Your turn to pick a song!", "Jukebox", "Just talk");
	case BOOK: return booking(who, value);
	case RESERVED:
		snprintf(note, sizeof note, "I'LL TELL %s!|NEXT TIME YOU'RE HOME!", friend_name(who));
		return LINE(FACE_PROG, note);
	case COUNTER: return ASK(FACE_PROG, "WELCOME TO THE NETCAFE!", "Cybercoffee", "Save a seat", "Who's here?");
	case DRINK: return LINE(FACE_PROG, value % 2 ? "THE USUAL?|@M You remembered!|I KEEP YOUR CUP RIGHT HERE!" :
		"CARE FOR A CUP?|@M Thanks!|@N ...It's still warm.");
	case CATCH_UP:
		return at_table();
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
