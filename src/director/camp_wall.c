/* The great display on the lab's wall and the room's light (camp.h). What
 * the display shows is painted flat (camp_paint.c) and laid on its glass
 * pixel by pixel, which climbs one row for each two across. The room is
 * lit by the hour and by that display, and what gives light of its own
 * keeps it (sci_lab.h). Only the picture's copy is written, the chat box's
 * text and frame left as they are. */
#include "camp_stage.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "camp.h"
#include "camp_places.h"
#include "camp_screens.h"
#include "camp_words.h"
#include "chat_box.h"
#include "director.h"
#include "director_echo.h"
#include "dream_land.h"
#include "emu.h"
#include "gfx.h"
#include "platform.h"

enum { SCREEN_W = SCI_LAB_GLASS_W, SCREEN_H = SCI_LAB_GLASS_H };

static uint32_t screen[SCREEN_H * SCREEN_W];   /* RGBA8888, gfx_draw_into's */

static void paint(void) {
	gfx_draw_into(screen, SCREEN_W, SCREEN_H, SCREEN_W * 4);
	camp_paint(screen);
	gfx_draw_into(NULL, 0, 0, 0);
}

/* ---- the room ---- */

/* The light by the hour, and over it the display's, calm and alarmed, or on
 * the Nest's floor the one who forms there: each colour in 256ths */
static const int16_t hours[4][3] = { { 256, 256, 256 }, { 262, 246, 222 }, { 214, 156, 128 }, { 84, 96, 148 } };
static const int16_t deep[3] = { 52, 60, 108 };
static const int16_t glow_calm[3] = { 74, 112, 104 }, glow_alarm[3] = { 176, 34, 10 }, glow_copy[3] = { 20, 120, 150 };
enum { GLOW_REACH = 120, COPY_REACH = 84 };
/* People stand out of the night a little, and calm light never colours them
 * whole, nor makes them brighter than they are: the display's on top of the
 * day's bleached every face beside it. */
enum { NIGHT = 3, NIGHT_PEOPLE = 316, THEIR_OWN = 150, AS_BRIGHT = 264 };
static uint32_t on_people(uint32_t by) {
	int m[3] = { (int)(by & 0x3FF), (int)(by >> 10 & 0x3FF), (int)(by >> 20) };
	int even = (m[0] * 77 + m[1] * 150 + m[2] * 29) >> 8, own = THEIR_OWN * (256 - camp.alarm) / 256, most = AS_BRIGHT + camp.alarm;
	for (int i = 0; i < 3; ++i) m[i] = (m[i] + (even - m[i]) * own / 256) * (camp.light == NIGHT ? NIGHT_PEOPLE : 256) >> 8;
	int is = m[0] > m[1] ? m[0] : m[1];
	if (m[2] > is) is = m[2];
	if (is > most) for (int i = 0; i < 3; ++i) m[i] = m[i] * most / is;
	return camp_light_of(m[0], m[1], m[2]);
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

/* The bay's panes, from the glass's corner. The city's windows in them go
 * out from the right on, toward the lab, a few of a block after the rest:
 * how lit the one at column u is */
enum { BAY_L = 104, BAY_R = 230, BAY_TOP = -114, BAY_FOOT = -10 };
static int window_lit(int u, int v) {
	int order = (BAY_R - u) * 200 / (BAY_R - BAY_L) + ((u * 37 + v * 101) & 31);
	return camp.city.now >= 256 || order < camp.city.now ? 34 : 256;
}

/* And as they do, what they have been too bright for comes out over them:
 * the first few at once, more and more of them, and a band of small ones
 * from one side to the other. How bright the sky is at (u, v), to 256, 0
 * where there is nothing. */
enum { OF_ALL = 4096, STARS = 96, IN_THE_BAND = 260, BAND_V = -98, BAND_WIDE = 17, FADES = 40 };
static inline int star_out(int u, int v) {
	unsigned h = ((unsigned)u * 0x9E3779B1u ^ (unsigned)v * 0x85EBCA6Bu) * 0x2C1B3C6Du;
	h ^= h >> 15;
	int n = (int)(h & (OF_ALL - 1));
	if (n >= STARS + IN_THE_BAND) return 0;   /* (most of the sky) */
	int since = camp.city.now - n * 200 / (STARS + IN_THE_BAND);
	if (since <= 0) return 0;
	int off = abs(v - BAND_V - (u - 166) * 2 / 5 - (camp_breath(u) - 128) / 40), most = STARS + (off < BAND_WIDE ? IN_THE_BAND * (BAND_WIDE - off) / BAND_WIDE : 0);
	if (n >= most) return 0;
	int bright = n < STARS ? 150 + (int)(h >> 12 & 105) : 50 + (int)(h >> 12 & 63);
	bright = bright * (since < FADES ? since : FADES) / FADES;
	return bright * (176 + camp_breath(camp.time / 2 + (int)(h >> 20)) * 80 / 256) / 256;
}

/* The night behind the glass, which nothing in the room lights, `k` of 256
 * of a star in it */
static uint32_t night_sky(uint32_t c, int k) {
	static const int16_t deep_blue[3] = { 84, 96, 148 }, starry[3] = { 236, 240, 255 };
	uint32_t out = 0;
	for (int i = 0; i < 3; ++i) {
		int is = (int)(c >> (8 * i) & 0xFF) * deep_blue[i] / 256;
		out |= (uint32_t)(is + (starry[i] - is) * k / 256) << (8 * i);
	}
	return out;
}

/* This frame's light: what is left of each colour by the hour, in 256ths,
 * and 256 times that what the display adds (or the one who forms), by how
 * far off it a pixel is, and the beam, by the column it goes over: a row
 * half a column on, so it leans as the room does. And how bright the lamp
 * in his corner is, which has a switch of its own: the lights put out are
 * none of its. */
static struct { int by[3], from_it[GLOW_REACH + 1][3], beam[EMU_W + EMU_H / 2][3], lamp; bool nest; } lights;

static int lamp_now(void) {
	int off = camp.cut.now - LIGHTS_OUT;
	return off <= 0 ? camp.lamp.now : camp.lamp.now * (256 - LIGHTS_OUT - off) / (256 - LIGHTS_OUT);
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
	else if (kind == SCI_LAB_BULB) { k = lights.lamp + (256 - lights.lamp) * lights.by[1] / 800; on = 256; }
	k = k * on >> 8;
	int r = (int)(c & 0xFF), g = (int)(c >> 8 & 0xFF), b = (int)(c >> 16 & 0xFF), low = r < g ? r : g;
	int most = g > b ? g : b;
	r += (most - r) * red / 256;
	g += (low - g) * red / 256;
	b += (low - b) * red / 256;
	return (uint32_t)(r * k >> 8) | (uint32_t)(g * k >> 8) << 8 | (uint32_t)(b * k >> 8) << 16;
}

static void lights_now(void) {
	static const int16_t none[3];
	bool nest = lights.nest = camp.place != AT_LAB;
	const int16_t *of = !nest ? hours[camp.light & 3] : camp.place == AT_NEST ? deep : none;
	int reach = nest ? COPY_REACH : GLOW_REACH, on = 256 - camp.cut.now, shines = camp.wall == WALL_NIGHT ? 0 : on;
	lights.lamp = nest ? 0 : lamp_now();
	for (int i = 0; i < 3; ++i) {
		lights.by[i] = nest ? of[i] : (of[i] + alarmed[i] * camp.alarm / 256) * (on + camp.cut.now * 2 / 5) / 256;
		int glow = of == none ? 0 : nest ? glow_copy[i] * camp_glow() / 256 : (glow_calm[i] + (glow_alarm[i] - glow_calm[i]) * camp.alarm / 256) * shines / 256;
		for (int far = 0; far <= GLOW_REACH; ++far) lights.from_it[far][i] = far < reach ? glow * ((reach - far) * 256 / reach) : 0;
	}
	enum { COLUMNS = EMU_W + EMU_H / 2, SPAN = COLUMNS + 2 * LEFT_OF_IT };
	int at = camp.time % BEAM_FRAMES * SPAN / BEAM_FRAMES - LEFT_OF_IT;
	for (int n = 0; n < COLUMNS; ++n) {
		int off = abs(n - at) & -CAMP_LIT_STEP, k = off < WIDE && !nest ? (WIDE - off) * 256 / WIDE : 0;
		for (int i = 0; i < 3; ++i) lights.beam[n][i] = beam_red[i] * (k * k / 256 * camp.alarm / 256);
	}
}

/* The lamp's light lies on the desk under it, (LAMP_U, LAMP_V) from the
 * glass's corner, and is soon at its end: how much of it there is a pixel
 * `a` along from there and `b` twice as far as it is up or down, to 256 */
enum { LAMP_U = -77, LAMP_V = 37, LAMP_REACH = 56 };
static const int16_t warm[3] = { 150, 104, 36 };
static int lamp_on(int a, int b) {
	int left = LAMP_REACH * LAMP_REACH - a * a - b * b, k = left * 256 / (LAMP_REACH * LAMP_REACH);
	return left <= 0 ? 0 : (k * k / 256 * lights.lamp / 256) & -CAMP_LIT_STEP;
}

static void light_row(uint32_t *row, int y) {
	int down = 2 * (y - camp.top - LAMP_V);
	bool lamp = lights.lamp && abs(down) < LAMP_REACH;
	for (int x = CAMP_LIT_W / 2; x < EMU_W; x += CAMP_LIT_W) {
		int far = lights.nest ? off_copy(x, y) : off_screen(x, y), l = lamp ? lamp_on(x - camp.left - LAMP_U, down) : 0;
		const int *a = lights.from_it[far < GLOW_REACH ? far & -CAMP_LIT_STEP : GLOW_REACH], *b = lights.beam[x + y / 2];
		*row++ = camp_light_of(lights.by[0] + ((a[0] + b[0] + l * warm[0]) >> 8), lights.by[1] + ((a[1] + b[1] + l * warm[1]) >> 8),
			lights.by[2] + ((a[2] + b[2] + l * warm[2]) >> 8));
	}
}

static uint32_t look(uint32_t c, uint32_t by, int x, int y, bool *here) {
	if (lights.nest) return camp_lit(c, by);
	if (!camp_of_map(c)) return camp_lit(c, on_people(by));
	int kind = sci_lab_light(camp_rgb555(c));
	if (kind == SCI_LAB_SKY && camp.light == NIGHT) return (c & 0xFF000000u) | night_sky(c, 0);
	*here = kind != SCI_LAB_UNLIT;
	return kind ? (c & 0xFF000000u) | own_light(c, kind, x - camp.left, y - camp.top) : camp_lit(c, by);
}

/* What has come out over the city, on the sky it was lit as: a star's place
 * asked of the bay's pixels alone, not of each the room's light falls on */
static void lay_stars(PictureInk *px, const PictureInk *v) {
	if (camp.light != NIGHT || camp.city.now <= 0) return;
	int from = camp.left + BAY_L < 0 ? 0 : camp.left + BAY_L, to = camp.left + BAY_R > EMU_W ? EMU_W : camp.left + BAY_R;
	for (int w = BAY_TOP; w < BAY_FOOT; ++w) {
		int y = camp.top + w;
		if (y < 0 || y >= EMU_H) continue;
		for (int x = from; x < to; ++x) {
			int k = star_out(x - camp.left, w);
			if (!k || chat_box_has(v[y * EMU_W + x], x, y)) continue;
			uint32_t c = picture_colour(v[y * EMU_W + x]);
			if (camp_of_map(c) && sci_lab_light(camp_rgb555(c)) == SCI_LAB_SKY) px[y * EMU_W + x] = picture_ink((c & 0xFF000000u) | night_sky(c, k));
		}
	}
}

static void lay_screen(PictureInk *px, const PictureInk *v) {
	/* (dark, it needs no power for what is on it) */
	uint32_t on = camp.wall == WALL_NIGHT ? 256 : (uint32_t)(256 - camp.cut.now);
	paint();
	for (int y = 0; y < SCREEN_H; ++y) {
		const uint32_t *row = camp_screen_row(screen, SCREEN_W, SCREEN_H, y);
		for (int x = 0; x < SCREEN_W; ++x) {
			int u = camp.left + x, w = camp.top + y - x / 2;
			if (u < 0 || u >= EMU_W || w < 0 || w >= EMU_H || !camp_of_map(v[w * EMU_W + u]) || chat_box_has(v[w * EMU_W + u], u, w)) continue;
			uint32_t c = row[x];
			PictureInk *p = &px[w * EMU_W + u];
			*p = picture_ink((picture_colour(*p) & 0xFF000000u) | (c >> 24) * on >> 8 | ((c >> 16 & 0xFF) * on >> 8) << 8 | ((c >> 8 & 0xFF) * on >> 8) << 16);
		}
	}
}

/* A row's pixels from `a` to before `b` taken from `dx` on in `from`, that
 * row or another, whose ends are drawn out */
static void moved(PictureInk *to, const PictureInk *from, int dx, int a, int b) {
	const PictureInk before = from[0], after = from[EMU_W - 1];
	int x = a, first = dx < 0 ? -dx : 0, end = dx > 0 ? EMU_W - dx : EMU_W;
	int own = a > first ? a : first, until = b < end ? b : end;
	if (until > own) memmove(to + own, from + own + dx, (size_t)(until - own) * sizeof *to);
	for (; x < b && x < first; ++x) to[x] = before;
	for (x = a > end ? a : end; x < b; ++x) to[x] = after;
}

/* The ground shakes, along both ways at paces of their own: all of the
 * picture but the chat box, which stands in no room. In place, from the
 * side it comes from. */
static void shaken(PictureInk *px, const PictureInk *v) {
	float by = (float)(camp.shake_by * camp.shake) / (float)camp.shake_len, t = (float)camp.time;
	int dx = (int)lroundf(by * sinf(t * 1.9f)), dy = (int)lroundf(by * .8f * sinf(t * 2.7f + 1));
	bool back = dy < 0 || (!dy && dx < 0);
	for (int j = 0; j < EMU_H; ++j) {
		int y = back ? EMU_H - 1 - j : j, w = y + dy;
		w = w < 0 ? 0 : w >= EMU_H ? EMU_H - 1 : w;
		PictureInk *to = px + y * EMU_W;
		const PictureInk *from = px + w * EMU_W, *a = v + y * EMU_W, *b = v + w * EMU_W;
		/* (from the box's first column to its last nothing moves, here and where it would come from) */
		int first = EMU_W, last = -1, l = 0, r = 0;
		bool here = chat_box_span(y, &l, &r);
		if (here) first = l, last = r;
		bool there = chat_box_span(w, &l, &r);
		if (there && l - dx < first) first = l - dx;
		if (there && r - dx > last) last = r - dx;
		if (chat_box_row(y) == here && chat_box_row(w) == there) {
			moved(to, from, dx, 0, first);
			if (last >= 0) moved(to, from, dx, last + 1, EMU_W);
			continue;
		}
		/* (its tab is a pixel here and there) */
		for (int n = 0; n < EMU_W; ++n) {
			int x = back ? EMU_W - 1 - n : n, u = x + dx;
			u = u < 0 ? 0 : u >= EMU_W ? EMU_W - 1 : u;
			if (!chat_box_has(a[x], x, y) && !chat_box_has(b[u], u, w)) to[x] = from[u];
		}
	}
}

static void shot(uint32_t *px) {
	int fired = camp.shot == SHOT_FIRES ? camp.shot_t : 0;
	if (camp.shot == SHOT_DREAMS) dream_land_picture(px);
	else if (camp.shot == SHOT_FALLS) camp_fall_picture(px, camp.shot_t, camp.shot_len);
	else camp_aim_picture(px, camp.aimed + fired, fired);
}

static void place(PictureInk *px, const PictureInk *v) {
	if (camp.room) { camp_bed_picture(px, v); return; }
	if (camp.place == AT_HOUSE) { camp_kitchen_picture(px, v); return; }
	if (camp.close && camp.place == AT_LAB) { camp_screen_picture(px, v); return; }
	lights_now();
	camp_light(px, v, light_row, look);
	if (camp.place != AT_LAB) return;
	lay_stars(px, v);
	lay_screen(px, v);
}

/* The place, and in the chat box whose face is not MegaMan's own */
static void picture(PictureInk *px, const PictureInk *v) {
	place(px, v);
	if (!camp_playing()) return;
	if (camp.voice == 'E') echo_face_ink(px, false, false);
	if (camp.voice == 'V') echo_face_light(px, camp.time);
}

void director_camp_picture(void) {
	/* (a frame played to catch up is not shown: glitch.c) */
	if (!director_camp_lights() || (P.skip_present && !P.blend)) return;
	const PictureInk *v = emu_video_inks();
	chat_box_find(v, camp.chat);
	if (camp.shot == SHOT_DREAMS || (camp.shot && !camp.room)) shot(emu_picture_blank());
	else picture(emu_picture_inks(), v);
	if (camp.shake > 0) shaken(emu_picture_inks(), v);
}
