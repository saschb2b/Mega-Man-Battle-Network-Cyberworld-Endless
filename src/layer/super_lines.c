/* super_lines.h. Bass is BN6's legend, real where everything else in the
 * Endless Net is a copy: few words, cold, "Hmph.", MegaMan by his name,
 * the strong his prey; beaten, a vow. The Cybeast never speaks: it roars,
 * with its own face, while MegaMan, Lan and Dad speak (docs/voice/rules.md, the
 * cast). Unmarked boxes are the boss's own. */
#include "super_lines.h"

#include <stdbool.h>
#include <stdio.h>

#include "bn5_cross.h"
#include "net.h"
#include "run.h"
#include "save.h"
#include "story.h"
#include "super_boss.h"

/* (a meeting without a result, the run left or lost elsewhere, is no
 * rematch, as the guardians' greeting has it) */
static bool fought(const Rival *r) { return r->megaman_won || r->navi_won; }

static bool bringing_power(void) {
	return run.soul_start == BN5_BASS_GOLD || run.soul_start == BN5_BASS_SILVER;
}

bool bass_promise(void) {
	return run.side_kind == LAYER_SECRET && bringing_power() && !(profile.heard & HEARD_BASS) &&
		rival(SUPER_BASS)->megaman_won >= 2;
}

static const char *bass_meeting(int version, const Rival *r) {
	if (!fought(r))
		return r->met ? "Back again,MegaMan?|@M Ready,Lan?|@L You bet!" :
			"@L W-Whoa! Someone was in that stone!?|@M Bass!!|@L MegaMan,get back!!|"
			"Hmph. Still taking orders?|@M Lan's my partner!|@M Ready,Lan?|@L You bet!|Then let him watch you fall.";
	if (version == SUPER_BASS_SP && r->megaman_won == 1) {
		if (r->last == RIVAL_NAVI_WON)
			return "He answered last time. You still lost.|@L And I'll answer every time!|Then fall together.";
		return "@E Ready,Lan?|@L ...|@E Answer me,Lan!!|@L ...You're not MegaMan.|How did you know?|"
			"@L He'd wait.|@M As long as it takes,Lan.|@L ...I'm ready!";
	}
	if (!r->megaman_won) return "Back to be deleted again?|@M Ready,Lan?|@L You bet!!";
	if (bass_promise()) {
		if (r->last == RIVAL_NAVI_WON)
			return "You came back...again?|@L We made a promise,Bass!|Hmph. Then keep it!";
		if (version == SUPER_BASS_BX && r->megaman_won == 2)
			return "You brought my power.|@M And you took the Cybeast's!?|@L We promised you a rematch,Bass!|Then show me!";
		return "You brought my power.|@L We promised,didn't we?|You could've kept it and run.|"
			"@M We came to fight you,Bass!|...Then show me what you made of it!";
	}
	if (r->last == RIVAL_NAVI_WON) return "Hmph. Back again?|Then be deleted again.";
	/* (his form the first time he comes as Bass BX: the beast's data) */
	if (version == SUPER_BASS_BX && r->megaman_won == 2)
		return "Feel it,MegaMan? The beast's power.|Its data lay scattered. I took it.|@M Lan... Bass absorbed the Cybeast!|@L N-No way...!";
	if (bringing_power()) return "Lan.|@L Yeah,Bass?|Keep up this time.|@M Ready,Lan?|@L You bet!!";
	if (r->megaman_won >= 3) return "You keep getting stronger,MegaMan.|Good. Then deleting you means something.";
	return "MegaMan... I've been waiting.|Every copy down here made me stronger.|@M His signal's darker than before,Lan!";
}

static const char *beast_meeting(const Rival *r) {
	/* (what he takes it for, until he knows better: docs/game/unknown-caller.md) */
	if (!fought(r) && story_told(CAMP_TYPED))
		return "@B GRRRAAAAH!!|@M L-Lan... It's a Cybeast!|@L Gregar!? But the beast's in you!|@M The Net copied it... from the beast in me!|"
			"@D Lan,MegaMan! It's Dad!|@D It's awake! Put it back to sleep!";
	if (!fought(r))
		return "@B GRRRAAAAH!!|@M L-Lan... It's a Cybeast!|@L Gregar!? But the beast's in you!|@M The Net copied it... from the beast in me!|"
			"@D Lan,MegaMan! It's Dad!|@D That beast's what's been copying everything!|@D Delete it,you two!";
	if (r->last == RIVAL_NAVI_WON) return "@B GRRRRR...|@M It beat us last time,Lan.|@L Not this time! We're ready!";
	if (r->megaman_won >= 3) return "@B GRRRAAAH!!|@M The Net keeps copying it,Lan...|@L And we keep winning!";
	return "@B GRRRRAAAAH!!|@M It's back,Lan... and stronger.|@M It copied our last battle!|@L Then we'll beat it again!";
}

/* (no word on how to fight him before the call: MegaMan never coaches, as
 * a guardian's meeting has none, docs/voice/rules.md, What nobody says) */
const char *super_intro(int navi, int version, const Rival *r) {
	static char buf[640];
	snprintf(buf, sizeof buf, "%s|@L Battle routine,set!|@M Execute!!", navi == SUPER_BASS ? bass_meeting(version, r) : beast_meeting(r));
	return buf;
}

const char *super_defeat(int navi, int version) {
	if (navi == SUPER_CYBEAST) return "@B Grrr...rrrr......|@M It's... going quiet,Lan.";
	if (bass_promise())
		return "@M Bass... Want your power back?|Keep it.|@L Huh!? Then why'd you ask us to...|"
			"I wanted to see if you'd come back.|@M Bass...|I called his name until I lost my voice.|"
			"@M Dr.Cossak...|...|Lan.|@L Yeah,Bass?|...You answered.|"
			"@L You could've used your own voice all along.|Hmph. Next time,I win.";
	if (version == SUPER_BASS_BX) return "Even the beast's power...!?|...Remember this,MegaMan.";
	if (version == SUPER_BASS_SP && rival(SUPER_BASS)->megaman_won == 1)
		return "...I used to wait,too.|@M For Dr.Cossak...?|...|@L Bass...|Hmph. Take my power,MegaMan.|"
			"Bring it back here.|@L You want a rematch!?|Promise me.|@L ...You got it,Bass!";
	if (version == SUPER_BASS_SP) return "...Again? Grr...|This isn't over,MegaMan.";
	return "Get Ability...!|@M Lan! He's taking my battle data!!|@E Ready,Lan?|@L Huh? MegaMan!?|"
		"@M Lan,that wasn't me!|@L That came from Bass!!|Hmph. Even your voice is mine.";
}

/* (BN6's own moves for them, watched in god mode, Bass's 1800 and
 * Gregar's 2500: his cape takes no damage, and comes off as he steps up
 * to his front column to blast the panels he lights; his wheels roll in
 * along two rows and turn into ours; his arm cannon fires down his row
 * with no panel lit. Every attack of the Cybeast's lights the panels it
 * lands on: its rocks, its lightning's path, its fireball, its claws'
 * swipe, its charge down a row) */
const char *super_tip(int navi) {
	if (navi == SUPER_BASS)
		return "His cape stops our shots cold!|@M Up front,he blasts the lit panels.|@M Dark wheels roll in,then turn into our row!|"
			"@M His arm cannon fires down his row. No yellow!|@M His cape comes off as he attacks. Strike then!";
	if (navi == SUPER_CYBEAST)
		return "It lights our panels before every attack!|@M Rocks,lightning and fire come down on them.|@M Its claws and its charge,too!|"
			"@M Keep off the lit panels,and keep shooting!";
	return NULL;
}

const char *super_rumor(int navi) {
	return navi == SUPER_CYBEAST ? "Did you hear?|The floor down here keeps shaking...|Something huge is waking up!" : NULL;
}

const char *super_reward_head(int navi) {
	return navi == SUPER_BASS ? "MegaMan picked up the data Bass dropped!" : "MegaMan downloaded the Cybeast's data!";
}

void super_card(int navi, int version, int depth, const char **top, const char **sub) {
	static char bottom[40];
	if (navi == SUPER_CYBEAST) {
		int net = (depth - 1) / CYCLE_LAYERS + 1;
		if (net > 1) snprintf(bottom, sizeof bottom, "The bottom of Net V%d", net);
		else snprintf(bottom, sizeof bottom, "The bottom of the Net");
		*top = bottom;
		*sub = "The Cybeast";
		return;
	}
	*top = "Master of the Secret Area";
	if (bass_promise()) {
		*sub = "A promise kept";
		return;
	}
	if (version == SUPER_BASS_SP && rival(SUPER_BASS)->megaman_won == 1) {
		*sub = "The voice at the gate";
		return;
	}
	*sub = version == SUPER_BASS_BX ? "The beast's power is his" : version == SUPER_BASS_SP ? "Stronger with every copy" : "Not a copy";
}

/* (no word on the battle data it holds: the tip is simply there next time,
 * and MegaMan never explains it, docs/voice/rules.md, What nobody says) */
const char *super_reward_words(int navi, int version) {
	if (navi == SUPER_BASS && bass_promise())
		return "@M He left a GigaChip!|@L Look where he stood!|@M The ring... It's whole!";
	if (navi == SUPER_BASS && version == SUPER_BASS_SP && rival(SUPER_BASS)->megaman_won == 1)
		return "@L Another GigaChip!|@M Wait,Lan! There's a file with it...";
	return navi == SUPER_CYBEAST ? "@M The Cybeast's data,Lan!|@M There's a GigaChip in it!"
		: version == SUPER_BASS_BX ? "@M Some of the beast's power...|@M He left it behind,Lan!"
		: version == SUPER_BASS_SP ? "@M He dropped data again,Lan!|@M Another GigaChip!"
		: "@M Bass dropped this as he went...|@M Lan,it's GigaChip data!";
}
