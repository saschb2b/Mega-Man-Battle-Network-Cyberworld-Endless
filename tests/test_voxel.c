#include "test_voxel.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "gba_layers.h"
#include "gba_world.h"
#include "gba_tiles.h"
#include "glitch_field.h"
#include "voxel.h"

static int failures;
#define CHECK(cond, ...) do { if (!(cond)) { ++failures; printf("FAIL %s:%d: ", __FILE__, __LINE__); printf(__VA_ARGS__); printf("\n"); } } while (0)

static uint8_t vram[0x18000], oam[0x400], io[0x60], pal[0x400];

static void put16(uint8_t *p, unsigned at, unsigned v) { p[at] = (uint8_t)v; p[at + 1] = (uint8_t)(v >> 8); }

/* Video memory of one background tile and one sprite: BG1's tile 1 (every
 * pixel colour 1) at its screen map's first entry, sprite 0 an 8x8 of
 * tile 2 (colour 3) at (4, 4) */
static void video_make(void) {
	memset(vram, 0, sizeof vram);
	memset(io, 0, sizeof io);
	memset(pal, 0, sizeof pal);
	for (unsigned n = 0; n < 128; ++n) put16(oam, n * 8, 0x0200);   /* (each sprite off) */
	put16(io, 0x00, 0x1240);   /* mode 0, BG1 and the sprites, their tiles in a row */
	put16(io, 0x0A, 0x0803);   /* BG1: priority 3, its tiles at 0, its map at 0x4000 */
	memset(vram + 32, 0x11, 32);
	put16(vram, 0x4000, 1);
	memset(vram + 0x10000 + 2 * 32, 0x33, 32);
	put16(oam, 0, 4);
	put16(oam, 2, 4);
	put16(oam, 4, 2 | 1 << 10);
}

static void test_layers(void) {
	static GbaLayers l;
	video_make();
	CHECK(gba_layers(&(GbaVideo){ vram, oam, io, pal }, &l), "layers: mode 0 is read");
	CHECK(l.top[0] == 1 && l.under[0] == 1, "layers: BG1's tile shows at (0, 0): %d", l.top[0]);
	CHECK(l.top[4 * 240 + 4] == GBA_LAYER_OBJ && l.obj[4 * 240 + 4] == 1 && l.under[4 * 240 + 4] == 1, "layers: the sprite over BG1 at (4, 4)");
	CHECK(l.top[20 * 240 + 20] == GBA_LAYER_NONE && !l.obj[20 * 240 + 20], "layers: nothing at (20, 20)");
	CHECK(l.x[0] == 4 && l.y[0] == 4 && l.w[0] == 8 && l.h[0] == 8 && !l.w[1], "layers: the sprite's box, and none for one that is off");
	/* (a blended sprite is marked; a sprite under the background of a lower priority's number is not on top) */
	put16(oam, 0, 4 | 1 << 10);
	put16(oam, 4, 2 | 3 << 10);
	put16(io, 0x0A, 0x0802);
	gba_layers(&(GbaVideo){ vram, oam, io, pal }, &l);
	CHECK(l.sheer[4 * 240 + 4] == 1 && l.top[4 * 240 + 4] == 1, "layers: a blended sprite of priority 3 under BG1 of priority 2");
	/* (one of priority 3, not blended, lies on the floor: its colour kept, no sprite on top) */
	put16(oam, 0, 4);
	put16(pal, 0x200 + 3 * 2, 0x03E0);
	gba_layers(&(GbaVideo){ vram, oam, io, pal }, &l);
	CHECK(l.lying[4 * 240 + 4] == 0xFF00FF00u && !l.obj[4 * 240 + 4] && l.top[4 * 240 + 4] == 1, "layers: a sprite of priority 3 lies on the floor, green: %08x",
		(unsigned)l.lying[4 * 240 + 4]);
	/* (BG3 before the map's backgrounds by its priority is the HUD's; behind or level with them the sky) */
	put16(io, 0x00, 0x1A40);
	put16(io, 0x0E, 0x0001);
	CHECK(gba_bg3_front(io), "layers: BG3 of priority 1 before BG1 of priority 2");
	put16(io, 0x0E, 0x0002);
	CHECK(!gba_bg3_front(io), "layers: BG3 level with BG1 is the sky");
	put16(io, 0x00, 0x1241);
	CHECK(!gba_layers(&(GbaVideo){ vram, oam, io, pal }, &l), "layers: mode 1 is refused");
}

/* Where the rows past the screen's edge have (x, y) */
static int past_at(int x, int y) { return (y < 0 ? y + GBA_OVER : y - 160 + GBA_OVER) * 240 + x; }

/* The sprites past the screen's edge, by the y BN6 keeps them at: one the
 * upper edge cuts, one wholly under the screen, one wholly over it and one
 * on the floor. Not one in front of everybody, a blended one, or an entry
 * BN6 parks, though its tile holds pixels. */
static void test_past(void) {
	static GbaPast p;
	static const unsigned ys[] = { 252, 164, 236, 164, 164, 164 | 1 << 10 }, prio[] = { 2, 2, 2, 3, 1, 2 };
	video_make();
	put16(pal, 0x200 + 3 * 2, 0x03E0);
	memset(vram + 0x10000, 0x33, 32);
	for (unsigned n = 0; n < 6; ++n) {
		put16(oam, n * 8, ys[n]);
		put16(oam, n * 8 + 2, 20 * n + 4);
		put16(oam, n * 8 + 4, 2 | prio[n] << 10);
	}
	put16(oam, 6 * 8, 0x00F0); put16(oam, 6 * 8 + 2, 0); put16(oam, 6 * 8 + 4, 0x0C00);
	gba_obj_past(&(GbaVideo){ vram, oam, io, pal }, &p);
	CHECK(p.obj[past_at(4, -1)] == 1 && p.stand[past_at(4, -1)] == 0xFF00FF00u && !p.obj[past_at(4, -5)], "past: the rows of a sprite the upper edge cuts");
	CHECK(p.obj[past_at(24, 164)] == 2 && !p.obj[past_at(24, 163)] && p.obj[past_at(24, 171)] == 2 && !p.obj[past_at(24, 172)], "past: one wholly under the screen");
	CHECK(p.obj[past_at(44, -20)] == 3 && p.obj[past_at(44, -13)] == 3 && !p.obj[past_at(44, -12)], "past: one wholly over it");
	CHECK(p.lying[past_at(64, 164)] == 0xFF00FF00u && !p.obj[past_at(64, 164)], "past: one that lies on the floor");
	CHECK(!p.obj[past_at(84, 164)] && !p.obj[past_at(104, 164)], "past: none in front of everybody, none blended");
	CHECK(!p.lying[past_at(0, -16)] && !p.obj[past_at(0, -16)], "past: no entry BN6 has parked");
}

static void obj32(unsigned n, unsigned x, unsigned y, unsigned bank) {
	put16(oam, n * 8, y);
	put16(oam, n * 8 + 2, x | 2u << 14);
	put16(oam, n * 8 + 4, 16 | 2u << 10 | bank << 12);
}

/* A pad drawn as people are, at (100, 80): its two halves found by their
 * grid about it, the last run in one palette, and laid on the floor under
 * whoever stands on it. The same past the frame's edge. */
static void test_laid(void) {
	static GbaLayers l;
	static GbaPast p;
	uint8_t laid[GBA_OBJS] = { 0 };
	video_make();
	memset(vram + 0x10000 + 16 * 32, 0x33, 16 * 32);
	put16(pal, 0x200 + (16 + 3) * 2, 0x03E0);
	/* (somebody on its grid by chance, somebody off it, its halves, somebody far behind it) */
	obj32(1, 100, 66, 0);
	obj32(2, 84, 52, 2);
	obj32(3, 100, 66, 1);
	obj32(4, 68, 66, 1);
	obj32(5, 90, 20, 3);
	gba_obj_lay(oam, 100, 80, laid);
	CHECK(laid[3] && laid[4] && !laid[0] && !laid[1] && !laid[2] && !laid[5], "laid: a pad's two halves alone: %d%d%d%d%d", laid[1], laid[2], laid[3], laid[4], laid[5]);
	GbaVideo v = { vram, oam, io, pal, laid };
	gba_layers(&v, &l);
	CHECK(l.lying[90 * 240 + 70] == 0xFF00FF00u && !l.obj[90 * 240 + 70], "laid: a pad is the floor's");
	CHECK(l.obj[90 * 240 + 110] == 2 && l.lying[90 * 240 + 110] == 0xFF00FF00u, "laid: whoever stands on it still a sprite, the pad under them");
	/* (the pad under the screen, by the y BN6 keeps it at, and nobody's by an entry that is off) */
	obj32(3, 100, 186, 1);
	obj32(4, 68, 186, 1);
	memset(laid, 0, sizeof laid);
	gba_obj_lay(oam, 100, 200, laid);
	gba_obj_past(&v, &p);
	CHECK(laid[3] && laid[4] && p.lying[past_at(70, 190)] == 0xFF00FF00u && !p.obj[past_at(70, 190)], "laid: past the edge too");
	put16(oam, 3 * 8, 0x0200 | 186);
	put16(oam, 4 * 8, 0x0200 | 186);
	memset(laid, 0, sizeof laid);
	gba_obj_lay(oam, 100, 200, laid);
	CHECK(!laid[3] && !laid[4], "laid: no entry that is off");
}

/* A blended floor and a sprite can have the same high byte on the core's
 * picture. The Glitch layer must still leave the sprite and text whole. */
static void test_field_mask(void) {
	static uint8_t mask[240 * 160];
	video_make();
	GbaVideo v = { vram, oam, io, NULL };
	put16(oam, 0, 4 | 1 << 10);
	put16(oam, 4, 2 | 3 << 10);
	gba_field_mask(&v, mask);
	CHECK(mask[0] == 1 && mask[8] == 3 && mask[4 * 240 + 4] == GBA_LAYER_OBJ, "glitch: floor, sky and a translucent sprite");
	put16(io, 0x14, 4);
	gba_field_mask(&v, mask);
	CHECK(mask[3] == 1 && mask[4] == 3, "glitch: a half tile of scroll");
	put16(io, 0, 0x1340);
	put16(io, 8, 0x0900);
	put16(vram, 0x4800, 1);
	gba_field_mask(&v, mask);
	CHECK(!mask[0] && !mask[4 * 240 + 4] && mask[4 * 240 + 8] == GBA_LAYER_OBJ, "glitch: BG0 above both floor and sprite");
	/* With sprites disabled, compare the fast opacity pass to the actual
	 * palette indices, including flipped tiles and wrap in both axes. */
	put16(io, 0, 0x0600);
	for (int i = 0; i < 0x10000; ++i) vram[i] = (uint8_t)((i * 13 + i / 37) & (i % 3 ? 0x71 : 0));
	for (int wide = 0; wide < 2; ++wide) {
		put16(io, 0x0A, 0xC800u | ((unsigned)wide << 7));
		put16(io, 0x0C, 0x5104);
		put16(io, 0x14, 507);
		put16(io, 0x16, 391);
		put16(io, 0x18, 19);
		put16(io, 0x1A, 254);
		gba_field_mask(&v, mask);
		GbaBg a = gba_bg(io, 1), b = gba_bg(io, 2);
		int wrong = 0;
		for (int y = 0; y < 160; ++y)
			for (int x = 0; x < 240; ++x) {
				bool floor = gba_bg_pixel(vram, &a, x, y) || gba_bg_pixel(vram, &b, x, y);
				wrong += mask[y * 240 + x] != (floor ? 1 : 3);
			}
		CHECK(!wrong, "glitch: %d pixels disagree with the two backgrounds (wide %d)", wrong, wide);
	}
}

/* One synthetic look. Moving the camera by a fraction of a tile, or
 * drawing a window of the map on another thread, keeps the same pixels
 * at the same place in the world. */
static void test_glitch_field(bool sparse) {
	enum { W = 160, H = 96 };
	static uint32_t whole[W * H], part[W * H];
	static uint8_t mask[W * H];
	static uint16_t entries[2 * 24 * 16];
	uint8_t tiles[32];
	memset(tiles, 0x21, sizeof tiles);
	for (int i = 0; i < 24 * 16; ++i) entries[i] = 1;
	NetmapLook look = { entries, 24, 16, { { tiles }, { sizeof tiles }, { 32 }, { 0 }, 6 } };
	put16(look.gfx.pal, 2, 0x1F);
	put16(look.gfx.pal, 4, 0x3E0);
	static PictureInk colours[256];   /* (the small handhelds' drawing takes them made) */
	for (unsigned k = 1; k < 3; ++k) colours[k] = picture_ink(gba_shown(gba_rd16(look.gfx.pal, 2 * k)));
	GlitchField f = { .looks = &look, .n = 1, .seed = 3, .tick = 113, .x = -80, .y = -48,
		.colours = sparse ? colours : NULL, .sx = 80, .sy = 48, .arms = true, .tip = { { -64, 13 }, { 58, 36 } }, .strength = 82, .shown = -1 };
	memset(mask, 1, sizeof mask);
	mask[0] = 0;
	mask[48 * W + 80] = GBA_LAYER_OBJ;
	for (int i = 0; i < W * H; ++i) whole[i] = part[i] = 0xFF202020u;
	if (sparse) glitch_sparse_draw(&f, &(GlitchPicture){ 0, 0, W, H, W, whole, mask });
	else glitch_field_draw(&f, &(GbaWindow){ 0, 0, W, H, W, whole, NULL }, mask, NULL);
	CHECK(whole[0] == 0xFF202020u && whole[48 * W + 80] == whole[0], "glitch: HUD and body over the pulse");
	int red = 0, green = 0;
	for (int i = 0; i < W * H; ++i) {
		red += (whole[i] & 255) > 145 && (whole[i] >> 8 & 255) < 70;
		green += (whole[i] >> 8 & 255) > 145 && (whole[i] & 255) < 70;
	}
	CHECK(red > 80 && green > 80, "glitch: both colours from the borrowed tiles, %d red, %d green", red, green);
	f.x += 5; f.sx -= 5;
	int at = 23 * W + 5;
	if (sparse) glitch_sparse_draw(&f, &(GlitchPicture){ 0, 23, W - 5, H - 23, W, part + at, mask + at });
	else glitch_field_draw(&f, &(GbaWindow){ 0, 23, W - 5, H - 23, W, part + at, NULL }, mask + at, NULL);
	for (int y = 23; y < H; ++y) {
		int i = y * W + 5;
		CHECK(!memcmp(whole + i, part + i, (W - 5) * sizeof *part), "glitch: world row %d moved with the camera", y);
	}
}

static void test_world(void) {
	static uint16_t tiles[2][40 * 30];
	static uint32_t map[64 * 64], sky[64 * 64];
	video_make();
	memset(tiles, 0, sizeof tiles);
	tiles[0][5 * 40 + 5] = 1 | 2 << 12;   /* tile 1 in palette 2 at the map's tile (5, 5) */
	put16(pal, 0, 0x7C00);                /* the backdrop blue */
	put16(pal, (2 * 16 + 1) * 2, 0x7FFF); /* palette 2's colour 1 white */
	GbaWorld g = { vram, pal, io, { tiles[0], tiles[1] }, 40, 30, 0, 0 };
	gba_world(&g, &(GbaWindow){ 0, 0, 64, 64, 64, map, sky });
	CHECK(map[44 * 64 + 44] == 0xFFFFFFFFu, "world: the tile's pixel white at (44, 44): %08x", (unsigned)map[44 * 64 + 44]);
	CHECK(!map[0] && sky[0] == 0xFFFF0000u, "world: none at (0, 0), the backdrop blue behind: %08x", (unsigned)sky[0]);
	/* (the frame 8 pixels into the map: the tile 8 to the left) */
	g.ox = 8;
	gba_world(&g, &(GbaWindow){ 0, 0, 64, 64, 64, map, sky });
	CHECK(map[44 * 64 + 36] && !map[44 * 64 + 44], "world: the map's place moves its picture");
	/* (BG1 faded to black: BLDCNT's mode 3 on it, BLDY 16) */
	put16(io, 0x50, 0x00C2);
	put16(io, 0x54, 16);
	gba_world(&g, &(GbaWindow){ 0, 0, 64, 64, 64, map, sky });
	CHECK(map[44 * 64 + 36] == 0xFF000000u && sky[0] == 0xFFFF0000u, "world: a fade on BG1 alone");
}

/* A scene of one platform: floor at columns 100-139, ground rows 60-99,
 * ten rows of side under it, a sprite standing on it at columns 118-122, rows
 * 50-69, and BG0 at the frame's corner */
static VoxScene scene;
static VoxGround ground;
static GbaLayers layers;
static uint32_t frame[VOX_N], lit_map[VOX_WN], lit_sprite[VOX_SN], out[VOX_N];

static int window(int x, int y) { return (y + VOX_UP) * VOX_WW + x + VOX_LEFT; }

static void scene_make(void) {
	memset(&scene, 0, sizeof scene);
	memset(&ground, 0, sizeof ground);
	memset(&layers, 0, sizeof layers);
	memset(layers.top, GBA_LAYER_NONE, sizeof layers.top);
	memset(layers.under, GBA_LAYER_NONE, sizeof layers.under);
	for (int y = 60; y < 110; ++y)
		for (int x = 100; x < 140; ++x) {
			scene.map[window(x, y)] = 0xFF808080u;
			if (y < 100) ground.floor[(y + VOX_UP + VOX_MARGIN) * VOX_GW + x + VOX_LEFT + VOX_MARGIN] = 1;
		}
	for (int y = 50; y < 70; ++y)
		for (int x = 118; x <= 122; ++x) {
			layers.top[y * VOX_W + x] = GBA_LAYER_OBJ;
			layers.obj[y * VOX_W + x] = 1;
			frame[y * VOX_W + x] = 0x00204060u;
		}
	layers.x[0] = 118; layers.y[0] = 50; layers.w[0] = 8; layers.h[0] = 32;
	layers.top[0] = 0;
	layers.hud[0] = 1;
}

/* An area game's gauge, in front of everybody in the corner across from the
 * HP, is the HUD's; whoever stands there with people's priority is a body,
 * and so is a battle's. In the HP's own corner the same: its digits, and a
 * piece of somebody who walks behind them */
static void test_corner(void) {
	scene_make();
	for (int y = 4; y < 20; ++y)
		for (int x = 200; x < 230; ++x) {
			layers.top[y * VOX_W + x] = GBA_LAYER_OBJ;
			layers.obj[y * VOX_W + x] = 2;
		}
	layers.x[1] = 200; layers.y[1] = 4; layers.w[1] = 32; layers.h[1] = 16;
	voxel_lift(&layers, NULL, 0, frame, &ground, &scene);
	CHECK(scene.hud[10 * VOX_W + 210] == 1 && scene.nbodies == 1, "corner: a gauge in front of everybody is the HUD's: %d bodies", scene.nbodies);
	voxel_lift(&layers, NULL, -10, frame, &ground, &scene);
	CHECK(!scene.hud[10 * VOX_W + 210] && scene.nbodies == 2, "corner: ... on a map alone: %d bodies", scene.nbodies);
	for (int y = 4; y < 20; ++y)
		for (int x = 200; x < 230; ++x) layers.prio[y * VOX_W + x] = 2;
	voxel_lift(&layers, NULL, 0, frame, &ground, &scene);
	CHECK(!scene.hud[10 * VOX_W + 210] && scene.nbodies == 2, "corner: somebody who stands there is a body: %d bodies", scene.nbodies);
	scene_make();
	for (int y = 2; y < 10; ++y)
		for (int x = 21; x < 37; ++x) {
			layers.top[y * VOX_W + x] = GBA_LAYER_OBJ;
			layers.obj[y * VOX_W + x] = 2;
			layers.prio[y * VOX_W + x] = 1;
		}
	layers.x[1] = 21; layers.y[1] = 2; layers.w[1] = 16; layers.h[1] = 8;
	voxel_lift(&layers, NULL, 0, frame, &ground, &scene);
	CHECK(scene.hud[5 * VOX_W + 30] == 1 && scene.nbodies == 1, "corner: the HP's digits are the HUD's: %d bodies", scene.nbodies);
	for (int y = 2; y < 10; ++y)
		for (int x = 21; x < 37; ++x) layers.prio[y * VOX_W + x] = 2;
	voxel_lift(&layers, NULL, 0, frame, &ground, &scene);
	CHECK(!scene.hud[5 * VOX_W + 30] && scene.nbodies == 2, "corner: a crest behind them is somebody's: %d bodies", scene.nbodies);
}

static void test_lift(void) {
	scene_make();
	voxel_lift(&layers, NULL, 0, frame, &ground, &scene);
	CHECK(scene.kind[window(110, 65)] == VOX_TOP && scene.gy[window(110, 65)] == 65, "lift: a top on its own ground row");
	CHECK(scene.kind[window(110, 105)] == VOX_WALL && scene.gy[window(110, 105)] == 100, "lift: a side hangs from the edge above: row %d", scene.gy[window(110, 105)]);
	CHECK(scene.kind[window(50, 65)] == VOX_SKY, "lift: the sky where the map has nothing");
	CHECK(scene.nbodies == 1 && scene.bodies[1].gy == 70 && scene.bodies[1].x0 == 118 && scene.bodies[1].y0 == 50, "lift: one body on its feet: %d at row %d", scene.nbodies,
		scene.bodies[1].gy);
	CHECK(scene.sprite[vox_sprite(120, 60)] == 0xFF204060u && scene.body[vox_sprite(120, 60)] == 1, "lift: the sprite's colour from the frame");
	CHECK(scene.hud[0] == 1 && !scene.hud[60 * VOX_W + 120], "lift: BG0 is the HUD's, a sprite on the floor is not");
	/* (a pad lying on the floor, and past its edge: the floor's colour there, floor where there was none) */
	layers.lying[65 * VOX_W + 110] = layers.lying[65 * VOX_W + 90] = 0xFF00FF00u;
	voxel_lift(&layers, NULL, 0, frame, &ground, &scene);
	CHECK(scene.map[window(110, 65)] == 0xFF00FF00u && scene.kind[window(110, 65)] == VOX_TOP && scene.nbodies == 1, "lift: what lies on the floor is the floor's");
	CHECK(scene.map[window(90, 65)] == 0xFF00FF00u && scene.kind[window(90, 65)] == VOX_TOP && scene.gy[window(90, 65)] == 65, "lift: ... and floor where the map had none");
	layers.lying[65 * VOX_W + 110] = layers.lying[65 * VOX_W + 90] = 0;
	scene.map[window(110, 65)] = 0xFF808080u;
	scene.map[window(90, 65)] = 0;
	/* (art beside the floor, under no edge: the scenery's, flat; a long run under an edge too) */
	for (int x = 150; x < 160; ++x) scene.map[window(x, 65)] = 0xFF808080u;
	for (int y = 110; y < 150; ++y) scene.map[window(100, y)] = 0xFF808080u;
	voxel_lift(&layers, NULL, 0, frame, &ground, &scene);
	CHECK(scene.kind[window(155, 65)] == VOX_TOP && scene.gy[window(155, 65)] == 65, "lift: art beside the floor lies flat");
	CHECK(scene.kind[window(100, 105)] == VOX_TOP && scene.kind[window(104, 105)] == VOX_TOP && scene.kind[window(120, 105)] == VOX_WALL,
		"lift: a long run under an edge is more floor, a short one beside it too, one apart from it a side");
	/* (a stair: a ramp 20 rows high where the floor was, at columns 100-119; the pixel 10 rows up its ground row shows it 10 high) */
	for (int y = 60; y < 100; ++y)
		for (int x = 100; x < 120; ++x) {
			int at = (y + VOX_UP + VOX_MARGIN) * VOX_GW + x + VOX_LEFT + VOX_MARGIN;
			ground.floor[at] = 0;
			ground.ramp[at] = (uint8_t)(1 + (99 - y) / 2);
		}
	ground.z[1] = 20;
	ground.ramps = true;
	voxel_lift(&layers, NULL, 0, frame, &ground, &scene);
	CHECK(scene.kind[window(110, 70)] == VOX_TOP && scene.gy[window(110, 70)] - 70 >= 9 && scene.gy[window(110, 70)] - 70 <= 11, "lift: a ramp's pixel stands as high as it shows: %d",
		scene.gy[window(110, 70)] - 70);
	CHECK(scene.kind[window(130, 70)] == VOX_TOP && scene.gy[window(130, 70)] == 70, "lift: ... and the floor beside it lies on the ground");
}

/* Somebody the frame's lower edge cuts at the knees: with the rows past it
 * they stand on their feet, under the frame, and a lower camera shows their
 * legs, where BN6's own shows none. A piece that is the HUD's stays out. */
static void test_cut_by_the_edge(void) {
	static GbaPast past;
	scene_make();
	memset(&past, 0, sizeof past);
	for (int y = 140; y < 200; ++y)
		for (int x = 100; x < 140; ++x) ground.floor[(y + VOX_UP + VOX_MARGIN) * VOX_GW + x + VOX_LEFT + VOX_MARGIN] = 1;
	for (int x = 118; x <= 122; ++x) {
		for (int y = 140; y < 160; ++y) {
			layers.top[y * VOX_W + x] = GBA_LAYER_OBJ;
			layers.obj[y * VOX_W + x] = 2;
			frame[y * VOX_W + x] = 0x00204060u;
		}
		for (int y = 160; y < 172; ++y) {
			past.obj[past_at(x, y)] = 3;
			past.stand[past_at(x, y)] = 0xFF0000F0u;
		}
	}
	voxel_lift(&layers, NULL, 0, frame, &ground, &scene);
	CHECK(scene.nbodies == 2 && scene.bodies[2].gy == 160, "edge: cut by it they stood on the frame's last row: %d", scene.bodies[2].gy);
	voxel_lift(&layers, &past, 0, frame, &ground, &scene);
	CHECK(scene.nbodies == 2 && scene.bodies[2].gy == 172 && scene.bodies[2].y0 == 140 && scene.bodies[2].y1 == 171, "edge: one body on its own feet: %d at row %d", scene.nbodies,
		scene.bodies[2].gy);
	VoxLook look = voxel_look_default();
	look.debug = 1;
	voxel_light(&scene, &ground, &look, lit_map, lit_sprite);
	lit_sprite[vox_sprite(120, 165)] = 0xFF0000F1u;
	for (int pitch = 30; pitch >= 25; pitch -= 5) {
		voxel_draw(&scene, lit_map, lit_sprite, &look, &(VoxCamera){ (float)pitch, 1.0f, 0.0f, 120.0f, 80.0f, 0.0f }, 1, out);
		int shown = 0;
		for (int y = 0; y < VOX_H; ++y) shown += out[y * VOX_W + 120] == 0xFF0000F1u;
		CHECK(shown == (pitch == 30 ? 0 : 1), "edge: at %d degrees the leg's pixel on %d rows", pitch, shown);
	}
	layers.y[2] = 150; layers.w[2] = layers.h[2] = 32;
	voxel_lift(&layers, &past, 96, frame, &ground, &scene);
	CHECK(!scene.sprite[vox_sprite(120, 165)], "edge: a chat box's piece is no part of the world");
}

static unsigned red(uint32_t c) { return c & 0xFF; }

static void test_light_and_draw(void) {
	scene_make();
	voxel_lift(&layers, NULL, 0, frame, &ground, &scene);
	VoxLook look = voxel_look_default();
	voxel_light(&scene, &ground, &look, lit_map, lit_sprite);
	/* (the sun from the front left: the shadow falls behind the body, to its right) */
	CHECK(red(lit_map[window(123, 66)]) < red(lit_map[window(104, 66)]), "light: the floor behind the body is in its shadow: %u against %u",
		red(lit_map[window(123, 66)]), red(lit_map[window(104, 66)]));
	CHECK(red(lit_map[window(104, 105)]) < red(lit_map[window(104, 66)]), "light: a side is darker than a top");
	CHECK(lit_sprite[vox_sprite(120, 60)] && !lit_sprite[0], "light: the sprite lit, nothing where it is not");
	/* (BN6's own camera, the look's soft layers off: every face where the frame has its pixel) */
	look.debug = 1;
	voxel_light(&scene, &ground, &look, lit_map, lit_sprite);
	VoxCamera cam = { 30.0f, 1.0f, 0.0f, 120.0f, 70.0f, 0.0f };
	CHECK(voxel_draw(&scene, lit_map, lit_sprite, &look, &cam, 1, out), "draw: a picture at 1x");
	CHECK(out[65 * VOX_W + 110] == lit_map[window(110, 65)] && out[105 * VOX_W + 110] == lit_map[window(110, 105)], "draw: at BN6's camera a top and a side stay in place");
	CHECK(out[60 * VOX_W + 120] == lit_sprite[vox_sprite(120, 60)], "draw: ... and the sprite before the floor");
	/* (a lower camera: the floor's rows closer, the side longer) */
	cam.pitch = 20.0f;
	voxel_draw(&scene, lit_map, lit_sprite, &look, &cam, 1, out);
	int tops = 0, sides = 0;
	for (int y = 0; y < VOX_H; ++y) {
		tops += out[y * VOX_W + 105] == lit_map[window(105, 65)];
		sides += out[y * VOX_W + 105] == lit_map[window(105, 105)];
	}
	CHECK(tops > 20 && tops < 32 && sides >= 1, "draw: at 20 degrees %d rows of top (40 at 30, 27 by the angle), the side still shown (%d)", tops, sides);
}

/* The floor's shadow on the sky under it runs on to the picture's edge: its
 * first columns, with nothing to their left to read it from, as dark as the
 * next (they stayed light, a straight line down the sky) */
static void test_sky_shade(void) {
	scene_make();
	memset(ground.floor, 0, sizeof ground.floor);
	memset(scene.map, 0, sizeof scene.map);
	for (int y = 60; y < 90; ++y)
		for (int x = -VOX_LEFT; x < 60; ++x) {
			scene.map[window(x, y)] = 0xFF808080u;
			ground.floor[(y + VOX_UP + VOX_MARGIN) * VOX_GW + x + VOX_LEFT + VOX_MARGIN] = 1;
		}
	for (int i = 0; i < VOX_WN; ++i) scene.sky[i] = 0xFF808080u;
	voxel_lift(&layers, NULL, 0, frame, &ground, &scene);
	VoxLook look = voxel_look_default();
	voxel_light(&scene, &ground, &look, lit_map, lit_sprite);
	VoxCamera cam = { 30.0f, 1.0f, 0.0f, 120.0f, 70.0f, 0.0f };
	voxel_draw(&scene, lit_map, lit_sprite, &look, &cam, 1, out);
	unsigned edge = red(out[96 * VOX_W + 3]), next = red(out[96 * VOX_W + 12]), open = red(out[96 * VOX_W + 200]);
	CHECK(edge <= next + 3 && next + 8 < open, "draw: the floor's shadow on the sky up to the edge: %u, %u beside it, %u out of it", edge, next, open);
}

/* `c` as BN6's fade to white leaves it, `by` of 255 */
static uint32_t faded(uint32_t c, unsigned by) {
	uint32_t f = c & 0xFF000000u;
	for (int s = 0; s < 24; s += 8) f |= ((c >> s & 0xFF) + (255 - (c >> s & 0xFF)) * by / 255) << s;
	return f;
}

#define FADE_SCALE 3   /* (large enough for each voxel's edges) */
static uint32_t whole[VOX_N * FADE_SCALE * FADE_SCALE], fading[VOX_N * FADE_SCALE * FADE_SCALE];

/* The scene, its every colour that far faded, lit and drawn */
static void fade_draw(unsigned by, float pitch, uint32_t *to) {
	scene_make();
	for (int i = 0; i < VOX_WN; ++i) {
		scene.sky[i] = faded(0xFF604020u, by);
		if (scene.map[i]) scene.map[i] = faded(scene.map[i], by);
	}
	for (int i = 0; i < VOX_N; ++i) frame[i] = faded(frame[i], by);
	voxel_lift(&layers, NULL, 0, frame, &ground, &scene);
	VoxLook look = voxel_look_default();
	look.veil = by * 0x010101u;
	voxel_light(&scene, &ground, &look, lit_map, lit_sprite);
	voxel_draw(&scene, lit_map, lit_sprite, &look, &(VoxCamera){ pitch, 1.0f, 0.0f, 120.0f, 70.0f, 0.0f }, FADE_SCALE, to);
}

/* BN6's fade to white lies over the lit picture, not under its light: at
 * its end the picture is white and nothing else (a jack-in's flash showed
 * Lan's room as white card with grey shadows), and halfway there each pixel
 * is halfway */
static void test_white_fade(void) {
	for (int pitch = 25; pitch <= 30; pitch += 5) {
		fade_draw(0, (float)pitch, whole);
		fade_draw(128, (float)pitch, fading);
		int off = 0, grey = 0;
		for (int i = 0; i < VOX_N * FADE_SCALE * FADE_SCALE; ++i) {
			uint32_t want = faded(whole[i], 128);
			for (int s = 0; s < 24; s += 8) off += abs((int)(want >> s & 0xFF) - (int)(fading[i] >> s & 0xFF)) > 3;
		}
		fade_draw(255, (float)pitch, fading);
		for (int i = 0; i < VOX_N * FADE_SCALE * FADE_SCALE; ++i) grey += fading[i] != 0xFFFFFFFFu;
		CHECK(!off, "fade: at %d degrees %d channels of the half-faded picture are not halfway to white", pitch, off);
		CHECK(!grey, "fade: at %d degrees %d pixels of a picture faded to white are not white", pitch, grey);
	}
}

int test_voxel(void) {
	failures = 0;
	test_layers();
	test_world();
	test_field_mask();
	test_glitch_field(false);
	test_glitch_field(true);
	test_past();
	test_laid();
	test_lift();
	test_corner();
	test_cut_by_the_edge();
	test_light_and_draw();
	test_sky_shade();
	test_white_fade();
	return failures;
}
