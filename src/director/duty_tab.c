/* Tab's Navi sends a box to somebody who can't take another step
 * (docs/game/friend-duties/rescue-pack.md). The phone rings, they say
 * what's wrong, everything has to go in, and Lan's Beat flies it over. Up
 * to three calls, and nothing hurries. duty_tab_pack.c is the packing. */
#include "duty_tab.h"

#include "achievements.h"
#include "audio.h"
#include "cafe_game.h"
#include "emu.h"

TabScene tab;

/* Green Town, 18 bars at 114 a minute: a lead, a second voice, the bass,
 * drums and a pad. The drums and the second voice come in as the box
 * fills up. */
enum { BN6 = 0, SONG = 0x08, VOICE_TWO = 1, DRUMS = 3, WHOLE = 256 };

void tab_say(int who, const char *line, int hold) {
	if (tab.voice.line != line || tab.voice.who != who) tab.voice.age = 0;
	tab.voice.line = line;
	tab.voice.who = who;
	tab.voice.hold = hold;
}

void tab_part(int part) {
	tab.part = part;
	tab.age = 0;
}

/* ---- the calls ---- */

/* Tonight's lost Navi, then two of the others who aren't home yet */
static void callers(void) {
	uint32_t h = duty_here() * 2654435761u;
	tab.navi[0] = duty_lost();
	for (int n = 1; n < CALLS; ++n)
		for (int k = 0; k < 2 * LOST_COUNT; ++k) {
			int who = (int)((h >> 8 * n & 255) + (uint32_t)k) % LOST_COUNT;
			if (who == tab.navi[0] || (n > 1 && who == tab.navi[1]) || (k < LOST_COUNT && duty_home(who))) continue;
			tab.navi[n] = who;
			break;
		}
}

/* Bigger from call to call, and from job to job */
static int size(int call) {
	static const uint8_t of[][CALLS] = { { 0, 1, 2 }, { 1, 2, 2 }, { 1, 2, 3 } };
	int times = friendship.duty[FRIEND_TAB].times;
	return of[times < 2 ? times : 2][call];
}

static void deal(int call) {
	tab.call = call;
	tab.box = tab_deal(duty_here() + 0x5EEDu * (uint32_t)call, tab.navi[call], size(call));
	tab.ways = tab_ways(&tab.box, false, tab.way, WAYS_MOST + 1);
	for (int i = 0; i < tab.box.n; ++i) {
		tab.put[i] = (TabPut){ .thing = tab.box.thing[i] };
		tab.item[i] = (TabItem){ .lies = TO_COME, .wait = (uint8_t)(TOSS + TOSS_NEXT * i) };
	}
	if (tab.box.packed) {
		tab.put[0] = tab.box.way[0];
		tab.item[0].lies = IN_BOX;
	}
	tab.held = -1;
	tab.at = tab.box.packed;
	tab.clashes = tab.down = 0;
	tab.voice.hello = 0;
	tab.leaving = false;
	tab_idea_wait(true);
}

/* ---- the song ---- */

int tab_level(void) {
	int n = 0;
	if (tab.part >= PART_READY && tab.part <= PART_THERE) return WHOLE;
	if (tab.part != PART_PACK) return 0;
	for (unsigned in = tab_in(); in; in &= in - 1) ++n;
	return WHOLE * n / (tab.box.n + 1);
}

static void song_opens(void) {
	audio_theme_part(DRUMS, 0, 0);
	audio_theme_part(VOICE_TWO, 0, 0);
}

static void play_along(int was) {
	int now = tab_level();
	if (now == was) return;
	audio_theme_part(DRUMS, now, 40);
	audio_theme_part(VOICE_TWO, now < WHOLE / 2 ? 0 : 2 * now - WHOLE, 40);
}

/* ---- the parts ---- */

static bool lands(int i) { return tab.item[i].lies != TO_COME && !tab.item[i].fly; }

/* The box lands on the counter, then one thing after the other. A has them
 * all come at once. */
static void call(uint32_t press) {
	int t = tab.age, last = tab.box.n - tab.box.one_more;
	bool all = true;
	if (t == 1) audio_sfx(SFX_CUSTOM_OPEN);
	if (t == 6) tab_say(SAYS_LOST, tab_hello(tab.box.navi, tab.voice.hello++, 0), CASE_LANDS + 70);
	if (t == CASE_LANDS) audio_sfx(SFX_SHOCKWAVE);
	for (int i = 0; i < last; ++i) {
		TabItem *item = &tab.item[i];
		if (item->lies == TO_COME) {
			if (press & KEY_A && item->wait > 1 + 3 * i && t > CASE_LANDS) item->wait = (uint8_t)(1 + 3 * i);
			if (!--item->wait) tab_throw(i);
		}
		all &= lands(i);
	}
	if (all) tab_part(PART_PACK);
}

static void ring(uint32_t press) {
	if (!tab.call || press & (KEY_A | KEY_START)) {
		tab_say(SAYS_LOST, NULL, 0);
		if (tab.call) audio_sfx(SFX_CONFIRM);
		tab_part(PART_CALL);
	} else if (press & KEY_B) {
		audio_sfx(SFX_CANCEL);
		tab_part(PART_GLAD);
	} else if (tab.age == 1) tab_say(SAYS_NAVI, tab_rings(tab.call), 60);
}

static void ready(uint32_t press) {
	if (tab.age == 1) {
		audio_sfx(SFX_ITEM);
		tab_say(SAYS_LOST, tab_ready(tab.box.navi), 0);
	}
	if (tab.age < READY_WAVE || !(press & (KEY_A | KEY_START))) return;
	audio_sfx(SFX_CONFIRM);
	tab_part(PART_JACK);
}

static void jack(uint32_t press) {
	int t = tab.age;
	if (t == JACK_TYPES) tab_say(SAYS_LAN, tab_jack_in(), 0);
	if (press & KEY_A && t > JACK_TYPES && t < JACK_SHOUTS) t = tab.age = JACK_SHOUTS;
	if (t == JACK_SHOUTS) audio_sfx(SFX_JACK_IN);
	if (t == JACK_CLEAR) tab_say(SAYS_LAN, NULL, 0);
	if (t == JACK_IN) audio_sfx(SFX_MATERIALIZE);
	if (t == JACK_SHUT) audio_sfx(SFX_GUARD);
	if (t == JACK_GRIP) tab_part(PART_LIFT);
}

static void lift(void) {
	if (tab.age == 4 || tab.age == LIFT_PULLS / 2) audio_sfx(SFX_WIND);
	if (tab.age == LIFT_PULLS) audio_sfx(SFX_DASH);
	if (tab.age == LIFT_GONE) tab_part(PART_THERE);
}

/* The box is shut again once everything has shown itself. */
int tab_shown(void) { return THERE_SHOW + SHOW_NEXT * (tab.box.n - 1) + SHOWN; }

/* A runs ahead: to the opening, to the way home, and back to the shop. */
static void there(uint32_t press) {
	enum { LAST_WORD = 36 };   /* it stays that long where they stood */
	int t = tab.age, off = tab_shown() + STOW, over = off + tab_run_len();
	if (press & KEY_A && t > THERE_DOWN) t = tab.age = t < THERE_OPEN ? THERE_OPEN : t < off ? off : over;
	if (t == THERE_DOWN) audio_sfx(SFX_STEP);
	if (t == THERE_OPEN) audio_sfx(SFX_ITEM);
	if (t == THERE_SAYS || (t == off && !tab.voice.line)) tab_say(SAYS_LOST, tab_opens(tab.box.navi), 0);
	if (t == off) audio_sfx(SFX_DASH);
	if (t == off + LAST_WORD) tab_say(SAYS_LOST, NULL, 0);
	if (t < over) return;
	tab_say(SAYS_LOST, NULL, 0);
	tab_part(PART_BACK);
}

static void bird_back(void) {
	if (tab.age == 1) tab.prize = tab_prize(tab.sent + 1);
	if (tab.age == BACK_DROP) {
		++tab.sent;
		audio_sfx(SFX_GOT);
	}
	if (tab.age < BACK_OVER) return;
	if (tab.call + 1 == CALLS) { tab_part(PART_GLAD); return; }
	deal(tab.call + 1);
	tab_part(PART_RING);
}

/* However many it were. With none there's nothing to be glad about. */
static void glad(void) {
	if (!tab.sent) { tab.end = DUTY_NEVER; duty_stage_close(); return; }
	if (tab.age == 1) {
		tab.end = DUTY_WELL;
		tab_say(SAYS_NAVI, NULL, 0);
		duty_stage_result(WON);
	}
	if (tab.age == GLAD_SHORT) duty_stage_close();
}

static void play(uint32_t keys, uint32_t press) {
	int was = tab_level();
	++tab.tick;
	++tab.age;
	++tab.still;
	++tab.voice.age;
	if (tab.voice.hold) --tab.voice.hold;
	tab_things();
	switch (tab.part) {
	case PART_RING: ring(press); break;
	case PART_CALL: call(press); break;
	case PART_PACK: tab_pack(keys, press); break;
	case PART_READY: ready(press); break;
	case PART_JACK: jack(press); break;
	case PART_LIFT: lift(); break;
	case PART_THERE: there(press); break;
	case PART_BACK: bird_back(); break;
	default: glad();
	}
	play_along(was);
}

/* ---- the way through it ---- */

const DutyStage tab_stage = { .play = play, .draw = tab_draw, .shut = tab_draw_end, .game = BN6, .song = SONG, .open = song_opens };

void tab_begin(int row) {
	(void)row;
	tab = (TabScene){ .end = DUTY_NEVER };
	callers();
	deal(0);
}

/* (asked once, as the scene has closed) */
int tab_how(void) {
	if (tab.end == DUTY_WELL) {
		duty_lost_heard();
		tab_remember();
		if (tab.sent == CALLS) achievement_earn(AC_BOXES);
	}
	return tab.end;
}

static void describe(const Patrol *p, FILE *f) {
	(void)p;
	TabPrize z = tab_prize_kept();
	fprintf(f, "rescueprize %d chips %d %d %d price %d\n", z.n, z.chip[0], z.chip[1], z.chip[2], z.price);
	if (!duty_stage_up()) return;
	static const char *const part[] = { "ring", "call", "pack", "ready", "jack", "lift", "there", "back", "glad" };
	const TabBox *b = &tab.box;
	fprintf(f, "rescuepack %s age %d call %d of %d sent %d navi %d\n", part[tab.part], tab.age, tab.call + 1, CALLS, tab.sent, b->navi);
	fprintf(f, "rescuebox %d by %d socket %d things %d ways %d\n", b->w, b->h, b->socket, b->n, tab.ways);
	int in = 0;
	for (unsigned m = tab_in(); m; m &= m - 1) ++in;
	fprintf(f, "rescuepad at %d held %d in %d clashes %d idea %d\n", tab.at, tab.held, in, tab.clashes, tab.idea);
	for (int i = 0; i < b->n; ++i)
		fprintf(f, "rescuething %d is %d turn %d lies %d at %d x %d y %d goes %d turn %d\n", i, tab.put[i].thing, tab.put[i].turn, tab.item[i].lies,
			tab.put[i].at, tab.item[i].x, tab.item[i].y, b->way[i].at, b->way[i].turn);
	fprintf(f, "rescuesays %s\n", tab.voice.line ? tab.voice.line : "");
}

const Duty duty_tab = { .plan = &tab_plan, .describe = describe, .news = tab_news, .town = tab_town };
