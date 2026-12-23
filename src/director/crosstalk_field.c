/* Moving radio emblems in the void. Conductors follow the map's
 * actual walkways, masked beneath the player, objects and HUD. */
#include "crosstalk_state.h"

#include <stdlib.h>
#include <string.h>

#include "bn6_fields.h"
#include "director.h"
#include "director_state.h"
#include "gba_layers.h"
#include "gba_tiles.h"
#include "net_crosstalk.h"
#include "netmap.h"
#include "picture_ink.h"
#include "platform.h"

#define RGB(r,g,b) picture_ink(0xff000000u | (uint32_t)(b) << 16 | (uint32_t)(g) << 8 | (uint32_t)(r))
#define ICE RGB(79,248,255)
#define ROSE RGB(255,123,223)
#define LIGHT RGB(255,255,210)
#define GOLD RGB(255,196,63)

enum { SKY_W = 128 };
enum { FLOOR = 1, VOID = 3 };   /* gba_field_mask's */
static struct {
	int x, y, len, tick;   /* the bridge's foot on the frame, its length, the clock */
	_Alignas(4) uint8_t mask[EMU_W * EMU_H];
	bool visible;
	int sky_phase;
	PictureInk sky_tile[64][SKY_W + 4];   /* (its first four columns again at the end) */
} scene = { .sky_phase = -1 };

void radio_field_reset(void) { scene.visible = false; }

static int camera(unsigned scroll, int point) {
	return point + (int)((scroll - (unsigned)point + 128u) & 255u) - 128;
}

void radio_field_update(void) {
	uint8_t io[32], objects[1024];
	const uint8_t *tiles = emu_memory(0x06000000u, 0x18000);
	scene.visible = tiles != NULL;
	if (!scene.visible) return;
	emu_read_bytes(0x04000000u, io, sizeof io);
	if (!P.skip_present || P.blend) {
		emu_read_bytes(0x07000000u, objects, sizeof objects);
		gba_field_mask(&(GbaVideo){ tiles, objects, io, NULL }, scene.mask);
	}
	int wx, wy, px = bn6_player_x(), py = bn6_player_y();
	netmap_world(layer.rooms[CT_BANK].ax, layer.rooms[CT_BANK].y, &wx, &wy);
	GbaBg bg = gba_bg(io, 1);
	int sx = camera(bg.hofs, px + py);
	int sy = camera(bg.vofs, (py - px) / 2 - bn6_player_z());
	scene.x = 120 + wx + wy + 16 - sx;
	scene.y = 80 + (wy - wx) / 2 - 8 - sy;
	scene.len = (layer.rooms[CT_BANK].y - layer.rooms[CT_EXIT].y - layer.rooms[CT_EXIT].h) * 32;
	/* Raise the span on the approach, when it is in view. */
	if (CT.relays == 3 && CT.built < 256 && (CT.built || (px >= wx - 32 && abs(py - wy) < 48))) CT.built += 4;
	scene.tick = D.frame % 2304;
	for (int i = 0; i < 5; ++i) {
		int x, y;
		if (i < 3) radio_pad(i, &x, &y);
		else { x = layer.rooms[CT_WEST + i - 3].ax; y = layer.rooms[CT_WEST + i - 3].ay; }
		netmap_world(x, y, &wx, &wy);
		CT.sx[i] = 120 + wx + wy - sx;
		CT.sy[i] = 80 + (wy - wx) / 2 - sy;
	}
}

/* Staggered repeat like the moving net backdrops. A pair of columns
 * fills a 128 by 64 repeat. Each packet lights the three arcs in turn. */
static PictureInk sky_texel(int u, int ty, int phase) {
	int v = (ty - (u >> 6) * 32) & 63;
	int dx = abs((u & 63) - 32), dy = abs(v - 32);
	int r = dx * dx + dy * dy;
	PictureInk dark = RGB(13, 14, 69);
	if (dx > 22 || dy > 21) return dark;
	if (dy <= 3 && dx >= 17) {
		if (dx + dy > 23) return dark;
		return dx == 18 || dy == 3 ? RGB(50, 55, 169) : RGB(80, 119, 231);
	}
	if (r > 400) return dark;
	if (r > 355) return dx + dy < 25 ? RGB(50, 69, 183) : dark;
	if (r > 305) return dark;
	if (r > 250) return v < 32 ? RGB(54, 57, 178) : RGB(39, 39, 141);
	PictureInk inside = RGB(26, 28, 109);
	int up = 40 - v;
	if (up * up + dx * dx <= 6) return RGB(118, 181, 255);
	if (up < 4 || dx > up) return inside;
	int rr = up * up + dx * dx;
	int arc = rr >= 25 && rr < 56 ? 1 : rr >= 81 && rr < 144 ? 2 : rr >= 196 && rr < 272 ? 3 : 0;
	if (!arc) return inside;
	int step = (phase + (u >> 6) * 2) % 6;
	return arc <= step ? RGB(72, 131, 244) : RGB(49, 56, 170);
}

static void sky_cache_update(void) {
	int phase = (scene.tick / 12) % 6;
	if (phase == scene.sky_phase) return;
	scene.sky_phase = phase;
	for (int ty = 0; ty < 64; ++ty)
		for (int u = 0; u < SKY_W + 4; ++u) scene.sky_tile[ty][u] = sky_texel(u & (SKY_W - 1), ty, phase);
}

/* Rings of light in the three floor panels. The field mask keeps the
 * player and the native sprites in front of the light. */
static PictureInk pad(int i, int a, int b, PictureInk base) {
	int radius = a * a + b * b;
	if (radius > 210) return base;
	int lane = CT.cursor < 0 ? 0 : i - CT.cursor;
	if (lane < 0) lane += 3;
	PictureInk hi = lane == 1 ? ICE : lane == 2 ? ROSE : GOLD;
	if (radius > 168) return RGB(40, 50, 105);
	if (radius > 104) return ((a + b + scene.tick / 2) & 31) < 6 ? LIGHT : hi;
	if (radius < 26) return i == CT.cursor ? LIGHT : hi;
	return RGB(53, 65, 138);
}

static PictureInk line_ink(int line, int u, int v, int d, PictureInk base) {
	if (line == CT_LOOP) {
		if (!CT.relays || CT.relays == 3)
			return !d && ((u - v) & 7) < 5 ? RGB(80, 120, 171) : base;
		line = CT.relays == 1 ? CT_PINK : CT_CYAN;
	}
	if (d == 3) return RGB(63, 81, 153);
	if (d == 2 || CT.chosen < 0 || (line == CT_GOLD && CT.relays != 3)) return RGB(29, 48, 101);
	int t = u - v + scene.tick * 2 * ((1 << line) & CT.relays ? -1 : 1) + 6144;
	if (t >= 0) {
		unsigned n = (unsigned)t;
		if ((n & 15u) < 8u) {
			unsigned q = n >> 4;
			if (q == ((q * 43691u) >> 17) * 3u) return LIGHT;
		}
	} else if (t % 48 < 8) return LIGHT;
	return line == CT_CYAN ? RGB(0, 232, 255) : line == CT_PINK ? RGB(255, 92, 175) : GOLD;
}

/* A panel with a line, and a pixel (a, b) from its centre. In visiting
 * order the floor carries a blue and a pink line out, then carries both
 * back to the central switch. The bridge feed is dark until the two relays
 * have answered. */
static PictureInk trace(int tile, bool hub, int a, int b, int u, int v, PictureInk base) {
	bool across = tile & (a < 0 ? 4 : 1), along = tile & (b < 0 ? 8 : 2);
	int d = across ? abs(b) : 99;
	if (along && abs(a) < d) d = abs(a);
	if (d > 3) return base;
	int line = hub ? a < 0 && abs(a) > b ? CT_GOLD : b > a ? CT_CYAN : CT_PINK : tile >> 4;
	return line_ink(line, u, v, d, base);
}

/* Distances along and across the bridge, in the floor's world units. */
static PictureInk deck(int u, int v) {
	int d = abs(v);
	if (d == 15 || d == 16) return LIGHT;
	if (d == 14) return GOLD;
	if (d >= 12) return (u / 8 & 1) ? GOLD : RGB(235, 125, 44);
	if (d == 11 || d == 10) return RGB(114, 59, 56);
	if ((u & 15) == 0) return RGB(216, 112, 62);
	if (((u + d - scene.tick / 2) & 31) < 4 && d < 8) return GOLD;
	return (u / 16 & 1) ? RGB(115, 64, 78) : RGB(94, 55, 81);
}

static unsigned mod96(unsigned n) {
	unsigned q = n >> 5;
	return (q - ((q * 43691u) >> 17) * 3u) * 32u + (n & 31u);
}

static PictureInk signals(int u, int v, PictureInk back) {
	int left = scene.len - u;
	int d = abs(v) - (left < 32 ? (22 * left) >> 5 : 22);
	if (abs(d) > 5) return back;
	PictureInk color = v < 0 ? ICE : ROSE;
	int pos = (int)mod96((unsigned)(2 * scene.tick - (v < 0 ? 0 : (28 * (left < 32 ? left : 32)) >> 5) + 384));
	int dist = (pos - u + 384) >= 0 ? (int)mod96((unsigned)(pos - u + 384)) : (pos - u + 384) % 96;
	if (dist < 18 && abs(d) <= (18 - dist) / 4) return dist < 6 ? LIGHT : color;
	if (abs(d) == 1) return v < 0 ? RGB(26, 105, 149) : RGB(125, 62, 153);
	if (d == 0) return color;
	return back;
}

/* Within the span, the dotted lines give way to the rising deck and
 * the two signals along its rails. */
static PictureInk bridge(int u, int v, PictureInk back) {
	int d = abs(v);
	if (CT.relays != 3 || u >= CT.built) {
		if ((u & 15) < 5 && (v == 0 || d == 12))
			return v < 0 ? ICE : v > 0 ? ROSE : GOLD;
		return back;
	}
	if (d <= 16) {
		if (CT.built - u <= 5) return LIGHT;
		back = deck(u, v);
	} else {
		if (v > 16 && v <= 20) back = v == 20 ? RGB(230, 115, 64) : RGB(114, 55, 66);
	}
	return signals(u, v, back);
}

/* The floor's place (u, v), u along the bridge and v across it, shows
 * u + v pixels right of the bridge's foot and (u + v) / 2 - u below it: one
 * pixel for each. So what is drawn on the floor is drawn along v, from
 * `from` to `to` or as much of it as the frame has. */
typedef struct { int u, from, to; } Strip;

static Strip strip_at(int u, int from, int to) {
	int left = -scene.x - u, top = u - 2 * scene.y;   /* the v of the frame's first column, and of its first row */
	if (from < left) from = left;
	if (from < top) from = top;
	if (to > left + EMU_W - 1) to = left + EMU_W - 1;
	if (to > top + 2 * EMU_H - 1) to = top + 2 * EMU_H - 1;
	return (Strip){ u, from, to };
}

static int pixel_at(int u, int v) { return (scene.y + ((u + v) >> 1) - u) * EMU_W + scene.x + u + v; }

/* The three pads, while a line is still to choose */
static void draw_pad(PictureInk *px, int i, int u0, int v0) {
	for (int b = -14; b <= 14; ++b) {
		Strip s = strip_at(u0 - b, v0 - 14, v0 + 14);
		for (int v = s.from; v <= s.to; ++v) {
			int at = pixel_at(s.u, v);
			if (scene.mask[at] == FLOOR) px[at] = pad(i, v - v0, b, px[at]);
		}
	}
}

/* A panel's arms of a line, seven pixels wide, no pixel beside them asked for */
static void draw_line(PictureInk *px, int tile, bool hub, int u0, int v0) {
	for (int b = -15; b <= 16; ++b) {
		bool along = tile & (b < 0 ? 8 : 2), across = abs(b) <= 3;
		int from = across && (tile & 4) ? -16 : along ? -3 : 0, to = across && (tile & 1) ? 15 : along ? 3 : -1;
		Strip s = strip_at(u0 - b, v0 + from, v0 + to);
		for (int v = s.from; v <= s.to; ++v) {
			int at = pixel_at(s.u, v);
			if (scene.mask[at] == FLOOR) px[at] = trace(tile, hub, v - v0, b, s.u, v, px[at]);
		}
	}
}

static void floor_lines(PictureInk *px) {
	const Room *bank = &layer.rooms[CT_BANK], *hub = &layer.rooms[CT_HUB];
	for (int y = 0; y < MAP_H; ++y)
		for (int x = 0; x < MAP_W; ++x) {
			bool choice = CT.chosen < 0 && x + y == 66 && x >= 32 && x <= 34;
			if (!ct_tracks[y][x] && !choice) continue;
			/* (its centre, and whether its 64 by 32 pixels touch the frame) */
			int u = (bank->y - 1 - y) * 32 + 16, v = (x - bank->ax) * 32;
			int right = scene.x + u + v, down = scene.y + (v - u) / 2;
			if (right < -32 || right > EMU_W + 32 || down < -17 || down > EMU_H + 17) continue;
			if (choice) draw_pad(px, x - 32, u, v);
			else draw_line(px, ct_tracks[y][x], x == hub->ax && y == hub->ay, u, v);
		}
}

/* The bridge over the void, and over the edge of the floor it lands on */
static void draw_bridge(PictureInk *px, int sky_at, int down) {
	for (int u = 0; u < scene.len; ++u) {
		Strip s = strip_at(u, -28, 28);
		for (int v = s.from; v <= s.to; ++v) {
			int at = pixel_at(u, v), m = scene.mask[at];
			if (m != VOID && (m != FLOOR || v < -18 || v > 27)) continue;
			int x = scene.x + u + v, y = scene.y + ((u + v) >> 1) - u;
			px[at] = bridge(u, v, scene.sky_tile[(y + down) & 63][(x + sky_at) & (SKY_W - 1)]);
		}
	}
}

/* The void: the sky, the mask asked four pixels at a time */
static void draw_sky(PictureInk *px, int sky_at, int down) {
	const uint8_t *mask = scene.mask;
	for (int y = 0; y < EMU_H; ++y) {
		const PictureInk *sky = scene.sky_tile[(y + down) & 63];
		for (int x = 0; x < EMU_W; x += 4, px += 4, mask += 4) {
			uint32_t other;
			memcpy(&other, __builtin_assume_aligned(mask, 4), sizeof other);
			other ^= VOID * 0x01010101u;   /* (a byte of 0 for each pixel of the void) */
			const PictureInk *from = sky + ((x + sky_at) & (SKY_W - 1));
			if (!other) { px[0] = from[0]; px[1] = from[1]; px[2] = from[2]; px[3] = from[3]; }
			else if ((other - 0x01010101u) & ~other & 0x80808080u)
				for (int i = 0; i < 4; ++i) if (!(other >> 8 * i & 0xFFu)) px[i] = from[i];
		}
	}
}

void director_radio_frame(void) {
	if (!scene.visible || !CT.here) return;
	int cover = director_cover();
	if (cover != COVER_NONE && cover != COVER_CHAT && cover != COVER_CARD) return;
	sky_cache_update();
	PictureInk *px = emu_picture_inks();
	int sky_at = -(scene.tick >> 1), down = scene.tick >> 2;
	draw_sky(px, sky_at, down);
	floor_lines(px);
	draw_bridge(px, sky_at, down);
}
