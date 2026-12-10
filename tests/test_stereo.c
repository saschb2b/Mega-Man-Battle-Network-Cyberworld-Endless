#include "test_stereo.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

#include "gba_layers.h"
#include "stereo.h"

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

int test_stereo(void) {
	failures = 0;
	test_flat();
	test_rows();
	test_depth();
	test_sprites();
	test_overlays();
	test_hp_corner();
	test_battle_sky_and_jumper();
	test_compose();
	return failures;
}
