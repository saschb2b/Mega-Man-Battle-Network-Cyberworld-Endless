#include "cinema.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "bn6_fields.h"
#include "bn6_forms.h"
#include "boss_actor.h"
#include "boss_stage.h"
#include "emu.h"
#include "fork_panel.h"
#include "gfx.h"
#include "minifont.h"
#include "pet_look.h"
#include "pixfont.h"
#include "platform.h"

#define NOTE_H     (PIXFONT_CAP + 6)
#define BAR_H      18   /* letterbox bars at full height */
#define BAR_FRAMES 12
#define EASE_IN    16   /* frames a card's parts take to slide in */
#define FADE_OUT   14
/* The way-on arrow's place, measured on the picture (kai5's Mystery Data,
 * session 77): BN6's camera shows its point at (CAM_X, CAM_Y) and
 * MegaMan's feet 7 below his own (87 where it keeps him in the middle),
 * his head 33 above them, 16 across; the arrow's heads ring a point 21
 * above his feet (the picture's (120, 66) then), and BN6's chat box on the
 * map has its top edge at y 99. */
#define CAM_X        120
#define CAM_Y        80
#define FEET_DY      7
#define ARROW_UP     21
#define MM_HALF_W    8
#define MM_HEIGHT    33
#define CHAT_TOP     99
#define ARROW_PUSH   24   /* the farthest it stands out to clear him */

enum { CARD_NONE, CARD_TITLE, CARD_AREA, CARD_GRAND, CARD_GUARDIAN };

static struct {
	bool off_map;
	int wipe;       /* last frames of the field as BN6 takes it into battle */
	bool faded;     /* BN6's own fade on the screen (bn6_screen_faded): nothing of ours over its flash */
	int input;
	bool b_latch;   /* a B held as a talk took the keys: kept from it until let go */
	bool b_prev, b_fresh;   /* B down the last frame; B pressed while the staging held MegaMan, held since */
	uint32_t walk;
	bool bars;
	int bar;                 /* 0 .. BAR_FRAMES */
	int white_t, white_in, white_hold, white_out;   /* a slow fade to white and back, its frame and its parts */
	int shake, shake_amp;
	int card, card_t, card_len;
	bool signal;
	char top[CINEMA_LINE], name[CINEMA_LINE], line1[CINEMA_LINE], line2[CINEMA_LINE];
	SDL_Color accent;
	int arrow_dir, arrow_t, arrow_len;   /* the way-on arrow: screen direction 0-7, frames shown, of */
	bool arrow_heal;                     /* it leads to the Recovery Mr. Prog: green, the map's Heal */
	bool arrow_quiet;                    /* it waits unseen (cinema_arrow_quiet) */
	int cam_x, cam_y;                    /* displayed world centre, in screen axes */
	int arrow_mx, arrow_my;              /* MegaMan's feet on the picture (megaman_feet) */
	bool arrow_box;                      /* a chat box open at the picture's foot */
	int arrow_push, arrow_vis;           /* pixels it stands farther out, clear of him; its opacity, 0-255 */
	char note[24];
	bool saved;
	int note_t, note_len;                /* a corner note: frames shown, of */
} C;

void cinema_reset(void) {
	boss_stage_frame(ARENA_OFF, 0);
	memset(&C, 0, sizeof C);
}

/* (a talk that opens on its own takes a B held to run as a press to
 * hurry it: a player running into a guardian's last-stop words saw none
 * of them; the B counts again once let go. A B pressed while the staging
 * held MegaMan is no run but a press to hurry what comes: a playtester's,
 * pressed under a guardian's title card and held, waited on his first
 * box, session 77) */
void cinema_input(int mode) {
	if ((mode == CINEMA_TALK || mode == CINEMA_LINES) && C.input != mode) C.b_latch = !C.b_fresh;
	if (mode == CINEMA_FREE) C.b_fresh = false;
	C.input = mode;
}
int cinema_input_mode(void) { return C.input; }
void cinema_walk(uint32_t keys) { C.walk = keys; }
void cinema_letterbox(bool on) { C.bars = on; }
void cinema_whiteout(int in, int hold, int out) { C.white_t = 0; C.white_in = in; C.white_hold = hold; C.white_out = out; }
void cinema_shake(int frames, int amplitude) { C.shake = frames; C.shake_amp = amplitude; }
bool cinema_busy(void) { return C.card != CARD_NONE; }
void cinema_arrow(int dir, int frames) { C.arrow_dir = dir & 7; C.arrow_t = 0; C.arrow_len = frames; }
void cinema_arrow_extend(int frames) { if (C.arrow_len && C.arrow_len - C.arrow_t < frames) C.arrow_len = C.arrow_t + frames; }
bool cinema_arrow_on(void) { return C.arrow_len > 0; }
int cinema_arrow_age(void) { return C.arrow_len ? C.arrow_t : 0; }
void cinema_arrow_turn(int dir) { C.arrow_dir = dir & 7; }
void cinema_arrow_heal(bool heal) { C.arrow_heal = heal; }
int cinema_arrow_dir(void) { return C.arrow_dir; }
void cinema_arrow_quiet(bool quiet) { C.arrow_quiet = quiet; }

void cinema_note(const char *text, int frames) {
	snprintf(C.note, sizeof C.note, "%s", text);
	C.note_t = 0;
	C.note_len = frames;
	C.saved = false;
}

void cinema_saved(int frames) {
	cinema_note("Run saved", frames);
	C.saved = true;
}

/* Off the map, or under BN6's fade: a jack-in's white, a warp's, a
 * jack-out's (a playtester saw the way-on arrow over the jack-in's white,
 * session 76). What shows on the map waits it out unseen. */
static bool unseen(void) { return C.off_map || C.faded; }

int cinema_note_height(void) { return C.note_len && !unseen() ? NOTE_H + 2 : 0; }

static int note_width(const char *text, bool saved) { return pixfont_width(text, 1) + 12 + (saved ? 11 : 0); }

int cinema_note_width(void) { return C.note_len && !unseen() ? 3 + note_width(C.note, C.saved) + 3 : 0; }

/* The arrow's way on the picture, a unit (0 right, then clockwise in
 * eighths; a diagonal along the isometric floor's, as a walkway runs) */
static void arrow_unit(float *ux, float *uy) {
	float ang = (float)C.arrow_dir * 3.14159265f / 4.0f;
	float x = cosf(ang), y = sinf(ang) * 0.5f, n = sqrtf(x * x + y * y);
	*ux = x / n;
	*uy = y / n;
}

/* The middle of its front head, `out` pixels on from its ring (bob and
 * push), the ring 32 across and 30 down about a point above MegaMan's feet */
static void arrow_middle(float ux, float uy, float out, float *cx, float *cy) {
	*cx = (float)C.arrow_mx + ux * (32 + out);
	*cy = (float)(C.arrow_my - ARROW_UP) + uy * (30 + out);
}

/* The box its two heads take on the picture (x0, y0, x1, y1), outlines
 * and all: each head from 4 behind its middle to 11 ahead, 7 to a side,
 * the back one 9 behind the front */
static void arrow_bounds(float ux, float uy, float out, float b[4]) {
	float cx, cy;
	arrow_middle(ux, uy, out, &cx, &cy);
	const float along[5] = { 11.2f, -4, -4, -13, -13 }, side[5] = { 0, 7, -7, 7, -7 };
	b[0] = b[1] = 1e9f;
	b[2] = b[3] = -1e9f;
	for (int k = 0; k < 5; ++k) {
		float x = cx + ux * along[k] - uy * side[k], y = cy + uy * along[k] + ux * side[k];
		b[0] = fminf(b[0], x); b[1] = fminf(b[1], y);
		b[2] = fmaxf(b[2], x); b[3] = fmaxf(b[3], y);
	}
}

static bool covers_megaman(const float b[4]) {
	return b[0] < (float)(C.arrow_mx + MM_HALF_W) && b[2] > (float)(C.arrow_mx - MM_HALF_W) &&
		b[1] < (float)(C.arrow_my + 1) && b[3] > (float)(C.arrow_my - MM_HEIGHT);
}

/* Read the displayed centre once per frame. The arrow and the arena
 * both need the floor BN6 drew, even while the next frame is running. */
static void megaman_feet(void) {
	uint32_t cam = emu_read32(BN6_TOOLKIT + BN6_TOOLKIT_CAMERA);
	int px = bn6_player_x(), py = bn6_player_y(), pz = bn6_player_z();
	int cx = px, cy = py, cz = pz;
	if (cam >= BN6_EWRAM && cam <= BN6_EWRAM_END - 80) {
		cx = (int32_t)emu_read32(cam + BN6_CAMERA_RENDER_X) >> 16;
		cy = (int32_t)emu_read32(cam + BN6_CAMERA_RENDER_Y) >> 16;
		cz = (int32_t)emu_read32(cam + BN6_CAMERA_RENDER_Z) >> 16;
	}
	C.cam_x = cx + cy;
	C.cam_y = (cy - cx) / 2 - cz;
	C.arrow_mx = px + py - C.cam_x + CAM_X;
	C.arrow_my = (py - px) / 2 - pz - C.cam_y + CAM_Y + FEET_DY;
}

SDL_Point cinema_point(int x, int y, int z) {
	int dx, dy;
	cinema_offset(&dx, &dy);
	return (SDL_Point){ P.core_x + CAM_X + dx + x + y - C.cam_x,
		P.core_y + CAM_Y + dy + FEET_DY + (y - x) / 2 - z - C.cam_y };
}

/* Where the arrow stands this frame and whether it shows: pushed out along
 * its way until clear of MegaMan at its bob's nearest (pointing down it
 * stood on his legs); unseen while it waits (a chat, a cutscene, a
 * guardian's staging) or where it would cross an open chat box at its
 * bob's farthest (it stood on the box's top edge, session 77). It fades
 * out over 4 frames and in over 8; off the map or under BN6's fade at once. */
static void arrow_settle(void) {
	float ux, uy, b[4];
	megaman_feet();
	C.arrow_box = emu_read8(BN6_CHATBOX) != 0;
	arrow_unit(&ux, &uy);
	int push = 0;
	while (push <= ARROW_PUSH && (arrow_bounds(ux, uy, (float)push - 3, b), covers_megaman(b))) ++push;
	bool blocked = push > ARROW_PUSH;
	C.arrow_push = blocked ? ARROW_PUSH : push;
	arrow_bounds(ux, uy, (float)C.arrow_push + 3, b);
	blocked |= C.arrow_box && b[3] >= CHAT_TOP;
	int to = C.arrow_len && !C.arrow_quiet && !blocked ? 255 : 0;
	if (unseen()) C.arrow_vis = 0;
	else if (to > C.arrow_vis) C.arrow_vis = C.arrow_vis + 32 > to ? to : C.arrow_vis + 32;
	else C.arrow_vis = C.arrow_vis - 64 < to ? to : C.arrow_vis - 64;
}

/* (each card's own number: the drawn card's texture is of one) */
static int card_serial;

static void card(int kind, const char *top, const char *name, const char *l1, const char *l2, SDL_Color accent, int frames) {
	C.card = kind;
	C.card_t = 0;
	++card_serial;
	C.card_len = frames;
	snprintf(C.top, sizeof C.top, "%s", top ? top : "");
	snprintf(C.name, sizeof C.name, "%s", name ? name : "");
	snprintf(C.line1, sizeof C.line1, "%s", l1 ? l1 : "");
	snprintf(C.line2, sizeof C.line2, "%s", l2 ? l2 : "");
	C.accent = accent;
}

void cinema_title(const char *top, const char *name, const char *epithet, SDL_Color accent, int frames, bool arena) {
	card(arena ? CARD_GUARDIAN : CARD_TITLE, top, name, epithet, NULL, accent, frames);
}

int cinema_title_left(void) { return C.card == CARD_GUARDIAN || C.card == CARD_GRAND ? C.card_len - C.card_t : 0; }

void cinema_card(const char *small, const char *big, const char *line1, const char *line2, SDL_Color accent, int frames, bool signal) {
	C.signal = signal;
	card(CARD_AREA, small, big, line1, line2, accent, frames);
}

void cinema_title_grand(const char *top, const char *name, const char *sub, const char *epithet, SDL_Color accent, int frames) {
	card(CARD_GRAND, top, name, epithet, sub, accent, frames);
}

void cinema_on_map(bool on_map) {
	/* BN6 still shows the field for two frames after leaving map
	 * mode. Keep the boss in place until the first streak. */
	if (!on_map && !C.off_map) {
		if (boss_actor_visible()) C.wipe = 3;
		else boss_stage_frame(ARENA_OFF, 0);
	}
	C.off_map = !on_map;
}

/* The card that shows, in the state's words (director_describe's; tests/
 * scenarios reads them): its kind, and its lines in one. Reads alone. */
void cinema_describe(FILE *f) {
	static const char *const kinds[] = { "none", "title", "area", "grand", "title" };
	if (C.card == CARD_NONE) return;
	fprintf(f, "card %s\ncardsays %s / %s / %s / %s / %s\n", kinds[C.card], C.top, C.name, C.line1, C.line2, "");
}

void cinema_card_yield(void) {
	if (C.card == CARD_AREA && C.card_len - C.card_t > FADE_OUT) C.card_t = C.card_len - FADE_OUT;
}

int cinema_card_age(void) { return C.card == CARD_AREA ? C.card_t : -1; }

uint32_t cinema_keys(uint32_t keys) {
	bool b = (keys & KEY_B) != 0;
	if (!b) C.b_fresh = false;
	else if (!C.b_prev && (C.input == CINEMA_HOLD || C.input == CINEMA_WALK)) C.b_fresh = true;
	C.b_prev = b;
	if (C.off_map) return keys;
	if (C.input == CINEMA_HOLD) return 0;
	if (C.input == CINEMA_TALK || C.input == CINEMA_LINES) {
		C.b_latch &= (keys & KEY_B) != 0;
		/* (the pad too, for a question's Yes and No and a column of options,
		 * the Net Square's: MegaMan is held while it runs, talk.c) */
		if (C.b_latch) return keys & KEY_A;
		if (C.input == CINEMA_LINES) return keys & (KEY_A | KEY_B);
		return keys & (KEY_A | KEY_B | KEY_LEFT | KEY_RIGHT | KEY_UP | KEY_DOWN);
	}
	if (C.input == CINEMA_WALK) return C.walk;
	return keys;
}

void cinema_update(void) {
	C.faded = bn6_screen_faded();
	if (C.wipe && !--C.wipe) boss_stage_frame(ARENA_OFF, 0);
	if (C.bars && C.bar < BAR_FRAMES) ++C.bar;
	if (!C.bars && C.bar > 0) --C.bar;
	if (C.white_in + C.white_hold + C.white_out > 0 && ++C.white_t >= C.white_in + C.white_hold + C.white_out)
		C.white_in = C.white_hold = C.white_out = 0;
	if (C.shake > 0) --C.shake;
	/* (a card waits out a shop, the PET or a battle, unseen; under a fade
	 * it runs on, hidden: the arrival's words wait for it, and a fade held
	 * would hold MegaMan with them) */
	if (C.card && !C.off_map && ++C.card_t >= C.card_len) C.card = CARD_NONE;
	if (C.arrow_len && ++C.arrow_t >= C.arrow_len) C.arrow_len = 0;
	arrow_settle();
	/* (and a note waits out a menu or a fade, unseen) */
	if (C.note_len && !unseen() && ++C.note_t >= C.note_len) C.note_len = 0;
}

void cinema_offset(int *dx, int *dy) {
	*dx = *dy = 0;
	if (C.shake <= 0) return;
	/* a hard jolt that settles */
	int a = C.shake_amp * C.shake / (C.shake + 8) + 1;
	*dx = (C.shake & 2) ? a : -a;
	*dy = (C.shake & 4) ? a / 2 : -a / 2;
}

/* 0..255: how far a part has come in, easing out, `delay` frames late. */
static int ease(int t, int delay) {
	int u = t - delay;
	if (u <= 0) return 0;
	if (u >= EASE_IN) return 255;
	int v = 255 - (EASE_IN - u) * (EASE_IN - u) * 255 / (EASE_IN * EASE_IN);
	return v;
}

/* The card's opacity: in over a few frames, out at its end. */
static int card_alpha(void) {
	int left = C.card_len - C.card_t;
	int a = C.card_t < 6 ? C.card_t * 255 / 6 : 255;
	if (left < FADE_OUT) a = a * left / FADE_OUT;
	return a;
}

static SDL_Color with_alpha(SDL_Color c, int a) { c.a = (Uint8)(c.a * a / 255); return c; }

/* A card's big name: twice the size where it fits the picture ("Robot
 * Control Comp" does not). */
static int name_scale(const char *s) { return text_width(s) * 2 <= CORE_W - 8 ? 2 : 1; }

static void draw_title(int x0, int y0) {
	int a = card_alpha();
	int open = ease(C.card_t, 0);
	/* a dark band opening from the middle, edged in the guardian's colour */
	int band = 64 * open / 255, mid = y0 + 78;
	fill_rect(x0, mid - band / 2, CORE_W, band, rgba(0, 0, 16, 190 * a / 255));
	int line = CORE_W * ease(C.card_t, 4) / 255;
	fill_rect(x0 + (CORE_W - line) / 2, mid - band / 2, line, 1, with_alpha(C.accent, a));
	fill_rect(x0 + (CORE_W - line) / 2, mid + band / 2 - 1, line, 1, with_alpha(C.accent, a));
	if (band < 60) return;
	/* the area it keeps, its name sliding in from the right, its epithet from the left */
	text_draw(x0 + CORE_W / 2, mid - 30, C.top, with_alpha(rgba(200, 200, 216, 255), a * ease(C.card_t, 6) / 255), TEXT_CENTER);
	int in = ease(C.card_t, 8);
	int nx = x0 + CORE_W / 2 + (255 - in) * 90 / 255;
	int sc = name_scale(C.name), ny = mid - 16 + (2 - sc) * TEXT_H / 2;
	text_draw_scaled(nx + 1, ny + 1, C.name, with_alpha(C.accent, a * in / 255), TEXT_CENTER, sc);
	text_draw_scaled(nx, ny, C.name, with_alpha(WHITE, a * in / 255), TEXT_CENTER, sc);
	int ep = ease(C.card_t, 16);
	int ex = x0 + CORE_W / 2 - (255 - ep) * 90 / 255;
	text_draw(ex, mid + 14, C.line1, with_alpha(C.accent, a * ep / 255), TEXT_CENTER);
}

/* The legend, the meeting and the epithet take turns above a giant.
 * That leaves the lower bar just his name, clear of his hands. */
static void giant_caption(int mid, int y, int a) {
	const char *const lines[] = { C.top, C.line2, C.line1 };
	int third = (C.card_len + 2) / 3, t = C.card_t % third;
	int ink = a * ease(t * 2, 0) / 255 * ease((third - t) * 2, 0) / 255;
	if (ink) text_draw(mid, y, lines[C.card_t / third], with_alpha(WHITE, ink), TEXT_CENTER);
}

/* Keep the pose clear. BN's type sits in the two letterbox bars. */
static void draw_guardian(int x0, int y0) {
	int mid = x0 + CORE_W / 2, a = card_alpha(), t = C.card_t;
	bool giant = boss_actor_giant();
	int rise = ease(t, 0), h = BAR_H + (giant ? 12 : 26) * rise / 255;
	int y = y0 + CORE_H - h, sc = name_scale(C.name);
	fill_rect(x0, y, CORE_W, h - BAR_H, with_alpha(BLACK, a));
	if (giant) giant_caption(mid, y0 + 2, a);
	else text_draw(mid, y0 + 2, C.top, with_alpha(WHITE, a), TEXT_CENTER);
	int ny = y + 2 + (2 - sc) * TEXT_H / 2;
	int ink = a * ease(t, 3) / 255;
	if (ink) {
		text_draw_scaled(mid + 1, ny + 2, C.name, with_alpha(C.accent, ink), TEXT_CENTER, sc);
		text_draw_scaled(mid, ny, C.name, with_alpha(WHITE, ink), TEXT_CENTER, sc);
	}
	if (giant) return;
	/* On a grand entrance, the line about this meeting gives way to
	 * the epithet. Neither takes a line of the picture from his pose. */
	int half = C.card_len / 2;
	bool first = C.line2[0] && t < half;
	int ep = first ? ease(half - t, 0) : C.line2[0] ? ease(t, half) : 255;
	int light = ep * a / 255 * ease(t, EASE_IN) / 255;
	SDL_Color pale = rgba(128 + C.accent.r / 2, 128 + C.accent.g / 2, 128 + C.accent.b / 2, light);
	if (light) text_draw(mid, y + 28, first ? C.line2 : C.line1, pale, TEXT_CENTER);
}

/* The name and its motto share a strip of the field. The act and the
 * last reading sit across its edges, with room either side for the
 * PET's paired stripes. An act without a reading has no empty slot. */
enum { CARD_H = 86, CARD_SHORT = 67, READING_AT = 19, CARD_STILL = READING_AT + EASE_IN, WAVE_W = 20 };

static int reading_width(void) {
	return text_width(C.line2) + (C.signal ? WAVE_W : 0);
}

/* A glint runs out from the act, then back in to the reading. */
static void card_trace(int mid, int y, int half, int a, int t, bool foot) {
	int reach = CORE_W / 2 - half;
	int w = reach * ease(t, foot ? 14 : 0) / 255;
	if (w <= 0) return;
	int start = foot ? CORE_W / 2 - w : half;
	SDL_Color hi = with_alpha(C.accent, a), lo = with_alpha(LOOK_EDGE_LO, a);
	for (int side = -1; side <= 1; side += 2) {
		int x = mid + (side < 0 ? -start - w : start);
		fill_rect(x, y, w, 1, hi);
		fill_rect(x, y + (foot ? -1 : 1), w, 1, lo);
		if (w <= 3 || w >= reach - 2) continue;
		int tip = mid + side * (foot ? start : start + w);
		fill_rect(tip - 2, y, 5, 1, with_alpha(WHITE, a));
		fill_rect(tip, y - 1, 1, 3, with_alpha(WHITE, a));
	}
}

static void card_edge(int mid, int y, int width, int a, int t, bool foot) {
	int half = width ? (width + 1) / 2 + 13 : 0;
	card_trace(mid, y, half, a, t, foot);
	if (!width) return;
	/* Batch both edges and the diagonal stripes. The tallest plate
	 * has seventeen inner rows and two pairs of seven-row stripes. */
	SDL_Rect face[17], rim[2 + 2 * 17 + 4 * 7];
	int bevel = foot ? 9 : 8, n = 0, m = 0;
	for (int r = -bevel; r <= bevel; ++r) {
		int w = half - abs(r);
		if (abs(r) == bevel) {
			rim[n++] = (SDL_Rect){ mid - w, y + r, 2 * w, 1 };
			continue;
		}
		face[m++] = (SDL_Rect){ mid - w + 1, y + r, 2 * w - 2, 1 };
		rim[n++] = (SDL_Rect){ mid - w, y + r, 1, 1 };
		rim[n++] = (SDL_Rect){ mid + w - 1, y + r, 1, 1 };
		if (half + 13 < CORE_W / 2 && abs(r) <= 3) {
			for (int k = 0; k < 2; ++k) {
				int d = half + 4 + r + 4 * k;
				rim[n++] = (SDL_Rect){ mid - d - 2, y + r, 2, 1 };
				rim[n++] = (SDL_Rect){ mid + d, y + r, 2, 1 };
			}
		}
	}
	fill_rects(face, m, with_alpha(LOOK_NAVY_LO, a));
	fill_rects(rim, n, with_alpha(C.accent, a));
}

static void area_parts(int mid, int y, int a, int t, bool cache) {
	int edge = C.line2[0] ? CARD_H - 10 : CARD_SHORT - 1;
	SDL_Color back = rgba(4, 17, 44, 196 * a / 255);
	if (cache) {
		/* Store straight alpha. Blending onto transparent black would
		 * darken the field again when the texture takes over. */
		SDL_Color c = lcd_canvas_colour(back);
		SDL_SetRenderDrawColor(P.renderer, c.r, c.g, c.b, c.a);
		SDL_RenderFillRect(P.renderer, &(SDL_Rect){ 0, 8, CORE_W, edge - 7 });
	} else fill_rect(mid - CORE_W / 2, y + 8, CORE_W, edge - 7, back);
	int header = look_title_width(C.top);
	bool small = header > CORE_W - 32;
	if (small) header = pixfont_width(C.top, 1);
	bool tight = header > CORE_W - 26;
	card_edge(mid, y + 8, tight ? minifont_width(C.top, 1) : header, a, t, false);
	SDL_Color ink = with_alpha(rgba(189, 247, 255, 255), a * ease(t, 0) / 255);
	if (tight) minifont_draw(mid - minifont_width(C.top, 1) / 2, y + 6, C.top, ink, 1);
	else if (small) pixfont_draw(mid, y + 4, C.top, ink, (SDL_Color){ 0 }, PIXFONT_CENTER, 1);
	else look_title(mid - header / 2, y + 5, C.top, ink);

	int in = ease(t, 3), ny = y + 19 - (255 - in) * 5 / 255;
	ink = with_alpha(WHITE, a * in / 255);
	/* A long name keeps its weight in the narrower PET letters. */
	if (name_scale(C.name) == 2) text_draw_scaled(mid, ny, C.name, ink, TEXT_CENTER, 2);
	else {
		pixfont_draw(mid, ny + 5, C.name, ink, with_alpha(LOOK_NAVY_LO, ink.a), PIXFONT_CENTER, 2);
		pixfont_draw(mid + 1, ny + 5, C.name, ink, (SDL_Color){ 0 }, PIXFONT_CENTER, 2);
	}
	int motto = a * ease(t, 10) / 255;
	SDL_Color light = C.line2[0] ? rgba(206, 239, 255, 255) : C.accent;
	look_text(mid, y + 49, C.line1, with_alpha(light, motto), rgba(0, 8, 24, motto), TEXT_CENTER);

	int read = a * ease(t, 14) / 255;
	card_edge(mid, y + edge, reading_width(), read, t, true);
	if (C.line2[0]) text_draw(mid + (C.signal ? WAVE_W / 2 : 0), y + edge - 7, C.line2,
		with_alpha(C.signal ? LOOK_GOLD : LOOK_TEXT, a * ease(t, READING_AT) / 255), TEXT_CENTER);
}

/* Keep the moving signal out of the texture. Blending the entire
 * card anew each frame used 5.6 ms of the 3DS's 16.7 ms. */
static struct { SDL_Texture *tex; int serial, lost; unsigned colour; } still;

static bool area_still(int x, int y) {
	if (!still.tex || still.serial != card_serial || still.lost != P.textures_lost || still.colour != lcd_canvas_gen()) {
		if (still.tex && still.lost == P.textures_lost) SDL_DestroyTexture(still.tex);
		still.tex = SDL_CreateTexture(P.renderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_TARGET, CORE_W, CARD_H);
		still.serial = card_serial;
		still.lost = P.textures_lost;
		still.colour = lcd_canvas_gen();
		SDL_Texture *was = SDL_GetRenderTarget(P.renderer);
		if (!still.tex || SDL_SetRenderTarget(P.renderer, still.tex)) {
			if (still.tex) SDL_DestroyTexture(still.tex);
			still.tex = NULL;
			return false;
		}
		SDL_SetRenderDrawBlendMode(P.renderer, SDL_BLENDMODE_NONE);
		SDL_SetRenderDrawColor(P.renderer, 0, 0, 0, 0);
		SDL_RenderClear(P.renderer);
		area_parts(CORE_W / 2, 0, 255, CARD_STILL, true);
		SDL_SetRenderTarget(P.renderer, was);
		SDL_SetTextureBlendMode(still.tex, SDL_BLENDMODE_BLEND);
	}
	SDL_SetTextureAlphaMod(still.tex, (Uint8)card_alpha());
	return SDL_RenderCopy(P.renderer, still.tex, NULL, &(SDL_Rect){ x, y, CORE_W, CARD_H }) == 0;
}

static void draw_area(int x0, int y0) {
	platform_detail_begin();
	int y = y0 + (CORE_H - (C.line2[0] ? CARD_H : CARD_SHORT)) / 2;
	int mid = x0 + CORE_W / 2, t = C.card_t, a = card_alpha();
	if (P.density || t < CARD_STILL || !area_still(x0, y)) area_parts(mid, y, a, t, false);
	if (C.signal && t > READING_AT) {
		/* A short swell as the trace arrives, then one per second. */
		int beat = (t - READING_AT) % 60;
		int amp = beat < 24 ? 8 - abs(12 - beat) / 4 : 5;
		fork_panel_wave(mid - reading_width() / 2 + 7, y + CARD_H - 10, t / 4, amp, a * ease(t, READING_AT) / 255);
	}
}

/* Whether the pixel (x, y) lies in the triangle */
static bool in_tri(int x, int y, const float t[6]) {
	float px = (float)x + 0.5f, py = (float)y + 0.5f;
	float d1 = (px - t[2]) * (t[1] - t[3]) - (t[0] - t[2]) * (py - t[3]);
	float d2 = (px - t[4]) * (t[3] - t[5]) - (t[2] - t[4]) * (py - t[5]);
	float d3 = (px - t[0]) * (t[5] - t[1]) - (t[4] - t[0]) * (py - t[1]);
	bool neg = d1 < 0 || d2 < 0 || d3 < 0, pos = d1 > 0 || d2 > 0 || d3 > 0;
	return !(neg && pos);
}

/* A filled triangle on the canvas: each row's run of its pixels one fill
 * (a fill a pixel, a few hundred calls a frame, cost the 3DS's frame the
 * arrow showed in) */
static void tri(float ax, float ay, float bx, float by, float cx, float cy, SDL_Color c) {
	const float t[6] = { ax, ay, bx, by, cx, cy };
	int x0 = (int)fminf(ax, fminf(bx, cx)), x1 = (int)fmaxf(ax, fmaxf(bx, cx)) + 1;
	int y0 = (int)fminf(ay, fminf(by, cy)), y1 = (int)fmaxf(ay, fmaxf(by, cy)) + 1;
	for (int y = y0; y <= y1; ++y) {
		int a = x0;
		while (a <= x1 && !in_tri(a, y, t)) ++a;
		int b = a;
		while (b <= x1 && in_tri(b, y, t)) ++b;
		if (b > a) fill_rect(a, y, b - a, 1, c);
	}
}

/* The way on: an arrow about MegaMan on the picture, pointing along the
 * route (0 right, then clockwise in eighths), bobbing that way; it fades
 * out at its end. Green while it leads to the heal: a playtester told it
 * led there first followed it, then heard the exit's way, and could not
 * tell which it showed (session 62). Where it stands and whether it
 * shows: arrow_settle. */
static void draw_arrow(int x0, int y0) {
	if (!C.arrow_len || unseen() || !C.arrow_vis) return;
	int left = C.arrow_len - C.arrow_t;
	int a = C.arrow_t < 8 ? C.arrow_t * 255 / 8 : left < 16 ? left * 255 / 16 : 255;
	a = a * C.arrow_vis / 255;
	float ux, uy, cx, cy;
	arrow_unit(&ux, &uy);
	float bob = 3.0f * sinf((float)C.arrow_t * 0.25f);
	arrow_middle(ux, uy, bob + (float)C.arrow_push, &cx, &cy);
	cx += (float)x0;
	cy += (float)y0;
	/* two slender heads, one behind the other (">>"), outlined */
	for (int head = 1; head >= 0; --head) {
		float hx = cx - ux * 9 * (float)head, hy = cy - uy * 9 * (float)head;
		int ha = head ? a * 3 / 5 : a;
		for (int pass = 0; pass < 2; ++pass) {
			float s = pass ? 1.0f : 1.4f, w = pass ? 5.0f : 7.0f;
			SDL_Color col = !pass ? rgba(0, 24, 64, (Uint8)(ha * 3 / 4))
				: C.arrow_heal ? rgba(90, 255, 120, (Uint8)ha) : rgba(120, 248, 255, (Uint8)ha);
			float tx = hx + ux * 8 * s, ty = hy + uy * 8 * s;
			float bx = hx - ux * 4, by = hy - uy * 4;
			tri(tx, ty, bx - uy * w, by + ux * w, bx + uy * w, by - ux * w, col);
		}
	}
}

/* The slim PET box, with the rim fading along with its face. */
void cinema_note_frame(int x, int y, int w, int a) {
	SDL_Color light = with_alpha(LOOK_EDGE_HI, a), shade = with_alpha(LOOK_EDGE_LO, a);
	fill_rect(x + 1, y + 1, w - 2, NOTE_H - 2, with_alpha(LOOK_NAVY_LO, a));
	fill_rect(x + 1, y, w - 2, 1, light);
	fill_rect(x, y + 1, 1, NOTE_H - 2, light);
	fill_rect(x + 1, y + NOTE_H - 1, w - 2, 1, shade);
	fill_rect(x + w - 1, y + 1, 1, NOTE_H - 2, shade);
}

/* A tucked PET tag opposite HP. The check settles once, then the
 * confirmation stays quiet even if it shares a frame with an arrival. */
void cinema_note_box(int x0, int y0, const char *text, int t, int len, bool saved) {
	int left = len - t;
	int a = t < 8 ? t * 255 / 8 : left < 16 ? left * 255 / 16 : 255;
	if (!a) return;
	platform_detail_begin();
	int w = note_width(text, saved);
	int x = x0 + CORE_W - w - 3, y = y0 + 3;
	cinema_note_frame(x, y, w, a);
	if (saved) {
		int in = ease(t, 2);
		pixfont_draw(x + 5, y + 3 - (255 - in) * 2 / 255, PIXFONT_CHECK,
			rgba(173, 255, 189, a * in / 255), (SDL_Color){ 0 }, PIXFONT_LEFT, 1);
	}
	pixfont_draw(x + w - 6, y + 3, text, with_alpha(LOOK_TEXT, a), (SDL_Color){ 0 }, PIXFONT_RIGHT, 1);
}

static void draw_note(int x0, int y0) {
	if (!C.note_len || unseen()) return;
	if (C.bars) {
		int a = ease(C.note_t, 9) * ease(C.note_len - C.note_t, 0) / 255;
		if (!C.card && C.bar == BAR_FRAMES && a)
			text_draw(x0 + CORE_W / 2, y0 + CORE_H - BAR_H + 2, C.note, rgba(200, 236, 255, a), TEXT_CENTER);
		return;
	}
	cinema_note_box(x0, y0, C.note, C.note_t, C.note_len, C.saved);
}

/* The slow white: up over its `in`, held, down over its `out` */
static void draw_white(int x0, int y0) {
	int in = C.white_in, hold = C.white_hold, out = C.white_out, t = C.white_t;
	if (in + hold + out <= 0) return;
	int a = t < in ? 255 * t / (in ? in : 1) : t < in + hold ? 255 : 255 * (in + hold + out - t) / (out ? out : 1);
	fill_rect(x0, y0, CORE_W, CORE_H, rgba(255, 255, 255, a < 0 ? 0 : a > 255 ? 255 : a));
}

void cinema_draw(void) {
	int x0 = P.core_x, y0 = P.core_y;
	/* (the bars stage the map: a battle that began under them, issue #24,
	 * or a menu, is drawn whole) */
	int bar = C.off_map ? 0 : BAR_H * C.bar / BAR_FRAMES;
	/* Keep the HP corner under the top bar while a giant towers over
	 * the chat. Gregar's tail would sweep across the digits. */
	int top = boss_actor_giant() ? BAR_H : bar;
	if (top) fill_rect(x0, y0, CORE_W, top, BLACK);
	if (bar) fill_rect(x0, y0 + CORE_H - bar, CORE_W, bar, BLACK);
	/* A giant reaches beyond the bars until they carry his name. */
	if (C.wipe || !unseen()) boss_stage_draw(CHAT_TOP, C.card == CARD_GRAND ? bar * ease(C.card_t, 0) / 255 : 0);
	draw_arrow(x0, y0);
	if (C.card != CARD_GUARDIAN && C.card != CARD_GRAND) draw_note(x0, y0);
	if ((C.card == CARD_GUARDIAN || C.card == CARD_GRAND) && !unseen()) draw_guardian(x0, y0);
	if (C.card == CARD_TITLE && !unseen()) draw_title(x0, y0);
	if (C.card == CARD_AREA && !unseen()) draw_area(x0, y0);
	draw_white(x0, y0);
}
