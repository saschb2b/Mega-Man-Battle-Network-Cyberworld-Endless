/* Last one back. The default speaker on patrol is the new kid's Navi,
 * and on a rescue whoever got lost. */
#include "patrol_crew.h"

#include <stdio.h>
#include "friend_words.h"
#include "lab_battle.h"
#include "story.h"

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
		       "|@L Then let's practice! If they get behind you,I'll press L!"
		       "|@G Pick a side,MegaMan! I'll hammer the other one!";
	return "@G One! Two! Three!|Two.|@G Huh!?|You counted me twice."
	       "|@M Hey! You challenged Dex!|Yeah! Now I'm playing a lost Navi for his rescue drill!"
	       "|@X Lan,what if we get hit from both sides?|@L Worried you'll lose?"
	       "|@X I'm worried about HIM.|@L ...Let's practice,Dex."
	       "|@L If they get behind you,MegaMan,I'll press L!"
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
	/* (docs/game/unknown-caller.md, What stays different) */
	if (story_told(CAMP_DOOR))
		return "@M Did you find those lost Navis?|Yeah! Last guy beat me back to the top!|Some little light showed him the way!"
		       "|@M You came all the way back here for me?|Race you to the top!!|@M But we're going DOWN!|...Then let's link up!";
	return "@M Did you find those lost Navis?|Yeah! Last guy beat me back to the top!"
	       "|@M You came all the way back here for me?|Don't get any ideas!"
	       "|Race you to the top!!|@M But we're going DOWN!|...Then let's link up!";
}

/* A rescue opens on the lost Navi's own cry. The first time GutsMan
 * says what is new, later how the last one ended for the two of them. */
const char *patrol_alarm(int story, bool deep, bool ran, int voice) {
	static const char *const met[FRIEND_COUNT + 1] = {
		[FRIEND_ROLL + 1] = "|That voice! You were on the phone!|@M Told you we'd find you!",
		[FRIEND_GLIDE + 1] = "|I followed every sign!|@M Even that one?|...Even that one.",
		[FRIEND_MICK + 1] = "|I was brave for six whole layers!|@M You still are!",
		[FRIEND_TAB + 1] = "|I got this far on one lunch!|@M Save me a bite!"
	};
	static char call[400];
	const char *knows = voice > 0 && voice <= FRIEND_COUNT && met[voice] ? met[voice] : "";
	const char *guts = "@G Another one! Pick a side,MegaMan!";
	if (ran) return "@G MegaMan! Get back in there!|@M One more time,GutsMan!|@G Guts!! Pick a side!";
	if (friendship.rescued == NO_RESCUE)
		guts = "@G MegaMan! This isn't practice!|@M Hang on! We're coming!|@G Save him and you get my punch!"
		       "|@G Pick a side! I'll hammer the other one!";
	else if (friendship.rescued == SENT_BACK)
		guts = "@G MegaMan! You're OK!!|@M Let's finish this,GutsMan!|@G Guts!! Pick a side!";
	else if (friendship.rescued == WALKED_BY)
		guts = "@G You ran right past us last time!|@M Sorry! I'm here now!|@G Then pick a side!";
	else if (deep)
		guts = "@G These are tough! But my punch got tougher,too!|@G Pick a side,MegaMan!";
	snprintf(call, sizeof call, "%s%s|%s", patrol_plea(story), knows, guts);
	return call;
}

/* He couldn't count to three in the drill. */
const char *patrol_freed(int story, bool pick) {
	static char walk[480];
	int n = friendship.rescues;
	int used = snprintf(walk, sizeof walk, "%s%s", n == 1 ? "@G One! Two! ...Three!!|@M You got it right!|" : "", patrol_passenger(story));
	if (used < 0 || used >= (int)sizeof walk) return walk;
	if (pick) snprintf(walk + used, sizeof walk - (size_t)used, "|@G That makes %d,MegaMan!|@G My punch or ME? You pick!", n);
	else snprintf(walk + used, sizeof walk - (size_t)used, "|@G Here,MegaMan! My punch!!");
	return walk;
}

/* The same thanks after a break. The walk was told before it. */
const char *patrol_freed_again(bool pick) {
	return pick ? "@G Where were we?|@G My punch or ME? You pick!" : "@G Where were we?|@G Oh! My punch!!";
}

const char *patrol_present(bool punch) { return punch ? "@G BAM!! It's all yours!" : "@G You and me,MegaMan!!"; }

const char *patrol_until_then(void) { return "@G See you at the cafe!!"; }

/* What GutsMan has to tell at his table, once. */
const char *friend_rescue_news(void) {
	if (friendship.news == SENT_BACK)
		return "@M Did everybody get home?|Yeah! I ran the whole way!|@M Sorry,GutsMan...|For what!? They went back to look for YOU!";
	return patrol_regards(friendship.brought - 1);
}

/* Dex and Mick keep the count in class 6-1. */
const char *friend_rescue_count(void) {
	static char count[160];
	if (friendship.rescues == 1)
		return "GutsMan brought one home!|@K He used my map!|@L See? You worried for nothing,Dex!|...I wasn't worried!";
	snprintf(count, sizeof count, "That's %d Navis home,Lan!|@K I drew a map for every one!|@L How's your hand?|@K I'm using the other one now.",
		friendship.rescues);
	return count;
}
