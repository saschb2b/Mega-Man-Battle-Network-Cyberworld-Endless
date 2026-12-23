/* A short stretch of the previous walk, projected alongside this one.
 * The echo has no map object, hit box, or effect on the player's path. */
#include "director_echo.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "audio.h"
#include "bass_field.h"
#include "bn6_expression.h"
#include "bn6_fields.h"
#include "boss_stage.h"
#include "director.h"
#include "director_home.h"
#include "director_state.h"
#include "gba_tiles.h"
#include "gfx.h"
#include "platform.h"
#include "save.h"
#include "talk.h"

enum { SAMPLE = 5, DELAY = 24, A_FRAME = 5 };   /* (A_FRAME: how long he shows each of his) */
enum { AFTER_HIM = 6, HIMSELF = 4, LIGHTER = 4 };   /* BN6's log-out in frames, a little after MegaMan's */
typedef struct { int x, y, face; } Point;
static struct {
	int scene, frame, sample, history, moved, pulse;
	Point prev, past[DELAY];
	int x, y, px, py, pose, alpha;
	int voice, signal, age, call, leaving;
	bool ready, moving, later, connected, strange;
} F;

void echo_field_begin(void) { memset(&F, 0, sizeof F); }

static void cue(int voice, int call) {
	int signal = F.scene == ECHO_TRACE && !call ? D.echo.signal : ECHO_NONE;
	if (F.voice != voice || F.signal != signal || call != F.call) {
		F.age = 0;
		if (voice == ECHO_REPLAY || call == CALL_OFFER) audio_sfx(SFX_DESC_OPEN);
		if (voice == ECHO_LIVE || call == CALL_BREAK || signal == ECHO_LOST) audio_sfx(SFX_DESC_CLOSE);
		if (call == CALL_SEND || call == CALL_RETURN) audio_sfx(SFX_RECOVER);
		if (signal == ECHO_GROUND && F.signal == ECHO_HEARD) audio_sfx(SFX_MATERIALIZE);
		F.voice = voice;
		F.signal = signal;
		F.call = call;
	} else if (F.age < 120) ++F.age;
	F.later = run.depth > 2 * CYCLE_LAYERS;
}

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

/* A distress signal holds the other end at the last pose of that run.
 * Once the hit passes, he turns, then walks past it on the next layer. */
static Point crossing(Point p) {
	int d = F.call == CALL_STEP ? (F.age < 32 ? F.age : 32) : 0;
	F.moving = d && d < 32;
	int face = F.call == CALL_OFFER ? profile_loss().face & 7 : d ? 1 : 5;
	return (Point){ p.x + 46 + d, p.y - 14 - d / 2, face };
}

/* When the signal gets through, he turns to the player. He takes
 * the other path once the call ends. */
static Point parting(Point p) {
	int dir = D.echo.signal == ECHO_GROUND ? -1 : 1;
	int d = D.echo.signal < ECHO_FRONT || F.frame < 24 ? 0 : F.frame - 24;
	F.moving = d > 0;
	return (Point){ p.x + 46 + dir * d, p.y - 14 - d / 2, !d ? 5 : dir > 0 ? 1 : 7 };
}

/* The way from `q` to `p`, one of the pad's eight: 0 up in the picture, then clockwise */
static int turned_to(Point q, Point p) {
	int u = p.x - q.x, v = 2 * (p.y - q.y);
	if (5 * abs(u) < 2 * abs(v)) return v > 0 ? 4 : 0;
	if (5 * abs(v) < 2 * abs(u)) return u > 0 ? 2 : 6;
	return u > 0 ? (v > 0 ? 3 : 1) : v > 0 ? 5 : 7;
}

/* Where he was stopped, and where he waits for them: he stays */
static bool at_exit(int scene) { return scene == ECHO_STOP || scene == ECHO_WAITS; }

static Point place(int scene, Point p) {
	int x = D.start_x, y = D.start_y;
	Point q = { x + y, (y - x) / 2, profile_loss().face & 7 };
	F.moving = false;
	if (F.call) return crossing(p);
	if (scene == ECHO_TRACE && D.echo.signal >= ECHO_HEARD) return parting(p);
	if (at_exit(scene)) {
		q.x = D.objs.exit_x + D.objs.exit_y + 24;
		q.y = (D.objs.exit_y - D.objs.exit_x) / 2 - 12;
		if (scene == ECHO_WAITS) q.face = turned_to(q, p);
	} else if (scene == ECHO_TRACE) {
		Point d = trace();
		/* Keep the island clear of the walkway out of the first room. */
		bool right = D.start_face == 1 || D.start_face == 3;
		q.x += (right ? -72 : 72) + d.x;
		q.y += d.y - 17;
		q.face = d.face;
	} else if (scene == ECHO_TOGETHER && F.voice == ECHO_LIVE) {
		q = (Point){ p.x + 39, p.y - 15, 5 };
	} else return follow(p, scene == ECHO_CLOSE ? DELAY : scene == ECHO_TOGETHER ? 6 : 0);
	return q;
}

static int camera(unsigned scroll, int point) {
	return point + (int)((scroll - (unsigned)point + 128u) & 255u) - 128;
}

/* The greeting holds the last pose. At the second Nest the same
 * clock waits for the player's first step, however long that takes. */
static bool showing(int scene, bool chat) {
	F.pulse = (F.pulse + 1) % 64;
	if (F.call) {
		F.frame = F.age + 18;
		return F.call != CALL_BREAK || F.age < 96;
	}
	if (scene == ECHO_STEP || (scene == ECHO_STOP && D.echo.rescue.stage != RESCUE_NONE)) return false;
	if (scene == ECHO_TRACE && (F.signal == ECHO_BROKEN || (F.signal == ECHO_LOST && F.age >= 40))) return false;
	bool hold = chat || (scene == ECHO_CORE && !F.moved);
	int limit = F.connected ? 18 : hold ? 150 : 300;
	if (D.echo.ticks < limit) ++D.echo.ticks;
	F.frame = D.echo.ticks;
	return at_exit(scene) || F.frame < 300;
}

static void locate(Point p, Point q) {
	uint8_t io[32];
	emu_read_bytes(0x04000000u, io, sizeof io);
	GbaBg bg = gba_bg(io, 1);
	F.px = 120 + p.x - camera(bg.hofs, p.x);
	F.py = 80 + p.y - camera(bg.vofs, p.y);
	F.x = F.px + q.x - p.x;
	F.y = F.py + q.y - p.y;
	F.pose = q.face + (F.moving ? 8 : 0);
	F.alpha = F.frame < 18 ? F.frame * 12 : F.frame > 276 && !at_exit(F.scene) ? (300 - F.frame) * 9 : 216;
	F.ready = F.x > 10 && F.x < 230 && F.y >= 36 && F.y < 142 && (abs(p.x - q.x) > 22 || abs(p.y - q.y) > 30);
}

void echo_field_update(int scene, int voice, int call) {
	F.ready = false;
	D.echo.face = emu_read8(BN6_PLAYER_FACING) & 7;
	bool recording = (run.depth - 1) % CYCLE_LAYERS == 16 && D.echo.count < ECHO_STEPS;
	if (!scene && !recording && !call) return;
	if (emu_read8(BN6_FADE_ACTIVE) == 1 || emu_read8(BN6_WARP_PENDING)) return;
	if (F.scene != scene) { echo_field_begin(); F.scene = scene; }
	bool chat = talk_busy() || emu_read8(BN6_CHATBOX);
	int x = bn6_player_x(), y = bn6_player_y();
	Point p = { x + y, (y - x) / 2 - bn6_player_z(), D.echo.face };
	if (recording && !chat) record(p);
	if (!call && D.echo.rescue.stage == RESCUE_TAKEN) return;
	if (!scene && !call) return;
	cue(voice, call);
	F.strange = other_voice() && (!call || call == CALL_OFFER || D.echo.stranger);
	F.connected = chat && F.signal == ECHO_GROUND && D.echo.ticks <= 18;
	if (!showing(scene, chat)) return;
	locate(p, place(scene, p));
}

void echo_field_leaves(void) {
	int t = F.leaving++ - AFTER_HIM;
	if (t < 0) return;
	if (!t) F.pose = BN6_OW_ANIM_LOG_OUT + (F.pose & 7);
	F.frame = t < HIMSELF ? 0 : A_FRAME;
	F.ready &= t < HIMSELF + LIGHTER;
}

bool echo_field_shows(void) { return F.ready && F.y < 96 && F.frame >= 18; }

/* Source is the game's own animated face in the completed chat box,
 * before LCD correction. Keep the high byte (the core's layer flags).
 * The faint dark rows distinguish the signal even without colour. */
static uint32_t signal_ink(uint32_t c, bool line, bool dark) {
	unsigned r = c & 255, g = (c >> 8) & 255, b = (c >> 16) & 255;
	unsigned light = (r + 2 * g + b) / 4;
	r = (2 * r + light) / 4;
	g = 32 + (g + light) * 7 / 16;
	b = 64 + (b + 3 * light) * 3 / 16;
	if (dark) { r = 28 + (3 * r + light) / 5; g = g * 5 / 8; }
	if (line) { r = r * 7 / 8; g = g * 7 / 8; b = b * 7 / 8; }
	return (c & 0xFF000000u) | r | g << 8 | b << 16;
}

static bool severed(void) { return F.signal == ECHO_LOST || F.call == CALL_BREAK; }

static int remaining(void) {
	int end = F.call == CALL_BREAK ? 96 : 40;
	if (F.call == CALL_BREAK && F.age < 62) return 256;
	return (end - F.age) * 256 / (F.call == CALL_BREAK ? 34 : 40);
}

static bool linked(void) {
	return F.ready && F.y < 96 && talk_busy() && (F.voice || F.call || F.connected || severed());
}

static bool transfer(void) { return F.call == CALL_SEND || F.call == CALL_RETURN; }

/* The face in the chat box, its first pixel in the picture. The frame
 * opens from the middle. NULL until the one-pixel margin above and below
 * the face is there, so no colour lands on the map. */
enum { BOX_FACE_X = 5, BOX_FACE_Y = 104, BOX_FACE_W = 40, BOX_FACE_H = 48 };
static uint32_t *box_face(uint32_t *pixels) {
	uint32_t *face = pixels + BOX_FACE_Y * EMU_W + BOX_FACE_X;
	uint32_t paper = face[-EMU_W];
	return paper != face[BOX_FACE_H * EMU_W] || paper != face[-1] || paper == face[-2 * EMU_W] ? NULL : face;
}

/* It never holds still, and never goes anywhere */
void echo_face_light(uint32_t *pixels, int t) {
	uint32_t *face = box_face(pixels);
	if (!face) return;
	const float turn = 6.2831853f, at = (float)t;
	float cx = BOX_FACE_W / 2.f - .5f + 3 * sinf(at * turn / 190), cy = BOX_FACE_H / 2.f - .5f + 2.5f * sinf(at * turn / 126);
	float lit = .82f + .18f * sinf(at * turn / 128);
	for (int y = 0; y < BOX_FACE_H; ++y) for (int x = 0; x < BOX_FACE_W; ++x) {
		float dx = (float)x - cx, dy = (float)y - cy, off = dx * dx + dy * dy;
		float core = off < 5 ? 1 : 0, soft = lit * (.62f / (1 + off / 16) + .2f / (1 + off / 120));
		float k = core > 0 ? 1 : soft > 1 ? 1 : soft;
		unsigned r = (unsigned)(8 + 247 * k), g = (unsigned)(12 + (core > 0 ? 234 : 200) * k), b = (unsigned)(26 + (core > 0 ? 180 : 70) * k);
		uint32_t *p = &face[y * EMU_W + x];
		*p = (*p & 0xFF000000u) | r | g << 8 | b << 16;
	}
}

void echo_face_ink(uint32_t *pixels, bool dark, bool torn) {
	uint32_t *face = box_face(pixels);
	if (!face) return;
	uint32_t paper = face[-EMU_W];
	for (int y = 0; y < BOX_FACE_H; ++y) {
		uint32_t *row = face + y * EMU_W;
		for (int x = 0; x < BOX_FACE_W; ++x) {
			if (row[x] == paper) continue;
			row[x] = signal_ink(row[x], y % 4 == 3, dark);
			/* The same torn gold diagonal as the stone, out of his eyes. */
			if (torn && x + y == 56 && (y & 7) != 0)
				row[x] = (row[x] & 0xFF000000u) | 0x52C4FFu;
		}
	}
}

void director_echo_frame(uint32_t *pixels) {
	/* (off the layers nothing tells director_cover of a chat: home_other.c does) */
	if (D.town) {
		if (home_other_face()) echo_face_ink(pixels, false, false);
		return;
	}
	ambush_picture(pixels);
	caller_picture(pixels);
	if (D.warping || D.area_card || director_cover() != COVER_CHAT) return;
	bool stolen = bass_voice(), copy = stolen || echo_copied_face();
	if (!F.ready && !copy) return;
	if (!ambush_active() && linked()) {
		int strength = F.age < 12 ? F.age * 20 : 256;
		if (F.voice == ECHO_LIVE || transfer()) strength = 256;
		if (severed()) strength = remaining();
		echo_rift(pixels, F.px, F.x, F.pulse, strength, transfer(), 96);
	}
	if (!copy) return;
	/* (whoever has been met has no other face any more) */
	if (!stolen && !ambush_active() && echo_strange_face() && caller_face()) echo_face_light(pixels, (int)P.frame);
	else echo_face_ink(pixels, stolen || echo_strange_face(), stolen);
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

/* The pink way out of Lan's HP, in pieces. The lower edge catches up
 * with the image above it a row at a time. */
static void remnant(int x, int y, int a) {
	SDL_Rect rim[20], face[10];
	for (int i = 0; i < 10; ++i) {
		int w = i < 5 ? 2 * i + 1 : 19 - 2 * i;
		int dx = i == F.pulse / 3 ? 5 : 0;
		face[i] = (SDL_Rect){ x - w + dx, y + i - 6, 2 * w, 1 };
		rim[2 * i] = (SDL_Rect){ x - w + dx, y + i - 6, 2, 1 };
		rim[2 * i + 1] = (SDL_Rect){ x + w - 2 + dx, y + i - 6, 2, 1 };
	}
	fill_rects(face, 10, rgba(247, 66, 196, a));
	fill_rects(rim, 20, rgba(255, 213, 244, a));
}

/* A glint of the green data between the two broken ends. */
static void glint(int x, int y, int a) {
	SDL_Rect rim[11], gem[9];
	for (int i = 0; i < 11; ++i) {
		int w = 5 - abs(i - 5);
		rim[i] = (SDL_Rect){ x - w, y + i - 5, w * 2 + 1, 1 };
		if (i && i < 10) gem[i - 1] = (SDL_Rect){ x - w + 1, y + i - 5, w * 2 - 1, 1 };
	}
	fill_rects(rim, 11, rgba(10, 110, 97, a));
	fill_rects(gem, 9, rgba(104, 255, 61, a));
	fill_rect(x - 1, y - 2, 2, 4, rgba(233, 255, 224, a));
	fill_rect(x - 2, y - 1, 4, 2, rgba(233, 255, 224, a));
	int k = F.pulse / 8;
	fill_rect(x + 2, y - 5 - k, 1, 2, rgba(142, 255, 72, a * (8 - k) / 8));
	fill_rect(x - 2, y - 5 - (k + 4) % 8, 2, 1, rgba(142, 255, 72, a));
}

/* The green glint holds in the breach until the signal gets through.
 * A single wave of HP crosses, then breaks into rising pluses on the
 * receiving side. Its direction is the only difference on the way back. */
static void through(int x, int y, int a) {
	int sx = P.core_x + F.px, sy = P.core_y + F.py;
	if (!transfer()) {
		if (F.scene == ECHO_TRACE && F.voice) glint((sx + x) / 2, (sy + y) / 2 - 12, a);
		return;
	}
	if (F.call == CALL_RETURN) {
		int u = sx, v = sy;
		sx = x; sy = y; x = u; y = v;
	}
	for (int i = 0; i < 6; ++i) {
		int t = F.age - 7 - i * 4;
		if (t < 0 || t > 48) continue;
		int k = t * 2 / 3;
		int u = sx + (x - sx) * k / 32, v = sy + (y - sy) * k / 32 - 12 - k * (32 - k) / 32;
		if (!i) glint(u, v, a);
		else fill_rect(u - 1, v - 1, 3, 3, rgba(89, 255, 164, a * (6 - i) / 6));
	}
	for (int i = 0; i < 7; ++i) {
		int k = F.age - 49 - i * 4;
		if (k < 0 || k >= 32) continue;
		int u = x + (i * 13 + 4) % 31 - 15, v = y - 9 - k;
		int alpha = (32 - k) * a / 32;
		fill_rect(u - 1, v - 3, 3, 7, rgba(0, 105, 78, alpha));
		fill_rect(u - 3, v - 1, 7, 3, rgba(0, 105, 78, alpha));
		SDL_Color green = rgba(166, 255, 170, alpha);
		fill_rect(u - 2, v, 5, 1, green);
		fill_rect(u, v - 2, 1, 5, green);
	}
}

/* Offsets belong to this projection alone. All four strips come from
 * the same frame and stay above the game's chat box. */
static void split_image(Sprite *s, int frame, int x, int y, int spread, const SDL_Rect *clip) {
	static const int shifts[] = { -1, 2, -2, 1 };
	for (int i = 0; i < 4; ++i) {
		SDL_Rect band = { clip->x, y - 32 + 8 * i, clip->w, 8 };
		if (!SDL_IntersectRect(&band, clip, &band)) continue;
		gfx_clip(&band);
		sprite_draw_frame(s, F.pose, frame, x + shifts[i] * spread, y, false, 0, FX_NO_SHADOW);
	}
	gfx_clip(clip);
}

/* The light that does not quite fit him, and the rows it runs up him in */
static void edges(const EchoFigure *e, int x, int y) {
	gfx_obj_alpha = e->alpha;
	sprite_draw_frame(e->sprite, e->pose, e->frame, x - 1, y - 1, false, SPRITE_WHITE, FX_NO_SHADOW);
	sprite_draw_frame(e->sprite, e->pose, e->frame, x + (e->pulse < 6 ? 4 : 1), y, false, SPRITE_WHITE, FX_GHOST | FX_NO_SHADOW);
	gfx_obj_alpha = e->alpha * 4 / 5;
}
static void scan(const EchoFigure *e, int x, int y) {
	SDL_Color light = rgba(e->strange ? 214 : 115, e->strange ? 130 : 255, 255, e->alpha * 2 / 3);
	for (int i = 0; i < 3; ++i) {
		int k = (e->pulse / 2 + 11 * i) % 32;
		fill_rect(x - 12 + i * 9, y - k, 6, 1, light);
	}
}

void echo_figure(const EchoFigure *e, int x, int y) {
	int old = gfx_obj_alpha;
	edges(e, x, y);
	sprite_draw_frame(e->sprite, e->pose, e->frame, x, y, false, 0, FX_NO_SHADOW);
	gfx_obj_alpha = old;
	scan(e, x, y);
}

static void image_of(Sprite *s, int x, int y, int a, int spread, const SDL_Rect *clip) {
	int n = sprite_frame_count(s, F.pose), frame = n ? F.frame / A_FRAME % n : 0;
	int old = gfx_obj_alpha;
	if (F.later && F.scene == ECHO_TRACE && F.voice == ECHO_LIVE) {
		/* A third answer. Leave a second, incomplete figure behind him. */
		gfx_obj_alpha = a * 3 / 4;
		split_image(s, frame, x + (F.x < F.px ? 22 : -22), y - 5, F.age < 18 ? 3 : 1, clip);
	}
	EchoFigure e = { s, F.pose, frame, a, F.pulse, F.strange };
	gfx_obj_alpha = old;
	if (!spread) { echo_figure(&e, x, y); return; }
	edges(&e, x, y);
	split_image(s, frame, x, y, spread, clip);
	gfx_obj_alpha = old;
	scan(&e, x, y);
}

static int distortion(bool lost) {
	if (lost) return F.age / 3;
	if (F.call == CALL_OFFER) return F.pulse < 10 ? 3 : 1;
	if (F.voice == ECHO_LIVE && F.scene == ECHO_TRACE && F.age < 24) return (24 - F.age) / 3;
	return F.voice == ECHO_REPLAY && F.pulse < 8 ? 2 : 0;
}

/* His data falls through the split, one strip of the figure at a
 * time. Its reverse after the fight is the last thing we see of him. */
static void absorbed(Sprite *s, int x, int y, const SDL_Rect *clip) {
	int mid = P.core_x + (F.x + F.px) / 2;
	for (int i = 0; i < 8; ++i) {
		int t = F.age - 5 * (7 - i);
		if (t < 0) t = 0;
		int u = x + (mid - x) * (t > 32 ? 32 : t) / 32;
		int v = y + t * t / 44;
		SDL_Rect band = { clip->x, v - 32 + 4 * i, clip->w, 4 };
		if (!SDL_IntersectRect(&band, clip, &band)) continue;
		gfx_clip(&band);
		if (t < 32) sprite_draw_frame(s, F.pose, 0, u, v, false, t < 7 ? 0 : SPRITE_WHITE, FX_NO_SHADOW);
		else fill_rect(u - 3, band.y, 6, 3, rgba(237, 130, 255, 242));
	}
}

void director_draw_echo(void) {
	bass_field_note();
	if (ambush_active() || !F.ready || D.town || (D.warping && !F.leaving) || D.area_card) return;
	int cover = director_cover();
	if (cover != COVER_NONE && !F.leaving && !(cover == COVER_CHAT && F.y < 96 && talk_busy())) return;
	Sprite *s = sprite_get(SPR_NPC, BN6_OW_MEGAMAN);
	if (!s) return;
	int x = P.core_x + F.x, y = P.core_y + F.y, a = F.alpha;
	SDL_Rect clip = { P.core_x, P.core_y, 240, cover == COVER_CHAT ? 96 : 160 };
	gfx_clip(&clip);
	bool lost = severed();
	if (F.call == CALL_BREAK) {
		absorbed(s, x, y, &clip);
		gfx_clip(NULL);
		return;
	}
	if (lost) a = a * remaining() / 256;
	if (cover == COVER_CHAT && linked()) through(x, y, a);
	projection(x, y, a);
	if (F.scene == ECHO_TRACE && F.voice) remnant(x, y, a);
	image_of(s, x, y, a, distortion(lost), &clip);
	gfx_clip(NULL);
}
