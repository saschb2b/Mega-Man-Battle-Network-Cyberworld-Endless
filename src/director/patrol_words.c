/* Last one back. The default speaker on patrol is the new kid's Navi. */
#include "patrol_crew.h"
#include "friend_words.h"
#include "lab_battle.h"

const char *friend_patrol_letter(void) {
	return "Lan,some Navis got\nlost deep in the\nEndless Net.\f"
	       "I asked Dex and\nGutsMan to bring\nthem back up.\f"
	       "Dex checks who's\nmissing. GutsMan\ngoes back for them.\f"
	       "Dex wants to run a\npractice battle with\nyou first.\f"
	       "Meet GutsMan at a\nlayer entrance,OK?\nDad";
}

const char *patrol_invite(bool again) {
	if (again) return "@G Ready,MegaMan? I'll hammer the other side!";
	if (friendship.club == CLUB_PARTNERS)
		return "MegaMan! Guess who's on rescue duty!|@G ME!!"
		       "|I'm playing the lost Navi. GutsMan's gotta get me home!"
		       "|@X Lan? What if viruses get behind us?|@L You're nervous,Dex?"
		       "|@X I've never had to get somebody ELSE home before."
		       "|@L Then let's practice!|@G Pick a side,MegaMan! I'll hammer the other one!";
	return "@G One! Two! Three!|Two.|@G Huh!?|You counted me twice."
	       "|@M Hey! You challenged Dex!|Yeah! Now I'm playing a lost Navi for his rescue drill!"
	       "|@X Lan,what if we get hit from both sides?|@L Worried you'll lose?"
	       "|@X I'm worried about HIM.|@L ...Let's practice,Dex."
	       "|@G Pick a side,MegaMan! I'll hammer the other one!";
}

const char *patrol_result(int end, int side) {
	if (end == LAB_LEFT || end == LAB_NONE)
		return "@G Time out!|It's OK. I'm a little nervous,too.";
	if (end == LAB_DELETED)
		return "@G Over here,MegaMan!|@M Go ahead. I'll catch up.|Nope."
		       "|@M Huh?|GutsMan said we stick together.|@G He got us both,Guts!";
	if (side)
		return "@G OK! Everybody back!?|@M Hold it. Where's our passenger?"
		       "|Right behind you!!|@G Why didn't you say so!?|I did. You yelled HAMMER."
		       "|@X You OK back there?|Yeah! Next time I get to yell it!";
	return "@G One! Two! ...Two!?|@M We're missing somebody!"
	       "|I'm right here!|@G Huh!?|You told me to follow you!|@G ...I did,huh?"
	       "|@X Think we're ready?|Yeah! Just turn around once in a while,OK?";
}

const char *patrol_waits(void) {
	if (friendship.habit[FRIEND_GUTS] == 2)
		return "@M GutsMan! Did you find those lost Navis?|Yep! Got 'em all back up safe!"
		       "|@M Then who are you waiting for?|...You gonna make me say it?"
		       "|@M ...|@M C'mon,partner.|Link up! I've got your back!";
	return "@M Did you find those lost Navis?|Yeah! Last guy beat me back to the top!"
	       "|@M You came all the way back here for me?|Don't get any ideas!"
	       "|Race you to the top!!|@M But we're going DOWN!|...Then let's link up!";
}

/* Each passenger has a reason to remember the trip back up. */
const char *patrol_passenger(int story) {
	static const char *const trip[] = {
		"I passed that sign six times.|@M You were going in circles?|Seven. I went back to leave a warning."
		"|@G What's it say?|If you can read this twice,call GutsMan.",
		"Shhh!|@M What's wrong?|My operator fell asleep waiting for me."
		"|@G THEN LET'S...|@G ...get you home.|@M Nice save.",
		"@G We're headed back up!|I'm a delivery Navi. I took a shortcut."
		"|@M How late are you?|It's a birthday present.|@G We can make it!!|It's for last year.",
		"@M Hey! Is that the club map?|A kid drew it for me. See the big red dot?"
		"|@M You are here?|@G That's where he found me!|He was looking for ME.",
		"@G Almost there!|That's what he said five layers ago."
		"|@M Five!?|I was scared. I asked him to keep saying it.|@G Almost there!",
		"@G MegaMan! Know a good place to rest up top?|@M How about our cafe?"
		"|He promised me a drink if I kept walking.|@M Order two. He'll need milk in his."
	};
	return trip[story % (int)(sizeof trip / sizeof *trip)];
}
