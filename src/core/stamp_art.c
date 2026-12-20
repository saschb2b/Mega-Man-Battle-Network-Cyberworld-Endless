#include "stamp_art.h"

#include "pet_panel.h"
#include "second_art.h"

/* The subjects on the stamps are chip records, independent of ownership or
 * the run's active pools. Use a different print for every space on a page.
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
};

static void glint(int x, int y, int size) {
	fill_rect(x - size, y, 2 * size + 1, 1, LOOK_TEXT);
	fill_rect(x, y - size, 1, 2 * size + 1, LOOK_TEXT);
	fill_rect(x - 1, y - 1, 3, 3, PET_GOLD);
}

/* The foil impression snaps onto the lower corner. Its short glint ends
 * before the next page turn. The number and the print always stay legible. */
static void seal(int x, int y, int tick) {
	const SDL_Color red = rgba(189, 33, 41, 255);
	if (tick < 9) y -= (9 - tick) * (9 - tick) / 4;
	for (int i = 0; i < 13; ++i) {
		int d = i < 6 ? 6 - i : i - 6, cut = d < 4 ? 0 : d - 3;
		fill_rect(x + cut, y + i, 31 - 2 * cut, 1, LOOK_CARD_DARK);
		if (i && i < 12) fill_rect(x + cut + 1, y + i, 29 - 2 * cut, 1, PET_GOLD);
		if (i > 1 && i < 11) fill_rect(x + cut + 2, y + i, 27 - 2 * cut, 1, red);
	}
	look_caps(x + 4, y + 4, "GET!", LOOK_PAGE, LOOK_NEW_SHADE);
	if (tick >= 9 && tick < 32) glint(x + 28, y + 2, 6 - (tick - 9) / 5);
}

void stamp_card(int x, int y, AchievementRow r, int tick) {
	look_card(x, y, 68, 78);
	fill_rect(x + 4, y + 3, 60, 64, LOOK_CARD_DARK);
	second_chip_art(subjects[r.id], x + 6, y + 5, 1);
	char id[24];
	snprintf(id, sizeof id, "NO.%02d", r.id + 1);
	look_caps(x + 7, y + 58, id, LOOK_PAGE, LOOK_CARD_INK);
	if (r.earned) seal(x + 36, y + 46, tick);
	else if (r.pinned) look_new(x + 42, y + 58, "PIN");
	else {
		for (int i = 0; i < 3; ++i)
			fill_rect(x + 45 + 6 * i, y + 59, 3, 3, LOOK_METAL_LO);
	}
}

/* Unfilled sockets show the Library icon under blue glass. Gold contacts,
 * a white rim and the full-color icon mark a stamp already in the PET. */
void stamp_slot(int x, int y, AchievementRow r, bool focus, int tick) {
	SDL_Color rim = r.earned ? PET_GOLD : LOOK_SHADE;
	fill_rect(x + 1, y + 1, 23, 22, LOOK_NAVY_LO);
	fill_rect(x, y + 2, 23, 20, rim);
	fill_rect(x + 2, y, 21, 2, rim);
	fill_rect(x + 2, y + 1, 20, 17, r.earned ? LOOK_PAGE : LOOK_NAVY_LO);
	second_chip_icon(subjects[r.id], x + 4, y + 2);
	if (!r.earned) fill_rect(x + 4, y + 2, 16, 16, rgba(10, 58, 80, focus ? 15 : 90));
	for (int i = 0; i < 5; ++i) fill_rect(x + 3 + 4 * i, y + 19, 2, 3, r.earned ? LOOK_ORANGE : LOOK_NAVY_LO);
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
