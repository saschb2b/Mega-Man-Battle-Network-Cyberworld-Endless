/* Mick, his Navi and the ones who hide (duty_mick.h). Mick whispers, and
 * he is worse at it than he thinks. His Navi is calm and dry. The shy ones
 * don't say much. */
#include "duty_mick_draw.h"

#include <stddef.h>
#include <stdio.h>
#include <string.h>

#include "duty.h"
#include "text.h"

/* ---- in the dark ---- */

/* What the tour guide has for his group (duty_mick_props.c's order) */
static const char *sight(const MickRoom *m) {
	static const char *const what[MICK_SPOTS] = {
		"a crate", "a cup", "a computer", "a teddy", "a shogi piece", "a chest", "a barrel", "a duck", "a robot"
	};
	static const char *const patter[] = { "Follow my flag!", "Please stay together!", "Any questions? ...No?" };
	static char line[48];
	int calls = m->shy[m->who].leg;
	if (m->sight < 0) return "And that was our tour!";
	if (calls && calls % 2 == 0) return patter[calls / 2 % 3];
	const char *side = m->spot[m->sight].at.x * MICK_PX < m->x ? "left" : "right";
	snprintf(line, sizeof line, "On your %s... %s!", side, what[m->spot[m->sight].thing]);
	return line;
}

/* "...Hi.", each in their own way */
static const char *hello(const MickRoom *m) {
	static const char *const says[MICK_WAYS] = {   /* (but the shy ones) */
		[WAY_SIGN] = "You can READ!?", [WAY_ASLEEP] = "*yawn* ...Morning?", [WAY_PRESENT] = "It's for you!", [WAY_MAP] = "You're not on my map!",
		[WAY_GONE] = "...You came back?", [WAY_SEAT] = "Thought you'd never ask!", [WAY_PHOTO] = "Say cheese!", [WAY_MORE] = "OK! You got me!",
		[WAY_BROTHERS] = "Both of us!", [WAY_SINGER] = "La la... Hi!", [WAY_HEEL] = "*huff* ...OK.", [WAY_GUIDE] = "Tips are welcome!"
	};
	const char *own = says[m->shy[m->who].way];
	return own ? own : m->who ? "...Is it safe?" : "...Hi.";
}

/* On the way home at last, and it's the wrong way */
static const char *const off_home[PATROL_PASSENGERS][2] = {
	{ "My sign says this way!", "...Wrong sign!" },
	{ "*yawn* Home... to bed...", "...Bed's THAT way!" },
	{ "Express delivery!", "...Wrong address!" },
	{ "I know the way now!", "...Upside down again!" },
	{ "It can't be far!", "...It IS far!" },
	{ "Home! To my sofa!", "...It's THAT way!" },
	{ "One more picture!", "...Better light there!" },
	{ "OK! Home this time!", "...Just one more look!" },
	{ "This way,bro!", "No,THAT way,bro!" },
	{ "La la! Off I go!", "...Wrong exit! La la!" },
	{ "Heh! I'm not lost!", "...I was TESTING you!" },
	{ "And here's the exit!", "...Our scenic route!" },
};

const char *mick_line(const MickRoom *m) {
	static const char *const call[MICK_WAYS] = {
		[WAY_GONE] = "Are they gone yet?", [WAY_MORE] = "Hee hee!", [WAY_BROTHERS] = "Not without my brother!"
	};
	switch (m->say) {
	case SAY_EEK: return m->who == 1 ? "WAAAH!" : "EEK!";
	case SAY_FOUND: return m->shy[m->who].count == 1 ? "Found me! Again!" : "Hee hee! One more!";
	case SAY_CALL: return m->shy[m->who].way == WAY_GUIDE ? sight(m) : call[m->shy[m->who].way];
	case SAY_SAFE: return hello(m);
	case SAY_ROAR: return "GRAAAH!!";
	case SAY_LAUGH: return "Heh heh heh!";
	case SAY_ACHOO: return m->who < 0 ? "ACHOO!! ...Sorry." : "ACHOO!";
	case SAY_THIS_WAY: return off_home[m->tonight % PATROL_PASSENGERS][0];
	case SAY_THAT_WAY: return off_home[m->tonight % PATROL_PASSENGERS][1];
	case SAY_NOT_AT: return "Shh! Not AT them!";
	case SAY_HOLD: return "Hold still...";
	case SAY_SLOWLY: return "Sloooowly...";
	case SAY_LOW: return "Psst! The light's going!";
	default: return NULL;
	}
}

/* ---- at the entrance ---- */

/* The first time, and then by how it went the last time */
static const char *greeting(int times, int last, bool along) {
	static const char *const well[] = {
		"Shh... You again. They asked for you.|@M Really!?|...Then they went and hid."
		"|@K Three of them! I'm NOT looking!",
		"@K They're teaching each other how to HIDE!|...And he read comics by our light."
		"|@M How much is left?|@K ENOUGH!|...Three of them.",
		"@M How many today?|Three. One just sneezed.|@K That was me!|...Three.",
		"@K I've been sitting here an HOUR!|He just got here.|@K ...It FELT like an hour!"
		"|Three of them. The light's yours."
	};
	enum { WELL = sizeof well / sizeof *well };
	if (!times)
		return "Shh...! Three of them went in there.|@M Should I call them?"
		       "|@K NO!! Dr.Hikari tried that! That's WHY they're hiding!"
		       "|...Take the light. Just not in their faces.";
	if (last == DUTY_PAST) return "@K You walked RIGHT past us!|@M You could've said something!|@K We were HIDING!|...Three of them. Take the light.";
	if (last != DUTY_WELL)
		return "Three more. They've heard of you.|@M Good things?|@K They heard your light's REALLY bright!"
		       "|...Beside them. Not at them.";
	if (along && times == 1) return "@K Your box is still here!|@M You kept it?|...Somebody was in it.|@K Three of them this time! Shh!";
	return well[times % WELL];
}

const char *mick_ask(bool again, int times, int last, bool along, bool gift) {
	static char line[512];
	if (again) return "They're still in there. All three.|@K I haven't looked ONCE!";
	snprintf(line, sizeof line, "%s%s", greeting(times, last, along),
		gift ? "|They'll have something for you. So does Mr.Prog.|@K You only get ONE!" : "");
	return line;
}

/* @N is whoever came out: tonight's Navi, in the face GutsMan will find */
static const char *with_face(const char *s, int face) {
	static const struct { int face; char mark; } marks[] = {
		{ FACE_NAVI_ROSE, '2' }, { FACE_NAVI_BROWN, '3' }, { FACE_TECH, '4' }, { FACE_TECH_GOLD, '5' }, { FACE_HEEL, 'H' }
	};
	static char line[512];
	char mark = '1';
	for (unsigned i = 0; i < sizeof marks / sizeof *marks; ++i) if (marks[i].face == face) mark = marks[i].mark;
	snprintf(line, sizeof line, "%s", s);
	for (char *c = line; (c = strstr(c, "@N")); ) c[1] = mark;
	return line;
}

/* What tonight's Navi says before they go */
static const char *const farewell[PATROL_PASSENGERS] = {
	"@N I left a sign in there.|@M What's it say?|@N SOMEBODY WAS HERE.",
	"@N *yawn* ...How long was I out?|@K Nobody tell him!!",
	"@N I kept the box!|@M What was in it?|@N Me!",
	"@N Wait... I'm on the wrong map!|@M You could've asked us.|@N I was HIDING!",
	"@N Are they gone yet?|@M I'm right next to you.|@N ...Are YOU gone yet?",
	"@N I wasn't even hiding.|@M What were you doing?|@N Sitting.",
	"@N I took a picture of everybody!|@M It's all black.|@N I know! You can't see ANYBODY!",
	"@N Let's go again!!|@K My neck hurts...|@N ...Just one more?",
	"@N We hid together so we wouldn't get lost!|@M And?|@N We got lost together.",
	"@N You didn't hear me,did you?|@M Not a note!|@N ...You're humming it.",
	"@N Heh heh... Was I scary?|@M Really scary!|@N I WAS!? ...I mean,GRAAAH!",
	"@N Eleven sights! Nobody at any of them!|@M Is that good?|@N Best tour I ever gave!"
};

const char *mick_tell(int out, int tonight, bool met, bool back) {
	static char line[512];
	if (back) return out ? "They left this with me.|They were too shy to wait." : "...They're still not looking at you.";
	if (!out) return "@M Nobody came out...|@K They looked at you,though!|Three times. I counted.";
	const char *left = out == 1 ? "Two of them are still in there.|@K I'll sit here! I've got ALL day!" : "One of them's still in there.|@K I'll sit here! I've got ALL day!";
	snprintf(line, sizeof line, "%s%s", met ? with_face(farewell[tonight % PATROL_PASSENGERS], patrol_passenger_face(tonight)) : left,
		out == 1 ? "|...This was in the light. It's yours." : "|They put these in the light.|...Take one. They're watching.");
	return line;
}

const char *mick_bye(int times, int face) {
	static const char *const bye[] = {
		"@K I'm off to find more of them!|He means he'll sit down somewhere.|@K SAME thing!",
		"@N ...Bye,MegaMan! Don't look!|@M I'm not looking!|@K That was a SMILE! ...I mean,I didn't look!",
		"We'll stay a while.|@K And not look!|...And not talk.|@K RIGHT!!"
	};
	return with_face(bye[times % 3], face);
}

/* Nothing to choose: nobody came, or he has had the other present */
const char *mick_small(int out, bool before, int face) {
	if (out) return before ? "Mr.Prog gave you something already?|@K Then you get what was under the crate!" : with_face("@N Thanks... for not looking.", face);
	return before ? "They know you now. Next time.|@K Look what I sat on!" : "...I saw a toe. That's a start.";
}

const char *mick_news(int out) {
	switch (out) {
	case MICK_WANTED: return "All three got home.|@M Did they say anything?|They waved. From behind a tree.";
	case 0: return "They still won't come out.|@K But they know my name! They yelled GO AWAY,MICK!";
	case 1: return "Two of them are still in there.|@K I read them my comics!|@M Through the door!?|@K One laughed! ONCE!";
	default: return "One of them's still in there.|@K I read him my comics!|@M Through the door!?|@K He laughed! ONCE!";
	}
}

const char *mick_town(int out) {
	if (out == MICK_WANTED) return "Lan! Three of them! And I didn't look ONCE!|@L How do you know there were three?|...I looked a little.";
	return "My neck hurts from not looking!|@L Did they come out?|Not yet. I left them a comic.|@L Which one!?|...Yours.";
}
