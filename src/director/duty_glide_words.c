/* Who gets lost on Yai's map and what is said about it
 * (docs/game/friend-duties/the-way-home.md). */
#include "duty_glide.h"

#include <stdio.h>

#include "friends.h"
#include "text.h"

/* The colours BN6 has for its Navis on the net (Mick's is the red one,
 * docs/rom/world.md), and the girl's other dress */
enum { GREEN = 0, PINK = 2, BLUE = 4, ORANGE = 6, BROWN = 8, RED = 10, GOLD_DRESS = 1, RED_HEEL = 2 };

/* The twelve lost Navis with whoever came along, the easy ones first */
static const GlideGroup groups[GLIDE_GROUPS] = {
	{ STRAIGHT_ON, 3, { FACE_NAVI, FACE_NAVI, FACE_NAVI }, { ORANGE, GREEN, BLUE },
		"@A They've been ALMOST THERE since breakfast!",
		"@N We WERE almost there!|@M How long?|@N Since breakfast!",
		"Straight on! Almost there!", "Almost there!", NULL, "...Almost there?", "We're THERE!!" },
	{ ALWAYS_RIGHT, 2, { FACE_NAVI, FACE_NAVI }, { RED, BLUE },
		"@A The brothers are lost! Both of them!",
		"@N See? I was right!|@N No,I was right!|@M You're BOTH home!",
		"I'm right! No,I'M right!", "Right!", NULL, "YOU said right!", "See? I was right!" },
	{ UPSIDE_DOWN, 3, { FACE_NAVI, FACE_TECH, FACE_NAVI }, { BLUE, 0, GREEN },
		"@A They're following a kid's map!",
		"@N The red dot! It's US!|@M ...It's upside down.",
		"We hold signs upside down!", "Straight on!", "Flip it!", "It fits! Kind of...", "The red dot!!" },
	{ SHINY, 2, { FACE_NAVI, FACE_NAVI }, { BROWN, ORANGE },
		"@A He wanted just one more. AGAIN!",
		"@N That's enough for today!|@M Really?|@N ...Just one more?",
		"Ooh! Shiny! Just one more!", "Straight on!", NULL, "No more? Aww...", "One more dive?" },
	{ ALWAYS_LEFT, 3, { FACE_TECH, FACE_NAVI, FACE_NAVI }, { GOLD_DRESS, PINK, PINK },
		"@A Hear that? Our singer's lost!",
		"@N La laaa! Thank you! Thank you!|@M ...She's bowing.",
		"La la! Exit,stage left!", "Left,la laaa!", NULL, "Wrong stage...", "Encore!!" },
	{ EVERY_SECOND, 2, { FACE_NAVI, FACE_NAVI }, { ORANGE, GREEN },
		"@A The sign guy! He won't trust MY signs!",
		"@N That was a good sign!|@M You trusted it?|@N Every second one.",
		"I trust every SECOND sign.", "No sign? Good.", "Nice try!", "I KNEW it!", "Good sign,that!" },
	{ TIRED, 2, { FACE_NAVI, FACE_TECH }, { BROWN, 0 },
		"@A Two Navis,four sore feet,no coffee!",
		"@N Finally! My feet!|@M The cafe's just up there!|@N ...How far?",
		"The short way! My feet...", "Is it far?", NULL, "I'm sitting down.", "Coffee!!" },
	{ SLEEPY, 2, { FACE_NAVI, FACE_NAVI }, { BLUE, GREEN },
		"@A Shh! One of them's walking in his sleep!",
		"@N Shhh! He slept the whole way!|@N Zzz...|@M Sweet dreams!",
		"Shh! Only walls wake him.", "Shhh...", "He's asleep!", "Zzz... Ow!", "Zzz... Home..." },
	{ DELIVERY, 1, { FACE_NAVI }, { RED },
		"@A There's a parcel lost out there!",
		"@N Parcel delivered!|@M Who's it for?|@N ...Me. I moved.",
		"The parcel first! Then home!", "Straight on!", "I was there!", "It's fragile!!", "Delivered!!" },
	{ CONTRARY, 2, { FACE_HEEL, FACE_HEEL }, { 0, RED_HEEL },
		"@A HeelNavis! They won't listen to ANYBODY!",
		"@N Heh! Nobody tells us where to go!|@M You're home.|@N ...We were going there!",
		"Signs? Anywhere but THERE!", "Heh heh!", "Not THERE!", "I meant to do that!", "Hah! ...Wait." },
	{ SHINY, 2, { FACE_TECH, FACE_TECH }, { GOLD_DRESS, 0 },
		"@A They stopped for ONE picture!",
		"@N Look! Two hundred pictures!|@M Of what?|@N Walls!",
		"Ooh! A picture! Say cheese!", "Straight on!", NULL, "Bad light...", "The best one yet!" },
	{ TOUR, 5, { FACE_NAVI, FACE_TECH, FACE_NAVI, FACE_TECH, FACE_NAVI }, { RED, 0, BLUE, GOLD_DRESS, GREEN },
		"@A A whole tour group! All five of them!",
		"@N Tour's over! Tips welcome!|@M Is everybody here?|@N One,two... Yes!",
		"No sign,and I lose a guest!", "And on your left...", NULL, "Somebody's missing!", "All here!!" },
};

const GlideGroup *glide_group(int n) { return &groups[(unsigned)n % GLIDE_GROUPS]; }

/* Yai beside her map, while nobody on it talks */
const char *glide_yai(const GlideRound *g) {
	static const char *const wrong[] = {
		[NOT_ALL] = "That's not everybody!", [DEAD_END] = "That's a WALL!",
		[IN_CIRCLES] = "In circles! Again!", [SAT_DOWN] = "Up! UP!",
	};
	switch (g->phase) {
	case PLANNING:
		if (g->walks) return g->age < 26 || g->age > 110 ? NULL : g->walks > 1 ? "One more try! Look here!" : g->left == g->signs ? "Put up a sign!" : "Move a sign!";
		return g->age > 80 ? NULL : "Get them home!";
	case STUCK: return g->age > 84 ? wrong[g->route.end] : NULL;
	case ALL_HOME: return g->age < MARK_FROM ? NULL : g->walks ? "They're home!!" : "On the first try!!";
	case GIVEN_UP: return g->age < GUTS_COMES + 10 ? "Call GutsMan!" : NULL;
	default: return NULL;
	}
}

const char *glide_guts(void) { return "GUTS! All aboard!"; }

const char *glide_says(const GlideRound *g) {
	static const char *const held[GLIDE_SIGNS + 1] = { NULL, "One's still here,sir.", "Two are still here,sir.", "All three are here,sir." };
	if (g->leaving) return "Leaving already,sir?";
	if (g->warned) return held[g->left];
	if (g->phase == STUCK && g->age > 96) return "Noted.";
	if (g->phase == GIVEN_UP && g->age > GUTS_GOES + 14) return "Thank you,sir.";
	return NULL;
}

/* ---- beside them on the layer ---- */

static const DutyMemory *memory(void) { return &friendship.duty[FRIEND_GLIDE]; }

/* MegaMan drew a picture of Glide the first time, or took the wrong turn
 * and brought ten Navis home by it */
static const char *greets(void) {
	switch (memory()->last) {
	case DUTY_WELL:
		if (glide_last_walk()) return "@A It took us a few tries last time!|They enjoyed the walk,sir.";
		return "@A Everybody home on the first try!|That was last time,Miss Yai.";
	case DUTY_SHORT: return "GutsMan found them all last time.|@A We don't need GutsMan today!";
	case DUTY_PAST: return "You were in a hurry last time,sir.|@M Sorry!|@A Make it up to THEM!";
	default:
		return friendship.project[FRIEND_GLIDE] == DUTY_CAFE ? "MegaMan! We brought your drawing.|@M For the map?|For luck,sir." :
			"MegaMan! We took the right way.|@M On the first try?|On the second,sir.";
	}
}

const char *glide_ask(bool again, int group) {
	static char line[320];
	if (again) return "@A The map's still open!|And they're still lost,sir.";
	snprintf(line, sizeof line, "%s|%s|%s", greets(), glide_group(group)->lost,
		memory()->last ? "I'll hold the signs,sir." : "@A I drew this whole layer! He's got signs!|...Never enough of them.");
	return line;
}

const char *glide_tell(int how, bool back) {
	static char line[320];
	if (how == DUTY_SHORT)
		return back ? "GutsMan has them,sir.|@A Your map,please! Where was I?" :
			"GutsMan's bringing them home,sir.|@M All of them!?|Under one arm.|@A I'll mark this layer,at least!";
	if (back) return "Everybody's home,sir.|@A Your map,please! Where was I?";
	snprintf(line, sizeof line, "%s|%s", glide_group(glide_last())->thanks, glide_last_walk() ? "@A Your map,please! Here... Here... And here!" :
		"@A On the FIRST walk! Your map,please!|@A I'll even tell you what's inside!");
	return line;
}

const char *glide_bye(int how) {
	if (how == DUTY_SHORT) return "Everybody makes mistakes,sir.|@A Glide made two!|...Thank you,Miss Yai.";
	if (glide_last_old()) return "That was yesterday's map,sir.|@M WHAT!?|@A Today's is the one on YOUR map!";
	return memory()->times > 1 ? "Mind the signs on your way,sir.|@M I know who put them up!" :
		"Your signs stay up,sir.|@M Mine?|You put them there.";
}

/* ---- afterwards ---- */

const char *glide_news(void) {
	switch (memory()->news) {
	case DUTY_SHORT: return "GutsMan brought them all home.|@M In circles?|In a straight line. Through everything.";
	case DUTY_PAST: return "We waited by the map,sir.|@M Sorry,Glide!|Miss Yai got us home.|...Twice.";
	default:
		return memory()->times % 2 ? "Your sign's still up,sir.|@M Did it help somebody?|He took it home with him." :
			"They sent us a postcard,sir.|@M From home?|From next door. They missed it.";
	}
}

const char *glide_town(void) {
	switch (memory()->word) {
	case DUTY_SHORT: return "They said my map's confusing!|@L Is it?|It's ART!";
	case DUTY_PAST: return "MegaMan walked right by my map!|@L He was in a hurry!|It had his NAME on it!";
	default: return "My map was PERFECT!|@L And the signs?|Glide carried those!|@I ...All of them.";
	}
}
