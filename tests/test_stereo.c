#include "test_stereo.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

#include "gba_layers.h"
#include "stereo.h"
#include "stereo_battle.h"

static int failures;
#define CHECK(cond, ...) do { if (!(cond)) { ++failures; printf("FAIL %s:%d: ", __FILE__, __LINE__); printf(__VA_ARGS__); printf("\n"); } } while (0)

static uint8_t vram[0x18000], oam[0x400], io[0x60];

static void put16(uint8_t *p, unsigned at, unsigned v) { p[at] = (uint8_t)v; p[at + 1] = (uint8_t)(v >> 8); }

/* BG1 (the map) full of tile 1; sprite 0 a 16x16 at (100, 60), standing;
 * sprite 1 an 8x8 at (4, 2), in the HP's corner; BG0 (the HUD) one tile at
 * the screen's (0, 152) */
static void video_make(void) {
	memset(vram, 0, sizeof vram);
	memset(io, 0, sizeof io);
	for (unsigned n = 0; n < 128; ++n) put16(oam, n * 8, 0x0200);
	put16(io, 0x00, 0x1340);   /* mode 0, BG0, BG1 and the sprites, their tiles in a row */
	put16(io, 0x08, 0x0A00);   /* BG0: priority 0, its tiles at 0, its map at 0x5000 */
	put16(io, 0x0A, 0x0802);   /* BG1: priority 2, its map at 0x4000 */
	memset(vram + 32, 0x11, 32);
	for (unsigned t = 0; t < 32 * 32; ++t) put16(vram, 0x4000 + t * 2, 1);
	put16(vram, 0x5000 + (19 * 32 + 0) * 2, 1);
	put16(oam, 0, 60);
	put16(oam, 2, 100 | 1 << 14);
	put16(oam, 4, 2 | 1 << 10);
	put16(oam, 8, 2);
	put16(oam, 10, 4);
	put16(oam, 12, 2 | 1 << 10);
}

static void test_flat(void) {
	static StereoFlat f;
	video_make();
	GbaVideo v = { vram, oam, io, NULL };
	stereo_flat(&v, 0, &f);
	CHECK(f.nrects == 1 && f.rect[0].x0 == 4 && f.rect[0].y0 == 2 && f.rect[0].x1 == 12 && f.rect[0].y1 == 10, "stereo: the HP's corner one flat box, the sprite standing none: %d",
		f.nrects);
	CHECK(f.cell[19][0] && !f.cell[19][1] && !f.cell[7][12], "stereo: BG0's tile one flat cell");
	/* (in a battle the top rows' sprites are the HUD's; with a chat box open, its rows') */
	put16(oam, 0, 10);
	stereo_flat(&v, -40, &f);
	CHECK(f.nrects == 2, "stereo: a sprite in a battle's top rows is flat: %d", f.nrects);
	put16(oam, 0, 100);
	stereo_flat(&v, 96, &f);
	CHECK(f.nrects == 2 && f.rect[0].y0 == 100, "stereo: a sprite in an open chat box's rows is flat");
	/* (BG3 in front of the map, a battle's Custom screen, flat where it has a pixel) */
	put16(io, 0x00, 0x1B40);
	put16(io, 0x0E, 0x0C01);   /* BG3: priority 1, its map at 0x6000 */
	put16(vram, 0x6000 + (5 * 32 + 3) * 2, 1);
	stereo_flat(&v, 0, &f);
	CHECK(f.cell[5][3] && !f.cell[5][4], "stereo: BG3 in front flat where it has a tile");
}

/* A flake in front of the map and one over the HUD, scrolled by part of
 * a tile. The same tile wraps across the left edge, flipped. */
static void test_snow(void) {
	static uint8_t pal[0x400], part[STEREO_N];
	static uint32_t picture[STEREO_N], eye[2][STEREO_N];
	static StereoSnow snow;
	static StereoFlat flat;
	static StereoBodies bodies;
	video_make();
	GbaVideo v = { vram, oam, io, pal };
	CHECK(!stereo_snow_read(&v, &snow), "snow: off indoors");
	put16(io, 0, 0x1B40);
	put16(io, 0x0E, 0x0C01);
	put16(io, 0x1C, 259);
	put16(io, 0x1E, 2);
	vram[64] = 3;
	put16(pal, (16 + 3) * 2, 0x7FFF);
	put16(vram, 0x6000 + (7 * 32 + 11) * 2, 0x1002);
	put16(vram, 0x6000 + (7 * 32 + 0) * 2, 0x1402);
	put16(vram, 0x6000 + (1 * 32 + 1) * 2, 0x1002);
	int n = stereo_snow_read(&v, &snow);
	CHECK(n == 3 && snow.tiles == 2, "snow: two tiles shared by three positions, got %d", n);
	stereo_flat(&v, 0, &flat);
	CHECK(stereo_flat_at(&flat, 85, 54), "snow: the old HUD test flattens the pavement");
	io[1] &= (uint8_t)~8u;
	stereo_flat(&v, 0, &flat);
	CHECK(!stereo_flat_at(&flat, 85, 54), "snow: the pavement stays in depth");
	for (int i = 0; i < STEREO_N; ++i) picture[i] = 0xFF000000u | (uint32_t)i;
	StereoPicture p = { picture, part, &flat, &bodies, false };
	int at = 54 * STEREO_W + 85;
	for (int e = 0; e < 2; ++e) {
		stereo_compose(&p, e ? 1 : -1, 10.0f, 1, eye[e]);
		stereo_snow_over(&snow, n, &flat, 1, eye[e]);
		CHECK(eye[e][at] == 0xFFFFFFFFu && eye[e][54 * STEREO_W + 4] == 0xFFFFFFFFu, "snow: both eyes at the same pixels");
		CHECK(eye[e][6 * STEREO_W + 5] == picture[6 * STEREO_W + 5], "snow: the PET stays in front");
	}
	CHECK(eye[0][at + 1] != eye[1][at + 1], "snow: the clear pixel beside the flake still has parallax");
}

static void test_rows(void) {
	static StereoFlat f;
	video_make();
	stereo_flat(&(GbaVideo){ vram, oam, io, NULL }, 0, &f);
	StereoRow r;
	stereo_row(&f, 5, &r);
	CHECK(r.n == 3 && r.x[0] == 0 && !r.flat[0] && r.x[1] == 4 && r.flat[1] && r.x[2] == 12 && !r.flat[2], "stereo: row 5 the world, the HP's box, the world: %d spans", r.n);
	stereo_row(&f, 155, &r);
	CHECK(r.n == 2 && r.flat[0] && r.x[1] == 8 && !r.flat[1], "stereo: row 155 BG0's cell, then the world");
	stereo_row(&f, 80, &r);
	CHECK(r.n == 1 && !r.flat[0], "stereo: row 80 the world's whole");
	/* (past the spans a row may have, the rest flat) */
	memset(&f, 0, sizeof f);
	for (int c = 0; c < 30; c += 2) f.cell[0][c] = 1;
	stereo_row(&f, 0, &r);
	CHECK(r.n == STEREO_SPANS && r.flat[STEREO_SPANS - 1], "stereo: a row of many spans ends flat");
}

static void test_depth(void) {
	CHECK(stereo_depth(STEREO_H - 1) == 0.0f && stereo_depth(0) == 1.0f, "stereo: the last row 0, the first 1");
	bool behind = true;
	for (int y = 0; y < STEREO_H; ++y) behind = behind && stereo_sky_depth(y) >= stereo_map_depth(y) + 0.2f;
	CHECK(stereo_map_depth(STEREO_H - 1) == 0.0f && stereo_map_depth(0) > stereo_map_depth(80) && behind, "stereo: the map tilted back from the screen, the background behind it at every row");
	CHECK(stereo_shift(-1, 10.0f, stereo_sky_depth(0)) == -5.0f && stereo_shift(1, 10.0f, stereo_sky_depth(STEREO_H - 1)) == 2.5f, "stereo: the background tilted, 5 each way at the top, 2.5 at the foot");
	StereoBox b = { 100, 60, 116, 76 };
	CHECK(stereo_body_depth(&b) == stereo_map_depth(75), "stereo: a body at the map's depth at its feet");
}

static void test_sprites(void) {
	static uint8_t mask[STEREO_N];
	StereoBodies bodies;
	video_make();
	GbaVideo v = { vram, oam, io, NULL };
	/* (sprite 2 an 8x8 touching sprite 0's right side; sprite 3 one of priority 3, lying; sprite 4 a blended one) */
	memset(vram + 0x10000 + 2 * 32, 0x33, 32 * 4);
	put16(oam, 16, 64);
	put16(oam, 18, 116);
	put16(oam, 20, 2 | 1 << 10);
	put16(oam, 24, 120);
	put16(oam, 26, 20);
	put16(oam, 28, 2 | 3 << 10);
	put16(oam, 32, 120 | 1 << 10);
	put16(oam, 34, 60);
	put16(oam, 36, 2 | 1 << 10);
	stereo_sprites(&v, 0, NULL, mask, &bodies);
	CHECK(mask[70 * STEREO_W + 105] && mask[66 * STEREO_W + 118], "stereo: the standing sprites' pixels marked");
	CHECK(!mask[3 * STEREO_W + 5], "stereo: the HP's corner not a body");
	CHECK(!mask[122 * STEREO_W + 22] && !mask[122 * STEREO_W + 62], "stereo: a lying sprite and a blended one not bodies");
	CHECK(bodies.n == 1 && bodies.box[0].x0 == 100 && bodies.box[0].y0 == 60 && bodies.box[0].x1 == 124 && bodies.box[0].y1 == 76,
		"stereo: two touching sprites one body: %d, (%d, %d)-(%d, %d)", bodies.n, bodies.box[0].x0, bodies.box[0].y0, bodies.box[0].x1, bodies.box[0].y1);
}

/* A 256-colour sprite on the last 32-byte slot. The fast mask and
 * the pixels recovered behind another body must agree across the edge. */
static void test_sprite_wrap(void) {
	static uint8_t mask[STEREO_N], indices[STEREO_N];
	uint8_t want[GBA_OBJS] = { 7 }, drew[GBA_OBJS];
	bool covered[256] = { [7] = true };
	video_make();
	GbaVideo v = { vram, oam, io, NULL };
	put16(oam, 0, 60 | 0x2000);
	put16(oam, 2, 100);
	put16(oam, 4, 1023);
	vram[0x17FFF] = 3;
	vram[0x10000] = 5;
	int at = 60 * STEREO_W + 100;
	gba_obj_pixels(&v, want, mask, drew);
	memset(indices, 0, sizeof indices);
	GbaBox b = gba_obj_covered(&v, 0, mask, covered, indices);
	CHECK(b.y == 63 && b.h == 2 && indices[at + 3 * STEREO_W + 7] == 3 && indices[at + 4 * STEREO_W] == 5,
		"stereo: the lower half of an odd 8-bit tile wraps to the start of sprite memory");
	/* 2D aligns the first tile to 1022, with tile 992 to its right. */
	put16(io, 0, 0x1300);
	put16(oam, 2, 100 | (1 << 14));
	vram[0x10000 + 992 * 32] = 9;
	gba_obj_pixels(&v, want, mask, drew);
	memset(indices, 0, sizeof indices);
	b = gba_obj_covered(&v, 0, mask, covered, indices);
	CHECK(b.x == 107 && b.w == 2 && b.h == 9 && indices[at + 8] == 9 && indices[at + 7 * STEREO_W + 7] == 3 && indices[at + 8 * STEREO_W + 8] == 5,
		"stereo: 2D sprite columns and rows wrap independently");
}

/* Dialogue box (240 BG0 cells) and battle Custom screen (328 BG0/BG3 cells)
 * stay in 3D, while a full-screen result overlay (>= 400 cells) stays flat;
 * HUD sprites over flat cells stay flat, hidden bodies behind them drop out,
 * and partially occluded bodies clip cleanly without lifting HUD pixels */
static void test_overlays(void) {
	static StereoFlat f;
	static uint8_t mask[STEREO_N];
	StereoBodies bodies;
	video_make();
	memset(vram + 0x10000 + 2 * 32, 0x33, 32 * 4);
	GbaVideo v = { vram, oam, io, NULL };
	/* (1. dialogue box on BG0 rows 12..19: 240 cells, chat sprite prio 0 inside it, NPC prio 2 partly behind it) */
	for (unsigned cy = 12; cy < 20; ++cy)
		for (unsigned cx = 0; cx < 30; ++cx) put16(vram, 0x5000 + (cy * 32 + cx) * 2, 1);
	put16(oam, 16, 108);
	put16(oam, 18, 51);
	put16(oam, 20, 2 | 0 << 10);   /* chat text sprite, prio 0 */
	put16(oam, 24, 88);
	put16(oam, 26, 140 | 1 << 14); /* 16x16 NPC, y=88..104, prio 2 */
	put16(oam, 28, 2 | 2 << 10);
	stereo_flat(&v, 96, &f);
	CHECK(!f.whole, "stereo: dialogue box (240 cells) keeps 3D active");
	CHECK(f.nrects == 1, "stereo: chat sprite inside BG0 cells adds no extra rect: %d", f.nrects);
	stereo_sprites(&v, 96, &f, mask, &bodies);
	CHECK(!mask[110 * STEREO_W + 54], "stereo: chat sprite not a standing body");
	CHECK(mask[90 * STEREO_W + 144] && !mask[100 * STEREO_W + 144], "stereo: NPC clipped at chat box top");
	/* (2. battle Custom screen: BG3 front left half 15x20 + top 5x15 = 375 cells; cursor prio 1 over it, MegaMan prio 2 behind it, enemy prio 2 touching edge x=116..132) */
	video_make();
	memset(vram + 0x10000 + 2 * 32, 0x33, 32 * 4);
	put16(io, 0x00, 0x1B40);
	put16(io, 0x0E, 0x0C01);
	for (unsigned cy = 0; cy < 20; ++cy)
		for (unsigned cx = 0; cx < 15; ++cx) put16(vram, 0x6000 + (cy * 32 + cx) * 2, 1);
	for (unsigned cy = 0; cy < 5; ++cy)
		for (unsigned cx = 15; cx < 30; ++cx) put16(vram, 0x5000 + (cy * 32 + cx) * 2, 1);
	put16(oam, 0, 100);
	put16(oam, 2, 16);
	put16(oam, 4, 2 | 1 << 10);    /* Custom cursor, prio 1 */
	put16(oam, 8, 90);
	put16(oam, 10, 48 | 1 << 14);  /* MegaMan behind Custom, prio 2 */
	put16(oam, 12, 2 | 2 << 10);
	put16(oam, 16, 100);
	put16(oam, 18, 116 | 1 << 14); /* Enemy straddling x=120, prio 2 */
	put16(oam, 20, 2 | 2 << 10);
	stereo_flat(&v, -40, &f);
	CHECK(!f.whole, "stereo: battle Custom screen keeps 3D active");
	stereo_sprites(&v, -40, &f, mask, &bodies);
	CHECK(!mask[102 * STEREO_W + 18], "stereo: Custom cursor not a standing body");
	CHECK(!mask[96 * STEREO_W + 52], "stereo: MegaMan behind Custom screen not a standing body");
	CHECK(bodies.n == 1 && bodies.box[0].x0 == 120 && bodies.box[0].x1 == 132 && !mask[104 * STEREO_W + 118] && mask[104 * STEREO_W + 124],
		"stereo: enemy clipped cleanly at Custom edge: n=%d (%d..%d)", bodies.n, bodies.box[0].x0, bodies.box[0].x1);
	/* (3. result screen >= 400 cells stays whole flat) */
	for (unsigned cy = 0; cy < 20; ++cy)
		for (unsigned cx = 0; cx < 22; ++cx) put16(vram, 0x5000 + (cy * 32 + cx) * 2, 1);
	stereo_flat(&v, -40, &f);
	CHECK(f.whole, "stereo: full-screen results (440 cells) stays flat");
}

/* Top-left HP sprites: trimmed to opaque pixels, merged into one rect,
 * and prio=2 world sprites scrolling past never become HUD or mark HP pixels */
static void test_hp_corner(void) {
	static StereoFlat f;
	static uint8_t mask[STEREO_N];
	StereoBodies bodies;
	video_make();
	GbaVideo v = { vram, oam, io, NULL };
	/* (two adjacent 8x8 HP sprites at x=0 and x=8, y=0, prio 1: tile 4 leaves cols 0..1 clear, tile 5 leaves cols 6..7 clear) */
	for (unsigned ty = 0; ty < 8; ++ty) {
		vram[0x10000 + 4 * 32 + ty * 4 + 1] = 0x11;
		vram[0x10000 + 4 * 32 + ty * 4 + 2] = 0x11;
		vram[0x10000 + 4 * 32 + ty * 4 + 3] = 0x11;
		vram[0x10000 + 5 * 32 + ty * 4 + 0] = 0x11;
		vram[0x10000 + 5 * 32 + ty * 4 + 1] = 0x11;
		vram[0x10000 + 5 * 32 + ty * 4 + 2] = 0x11;
	}
	memset(vram + 0x10000 + 6 * 32, 0x22, 32 * 4);
	for (unsigned n = 0; n < 128; ++n) put16(oam, n * 8, 0x0200);
	put16(oam, 0, 0); put16(oam, 2, 8); put16(oam, 4, 5 | 1 << 10);
	put16(oam, 8, 0); put16(oam, 10, 0); put16(oam, 12, 4 | 1 << 10);
	/* (a prio=2 world sprite at (10, 4) 16x16 overlapping the HP box) */
	put16(oam, 16, 4); put16(oam, 18, 10 | 1 << 14); put16(oam, 20, 6 | 2 << 10);
	stereo_flat(&v, 0, &f);
	CHECK(f.nrects == 1 && f.rect[0].x0 == 2 && f.rect[0].y0 == 0 && f.rect[0].x1 == 14 && f.rect[0].y1 == 8,
		"stereo: padded HP sprites trimmed and merged into one rect: n=%d (%d,%d)-(%d,%d)",
		f.nrects, f.rect[0].x0, f.rect[0].y0, f.rect[0].x1, f.rect[0].y1);
	stereo_sprites(&v, 0, &f, mask, &bodies);
	CHECK(!mask[5 * STEREO_W + 12] && mask[10 * STEREO_W + 12], "stereo: world sprite behind HP box never marks HP pixels");
	CHECK(bodies.n == 1 && bodies.box[0].y0 == 4 && bodies.box[0].x1 == 26, "stereo: visible part of world sprite stays a body");
}

/* MegaMan on a pad is a body of his own: a pad the engine laid on the
 * floor (GbaVideo's `laid`) is the map's, though it is drawn as he is */
static void test_laid_pad(void) {
	static StereoFlat f;
	static uint8_t mask[STEREO_N];
	uint8_t laid[GBA_OBJS] = { 0 };
	StereoBodies bodies;
	video_make();
	memset(vram + 0x10000 + 2 * 32, 0x33, 32 * 20);
	put16(oam, 0, 60); put16(oam, 2, 100 | 1 << 14); put16(oam, 4, 2 | 2 << 10);
	put16(oam, 8, 64); put16(oam, 10, 92 | 2 << 14); put16(oam, 12, 6 | 2 << 10 | 1 << 12);
	GbaVideo v = { vram, oam, io, NULL, laid };
	stereo_flat(&v, 0, &f);
	stereo_sprites(&v, 0, &f, mask, &bodies);
	CHECK(bodies.n == 1 && bodies.box[0].y1 == 96, "stereo: one drawn over another is one body with it: %d to %d", bodies.n, bodies.box[0].y1);
	laid[1] = 1;
	stereo_sprites(&v, 0, &f, mask, &bodies);
	CHECK(bodies.n == 1 && bodies.box[0].y1 == 76 && mask[70 * STEREO_W + 104] && !mask[90 * STEREO_W + 104], "stereo: not with one laid on the floor: %d to %d", bodies.n,
		bodies.box[0].y1);
}

/* Battle moving background (BG1 + backdrop 0xFC, not BG3 Custom HUD), net
 * layer moving background (BG3 + backdrop 0xFC), and jumping prio=2 enemy in
 * battle's top 40 rows (Quaker, #1102) staying a 3D body while the prio=2
 * Emotion Window stays flat in combat and Custom select */
static void test_battle_sky_and_jumper(void) {
	CHECK(stereo_sky_tag(0xD8000000u, 1) && stereo_sky_tag(0xFC000000u, 1), "stereo: battle BG1 and backdrop count as sky");
	CHECK(!stereo_sky_tag(0x78000000u, 1) && !stereo_sky_tag(0xA8000000u, 1) && !stereo_sky_tag(0x08000000u, 1) && !stereo_sky_tag(0x00000000u, 1),
		"stereo: battle BG3 HUD, BG2 field, BG0 text and sprites do not count as sky");
	CHECK(stereo_sky_tag(0xF8000000u, 3) && stereo_sky_tag(0xFC000000u, 3) && !stereo_sky_tag(0xD8000000u, 3),
		"stereo: layer BG3 and backdrop count as sky, BG1 floor does not");
	CHECK(!stereo_sky_tag(0xF8000000u, -1) && !stereo_sky_tag(0xFC000000u, -1), "stereo: flat scenes have no sky");
	static StereoFlat f;
	static uint8_t mask[STEREO_N];
	StereoBodies bodies;
	video_make();
	memset(vram + 0x10000 + 2 * 32, 0x33, 32 * 8);
	for (unsigned n = 0; n < 128; ++n) put16(oam, n * 8, 0x0200);
	/* (BG3 Custom gauge across row 0..15, columns 6..22) */
	put16(io, 0x00, 0x1B40);
	put16(io, 0x0E, 0x0C01);
	for (unsigned cy = 0; cy < 2; ++cy)
		for (unsigned cx = 6; cx < 23; ++cx) put16(vram, 0x6000 + (cy * 32 + cx) * 2, 1);
	/* (OAM 0: Emotion Window at (0, 18) 32x16 prio 2; OAM 1: jumping Quaker at (140, 4) 16x16 prio 2) */
	put16(oam, 0, 18 | 1 << 14); put16(oam, 2, 0 | 2 << 14); put16(oam, 4, 2 | 2 << 10);
	put16(oam, 8, 4); put16(oam, 10, 140 | 1 << 14); put16(oam, 12, 2 | 2 << 10);
	GbaVideo v = { vram, oam, io, NULL };
	stereo_flat(&v, -40, &f);
	CHECK(f.nrects == 1 && f.rect[0].x0 == 0 && f.rect[0].y0 == 18 && f.rect[0].x1 == 32 && f.rect[0].y1 == 34,
		"stereo: battle Emotion Window stays flat, jumping enemy does not: n=%d (%d,%d)-(%d,%d)",
		f.nrects, f.rect[0].x0, f.rect[0].y0, f.rect[0].x1, f.rect[0].y1);
	stereo_sprites(&v, -40, &f, mask, &bodies);
	CHECK(bodies.n == 1 && bodies.box[0].y0 == 16 && bodies.box[0].y1 == 20 && !mask[10 * STEREO_W + 144] && mask[18 * STEREO_W + 144],
		"stereo: jumping enemy stays a 3D body clipped below Custom gauge: n=%d (%d..%d)", bodies.n, bodies.box[0].y0, bodies.box[0].y1);
	/* (with Custom screen open on left half, shifted Emotion Window at (120, 18) stays flat) */
	for (unsigned cy = 0; cy < 20; ++cy)
		for (unsigned cx = 0; cx < 15; ++cx) put16(vram, 0x6000 + (cy * 32 + cx) * 2, 1);
	put16(oam, 0, 18 | 1 << 14); put16(oam, 2, 120 | 2 << 14); put16(oam, 4, 2 | 2 << 10);
	put16(oam, 8, 0x0200);
	stereo_flat(&v, -40, &f);
	CHECK(f.nrects == 1 && f.rect[0].x0 == 120 && f.rect[0].y0 == 18, "stereo: shifted Emotion Window stays flat beside Custom screen");
}

/* A picture of the test's own: a colour by row and column; the background
 * left of column 60, a body at (100, 60)-(116, 76), the map the rest; the
 * HP's box flat */
static void test_compose(void) {
	static StereoFlat f;
	static StereoBodies bodies;
	static uint32_t picture[STEREO_N], eye[2][STEREO_N];
	static uint8_t part[STEREO_N];
	memset(&f, 0, sizeof f);
	f.nrects = 1;
	f.rect[0].x0 = 4, f.rect[0].y0 = 2, f.rect[0].x1 = 12, f.rect[0].y1 = 10;
	bodies.n = 1;
	bodies.box[0] = (StereoBox){ 100, 60, 116, 76 };
	for (int i = 0; i < STEREO_N; ++i) {
		int x = i % STEREO_W, y = i / STEREO_W;
		picture[i] = 0xFF000000u | (uint32_t)y | (uint32_t)x << 8;
		part[i] = x < 60 ? STEREO_SKY : x >= 100 && x < 116 && y >= 60 && y < 76 ? STEREO_SPRITE : STEREO_MAP;
	}
	StereoPicture p = { picture, part, &f, &bodies, true };
	stereo_compose(&p, -1, 10.0f, 1, eye[0]);
	stereo_compose(&p, 1, 10.0f, 1, eye[1]);
	CHECK(eye[1][0 * STEREO_W + 25] == picture[0 * STEREO_W + 20] && eye[0][0 * STEREO_W + 15] == picture[0 * STEREO_W + 20], "stereo: the background's top 5 each way");
	CHECK(eye[1][159 * STEREO_W + 23] == picture[159 * STEREO_W + 20] && eye[0][159 * STEREO_W + 18] == picture[159 * STEREO_W + 20], "stereo: the background's foot 2.5 each way");
	int at = (int)floorf(150.0f + stereo_shift(1, 10.0f, stereo_map_depth(80)) + 0.5f);
	CHECK(eye[1][80 * STEREO_W + at] == picture[80 * STEREO_W + 150], "stereo: the map at its row's depth");
	int body = (int)floorf(105.0f + stereo_shift(1, 10.0f, stereo_body_depth(&bodies.box[0])) + 0.5f);
	CHECK(eye[1][62 * STEREO_W + body] == picture[62 * STEREO_W + 105] && eye[1][74 * STEREO_W + body] == picture[74 * STEREO_W + 105],
		"stereo: the body upright, its head moved as its feet");
	CHECK(eye[0][5 * STEREO_W + 8] == picture[5 * STEREO_W + 8] && eye[1][5 * STEREO_W + 8] == picture[5 * STEREO_W + 8], "stereo: the HP's box the same in both eyes");
	CHECK(eye[1][5 * STEREO_W + 13] != picture[5 * STEREO_W + 9], "stereo: HP box never bleeds a shifted ghost into the world");
	CHECK(eye[1][0 * STEREO_W + 0] == picture[0 * STEREO_W + 0] && eye[0][0 * STEREO_W + STEREO_W - 1] == picture[0 * STEREO_W + STEREO_W - 1],
		"stereo: outer screen edges filled without black wedges");
}

/* Issue #1158: three enemies in one column. The HP plates and transparent
 * padding extend below the feet. At the shadow centre both eyes must put
 * the upright body exactly where the tilted panel puts the same point. */
static void test_battle_contact(void) {
	static uint8_t mask[STEREO_N];
	GbaVideo v = { vram, oam, io, NULL };
	StereoFlat flat;
	StereoBodies bodies;
	StereoObjects objects;
	StereoBattle b;
	memset(vram, 0, sizeof vram);
	memset(io, 0, sizeof io);
	put16(io, 0, 0x1640);
	put16(io, 0x0A, 3);
	put16(io, 0x0C, 2);
	for (unsigned n = 0; n < GBA_OBJS; ++n) put16(oam, n * 8, 0x0200);
	memset(vram + 0x10000, 0x21, 32 * 16);
	memset(vram + 0x10200, 0x33, 32 * 8);
	for (unsigned i = 0; i < 3; ++i) {
		unsigned y = 84 + 24 * i;
		/* HP plate, body, then a one-colour shadow in the body's bank */
		put16(oam, i * 8, y | (1u << 14));
		put16(oam, i * 8 + 2, 156 | (2u << 14));
		put16(oam, i * 8 + 4, (14u << 12) | (2u << 10));
		put16(oam, 24 + i * 8, y - 20);
		put16(oam, 26 + i * 8, 164 | (2u << 14));
		put16(oam, 28 + i * 8, (1u << 12) | (2u << 10));
		/* The middle shadow is taller and centred two pixels below the plate's top. */
		put16(oam, 48 + i * 8, (y - (i == 1 ? 6u : 4u)) | (1u << 14));
		put16(oam, 50 + i * 8, 163 | ((i == 1 ? 2u : 1u) << 14));
		put16(oam, 52 + i * 8, (1u << 12) | (2u << 10) | 16u);
	}
	CHECK(stereo_battle_read(&v, &b), "battle: contact test has a tilted floor");
	stereo_analyze(&v, -40, &flat, mask, &bodies, &objects);
	CHECK(bodies.n == 3 && !mask[82 * STEREO_W + 163], "battle: shadows stay on the floor, three bodies above");
	for (int i = 0; i < bodies.n; ++i) {
		const StereoBox *box = &bodies.box[i];
		float y = i == 1 ? 110.0f : (float)(84 + 24 * i), k = STEREO_BATTLE_PERSP;
		float u = (b.y_bot - y) / (b.y_bot - b.y_top), w = 1.0f + k * u;
		StereoBodyPlace p = stereo_battle_project(&bodies, box, &b, k, 10.0f);
		float py = p.dst_y + (y - box->y0) * p.scale;
		CHECK(fabsf(py - (b.y_bot - (b.y_bot - y) / w)) < 0.001f, "battle: feet on shadow at row %.0f", y);
		for (int eye = -1; eye <= 1; eye += 2) {
			float px = p.dst_x + (179 - box->x0) * p.scale + (float)eye * p.shift;
			float floor_x = 120.0f + (59.0f + (float)eye * 5.0f * STEREO_BATTLE_FLOOR_FAR * (1.0f + k) * u) / w;
			CHECK(fabsf(px - floor_x) < 0.001f, "battle: eye %d matches shadow depth at row %.0f", eye, y);
		}
	}
	/* Without a matching shadow, retain the original projection. */
	put16(oam, 48, 0x0200);
	stereo_analyze(&v, -40, &flat, mask, &bodies, &objects);
	CHECK(bodies.n == 3 && !bodies.box[0].ground, "battle: no shadow borrowed from the next row");

	/* MegaMan on the left and a virus appearing on the right, before
	 * the HP digits come in. Both cast a shadow on the same row. */
	for (unsigned n = 0; n < 9; ++n) put16(oam, n * 8, 0x0200);
	for (unsigned side = 0; side < 2; ++side) {
		unsigned x = 44 + 120 * side, at = side * 16;
		put16(oam, at, 88);
		put16(oam, at + 2, x | (2u << 14));
		put16(oam, at + 4, (side << 12) | (2u << 10));
		put16(oam, at + 8, 104 | (1u << 14));
		put16(oam, at + 10, x | (1u << 14));
		put16(oam, at + 12, (side << 12) | (2u << 10) | 16u);
	}
	stereo_analyze(&v, -40, &flat, mask, &bodies, &objects);
	CHECK(bodies.n == 2 && bodies.box[0].ground == 108 && bodies.box[1].ground == 108,
		"battle: both sides anchored at their shadows without HP digits");
}

static void battle_obj(unsigned n, unsigned x, unsigned y, unsigned size, unsigned bank, unsigned tile) {
	put16(oam, n * 8, y);
	put16(oam, n * 8 + 2, x | (size << 14));
	put16(oam, n * 8 + 4, (bank << 12) | (2u << 10) | tile);
}

/* Issue #1218. Two tall enemies in one column, each assembled from
 * several sprites. A head can overlap the other one's feet and HP. */
static void test_battle_column(void) {
	static uint8_t mask[STEREO_N], pal[0x400];
	static uint32_t under[STEREO_W * STEREO_BATTLE_FLOOR_MAX], patch[STEREO_W * STEREO_BATTLE_PATCH_H];
	GbaVideo v = { vram, oam, io, pal };
	StereoFlat flat;
	StereoBodies bodies;
	StereoBattle b;
	memset(vram, 0, sizeof vram);
	memset(io, 0, sizeof io);
	put16(io, 0, 0x1640);
	put16(io, 0x0A, 3);
	put16(io, 0x0C, 2);
	put16(pal, 0x200 + 17 * 2, 0x001F);
	CHECK(stereo_battle_read(&v, &b), "battle: stacked enemies have a stage");
	for (unsigned n = 0; n < GBA_OBJS; ++n) put16(oam, n * 8, 0x0200);
	memset(vram + 0x10000, 0x21, 32 * 32);
	memset(vram + 0x10400, 0x33, 32 * 8);
	for (unsigned i = 0; i < 2; ++i) {
		unsigned feet = 123 - 24 * i;
		battle_obj(i, 196, feet | (1u << 14), 2, 14, 0);
		battle_obj(2 + 3 * i, 204, (feet - 11) | (1u << 14), 2, 1, 0);
		battle_obj(3 + 3 * i, 204, feet - 43, 2, 1, 8);
		battle_obj(4 + 3 * i, 198, (feet - 48) | (1u << 14), 2, 1, 24);
		battle_obj(8 + i, 203, (feet - 10) | (1u << 14), 2, 1, 32);
	}
	stereo_analyze(&v, -40, &flat, mask, &bodies, &b.objects);
	CHECK(bodies.n == 2, "battle: two tall viruses in one column (got %d)", bodies.n);
	if (bodies.n != 2) return;
	for (int i = 0; i < bodies.n; ++i) {
		const StereoBox *box = &bodies.box[i];
		CHECK(box->y0 == 75 - 24 * i && box->y1 == 139 - 24 * i && box->ground == 121 - 24 * i,
			"battle: head to HP on its own row (%d..%d on %d)", box->y0, box->y1, box->ground);
	}
	stereo_battle_patch(&v, mask, &bodies, &b, patch, under);
	/* The back enemy's plate at (210,100) masks the one in front.
	 * Moving it must reveal the front enemy's own palette colour. */
	CHECK(mask[100 * STEREO_W + 210] == (bodies.mark[1] | STEREO_PLATE_BIT), "battle: back HP covers the front body");
	bool recovered = false;
	for (int i = 0; i < b.patches; ++i) {
		const StereoPatch *a = &b.patch[i];
		CHECK(a->box.y1 - a->box.y0 <= STEREO_BATTLE_PATCH_H && a->left + a->box.x1 - a->box.x0 <= STEREO_W,
			"battle: each hidden slice fits in the spare texture rows");
		if (a->mark != bodies.mark[0] || a->box.x0 > 210 || a->box.x1 <= 210 || a->box.y0 > 100 || a->box.y1 <= 100) continue;
		recovered = patch[(100 - a->box.y0) * STEREO_W + a->left + 210 - a->box.x0] == 0xFF0000FFu;
	}
	CHECK(recovered, "battle: moving the back HP reveals the covered enemy");
	StereoBodyPlace pl[STEREO_PLACES];
	int count;
	stereo_battle_bodies(&bodies, &b, STEREO_BATTLE_PERSP, 10.0f, pl, &count);
	CHECK(count == 4 + b.patches && pl[count - 1].mark == (bodies.mark[1] | STEREO_PLATE_BIT) &&
		pl[count - 2].mark == (bodies.mark[0] | STEREO_PLATE_BIT) && pl[count - 1].scale == pl[0].scale &&
		pl[count - 1].shift == pl[0].shift, "battle: both HP plates drawn last at their own depths");
}

/* During a shake a run of eight screen pixels can cross a tile boundary
 * before the first obscured pixel. A flat window is no part of the floor. */
static void test_battle_scroll(void) {
	static uint8_t mask[STEREO_N], pal[0x400];
	static uint32_t under[STEREO_W * STEREO_BATTLE_FLOOR_MAX];
	GbaVideo v = { vram, oam, io, pal };
	StereoBattle b;
	StereoFlat flat;
	StereoBodies bodies;
	memset(vram, 0, sizeof vram);
	memset(io, 0, sizeof io);
	put16(io, 0, 0x0700);
	put16(io, 0x08, 28u << 8);
	put16(io, 0x0A, (29u << 8) | 3u);
	put16(io, 0x0C, (30u << 8) | 2u);
	put16(io, 0x18, 3u);
	memset(vram + 32, 0x11, 32);
	put16(pal, 2, 0x03E0);
	put16(vram, 28u * 0x800u + 9 * 64 + 4, 1);
	put16(vram, 30u * 0x800u + 9 * 64 + 2, 1);
	CHECK(stereo_battle_read(&v, &b), "battle: horizontal shake keeps the stage");
	stereo_analyze(&v, -40, &flat, mask, &bodies, &b.objects);
	CHECK(mask[72 * STEREO_W + 16] == STEREO_HUD, "battle: HUD kept off the tilted surface without any sprites");
	mask[72 * STEREO_W + 7] = STEREO_SPRITE;
	stereo_battle_under(&v, &b, mask, under);
	CHECK(under[7] == 0xFF00FF00u && !under[16], "battle: scrolled surface under a sprite and a window matches BG2");
}

/* Issues #1216 and #1218. An effect enclosing a Navi, an attack passing
 * across him and a banner can all be in the same source rectangle. */
static void test_battle_overlap(void) {
	static uint8_t mask[STEREO_N];
	GbaVideo v = { vram, oam, io, NULL };
	StereoFlat flat;
	StereoBodies bodies;
	StereoObjects objects;
	StereoBattle b;
	memset(vram, 0, sizeof vram);
	memset(io, 0, sizeof io);
	put16(io, 0, 0x1640);
	put16(io, 0x0A, 3);
	put16(io, 0x0C, 2);
	for (unsigned n = 0; n < GBA_OBJS; ++n) put16(oam, n * 8, 0x0200);
	CHECK(stereo_battle_read(&v, &b), "battle: overlapping sprites on the stage");
	memset(vram + 0x10000, 0x21, 32 * 16);
	memset(vram + 0x10200, 0x33, 32 * 4);
	/* One opaque tile in each quarter of the charge. The transparent
	 * centres must not pick up a second copy of the Navi. */
	memset(vram + 0x10400, 0x43, 32);
	for (unsigned row = 0; row < 3; ++row) {
		unsigned feet = 84 + 24 * row;
		for (unsigned q = 0; q < 4; ++q)
			battle_obj(q, 32 + 32 * (q & 1), feet - 50 + 32 * (q >> 1), 2, 4, 32);
		battle_obj(4, 44, feet - 28, 2, 0, 0);
		battle_obj(5, 44, feet - 4 + (1u << 14), 1, 0, 16);
		stereo_analyze(&v, -40, &flat, mask, &bodies, &objects);
		CHECK(bodies.n == 2, "battle: separate masks for charge and Navi on row %u", row);
		if (bodies.n != 2) continue;
		StereoBodyPlace a = stereo_battle_project(&bodies, &bodies.box[0], &b, STEREO_BATTLE_PERSP, 10.0f);
		StereoBodyPlace m = stereo_battle_project(&bodies, &bodies.box[1], &b, STEREO_BATTLE_PERSP, 10.0f);
		CHECK(a.shift == m.shift && a.scale == m.scale && bodies.box[1].ground == (int)feet,
			"battle: charge shares the Navi's footing on row %u", row);
		CHECK(mask[(feet - 18) * STEREO_W + 64] != mask[(feet - 18) * STEREO_W + 60],
			"battle: only one owner of a charged pixel on row %u", row);
	}
	/* The back and front rows used to share one mark, and a banner
	 * collapsed every row onto a single mark on the 3DS. */
	for (unsigned n = 0; n < 6; ++n) put16(oam, n * 8, 0x0200);
	battle_obj(0, 144, 72, 1, 3, 0);
	battle_obj(1, 152, 64, 2, 2, 0);
	battle_obj(2, 156, 80, 3, 1, 0);
	put16(oam, 4, 0);
	stereo_analyze(&v, -40, &flat, mask, &bodies, &objects);
	CHECK(objects.banner && bodies.n == 2 && mask[82 * STEREO_W + 158] == STEREO_BANNER,
		"battle: a banner wins over both enemies");
	CHECK(mask[82 * STEREO_W + 164] == mask[70 * STEREO_W + 164] &&
		mask[82 * STEREO_W + 164] != mask[82 * STEREO_W + 190],
		"battle: OAM order wins on overlap, back and front have distinct masks");
}

/* Battle floor perspective: register read, BG1 cache (ignoring unused palette
 * banks), clean BG2 floor extraction, back-to-front body projection (including
 * hovering chip stack on front row), priority-0 banner separation, and compose */
static void test_battle_perspective(void) {
	static uint8_t pal[0x400], mask[STEREO_N];
	static uint16_t bg1_565[STEREO_BATTLE_BG_SIDE * STEREO_BATTLE_BG_SIDE];
	static uint32_t bg1_abgr[STEREO_BATTLE_BG_SIDE * STEREO_BATTLE_BG_SIDE];
	static uint32_t under[STEREO_W * STEREO_BATTLE_FLOOR_MAX], floor_px[STEREO_W * STEREO_BATTLE_FLOOR_MAX];
	static uint32_t pic[STEREO_N], tags[STEREO_N], eye[2][STEREO_N];
	static uint8_t part[STEREO_N];
	static StereoFlat flat;
	memset(vram, 0, sizeof vram);
	memset(io, 0, sizeof io);
	memset(pal, 0, sizeof pal);
	for (unsigned n = 0; n < 128; ++n) put16(oam, n * 8, 0x0200);
	/* Mode 0, BG0+BG1+BG2+BG3+OBJ; BG1 prio 3 scr 29, BG2 prio 2 scr 30, BG3 prio 1 scr 31 */
	put16(io, 0x00, 0x1F40);
	put16(io, 0x0A, (29u << 8) | 3u);
	put16(io, 0x0C, (30u << 8) | 2u);
	put16(io, 0x0E, (31u << 8) | 1u);
	/* Tile 1 (BG1): colour 1 of bank 0 (blue); Tile 2 (BG2): colour 2 of bank 0 (red) */
	memset(vram + 32, 0x11, 32);
	memset(vram + 64, 0x22, 32);
	put16(pal, 2, 0x7C00);   /* bank 0 idx 1 = pure blue */
	put16(pal, 4, 0x001F);   /* bank 0 idx 2 = pure red */
	for (unsigned i = 0; i < 1024; ++i) put16(vram, 29u * 0x800u + i * 2u, 1u);
	for (unsigned cy = 9; cy < 19; ++cy)
		for (unsigned cx = 0; cx < 30; ++cx)
			if (!(cy == 12 && cx == 15)) put16(vram, 30u * 0x800u + (cy * 32u + cx) * 2u, 2u);
	GbaVideo v = { vram, oam, io, pal };
	StereoBattle b;
	CHECK(stereo_battle_read(&v, &b) && b.on && b.y_top == STEREO_BATTLE_TOP && b.y_bot == STEREO_BATTLE_BOT,
		"battle: reads default 6x3 floor rows");
	uint32_t hash = 0;
	CHECK(stereo_battle_bg1(&v, &(StereoBg1Dst){ &hash, bg1_565, bg1_abgr }), "battle: BG1 decodes on first call");
	CHECK(bg1_565[0] == 0x001Fu && bg1_abgr[0] == 0xFFFF0000u, "battle: BG1 pixel colour decoded");
	CHECK(!stereo_battle_bg1(&v, &(StereoBg1Dst){ &hash, bg1_565, bg1_abgr }), "battle: BG1 cached when unchanged");
	put16(pal, 10 * 32 + 2, 0x03E0);   /* unused bank 10 changes */
	CHECK(!stereo_battle_bg1(&v, &(StereoBg1Dst){ &hash, bg1_565, bg1_abgr }), "battle: BG1 stays cached on unused palette bank mutation");
	put16(pal, 2, 0x03E0);   /* bank 0 idx 1 changes to green */
	CHECK(stereo_battle_bg1(&v, &(StereoBg1Dst){ &hash, bg1_565, bg1_abgr }) && bg1_abgr[0] == 0xFF00FF00u,
		"battle: BG1 re-decodes when referenced palette bank changes");
	/* OAM 0: priority-0 battle banner in middle of screen; OAM 1: standing Navi on floor */
	memset(vram + 0x10000 + 32, 0x43, 32 * 16);
	put16(oam, 0, 64); put16(oam, 2, 100 | (1u << 14)); put16(oam, 4, 1u);
	put16(oam, 8, 88); put16(oam, 10, 40 | (1u << 14)); put16(oam, 12, 1u | (2u << 10));
	StereoBodies bodies;
	StereoObjects objects;
	stereo_analyze(&v, -40, &flat, mask, &bodies, &objects);
	CHECK(objects.banner && bodies.n == 1 && mask[66 * STEREO_W + 104] == STEREO_BANNER && mask[92 * STEREO_W + 44] == bodies.mark[0],
		"battle: separates priority-0 banner from standing body");
	stereo_battle_under(&v, &b, mask, under);
	for (int i = 0; i < STEREO_N; ++i) {
		int x = i % STEREO_W, y = i / STEREO_W;
		bool hole = (y >= 96 && y < 104 && x >= 120 && x < 128);
		tags[i] = (y < STEREO_BATTLE_TOP || y >= STEREO_BATTLE_LIP || hole) ? 0xD8000000u : 0xA8000000u;
		pic[i] = mask[i] ? 0xFF00FFFFu : (hole ? 0xFF00FF00u : 0xFF0000CCu);
		part[i] = mask[i];
	}
	StereoFloorSrc fs = { pic, tags, mask, under, NULL, floor_px, NULL, STEREO_W, STEREO_FMT_ABGR8888 };
	stereo_battle_floor(&b, &fs);
	CHECK((floor_px[(98 - b.y_top) * STEREO_W + 124] >> 24) == 0u, "battle: broken-panel hole has alpha 0");
	CHECK(floor_px[(92 - b.y_top) * STEREO_W + 44] == 0xFF0000FFu, "battle: standing sprite replaced with clean BG2 panel");
	CHECK(floor_px[(92 - b.y_top) * STEREO_W + 80] == 0xFF0000CCu, "battle: unmasked panel keeps live frame pixel");
	/* Body projection: back-row Navi, front-row Navi + hovering chip stack directly above it */
	StereoBodies tb = { 3, { { 40, 56, 72, 92 }, { 40, 100, 72, 138 }, { 48, 82, 64, 98 } } };
	StereoBodyPlace pl[STEREO_PLACES];
	int nb = 0;
	stereo_battle_bodies(&tb, &b, STEREO_BATTLE_PERSP, 10.0f, pl, &nb);
	CHECK(nb == 3 && pl[0].y1 == 92 && pl[0].scale < pl[1].scale, "battle: bodies sorted back-to-front with foreshortened scale");
	int front_navi = pl[1].y1 == 138 ? 1 : 2, front_chip = front_navi == 1 ? 2 : 1;
	CHECK(fabsf(pl[front_chip].scale - pl[front_navi].scale) < 0.001f && fabsf(pl[front_chip].shift - pl[front_navi].shift) < 0.001f,
		"battle: front-row chip stack inherits MegaMan's depth and scale");
	StereoPicture base = { pic, part, &flat, &bodies, true };
	StereoBattlePicture bp = { &base, &b, bg1_abgr, floor_px, NULL, STEREO_BATTLE_PERSP };
	stereo_battle_compose(&bp, -1, 10.0f, 1, eye[0]);
	stereo_battle_compose(&bp, 1, 10.0f, 1, eye[1]);
	CHECK(eye[0][98 * STEREO_W + 120] != 0 && eye[1][98 * STEREO_W + 120] != 0, "battle: compose draws BG1 sky through broken panel");
	/* Custom screen downward BG2VOFS (-15 => 497) keeps battle perspective active */
	put16(io, 0x1A, 497u);
	StereoBattle bc;
	CHECK(stereo_battle_read(&v, &bc) && bc.on && bc.y_top == STEREO_BATTLE_TOP + 15 && bc.y_lip == STEREO_H,
		"battle: Custom screen BG2VOFS=-15 keeps 3D perspective active");
	put16(io, 0x1A, 0u);
	/* Top-left chip stack behind Emotion Window (0..48, 18..34) reconstructed cleanly */
	static uint32_t patch_abgr[STEREO_W * STEREO_BATTLE_PATCH_H];
	put16(pal, 0x200 + 6, 0x03FF);   /* OBJ pal idx 3 = yellow */
	for (unsigned n = 0; n < 128; ++n) put16(oam, n * 8, 0x0200);
	put16(oam, 0, 18 | (1u << 14)); put16(oam, 2, 0 | (2u << 14)); put16(oam, 4, 1u | (2u << 10));   /* Emotion (0..32, 18..34) */
	put16(oam, 8, 28); put16(oam, 10, 19 | (1u << 14)); put16(oam, 12, 1u | (2u << 10));             /* Chip (19..35, 28..44) */
	put16(oam, 16, 46); put16(oam, 18, 9 | (2u << 14)); put16(oam, 20, 1u | (2u << 10));             /* MegaMan (9..41, 46..78) */
	stereo_analyze(&v, -40, &flat, mask, &bodies, &objects);
	b.objects = objects;
	stereo_battle_patch(&v, mask, &bodies, &b, patch_abgr, under);
	CHECK(b.patches == 1 && b.patch[0].box.x0 == 19 && b.patch[0].box.y0 == 28 && b.patch[0].box.y1 == 34 && patch_abgr[0] == 0xFF00FFFFu,
		"battle: occluded top half of top-left chip stack reconstructed cleanly");
	stereo_battle_bodies(&bodies, &b, STEREO_BATTLE_PERSP, 10.0f, pl, &nb);
	StereoBodyPlace p_patch = { 0 };
	for (int i = 0; i < nb; ++i)
		if (pl[i].y0 == STEREO_BATTLE_PATCH_Y) p_patch = pl[i];
	StereoBodyPlace p_chip = stereo_battle_project(&bodies, &bodies.box[0], &b, STEREO_BATTLE_PERSP, 10.0f);
	CHECK(fabsf(p_patch.scale - p_chip.scale) < 0.001f && fabsf(p_patch.shift - p_chip.shift) < 0.001f,
		"battle: reconstructed chip top shares exact projection with visible bottom");
	/* Battle Result window (~436/600 BG3 cells) keeps 3D stage active behind it */
	for (unsigned cy = 3; cy < 20; ++cy)
		for (unsigned cx = 3; cx < 27; ++cx) put16(vram, 31u * 0x800u + (cy * 32u + cx) * 2u, 1u);
	stereo_analyze(&v, -40, &flat, mask, &bodies, &objects);
	CHECK(!flat.whole, "battle: Result window (408/600 cells) keeps 3D stage active around it");
	/* Row 1 Shockwave crossing under Row 0 MegaMan stays separate by object */
	for (unsigned i = 0; i < 1024; ++i) put16(vram, 31u * 0x800u + i * 2u, 0u);
	for (unsigned n = 0; n < 128; ++n) put16(oam, n * 8, 0x0200);
	/* OAM 0: Shockwave (12..44, 72..120, pal 2, middle row) */
	put16(oam, 0, 72); put16(oam, 2, 12 | (2u << 14)); put16(oam, 4, 1u | (2u << 10) | (2u << 12));
	put16(oam, 8, 104 | (1u << 14)); put16(oam, 10, 12 | (2u << 14)); put16(oam, 12, 1u | (2u << 10) | (2u << 12));
	/* OAM 2: MegaMan (9..41, 46..94, pal 0, back row) */
	put16(oam, 16, 46); put16(oam, 18, 9 | (2u << 14)); put16(oam, 20, 1u | (2u << 10));
	put16(oam, 24, 78); put16(oam, 26, 9 | (1u << 14)); put16(oam, 28, 1u | (2u << 10));
	/* OAM 4: Mettaur (134..150, 88..120, pal 1) + OAM 5: HP "40" (116..148, 108..124, pal 14) */
	put16(oam, 32, 88 | (2u << 14)); put16(oam, 34, 134 | (2u << 14)); put16(oam, 36, 1u | (2u << 10) | (1u << 12));
	put16(oam, 40, 108 | (1u << 14)); put16(oam, 42, 116 | (2u << 14)); put16(oam, 44, 1u | (2u << 10) | (14u << 12));
	stereo_analyze(&v, -40, &flat, mask, &bodies, &objects);
	CHECK(bodies.n == 3, "battle: Shockwave, MegaMan, and Mettaur+HP form 3 separate bodies (got %d)", bodies.n);
	CHECK(mask[80 * STEREO_W + 20] != mask[56 * STEREO_W + 20],
		"battle: overlapping Shockwave and MegaMan have separate masks");
	int sw_i = -1, mm_i = -1;
	for (int i = 0; i < bodies.n; ++i) {
		if (bodies.box[i].y1 == 120 && bodies.box[i].x0 == 12) sw_i = i;
		if (bodies.box[i].y1 == 94 && bodies.box[i].x0 == 9) mm_i = i;
	}
	CHECK(sw_i >= 0 && mm_i >= 0 && bodies.mark[sw_i] == mask[80 * STEREO_W + 20] && bodies.mark[mm_i] == mask[56 * STEREO_W + 20],
		"battle: foreground Shockwave (y1=120) wins where it crosses MegaMan (y1=94)");
	/* A Navi in stacked sprites of one bank stays one body, his HP plate at
	 * his feet; three of a virus family in one column, each on its plate,
	 * stay three (issue #1122: CircusMan cut in two, as his battle's OAM had
	 * him, and Gunner's head drawn a row deeper than his feet) */
	for (unsigned n = 0; n < 128; ++n) put16(oam, n * 8, 0x0200);
	put16(oam, 0, 46); put16(oam, 2, 168 | (2u << 14)); put16(oam, 4, 1u | (2u << 10) | (1u << 12));    /* head (168..200, 46..78) */
	put16(oam, 8, 68); put16(oam, 10, 147 | (2u << 14)); put16(oam, 12, 1u | (2u << 10) | (1u << 12));  /* body (147..179, 68..100) */
	put16(oam, 16, 80); put16(oam, 18, 182 | (2u << 14)); put16(oam, 20, 1u | (2u << 10) | (1u << 12)); /* legs (182..214, 80..112) */
	put16(oam, 24, 108 | (1u << 14)); put16(oam, 26, 164 | (2u << 14)); put16(oam, 28, 1u | (2u << 10) | (14u << 12));   /* HP plate (164..196, 108..124) */
	stereo_analyze(&v, -40, &flat, mask, &bodies, &objects);
	CHECK(bodies.n == 1 && bodies.box[0].y0 == 46 && bodies.box[0].y1 == 124,
		"battle: a Navi's stacked sprites and his HP plate are one body (got %d)", bodies.n);
	for (unsigned n = 0; n < 128; ++n) put16(oam, n * 8, 0x0200);
	for (unsigned k = 0; k < 3; ++k) {
		unsigned y = 64u + 24u * k;
		put16(oam, k * 16u, y); put16(oam, k * 16u + 2u, 118 | (2u << 14)); put16(oam, k * 16u + 4u, 1u | (2u << 10) | (2u << 12));
		put16(oam, k * 16u + 8u, (y + 20u) | (1u << 14)); put16(oam, k * 16u + 10u, 116 | (2u << 14)); put16(oam, k * 16u + 12u, 1u | (2u << 10) | (14u << 12));
	}
	stereo_analyze(&v, -40, &flat, mask, &bodies, &objects);
	int rows[3] = { 0, 0, 0 };
	for (int i = 0; i < bodies.n; ++i)
		for (int k = 0; k < 3; ++k)
			if (bodies.box[i].y0 == 64 + 24 * k && bodies.box[i].y1 == 100 + 24 * k) rows[k] = bodies.mark[i];
	CHECK(bodies.n == 3 && rows[0] && rows[1] && rows[2] && rows[0] != rows[1] && rows[1] != rows[2] && rows[0] != rows[2],
		"battle: three viruses of a family in one column, each on its plate, have three distinct masks (got %d)", bodies.n);
}

int test_stereo(void) {
	failures = 0;
	test_flat();
	test_snow();
	test_rows();
	test_depth();
	test_sprites();
	test_sprite_wrap();
	test_overlays();
	test_hp_corner();
	test_laid_pad();
	test_battle_sky_and_jumper();
	test_compose();
	test_battle_perspective();
	test_battle_contact();
	test_battle_overlap();
	test_battle_column();
	test_battle_scroll();
	return failures;
}
