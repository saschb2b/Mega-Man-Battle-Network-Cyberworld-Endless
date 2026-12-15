/* Read the packet at the top and trace its path to the foe below.
 * Gold turns into the span, the other two lines keep flowing. */
#include "crosstalk_state.h"

#include "data.h"
#include "director.h"
#include "director_state.h"
#include "gfx.h"
#include "pet_look.h"
#include "platform.h"
#include "second_art.h"

#define DARK rgba(9, 40, 67, 255)
#define AQUA rgba(78, 249, 246, 255)
#define PINK rgba(255, 143, 225, 255)

static void label(int mid, int y, const char *s, SDL_Color ink) {
	look_caps(mid - look_caps_width(s) / 2, y, s, ink, DARK);
}

static SDL_Color line_color(int i) {
	if (CT.cursor == i) return LOOK_GOLD;
	return i == (CT.cursor + 1) % 3 ? AQUA : PINK;
}

static void receiver(int i) {
	int mid = P.core_x + 44 + 76 * i;
	bool cut = i == CT.cursor;
	SDL_Color c = line_color(i);
	const char *tag = !i ? "DEVICE" : i == 1 ? "ROUTER" : CT.paired ? "PHONE" : "TOWER";
	look_box(mid - 36, P.core_y + 19, 72, 50, cut ? DARK : LOOK_NAVY);
	label(mid, P.core_y + 24, tag, c);
	if (cut) {
		look_corners(mid - 36, P.core_y + 19, 72, 50);
		look_cursor(mid - 32, P.core_y + 22);
	}
	int code = D.objs.radio[i].code;
	char letter[2] = { code == 26 ? '*' : (char)('A' + code), 0 };
	ChipInfo ci;
	chip_info(D.objs.radio[i].id, &ci);
	look_slot(mid - 19, P.core_y + 33, 18, 18);
	second_chip_icon(D.objs.radio[i].id, mid - 18, P.core_y + 34);
	look_title(mid + 8, P.core_y + 36, letter, LOOK_GOLD);
	text_draw(mid, P.core_y + 52, ci.name, cut && CT.go ? LOOK_DIM : LOOK_TEXT, TEXT_CENTER);
}

static int track(int from, int to, int t) {
	int w = t < 3 ? 0 : t > 21 ? 18 : t - 3;
	return from + (to - from) * w / 18;
}

static void wire(int i) {
	int a = P.core_x + 44 + i * 76, b = P.core_x + 44 + radio_foe(i) * 76;
	SDL_Color c = line_color(i);
	for (int t = 0; t < 24; ++t) {
		int x = track(a, b, t), next = track(a, b, t + 1);
		int left = x < next ? x : next, w = (x > next ? x : next) - left;
		fill_rect(left - 2, P.core_y + 68 + t, w + 5, 4, DARK);
		fill_rect(left - 1, P.core_y + 69 + t, w + 3, 2, c);
	}
	int t = CT.frame / 2 % 24;
	if (i == CT.cursor) {
		int x = track(a, b, 12);
		fill_rect(x - 14, P.core_y + 75, 29, 13, LOOK_GOLD);
		fill_rect(x - 13, P.core_y + 76, 27, 11, DARK);
		label(x, P.core_y + 78, "CUT", LOOK_GOLD);
	} else {
		fill_rect(track(a, b, t) - 2, P.core_y + 68 + t, 5, 4, LOOK_TEXT);
	}
}

static void target(int i) {
	int mid = P.core_x + 44 + 76 * radio_foe(i);
	bool cut = i == CT.cursor;
	look_box(mid - 36, P.core_y + 94, 72, 30, DARK);
	label(mid, P.core_y + 99, cut ? "BRIDGE" : "FIGHT", line_color(i));
	text_draw(mid, P.core_y + 107, CT.names[radio_foe(i)], cut ? LOOK_DIM : LOOK_TEXT, TEXT_CENTER);
}

static void phone(void) {
	look_band_hint(P.core_x, P.core_y, 240, "B", "BACK");
	look_box(P.core_x + 9, P.core_y + 21, 222, 129, DARK);
	if (CT.error) {
		text_draw(P.core_x + 120, P.core_y + 63, "No local link", LOOK_GOLD, TEXT_CENTER);
		text_draw(P.core_x + 120, P.core_y + 83, "Use the tower instead.", LOOK_TEXT, TEXT_CENTER);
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
	if (!CT.up) return;
	look_screen(P.core_x, P.core_y, 240, 160, "CROSSTALK");
	if (CT.pairing) { phone(); return; }
	look_band_hint(P.core_x, P.core_y, 240, "R", CT.paired ? "UNLINK" : "PHONE");
	for (int i = 0; i < 3; ++i)
		fill_rect(P.core_x + 108 + 5 * i, P.core_y + 9 - i * 3, 4, 3 + i * 3, i <= CT.shift ? LOOK_GOLD : LOOK_GREEN_LO);
	fill_rect(P.core_x + 9, P.core_y + 63, 222, 40, DARK);
	for (int i = 0; i < 3; ++i) receiver(i);
	for (int k = 1; k <= 3; ++k) wire((CT.cursor + k) % 3);
	for (int i = 0; i < 3; ++i) target(i);
	look_panel(P.core_x + 9, P.core_y + 126, 222, 27);
	text_draw(P.core_x + 120, P.core_y + 127, "A  Give up one chip to cross", LOOK_GOLD, TEXT_CENTER);
	text_draw(P.core_x + 120, P.core_y + 140, "Win the other two chips!", LOOK_TEXT, TEXT_CENTER);
	if (CT.ping) fill_rect(P.core_x + 156 + (64 - CT.ping), P.core_y + 32, 5, 2, LOOK_TEXT);
}
