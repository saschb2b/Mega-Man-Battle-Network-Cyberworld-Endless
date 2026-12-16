/* A short stretch of the previous walk, projected alongside this one.
 * The echo has no map object, hit box, or effect on the player's path. */
#include "director_echo.h"

#include <stdlib.h>
#include <string.h>

#include "audio.h"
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
	int x, y, px, py, pose, alpha;
	int voice, signal, age, path;
	bool ready, moving, later, asking;
} F;

void echo_field_begin(void) { memset(&F, 0, sizeof F); }
int echo_field_path(void) { return F.path; }

/* The cursor only previews a turn. Closing the question still leaves
 * the actual answer to the script. Keep the two clocks apart. */
static void cue(int voice, bool asking) {
	F.path = 0;
	if (asking && emu_read8(BN6_CHATBOX) && emu_read8(BN6_CHATBOX_OPTIONS) >= 2)
		F.path = emu_read8(BN6_CHATBOX_CURSOR) == 0 ? -1 : 1;
	int signal = F.scene == ECHO_TRACE ? D.echo.signal : ECHO_NONE;
	if (F.voice != voice || F.signal != signal || asking != F.asking) {
		F.age = 0;
		if (voice == ECHO_REPLAY) audio_sfx(SFX_DESC_OPEN);
		if (voice == ECHO_LIVE || signal == ECHO_LOST) audio_sfx(SFX_DESC_CLOSE);
		if (asking) audio_sfx(SFX_MATERIALIZE);
		F.voice = voice;
		F.signal = signal;
		F.asking = asking;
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

static Point place(int scene, Point p) {
	int t = F.frame;
	int x = D.start_x, y = D.start_y;
	Point q = { x + y, (y - x) / 2, profile.echo_face & 7 };
	F.moving = false;
	if (scene == ECHO_TRACE && D.echo.signal >= ECHO_ASK) {
		/* A surviving line turns him towards the player. He leaves on
		 * the chosen side once the question has closed. */
		int dir = D.echo.signal == ECHO_GROUND ? -1 : 1;
		int d = D.echo.signal < ECHO_FRONT || t < 24 ? 0 : t - 24;
		int turn = d ? dir : F.path;
		q = (Point){ p.x + 46 + dir * d, p.y - 14 - d / 2, turn ? (turn > 0 ? 1 : 7) : 5 };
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
	if (scene == ECHO_TRACE && (F.signal == ECHO_BROKEN || (F.signal == ECHO_LOST && F.age >= 40))) return false;
	bool hold = chat || (scene == ECHO_CORE && !F.moved);
	if (D.echo.ticks < (hold ? 150 : 300)) ++D.echo.ticks;
	F.frame = D.echo.ticks;
	F.pulse = (F.pulse + 1) % 64;
	return scene == ECHO_STOP || F.frame < 300;
}

void echo_field_update(int scene, int voice, bool asking) {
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
	if (!scene) return;
	cue(voice, asking);
	if (!showing(scene, chat)) return;
	Point q = place(scene, p);
	uint8_t io[32];
	emu_read_bytes(0x04000000u, io, sizeof io);
	GbaBg bg = gba_bg(io, 1);
	F.px = 120 + p.x - camera(bg.hofs, p.x);
	F.py = 80 + p.y - camera(bg.vofs, p.y);
	F.x = F.px + q.x - p.x;
	F.y = F.py + q.y - p.y;
	F.pose = q.face + (F.moving ? 8 : 0);
	F.alpha = F.frame < 18 ? F.frame * 12 : F.frame > 276 && scene != ECHO_STOP ? (300 - F.frame) * 9 : 216;
	F.ready = F.x > 10 && F.x < 230 && F.y >= 36 && F.y < 142 && (abs(p.x - q.x) > 22 || abs(p.y - q.y) > 30);
}

/* Source is the game's own animated face in the completed chat box,
 * before LCD correction. Keep the high byte (the core's layer flags).
 * The faint dark rows distinguish the signal even without colour. */
static uint32_t signal_ink(uint32_t c, bool line) {
	unsigned r = c & 255, g = (c >> 8) & 255, b = (c >> 16) & 255;
	unsigned light = (r + 2 * g + b) / 4;
	r = (2 * r + light) / 4;
	g = 32 + (g + light) * 7 / 16;
	b = 64 + (b + 3 * light) * 3 / 16;
	if (line) { r = r * 7 / 8; g = g * 7 / 8; b = b * 7 / 8; }
	return (c & 0xFF000000u) | r | g << 8 | b << 16;
}

void director_echo_frame(uint32_t *pixels) {
	if (!echo_copied_face() || director_cover() != COVER_CHAT) return;
	/* The frame opens from the middle. Wait for the one-pixel margin
	 * above and below the face, so no colour lands on the map. */
	enum { X = 5, Y = 104, W = 40, H = 48 };
	uint32_t *face = pixels + Y * EMU_W + X;
	uint32_t paper = face[-EMU_W];
	if (paper != face[H * EMU_W] || paper != face[-1] || paper == face[-2 * EMU_W]) return;
	for (int y = 0; y < H; ++y) {
		uint32_t *row = face + y * EMU_W;
		for (int x = 0; x < W; ++x) {
			if (row[x] != paper) row[x] = signal_ink(row[x], y % 4 == 3);
		}
	}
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

/* The line hangs in the air between their hands. A packet crosses it
 * only when a reply has got through. */
static void thread(int x, int y, int a, bool whole) {
	int sx = P.core_x + F.px, sy = P.core_y + F.py;
	SDL_Rect light[32], shade[32];
	int n = 0;
	for (int i = 6; i < 27; ++i) {
		if (!whole && i > 11 && i < 21) continue;
		int dx = sx + (x - sx) * i / 32;
		int dy = sy + (y - sy) * i / 32 - 12 + i * (32 - i) / 40;
		shade[n] = (SDL_Rect){ dx - 1, dy - 1, 4, 3 };
		light[n++] = (SDL_Rect){ dx, dy, 2, 1 };
	}
	fill_rects(shade, n, rgba(16, 54, 105, a / 2));
	fill_rects(light, n, rgba(87, 255, 219, a));
	int k = whole ? 6 + (F.pulse / 3) : 16;
	int u = sx + (x - sx) * k / 32, v = sy + (y - sy) * k / 32 - 12 + k * (32 - k) / 40;
	if (whole) {
		fill_rect(u - 1, v - 1, 3, 3, rgba(116, 255, 166, a));
		fill_rect(u, v, 1, 1, rgba(255, 255, 255, a));
	} else glint(u, v, a);
}

/* Two possible futures. Only the chosen one carries a current. */
static void branch(int x, int y, int dir) {
	SDL_Rect steps[16], glow[16];
	bool lit = dir == F.path;
	for (int i = 0; i < 16; ++i) {
		int d = 8 + i + i / 4;
		int u = x + dir * 2 * d, v = y - d;
		glow[i] = (SDL_Rect){ u - 2, v - 2, 5, 5 };
		steps[i] = (SDL_Rect){ u - 1, v, 3, 1 };
	}
	fill_rects(glow, 16, rgba(25, 27, 105, lit ? 100 : 60));
	fill_rects(steps, 16, lit ? rgba(85, 255, 229, 255) : rgba(206, 166, 255, 166));
	if (lit) {
		int k = F.pulse / 4;
		fill_rects(glow + k, 1, rgba(83, 255, 165, 160));
		fill_rects(steps + k, 1, WHITE);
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

static void image_of(Sprite *s, int x, int y, int a, int spread, const SDL_Rect *clip) {
	int n = sprite_frame_count(s, F.pose), frame = n ? F.frame / 5 % n : 0;
	int old = gfx_obj_alpha;
	if (F.path) {
		/* The next copy takes the step before the player commits. */
		gfx_obj_alpha = a / 2;
		split_image(s, frame, x + F.path * 52, y - 26, F.pulse < 10 ? 3 : 1, clip);
	} else if (F.later && F.scene == ECHO_TRACE && F.voice == ECHO_LIVE) {
		/* A third answer. Leave a second, incomplete figure behind him. */
		gfx_obj_alpha = a * 3 / 4;
		split_image(s, frame, x + (F.x < F.px ? 22 : -22), y - 5, F.age < 18 ? 3 : 1, clip);
	}
	gfx_obj_alpha = a;
	sprite_draw_frame(s, F.pose, frame, x - 1, y - 1, false, SPRITE_WHITE, FX_NO_SHADOW);
	sprite_draw_frame(s, F.pose, frame, x + (F.pulse < 6 ? 4 : 1), y, false, SPRITE_WHITE, FX_GHOST | FX_NO_SHADOW);
	gfx_obj_alpha = a * 4 / 5;
	if (spread) split_image(s, frame, x, y, spread, clip);
	else sprite_draw_frame(s, F.pose, frame, x, y, false, 0, FX_NO_SHADOW);
	gfx_obj_alpha = old;
	for (int i = 0; i < 3; ++i) {
		int k = (F.pulse / 2 + 11 * i) % 32;
		fill_rect(x - 12 + i * 9, y - k, 6, 1, rgba(115, 255, 255, a * 2 / 3));
	}
}

static void call(int x, int y, int a) {
	bool lost = F.signal == ECHO_LOST;
	int shade = lost ? 40 - F.age : F.age < 12 ? F.age * 3 : 36;
	if (F.voice == ECHO_LIVE) shade = 36;
	/* Leave the HP plate and the whole chat box at full brightness. */
	SDL_Rect field[2] = { { P.core_x + 46, P.core_y, 194, 16 }, { P.core_x, P.core_y + 16, 240, 80 } };
	fill_rects(field, 2, rgba(13, 9, 70, shade * 2));
	if (F.path) {
		branch(x, y, -1);
		branch(x, y, 1);
	}
	thread(x, y, a, F.asking || F.scene == ECHO_TOGETHER);
}

void director_draw_echo(void) {
	if (!F.ready || D.town || D.warping || D.area_card) return;
	int cover = director_cover();
	if (cover != COVER_NONE && !(cover == COVER_CHAT && F.y < 96 && talk_busy())) return;
	Sprite *s = sprite_get(SPR_NPC, BN6_OW_MEGAMAN);
	if (!s) return;
	int x = P.core_x + F.x, y = P.core_y + F.y, a = F.alpha;
	SDL_Rect clip = { P.core_x, P.core_y, 240, cover == COVER_CHAT ? 96 : 160 };
	gfx_clip(&clip);
	bool lost = F.signal == ECHO_LOST;
	bool cut = F.voice == ECHO_LIVE && F.scene == ECHO_TRACE;
	if (lost) a = a * (40 - F.age) / 40;
	if (cover == COVER_CHAT && (F.voice || F.asking || lost)) call(x, y, a);
	int spread = 0;
	if (lost) spread = F.age / 3;
	else if (cut && F.age < 24) spread = (24 - F.age) / 3;
	else if (F.voice == ECHO_REPLAY && F.pulse < 8) spread = 2;
	projection(x, y, a);
	if (F.scene == ECHO_TRACE && F.voice) remnant(x, y, a);
	image_of(s, x, y, a, spread, &clip);
	gfx_clip(NULL);
}
