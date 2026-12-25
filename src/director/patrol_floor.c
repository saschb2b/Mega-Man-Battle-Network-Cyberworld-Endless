/* patrol_floor.h. BN6 owns MegaMan, his steps and the camera. Read them
 * once the frame is made, and only ever move him out of somebody. */
#include "patrol_floor.h"

#include <stdlib.h>
#include <string.h>
#include "bn6_fields.h"
#include "cafe_game.h"
#include "emu.h"
#include "gba_layers.h"
#include "gba_tiles.h"
#include "gfx.h"
#include "netmap.h"
#include "platform.h"
#include "voxel_ours.h"

enum { APART = 13, STEP = 3 };          /* between two pairs of feet, and his most a frame, world units */
enum { HALF_W = 18, TALL = 42, SOLE = 7 };   /* his sprite about his feet, pixels */

static struct {
	SDL_Point me, eye;      /* his feet on the picture; the camera, from world (0, 0) */
	SDL_Point now, was;     /* where he stands in the world, and stood a frame ago */
	bool open;              /* those on this floor are being drawn */
	bool behind, waiting;   /* somebody stands behind him; his pixels still to come */
	int alpha, mosaic;      /* what BN6's fade leaves of the picture, and its blocks */
	uint8_t mask[EMU_W * EMU_H];
} S;

static int camera(unsigned scroll, int point) {
	return point + (int)((scroll - (unsigned)point + 128u) & 255u) - 128;
}

void patrol_floor_frame(int away) {
	uint8_t io[0x4E];
	emu_read_bytes(0x04000000u, io, sizeof io);
	GbaBg bg = gba_bg(io, 1);
	int gone = emu_read16(BN6_FADE_LEVEL);
	S.alpha = 255 * (256 - SDL_min(SDL_max(gone, away), 256)) / 256;
	S.mosaic = SDL_max(io[0x4D] & 15, away / 16) + 1;
	int x = bn6_player_x(), y = bn6_player_y();
	int u = x + y, v = (y - x) / 2 - bn6_player_z();
	S.eye = (SDL_Point){ 120 - camera(bg.hofs, u), 80 - camera(bg.vofs, v) };
	S.me = (SDL_Point){ S.eye.x + u, S.eye.y + v };
	S.was = S.now;
	S.now = (SDL_Point){ x, y };
	S.behind = false;
}

SDL_Point patrol_floor_at(SDL_Point w, int z) {
	return (SDL_Point){ S.eye.x + w.x + w.y, S.eye.y + (w.y - w.x) / 2 - z };
}

SDL_Point patrol_floor_megaman(void) { return S.me; }

static int root(int n) {
	int r = 0;
	while ((r + 1) * (r + 1) <= n) ++r;
	return r;
}

static int step(int d) { return d > STEP ? STEP : d < -STEP ? -STEP : d; }

static void put(SDL_Point to) {
	uint32_t fx = emu_read32(BN6_PLAYER_X) & 0xFFFFu, fy = emu_read32(BN6_PLAYER_Y) & 0xFFFFu;
	emu_write32(BN6_PLAYER_X, (uint32_t)to.x << 16 | fx);
	emu_write32(BN6_PLAYER_Y, (uint32_t)to.y << 16 | fy);
	emu_write32(BN6_PLAYER_NEXT_X, (uint32_t)to.x << 16 | fx);
	emu_write32(BN6_PLAYER_NEXT_Y, (uint32_t)to.y << 16 | fy);
	S.now = to;
}

/* Out along the line between their feet, as BN6's own Navis turn him
 * aside. With no floor out there he stays where he stood. */
static void aside(SDL_Point who) {
	int dx = S.now.x - who.x, dy = S.now.y - who.y, d = dx * dx + dy * dy;
	if (d >= APART * APART) return;
	if (!d) d = dx = 1;
	int far = root(d);
	SDL_Point to = { S.now.x + step(dx * APART / far - dx), S.now.y + step(dy * APART / far - dy) };
	if (netmap_floor_cell(to.x >> 3, to.y >> 3, bn6_player_z() > 0)) put(to);
	else if (abs(S.now.x - S.was.x) + abs(S.now.y - S.was.y) <= 2 * STEP) put(S.was);
}

/* ---- the ways past them ---- */

enum { SPAN = 48 };                     /* the floor around him, in cells of 8 world units */

static bool taken(int x, int y, const SDL_Point *world, int n) {
	for (int i = 0; i < n; ++i) {
		int dx = world[i].x - x, dy = world[i].y - y;
		if (dx * dx + dy * dy < APART * APART) return true;
	}
	return false;
}

/* How many cells he can walk to past `n` people, and how many of those
 * the `m` first of them would stand on */
static int walk(SDL_Point from, int level, const SDL_Point *world, int n, int m, int *under) {
	static const int way[][2] = { { 1, 0 }, { -1, 0 }, { 0, 1 }, { 0, -1 } };
	static uint8_t seen[SPAN][SPAN];
	static uint16_t queue[SPAN * SPAN];
	int x0 = (from.x >> 3) - SPAN / 2, y0 = (from.y >> 3) - SPAN / 2, count = 1;
	memset(seen, 0, sizeof seen);
	seen[SPAN / 2][SPAN / 2] = 1;
	queue[0] = SPAN / 2 * SPAN + SPAN / 2;
	*under = 0;
	for (int k = 0; k < count; ++k) {
		int x = queue[k] % SPAN, y = queue[k] / SPAN;
		*under += taken(8 * (x0 + x) + 4, 8 * (y0 + y) + 4, world, m);
		for (int d = 0; d < 4; ++d) {
			int u = x + way[d][0], v = y + way[d][1];
			if (u < 0 || v < 0 || u >= SPAN || v >= SPAN || seen[v][u]) continue;
			seen[v][u] = 1;
			if (netmap_floor_cell(x0 + u, y0 + v, level) && !taken(8 * (x0 + u) + 4, 8 * (y0 + v) + 4, world, n))
				queue[count++] = (uint16_t)(v * SPAN + u);
		}
	}
	return count;
}

/* (a corner's tip behind somebody is no way) */
bool patrol_floor_ways(const SDL_Point *world, int n, SDL_Point from, int level) {
	enum { TIP = 12 };
	int under, none, all = walk(from, level, world, 0, n, &under);
	return walk(from, level, world, n, 0, &none) + under + TIP >= all;
}

/* His own sprites are the ones whole within his figure's box. Pads and
 * the blob at his feet lie on the floor and stay there. */
static void own_pixels(void) {
	const uint8_t *vram = emu_memory(0x06000000u, 0x18000);
	if (!vram) { S.behind = false; return; }
	uint8_t oam[1024], io[0x60], want[GBA_OBJS] = { 0 }, drew[GBA_OBJS];
	emu_read_bytes(0x07000000u, oam, sizeof oam);
	emu_read_bytes(0x04000000u, io, sizeof io);
	GbaVideo v = { vram, oam, io, NULL };
	GbaBox box[GBA_OBJS];
	gba_obj_boxes(&v, box);
	for (int n = 0; n < GBA_OBJS; ++n) {
		const GbaBox *b = &box[n];
		want[n] = b->w && b->prio < 3 && b->x >= S.me.x - HALF_W && b->x + b->w <= S.me.x + HALF_W &&
			b->y >= S.me.y - TALL && b->y + b->h <= S.me.y + SOLE;
	}
	gba_obj_pixels(&v, want, S.mask, drew);
}

void patrol_floor_stand(const SDL_Point *world, int n, int z, bool solid) {
	for (int i = 0; i < n; ++i) {
		if (solid) aside(world[i]);
		SDL_Point p = patrol_floor_at(world[i], z);
		if (p.y < S.me.y && S.me.y - p.y < TALL && abs(p.x - S.me.x) < 2 * HALF_W + 8) S.behind = true;
	}
	if (S.behind && (!P.skip_present || P.blend)) own_pixels();
}

void patrol_floor_open(void) {
	S.open = true;
	S.waiting = S.behind;
	gfx_obj_alpha = S.alpha;
	gfx_obj_mosaic = S.mosaic;
}

void patrol_floor_row(int feet) {
	if (!S.waiting || feet < S.me.y) return;
	S.waiting = false;
	SDL_Rect him = { S.me.x - HALF_W, S.me.y - TALL, 2 * HALF_W, TALL + SOLE };
	emu_picture_front(P.core_x, P.core_y, &him, S.mask);
}

void patrol_floor_close(void) {
	patrol_floor_row(EMU_H * 2);
	S.open = false;
	gfx_obj_alpha = 255;
	gfx_obj_mosaic = 0;
}

void patrol_floor_under(Sprite *s, int anim, int frame, bool flip, int fx, SDL_Point feet, int hop) {
	enum { BLOB_W = 18 };
	if (S.open && voxel_ours_stands(&(VoxelFigure){ s, anim, frame, flip, fx, hop, BLOB_W }, feet)) return;
	cafe_blob(feet.x, feet.y);
}
