/* legend_lines.h. The legends are copies too, as everything in the
 * Endless Net is but Bass: the older Net's strongest, which the Net kept
 * when it copied the older Nets. Each speaks as his game made him, in our
 * words (BN5's and BN4's text is never copied): BN5's Bass and BN4's cold
 * and short as BN6's (docs/voice/rules.md, the super bosses), BN4's the
 * older and wilder; Nebula Grey as the dark itself, never as a Navi; Duo a
 * judge come from far away. MegaMan senses a legend before they have met
 * and never names him (docs/game/meta/what-megaman-knows.md); his warning
 * at the fork is what he feels, stronger than any guardian. Unmarked boxes
 * are the legend's own. */
#include "legend_lines.h"

#include <stdio.h>

#include "guardians.h"
#include "legend.h"

/* (a meeting without a result is no rematch, as the guardians' greeting has it) */
static bool fought(const Rival *r) { return r->megaman_won || r->navi_won; }

/* His lines: the first meeting, a rematch at each step, after he won the last, and his last word at each step */
typedef struct {
	int navi;
	const char *first, *again[3], *revenge, *fall[3];
} LegendLines;

static const LegendLines lines[] = {
	{ LEGEND_BN5_BASS,
		"@M L-Lan... That signal!|@M It's Bass!!|...Hmph.|So this Net copied me,too.|@L He KNOWS he's a copy!?|"
		"Copy or not... I am Bass.|Show me your strength,MegaMan.",
		{ "...Hmph. You again.|This time I won't hold back.", "You beat me once,MegaMan.|That won't happen twice.",
			"This Net made me stronger.|Can you keep up,MegaMan?" },
		"Back for more?|Then fall again.",
		{ "Hmph... Not bad.|Even a copy remembers this.", "Grr... Again!?|...Next time,MegaMan.", "...Hmph.|You've grown,MegaMan." } },
	{ LEGEND_BN4_BASS,
		"@M Lan! That signal's Bass's!|@L Bass!? Down here too!?|@M He feels... older,Lan.|...Older? Hmph.|"
		"I was the strongest then.|I still am. Come,MegaMan.",
		{ "Hmph. You came back.|I won't fall twice.", "You think you've won?|I haven't shown you all of it.",
			"Feel it,MegaMan.|This is my full power." },
		"Still alive? Hmph.|Then be deleted again.",
		{ "Grr... Remember this,MegaMan.", "...Again!? Impossible...!", "Hmph... You're strong.|...For now." } },
	{ LEGEND_NEBULA_GREY,
		"@M Lan... It's so dark here...|@L Wh-What IS that thing!?|Darkness... never ends.|Every DarkChip fed me.|"
		"@M That flame... It's alive,Lan!|It will swallow you whole.",
		{ "You scattered me once.|The dark always gathers again.", "You scattered me again...|Yet here I am.",
			"The dark runs deeper now.|No light is left to you." },
		"You were swallowed before.|Return to the dark.",
		{ "The dark... breaks apart...", "Light... again...!?", "The dark... will... return..." } },
	{ LEGEND_DUO,
		"@M Lan,look up! Something's coming!|@L Whoa! What IS that!?|I am Duo.|I came to judge this Net.|"
		"@M Judge it!?|Show me what your kind is worth.",
		{ "You passed my judgment once.|I judge you again.", "Twice you have stood.|Stand once more.",
			"This Net grows darker.|My judgment grows harsher." },
		"Your kind was found wanting.|I judge you again.",
		{ "...You are worthy.|For now.", "Again... you stand.|Interesting.", "...Your kind may yet change." } },
};
#define NLINES (int)(sizeof lines / sizeof *lines)

static const LegendLines *of(int navi) {
	for (int i = 0; i < NLINES; ++i)
		if (lines[i].navi == navi) return &lines[i];
	return &lines[0];
}

static int clamp_step(int step) { return step < 0 ? 0 : step > 2 ? 2 : step; }

/* (no word on how to fight him before the call: MegaMan never coaches, docs/voice/rules.md, What nobody says) */
const char *legend_intro(int navi, int step, const Rival *r) {
	static char buf[640];
	const LegendLines *l = of(navi);
	const char *said = !fought(r) ? (r->met ? l->again[0] : l->first) : r->last == RIVAL_NAVI_WON ? l->revenge : l->again[clamp_step(step)];
	snprintf(buf, sizeof buf, "%s|@L Battle routine,set!|@M Execute!!", said);
	return buf;
}

const char *legend_defeat(int navi, int step) { return of(navi)->fall[clamp_step(step)]; }

void legend_card(int navi, int step, const char **top, const char **sub) {
	*top = "A legend of the older Net";
	static const char *const firsts[] = { "Bass,as the older Net knew him", "Bass,as he was", "The darkness itself", "Come to judge the Net" };
	int k = (int)(of(navi) - lines);
	step = clamp_step(step);
	*sub = step == 2 ? "Stronger with every Net" : step == 1 ? "He remembers your battle" : firsts[k];
}

const char *legend_name(int navi, int version) {
	static char buf[32];
	static const char *const bn4_bass[4] = { "Bass", "BassSP", "BassXX", "BassXX" };
	static const char *const marks[4] = { "", " V2", " V3", " SP" };
	int v = version < 0 ? 0 : version > 3 ? 3 : version;
	if (navi == LEGEND_BN4_BASS) return bn4_bass[v];
	const Guardian *g = guardian(navi);
	snprintf(buf, sizeof buf, "%s%s", g && g->name ? g->name : "???", marks[v]);
	return buf;
}

const char *legend_reward_head(int navi) {
	static char buf[64];
	const Guardian *g = guardian(navi);
	snprintf(buf, sizeof buf, "MegaMan picked up the data %s dropped!", g && g->name ? g->name : "it");
	return buf;
}

/* (no word on the battle data it holds, as a super boss's: docs/voice/rules.md, What nobody says) */
const char *legend_reward_words(int navi) {
	return navi == LEGEND_NEBULA_GREY ? "@M The darkness left this behind...|@M Lan,it's GigaChip data!"
		: navi == LEGEND_DUO ? "@M Duo left something,Lan!|@M It's a GigaChip!"
		: "@M Bass's copy dropped this!|@M Lan,it's GigaChip data!";
}

/* (the warning: what waits down the legend's way, as MegaMan feels it; sensed, never named, before they have met) */
const char *legend_read(int navi, bool known) {
	static char buf[200];
	if (known) {
		const Guardian *g = guardian(navi);
		snprintf(buf, sizeof buf, "@M %s is down this way!|@M Stronger than any guardian,Lan.", g && g->name ? g->name : "It");
		return buf;
	}
	if (navi == LEGEND_NEBULA_GREY) return "@M Lan,it's so dark down this way...|@M Something old is there. And huge!";
	if (navi == LEGEND_DUO) return "@M Something's down this way,Lan...|@M It's not from this Net at all!";
	return "@M A dark signal's down this way!|@M It's stronger than any guardian!";
}

const char *legend_fact(void) { return "Beyond any guardian"; }

const char *legend_arrival(int navi, bool known) {
	static char buf[160];
	const Guardian *g = guardian(navi);
	if (known && g && g->name) snprintf(buf, sizeof buf, "@M %s's waiting at the end,Lan.|@L Then let's get ready!", g->name);
	else snprintf(buf, sizeof buf, "@M That old signal's at the end,Lan...|@L Then let's get ready!");
	return buf;
}

const char *legend_brief(int navi, bool known) {
	static char buf[160];
	const Guardian *g = guardian(navi);
	if (known && g && g->name) snprintf(buf, sizeof buf, "@M %s waits at the end...|", g->name);
	else snprintf(buf, sizeof buf, "@M An old signal waits at the end...|@M Stronger than any guardian,Lan.|");
	return buf;
}

const char *legend_last_stop(int navi, bool known) {
	static char buf[120];
	const Guardian *g = guardian(navi);
	if (known && g && g->name) snprintf(buf, sizeof buf, "@M %s is just ahead,Lan!|@M ", g->name);
	else snprintf(buf, sizeof buf, "@M That old signal's just ahead,Lan!|@M ");
	return buf;
}

const char *legend_signal(void) { return "An old signal waits at the end"; }

const char *legend_rumor(void) { return "Did you hear?|Something old woke up down here...|It's no guardian,either!"; }
