/* The wall's screen in the war room and the room's light (camp.h). The
 * screen is painted flat (camp_paint.c) and laid on BN6's own display
 * pixel by pixel, which climbs one row for each two across; the room is
 * lit by the hour and by that screen. Only the picture's copy is written,
 * the chat box's text and frame left as they are. */
#include "camp_stage.h"

#include <stdlib.h>

#include "camp_words.h"
#include "director.h"
#include "director_echo.h"
#include "emu.h"
#include "gfx.h"

enum { SCREEN_W = CAMP_SCREEN_W, SCREEN_H = CAMP_SCREEN_H };
/* BN6's chat box in the core's own picture: its outline and the band in
 * it, and the column its height is read at as it opens (100 to 155 when it
 * has), its tab standing BOX_TAB rows over its right end */
enum { BOX_LINE = 0x00C66B08, BOX_BAND = 0x00F7BD4A, BOX_COLUMN = 60, BOX_LEFT = 2, BOX_TOP = 96, BOX_TAB = 4 };

static uint32_t screen[SCREEN_H * SCREEN_W];   /* RGBA8888, gfx_draw_into's */

static void paint(void) {
	gfx_draw_into(screen, SCREEN_W, SCREEN_H, SCREEN_W * 4);
	camp_paint(0, 0);
	gfx_draw_into(NULL, 0, 0, 0);
}

/* ---- the room ---- */

/* A picture's pixel names its layer in its top byte (emu_picture.c's
 * tinted): the room is BG1. A chat box's are named as the sprites are, the
 * people it stands before too, so its place is read off its own outline */
static bool of_room(uint32_t c) {
#ifdef CW_GPSP
	(void)c;
	return true;
#else
	return (c >> 24 & 0x38) == 0x18;
#endif
}

static int box_from, box_to;   /* the box's first row and its last, none where they cross */
static void find_box(const uint32_t *v) {
	box_from = EMU_H;
	box_to = -1;
	for (int y = BOX_TOP; camp.chat && y < EMU_H; ++y) {
		if ((v[y * EMU_W + BOX_COLUMN] & 0xFFFFFF) != BOX_LINE) continue;
		if (box_from == EMU_H) box_from = y;
		box_to = y;
	}
}
static bool of_box(uint32_t c, int x, int y) {
	if (y > box_to || y < box_from - BOX_TAB || x < BOX_LEFT || x >= EMU_W - BOX_LEFT) return false;
	if (y >= box_from) return !of_room(c) || c >> 24 == 0;
	c &= 0xFFFFFF;
	return x > EMU_W / 2 && (c == BOX_LINE || c == BOX_BAND);
}

/* The light by the hour, and over it the screen's, calm and alarmed, or on
 * the Nest's floor the one who forms there: each colour in 256ths */
static const int16_t hours[4][3] = { { 256, 256, 256 }, { 262, 246, 222 }, { 214, 156, 128 }, { 84, 96, 148 } };
static const int16_t deep[3] = { 52, 60, 108 };
static const int16_t glow_calm[3] = { 74, 112, 104 }, glow_alarm[3] = { 176, 34, 10 }, glow_copy[3] = { 20, 120, 150 };
enum { GLOW_REACH = 120, COPY_REACH = 84 };

/* How far a pixel is off what lights it: the wall's screen, its slant
 * taken out, or his feet, the floor's squares twice as wide as tall */
static int off_screen(int x, int y) {
	int a = x - camp.left, b = y - camp.top + a / 2;
	return (a < 0 ? -a : a >= SCREEN_W ? a - SCREEN_W + 1 : 0) + (b < 0 ? -2 * b : b >= SCREEN_H ? b - SCREEN_H + 1 : 0);
}
static int off_copy(int x, int y) { return abs(x - CAMP_COPY_X) + 2 * abs(y - CAMP_COPY_Y); }

/* His light on the Nest's floor, as he forms and after */
static int camp_glow(void) { return !camp.copy_len ? 0 : camp_ease(camp.copy_t, camp.copy_len) * (200 + camp_breath(camp.copy_t) / 5) / 256; }

static void light(uint32_t *px, const uint32_t *v) {
	static const int16_t none[3];
	bool nest = camp.below, lit = nest || camp.room == CAMP_WAR_ROOM;
	const int16_t *by = !nest ? hours[camp.light & 3] : camp.room == CAMP_NEST ? deep : none;
	int glow[3], reach = nest ? COPY_REACH : GLOW_REACH;
	for (int i = 0; i < 3; ++i)
		glow[i] = !lit || by == none ? 0 : nest ? glow_copy[i] * camp_glow() / 256 : glow_calm[i] + (glow_alarm[i] - glow_calm[i]) * camp.alarm / 256;
	for (int y = 0; y < EMU_H; ++y) for (int x = 0; x < EMU_W; ++x) {
		uint32_t c = v[y * EMU_W + x];
		if (of_box(c, x, y)) continue;
		int far = nest ? off_copy(x, y) : off_screen(x, y), k = far < reach ? (reach - far) * 256 / reach : 0;
		uint32_t out = px[y * EMU_W + x] & 0xFF000000u;
		for (int i = 0; i < 3; ++i) {
			int s = (int)(c >> (8 * i) & 0xFF) * (by[i] + glow[i] * k / 256) >> 8;
			out |= (uint32_t)(s > 255 ? 255 : s) << (8 * i);
		}
		px[y * EMU_W + x] = out;
	}
}

static void lay_screen(uint32_t *px, const uint32_t *v) {
	paint();
	for (int x = 0; x < SCREEN_W; ++x) for (int y = 0; y < SCREEN_H; ++y) {
		int u = camp.left + x, w = camp.top + y - x / 2;
		if (u < 0 || u >= EMU_W || w < 0 || w >= EMU_H || !of_room(v[w * EMU_W + u]) || of_box(v[w * EMU_W + u], u, w)) continue;
		uint32_t c = screen[y * SCREEN_W + x], *p = &px[w * EMU_W + u];
		*p = (*p & 0xFF000000u) | c >> 24 | (c >> 16 & 0xFF) << 8 | (c >> 8 & 0xFF) << 16;
	}
}

void director_camp_picture(uint32_t *px, const uint32_t *v) {
	if (!camp.here) return;
	find_box(v);
	light(px, v);
	if (camp.room == CAMP_WAR_ROOM && !camp.below) lay_screen(px, v);
	if (camp.chat && camp.line == SAY_HEAR_ME) echo_face_ink(px, false, false);
}
