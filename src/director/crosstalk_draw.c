/* The choice stays on the floor. Walk onto a pad to read its chip and
 * the two circuits it leaves lit in ROUTE's bracket. Only the optional
 * phone link ever covers the field. */
#include "crosstalk_state.h"

#include <stdio.h>
#include <stdlib.h>

#include "data.h"
#include "director.h"
#include "director_state.h"
#include "gfx.h"
#include "fork_panel.h"
#include "pet_look.h"
#include "platform.h"
#include "second_art.h"
#include "text.h"

#define DARK rgba(9, 40, 67, 255)
#define AQUA rgba(101, 249, 246, 255)
#define PINK rgba(255, 157, 223, 255)

static void label(int mid, int y, const char *s, SDL_Color ink) {
	look_caps(mid - look_caps_width(s) / 2, y, s, ink, DARK);
}

static char letter(int code) { return code == 26 ? '*' : (char)('A' + code); }

static void chip_plate(int i, int x, int y, SDL_Color ink) {
	fill_rect(x - 10, y - 10, 20, 20, DARK);
	fill_rect(x - 9, y - 9, 18, 18, ink);
	fill_rect(x - 8, y - 8, 16, 16, LOOK_SLOT);
	second_chip_icon(D.objs.radio[i].id, x - 8, y - 8);
}

/* A receiver above each switch. The player stands on the switch, so
 * its icon lifts clear of him. The colours match the lines on the floor. */
static void receiver(int i) {
	int x = P.core_x + CT.sx[i], y = P.core_y + CT.sy[i];
	int phase = (CT.frame / 5 + i * 4) % 12;
	bool focus = i == CT.cursor;
	int lane = CT.cursor < 0 ? 0 : (i + 3 - CT.cursor) % 3;
	SDL_Color ink = !lane ? LOOK_GOLD : lane == 1 ? AQUA : PINK;
	int offset = abs(CT.sx[i] - 120);
	int rise = CT.sy[i] - 59;
	if (rise < 0 || CT.sy[i] > 120 || offset >= 32) rise = 0;
	else if (offset > 18) rise = rise * (32 - offset) / 14;
	if (CT.sy[i] > 109) rise = rise * (120 - CT.sy[i]) / 11;
	y -= 21 + rise + (phase < 6 ? phase : 12 - phase) / 2;
	if (CT.go) {
		if (!lane) return;
		y -= (24 - CT.go) * 2;
		x += (24 - CT.go) * (lane == 1 ? -2 : 2);
	}
	if (x - 11 < P.core_x || x + 11 >= P.core_x + CORE_W || y - 11 < P.core_y || y + 14 >= P.core_y + CORE_H) return;
	chip_plate(i, x, y, ink);
	if (focus) look_corners(x - 11, y - 11, 22, 22);
	for (int k = 0; k < 4; ++k)
		fill_rect(x - 3 + k, y + 10 + k, 7 - k * 2, 1, ink);
}

/* Each live relay carries its chip on the side facing the junction. */
static void relays(void) {
	for (int i = 0; i < 2; ++i) {
		if (CT.relays & (1 << i)) continue;
		int side = i ? -1 : 1;
		int x = P.core_x + CT.sx[i + 3] + side * 33, y = P.core_y + CT.sy[i + 3] - 25;
		if (x - 11 < P.core_x || x + 11 >= P.core_x + CORE_W || y - 11 < P.core_y || y + 11 >= P.core_y + CORE_H) continue;
		if (abs(x - (P.core_x + 120)) < 22 && abs(y - (P.core_y + 70)) < 25) continue;
		SDL_Color ink = i ? PINK : AQUA;
		int end = x - side * 17;
		fill_rect(i ? x : end, y - 2, 17, 5, DARK);
		fill_rect(i ? x : end, y - 1, 17, 2, ink);
		chip_plate((CT.chosen + 1 + i) % 3, x, y, ink);
	}
}

static void reading(int x, int y) {
	int i = CT.cursor, foe = radio_foe(i);
	ChipInfo ci;
	chip_info(D.objs.radio[i].id, &ci);
	char code[2] = { letter(D.objs.radio[i].code), 0 };
	SDL_Rect f = look_window(x + 68, y + CORE_H - LOOK_RAIL - LOOK_NAV_H, 98, LOOK_NAV_H, 0, false);
	fork_panel_fit(ci.name, f.w - 18);
	look_text(f.x + 3, f.y + 2, ci.name, LOOK_TEXT, LOOK_SHADE, TEXT_LEFT);
	look_text(f.x + f.w - 3, f.y + 2, code, LOOK_GOLD, LOOK_SHADE, TEXT_RIGHT);
	const char *tag = !i ? "PET" : i == 1 ? "Router" : CT.paired ? "Phone" : "Tower";
	fork_panel_wave(f.x + 10, f.y + 23, CT.frame / (2 + i), 5);
	char word[24];
	snprintf(word, sizeof word, "%s", CT.known[foe] ? CT.names[foe] : tag);
	fork_panel_fit(word, f.w - 24);
	look_text(f.x + 22, f.y + 17, word, AQUA, LOOK_SHADE, TEXT_LEFT);
	fill_rect(f.x + 1, f.y + 32, f.w - 2, 1, LOOK_SHADE);
	look_hint(f.x + 3, f.y + 38, "A", "CUT");
	look_hint(f.x + f.w - 3 - look_hint_width("R", CT.paired ? "OFF" : "PHONE"), f.y + 38, "R", CT.paired ? "OFF" : "PHONE");
}

static void phone(void) {
	int w = look_hint_width("B", "BACK");
	fill_rect(P.core_x + CORE_W - 14 - w, P.core_y + 9, w + 8, 9, LOOK_GREEN);
	look_band_hint(P.core_x, P.core_y, CORE_W, "B", "BACK");
	look_box(P.core_x + 9, P.core_y + 21, 222, 129, DARK);
	if (CT.error) {
		text_draw(P.core_x + 120, P.core_y + 63, "No local link", LOOK_GOLD, TEXT_CENTER);
		text_draw(P.core_x + 120, P.core_y + 83, "You can still cross.", LOOK_TEXT, TEXT_CENTER);
		return;
	}
	int k = 116 / (CT.size + 8), x0 = P.core_x + 73 - k * CT.size / 2, y0 = P.core_y + 85 - k * CT.size / 2;
	fill_rect(P.core_x + 15, P.core_y + 27, 116, 116, LOOK_TEXT);
	for (int y = 0; y < CT.size; ++y)
		for (int x = 0; x < CT.size; ++x)
			if (CT.code[y * CT.size + x]) fill_rect(x0 + k * x, y0 + k * y, k, k, rgba(0, 0, 0, 255));
	label(P.core_x + 180, P.core_y + 39, "PHONE", AQUA);
	text_draw(P.core_x + 180, P.core_y + 58, "Same Wi-Fi", LOOK_TEXT, TEXT_CENTER);
	text_draw(P.core_x + 180, P.core_y + 78, "Scan to", LOOK_TEXT, TEXT_CENTER);
	text_draw(P.core_x + 180, P.core_y + 92, "send a pulse", LOOK_TEXT, TEXT_CENTER);
	text_draw(P.core_x + 180, P.core_y + 106, "on the line!", LOOK_GOLD, TEXT_CENTER);
}

void director_draw_radio(void) {
	int x = P.core_x, y = P.core_y;
	if (CT.pairing) {
		look_screen(x, y, CORE_W, CORE_H, "CROSSTALK");
		phone();
		return;
	}
	if (!CT.field || D.map_shown || director_cover() != COVER_NONE) return;
	if (CT.chosen >= 0 && !CT.go) {
		relays();
		if (CT.dock) {
			const char *tag = CT.paired ? "UNLINK" : "PHONE";
			int w = look_hint_width("R", tag);
			look_slot(x + 6, y + 139, w + 10, 15);
			look_hint(x + 11, y + 144, "R", tag);
		}
		return;
	}
	for (int i = 0; i < 3; ++i) receiver(i);
	if (CT.cursor < 0) return;
	const int chips[2] = { D.objs.radio[(CT.cursor + 1) % 3].id, D.objs.radio[(CT.cursor + 2) % 3].id };
	fork_panel_radio(x, y, chips, CT.frame - CT.moved, CT.go);
	if (!CT.go) reading(x, y);
}
