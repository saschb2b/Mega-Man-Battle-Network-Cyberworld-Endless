/* A short stretch of the previous walk, projected alongside this one.
 * The echo has no map object, hit box, or effect on the player's path. */
#include "director_echo.h"

#include <stdlib.h>
#include <string.h>

#include "bn6_expression.h"
#include "bn6_fields.h"
#include "director.h"
#include "director_state.h"
#include "gba_tiles.h"
#include "gfx.h"
#include "platform.h"
#include "save.h"
#include "talk.h"

enum { SAMPLE = 5, DELAY = 24 };
typedef struct { int x, y, face; } Point;
static struct {
	int scene, frame, sample, history, moved, pulse;
	Point prev, past[DELAY];
	int x, y, pose, alpha;
	bool ready, moving;
} F;

void echo_field_begin(void) { memset(&F, 0, sizeof F); }

/* Deltas in screen space, sampled only after the first real step. No
 * warp, menu or battle becomes a turn in the recording. */
static void record(Point p) {
	if (D.echo.count >= ECHO_STEPS) return;
	if (!F.sample) { F.prev = p; F.sample = 1; return; }
	if (!D.echo.count && F.prev.x == p.x && F.prev.y == p.y) return;
	if (++F.sample <= SAMPLE) return;
	int x = p.x - F.prev.x, y = p.y - F.prev.y;
	if (abs(x) <= 24 && abs(y) <= 24) D.echo.step[D.echo.count++] = (EchoStep){ (int8_t)x, (int8_t)y, (uint8_t)p.face };
	F.sample = 1;
	F.prev = p;
}

/* Replay the actual differences, including zero movement. Fit the
 * recording to a small island by the arrival, keeping its timing. */
static Point trace(void) {
	int n = D.echo.count, t = F.frame % (ECHO_STEPS * SAMPLE + 40);
	int x = 0, y = 0, left = 0, right = 0, top = 0, bottom = 0;
	Point p = { 0, 0, D.start_face & 7 };
	for (int i = 0; i < n; ++i) {
		EchoStep d = D.echo.step[i];
		int f = t - i * SAMPLE;
		if (f >= 0 && (f < SAMPLE || i == n - 1)) {
			int k = f < SAMPLE ? f : SAMPLE;
			p = (Point){ x + k * d.x / SAMPLE, y + k * d.y / SAMPLE, d.face & 7 };
			F.moving = f < SAMPLE && (d.x || d.y);
		}
		x += d.x;
		y += d.y;
		if (x < left) left = x;
		if (x > right) right = x;
		if (y < top) top = y;
		if (y > bottom) bottom = y;
	}
	int scale = 1 + (right - left) / 46 + (bottom - top) / 26;
	p.x = (p.x - (right + left) / 2) / scale;
	p.y = (p.y - (bottom + top) / 2) / scale;
	return p;
}

static Point follow(Point p, int delay) {
	/* Leave the other MegaMan one step ahead. He stops and looks back
	 * even if the player keeps walking. */
	if (!delay && F.moved >= 10) return (Point){ F.prev.x + 29, F.prev.y - 9, 5 };
	int k = F.history % DELAY;
	Point q = F.history >= delay && delay ? F.past[(F.history - delay) % DELAY] : p;
	F.past[k] = p;
	++F.history;
	F.moving = F.history > 1 && (F.prev.x != q.x || F.prev.y != q.y);
	if (F.moving) ++F.moved;
	F.prev = q;
	q.x += delay ? (delay == DELAY ? 53 : 39) : 29;
	q.y -= delay ? 15 : 9;
	return q;
}

static Point place(int scene, Point p) {
	int t = F.frame;
	int x = D.start_x, y = D.start_y;
	Point q = { x + y, (y - x) / 2, profile.echo_face & 7 };
	F.moving = false;
	if (scene == ECHO_TRACE && (D.echo.signal == ECHO_ASK || D.echo.signal >= ECHO_FRONT)) {
		/* A surviving line turns him towards the player. He leaves on
		 * the chosen side once the question has closed. */
		int dir = D.echo.signal == ECHO_GROUND ? -1 : 1;
		int d = D.echo.signal == ECHO_ASK || t < 24 ? 0 : t - 24;
		q = (Point){ p.x + 46 + dir * d, p.y - 14 - d / 2, d ? (dir > 0 ? 1 : 7) : 5 };
		F.moving = d > 0;
	} else if (scene == ECHO_STOP) {
		q.x = D.objs.exit_x + D.objs.exit_y + 24;
		q.y = (D.objs.exit_y - D.objs.exit_x) / 2 - 12;
	} else if (scene == ECHO_STEP) {
		int d = t < 30 ? 0 : t < 46 ? t - 30 : 16;
		q.x += 50 + d;
		q.y -= 9 + d / 2;
		F.moving = t >= 30 && t < 46;
	} else if (scene == ECHO_TRACE) {
		Point d = trace();
		/* Keep the island clear of the walkway out of the first room. */
		bool right = D.start_face == 1 || D.start_face == 3;
		q.x += (right ? -72 : 72) + d.x;
		q.y += d.y - 17;
		q.face = d.face;
	} else return follow(p, scene == ECHO_CLOSE ? DELAY : scene == ECHO_TOGETHER ? 6 : 0);
	return q;
}

static int camera(unsigned scroll, int point) {
	return point + (int)((scroll - (unsigned)point + 128u) & 255u) - 128;
}

/* The greeting holds the last pose. At the second Nest the same
 * clock waits for the player's first step, however long that takes. */
static bool showing(int scene, bool chat) {
	if (scene == ECHO_TRACE && (D.echo.signal == ECHO_BROKEN || D.echo.signal == ECHO_LOST)) return false;
	bool hold = chat || (scene == ECHO_CORE && !F.moved);
	if (D.echo.ticks < (hold ? 150 : 300)) ++D.echo.ticks;
	F.frame = D.echo.ticks;
	F.pulse = (F.pulse + 1) % 64;
	return scene == ECHO_STOP || F.frame < 300;
}

void echo_field_update(int scene) {
	F.ready = false;
	D.echo.face = emu_read8(BN6_PLAYER_FACING) & 7;
	bool recording = (run.depth - 1) % CYCLE_LAYERS == 16 && D.echo.count < ECHO_STEPS;
	if (!scene && !recording) return;
	if (emu_read8(BN6_FADE_ACTIVE) == 1 || emu_read8(BN6_WARP_PENDING)) return;
	if (F.scene != scene) { echo_field_begin(); F.scene = scene; }
	bool chat = talk_busy() || emu_read8(BN6_CHATBOX);
	int x = bn6_player_x(), y = bn6_player_y();
	Point p = { x + y, (y - x) / 2 - bn6_player_z(), D.echo.face };
	if (recording && !chat) record(p);
	if (!scene || !showing(scene, chat)) return;
	Point q = place(scene, p);
	uint8_t io[32];
	emu_read_bytes(0x04000000u, io, sizeof io);
	GbaBg bg = gba_bg(io, 1);
	F.x = 120 + q.x - camera(bg.hofs, p.x);
	F.y = 80 + q.y - camera(bg.vofs, p.y);
	F.pose = q.face + (F.moving ? 8 : 0);
	F.alpha = F.frame < 18 ? F.frame * 12 : F.frame > 276 && scene != ECHO_STOP ? (300 - F.frame) * 9 : 216;
	F.ready = F.x > 10 && F.x < 230 && F.y >= 36 && F.y < 142 && (abs(p.x - q.x) > 22 || abs(p.y - q.y) > 30);
}

/* Broken cyan and violet edges distinguish the projection from a real
 * walkable panel. All coordinates and animation timing come from update. */
static void projection(int x, int y, int a) {
	SDL_Rect edge[32], inside[16];
	for (int i = 0; i < 16; ++i) {
		int w = i < 8 ? i * 2 + 1 : (15 - i) * 2 + 1;
		inside[i] = (SDL_Rect){ x - w, y + i - 8, 2 * w, 1 };
		edge[2 * i] = (SDL_Rect){ x - w, y + i - 8, 2, 1 };
		edge[2 * i + 1] = (SDL_Rect){ x + w - 2, y + i - 8, 2, 1 };
	}
	fill_rects(inside, 16, rgba(28, 27, 105, a * 3 / 4));
	fill_rects(edge, 16, rgba(172, 119, 255, a));
	fill_rects(edge + 16, 16, rgba(93, 251, 255, a));
}

void director_draw_echo(void) {
	if (!F.ready || D.town || D.warping || D.area_card) return;
	int cover = director_cover();
	if (cover != COVER_NONE && !(cover == COVER_CHAT && F.y < 96 && talk_busy())) return;
	Sprite *s = sprite_get(SPR_NPC, BN6_OW_MEGAMAN);
	if (!s) return;
	int x = P.core_x + F.x, y = P.core_y + F.y, a = F.alpha;
	SDL_Rect clip = { P.core_x, P.core_y, 240, 160 };
	gfx_clip(&clip);
	projection(x, y, a);
	int n = sprite_frame_count(s, F.pose), frame = n ? F.frame / 5 % n : 0;
	int old = gfx_obj_alpha;
	gfx_obj_alpha = a;
	sprite_draw_frame(s, F.pose, frame, x - 1, y - 1, false, SPRITE_WHITE, FX_NO_SHADOW);
	sprite_draw_frame(s, F.pose, frame, x + (F.pulse < 6 ? 4 : 1), y, false, SPRITE_WHITE, FX_GHOST | FX_NO_SHADOW);
	gfx_obj_alpha = a * 4 / 5;
	sprite_draw_frame(s, F.pose, frame, x, y, false, 0, FX_NO_SHADOW);
	gfx_obj_alpha = old;
	for (int i = 0; i < 3; ++i) {
		int k = (F.pulse / 2 + 11 * i) % 32;
		fill_rect(x - 12 + i * 9, y - k, 6, 1, rgba(115, 255, 255, a * 2 / 3));
	}
	gfx_clip(NULL);
}
