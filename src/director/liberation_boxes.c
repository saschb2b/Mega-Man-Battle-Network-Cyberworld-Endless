/* The boxes of words a liberation's board draws itself, laid out from
 * their words (liberation_boxes.h). A box is as wide and as tall as its
 * words in their letters, their margins measured from its field (the
 * frame's inside): the stakes box over BN5's board once stood its third
 * line on its frame, its width counted for the slim frame a box under 16
 * rows has while three lines made it the framed one. */
#include "liberation_boxes.h"

#include <string.h>

#include "guardians.h"
#include "emu.h"
#include "liberation_battle.h"
#include "liberation_battle_words.h"
#include "liberation_pieces.h"
#include "liberation_state.h"
#include "liberation_words.h"
#include "pet_look.h"
#include "platform.h"

#define WORDS_IN   4    /* the words' margin inside a field, left and right */
#define WORDS_TOP  3    /* ... above them and below */
#define LINE       13   /* a line of the chat font's (LOOK_TEXT_H, a row apart) */
#define SPAN_GAP   8    /* between two pieces of words on a line */
#define COLUMN_GAP 16   /* ... the stakes' two on one, set apart as columns, the second at the line's end */
#define CAPS_H     (LOOK_CAPS_H + 1)   /* small capitals and their shade */

void lib_box_words(LibBox *b, int x, int y, int w, int h) {
	if (b->n < LIB_BOX_WORDS) b->words[b->n++] = (SDL_Rect){ x, y, w, h };
}

/* Whether every piece of `b`'s words stands in its field `mx` columns and
 * `my` rows clear of its edge, and the box in the picture */
static bool fits(const LibBox *b, int mx, int my) {
	if (b->box.x < 0 || b->box.y < 0 || b->box.x + b->box.w > EMU_W || b->box.y + b->box.h > EMU_H) return false;
	for (int i = 0; i < b->n; ++i) {
		const SDL_Rect *t = &b->words[i];
		if (t->x - b->field.x < mx || b->field.x + b->field.w - (t->x + t->w) < mx) return false;
		if (t->y - b->field.y < my || b->field.y + b->field.h - (t->y + t->h) < my) return false;
	}
	return true;
}

static int width(const char *s) { return s && s[0] ? look_text_width(s) : 0; }
static int caps_width(const char *s) { return look_caps_width(s) + 1; }

/* ---- the stakes ---- */

void lib_stakes_box(const LibStakesLines *l, bool bn5, int x, int y, bool left, LibBox *o) {
	int wa = width(l->stakes), wb = width(l->first), wc = width(l->around);
	int second = wb + (wb && wc ? COLUMN_GAP : 0) + wc, lines = second ? 2 : 1;
	int tw = wa > second ? wa : second;
	/* (BN5's window: the frame's sides 4, its top 8 and its foot 5 of its
	 * tiles, lib_piece_frame_field; the PET's box: 3 a side) */
	int side = bn5 ? 4 : 3, top = bn5 ? 8 : 3, foot = bn5 ? 5 : 3;
	int w = side + WORDS_IN + tw + WORDS_IN + side, h = top + WORDS_TOP + LOOK_TEXT_H + LINE * (lines - 1) + WORDS_TOP + foot;
	*o = (LibBox){ .box = { left ? x : x - w, y, w, h } };
	o->field = bn5 ? lib_piece_frame_field(o->box.x, y, w, h) : look_box_field(o->box.x, y, w, h);
	int tx = o->field.x + WORDS_IN, ty = o->field.y + WORDS_TOP;
	lib_box_words(o, tx, ty, wa, LOOK_TEXT_H);
	if (wb) lib_box_words(o, tx, ty + LINE, wb, LOOK_TEXT_H);
	/* (Surrounded beside the first turn's count: at the line's end, apart
	 * from it, not read on as one sentence) */
	if (wc) lib_box_words(o, wb ? o->field.x + o->field.w - WORDS_IN - wc : tx, ty + LINE, wc, LOOK_TEXT_H);
}

/* The stakes' lines, into `t`: the Surrounded line whole
 * where it has its line to itself */
typedef struct {
	char a[40], b[40], c[40];
} StakesText;

static LibStakesLines stakes_lines(const LibStakes *s, StakesText *t) {
	lib_stakes_words(s, t->a, sizeof t->a, t->b, sizeof t->b);
	lib_surrounded_words(s, !t->b[0], t->c, sizeof t->c);
	return (LibStakesLines){ t->a, t->b, t->c };
}

void lib_stakes_draw(bool bn5, int x, int y, bool left) {
	if (LB.step != LIB_STEP_MENU || !LB.can[LB.menu]) return;
	LibStakes s;
	int fx, fy;
	lib_faced(&fx, &fy);
	if (!lib_battle_stakes(fx, fy, LB.menu, &s)) return;
	StakesText t;
	LibStakesLines l = stakes_lines(&s, &t);
	LibBox o;
	lib_stakes_box(&l, bn5, x, y, left, &o);
	/* (BN5's window and the command window's white beside it, unshaded as
	 * its lines are; or the PET's box, its lines' shade under them) */
	SDL_Color white = bn5 ? rgba(240, 248, 240, 255) : LOOK_TEXT, shade = bn5 ? rgba(0, 0, 0, 0) : LOOK_SHADE;
	if (bn5) lib_piece_frame(o.box.x, o.box.y, o.box.w, o.box.h);
	else look_box(P.core_x + o.box.x, P.core_y + o.box.y, o.box.w, o.box.h, LOOK_NAVY);
	bool first = t.b[0] != 0;
	const char *say[3] = { t.a, first ? t.b : t.c, first ? t.c : "" };
	SDL_Color col[3] = { white, first ? LOOK_GOLD : white, white };
	for (int i = 0; i < o.n; ++i)
		look_text(P.core_x + o.words[i].x, P.core_y + o.words[i].y, say[i], col[i], shade, TEXT_LEFT);
}

/* ---- the PET look's menu and corner ---- */

void lib_menu_box(const char *label, const char *const *lines, int n, int right, int y, LibBox *o) {
	int wl = caps_width(label), wide = 0;
	for (int i = 0; i < n; ++i)
		if (width(lines[i]) > wide) wide = width(lines[i]);
	int fw = WORDS_IN + wl + WORDS_IN, fl = LIB_MENU_LINES_X + wide + WORDS_IN;
	if (fl > fw) fw = fl;
	int fh = WORDS_TOP + CAPS_H + WORDS_TOP + LINE * (n - 1) + LOOK_TEXT_H + WORDS_TOP;
	int w = fw + 2 * LOOK_FRAME, h = fh + 2 * LOOK_FRAME;
	*o = (LibBox){ .box = { right - w, y, w, LOOK_BAND_H + h } };
	o->field = (SDL_Rect){ right - w + LOOK_FRAME, y + LOOK_BAND_H + LOOK_FRAME, fw, fh };
	lib_box_words(o, o->field.x + WORDS_IN, o->field.y + WORDS_TOP, wl, CAPS_H);
	for (int i = 0; i < n; ++i)
		lib_box_words(o, o->field.x + LIB_MENU_LINES_X, o->field.y + WORDS_TOP + CAPS_H + WORDS_TOP + i * LINE, width(lines[i]), LOOK_TEXT_H);
}

void lib_corner_box(const char *phase, const char *par, const char *op, int pips, int right, int y, LibBox *o) {
	int w1 = caps_width(phase) + SPAN_GAP + caps_width(par), w2 = caps_width(op) + WORDS_IN + pips * LIB_PIP_STEP - 2;
	int fw = WORDS_IN + (w1 > w2 ? w1 : w2) + WORDS_IN, fh = WORDS_TOP + CAPS_H + WORDS_TOP + CAPS_H + WORDS_TOP;
	int w = fw + 6, h = fh + 6;
	*o = (LibBox){ .box = { right - w, y, w, h } };
	o->field = look_box_field(right - w, y, w, h);
	int x = o->field.x + WORDS_IN, y1 = o->field.y + WORDS_TOP, y2 = y1 + CAPS_H + WORDS_TOP;
	lib_box_words(o, x, y1, caps_width(phase), CAPS_H);
	lib_box_words(o, o->field.x + o->field.w - WORDS_IN - caps_width(par), y1, caps_width(par), CAPS_H);
	lib_box_words(o, x, y2, caps_width(op), CAPS_H);
	lib_box_words(o, x + caps_width(op) + WORDS_IN, y2, pips * LIB_PIP_STEP - 2, LOOK_CAPS_H);
}

/* ---- the check ---- */

static const char *unfit;
static char unfit_words[48];

static void check(const char *box, const LibBox *o, int mx, int my, const char *words) {
	if (unfit || fits(o, mx, my)) return;
	unfit = box;
	snprintf(unfit_words, sizeof unfit_words, "%s", words);
}

/* One stakes the board can show, in both looks: BN5's at the top left and
 * clear of the Navi in play (its frame's foot ends 2 clear rows short of
 * the box's), the PET's under its menu at `pet_y` */
static void check_one(const LibStakes *s, int pet_y) {
	StakesText t;
	LibStakesLines l = stakes_lines(s, &t);
	const char *longest = t.b[0] ? t.b : t.a;
	LibBox o;
	lib_stakes_box(&l, true, LIB_STAKES_X, LIB_STAKES_Y, true, &o);
	check("stakes", &o, WORDS_IN, WORDS_TOP, longest);
	if (!unfit && o.box.y + o.box.h - 2 > LIB_NAVI_TOP) {
		unfit = "stakes over the Navi";
		snprintf(unfit_words, sizeof unfit_words, "%s", t.a);
	}
	lib_stakes_box(&l, false, EMU_W - LIB_MENU_RIGHT, pet_y, false, &o);
	check("stakes (PET)", &o, WORDS_IN, WORDS_TOP, longest);
}

/* Every stakes: what a win does (a dark panel's, the Darkloid's, a
 * guardian's, a DarkHole's), the panels it frees, the first turn's count,
 * Surrounded or not */
static void check_stakes(void) {
	/* (the PET's under a menu of three lines) */
	const char *three[LIB_CMDS] = { "Liberation", "LongSwrd", "Pass" };
	LibBox menu;
	lib_menu_box(lib_faced_label(LIB_DARK), three, LIB_CMDS, EMU_W - LIB_MENU_RIGHT, LIB_MENU_Y, &menu);
	int pet_y = menu.box.y + menu.box.h + LIB_MENU_GAP;
	enum { KINDS = 4, FREED = 19, MORE = 9 };
	for (int i = 0; i < KINDS * FREED * MORE * 2; ++i) {
		int kind = i % KINDS, freed = 1 + i / KINDS % FREED, more = i / (KINDS * FREED) % MORE, around = i / (KINDS * FREED * MORE);
		LibStakes s = { .turns = LIB_TURNS, .freed = freed, .one_turn = more, .surrounded = around,
		                .darkloid = kind == 1, .unit = kind == 2, .hole = kind == 3 };
		check_one(&s, pet_y);
	}
}

/* Every command each Navi has, in BN5's window and the PET's menu, under
 * every label of what MegaMan can face */
static void check_menus(void) {
	const char *labels[64];
	int nl = 0;
	for (int k = 0; k < LIB_KINDS; ++k)
		if (lib_faced_label(k)[0]) labels[nl++] = lib_faced_label(k);
	for (int u = 0; u < 4; ++u) labels[nl++] = lib_unit_name(u);
	for (int g = 1; g <= GUARDIAN_DARKLOID_FIRST + 3 && nl < 64; ++g) labels[nl++] = guardian(g)->name;
	for (int command = 0; command < LIB_DOS; ++command) {
		const char *lines[LIB_CMDS];
		for (int c = 0; c < LIB_CMDS; ++c) lines[c] = lib_command_label(c, command);
		LibBox o;
		lib_piece_window_box(lines, LIB_CMDS, &o);
		check("command window", &o, WORDS_IN, 1, lines[LIB_CMD_LONGSWRD]);
		for (int l = 0; l < nl; ++l) {
			lib_menu_box(labels[l], lines, LIB_CMDS, EMU_W - LIB_MENU_RIGHT, LIB_MENU_Y, &o);
			check("command menu (PET)", &o, WORDS_IN, WORDS_TOP, strlen(labels[l]) > strlen(lines[1]) ? labels[l] : lines[1]);
		}
	}
}

void lib_boxes_describe(FILE *f) {
	unfit = NULL;
	if (look_text_width("A") <= 0) return;
	check_stakes();
	check_menus();
	char phase[24], par[24];
	snprintf(phase, sizeof phase, "%s %d", lib_label_phase, 99);
	snprintf(par, sizeof par, "%s %d", lib_label_par, 99);
	LibBox o;
	lib_corner_box(phase, par, lib_label_op, LIB_OP_MAX, EMU_W - 4, 4, &o);
	check("corner (PET)", &o, WORDS_IN, WORDS_TOP, phase);
	if (unfit) fprintf(f, "boxes %s: %s\n", unfit, unfit_words);
	else fprintf(f, "boxes ok\n");
}
