/* The reward pick's picture (reward_pick.h), laid out as BN6's Library,
 * whose card a hardcore player reads at a glance: the row under the cursor
 * on the Library's card at the left (a chip's picture, its code as the
 * folder editor's card sets it, its element, power and description; a
 * program's shape in its colour where a chip's picture stands; HPMemory's
 * and the BugFrags' sums), the choices in the window at the right, a row
 * each, the skip's row under them, and the information box under the
 * window, KeyItem's, saying what the row adds. The screen's name on the
 * band. Drawing changes nothing. */
#include "reward_pick.h"

#include <stdio.h>
#include <string.h>

#include "bn6_chips.h"
#include "chips.h"
#include "controls_prompt.h"
#include "data.h"
#include "director.h"
#include "gfx.h"
#include "library_draw.h"
#include "library_pages.h"
#include "meta.h"
#include "navicust.h"
#include "pet_panel.h"
#include "platform.h"
#include "reward_pick_state.h"
#include "reward_pick_text.h"
#include "second_art.h"
#include "second_card.h"
#include "text.h"

/* where it draws, from the picture's corner: the Library's card, the
 * window of four rows (three choices and the skip) beside it, the
 * information box under the window to the body's foot */
#define CARD_X 7
#define CARD_Y 17
#define WIN_X VAULT_LIST_X
#define WIN_Y 17
#define WIN_W (CORE_W - WIN_X - 7)
/* The window fitted to its rows, the information box under it to the
 * body's foot: a row with a chip's icon the Library's 16 tall, or the
 * icon's own 14 where a Server's four stand, the rest the chat font's 13,
 * as the Liberation pick's (a draft's four, its programs and the
 * BugFrags). Every pick then leaves the box four lines whole; a longer
 * text scrolls (info()), and --pick-fit lists them. */
#define ROW_CHIP_H VAULT_ROW
#define ROW_FOUR_H 14
#define ROW_TEXT_H 13
#define WIN_H(rows, row_h) (2 * LOOK_FRAME + 4 + (rows) * (row_h))
#define INFO_Y(win_h) (WIN_Y + (win_h) + 2)
#define INFO_H(win_h) (CORE_H - LOOK_RAIL - 1 - INFO_Y(win_h))
static int row_h(void);
#define CODE_INK rgba(255, 231, 0, 255)   /* a chip's code, yellow as BN6 sets it */

/* ---- the card ---- */

int reward_pick_variant(int program, int color) {
	for (int v = 0; v < 4; ++v) {
		int kind, c;
		if (navicust_part(program * 4 + v, &kind, &c) && c == color) return program * 4 + v;
	}
	return program * 4;
}

/* a sum in the card's head, in heavy capitals, its label over it */
static void head_sum(int x, int y, const char *label, const char *sum) {
	look_caps(x + 40 - look_caps_width(label) / 2, y + 22, label, LOOK_PAGE, rgba(0, 0, 0, 0));
	look_title(x + 40 - look_title_width(sum) / 2, y + 32, sum, LOOK_GOLD);
}

/* BN6's shops' ITEMS box, measured from the chip shop's and the
 * NaviCust shop's (docs/engine/ui.md, Ours): a navy edge round a white
 * frame, ITEMS on a slate strip, a cell for each code the chip comes in
 * (an orange letter) or each colour the program does (its square), the
 * cells' two light cyans by turns, and under each in a navy cell how many
 * MegaMan holds of it. It stands where the Library's card sets the words,
 * which go to the information box. */
#define ITEMS_EDGE  rgba(41, 99, 140, 255)
#define ITEMS_FRAME rgba(247, 255, 247, 255)
#define ITEMS_BAND  rgba(90, 148, 173, 255)
#define ITEMS_CELL  rgba(189, 231, 239, 255)
#define ITEMS_CELL2 rgba(214, 247, 255, 255)
#define ITEMS_CODE  rgba(239, 148, 0, 255)
#define ITEMS_W 70
#define ITEMS_H 38
static void items_box(int x, int y, int k, bool colours) {
	fill_rect(x, y, ITEMS_W, ITEMS_H, ITEMS_EDGE);
	fill_rect(x + 1, y + 1, ITEMS_W - 2, ITEMS_H - 2, ITEMS_FRAME);
	fill_rect(x + 2, y + 2, ITEMS_W - 4, 9, ITEMS_BAND);
	const char *label = reward_pick_items();
	look_caps(x + (ITEMS_W - look_caps_width(label)) / 2, y + 4, label, ITEMS_FRAME, rgba(0, 0, 0, 0));
	int cw = (ITEMS_W - 4) / PICK_VARIANTS;
	for (int i = 0; i < PICK_VARIANTS; ++i) {
		int cx = x + 2 + i * cw, mid = cx + cw / 2;
		fill_rect(cx, y + 12, i == PICK_VARIANTS - 1 ? ITEMS_W - 4 - i * cw : cw, ITEMS_H - 14, i % 2 ? ITEMS_CELL2 : ITEMS_CELL);
		if (i >= RP.nvar[k]) continue;
		int mark = RP.var[k][i];
		if (colours) second_color_swatch(mark, mid - 4, y + 15, 7);
		else {
			char code[2] = { mark >= 26 ? '*' : (char)('A' + mark), 0 };
			look_title(mid - look_title_width(code) / 2, y + 14, code, ITEMS_CODE);
		}
		char held[4];
		snprintf(held, sizeof held, "%d", RP.var_held[k][i]);
		int hw = look_caps_width(held) + 4;
		fill_rect(mid - hw / 2, y + 25, hw, 9, ITEMS_EDGE);
		look_caps(mid - hw / 2 + 2, y + 27, held, ITEMS_FRAME, rgba(0, 0, 0, 0));
	}
}

static void chip_card(int x, int y, const PickChoice *c) {
	const uint8_t *rec = chips_record(c->id);
	int cls = rec && rec[BN6_CHIP_LIBRARY_TYPE] < LIB_CLASSES ? rec[BN6_CHIP_LIBRARY_TYPE] : LIB_STD;
	library_card_face(x, y, c->id, cls);
	/* (its code at the head's foot left of the element, as the folder
	 * editor's card sets it, where the Library's has none; in heavy
	 * capitals, an O apart from the power's zeros: row()) */
	char code[2] = { c->code >= 26 ? '*' : (char)('A' + c->code), 0 };
	look_title(x + 12, y + 54, code, CODE_INK);
	items_box(x + 5, y + 78, RP.cursor, false);
}

static void program_card(int x, int y, const PickChoice *c) {
	library_card_blank(x, y, LIB_STD);
	NaviShape s;
	if (navicust_shape(reward_pick_variant(c->id, c->code), &s)) second_program_shape(&s, x + 7 + (66 - SECOND_SHAPE_W) / 2, y + 2 + (66 - SECOND_SHAPE_W) / 2);
	items_box(x + 5, y + 78, RP.cursor, true);
}

static void card(int x, int y) {
	if (RP.cursor >= RP.o.n) {
		/* (the skip's row: its BugFrags) */
		char sum[12];
		snprintf(sum, sizeof sum, "%d", RP.o.frags);
		library_card_blank(x, y, LIB_STD);
		head_sum(x, y, "BUGFRAGS", sum);
		return;
	}
	const PickChoice *c = &RP.o.c[RP.cursor];
	if (c->what == PICK_CHIP) chip_card(x, y, c);
	else if (c->what == PICK_PROGRAM) program_card(x, y, c);
	else {
		char sum[12], lines[32];
		snprintf(sum, sizeof sum, "+%d", c->id * 20);
		library_card_blank(x, y, LIB_STD);
		head_sum(x, y, "MAX HP", sum);
		snprintf(lines, sizeof lines, "%s\nx%d", reward_pick_hp_name(), c->id);
		library_card_lines(x, y, lines);
	}
}

/* ---- the list ---- */

/* A row: its icon (a chip's) or its colour (a program's), its name, and
 * a chip's code in yellow in a column of its own, as BN6's folder lists
 * set it: nothing else stands there, so a code is never read as a count
 * (an O read as a zero beside HPMemory's x2, the owner's catch). The code
 * in heavy capitals, here and on the card, whose zero is slashed: the
 * list's and the chat font's O is a zero's oval */
#define NAME_X 26
#define CURSOR_WAITS 96   /* the cursor's alpha while A waits */
#define CODE_X (NAME_X + 8 * 9)
static void row(SDL_Rect f, int r) {
	int y = f.y + 2 + r * row_h();
	char name[ROM_NAME] = "";
	if (r >= RP.o.n) snprintf(name, sizeof name, "%s", reward_pick_skip_name());
	else {
		const PickChoice *c = &RP.o.c[r];
		if (c->what == PICK_CHIP) {
			second_chip_icon(c->id, f.x + 8, y - 1);
			chips_name(c->id, name, sizeof name);
			char code[2] = { c->code >= 26 ? '*' : (char)('A' + c->code), 0 };
			look_title(f.x + CODE_X + 1, y + 4, code, LOOK_SHADE);
			look_title(f.x + CODE_X, y + 3, code, CODE_INK);
			if (!meta_library_has(c->id)) look_new(f.x + CODE_X + 11, y + 3, reward_pick_new());
		} else if (c->what == PICK_PROGRAM) {
			second_color_swatch(c->code, f.x + 11, y + 3, 7);
			program_name(c->id, name, sizeof name);
		} else snprintf(name, sizeof name, "%s", reward_pick_hp_name());
	}
	text_draw_cells(f.x + NAME_X, y + 1, name, LOOK_TEXT, LOOK_SHADE);
	/* (still and faded while A would take nothing: reward_pick_state.h) */
	if (r == RP.cursor && reward_pick_ready()) look_cursor(f.x - 3, y + 2);
	else if (r == RP.cursor) look_cursor_scaled(f.x - 3, y + 2, 1, CURSOR_WAITS);
}

/* ---- the information box ---- */

/* the box's words: in from its sides, as look_info's room and the page's
 * margins leave them; the lines a box `info_h` tall holds whole */
#define INFO_TEXT_W (WIN_W - 4 - 9)
static int room_of(int info_h) { return (info_h - 2 - LOOK_CAPS_H - 1 - 2 - 1 - LOOK_TEXT_H) / LOOK_LINE + 1; }

/* the shown pick's rows' height and its window's */
static int row_h(void) {
	for (int k = 0; k < RP.o.n; ++k)
		if (RP.o.c[k].what == PICK_CHIP) return RP.o.n > PICK_CHIPS ? ROW_FOUR_H : ROW_CHIP_H;
	return ROW_TEXT_H;
}
static int win_h(void) { return WIN_H(reward_pick_rows(), row_h()); }

void reward_pick_info_text(int what, int id, char *s, size_t n) {
	if (!n) return;
	s[0] = 0;
	if (what == PICK_CHIP) {
		/* (BN6's own description, as its shops show it on R; its three
		 * lines run on) */
		chips_desc_lines(id, s, n);
		for (char *ch = s; *ch; ++ch) if (*ch == '\n') *ch = ' ';
	} else if (what == PICK_PROGRAM) {
		/* (MegaMan's words of what it does, its name left off) */
		const char *about = navicust_about(id), *colon = about ? strchr(about, ':') : NULL;
		snprintf(s, n, "%s", colon ? colon + 1 + (colon[1] == ' ') : about ? about : "");
		if (s[0] >= 'a' && s[0] <= 'z') s[0] = (char)(s[0] - 'a' + 'A');
	}
}

int reward_pick_info_lines(const char *s) { return look_wrapped_lines(s, INFO_TEXT_W); }

/* (the least a pick leaves: a draft's four rows of text, three of chips, a
 * Server's four) */
int reward_pick_info_room(void) {
	int least = room_of(INFO_H(WIN_H(PICK_CHIPS + 1, ROW_TEXT_H))), chips = room_of(INFO_H(WIN_H(PICK_CHIPS, ROW_CHIP_H))),
		server = room_of(INFO_H(WIN_H(PICK_MOST, ROW_FOUR_H)));
	if (chips < least) least = chips;
	return server < least ? server : least;
}

/* A text longer than the box, scrolled as BN6's chat box scrolls: the
 * first lines held, then a line up every second, the last held, and round
 * from the top again; from the cursor's last move */
#define SCROLL_HOLD 90
#define SCROLL_STEP 60
#define SCROLL_END 120
static int scrolled(int lines, int room) {
	int extra = lines - room;
	if (extra <= 0) return 0;
	int round = SCROLL_HOLD + extra * SCROLL_STEP + SCROLL_END, t = (RP.t - RP.moved) % round;
	int k = t < SCROLL_HOLD ? 0 : 1 + (t - SCROLL_HOLD) / SCROLL_STEP;
	return k < extra ? k : extra;
}

_Static_assert(PICK_CELL == SECOND_SHAPE_CELL && PICK_SHAPE_W == SECOND_SHAPE_W, "a program's shape is the second screen's");
void reward_pick_shape(const NaviShape *s, int x, int y) { second_program_shape(s, x, y); }
void reward_pick_color(int color, int x, int y, int size) { second_color_swatch(color, x, y, size); }

void reward_pick_page(int x, int y, int h, const char *label, const char *s) {
	SDL_Rect r = look_info(x, y, WIN_W, h, label);
	fill_rect(r.x + 1, r.y + 1, r.w - 2, r.h - 1, LOOK_PAGE);
	int room = room_of(h), lines = reward_pick_info_lines(s);
	LookLines at = { r.x + 5, r.y + 1, INFO_TEXT_W, scrolled(lines, room), room, LOOK_INK, LOOK_INK_SHADE };
	look_wrapped_from(s, &at);
}

static void info(int x, int y, int h) {
	const char *label = RP.vault ? (RP.kind == PICK_ORDER ? "ORDER ONE" : "TAKE ONE") : reward_pick_label();
	char s[200] = "";
	const char *tag = NULL;
	if (RP.cursor >= RP.o.n) reward_pick_skip_info(s, sizeof s, RP.o.frags);
	else {
		const PickChoice *c = &RP.o.c[RP.cursor];
		if (c->what == PICK_CHIP) reward_pick_info_text(PICK_CHIP, c->id, s, sizeof s);
		else if (c->what == PICK_PROGRAM) {
			/* (its part on the box's tag, as KeyItem's box carries KEYITEM) */
			reward_pick_info_text(PICK_PROGRAM, c->id, s, sizeof s);
			int part = NAVI_PART, color;
			navicust_part(reward_pick_variant(c->id, c->code), &part, &color);
			tag = reward_pick_part(part);
		} else reward_pick_hp_info(s, sizeof s, RP.hp_gain, RP.max_hp);
	}
	reward_pick_page(x, y, h, label, s);
	if (!tag) return;
	int tw = look_caps_width(tag) + 8;
	look_tag(x + WIN_W - tw - 3, y + 1, tw, 7, tag, LOOK_BAND);
}

/* ---- the first layer's gift ----
 * The lead takes the short Library card. Every extra stays in view
 * under its description, with the one reroll beside the list. */
static void hp_plus(int x, int y, int unit, SDL_Color ink) {
	fill_rect(x + unit, y, unit, 3 * unit, ink);
	fill_rect(x, y + unit, 3 * unit, unit, ink);
}

/* The shortcut belongs to the whole offer, outside the rows A takes. */
static void roll_strip(int x, int y) {
	look_panel(x, y, 157, 16);
	if (RP.roll == ROLL_USED) {
		look_text(x + 78, y + 2, reward_pick_final(), LOOK_TEXT, LOOK_PANEL_SHADE, TEXT_CENTER);
		return;
	}
	int key = control_key_width(BTN_R);
	control_key(x + 8, y + 2, BTN_R, roll_asking());
	look_text(x + 14 + key, y + 2, reward_pick_roll(), LOOK_TEXT, LOOK_PANEL_SHADE, TEXT_LEFT);
	look_text(x + 149, y + 2, "x1", LOOK_PANEL_GOLD, LOOK_PANEL_SHADE, TEXT_RIGHT);
}

/* Dive Support knows the distribution. No speaker, no outcome revealed. */
static void roll_page(int x, int y) {
	SDL_Rect p = look_info(x + 6, y + 96, 228, LOOK_NAV_H, reward_pick_support());
	fill_rect(p.x, p.y, p.w, p.h - 1, LOOK_PAGE);
	look_text(p.x + 112, p.y + (RP.hp_room > 0 ? 1 : 7), reward_pick_question(), LOOK_INK, LOOK_INK_SHADE, TEXT_CENTER);
	if (RP.hp_room > 0) {
		char risk[48];
		reward_pick_odds(risk, sizeof risk, RP.hp_room);
		look_text(p.x + 112, p.y + 16, risk, LOOK_NAVY, LOOK_INK_SHADE, TEXT_CENTER);
	}
	look_text(p.x + 62, p.y + 32, reward_pick_answer(true), LOOK_INK, LOOK_INK_SHADE, TEXT_LEFT);
	look_text(p.x + 149, p.y + 32, reward_pick_answer(false), LOOK_INK, LOOK_INK_SHADE, TEXT_LEFT);
	look_choice(p.x + (RP.roll == ROLL_YES ? 49 : 136), p.y + 31);
}

static void gift_row(int x, int y, int r) {
	const PickChoice *c = &RP.o.c[r];
	bool lit = r == RP.cursor;
	char name[ROM_NAME];
	if (lit) {
		fill_rect(x, y + 2, 147, 17, LOOK_NAVY_LO);
		if (reward_pick_ready()) look_cursor(x + 2, y + 5);
		else look_cursor_scaled(x + 2, y + 5, 1, CURSOR_WAITS);
	}
	if (c->what == PICK_CHIP) {
		second_chip_icon(c->id, x + 15, y + 2);
		chips_name(c->id, name, sizeof name);
		char code[2] = { c->code == CHIP_CODE_STAR ? '*' : (char)('A' + c->code), 0 };
		look_title(x + 111, y + 7, code, LOOK_PANEL_GOLD);
		if (c->more) {
			char more[3] = { '+', (char)('0' + c->more), 0 };
			look_title(x + 126, y + 7, more, LOOK_EDGE);
		} else if (!meta_library_has(c->id)) look_new(x + 125, y + 7, reward_pick_new());
	} else if (c->what == PICK_PROGRAM) {
		second_color_swatch(c->code, x + 19, y + 6, 8);
		program_name(c->id, name, sizeof name);
	} else {
		hp_plus(x + 19, y + 6, 3, LOOK_GREEN_HI);
		snprintf(name, sizeof name, "%s", reward_pick_hp_name());
		char count[8];
		snprintf(count, sizeof count, "x%d", c->id);
		look_text(x + 141, y + 4, count, LOOK_EDGE, LOOK_SHADE, TEXT_RIGHT);
	}
	look_text(x + 35, y + 4, name, lit ? LOOK_GOLD : LOOK_TEXT, LOOK_SHADE, TEXT_LEFT);
}

/* Memory modules, each with a lit cross and a row of pins. */
static void memory(int x, int y) {
	fill_rect(x - 1, y + 1, 38, 29, LOOK_NAVY_LO);
	fill_rect(x + 1, y - 1, 34, 33, LOOK_NAVY_LO);
	fill_rect(x, y + 2, 36, 26, LOOK_EDGE_LO);
	fill_rect(x + 2, y, 32, 29, LOOK_EDGE);
	fill_rect(x + 3, y + 1, 30, 2, LOOK_PAGE);
	fill_rect(x + 3, y + 4, 30, 22, LOOK_NAVY);
	fill_rect(x + 4, y + 5, 28, 19, LOOK_GREEN_LO);
	hp_plus(x + 11, y + 8, 5, LOOK_GREEN);
	hp_plus(x + 10, y + 7, 5, LOOK_PAGE);
	for (int i = 0; i < 6; ++i) {
		fill_rect(x + 4 + 5 * i, y + 27, 3, 4, LOOK_ORANGE);
		fill_rect(x + 4 + 5 * i, y + 27, 2, 3, LOOK_PANEL_GOLD);
	}
}

static void gift_preview(int x, int y, const PickChoice *c) {
	if (c->what == PICK_CHIP) {
		library_card_compact(x, y, c->id);
		char code[2] = { c->code == CHIP_CODE_STAR ? '*' : (char)('A' + c->code), 0 };
		look_title(x + 7, y + 55, code, CODE_INK);
		return;
	}
	look_box(x, y, 68, 78, LOOK_NAVY_LO);
	if (c->what == PICK_PROGRAM) {
		NaviShape s;
		int variant = reward_pick_variant(c->id, c->code), part = NAVI_PART, color;
		if (navicust_shape(variant, &s)) second_program_shape(&s, x + 4, y + 4);
		navicust_part(variant, &part, &color);
		const char *kind = reward_pick_part(part);
		look_caps(x + 34 - look_caps_width(kind) / 2, y + 67, kind, LOOK_PAGE, LOOK_NAVY_LO);
	} else {
		for (int k = 0; k < c->id; ++k) {
			int shift = (c->id - 1 - 2 * k) * (c->id > 2 ? 5 : 6);
			memory(x + 16 + shift, y + 15 - shift);
		}
		char value[16];
		reward_pick_hp_value(value, sizeof value, RP.hp_gain);
		look_title(x + 34 - look_title_width(value) / 2, y + 59, value, LOOK_PANEL_GOLD);
	}
}

static void gift_extras(SDL_Rect p, const PickChoice *c) {
	look_rule(p.x + 5, p.y + 30, p.w - 10, LOOK_INK_SHADE);
	int x = p.x + 5;
	for (int i = 0; i < c->more && i < PICK_MORE; ++i) {
		char name[ROM_NAME];
		chips_name(c->more_id[i], name, sizeof name);
		int code = c->more_code[i];
		char mark[2] = { code == CHIP_CODE_STAR ? '*' : (char)('A' + code), 0 };
		look_title(x, p.y + 36, "+", LOOK_GREEN_LO);
		int w = look_text_width(name);
		if (c->more == 2 && w > 63) {
			look_caps(x + 9, p.y + 37, name, LOOK_INK, LOOK_INK_SHADE);
			w = look_caps_width(name);
		} else look_text(x + 9, p.y + 32, name, LOOK_INK, LOOK_INK_SHADE, TEXT_LEFT);
		x += 12 + w;
		look_title(x, p.y + 36, mark, LOOK_NAVY);
		x += 15;
	}
}

static void gift_page(int x, int y, const PickChoice *c) {
	SDL_Rect p = look_navigator(x + 6, y + 96, 228, reward_pick_speaker(), FACE_MEGAMAN);
	char s[200] = "";
	if (c->what == PICK_HP) reward_pick_hp_info(s, sizeof s, RP.hp_gain, RP.max_hp);
	else reward_pick_info_text(c->what, c->id, s, sizeof s);
	if (c->more) gift_extras(p, c);
	if (c->archived || c->more) {
		const char *tag = reward_pick_source(c->archived);
		int w = look_caps_width(tag) + 8;
		look_tag(x + 231 - w, y + 97, w, 7, tag, LOOK_BAND);
	}
	int lines = look_wrapped_lines(s, p.w - 10), room = c->more ? 2 : 3;
	int h = c->more ? 30 : p.h;
	LookLines at = { p.x + 5, p.y + (h - (lines < room ? lines : room) * LOOK_LINE) / 2, p.w - 10,
		scrolled(lines, room), room, LOOK_INK, LOOK_INK_SHADE };
	look_wrapped_from(s, &at);
}

static void gift(int x, int y) {
	pet_panel_draw(x, y, reward_pick_title(PICK_GIFT));
	bool strip = RP.roll != ROLL_OFF;
	look_window(x + 76, y + 16, 157, strip ? 61 : 78, 0, false);
	const PickChoice *c = &RP.o.c[RP.cursor];
	gift_preview(x + 7, y + 16, c);
	int step = strip ? 17 : 22;
	int top = y + (strip ? 36 : 45) - (RP.o.n - 1) * step / 2;
	for (int i = 0; i < RP.o.n; ++i) gift_row(x + 81, top + i * step, i);
	if (strip) roll_strip(x + 76, y + 78);
	if (roll_asking()) roll_page(x, y);
	else gift_page(x, y, c);
}

/* Only the action that works now. Keep RELEASE steady between taps
 * while paging, then show how to browse or take the selected program. */
void reward_pick_hint(int x, int y, const char *take) {
	int right = x + CORE_W - 13;
	bool ready = reward_pick_ready();
	bool release = RP.rest < PICK_REST && RP.rest < RP.t;
	const char *action = ready && take ? take : release ? "RELEASE" : "CHOOSE";
	int label = look_caps_width(action);
	int key = (ready && take) || release ? control_key_width(BTN_A) : 20;
	int left = right - key - 4 - label;
	fill_rect(left - 4, y, right - left + 9, LOOK_BAND_H, LOOK_BAND);
	if (ready && take) {
		control_hint(left + 1, y + 1, BTN_A, action);
		return;
	}
	if (release) control_key(right - key, y + 1, BTN_A, false);
	else {
		look_vertical_arrow(left, y + 3, false);
		look_vertical_arrow(left + 11, y + 3, true);
	}
	int tx = release ? left : right - label;
	look_caps(tx, y + 3, action, LOOK_PAGE, LOOK_GREEN_LO);
	if (ready) return;
	int width = release ? RP.rest * label / PICK_REST : (RP.t + 1) * label / PICK_SEEN;
	fill_rect(tx, y + 10, label, 2, LOOK_GREEN_LO);
	fill_rect(tx, y + 10, width, 2, LOOK_GOLD);
}

static void other_pick(int x0, int y0) {
	SDL_Rect body = look_screen(x0, y0, CORE_W, CORE_H, reward_pick_title(RP.kind));
	if (RP.kind == PICK_DRAFT) reward_pick_hint(x0, y0, "TAKE");
	if (RP.locked) {
		vault_access(body);
		return;
	}
	card(x0 + CARD_X, y0 + CARD_Y);
	int wh = win_h();
	SDL_Rect f = look_window(x0 + WIN_X, y0 + WIN_Y, WIN_W, wh, 0, false);
	for (int r = 0; r < reward_pick_rows(); ++r) row(f, r);
	info(x0 + WIN_X, y0 + INFO_Y(wh), INFO_H(wh));
	if (RP.vault) vault_access(body);
}

void director_draw_pick(void) {
	if (!RP.up) return;
	int x0 = P.core_x, y0 = P.core_y;
	if (RP.kind == PICK_GIFT) gift(x0, y0);
	else if (RP.kind == PICK_WORKSHOP) workshop_draw(x0, y0);
	else other_pick(x0, y0);
	look_fade_in(x0, y0, CORE_W, CORE_H, RP.t);
}
