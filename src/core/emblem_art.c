#include "emblem_art.h"

#include "pet_panel.h"
#include "second_art.h"

/* The subjects on the emblems are chip records, independent of ownership or
 * the run's active pools. Use a different icon for every space on a page.
 * E.g. AreaGrab for panels, a recovery for the last sliver, a signature
 * chip from each starting folder. */
static const int subjects[AC_COUNT] = {
	[AC_GUARD] = 151, [AC_SHORT] = 272, [AC_DEEP] = 208, [AC_CYCLE] = 142,
	[AC_SECRET] = 177, [AC_THREE] = 107, [AC_SIX] = 30, [AC_TEN] = 139,
	[AC_S] = 195, [AC_FLASH] = 34, [AC_THIN] = 163, [AC_QUICK] = 8,
	[AC_FULL] = 161, [AC_THREAD] = 85, [AC_SPRINT] = 168, [AC_DRY] = 189,
	[AC_ORDER] = 174, [AC_DUEL] = 73, [AC_PROTO] = 224, [AC_UNDER] = 167,
	[AC_GLITCH] = 36, [AC_POT] = 40, [AC_LAB] = 176, [AC_CUP] = 266,
	[AC_PAID] = 146, [AC_TRADE] = 76, [AC_VOW] = 180, [AC_TOWN] = 166,
	[AC_BOARD] = 202, [AC_CLUB] = 233, [AC_LAB_JOBS] = 143, [AC_DOZEN] = 138,
	[AC_SHELF] = 9, [AC_LIBRARY] = 254, [AC_SPINS] = 126, [AC_PROGRAMS] = 175,
	[AC_CODES] = 176, [AC_SONGS] = 148, [AC_ARCHIVE] = 190, [AC_COLORS] = 194,
	[AC_STANDARD] = 1, [AC_BLADE] = 71, [AC_STORM] = 30, [AC_ZCANON] = 162,
	[AC_BUSTING] = 5, [AC_LEAN] = 4, [AC_STEADY] = 158, [AC_NAVI] = 224,
	[AC_EMBER] = 20, [AC_TIDE] = 181, [AC_BREAKER] = 163, [AC_VARIETY] = 82,
	[AC_ADVANCE] = 73, [AC_SURGE] = 161, [AC_GRIDLOCK] = 167, [AC_DARES] = 182,
	[AC_CLOCK] = 174, [AC_STOCK] = 1, [AC_TWICE] = 151,
};

static void glint(int x, int y, int size) {
	fill_rect(x - size, y, 2 * size + 1, 1, LOOK_TEXT);
	fill_rect(x, y - size, 1, 2 * size + 1, LOOK_TEXT);
	fill_rect(x - 1, y - 1, 3, 3, PET_GOLD);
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
			SDL_Color ink = c == '#' ? LOOK_CARD_DARK : c == 'g' ? LOOK_ORANGE : c == 'w' ? LOOK_PAGE : PET_GOLD;
			fill_rect(bx + j, by + i, 1, 1, tick < 6 && c != '#' ? LOOK_EDGE : ink);
		}
	if (tick >= 8 && tick < 32) glint(bx + 13, by + 2, 6 - (tick - 8) / 5);
}

void emblem_card(int x, int y, AchievementRow r, int tick) {
	look_card(x, y, 68, 78);
	fill_rect(x + 4, y + 3, 60, 64, LOOK_CARD_DARK);
	second_chip_art(subjects[r.id], x + 6, y + 5, 1);
	char id[24];
	snprintf(id, sizeof id, "NO.%02d", r.id + 1);
	look_caps(x + 7, y + 58, id, LOOK_PAGE, LOOK_CARD_INK);
	if (r.earned) power_up(x + 6, y + 5, tick);
	else if (r.pinned) look_new(x + 42, y + 58, "PIN");
	else {
		for (int i = 0; i < 3; ++i)
			fill_rect(x + 45 + 6 * i, y + 59, 3, 3, i < r.grade ? PET_CYAN : LOOK_METAL_LO);
	}
}

/* Unfilled sockets show the Library icon under blue glass. One, two or three
 * lit contacts show the grade even before the gold rim lights up. */
void emblem_slot(int x, int y, AchievementRow r, bool focus, int tick) {
	SDL_Color rim = r.earned ? PET_GOLD : LOOK_SHADE;
	fill_rect(x + 1, y + 1, 23, 22, LOOK_NAVY_LO);
	fill_rect(x, y + 2, 23, 20, rim);
	fill_rect(x + 2, y, 21, 2, rim);
	fill_rect(x + 2, y + 1, 20, 17, r.earned ? LOOK_PAGE : LOOK_NAVY_LO);
	second_chip_icon(subjects[r.id], x + 4, y + 2);
	if (!r.earned) fill_rect(x + 4, y + 2, 16, 16, rgba(10, 58, 80, focus ? 15 : 90));
	for (int i = 0; i < 3; ++i) {
		fill_rect(x + 3 + 6 * i, y + 18, 5, 4, LOOK_CARD_DARK);
		if (i < r.grade) fill_rect(x + 4 + 6 * i, y + 19, 3, 3, r.earned ? PET_GOLD : PET_CYAN);
	}
	if (focus) {
		look_corners(x - 2, y - 2, 27, 26);
		look_cursor(x - 9, y + 6);
	}
	if (r.fresh || r.pinned) {
		/* PET status lamp, off the design itself. The Navigator spells it out. */
		fill_rect(x + 17, y + 1, 5, 5, LOOK_CARD_DARK);
		fill_rect(x + 17, y, 4, 4, r.fresh ? LOOK_NEW_SHADE : LOOK_EDGE_LO);
		fill_rect(x + 18, y + 1, 2, 2, r.fresh ? PET_GOLD : LOOK_TEXT);
	}
	if (focus && r.earned && tick > 12 && tick < 36) glint(x + 19, y + 2, 6 - (tick - 12) / 5);
}
