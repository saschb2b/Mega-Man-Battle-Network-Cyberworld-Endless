/* The pad over Tab's counter. It hops from thing to thing. The one in hand
 * goes over the box a square at a time and turns about its middle. It
 * always goes in: whatever was in its way hops back onto the counter.
 * Things that can't lie like that say so at once and nothing is lost. */
#include "duty_tab.h"

#include <stdlib.h>

#include "audio.h"
#include "director.h"
#include "emu.h"

enum { STEP = 5, HOP = 16, HIGH = 22, REPEAT_FIRST = 14, REPEAT = 5, TURN_STEP = 15 };
enum { IDEA_FIRST = 45 * 60, IDEA_NEXT = 25 * 60 };
enum { LINE_HOLD = 90, RESTS = 9, READS = 104, HEARD = 45 };

/* ---- where everything is ---- */

unsigned tab_in(void) {
	unsigned in = 0;
	for (int i = 0; i < tab.box.n; ++i)
		if (tab.item[i].lies == IN_BOX) in |= 1u << i;
	return in;
}

/* The present: it stays where it is. */
static bool tab_kept(int i) { return tab.box.packed && !i; }

static const TabForm *form(int i) { return tab_form(tab.put[i].thing, tab.put[i].turn); }
static uint32_t mask(int i) { return tab_mask(&tab.box, &tab.put[i]); }

/* The squares everything but `i` has */
static uint32_t others(int i) {
	uint32_t m = 0;
	for (int k = 0; k < tab.box.n; ++k)
		if (k != i && tab.item[k].lies == IN_BOX) m |= mask(k);
	return m;
}

static int count(uint32_t m) {
	int n = 0;
	for (; m; m &= m - 1) ++n;
	return n;
}

/* Where its carton's corner belongs just now */
static SDL_Point spot(int i) {
	if (tab.item[i].lies == ON_COUNTER) return (SDL_Point){ tab.box.x[i], tab.box.y[i] };
	return (SDL_Point){ tab_box_x(&tab.box) + tab.put[i].at % BOX_W * SQUARE, tab_box_y(&tab.box) + tab.put[i].at / BOX_W * SQUARE };
}

static SDL_Point middle(int i) {
	SDL_Point p = spot(i);
	return (SDL_Point){ p.x + form(i)->w * SQUARE / 2, p.y + form(i)->h * SQUARE / 2 };
}

/* On its way there from where it is */
static void send(int i, int len, int high) {
	TabItem *t = &tab.item[i];
	t->from_x = t->x;
	t->from_y = t->y;
	t->fly = t->len = (uint8_t)len;
	t->high = (uint8_t)high;
}

/* It lies another way, about the same middle. The picture catches up. */
static void lie(int i, int to) {
	TabPut *p = &tab.put[i];
	TabItem *t = &tab.item[i];
	const TabForm *was = form(i);
	int quarters = (p->turn - to) & 3;
	p->turn = (uint8_t)(to & 3);
	t->angle = (int16_t)(t->angle + (quarters == 3 ? -90 : 90 * quarters));
	t->x = (int16_t)(t->x + (was->w - form(i)->w) * SQUARE / 2);
	t->y = (int16_t)(t->y + (was->h - form(i)->h) * SQUARE / 2);
}

void tab_things(void) {
	for (int i = 0; i < tab.box.n; ++i) {
		TabItem *t = &tab.item[i];
		if (t->lies == TO_COME) continue;
		if (t->shake) --t->shake;
		if (t->angle) t->angle = (int16_t)(abs(t->angle) <= TURN_STEP ? 0 : t->angle - (t->angle > 0 ? TURN_STEP : -TURN_STEP));
		if (t->fly) --t->fly;
		SDL_Point p = spot(i);
		int gone = t->len - t->fly, hop = t->len ? 4 * t->high * gone * t->fly / (t->len * t->len) : 0;
		t->x = (int16_t)(p.x - (t->len ? (p.x - t->from_x) * t->fly / t->len : 0));
		t->y = (int16_t)(p.y - (t->len ? (p.y - t->from_y) * t->fly / t->len : 0) - hop);
	}
}

/* Tab's Navi throws it over the counter. Nothing that has to stay upright
 * goes head over heels. */
void tab_throw(int i) {
	TabItem *t = &tab.item[i];
	t->lies = ON_COUNTER;
	t->x = (int16_t)(NAVI_X - form(i)->w * SQUARE / 2);
	t->y = (int16_t)(EDGE_Y - 6 - form(i)->h * SQUARE / 2);
	send(i, TOSSED, 24);
	if (!(tab_stickers(tab.put[i].thing) & STICK_UP)) t->angle = (int16_t)(spot(i).x < NAVI_X ? 300 : -300);
	audio_sfx(SFX_THROW);
}

/* ---- what's wrong with it ---- */

static bool everything(void) { return tab_in() == (1u << tab.box.n) - 1; }

/* It's looked over whenever something has moved. `i` went in last, -1
 * nothing did, and only then does anybody mind. */
static void judge(int i) {
	tab.clashes = tab_clashes(&tab.box, tab.put, tab_in(), everything(), tab.clash);
	for (int k = 0; k < tab.clashes && i >= 0; ++k) {
		const TabClash *c = &tab.clash[k];
		if (c->a != i && c->b != i && c->what != CLASH_SEEN) continue;
		tab.item[c->a].shake = 24;
		tab_say(SAYS_LOST, tab_minds(&tab.box, c), LINE_HOLD);
		audio_sfx(c->what == CLASH_HEAT ? SFX_FLAME : SFX_GUARD);
		return;
	}
}

/* All of it is in and nobody minds. The one who never leaves a thing has
 * one more to ask for by then. */
static void done(void) {
	int last = tab.box.n - 1;
	if (tab.clashes) return;
	if (tab.item[last].lies == TO_COME && tab_in() == (1u << last) - 1) {
		tab_say(SAYS_LOST, tab_one_more(), READS);
		tab_throw(last);
		tab.at = last;
	} else if (everything()) tab_part(PART_READY);
}

static void refuse(int i, int who, const char *line) {
	tab.item[i].shake = 14;
	tab_say(who, line, LINE_HOLD);
	audio_sfx(SFX_ERROR);
}

/* ---- in hand ---- */

/* The free place that's lowest and nearest to where it comes from, else the
 * one with the least in its way */
static int place_for(int i) {
	uint32_t room = tab_room(&tab.box), taken = others(i);
	int best = 0, least = 1 << 20, from = tab.item[i].x;
	for (int at = 0; at < SQUARES; ++at) {
		TabPut p = tab.put[i];
		p.at = (uint8_t)at;
		uint32_t m = tab_mask(&tab.box, &p);
		if (!m) continue;
		int far = abs(tab_box_x(&tab.box) + at % BOX_W * SQUARE - from) / SQUARE;
		int cost = 2000 * count(m & ~room) + 400 * count(m & taken) + 20 * (tab.box.h - at / BOX_W) + far;
		if (cost < least) { least = cost; best = at; }
	}
	return best;
}

static void hold_middle(void) {
	tab.mid_x = 2 * (tab.put[tab.held].at % BOX_W) + form(tab.held)->w;
	tab.mid_y = 2 * (tab.put[tab.held].at / BOX_W) + form(tab.held)->h;
}

static void take(int i) {
	if (tab_kept(i)) { refuse(i, SAYS_LOST, tab_stays()); return; }
	if (tab.item[i].lies == ON_COUNTER) tab.put[i].at = (uint8_t)place_for(i);
	tab.item[i].lies = IN_HAND;
	tab.held = tab.at = i;
	hold_middle();
	send(i, STEP + 2, 0);
	judge(-1);
	audio_sfx(SFX_CHIP_SELECT);
}

/* On the counter it lies as it did, there's no more room for it. */
static void put_back(int i, int high) {
	tab.item[i].lies = ON_COUNTER;
	lie(i, 0);
	send(i, HOP, high);
}

/* The next thing on the counter, or the one that has just gone in */
static void look_on(int from) {
	tab.at = from;
	for (int k = 1; k < tab.box.n; ++k)
		if (tab.item[(from + k) % tab.box.n].lies == ON_COUNTER) { tab.at = (from + k) % tab.box.n; return; }
}

static void put_down(void) {
	int i = tab.held;
	uint32_t m = mask(i);
	if (m & ~tab_room(&tab.box)) { refuse(i, SAYS_NAVI, tab_pilot()); return; }
	if (tab.box.packed && m & mask(0)) { refuse(i, SAYS_LOST, tab_stays()); return; }
	for (int k = 0; k < tab.box.n; ++k)
		if (k != i && tab.item[k].lies == IN_BOX && m & mask(k)) put_back(k, HIGH);
	tab.item[i].lies = IN_BOX;
	send(i, 3, 0);
	tab.held = -1;
	audio_sfx(SFX_CHIP_OK);
	look_on(i);
	judge(i);
	done();
}

static int within(int v, int most) { return v < 0 ? 0 : v > most ? most : v; }

/* Its corner from its middle, half a square up or left where it has to be,
 * and never over the rim */
static void settle(void) {
	const TabForm *f = form(tab.held);
	int x = within((tab.mid_x - f->w + 64) / 2 - 32, tab.box.w - f->w), y = within((tab.mid_y - f->h + 64) / 2 - 32, tab.box.h - f->h);
	tab.put[tab.held].at = (uint8_t)(y * BOX_W + x);
}

static void turn(int way) {
	int i = tab.held, thing = tab.put[i].thing;
	const TabForm *f = form(i);
	if (tab_stickers(thing) & STICK_UP) { refuse(i, SAYS_LOST, tab_upright(thing)); return; }
	if (f->w > tab.box.h || f->h > tab.box.w) { refuse(i, SAYS_NAVI, tab_too_long()); return; }
	lie(i, tab.put[i].turn + way);
	settle();
	send(i, STEP, 0);
	audio_sfx(SFX_CURSOR);
}

static void move(int dx, int dy) {
	TabPut *p = &tab.put[tab.held];
	const TabForm *f = form(tab.held);
	int at = within(p->at / BOX_W + dy, tab.box.h - f->h) * BOX_W + within(p->at % BOX_W + dx, tab.box.w - f->w);
	if (at == p->at) return;
	p->at = (uint8_t)at;
	hold_middle();
	send(tab.held, 3, 0);
	audio_sfx(SFX_CHIP_CURSOR);
}

/* ---- empty hands ---- */

/* The nearest thing the way pressed, or round to the far side */
static void look(int dx, int dy) {
	SDL_Point from = middle(tab.at);
	int best = -1, far = -1, least = 1 << 20, most = 1 << 20;
	for (int i = 0; i < tab.box.n; ++i) {
		if (i == tab.at || tab_kept(i) || tab.item[i].lies == TO_COME) continue;
		SDL_Point p = middle(i);
		int along = (p.x - from.x) * dx + (p.y - from.y) * dy, beside = abs((p.x - from.x) * dy) + abs((p.y - from.y) * dx);
		if (along > 3 && along + 2 * beside < least) { least = along + 2 * beside; best = i; }
		if (along < -3 && along + 2 * beside < most) { most = along + 2 * beside; far = i; }
	}
	if (best < 0) best = far;
	if (best < 0) return;
	tab.at = best;
	audio_sfx(SFX_CURSOR);
}

static void back(void) {
	int i = tab.held >= 0 ? tab.held : tab.at;
	if (tab.held >= 0 || (tab.item[i].lies == IN_BOX && !tab_kept(i))) {
		put_back(i, 12);
		tab.held = -1;
		judge(-1);
		audio_sfx(SFX_CANCEL);
	} else if (tab.leaving) tab_part(PART_GLAD);
	else {
		tab.leaving = true;
		tab_say(SAYS_NAVI, tab_leaving(), LINE_HOLD);
		audio_sfx(SFX_CANCEL);
	}
}

/* ---- Tab's Navi has an idea ---- */

void tab_idea_wait(bool first) {
	tab.idea = first ? IDEA_FIRST : IDEA_NEXT;
	if (director_dev_friends > 10) tab.idea = 1;
	tab.offered = false;
}

/* What lies on just those squares, -1 nothing does */
static int lying(uint32_t m) {
	for (int k = 0; k < tab.box.n; ++k)
		if (tab.item[k].lies == IN_BOX && mask(k) == m) return k;
	return -1;
}

/* Where it goes in that way to pack it. Of two that are the same either
 * will do, so it's the place its twin hasn't got. */
static const TabPut *goes(int i, const TabPut *way) {
	int to = i;
	for (int k = 0; k < tab.box.n; ++k) {
		if (tab.box.thing[k] != tab.box.thing[i]) continue;
		int who = lying(tab_mask(&tab.box, &way[k]));
		if (who == i) return &way[k];
		if (who < 0 || tab.box.thing[who] != tab.box.thing[i]) to = k;
	}
	return &way[to];
}

static bool lies_so(int i, const TabPut *way) { return lying(tab_mask(&tab.box, goes(i, way))) == i; }

/* The way to pack it that has the most right by now */
static const TabPut *best_way(void) {
	int best = 0, most = -1;
	for (int w = 0; w < tab.ways; ++w) {
		int right = 0;
		for (int i = 0; i < tab.box.n; ++i) right += lies_so(i, tab.way[w]);
		if (right > most) { most = right; best = w; }
	}
	return tab.way[best];
}

/* One thing goes where it belongs, of those still out first. */
static void idea(void) {
	if (tab.idea) {
		tab_say(SAYS_NAVI, tab_idea(IDEA_THINKS, tab.idea), LINE_HOLD);
		audio_sfx(SFX_SELECT);
		return;
	}
	const TabPut *way = best_way();
	int pick = -1;
	for (int i = 0; i < tab.box.n; ++i) {
		if (tab.item[i].lies == TO_COME || tab_kept(i) || lies_so(i, way)) continue;
		if (pick < 0 || (tab.item[pick].lies == IN_BOX && tab.item[i].lies != IN_BOX)) pick = i;
	}
	if (pick < 0) return;
	if (tab.held >= 0 && tab.held != pick) put_back(tab.held, 12);
	if (tab.held != pick) tab.item[pick].lies = IN_HAND;
	tab.held = pick;
	const TabPut *to = goes(pick, way);
	lie(pick, to->turn);
	tab.put[pick].at = to->at;
	tab_say(SAYS_NAVI, tab_idea(IDEA_PUTS, tab.tick), LINE_HOLD);
	put_down();
	send(pick, HOP, HIGH);
	tab_idea_wait(false);
}

/* ---- what they say to it ---- */

/* First what's wrong with them, then why they'd like the thing the pad has
 * come to rest on */
static void talk(void) {
	if (tab.voice.hold) return;
	int hello = duty_lost_voice() && !tab.call ? 3 : 2;
	if (tab.voice.hello < hello) {
		tab_say(SAYS_LOST, tab_hello(tab.box.navi, tab.voice.hello++, tab.call ? 0 : duty_lost_voice()), READS);
		return;
	}
	if (!tab.idea && !tab.offered) {
		tab.offered = true;
		tab_say(SAYS_NAVI, tab_idea(IDEA_OFFERS, 0), READS);
	} else if (tab.still >= RESTS) tab_say(SAYS_LOST, tab_wants(tab.box.navi, tab.put[tab.held >= 0 ? tab.held : tab.at].thing), 0);
}

/* ---- a frame of it ---- */

/* The way pressed, and again while it's held */
static uint32_t again(uint32_t keys, uint32_t press) {
	const uint32_t ways = KEY_LEFT | KEY_RIGHT | KEY_UP | KEY_DOWN;
	if (!(keys & ways) || press & ways) tab.down = 0;
	else if (++tab.down >= REPEAT_FIRST && !((tab.down - REPEAT_FIRST) % REPEAT)) return press | (keys & ways);
	return press;
}

void tab_pack(uint32_t keys, uint32_t press) {
	press = again(keys, press);
	int dx = !!(press & KEY_RIGHT) - !!(press & KEY_LEFT), dy = !!(press & KEY_DOWN) - !!(press & KEY_UP);
	if (press) {
		tab.still = 0;
		if (tab.voice.age >= HEARD) tab.voice.hold = 0;
	}
	if (press & ~(uint32_t)KEY_B) tab.leaving = false;
	if (tab.idea) --tab.idea;
	if (dx || dy) {
		if (tab.held >= 0) move(dx, dy);
		else look(dx, dx ? 0 : dy);
	}
	if (press & (KEY_L | KEY_R)) {   /* (what's still on the counter comes up for it) */
		if (tab.held < 0) take(tab.at);
		if (tab.held >= 0) turn(press & KEY_R ? 1 : -1);
	}
	if (press & KEY_B) back();
	else if (press & KEY_SELECT) idea();
	else if (press & KEY_A) {
		if (tab.held >= 0) put_down();
		else take(tab.at);
	}
	if (tab.part == PART_PACK) talk();
}
