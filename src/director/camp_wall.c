/* The great display on the lab's wall and the room's light (camp.h). What
 * the display shows is painted flat (camp_paint.c) and laid on its glass
 * pixel by pixel, which climbs one row for each two across. The room is
 * lit by the hour and by that display, and what gives light of its own
 * keeps it (sci_lab.h). Only the picture's copy is written, the chat box's
 * text and frame left as they are. */
#include "camp_stage.h"

#include <math.h>
#include <stdlib.h>

#include "camp_words.h"
#include "director.h"
#include "director_echo.h"
#include "emu.h"
#include "gfx.h"

enum { SCREEN_W = SCI_LAB_GLASS_W, SCREEN_H = SCI_LAB_GLASS_H };
/* BN6's chat box in the core's own picture: its outline and the band in
 * it, and the column its height is read at as it opens (100 to 155 when it
 * has), its tab standing BOX_TAB rows over its right end */
enum { BOX_LINE = 0x00C66B08, BOX_BAND = 0x00F7BD4A, BOX_COLUMN = 60, BOX_LEFT = 2, BOX_TOP = 96, BOX_TAB = 4 };

static uint32_t screen[SCREEN_H * SCREEN_W];   /* RGBA8888, gfx_draw_into's */

static void paint(void) {
	gfx_draw_into(screen, SCREEN_W, SCREEN_H, SCREEN_W * 4);
	camp_paint(screen);
	gfx_draw_into(NULL, 0, 0, 0);
}

/* ---- the room ---- */

/* A picture's pixel names its layer in its top byte (emu_picture.c's
 * tinted): the room is BG1. A chat box's are named as the sprites are, the
 * people it stands before too, so its place is read off its own outline */
bool camp_of_map(uint32_t c) {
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
bool camp_of_box(uint32_t c, int x, int y) {
	if (y > box_to || y < box_from - BOX_TAB || x < BOX_LEFT || x >= EMU_W - BOX_LEFT) return false;
	if (y >= box_from) return !camp_of_map(c) || c >> 24 == 0;
	c &= 0xFFFFFF;
	return x > EMU_W / 2 && (c == BOX_LINE || c == BOX_BAND);
}

/* The light by the hour, and over it the display's, calm and alarmed, or on
 * the Nest's floor the one who forms there: each colour in 256ths */
static const int16_t hours[4][3] = { { 256, 256, 256 }, { 262, 246, 222 }, { 214, 156, 128 }, { 84, 96, 148 } };
static const int16_t deep[3] = { 52, 60, 108 };
static const int16_t glow_calm[3] = { 74, 112, 104 }, glow_alarm[3] = { 176, 34, 10 }, glow_copy[3] = { 20, 120, 150 };
enum { GLOW_REACH = 120, COPY_REACH = 84 };
/* People stand out of the night a little, and calm light never colours them
 * whole: a face under the display is pale, not white */
enum { NIGHT = 3, NIGHT_PEOPLE = 316, THEIR_OWN = 150 };
static void on_people(int m[3]) {
	int even = (m[0] * 77 + m[1] * 150 + m[2] * 29) >> 8, own = THEIR_OWN * (256 - camp.alarm) / 256;
	for (int i = 0; i < 3; ++i) m[i] = (m[i] + (even - m[i]) * own / 256) * (camp.light == NIGHT ? NIGHT_PEOPLE : 256) >> 8;
}
/* An alarm takes the whole room's colour some way, and its lamp turns: a
 * red beam goes over it from the left, one every BEAM_FRAMES, WIDE pixels to
 * each side. The power gone, two fifths of the hour's light are left. */
static const int16_t alarmed[3] = { 34, -14, -40 }, beam_red[3] = { 190, 22, 0 };
enum { BEAM_FRAMES = 112, WIDE = 72, LEFT_OF_IT = 88 };

/* How far a pixel is off what lights it: the display, its slant
 * taken out, or his feet, the floor's squares twice as wide as tall */
static int off_screen(int x, int y) {
	int a = x - camp.left, b = y - camp.top + a / 2;
	return (a < 0 ? -a : a >= SCREEN_W ? a - SCREEN_W + 1 : 0) + (b < 0 ? -2 * b : b >= SCREEN_H ? b - SCREEN_H + 1 : 0);
}
static int off_copy(int x, int y) { return abs(x - CAMP_COPY_X) + 2 * abs(y - CAMP_COPY_Y); }

/* His light on the Nest's floor, as he forms and after */
static int camp_glow(void) { return !camp.copy_len ? 0 : camp_ease(camp.copy_t, camp.copy_len) * (200 + camp_breath(camp.copy_t) / 5) / 256; }

/* The city's windows go out from the right on, toward the lab, a few of a
 * block after the rest: how lit the one at column u is */
static int window_lit(int u, int v) {
	enum { FIRST = 104, LAST = 230 };
	int order = (LAST - u) * 200 / (LAST - FIRST) + ((u * 37 + v * 101) & 31);
	return camp.city.now >= 256 || order < camp.city.now ? 34 : 256;
}

/* What gives light of its own, (u, v) from the glass's corner: the
 * console's lamps come and go, the stars flicker, his screen scrolls, and
 * the globe turns red with the alarm. All but the stars live on the power. */
static uint32_t own_light(uint32_t c, int kind, int u, int v) {
	int k = 256, red = 0, on = 256 - camp.cut.now * 7 / 8;
	if (kind == SCI_LAB_LAMP) k = 150 + camp_breath(camp.time + (u >> 2) * 29 + (v >> 2) * 53) * 106 / 256;
	else if (kind == SCI_LAB_STAR) { k = 110 + camp_breath(camp.time / 2 + u * 37 + v * 101) * 146 / 256; on = 256; }
	else if (kind == SCI_LAB_GLOBE) { k = 216 + camp_breath(camp.time) * 40 / 256; red = camp.alarm; }
	else if (kind == SCI_LAB_TOWN) { k = window_lit(u, v); on = 256; }
	else if (kind == SCI_LAB_TEXT) k = (v + camp.time / 9) % 5 < 3 ? 256 : 120;
	k = k * on >> 8;
	int r = (int)(c & 0xFF), g = (int)(c >> 8 & 0xFF), b = (int)(c >> 16 & 0xFF), low = r < g ? r : g;
	int most = g > b ? g : b;
	r += (most - r) * red / 256;
	g += (low - g) * red / 256;
	b += (low - b) * red / 256;
	return (uint32_t)(r * k >> 8) | (uint32_t)(g * k >> 8) << 8 | (uint32_t)(b * k >> 8) << 16;
}

/* The beam's strength at each of the columns it goes over (a row half a
 * column on, so it leans as the room does) */
static void beam_at(int16_t beam[EMU_W + EMU_H / 2]) {
	enum { SPAN = EMU_W + EMU_H / 2 + 2 * LEFT_OF_IT };
	int at = camp.time % BEAM_FRAMES * SPAN / BEAM_FRAMES - LEFT_OF_IT;
	for (int n = 0; n < EMU_W + EMU_H / 2; ++n) {
		int off = abs(n - at), k = off < WIDE ? (WIDE - off) * 256 / WIDE : 0;
		beam[n] = (int16_t)(k * k / 256 * camp.alarm / 256);
	}
}

static void light(uint32_t *px, const uint32_t *v) {
	static const int16_t none[3];
	static int16_t beam[EMU_W + EMU_H / 2];
	bool nest = camp.place != AT_LAB;
	const int16_t *of = !nest ? hours[camp.light & 3] : camp.place == AT_NEST ? deep : none;
	int glow[3], by[3], reach = nest ? COPY_REACH : GLOW_REACH, on = 256 - camp.cut.now;
	for (int i = 0; i < 3; ++i) {
		by[i] = nest ? of[i] : (of[i] + alarmed[i] * camp.alarm / 256) * (on + camp.cut.now * 2 / 5) / 256;
		glow[i] = of == none ? 0 : nest ? glow_copy[i] * camp_glow() / 256 : (glow_calm[i] + (glow_alarm[i] - glow_calm[i]) * camp.alarm / 256) * on / 256;
	}
	if (!nest) beam_at(beam);
	for (int y = 0; y < EMU_H; ++y) for (int x = 0; x < EMU_W; ++x) {
		uint32_t c = v[y * EMU_W + x];
		if (camp_of_box(c, x, y)) continue;
		int kind = nest || !camp_of_map(c) ? SCI_LAB_UNLIT : sci_lab_light(camp_rgb555(c));
		if (kind) {
			px[y * EMU_W + x] = (px[y * EMU_W + x] & 0xFF000000u) | own_light(c, kind, x - camp.left, y - camp.top);
			continue;
		}
		int far = nest ? off_copy(x, y) : off_screen(x, y), k = far < reach ? (reach - far) * 256 / reach : 0;
		int lit = nest ? 0 : beam[x + y / 2], m[3];
		for (int i = 0; i < 3; ++i) m[i] = by[i] + (glow[i] * k + beam_red[i] * lit) / 256;
		if (!nest && !camp_of_map(c)) on_people(m);
		uint32_t out = px[y * EMU_W + x] & 0xFF000000u;
		for (int i = 0; i < 3; ++i) {
			int s = (int)(c >> (8 * i) & 0xFF) * m[i] >> 8;
			out |= (uint32_t)(s > 255 ? 255 : s) << (8 * i);
		}
		px[y * EMU_W + x] = out;
	}
}

static void lay_screen(uint32_t *px, const uint32_t *v) {
	uint32_t on = (uint32_t)(256 - camp.cut.now);
	paint();
	for (int x = 0; x < SCREEN_W; ++x) for (int y = 0; y < SCREEN_H; ++y) {
		int u = camp.left + x, w = camp.top + y - x / 2;
		if (u < 0 || u >= EMU_W || w < 0 || w >= EMU_H || !camp_of_map(v[w * EMU_W + u]) || camp_of_box(v[w * EMU_W + u], u, w)) continue;
		uint32_t c = camp_screen_pixel(screen, SCREEN_W, SCREEN_H, x, y), *p = &px[w * EMU_W + u];
		*p = (*p & 0xFF000000u) | (c >> 24) * on >> 8 | ((c >> 16 & 0xFF) * on >> 8) << 8 | ((c >> 8 & 0xFF) * on >> 8) << 16;
	}
}

/* The ground shakes, along both ways at paces of their own: all of the
 * picture but the chat box, which stands in no room. In place, from the
 * side it comes from. */
static void shaken(uint32_t *px, const uint32_t *v) {
	float by = (float)(camp.shake_by * camp.shake) / (float)camp.shake_len, t = (float)camp.time;
	int dx = (int)lroundf(by * sinf(t * 1.9f)), dy = (int)lroundf(by * .8f * sinf(t * 2.7f + 1));
	int step = dy < 0 || (!dy && dx < 0) ? -1 : 1;
	for (int n = 0, i = step > 0 ? 0 : EMU_W * EMU_H - 1; n < EMU_W * EMU_H; ++n, i += step) {
		int x = i % EMU_W, y = i / EMU_W, u = x + dx, w = y + dy;
		u = u < 0 ? 0 : u >= EMU_W ? EMU_W - 1 : u;
		w = w < 0 ? 0 : w >= EMU_H ? EMU_H - 1 : w;
		if (!camp_of_box(v[i], x, y) && !camp_of_box(v[w * EMU_W + u], u, w)) px[i] = px[w * EMU_W + u];
	}
}

static void picture(uint32_t *px, const uint32_t *v) {
	if (camp.room) { camp_bed_picture(px, v); return; }
	if (camp.shot == SHOT_FALLS) { camp_fall_picture(px, camp.shot_t, camp.shot_len); return; }
	if (camp.shot) { camp_aim_picture(px, camp.aimed + (camp.shot == SHOT_FIRES ? camp.shot_t : 0), camp.shot == SHOT_FIRES ? camp.shot_t : 0); return; }
	if (camp.close && camp.place == AT_LAB) { camp_screen_picture(px, v); return; }
	light(px, v);
	if (camp.place == AT_LAB) lay_screen(px, v);
	if (camp.chat && camp.line == SAY_HEAR_ME) echo_face_ink(px, false, false);
}

void director_camp_picture(uint32_t *px, const uint32_t *v) {
	if (!camp.room && !camp.here) return;
	find_box(v);
	picture(px, v);
	if (camp.shake > 0) shaken(px, v);
}
