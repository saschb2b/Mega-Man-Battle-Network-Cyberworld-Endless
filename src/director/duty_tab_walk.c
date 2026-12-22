/* The way up, frame by frame: what the rules say happens (tab_walk) laid
 * out as stretches of road with a length each. duty_tab_cut.c draws from
 * the stretch they're on. */
#include "duty_tab.h"

#include "audio.h"

enum { LOW = 69, HIGH = 51, EVEN = 62, STEPS = 6, STEP_W = 6, STEP_H = 3 };

int tab_place_x(int place) { return PLACE_X + PLACE_W * place; }

/* On the lips between two places, where there's floor whatever they are */
int tab_glitter_x(int slot) { return slot ? tab_place_x(slot) + (slot == PLACES ? 4 : 0) : PLACE_X - 3; }

/* The floor under x. The stairs lead from the lower one to the upper. */
int tab_ground(int x) {
	for (int i = 0; i < PLACES; ++i) {
		if (tab.deal.place[i] != PLACE_STAIRS) continue;
		int in = x - tab_place_x(i) - 3;
		return in < 0 ? LOW : in >= STEPS * STEP_W ? HIGH : LOW - STEP_H * (in / STEP_W + 1);
	}
	return EVEN;
}

int tab_step_x(const TabLeg *l, int t) {
	int go = l->len - l->wait;
	if (t <= l->wait || go <= 0) return l->from;
	return l->from + (l->to - l->from) * (t - l->wait) / go;
}

/* ---- laid out ---- */

static void leg(int what, const TabStep *s, int from, int to, int wait, int speed) {
	if (tab.legs == LEGS) return;
	int way = to > from ? to - from : from - to;
	tab.leg[tab.legs++] = (TabLeg){ (uint8_t)what, s->place, s->thing, s->put, (int16_t)from, (int16_t)to, (int16_t)wait,
		(int16_t)(wait + 8 * way / speed) };
}

enum { STROLL = 8, TIRED = 5, QUICK = 13 };   /* eighths of a pixel a frame */

/* How long they fiddle with a thing before they go on, and how fast */
static int fiddle(const TabStep *s, int place, int *speed) {
	*speed = STROLL;
	switch (s->thing) {
	case THING_CAKE: *speed = QUICK; return 54;
	case THING_TEA: *speed = place == PLACE_STAIRS ? 10 : STROLL; return 50;
	case THING_LAMP: return place == PLACE_COLD ? 52 : 30;
	case THING_UMBRELLA: *speed = place == PLACE_WIND ? 6 : 5; return 18;
	case THING_BLANKET: return 24;
	case THING_ROPE: return 30;
	case THING_STOOL: return 74;
	case THING_RADIO: *speed = 9; return 20;
	default: return 22;
	}
}

static int cross(const TabStep *s, int x) {
	int kind = s->place < PLACES ? tab.deal.place[s->place] : PLACE_KINDS, from = tab_place_x(s->place) + 2, to = tab_place_x(s->place + 1) - 2, speed;
	if (s->what == STEP_USE) {
		if (x != from) leg(LEG_GO, s, x, from, 0, STROLL);
		int wait = fiddle(s, kind, &speed);
		leg(LEG_USE, s, from, to, wait, speed);
		return to;
	}
	if (s->what == STEP_FREE) {
		leg(LEG_GO, s, x, from, 0, STROLL);
		leg(LEG_FREE, s, from, to, 24, STROLL);
		return to;
	}
	/* They have to sit down for a while, and then on slowly. */
	int seat = s->place == PLACES ? tab_place_x(PLACES) + 10 : from + (kind == PLACE_GAP ? 3 : kind == PLACE_STAIRS ? 12 : 14);
	leg(LEG_GO, s, x, seat, 0, s->place == PLACES ? STROLL : 6);
	leg(LEG_SIT, s, seat, seat, 92, STROLL);
	return seat;
}

void tab_walk_plan(void) {
	int x = SEAT_X, sits = 0;
	tab.legs = tab.now = tab.t = tab.finds = 0;
	for (int i = 0; i < tab.walk.steps; ++i) {
		const TabStep *s = &tab.walk.step[i];
		int at = tab_glitter_x(s->place);
		switch (s->what) {
		case STEP_SNACK: leg(LEG_SNACK, s, x, x, 60, STROLL); break;
		case STEP_SHINE: case STEP_NO_ROOM: case STEP_SWAP:
			if (x != at) leg(LEG_GO, s, x, at, 0, STROLL);
			leg(s->what == STEP_SHINE ? LEG_SHINE : s->what == STEP_SWAP ? LEG_SWAP : LEG_FULL, s, at, at, s->what == STEP_SHINE ? 34 : 46, STROLL);
			x = at;
			break;
		case STEP_SIT:
			x = cross(s, x);
			if (++sits == tab_patience(&tab.deal) || s->place == PLACES) break;
			leg(LEG_GO, s, x, tab_place_x(s->place + 1) - 2, 0, TIRED);
			x = tab_place_x(s->place + 1) - 2;
			break;
		case STEP_USE: case STEP_FREE: x = cross(s, x); break;
		case STEP_AGAIN:
			leg(LEG_BACK, s, x, PLACE_X - 6, 44, QUICK);
			x = PLACE_X - 6;
			break;
		case STEP_HOARSE: leg(LEG_HOARSE, s, x, x, 60, STROLL); break;
		case STEP_HOME:
			leg(LEG_GO, s, x, EXIT_X, 0, STROLL);
			leg(LEG_TOP, s, EXIT_X, EXIT_X, 12, STROLL);
			break;
		default: leg(LEG_STAY, s, x, x, 20, STROLL);
		}
	}
}

/* ---- walked ---- */

static TabItem *carried(const TabLeg *l) { return l->put < tab.packed ? &tab.item[tab.order[l->put]] : NULL; }

/* A find's own square, the first one nothing lies in */
static void stow(void) {
	TabBag b = { 0 };
	for (int i = 0; i < tab.packed; ++i)
		if (tab.item[tab.order[i]].lies == IN_BAG) b.put[b.n++] = (TabPut){ tab.item[tab.order[i]].thing, tab.item[tab.order[i]].at };
	uint16_t free = tab.deal.room & (uint16_t)~tab_taken(&b);
	for (int i = 0; i < tab.finds; ++i) free &= (uint16_t)~(1u << tab.square[i]);
	int at = 0;
	while (at < PACK_W * PACK_H - 1 && !(free >> at & 1)) ++at;
	if (tab.finds < GLITTER) tab.square[tab.finds++] = at;
}

/* What can be heard of it, and what it does to the pack */
static void cue(const TabLeg *l, int t) {
	TabItem *it = carried(l);
	switch (l->what) {
	case LEG_USE:
		if (t == 2) tab_say(tab_cheers(&tab.deal, STEP_USE, l->thing, l->place), -1);
		if (l->thing == THING_CAKE || l->thing == THING_TEA) {
			if (t == 14 || t == 26 || t == 38) audio_sfx(SFX_GRAB);
			if (t == 48) audio_sfx(SFX_RECOVER);
		} else if (t == 8) audio_sfx(l->thing == THING_UMBRELLA ? SFX_DASH : l->thing == THING_ROPE ? SFX_THROW : l->thing == THING_LAMP ? SFX_SELECT : SFX_ITEM);
		if (it && t == 38 && l->thing == THING_CAKE) it->lies = USED_UP;
		if (it && l->thing == THING_STOOL && t == l->wait) it->lies = USED_UP;
		break;
	case LEG_SNACK: case LEG_HOARSE:
		if (t == 2) tab_say(tab_cheers(&tab.deal, l->what == LEG_SNACK ? STEP_SNACK : STEP_HOARSE, l->thing, l->place), -1);
		if (t == 14 || t == 26 || t == 38) audio_sfx(SFX_GRAB);
		if (it && t == 38 && l->thing == THING_CAKE) it->lies = USED_UP;
		break;
	case LEG_SHINE:
		if (t == 2) tab_say(tab_cheers(&tab.deal, STEP_SHINE, THINGS, l->place), -1);
		if (t == 6) audio_sfx(SFX_ITEM);
		if (t == 28) { stow(); audio_sfx(SFX_CHIP_OK); }
		break;
	case LEG_FULL:
		if (t == 8) { tab_say(tab_cheers(&tab.deal, STEP_NO_ROOM, THINGS, l->place), -1); audio_sfx(SFX_CANCEL); }
		break;
	case LEG_SWAP:
		if (t == 8) { tab_say(tab_cheers(&tab.deal, STEP_SWAP, l->thing, l->place), -1); audio_sfx(SFX_THROW); }
		if (it && t == 14) it->lies = USED_UP;
		break;
	case LEG_SIT:
		if (t == 4) { tab_say(tab_cheers(&tab.deal, STEP_SIT, l->thing, l->place), l->place); audio_sfx(SFX_CANCEL); }
		if (t == l->wait - 12) audio_sfx(SFX_STEP);
		break;
	case LEG_BACK:
		if (t == 6) tab_say(tab_cheers(&tab.deal, STEP_AGAIN, THINGS, l->place), -1);
		break;
	case LEG_FREE:
		if (t == 2) tab_say(tab_cheers(&tab.deal, STEP_FREE, THINGS, l->place), -1);
		if (t == 14 && tab.deal.navi == LOST_CAMERA) audio_sfx(SFX_REVEAL);
		break;
	case LEG_TOP:
		if (!t) audio_sfx(SFX_GOT);
		break;
	default: break;
	}
}

bool tab_walk_tick(void) {
	const TabLeg *l = &tab.leg[tab.now];
	cue(l, tab.t);
	++tab.t;
	/* A cheer from up here gets them back on their feet. */
	if (l->what == LEG_SIT && !tab.still && tab.t > 20 && tab.t < l->wait - 14) {
		tab.t += 10;
		if (tab.t > l->wait - 14) tab.t = l->wait - 14;
	}
	if (tab.t < l->len) return true;
	tab.t = 0;
	return ++tab.now < tab.legs;
}
