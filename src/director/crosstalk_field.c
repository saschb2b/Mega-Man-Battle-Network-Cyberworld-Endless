/* A radio skyline behind the islands. The cut signal takes the place
 * of the bridge's floor, the others travel along its two edges. */
#include "crosstalk_state.h"

#include <stdlib.h>

#include "bn6_fields.h"
#include "director.h"
#include "director_state.h"
#include "gba_layers.h"
#include "gba_tiles.h"
#include "netmap.h"

#define RGB(r,g,b) (0xff000000u | (uint32_t)(b) << 16 | (uint32_t)(g) << 8 | (uint32_t)(r))
#define ICE RGB(79,248,255)
#define ROSE RGB(255,123,223)
#define LIGHT RGB(255,255,210)
#define GOLD RGB(255,196,63)

static struct {
	int x, y, len, scroll, tick;
	bool visible;
	uint8_t mask[EMU_W * EMU_H];
} scene;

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
	emu_read_bytes(0x07000000u, objects, sizeof objects);
	gba_field_mask(&(GbaVideo){ tiles, objects, io, NULL }, scene.mask);
	int wx, wy, px = bn6_player_x(), py = bn6_player_y();
	netmap_world(layer.rooms[0].ax, layer.rooms[0].y, &wx, &wy);
	GbaBg bg = gba_bg(io, 1);
	int sx = camera(bg.hofs, px + py);
	int sy = camera(bg.vofs, (py - px) / 2 - bn6_player_z());
	scene.x = 120 + wx + wy + 16 - sx;
	scene.y = 80 + (wy - wx) / 2 - 8 - sy;
	scene.len = (layer.rooms[0].y - layer.rooms[1].y - layer.rooms[1].h) * 32;
	scene.scroll = (sx - wx - wy + 1024) / 4;
	scene.tick = D.frame;
}

/* A tower's truss and beacon, with two spreading wave fronts. */
static uint32_t tower(int x, int y, int mast, uint32_t behind) {
	int dx = abs(x), ay = abs(y);
	bool live = (scene.tick / 20 + mast) % 4;
	if (dx <= 3 && ay <= 3 && dx + ay <= 4) return dx + ay <= 2 && live ? LIGHT : ROSE;
	if (ay <= 19 && dx >= ay && dx < 29) {
		int r = (scene.tick / 5 + mast * 5) % 11 + 6, d = x * x + y * y;
		if (abs(d - r * r) <= r) return RGB(118, 208, 251);
		if (abs(d - (r + 9) * (r + 9)) <= r + 10) return RGB(73, 126, 202);
	}
	if (y < 0) return behind;
	if (y < 13) return dx < 2 ? RGB(142, 135, 205) : behind;
	if ((y < 17 && dx <= 6) || (y % 30 < 3 && dx <= y / 6 + 4))
		return y % 30 == 0 ? RGB(130, 170, 223) : RGB(59, 71, 145);
	if (dx > y / 6 + 1) return behind;
	if (dx >= y / 6) return x < 0 ? RGB(90, 132, 201) : RGB(65, 77, 156);
	int z = abs((y + 15) % 30 - 15);
	if (abs(dx * 90 - z * y) < 70) return RGB(66, 89, 164);
	return RGB(21, 33, 85);
}

/* Two rows of rooftops move at different speeds behind the nearer
 * transmitters. A star stays in the same part of the sky on a pan. */
static uint32_t sky(int x, int y) {
	int u = x + scene.scroll;
	int band = y / 8;
	uint32_t back = RGB(13 + band * 3, 21 + band * 2, 56 + band * 6);
	unsigned v = (unsigned)(x + scene.scroll / 3) * 15731u + (unsigned)y * 6737u;
	v = (v ^ (v >> 9)) * 0x9E3779B9u;
	if ((v >> 23) == 1) back = (v & 16) ? RGB(137, 183, 237) : RGB(67, 93, 159);
	int far = x + scene.scroll / 2;
	int height = 88 + ((far / 13) * 37 % 47);
	if (y >= height) {
		back = RGB(36, 44, 108);
		if (far % 13 < 2 || y == height) back = RGB(67, 77, 143);
		else if (far % 4 < 2 && y % 6 < 2) back = RGB(81, 103, 167);
	}
	height = 109 + (u / 21 * 23 % 45);
	if (y >= height) {
		back = RGB(16, 29, 71);
		if (u % 21 == 3 || y == height) back = RGB(39, 61, 110);
		else if (u % 5 < 3 && (y - height) % 8 == 3) back = RGB(79, 131, 197);
	}
	int mast = u / 96;
	return tower(u % 96 - 47, y - 28 - (mast * 41) % 65, mast, back);
}

/* Distances along and across the bridge, in the floor's world units. */
static uint32_t deck(int u, int v) {
	int d = abs(v);
	if (d == 15 || d == 16) return LIGHT;
	if (d == 14) return GOLD;
	if (d >= 12) return (u / 8 & 1) ? GOLD : RGB(235, 125, 44);
	if (d == 11 || d == 10) return RGB(114, 59, 56);
	if ((u & 15) == 0) return RGB(216, 112, 62);
	if (((u + d - scene.tick / 2) & 31) < 4 && d < 8) return GOLD;
	return (u / 16 & 1) ? RGB(115, 64, 78) : RGB(94, 55, 81);
}

static uint32_t signals(int u, int v, uint32_t back) {
	int left = scene.len - u;
	int d = abs(v) - (left < 32 ? 22 * left / 32 : 22);
	if (abs(d) > 5) return back;
	uint32_t color = v < 0 ? ICE : ROSE;
	int pos = (2 * scene.tick - (v < 0 ? 0 : 28 * (left < 32 ? left : 32) / 32) + 384) % 96;
	int dist = (pos - u + 384) % 96;
	if (dist < 18 && abs(d) <= (18 - dist) / 4) return dist < 6 ? LIGHT : color;
	if (abs(d) == 1) return v < 0 ? RGB(26, 105, 149) : RGB(125, 62, 153);
	if (d == 0) return color;
	return back;
}

static uint32_t surface(int x, int y, bool space, uint32_t base) {
	int dx = x - scene.x, dy = y - scene.y;
	int u = (dx - 2 * dy + 1024) / 2 - 512, v = dx - u;
	bool span = u >= 0 && u < scene.len;
	bool deck_here = span && abs(v) <= 16;
	uint32_t c = space || (span && v >= -18 && v <= 27) ? sky(x, y) : base;
	if (CT.chosen < 0 || u >= CT.built) {
		if (span && abs(v) <= 22 && (u & 15) < 5 && (v == 0 || abs(v) == 12))
			return v < 0 ? ICE : v > 0 ? ROSE : GOLD;
		return c;
	}
	if (span && CT.built - u <= 5 && abs(v) <= 16) return LIGHT;
	if (deck_here) c = deck(u, v);
	if (span && v > 16 && v <= 20) c = v == 20 ? RGB(230, 115, 64) : RGB(114, 55, 66);
	if (span && abs(v) < 29) {
		if (abs(v) >= 17 && ((CT.ping && abs(u - (64 - CT.ping) * 4) < 5) || (CT.echo && abs(u - (64 - CT.echo) * 4) < 5))) return LIGHT;
		return signals(u, v, c);
	}
	return c;
}

void director_radio_frame(uint32_t *pixels) {
	if (!scene.visible || !CT.here) return;
	int cover = director_cover();
	if (cover != COVER_NONE && cover != COVER_CHAT && cover != COVER_CARD) return;
	for (int y = 0; y < EMU_H; ++y) {
		for (int x = 0; x < EMU_W; ++x) {
			int k = y * EMU_W + x;
			int m = scene.mask[k];
			if (m == 1 || m == 3) pixels[k] = surface(x, y, m == 3, pixels[k]);
		}
	}
}
