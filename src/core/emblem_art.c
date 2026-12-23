#include "emblem_art.h"

#include <stdio.h>

#include "emblem_text.h"
#include "people.h"
#include "pet_panel.h"
#include "second_art.h"

static void glint(int x, int y, int size) {
	fill_rect(x - size, y, 2 * size + 1, 1, LOOK_TEXT);
	fill_rect(x, y - size, 1, 2 * size + 1, LOOK_TEXT);
	fill_rect(x - 1, y - 1, 3, 3, LOOK_PANEL_GOLD);
}

const char emblem_mark[16][17] = {
	"     ######     ",
	"   ##wwwwyy##   ",
	"  #wwwyyyyyyg#  ",
	" #wwy######yyg# ",
	" #wy##  ww ##g# ",
	"#wy##  wyy ##yg#",
	"#wy#  wyy   #yg#",
	"#wy# wyyyyy #yg#",
	"#yy# yyyygg #yg#",
	"#yy#    yg  #yg#",
	"#yy##  yg  ##yg#",
	" #yy## g  ##yg# ",
	" #gyy######ygg# ",
	"  #gyyyyyyygg#  ",
	"   ##gggggg##   ",
	"     ######     ",
};

/* A scan line runs up the card. The same gold circuit that opens
 * the log powers up in its bottom contact. */
static void power_up(int x, int y, int tick) {
	if (tick < 14) {
		int line = y + 52 - tick * 4;
		fill_rect(x, line + 1, 56, 2, rgba(33, 247, 247, 125));
		fill_rect(x, line, 56, 1, LOOK_TEXT);
	}
	int bx = x + 40, by = y + 42;
	for (int i = 0; i < 20; ++i) {
		int d = SDL_abs(i - 10), cut = d > 5 ? d - 5 : 0;
		fill_rect(bx - 2 + cut, by - 2 + i, 20 - 2 * cut, 1, LOOK_CARD_DARK);
		if (i && i < 19) fill_rect(bx - 1 + cut, by - 2 + i, 18 - 2 * cut, 1, LOOK_NAVY_LO);
	}
	for (int i = 0; i < 16; ++i)
		for (int j = 0; j < 16; ++j) {
			char c = emblem_mark[i][j];
			if (c == ' ') continue;
			SDL_Color ink = c == '#' ? LOOK_CARD_DARK : c == 'g' ? LOOK_ORANGE : c == 'w' ? LOOK_PAGE : LOOK_PANEL_GOLD;
			fill_rect(bx + j, by + i, 1, 1, tick < 6 && c != '#' ? LOOK_EDGE : ink);
		}
	if (tick >= 8 && tick < 32) glint(bx + 13, by + 2, 6 - (tick - 8) / 5);
}

/* A chip's picture as its card shows it, or a friend's as BN6 frames it */
static void picture(int id, int x, int y) {
	int face = emblem_face(id);
	if (face == FACE_NONE) { second_chip_art(emblem_subject(id), x, y, 1); return; }
	people_portrait(face, x + 28, y + 24);
}

static void icon(int id, int x, int y) {
	int face = emblem_face(id);
	if (face == FACE_NONE) { second_chip_icon(emblem_subject(id), x, y); return; }
	fill_rect(x, y, 16, 16, LOOK_SLOT);
	people_head(face, x, y);
}

void emblem_card(int x, int y, AchievementRow r, int tick) {
	look_card(x, y, 68, 78);
	fill_rect(x + 4, y + 3, 60, 64, LOOK_CARD_DARK);
	picture(r.id, x + 6, y + 5);
	char id[24];
	snprintf(id, sizeof id, "NO.%02d", r.no);
	look_caps(x + 7, y + 58, id, LOOK_PAGE, LOOK_CARD_INK);
	if (r.earned) power_up(x + 6, y + 5, tick);
	else if (r.pinned) look_new(x + 42, y + 58, "PIN");
	else {
		for (int i = 0; i < 3; ++i)
			fill_rect(x + 45 + 6 * i, y + 59, 3, 3, i < r.grade ? LOOK_EDGE : LOOK_METAL_LO);
	}
}

/* Unfilled sockets show the Library icon under blue glass. One, two or three
 * lit contacts show the grade even before the gold rim lights up. */
void emblem_slot(int x, int y, AchievementRow r, bool focus, int tick) {
	SDL_Color rim = r.earned ? LOOK_PANEL_GOLD : LOOK_SHADE;
	fill_rect(x + 1, y + 1, 23, 22, LOOK_NAVY_LO);
	fill_rect(x, y + 2, 23, 20, rim);
	fill_rect(x + 2, y, 21, 2, rim);
	fill_rect(x + 2, y + 1, 20, 17, r.earned ? LOOK_PAGE : LOOK_NAVY_LO);
	icon(r.id, x + 4, y + 2);
	if (!r.earned) fill_rect(x + 4, y + 2, 16, 16, rgba(10, 58, 80, focus ? 15 : 90));
	for (int i = 0; i < 3; ++i) {
		fill_rect(x + 3 + 6 * i, y + 18, 5, 4, LOOK_CARD_DARK);
		if (i < r.grade) fill_rect(x + 4 + 6 * i, y + 19, 3, 3, r.earned ? LOOK_PANEL_GOLD : LOOK_EDGE);
	}
	if (focus) {
		look_corners(x - 2, y - 2, 27, 26);
		look_cursor(x - 9, y + 6);
	}
	if (r.fresh || r.pinned) {
		/* PET status lamp, off the design itself. The Navigator spells it out. */
		fill_rect(x + 17, y + 1, 5, 5, LOOK_CARD_DARK);
		fill_rect(x + 17, y, 4, 4, r.fresh ? LOOK_NEW_SHADE : LOOK_EDGE_LO);
		fill_rect(x + 18, y + 1, 2, 2, r.fresh ? LOOK_PANEL_GOLD : LOOK_TEXT);
	}
	if (focus && r.earned && tick > 12 && tick < 36) glint(x + 19, y + 2, 6 - (tick - 12) / 5);
}
