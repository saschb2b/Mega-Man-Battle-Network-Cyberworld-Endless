/* The Navis who get lost on the way down, one after the other from dive
 * to dive: what each calls out with viruses on both sides, the walk back
 * up, and the word GutsMan brings to the cafe afterwards. */
#include "patrol_crew.h"

#include "text.h"

static const struct { int face; const char *plea, *story, *cafe; } trip[PATROL_PASSENGERS] = {
	{ FACE_NAVI, "I KNEW I should've turned left!",
		"I passed that sign six times.|@M You were going in circles?|Seven. I went back to leave a warning."
		"|@G What's it say?|If you can read this twice,call GutsMan.",
		"That guy put up another sign!|@M What's it say?|THIS WAY UP.|...It's upside down." },
	{ FACE_NAVI_BROWN, "Shhh...! M-Maybe they didn't see me...",
		"Shhh!|@M What's wrong?|My operator fell asleep waiting for me."
		"|@G THEN LET'S...|@G ...get you home.|@M Nice save.",
		"His operator's still asleep!|@M You didn't wake him up?|I tiptoed the whole way!"
		"|@M YOU tiptoed?|...There's a dent in the floor." },
	{ FACE_NAVI_ROSE, "Not the box! It's fragile!!",
		"@G We're headed back up!|I'm a delivery Navi. I took a shortcut."
		"|@M How late are you?|It's a birthday present.|@G We can make it!!|It's for last year.",
		"We delivered that present!|@M A year late?|Nope! Early for the next one!" },
	{ FACE_NAVI, "This isn't on my map!!",
		"@M Hey! Is that the club map?|A kid drew it for me. See the big red dot?"
		"|@M You are here?|It says GutsMan is here.|@G So THAT'S where I was!",
		"That guy with the map came by!|@M He found the cafe?|He found the washroom.|...He's getting closer." },
	{ FACE_NAVI_ROSE, "A-Are we there yet!?",
		"Is it far?|@G Nope! Almost there!|@M It's kind of a long...|@G ALMOST THERE!!|...Almost there. Got it.",
		"@M How was the trip up?|ALMOST THERE!!|@M Huh?|...Sorry. It's stuck in my head." },
	{ FACE_NAVI_BROWN, "I just wanted to sit down!",
		"Is there someplace to sit up there?|@M Try our cafe!|@G First cup's on me!"
		"|@M Order two. He'll need milk in his.|@G MEGAMAN!!",
		"That guy came by for his coffee!|@M You both had one?|Yeah! Black!!|...His was black." },
	{ FACE_TECH_GOLD, "S-Say cheese...?",
		"Wait! One more picture!|@M For your operator?|She'll never believe this!|@G GUTS!!|...You blinked.",
		"She sent us the picture!|@M You both blinked!|...She says it's her favorite." },
	{ FACE_NAVI_BROWN, "Just one more,I said...!",
		"I only came to see one layer...|@M And then?|There was always one more.|@L I know the feeling!|@M Lan...",
		"He's staying home this week!|@M Good!|He said just ONE week.|...Uh-oh." },
	{ FACE_NAVI, "Bro!? Is that you!?",
		"@G Hey! I brought you up already!|That was my brother.|@M You got lost in the same spot?"
		"|I was looking for HIM!|@G He's home! He's looking for YOU!",
		"Both brothers are home!|@M Which one did we bring back?|...I was hoping you knew." },
	{ FACE_TECH, "La la... la... HELP!!",
		"La la laaa...|@M You're singing?|I sing when I'm scared.|@G ME TOO!!|...Let's take turns.",
		"She sang the whole way home!|@M Was she still scared?|Nope!|...I was." },
	{ FACE_HEEL, "Take the BugFrag! TAKE IT!!",
		"Heh heh... I found a BugFrag!|@M Just one?|It took me all day...|@G That's GREAT!!|...You think so?",
		"That HeelNavi's back home!|@M Did he keep his BugFrag?|He gave it to me!|...It's the nicest one I've got." },
	{ FACE_NAVI_ROSE, "A-And on your left... VIRUSES!!",
		"I give tours of the Net!|@M Then how'd you get lost?|My group left without me."
		"|@G Did they get home OK!?|All twelve of 'em!",
		"His tour group came back for him!|@M All twelve?|Eleven!|...Gotta go!" },
};

static int who(int story) { return story < 0 ? 0 : story % PATROL_PASSENGERS; }

int patrol_passenger_face(int story) { return trip[who(story)].face; }
const char *patrol_passenger(int story) { return trip[who(story)].story; }
const char *patrol_plea(int story) { return trip[who(story)].plea; }
const char *patrol_regards(int story) { return trip[who(story)].cafe; }
