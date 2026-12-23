/* Tab's counter: the one on the phone, the two behind the counter, the box
 * with its lid folded back and the cartons round it, what's wrong with
 * them, and the plate that says what a thing puts up with. Changes
 * nothing. */
#include "duty_tab.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "cafe_game.h"
#include "chatbox.h"
#include "controls_prompt.h"
#include "gfx.h"
#include "pet_look.h"
#include "second_art.h"
#include "text.h"

#define CASE_RED  rgba(189, 41, 66, 255)
#define CASE_HI   rgba(247, 115, 123, 255)
#define CASE_LO   rgba(115, 24, 57, 255)
#define CASE_GOLD rgba(247, 173, 33, 255)
#define INSIDE    rgba(49, 33, 66, 255)
#define INSIDE_HI rgba(90, 66, 115, 255)

enum { RIM = CASE_RIM, FRAME_X = 3, FRAME_Y = 1, FRAME_W = 44, FRAME_H = 52, VOICE_X = 50, VOICE_FOOT = 30, THERE_FOOT = 35, VOICE_H = 17, ROW_H = 13, ROW = 172, PLATE_Y = 142, LIFTED = 5 };
enum { TALLY_X = 189, TALLY_Y = 32, SLOT = 17 };

/* ---- the box ---- */

static void corners(int x, int y, int w, int h, int s) {
	SDL_Rect dark[] = { { x, y, s, s }, { x + w - s, y, s, s }, { x, y + h - s, s, s }, { x + w - s, y + h - s, s, s } }, gold[4], hi[4];
	for (int i = 0; i < 4; ++i) {
		gold[i] = (SDL_Rect){ dark[i].x + 1, dark[i].y + 1, s - 2, s - 2 };
		hi[i] = (SDL_Rect){ dark[i].x + 1, dark[i].y + 1, s - 2, 1 };
	}
	fill_rects(dark, 4, LOOK_EXIT);
	fill_rects(gold, 4, CASE_GOLD);
	fill_rects(hi, 4, LOOK_PANEL_GOLD);
}

static void shell(int x, int y, int w, int h) {
	SDL_Rect dark[] = { { x + 1, y, w - 2, h }, { x, y + 1, w, h - 2 } };
	fill_rects(dark, 2, LOOK_EXIT);
	fill_rect(x + 1, y + 1, w - 2, h - 2, CASE_RED);
	SDL_Rect hi[] = { { x + 2, y + 1, w - 4, 1 }, { x + 1, y + 2, 1, h - 4 } }, low[] = { { x + 2, y + h - 2, w - 4, 1 }, { x + w - 2, y + 2, 1, h - 4 } };
	fill_rects(hi, 2, CASE_HI);
	fill_rects(low, 2, CASE_LO);
}

/* Where Beat's program goes in: steel round a light that waits for it */
static void socket(int x, int y) {
	bool lit = tab.part > PART_JACK || (tab.part == PART_JACK && tab.age >= JACK_IN);
	int beat = tab.part == PART_READY ? tab.tick / 8 % 2 : tab.tick / 40 % 2;
	fill_rect(x, y, SQUARE, SQUARE, LOOK_METAL_LO);
	SDL_Rect hi[] = { { x, y, SQUARE, 1 }, { x, y, 1, SQUARE } }, low[] = { { x + 1, y + SQUARE - 1, SQUARE - 1, 1 }, { x + SQUARE - 1, y + 1, 1, SQUARE - 1 } };
	fill_rects(hi, 2, LOOK_METAL_HI);
	fill_rects(low, 2, rgba(41, 74, 99, 255));
	SDL_Rect well[] = { { x + 4, y + 2, 8, 12 }, { x + 2, y + 4, 12, 8 }, { x + 3, y + 3, 10, 10 } };
	fill_rects(well, 3, LOOK_EXIT);
	SDL_Rect eye[] = { { x + 6, y + 4, 4, 8 }, { x + 4, y + 6, 8, 4 }, { x + 5, y + 5, 6, 6 } };
	fill_rects(eye, 3, lit ? LOOK_PANEL_GOLD : beat ? LOOK_EDGE_HI : LOOK_EDGE_LO);
	fill_rect(x + 6, y + 6, 2, 2, WHITE);
}

static void heart(int x, int y, int k, SDL_Color c) {
	static const struct { int8_t x, y, w; } row[] = { { 1, 0, 2 }, { 4, 0, 2 }, { 0, 1, 7 }, { 0, 2, 7 }, { 1, 3, 5 }, { 2, 4, 3 }, { 3, 5, 1 } };
	SDL_Rect r[7];
	for (int i = 0; i < 7; ++i) r[i] = (SDL_Rect){ x + k * row[i].x, y + k * row[i].y, k * row[i].w, k };
	fill_rects(r, 7, c);
}

static void handle(int mid, int y, int w) {
	fill_rect(mid - w / 2, y - 6, w, 7, LOOK_EXIT);
	fill_rect(mid - w / 2 + 1, y - 5, w - 2, 5, LOOK_METAL);
	fill_rect(mid - w / 2 + 3, y - 3, w - 6, 3, LOOK_EXIT);
}

void tab_case_shut(int x, int y, int w, int h) {
	bool big = w > 48;
	handle(x + w / 2, y, big ? 22 : 12);
	shell(x, y, w, h);
	fill_rect(x + 1, y + h / 5, w - 2, 1, LOOK_EXIT);
	fill_rect(x + 1, y + h / 5 + 1, w - 2, 1, CASE_HI);
	corners(x, y, w, h, big ? 8 : 5);
	if (big) heart(x + w / 2 - 14, y + h * 3 / 5 - 10, 4, WHITE);
	else heart(x + w / 2 - 3, y + h / 2, 1, WHITE);
}

void tab_case(int x, int y, int lid) {
	int l = x - RIM, t = y - RIM, w = tab.box.w * SQUARE + 2 * RIM, h = tab.box.h * SQUARE + 2 * RIM;
	if (lid >= 16) { tab_case_shut(l, t, w, h); return; }
	if (!lid) {   /* folded back behind it */
		fill_rect(l + 5, t - 8, w - 10, 9, LOOK_EXIT);
		fill_rect(l + 6, t - 7, w - 12, 7, CASE_LO);
		fill_rect(l + 9, t - 5, w - 18, 4, INSIDE);
	}
	shell(l, t, w, h);
	corners(l, t, w, h, 8);
	fill_rect(x - 1, y - 1, tab.box.w * SQUARE + 2, tab.box.h * SQUARE + 2, LOOK_EXIT);
	fill_rect(x, y, tab.box.w * SQUARE, tab.box.h * SQUARE, INSIDE);
	SDL_Rect line[BOX_W + BOX_H];
	int n = 0;
	for (int i = 0; i < tab.box.w; ++i) line[n++] = (SDL_Rect){ x + i * SQUARE, y, 1, tab.box.h * SQUARE };
	for (int i = 0; i < tab.box.h; ++i) line[n++] = (SDL_Rect){ x, y + i * SQUARE, tab.box.w * SQUARE, 1 };
	fill_rects(line, n, INSIDE_HI);
	socket(x + tab.box.socket % BOX_W * SQUARE, y + tab.box.socket / BOX_W * SQUARE);
}

/* The lid on its way down over what's in there */
static void lid(int x, int y, int k) {
	int l = x - RIM, t = y - RIM, w = tab.box.w * SQUARE + 2 * RIM, h = (tab.box.h * SQUARE + 2 * RIM) * k / 16;
	if (h < 4) return;
	shell(l, t, w, h);
	if (h > 20) corners(l, t, w, h, 8);
}

/* ---- the cartons ---- */

void tab_puff(int x, int y, int t, SDL_Color c) {
	if (t < 0 || t > 20) return;
	int r = 1 + t / 6;
	c.a = (Uint8)(c.a * (22 - t) / 22);
	fill_rect(x - r, y - t / 2 - r + 1, 2 * r, 2 * r - 1, c);
	fill_rect(x - r + 1, y - t / 2 - r, 2 * r - 2, 2 * r + 1, c);
}

/* Steam over what's hot, a glint on what's cold */
static void weather(int i, int x, int y) {
	int stuck = tab_stickers(tab.put[i].thing), w = tab_form(tab.put[i].thing, tab.put[i].turn)->w * SQUARE;
	int t = (tab.tick + 37 * i) % 96;
	if (stuck & STICK_HOT)
		for (int k = 0; k < 2; ++k) tab_puff(x + w / 2 + 6 * k - 3, y + 3, t - 11 * k, rgba(255, 255, 255, 170));
	if (stuck & STICK_COLD && t < 16) {
		int u = x + 6 + (tab.tick + 37 * i) / 96 * 11 % (w - 11), r = t < 8 ? t / 3 : (15 - t) / 3;
		fill_rect(u - r, y + 5, 2 * r + 1, 1, WHITE);
		fill_rect(u, y + 5 - r, 1, 2 * r + 1, WHITE);
	}
}

static int tremble(int i) {
	const TabItem *t = &tab.item[i];
	bool minds = false;
	for (int k = 0; k < tab.clashes; ++k) minds |= tab.clash[k].a == i;
	if (t->shake || (minds && (tab.tick + 11 * i) % 70 < 16)) return tab.tick / 2 % 2 ? 1 : -1;
	return 0;
}

/* It rests on the counter or in the box, or it's in the air over them. */
static void carton(int i, int x, int y) {
	const TabItem *t = &tab.item[i];
	SDL_Point at = { x + t->x + tremble(i), y + t->y };
	int up = t->lies == IN_HAND ? LIFTED : t->fly && t->high ? 4 : t->lies == ON_COUNTER ? 2 : 0;
	if (tab.part == PART_READY) {   /* they wave, from left to right */
		int k = tab.age - (t->x - tab_box_x(&tab.box)) / 8;
		if (k > 0 && k < 12) at.y -= k * (12 - k) / 7;
	}
	if (t->lies == IN_HAND) at.y -= LIFTED;
	if (up) tab_paint_carton(i, tab.put[i].turn, (SDL_Point){ at.x + (t->lies == IN_HAND ? 2 : up), at.y + (t->lies == IN_HAND ? LIFTED + 2 : up) }, t->angle, CARTON_SHADE);
	tab_paint_carton(i, tab.put[i].turn, at, t->angle, CARTON);
	if (!t->fly && tab.part != PART_LIFT) weather(i, at.x, at.y);
}

/* ---- what's wrong ---- */

static void mark(int x, int y) {
	int hop = abs(tab.tick / 3 % 8 - 4);
	y -= hop;
	SDL_Rect dark[] = { { x - 4, y - 6, 9, 13 }, { x - 5, y - 5, 11, 11 } };
	fill_rects(dark, 2, LOOK_EXIT);
	SDL_Rect red[] = { { x - 3, y - 5, 7, 11 }, { x - 4, y - 4, 9, 9 } };
	fill_rects(red, 2, rgba(231, 41, 41, 255));
	fill_rect(x - 1, y - 4, 3, 5, WHITE);
	fill_rect(x - 1, y + 2, 3, 2, WHITE);
}

static void clashes(int x, int y) {
	for (int i = 0; i < tab.clashes; ++i) {
		const TabClash *c = &tab.clash[i];
		int u = x + tab_box_x(&tab.box) + c->square % BOX_W * SQUARE + (c->what == CLASH_SEEN ? SQUARE / 2 : c->below ? SQUARE / 2 : SQUARE);
		int v = y + tab_box_y(&tab.box) + c->square / BOX_W * SQUARE + (c->what == CLASH_SEEN ? 2 : c->below ? SQUARE : SQUARE / 2);
		if (c->what == CLASH_HEAT)
			for (int k = 0; k < 3; ++k) tab_puff(u - 4 + 4 * k, v, (tab.tick + 7 * k + 5 * i) % 21, WHITE);
		if (!i || c->a != tab.clash[i - 1].a) mark(u, v);
	}
}

/* ---- the pad ---- */

/* Where it would go: under it all green, over it orange where something has
 * to make room, red where nothing can */
static void landing(int x, int y, bool over) {
	if (tab.held < 0) return;
	const TabPut *p = &tab.put[tab.held];
	uint32_t want = tab_mask(&tab.box, p), room = tab_room(&tab.box), taken = 0;
	for (int i = 0; i < tab.box.n; ++i)
		if (tab.item[i].lies == IN_BOX) taken |= tab_mask(&tab.box, &tab.put[i]);
	if (tab.box.packed) room &= ~tab_mask(&tab.box, &tab.put[0]);
	for (int s = 0; s < SQUARES; ++s) {
		if (!(want >> s & 1)) continue;
		int u = x + tab_box_x(&tab.box) + s % BOX_W * SQUARE, v = y + tab_box_y(&tab.box) + s / BOX_W * SQUARE;
		bool no = !(room >> s & 1), hop = taken >> s & 1;
		if (!over) fill_rect(u - 2, v - 2, SQUARE + 4, SQUARE + 4, no ? rgba(255, 66, 57, 255) : hop ? LOOK_ORANGE : LOOK_GREEN_HI);
		else if (no || hop) fill_rect(u + 1, v + 1 - LIFTED, SQUARE - 2, SQUARE - 2, no ? rgba(255, 41, 41, 130) : rgba(255, 173, 24, 120));
	}
}

static void pointed(int x, int y) {
	const TabItem *t = &tab.item[tab.at];
	int beat = tab.tick / 10 % 2;
	if (tab.part == PART_READY && tab.age >= READY_WAVE) {
		look_corners(x + tab_box_x(&tab.box) + tab.box.socket % BOX_W * SQUARE - 1 - beat, y + tab_box_y(&tab.box) + tab.box.socket / BOX_W * SQUARE - 1 - beat,
			SQUARE + 2 + 2 * beat, SQUARE + 2 + 2 * beat);
		return;
	}
	if (tab.part != PART_PACK || tab.held >= 0 || t->fly) return;
	const TabForm *f = tab_form(tab.put[tab.at].thing, tab.put[tab.at].turn);
	look_corners(x + t->x - 1 - beat, y + t->y - 1 - beat, f->w * SQUARE + 2 + 2 * beat, f->h * SQUARE + 2 + 2 * beat);
}

/* The keys come up beside the thing itself once the pad has stood still. */
static void keys(int x, int y) {
	int i = tab.held >= 0 ? tab.held : tab.at;
	const TabItem *t = &tab.item[i];
	if (tab.part != PART_PACK || tab.still < (friendship.duty[FRIEND_TAB].times ? 150 : 40) || t->fly) return;
	const TabForm *f = tab_form(tab.put[i].thing, tab.put[i].turn);
	int l = x + t->x, r = l + f->w * SQUARE, m = y + t->y + f->h * SQUARE / 2 - 6, lit = tab.tick / 20 % 2;
	cafe_key((l + r) / 2, y + t->y + f->h * SQUARE + 4, lit);
	if (tab.held < 0 || tab_stickers(tab.put[i].thing) & STICK_UP) return;
	control_key(l - control_key_width(BTN_L) - 2, m - LIFTED, BTN_L, !lit);
	control_key(r + 2, m - LIFTED, BTN_R, !lit);
}

/* ---- the plate ---- */

static void sign(int x, int y, const char *name, const char *says, bool red) {
	int w = tab.box.w * SQUARE + 2 * RIM, l = x + 120 - w / 2, v = y + PLATE_Y + (says ? 3 : 6);
	SDL_Rect dark[] = { { l + 1, y + PLATE_Y, w - 2, 16 }, { l, y + PLATE_Y + 1, w, 14 } };
	fill_rects(dark, 2, LOOK_EXIT);
	fill_rect(l + 1, y + PLATE_Y + 1, w - 2, 14, red ? rgba(165, 33, 41, 255) : LOOK_NAVY);
	fill_rect(l + 2, y + PLATE_Y + 1, w - 4, 1, LOOK_SHADE);
	look_caps(x + 120 - look_caps_width(name) / 2, v, name, LOOK_GOLD, LOOK_EXIT);
	if (says) look_caps(x + 120 - look_caps_width(says) / 2, v + 6, says, WHITE, LOOK_EXIT);
}

/* What it's called and what it puts up with. A rule that's being broken
 * blinks. */
static void plate(int x, int y) {
	int key = x + 120 - tab.box.w * SQUARE / 2 - RIM + 3;
	if (tab.part == PART_READY && tab.age >= READY_WAVE) {
		sign(x, y, "JACK IN!", NULL, false);
		control_key(key, y + PLATE_Y + 2, BTN_A, tab.tick / 15 % 2);
		return;
	}
	if (tab.part != PART_PACK || tab.item[tab.at].lies == TO_COME) return;
	if (tab.leaving) {
		sign(x, y, "LEAVE?", NULL, false);
		control_key(key, y + PLATE_Y + 2, BTN_B, tab.tick / 15 % 2);
		return;
	}
	static const int each[] = { STICK_HOT, STICK_COLD, STICK_GLASS, STICK_UP, STICK_SECRET };
	int i = tab.held >= 0 ? tab.held : tab.at, stuck = tab_stickers(tab.put[i].thing), rule[2], n = 0;
	if (tab.box.navi == LOST_HEEL && tab.put[i].thing == THING_TEDDY) stuck = STICK_SECRET;
	for (int k = 0; k < 5 && n < 2; ++k)
		if (stuck & each[k]) rule[n++] = each[k];
	bool broken = false;
	for (int k = 0; k < tab.clashes; ++k) broken |= tab.clash[k].a == i || tab.clash[k].b == i;
	sign(x, y, tab_name(tab.put[i].thing), n ? tab_rule(rule[tab.tick / 80 % n]) : NULL, broken && tab.tick / 6 % 2);
}

/* ---- behind the counter ---- */

static void behind(int x, int y) {
	SDL_Rect cut = { x, y, 240, EDGE_Y };
	cafe_clip(&cut);
	int glad = tab.part == PART_GLAD || tab.part == PART_READY || (tab.part == PART_BACK && tab.age > BACK_DROP) || (tab.part == PART_LIFT && tab.age > LIFT_PULLS);
	int throws = 99;   /* since the last thing flew: he ducks for the next */
	for (int i = 0; i < tab.box.n; ++i)
		if (tab.item[i].fly && tab.item[i].len == TOSSED && TOSSED - tab.item[i].fly < throws) throws = TOSSED - tab.item[i].fly;
	int duck = tab.part == PART_CALL && tab.age > TOSS - 8 ? throws < 6 ? 0 : 9 : 0;
	int heave = tab.part == PART_CALL && tab.age >= CASE_COMES - 6 && tab.age < CASE_LANDS ? tab.age < CASE_COMES ? 10 : 0 : 0;
	cafe_actor(FACE_MEGAMAN, 4, tab.tick, x + MEGA_X, y + FEET_Y + heave, glad ? cafe_cheer(tab.age) : 0);
	cafe_actor(FACE_NAVI, 4, tab.tick + 7, x + NAVI_X, y + FEET_Y + duck, glad ? cafe_cheer(tab.age + 9) : 0);
	cafe_clip(NULL);
	if (!tab.idea && tab.part == PART_PACK) {   /* something has come to him */
		int hop = abs(tab.tick / 4 % 8 - 4) / 2;
		control_key(x + NAVI_X + 9, y + 34 - hop, BTN_SELECT, tab.tick / 20 % 2);
	}
}

/* One of the lost ones in a frame, by its middle */
static void portrait(int navi, SDL_Rect in, bool talks, int look) {
	int face = patrol_passenger_face(navi);
	Sprite *s = sprite_get(SPR_MUGSHOT, face);
	int n = talks ? sprite_frame_count(s, 1) : 0;
	fill_rect(in.x, in.y, in.w, in.h, LOOK_NAVY);
	cafe_clip(&in);
	if (s) sprite_draw_frame(s, n ? 1 : 0, n ? tab.tick / 6 % n : 0, in.x + in.w / 2, in.y + in.h / 2, false, cafe_face_palette(face), look);
	cafe_clip(NULL);
}

/* Who's on the phone, in a frame that opens as it rings */
static void caller(int x, int y) {
	bool rings = tab.part == PART_RING && tab.call;
	if (tab.part >= PART_LIFT || (tab.part == PART_RING && !tab.call)) return;
	int open = tab.part == PART_CALL && !tab.call && tab.age < 8 ? tab.age : 8, shake = rings && tab.tick / 24 % 2 ? tab.tick / 2 % 2 * 2 - 1 : 0;
	int h = FRAME_H * open / 8, l = x + FRAME_X + shake, t = y + FRAME_Y + (FRAME_H - h) / 2;
	fill_rect(l - 1, t - 1, FRAME_W + 2, h + 2, LOOK_EXIT);
	fill_rect(l, t, FRAME_W, h, rings ? LOOK_GOLD : LOOK_EDGE_HI);
	if (h < 6) return;
	portrait(tab.box.navi, (SDL_Rect){ l + 2, t + 2, FRAME_W - 4, h - 4 }, tab.voice.who == SAYS_LOST && tab.voice.line && tab.voice.age < 60, rings ? FX_DARK : 0);
	if (rings) {
		cafe_key(x + FRAME_X + FRAME_W / 2, y + FRAME_Y + FRAME_H + 8, tab.tick / 20 % 2);
		control_hint(x + FRAME_X + 2, y + FRAME_Y + FRAME_H + 20, BTN_B, "LEAVE");
	}
}

/* At the end everybody who got a box has sent a picture. */
static void pictures(int x, int y) {
	enum { W = 48, H = 58, APART = W + 10, NEXT = 11, FALLS = 9, TOP = 76 };
	if (tab.part != PART_GLAD || tab.leaving) return;
	for (int i = 0; i < tab.sent; ++i) {
		int t = tab.age - 6 - NEXT * i, up = t < FALLS ? (FALLS - t) * (FALLS - t) / 2 : 0;
		if (t < 0) return;
		int l = x + 120 - (APART * tab.sent - 10) / 2 + APART * i, top = y + TOP + i % 2 * 5;
		fill_rect(l + 2 + up / 3, top + 2 + up / 3, W, H, rgba(82, 41, 24, 110));
		top -= up;
		fill_rect(l, top, W, H, LOOK_EXIT);
		fill_rect(l + 1, top + 1, W - 2, H - 2, rgba(255, 247, 222, 255));
		portrait(tab.navi[i], (SDL_Rect){ l + 4, top + 4, W - 8, W - 8 }, false, 0);
		heart(l + W / 2 - 3, top + H - 11, 1, CASE_RED);
	}
}

/* What the boxes so far have brought */
static void tally(int x, int y) {
	for (int i = 0; i < CALLS; ++i) {
		int l = x + TALLY_X + SLOT * i;
		fill_rect(l - 1, y + TALLY_Y - 1, SLOT + 1, SLOT + 1, LOOK_EXIT);
		fill_rect(l, y + TALLY_Y, SLOT - 1, SLOT - 1, i < tab.sent ? LOOK_EDGE : LOOK_NAVY_LO);
		if (i < tab.sent && i < tab.prize.n) {
			int age = tab.part == PART_BACK && tab.age >= BACK_DROP && i == tab.sent - 1 ? tab.age - BACK_DROP : 99;
			second_chip_icon(tab.prize.chip[i], l, y + TALLY_Y - (age < 12 ? age * (12 - age) / 7 : 0));
			if (age < 22) cafe_burst(l + 8, y + TALLY_Y + 8, age, false);
		} else heart(l + 5, y + TALLY_Y + 5, 1, WHITE);
	}
}

/* ---- the voice ---- */

/* A line in one row, or in two where that's too long: broken where a
 * sentence ends, else so that both are about as long */
typedef struct { char row[2][48]; int w; } Rows;

static Rows in_rows(const char *s) {
	Rows r = { .w = chatbox_text_width(s) };
	snprintf(r.row[0], sizeof r.row[0], "%s", s);
	int best = r.w > ROW ? 1 << 10 : -(1 << 10);
	for (const char *c = strchr(s, ' '); c && c > s; c = strchr(c + 1, ' ')) {
		char head[48];
		snprintf(head, sizeof head, "%.*s", (int)(c - s), s);
		int one = chatbox_text_width(head), two = chatbox_text_width(c + 1), off = abs(one - two) - (strchr("!?.", c[-1]) ? 200 : 0);
		if (one > ROW || two > ROW || off >= best) continue;
		best = off;
		memcpy(r.row[0], head, sizeof head);
		snprintf(r.row[1], sizeof r.row[1], "%s", c + 1);
		r.w = one > two ? one : two;
	}
	return r;
}

/* It points at the portrait, or down at whoever stands there. */
static void tail(int x, int y, bool left) {
	for (int i = 0; i < 4; ++i) {
		SDL_Rect line = left ? (SDL_Rect){ x + i, y - i, 1, 2 * i + 1 } : (SDL_Rect){ x + i, y + i, 7 - 2 * i, 1 };
		SDL_Rect page = left ? (SDL_Rect){ x + i + 1, y + 1 - i, 1, 2 * i - 1 } : (SDL_Rect){ x + i + 1, y + i, 5 - 2 * i, 1 };
		fill_rects(&line, 1, rgba(8, 107, 198, 255));
		if (page.w > 0 && page.h > 0) fill_rects(&page, 1, WHITE);
	}
}

static void voice(int x, int y) {
	const char *s = tab.voice.line;
	if (!s || tab.voice.who == SAYS_LAN) return;
	Rows r = in_rows(s);
	bool there = tab.part == PART_THERE, phone = tab.voice.who == SAYS_LOST && !there;
	int w = r.w + 14, h = r.row[1][0] ? VOICE_H + ROW_H : VOICE_H, who = there ? tab_place()->way[0].x : NAVI_X, l = VOICE_X;
	if (!phone) {
		l = who - w / 2;
		if (l + w > 238) l = 238 - w;
		if (l < (there ? 2 : VOICE_X)) l = there ? 2 : VOICE_X;
	}
	int pop = tab.voice.age < 3 ? 3 - tab.voice.age : 0, foot = there ? THERE_FOOT : VOICE_FOOT, top = y + foot - h, said = tab.voice.age * 3 / 2;
	chatbox_bubble(x + l, top + pop, w, h - 2 * pop);
	if (phone) tail(x + l - 3, y + VOICE_FOOT - VOICE_H / 2, true);
	else tail(x + who - 3, y + foot - 1, false);
	if (pop) return;
	chatbox_text(x + l + 7, top + 2, r.row[0], said);
	if (r.row[1][0] && said > (int)strlen(r.row[0])) chatbox_text(x + l + 7, top + 2 + ROW_H, r.row[1], said - (int)strlen(r.row[0]));
}

/* ---- the picture ---- */

/* The box comes over the counter in one heave and lands with a thud. */
static int heave(void) {
	if (tab.part != PART_CALL || tab.age >= CASE_LANDS) return 0;
	int k = CASE_LANDS - tab.age;
	return k * k * 7 / 22;
}

static bool box_there(void) {
	if (tab.part == PART_GLAD) return tab.leaving;   /* (the one he hasn't finished) */
	return tab.part == PART_CALL ? tab.age >= CASE_COMES : tab.part > PART_CALL && tab.part < PART_LIFT;
}

static void cartons(int x, int y, int lies, bool flying) {
	for (int i = 0; i < tab.box.n; ++i)
		if (tab.item[i].lies == lies && (lies == IN_BOX || !tab.item[i].fly == !flying)) carton(i, x, y);
}

static void box_and_all(int x, int y) {
	int t = tab.age, bx = x + tab_box_x(&tab.box), by = y + tab_box_y(&tab.box), up = heave(), w = tab.box.w * SQUARE + 2 * RIM;
	int cover = tab.part != PART_JACK || t < JACK_LID ? 0 : t < JACK_SHUT ? 16 * (t - JACK_LID) / (JACK_SHUT - JACK_LID) : 16;
	fill_rect(bx - RIM + 2 + up / 8, by - RIM + tab.box.h * SQUARE + 2 * RIM, w - up / 4, 3, rgba(82, 41, 24, 110));
	tab_case(bx, by - up, cover == 16 ? 16 : 0);
	if (cover == 16) return;
	cartons(x, y - up, IN_BOX, false);
	if (cover) lid(bx, by, cover);
	cartons(x, y, ON_COUNTER, false);
	if (tab.part == PART_CALL)
		for (int i = 0; i < 6; ++i) tab_puff(bx - RIM + i * w / 5, by + tab.box.h * SQUARE + RIM, t - CASE_LANDS - i % 3 * 2, rgba(255, 247, 222, 200));
	pointed(x, y);
	if (tab.part != PART_PACK && tab.part != PART_CALL) return;
	clashes(x, y);
	landing(x, y, false);
	cartons(x, y, ON_COUNTER, true);
	if (tab.held >= 0) carton(tab.held, x, y);
	landing(x, y, true);
}

static void counter(int x, int y) {
	int thud = tab.part == PART_CALL && tab.age >= CASE_LANDS && tab.age < CASE_LANDS + 6 ? (CASE_LANDS + 6 - tab.age) / 2 % 2 : 0;
	if (!tab_paint_counter(x, y)) fill_rect(x, y, 240, 160, LOOK_NAVY);
	behind(x, y);
	caller(x, y);
	tally(x, y);
	pictures(x, y);
	if (box_there()) box_and_all(x, y + thud);
}

void tab_draw(int x, int y) {
	int up = tab_follow();
	tab_paint_ahead();
	if (up) tab_there_draw(x, y + up - 160);
	if (up < 160) {
		counter(x, y + up);
		if (up) fill_rect(x, y + up - 4, 240, 4, LOOK_EXIT);   /* its roof */
		tab_fly_draw(x, y + up);
		plate(x, y + up);
		keys(x, y + up);
	}
	voice(x, y);
	tab_lan_draw(x, y);
}

void tab_draw_end(void) { tab_paint_end(); }
