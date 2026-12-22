/* A scar through the Secret Area. The walk, the seal shot and the walk
 * back use the same coordinates, including the depth view's extra rows.
 * The mask and scroll are shared with the Glitch layer, never its rules. */
#include "bass_field.h"

#include <stdlib.h>

#include "audio.h"
#include "bn6_fields.h"
#include "boss.h"
#include "cinema.h"
#include "director.h"
#include "director_see.h"
#include "director_state.h"
#include "emu.h"
#include "flags.h"
#include "gba_tiles.h"
#include "gfx.h"
#include "pixfont.h"
#include "platform.h"
#include "rivals.h"
#include "save.h"
#include "story_words.h"
#include "super_lines.h"
#include "super_boss.h"
#include "talk.h"

static struct {
	bool room, gate, voice, gone, lite, rematch, whole, promise;
	int heard, left, light, frames, missed;
} B;

bool bass_layer(void) {
	if (run.side_kind != LAYER_SECRET) return false;
	for (int i = 0; i < layer.nobj; ++i)
		if (layer.obj[i].type == OBJ_BOSS && layer.obj[i].param == SUPER_BASS) return true;
	return false;
}

void bass_field_begin(int *wx, int *wy, int *wz) {
	B = (__typeof__(B)){ .room = bass_layer(), .light = 31 };
#if defined(CW_GPSP) || defined(__3DS__) || defined(__PSP__) || defined(__vita__)
	B.lite = true;
#else
	B.lite = getenv("CYBERWORLD_BASS_LITE") != NULL;
#endif
	if (B.room) {
		const GuardianStage *g = &D.objs.guardian;
		B.promise = bass_promise();
		B.whole = (profile.heard & HEARD_BASS) != 0;
		B.rematch = g->version == SUPER_BASS_SP && rival(SUPER_BASS)->megaman_won == 1;
		*wx = g->x;
		*wy = g->y;
		*wz = g->z;
	} else if (run.side_kind == LAYER_UNDERNET && run.boss_order[BIOME_SECRET] == SUPER_BASS) {
		for (int i = 0; i < layer.nobj; ++i) {
			if (layer.obj[i].type != OBJ_SECRET_GATE) continue;
			int x = layer.obj[i].x, y = layer.obj[i].y;
			B.gate = true;
			netmap_world(x, y, wx, wy);
			*wz = layer.level[y][x] ? layer.rise : 0;
			break;
		}
	}
}

/* A short open channel on the way to the rematch. Use progress towards
 * the stone, not a timer from arrival. Turning back never repeats a line.
 * Walking through too quickly simply drops the second call. */
enum { LINE_FRAMES = 124, PAUSE = 76 };

static void approach(bool map) {
	if (!B.rematch) return;
	if (!map || !boss_idle() || B.gone || D.warping || D.map_shown || D.arrival_hold ||
		D.area_card || capsule_telling() || cinema_busy() || emu_read8(BN6_CHATBOX) || talk_busy()) {
		B.left = 0;
		return;
	}
	if (B.left > 0) { --B.left; return; }
	if (B.heard == 2) return;
	const GuardianStage *g = &D.objs.guardian;
	int span = abs(g->x - D.start_x) + abs(g->y - D.start_y);
	int away = abs(g->x - bn6_player_x()) + abs(g->y - bn6_player_y());
	if (away * 10 > span * (B.heard ? 5 : 9)) return;
	++B.heard;
	B.left = LINE_FRAMES + PAUSE;
	audio_sfx(SFX_DESC_OPEN);
}

bool bass_field_calls(void) { return B.left > PAUSE; }

/* The PET's corner, outside the path. No chat, button prompt or input
 * hold. The gold slash and the clipped signal match the gate's portrait. */
void bass_field_note(void) {
	if (B.left <= PAUSE || D.town || seen.counts_a || director_cover() != COVER_NONE) return;
	int t = LINE_FRAMES + PAUSE - B.left;
	int fade = t < 10 ? t : t > LINE_FRAMES - 10 ? LINE_FRAMES - t : 10;
	int a = fade * 25;
	int x = P.core_x + 236, y = P.core_y + 4;
	const char *line = bass_call_words(B.heard);
	platform_detail_begin();
	int w = pixfont_width(line, 1) + 18;
	if (w < 77) w = 77;
	fill_rect(x - w, y, w, 25, rgba(17, 7, 37, a * 7 / 8));
	fill_rect(x - w, y, w, 1, rgba(172, 117, 244, a));
	for (int i = 0; i < 5; ++i) {
		int h = 2 + ((t / 4 + 3 * i) % 7);
		fill_rect(x - w + 4 + 2 * i, y + 7 - h / 2, 1, h, rgba(185, 140, 255, a));
	}
	for (int i = 0; i < 9; ++i) fill_rect(x - w + 12 - i, y + 3 + i, 1, 1, rgba(255, 197, 83, a));
	pixfont_draw(x - w + 17, y + 3, "MegaMan?", rgba(215, 187, 255, a), rgba(36, 12, 72, a), PIXFONT_LEFT, 1);
	pixfont_draw(x - w + 5, y + 14, line, rgba(255, 242, 207, a), rgba(36, 12, 72, a), PIXFONT_LEFT, 1);
}

/* Follow the white in BN6's fading map palette through the transition
 * so the original map never flashes up. */
static int light(void) {
	if (!seen.fade) return 31;
	enum { BG_PALETTE = 0x05000000u };
	uint8_t pal[512];
	emu_read_bytes(BG_PALETTE, pal, sizeof pal);
	int peak = 0;
	for (int i = 0; i < 512; i += 2) {
		int r = gba_rd16(pal, i) & 31;
		if (r == 31) return r;
		if (r > peak) peak = r;
	}
	return peak;
}

bool bass_field_update(bool map) {
	if (!B.room && !B.gate) return false;
	bool voice = map && emu_read8(BN6_CHATBOX) && flag_get(LAYER_ECHO_FACE_FLAG);
	if (voice && !B.voice) audio_sfx(SFX_DESC_OPEN);
	B.voice = voice;
	if (map && B.room) {
		B.gone = flag_get(LAYER_BOSS_GONE_FLAG);
		if (B.gone && B.promise && boss_beaten()) B.whole = true;
		B.light = light();
		/* Slower PortMaster devices can also fall behind. Once there
		 * are eight catch-up frames in a second, ease off for this visit. */
		if (!B.lite && !P.blend) {
			if (P.skip_present && ++B.missed >= 8) B.lite = true;
			if (++B.frames == 60) B.frames = B.missed = 0;
		}
	}
	approach(map);
	return map && (B.room || voice);
}

bool bass_voice(void) { return B.voice; }

void bass_field_describe(FILE *f) {
	fprintf(f, "bassfield %s\nbassvoice %s\n", !B.room ? "off" : B.lite ? "lite" : "full",
		!B.voice ? "none" : B.gate ? "gate" : "stone");
	if (B.room) fprintf(f, "bassring %s\n", B.whole ? "whole" : B.promise ? "promise" : "split");
	if (B.room) fprintf(f, "bassmusic %d\nbasscall %d\n", emu_read8(BN6_SONG_PLAYING), B.left > PAUSE ? B.heard : 0);
}

/* All swatches below are RGB, converted once for the current display. */
enum {
	INK_ABYSS, INK_NIGHT, INK_HAZE, INK_PLUME, INK_RIFT, INK_ROSE, INK_SPARK, INK_GLINT,
	INK_BLACK, INK_CUT, INK_WALL, INK_EDGE, INK_SLATE, INK_TILE, INK_LIGHT, INK_RIM, INK_RING, INK_FIRE, INK_GOLD, INK_WHITE, INK_COLOURS
};

static void palette(uint32_t *p, const uint32_t *lut) {
	static const uint32_t rgb[INK_COLOURS] = {
		0x08051A, 0x170D35, 0x2B1353, 0x491869, 0x7F257C, 0xD33A82, 0xFF8152, 0xFFDC82,
		0x100C24, 0x291946, 0x582B69, 0x973864, 0x403058, 0x574075, 0x785593, 0xC58B88,
		0xA16FFF, 0xE76540, 0xFFB338, 0xFFF0AD
	};
	for (int i = 0; i < INK_COLOURS; ++i) {
		unsigned r = rgb[i] >> 16, g = (rgb[i] >> 8) & 255, b = rgb[i] & 255;
		if (B.light < 31) {
			r = r * B.light / 31;
			g = g * B.light / 31;
			b = b * B.light / 31;
		}
		p[i] = lut ? lut[(r >> 3) | (g >> 3) << 5 | (b >> 3) << 10] & 0xFFFFFFu : r | g << 8 | b << 16;
	}
}

static uint32_t noise(int x) {
	uint32_t h = (uint32_t)x * 0x9E3779B9u;
	h = (h ^ h >> 16) * 0x7FEB352Du;
	return h ^ h >> 15;
}

static int quiet_sky(int r, int cut) {
	if (r < 29 * 29) return abs(cut) < 4 ? INK_GOLD : INK_ABYSS;
	if (r < 31 * 31) return INK_SPARK;
	return r < 40 * 40 ? INK_RIFT : r < 56 * 56 ? INK_PLUME : r < 80 * 80 ? INK_HAZE : INK_NIGHT;
}

/* A black sun with a broken rim, slashed through like the seal. The
 * spires at the edge scroll at twice the speed of the distant light. */
static int sky(int x, int y, const GlitchField *f) {
	int u = ((x + (f->x >> 2) - 84) & 255) - 128;
	int v = ((y + (f->y >> 2) - 67) & 255) - 128;
	int r = u * u + v * v, cut = 2 * u + 3 * v;
	if (B.lite) return quiet_sky(r, cut);
	int a = x + (f->x >> 1), b = y + (f->y >> 1);
	int k = a + (b >> 2);
	unsigned h = noise(k >> 5);
	int edge = abs((k & 31) - 15);
	int height = 2 * abs(((b + (int)(h & 63)) & 255) - 128);
	int tip = height - (int)(h >> 8 & 63) - 6 * edge;
	if (tip > 98) {
		if (tip < 104) return INK_RIFT;
		if ((k & 31) > 16) return INK_ABYSS;
		return tip < 124 ? INK_HAZE : INK_NIGHT;
	}
	int scar = abs(cut + (int)(noise((u + 128) >> 3) & 7) - 3);
	if (scar < 4 && r < 2900) return scar < 2 ? INK_GLINT : INK_FIRE;
	if (r < 29 * 29) return INK_ABYSS;
	if (r < 31 * 31) return v > 0 ? INK_SPARK : INK_GLINT;
	int flicker = abs((int)(f->tick >> 1 & 31) - 16);
	int glow = r - flicker * 12 - (int)(noise((u + 128) >> 2) & 127);
	if (glow < 1030) return INK_ROSE;
	if (glow < 1330 || (scar < 6 && r < 4800)) return INK_RIFT;
	if (glow < 1800) return INK_PLUME;
	if (glow < 2900) return INK_HAZE;
	if ((noise(u * 256 + v) & 511) == 1) return INK_RIM;
	return glow < 5600 ? INK_NIGHT : INK_ABYSS;
}

/* Keep the actual field's joins and bevels. Red walls are vertical,
 * never part of the walkable surface. */
static int stone(uint32_t c) {
	int r = c & 255, g = (c >> 8) & 255, b = (c >> 16) & 255;
	if (r > g + 72) return r >= 215 ? INK_FIRE : r > 165 ? INK_EDGE : INK_WALL;
	if (g >= 162) return INK_RIM;
	if (g >= 110) return INK_TILE;
	if (g >= 85) return b < 130 ? INK_SLATE : INK_LIGHT;
	return g >= 60 ? INK_CUT : INK_BLACK;
}

static int seal_wave(int ink, int x, int v, int r, int slit, int t) {
	if (r > 3370 && r < 3720 && ((abs(x) + abs(v) / 2) & 7) < 3) return INK_RIM;
	int wave = 100 - ((t >> 1) & 63);
	if (r > wave * wave && r < (wave + 2) * (wave + 2) && slit > 9) return INK_RING;
	if (r < 2000 && ink == INK_TILE) return INK_SLATE;
	return ink;
}

/* Two broken gold rings round the stone, split along the scar. The outer
 * wave turns in towards him. The stone goes still when he logs out. */
static int seal(int ink, int x, int y, int t) {
	if (abs(x) > 102 || abs(y) > 51) return ink;
	int v = y * 2, r = x * x + v * v;
	if (B.whole && r > 2570 && r < 3100) return r > 2800 ? INK_GOLD : INK_WHITE;
	int slit = abs(x + v + (int)(noise((v + 3) >> 3) & 3) - 2);
	if (!B.whole && r < 6200 && slit < 4) return B.gone ? INK_WALL : slit < 2 ? INK_WHITE : INK_FIRE;
	if (r > 2800 && r < 3100 && slit > 10) return B.gone ? INK_LIGHT : INK_GOLD;
	if (r > 2100 && r < 2240 && abs(x) > 6 && abs(y) > 3) return B.gone ? INK_LIGHT : INK_RING;
	if (B.lite || B.gone) return ink;
	return seal_wave(ink, x, v, r, slit, t);
}

static void dot(const GbaWindow *w, const uint8_t *mask, int x, int y, uint32_t c) {
	x -= w->x0;
	y -= w->y0;
	if (x < 0 || y < 0 || x >= w->w || y >= w->h) return;
	int i = y * w->stride + x;
	if (mask && mask[i] != 1 && mask[i] != 3) return;
	uint32_t *p = (w->sky && !w->map[i] ? w->sky : w->map) + i;
	*p = (*p & 0xFF000000u) | c;
}

static void sparks(const GlitchField *f, const GbaWindow *w, const uint8_t *mask, const uint32_t *p) {
	for (int i = 0; i < 54; ++i) {
		unsigned h = noise(i + 1), age = (f->tick / (2 + (h & 3)) + h) & 127;
		int x = ((int)(h >> 8) - f->x / 2 + (int)age / 2) & 255;
		int y = ((int)(h >> 16) - f->y / 2 - (int)age) & 255;
		dot(w, mask, x, y, p[age < 15 || age > 110 ? INK_RIFT : INK_GLINT]);
		if (age > 36 && age < 88) dot(w, mask, x, y + 1, p[INK_FIRE]);
	}
}

/* Bracket the *source* of the borrowed line, not MegaMan. Two pairs of
 * short arcs carry the colour of the slash on the copied face. */
static void draw_bass_signal(const GlitchField *f, const GbaWindow *w, const uint8_t *mask, const uint32_t *p) {
	for (int side = -1; side <= 1; side += 2)
		for (int i = 0; i < 2; ++i) {
			int age = ((int)(f->tick & 31) + i * 16) & 31;
			int radius = 16 + age / 2;
			for (int dy = -9; dy <= 9; ++dy) {
				int x = f->sx + side * (radius - dy * dy / 18);
				int y = f->sy - 23 + dy;
				dot(w, mask, x, y, p[age < 20 ? INK_WHITE : INK_GOLD]);
				dot(w, mask, x + side, y, p[age < 20 ? INK_FIRE : INK_RING]);
			}
		}
}

void bass_field_draw(const GlitchField *f, const GbaWindow *w, const uint8_t *mask, const uint32_t *lut) {
	uint32_t p[INK_COLOURS];
	palette(p, lut);
	if (B.room) {
		int t = (int)(f->tick & 255);
		for (int j = 0; j < w->h; ++j) {
			int y = w->y0 + j;
			for (int k = 0; k < w->w; ++k) {
				int i = j * w->stride + k, x = w->x0 + k;
				int part = mask ? mask[i] : w->map[i] ? 1 : 3;
				if (part == 1) {
					int ink = seal(stone(w->map[i]), x - f->sx, y - f->sy, t);
					w->map[i] = (w->map[i] & 0xFF000000u) | p[ink];
				}
				if (part == 3 || w->sky) {
					uint32_t *bg = (w->sky ? w->sky : w->map) + i;
					int ink = sky(x, y, f);
					*bg = (*bg & 0xFF000000u) | p[ink];
				}
			}
		}
		if (!B.lite && !B.gone) sparks(f, w, mask, p);
	}
	if (B.voice) draw_bass_signal(f, w, mask, p);
}
