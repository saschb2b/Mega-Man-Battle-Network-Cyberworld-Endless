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
	GbaVideo v = { vram, oam, io, pal, NULL };
	CHECK(gba_layers(&v, &l), "layers: mode 0 is read");
	CHECK(l.top[0] == 1 && l.under[0] == 1 && l.bg_prio[1] == 3, "layers: BG1's tile shows at (0, 0): %d", l.top[0]);
	CHECK(l.top[4 * 240 + 4] == GBA_LAYER_OBJ && l.obj[4 * 240 + 4] == 1 && l.under[4 * 240 + 4] == 1, "layers: the sprite over BG1 at (4, 4)");
	CHECK(l.top[20 * 240 + 20] == GBA_LAYER_NONE && !l.obj[20 * 240 + 20], "layers: nothing at (20, 20)");
	CHECK(l.x[0] == 4 && l.y[0] == 4 && l.w[0] == 8 && l.h[0] == 8 && !l.w[1], "layers: the sprite's box, and none for one that is off");
	/* (a blended sprite is marked; a sprite under the background of a lower priority's number is not on top) */
	put16(oam, 0, 4 | 1 << 10);
	put16(oam, 4, 2 | 3 << 10);
	put16(io, 0x0A, 0x0802);
	gba_layers(&v, &l);
	CHECK(l.sheer[4 * 240 + 4] == 1 && l.top[4 * 240 + 4] == 1, "layers: a blended sprite of priority 3 under BG1 of priority 2");
	/* (one of priority 3 is somebody behind the map's front layer: the café's cook at his counter) */
	put16(oam, 0, 4);
	gba_layers(&v, &l);
	CHECK(l.obj[4 * 240 + 4] == 1 && l.prio[4 * 240 + 4] == 3 && l.top[4 * 240 + 4] == 1, "layers: one of priority 3 stands behind BG1");
	/* (BG3 before the map's backgrounds by its priority is the HUD's; behind or level with them the sky) */
	put16(io, 0x00, 0x1A40);
	put16(io, 0x0E, 0x0001);
	CHECK(gba_bg3_front(io), "layers: BG3 of priority 1 before BG1 of priority 2");
	put16(io, 0x0E, 0x0002);
	CHECK(!gba_bg3_front(io), "layers: BG3 level with BG1 is the sky");
	put16(io, 0x00, 0x1241);
	CHECK(!gba_layers(&v, &l), "layers: mode 1 is refused");
}

/* Two in palettes of their own, one before the other: the pixels of the one
 * behind are kept, and none of a second piece of the one in front. A blob, one
 * colour and wider than high, is nobody. */
static void test_behind(void) {
	static GbaLayers l;
	video_make();
	GbaVideo v = { vram, oam, io, pal, NULL };
	/* (sprite 0 in palette 1, sprite 1 four columns on in palette 2, sprite 2 a piece more of the first) */
	put16(oam, 4, 2 | 1 << 10 | 1u << 12);
	for (unsigned n = 1; n < 3; ++n) { put16(oam, n * 8, 4); put16(oam, n * 8 + 2, 8); put16(oam, n * 8 + 4, 2 | 1 << 10 | (3 - n) << 12); }
	gba_layers(&v, &l);
	CHECK(l.obj[4 * 240 + 9] == 1 && l.behind[4 * 240 + 9] == 2, "behind: who another palette's sprite covers: %d", l.behind[4 * 240 + 9]);
	CHECK(l.obj[4 * 240 + 13] == 2 && l.behind[4 * 240 + 13] == 3 && !l.behind[4 * 240 + 5], "behind: ... and none where nobody is: %d", l.behind[4 * 240 + 13]);
	/* (a 16x8 of one colour) */
	memset(vram + 0x10000 + 3 * 32, 0x33, 32);
	put16(oam, 2 * 8, 40 | 1u << 14);
	put16(oam, 2 * 8 + 2, 40);
	gba_layers(&v, &l);
	CHECK(l.shadow[2] && l.blob[44 * 240 + 50] == 2 && !l.obj[44 * 240 + 50] && l.top[44 * 240 + 50] == GBA_LAYER_NONE, "behind: a blob is no sprite: %d", l.blob[44 * 240 + 50]);
	CHECK(!l.shadow[0] && !l.blob[4 * 240 + 5], "behind: ... and nobody a blob");
}

/* The sprites past the screen's edge, by the y BN6 keeps them at: one the
 * upper edge cuts, one wholly under the screen, one wholly over it, one
 * the left edge cuts and one past it. Not one in front of everybody, a
 * blended one, or an entry BN6 parks, though its tile holds pixels. */
static void test_past(void) {
	static GbaPast p;
	static const unsigned ys[] = { 252, 164, 236, 100, 130, 164, 164 | 1 << 10 }, xs[] = { 4, 24, 44, 508, 480, 104, 124 }, prio[] = { 2, 2, 2, 3, 2, 1, 2 };
	video_make();
	put16(pal, 0x200 + (16 + 3) * 2, 0x03E0);
	memset(vram + 0x10000, 0x33, 32);
	for (unsigned n = 0; n < 7; ++n) {
		put16(oam, n * 8, ys[n]);
		put16(oam, n * 8 + 2, xs[n]);
		put16(oam, n * 8 + 4, 2 | prio[n] << 10 | 1u << 12);
	}
	put16(oam, 7 * 8, 0x00F0); put16(oam, 7 * 8 + 2, 0); put16(oam, 7 * 8 + 4, 0x0C00);
	gba_obj_past(&(GbaVideo){ vram, oam, io, pal, NULL }, &p);
	CHECK(p.obj[gba_wide(4, -1)] == 1 && p.stand[gba_wide(4, -1)] == 0xFF00FF00u && p.bank[0] == 1 && !p.obj[gba_wide(4, -5)], "past: the rows of a sprite the upper edge cuts");
	CHECK(!p.obj[gba_wide(4, 0)], "past: none of what the screen itself shows");
	CHECK(p.obj[gba_wide(24, 164)] == 2 && !p.obj[gba_wide(24, 163)] && p.obj[gba_wide(24, 171)] == 2 && !p.obj[gba_wide(24, 172)], "past: one wholly under the screen");
	CHECK(p.obj[gba_wide(44, -20)] == 3 && p.obj[gba_wide(44, -13)] == 3 && !p.obj[gba_wide(44, -12)], "past: one wholly over it");
	CHECK(p.obj[gba_wide(-4, 100)] == 4 && p.obj[gba_wide(-1, 107)] == 4 && !p.obj[gba_wide(0, 100)], "past: the columns of one the left edge cuts");
	CHECK(p.obj[gba_wide(-32, 130)] == 5 && !p.obj[gba_wide(-24, 130)], "past: one wholly past it");
	CHECK(!p.obj[gba_wide(104, 164)] && !p.obj[gba_wide(124, 164)], "past: none in front of everybody, none blended");
	CHECK(!p.pad[gba_wide(0, -16)] && !p.obj[gba_wide(0, -16)], "past: no entry BN6 has parked");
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
	CHECK(l.pad[90 * 240 + 70] == 0xFF00FF00u && !l.obj[90 * 240 + 70], "laid: a pad is the floor's");
	CHECK(l.obj[90 * 240 + 110] == 2 && l.pad[90 * 240 + 110] == 0xFF00FF00u, "laid: whoever stands on it still a sprite, the pad under them");
	/* (the pad under the screen, by the y BN6 keeps it at, and nobody's by an entry that is off) */
	obj32(3, 100, 186, 1);
	obj32(4, 68, 186, 1);
	memset(laid, 0, sizeof laid);
	gba_obj_lay(oam, 100, 200, laid);
	gba_obj_past(&v, &p);
	CHECK(laid[3] && laid[4] && p.pad[gba_wide(70, 190)] == 0xFF00FF00u && !p.obj[gba_wide(70, 190)], "laid: past the edge too");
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
	GbaVideo v = { vram, oam, io, NULL, NULL };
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
	GbaWorld g = { vram, pal, io, { tiles[0], tiles[1] }, 40, 30, 0, 0, false, NULL };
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

/* A battle's two backgrounds: the one in front its field, the one behind it
 * its backdrop, which is the sky's (as a map's floor, its planets were lit) */
static void test_battle_world(void) {
	static uint32_t map[64 * 64], sky[64 * 64];
	video_make();
	put16(io, 0x00, 0x1640);              /* BG1 and BG2 */
	put16(io, 0x0C, 0x0902);              /* BG2: priority 2, its map at 0x4800 */
	put16(vram, 0x4000 + 2 * 1, 1);       /* BG1's second tile too, in palette 0 */
	put16(vram, 0x4800, 1 | 2 << 12);     /* BG2's first, in palette 2 */
	put16(pal, 2, 0x001F);
	put16(pal, (2 * 16 + 1) * 2, 0x03E0);
	GbaWorld g = { .vram = vram, .pal = pal, .io = io, .battle = true };
	gba_world(&g, &(GbaWindow){ 0, 0, 64, 64, 64, map, sky });
	CHECK(map[0] == 0xFF00FF00u && !map[8], "world: a battle's field alone is its map: %08x %08x", (unsigned)map[0], (unsigned)map[8]);
	CHECK(sky[0] == 0xFF0000FFu && sky[8] == 0xFF0000FFu, "world: ... its backdrop behind it the sky: %08x", (unsigned)sky[8]);
	g.battle = false;
	gba_world(&g, &(GbaWindow){ 0, 0, 64, 64, 64, map, sky });
	CHECK(map[8] == 0xFF0000FFu, "world: on a map both are the map's");
}

/* A scene of one platform: floor at columns 100-139, ground rows 60-99,
 * ten rows of side under it, somebody standing on it at columns 116-123,
 * rows 50-69, and BG0 at the frame's corner */
static VoxScene scene;
static VoxGround ground;
static GbaLayers layers;
static VoxPicture lit;
static uint32_t frame[VOX_N], out[VOX_N * 9];

#define GREY 0xFF808080u

static void floor_put(int x, int gy, unsigned bits) { ground.floor[(gy + VOX_GU) * VOX_GW + x + VOX_GL] = (uint8_t)bits; }

/* Sprite `n` over columns x0 to x1 and rows y0 to y1, in one colour and palette `bank` */
static void sprite_put(int n, int x0, int y0, int x1, int y1, uint32_t colour, int bank) {
	for (int y = y0; y <= y1; ++y)
		for (int x = x0; x <= x1; ++x) {
			int i = y * VOX_W + x;
			if (layers.obj[i] && layers.bank[layers.obj[i] - 1] != bank) layers.behind[i] = layers.obj[i];
			layers.top[i] = GBA_LAYER_OBJ;
			layers.obj[i] = (uint8_t)(n + 1);
			layers.prio[i] = 2;
			frame[i] = colour & 0xFFFFFFu;
		}
	layers.x[n] = (int16_t)x0; layers.y[n] = (int16_t)y0;
	layers.w[n] = (uint8_t)(x1 - x0 + 1); layers.h[n] = (uint8_t)(y1 - y0 + 1);
	layers.bank[n] = (uint8_t)bank;
}

/* ... and a blob of BN6's, `bank` its owner's */
static void blob_put(int n, int x0, int y0, int x1, int y1, int bank) {
	for (int y = y0; y <= y1; ++y) memset(&layers.blob[y * VOX_W + x0], 3, (size_t)(x1 - x0 + 1));
	layers.x[n] = (int16_t)x0; layers.y[n] = (int16_t)y0;
	layers.w[n] = (uint8_t)(x1 - x0 + 1); layers.h[n] = (uint8_t)(y1 - y0 + 1);
	layers.bank[n] = (uint8_t)bank;
	layers.shadow[n] = true;
}

/* The scene, its floor alone */
static void floor_make(void) {
	memset(&scene, 0, sizeof scene);
	memset(&ground, 0, sizeof ground);
	memset(&layers, 0, sizeof layers);
	memset(layers.top, GBA_LAYER_NONE, sizeof layers.top);
	memset(layers.under, GBA_LAYER_NONE, sizeof layers.under);
	ground.known = true;
	for (int i = 0; i < VOX_WN; ++i) scene.sky[i] = 0xFF604020u;
	for (int y = 60; y < 110; ++y)
		for (int x = 100; x < 140; ++x) {
			scene.map[vox_at(x, y)] = GREY;
			if (y < 100) floor_put(x, y, 1);
		}
	layers.top[0] = layers.under[0] = 0;
	layers.hud[0] = 1;
}

static void scene_make(void) {
	floor_make();
	sprite_put(0, 116, 50, 123, 69, 0x00204060u, 1);
}

static void lift_by(int hud_rows, const GbaPast *past, bool battle) {
	voxel_lift(&(VoxFrame){ .layers = &layers, .past = past, .shown = frame, .hud_rows = hud_rows, .battle = battle, .first = true }, &ground, &scene);
}
static void lift(void) { lift_by(0, NULL, false); }

/* An area game's gauge, in front of everybody in the corner across from the
 * HP, is the HUD's; whoever stands there with people's priority is a body,
 * and so is a battle's. In the HP's own corner the same: its digits, and a
 * piece of somebody who walks behind them */
static void test_corner(void) {
	static const struct { int x0, y0, x1, y1; const char *what; } at[] = { { 200, 4, 229, 19, "a gauge" }, { 21, 2, 36, 9, "the HP's digits" } };
	for (int k = 0; k < 2; ++k) {
		int i = (at[k].y0 + 3) * VOX_W + at[k].x0 + 9;
		scene_make();
		sprite_put(1, at[k].x0, at[k].y0, at[k].x1, at[k].y1, 0x00FFFFFFu, 4);
		for (int j = 0; j < VOX_N; ++j) if (layers.obj[j] == 2) layers.prio[j] = 1;
		lift();
		CHECK(scene.hud[i] == 1 && scene.nbodies == 1, "corner: %s in front of everybody the HUD's: %d bodies", at[k].what, scene.nbodies);
		lift_by(-1, NULL, true);
		CHECK(!scene.hud[i] && scene.nbodies == 2, "corner: ... on a map alone: %d bodies", scene.nbodies);
		for (int j = 0; j < VOX_N; ++j) if (layers.obj[j] == 2) layers.prio[j] = 2;
		lift();
		CHECK(!scene.hud[i] && scene.nbodies == 2, "corner: somebody who stands there is a body: %d bodies", scene.nbodies);
	}
}

/* A film's take leaves a battle's HUD out, and who stood under it is whole:
 * MegaMan lost his head to BATTLE START! for as long as it stood there.
 * Somebody at (44, 60), a sign over their upper half, one of BG0's windows
 * over the lower right with a sprite on it; a sign over a shadow of BN6's,
 * and somebody else half behind both. */
static void test_bare(void) {
	static const struct { int x, y; uint32_t want; const char *what; } at[] = { { 46, 61, 0xFF0003E0u, "a sign" }, { 46, 57, 0, "a sign over the floor" },
		{ 49, 65, 0xFF0003E0u, "a window with a sprite on it" }, { 54, 65, 0, "a window over the floor" }, { 102, 62, 0, "a sign over a shadow" },
		{ 106, 62, 0xFF00001Fu, "a sign and a shadow over somebody" }, { 45, 66, 0xFFABCDEFu, "nothing" } };
	static const struct { unsigned a0, x, prio, bank; } piece[] = { { 56, 44, 0, 10 }, { 60, 44, 2, 1 }, { 64, 48, 0, 4 },
		{ 60, 100, 0, 10 }, { 60 | 1u << 10, 100, 2, 1 }, { 60, 104, 2, 3 } };
	static uint32_t lut[0x8000];
	video_make();
	floor_make();
	for (unsigned c = 0; c < 0x8000; ++c) lut[c] = 0xFF000000u | c;
	for (int i = 0; i < VOX_N; ++i) frame[i] = 0x00ABCDEFu;
	put16(pal, 0x200 + (3 * 16 + 3) * 2, 0x001F);
	put16(io, 0x00, 0x1340);
	put16(io, 0x08, 0x0900);
	put16(vram, 0x4800 + (8 * 32 + 6) * 2, 1);
	for (unsigned n = 0; n < 6; ++n) { put16(oam, n * 8, piece[n].a0); put16(oam, n * 8 + 2, piece[n].x); put16(oam, n * 8 + 4, 2 | piece[n].prio << 10 | piece[n].bank << 12); }
	GbaVideo v = { vram, oam, io, pal, NULL };
	const VoxFrame whole = { .layers = &layers, .shown = frame, .hud_rows = -40, .battle = true, .first = true };
	gba_layers(&v, &layers);
	voxel_lift(&whole, &ground, &scene);
	CHECK(scene.hud[61 * VOX_W + 46] && scene.hud[65 * VOX_W + 49] && scene.hud[65 * VOX_W + 54] && scene.bodies[1].shown < 64, "bare: the HUD over them in a frame of the game: %d", scene.bodies[1].shown);
	VoxFrame f = whole;
	for (unsigned green = 0; green < 0x400; green += 0x3E0) {   /* (a frame before it, their colour another) */
		put16(pal, 0x200 + (16 + 3) * 2, green);
		put16(oam, 8 + 4, 2 | 2 << 10 | (green ? 1u : 3u) << 12);
		f = whole;
		gba_layers(&v, &layers);
		voxel_bare(&f, &layers, &v, lut);
	}
	voxel_lift(&f, &ground, &scene);
	int hud = 0;
	for (int i = 0; i < VOX_N; ++i) hud += scene.hud[i];
	CHECK(!hud && scene.nbodies == 2 && scene.bodies[1].shown == 64 && scene.bodies[2].shown == 64, "bare: %d pixels of the HUD, two bodies whole: %d and %d of 64 pixels", hud,
		scene.bodies[1].shown, scene.bodies[2].shown);
	for (int k = 0; k < 7; ++k) {
		uint32_t c = scene.sprite[vox_sprite(at[k].x, at[k].y)];
		CHECK(c == at[k].want, "bare: under %s: %08x, not %08x", at[k].what, (unsigned)c, (unsigned)at[k].want);
	}
	CHECK(oam[1] == 0 && f.shown != frame && frame[61 * VOX_W + 46] == 0x00ABCDEFu, "bare: the game's own sprites and picture as they were");
}

static void test_lift(void) {
	scene_make();
	lift();
	CHECK(scene.gy[vox_at(110, 65)] == 65 && scene.gy[vox_at(110, 105)] == 105 && !scene.side[vox_at(110, 105)], "lift: the floor and its rim lie where they show");
	const VoxBody *b = &scene.bodies[1];
	CHECK(scene.nbodies == 1 && b->gy == 70 && !b->z && b->x0 == 116 && b->y0 == 50 && b->n == 160 && b->shown == 160, "lift: one body on its feet: %d at row %d, %d pixels",
		scene.nbodies, b->gy, b->n);
	CHECK(scene.sprite[vox_sprite(120, 60)] == 0xFF204060u && scene.body[vox_sprite(120, 60)] == 1, "lift: the sprite's colour from the frame");
	CHECK(scene.hud[0] == 1 && !scene.hud[60 * VOX_W + 120], "lift: BG0 is the HUD's, a sprite on the floor is not");
	/* (a pad lying on the floor, and past its edge) */
	layers.pad[65 * VOX_W + 110] = layers.pad[65 * VOX_W + 90] = 0xFF00FF00u;
	lift();
	CHECK(scene.map[vox_at(110, 65)] == 0xFF00FF00u && scene.map[vox_at(90, 65)] == 0xFF00FF00u && scene.pads && scene.nbodies == 1, "lift: a pad is the floor's");
	/* (a raised floor, 32 rows high over ground rows 80-99, its side's eight rows under it) */
	scene_make();
	ground.z[1] = 32;
	for (int x = 160; x < 180; ++x) {
		for (int gy = 80; gy < 100; ++gy) floor_put(x, gy, 2);
		for (int y = 48; y < 76; ++y) scene.map[vox_at(x, y)] = GREY;
	}
	lift();
	CHECK(scene.gy[vox_at(170, 50)] == 82 && !scene.side[vox_at(170, 50)], "lift: a raised floor over its own ground: %d", scene.gy[vox_at(170, 50)]);
	CHECK(scene.gy[vox_at(170, 70)] == 100 && scene.side[vox_at(170, 70)] == 3, "lift: ... and its side under its edge: %d, row %d", scene.gy[vox_at(170, 70)], scene.side[vox_at(170, 70)]);
	/* (a stair: a ramp 20 rows high where the floor was, at columns 100-119) */
	scene_make();
	for (int gy = 60; gy < 100; ++gy)
		for (int x = 100; x < 120; ++x) {
			floor_put(x, gy, 0);
			ground.ramp[(gy + VOX_GU) * VOX_GW + x + VOX_GL] = (uint8_t)(1 + (99 - gy) / 2);
		}
	ground.z[1] = 20;
	ground.ramps = true;
	lift();
	int up = scene.gy[vox_at(110, 70)] - 70;
	CHECK(up >= 9 && up <= 11 && scene.gy[vox_at(130, 70)] == 70, "lift: a ramp's pixel stands as high as it shows, the floor beside it on the ground: %d", up);
}

/* Who the sprites are and where each stands */
static void test_bodies(void) {
	/* (a flame in a palette of its own over somebody: they stay one, hidden pixels and all, and it stands where they do) */
	scene_make();
	blob_put(5, 112, 66, 127, 71, 1);
	blob_put(6, 112, 58, 127, 61, 9);
	sprite_put(1, 110, 56, 130, 60, 0x00FFFFFFu, 3);
	lift();
	const VoxBody *b = &scene.bodies[1], *flame = &scene.bodies[2];
	CHECK(scene.nbodies == 2 && b->n == 160 && b->shown == 120 && b->bank == 2, "bodies: one whom another covers is one: %d, %d pixels, %d of them shown", scene.nbodies, b->n, b->shown);
	CHECK(b->stands && !flame->stands && flame->gy == b->gy, "bodies: what is held stands where its holder does: %d and %d", flame->gy, b->gy);
	CHECK(scene.body2[vox_sprite(120, 58)] == 1 && scene.body[vox_sprite(120, 58)] == 2, "bodies: whose the pixels behind it are");
	/* (one in the air over the blob in their own palette, another's nearer) */
	scene_make();
	blob_put(5, 112, 90, 127, 95, 1);
	blob_put(6, 112, 72, 127, 77, 4);
	lift();
	CHECK(scene.bodies[1].gy == 94 && scene.bodies[1].stands, "bodies: one in the air is over their own blob: %d", scene.bodies[1].gy);
	CHECK(scene.blob[92 * VOX_W + 120] == 1, "bodies: BN6's blob for the light");
	/* (one behind the map's front layer, as the café's cook) */
	for (int i = 0; i < VOX_N; ++i) if (layers.obj[i]) layers.prio[i] = 3;
	lift();
	CHECK(scene.bodies[1].back, "bodies: priority 3 is behind the front layer");
	/* (who warps goes to stripes, each a piece of its own; who stands below them is somebody still) */
	scene_make();
	for (int x = 0; x < 120; x += 2) sprite_put(1, 60 + x, 20, 60 + x, 39, 0x00FFFFFFu, 5);
	lift();
	b = &scene.bodies[scene.nbodies];
	CHECK(scene.nbodies == 61 && b->n == 160 && b->gy == 70, "bodies: one below sixty stripes: %d bodies, the last of %d pixels at row %d", scene.nbodies, b->n, b->gy);
	/* (a battle's marks, in palettes 10 to 14, stand nowhere: an HP under a virus) */
	scene_make();
	sprite_put(1, 110, 75, 130, 82, 0x00FFFFFFu, 14);
	lift_by(0, NULL, true);
	CHECK(scene.nbodies == 1 && scene.hud[78 * VOX_W + 120] == 1, "bodies: a battle's HP is a mark: %d bodies", scene.nbodies);
	lift();
	CHECK(scene.nbodies == 2, "bodies: ... on a map somebody: %d", scene.nbodies);
}

/* Somebody the frame's edge cuts stands on their own feet under it, or is
 * whole to its left; a piece that is the HUD's stays out */
static void test_cut_by_the_edge(void) {
	static GbaPast past;
	scene_make();
	memset(&past, 0, sizeof past);
	sprite_put(1, 118, 140, 122, 159, 0x00204060u, 2);
	sprite_put(2, 0, 90, 3, 109, 0x00204060u, 3);
	past.bank[3] = 2;
	past.bank[4] = 3;
	for (int x = 118; x <= 122; ++x)
		for (int y = 160; y < 172; ++y) { past.obj[gba_wide(x, y)] = 4; past.stand[gba_wide(x, y)] = 0xFF0000F0u; }
	for (int x = -10; x < 0; ++x)
		for (int y = 90; y < 110; ++y) { past.obj[gba_wide(x, y)] = 5; past.stand[gba_wide(x, y)] = 0xFF0000F0u; }
	lift();
	CHECK(scene.nbodies == 3 && scene.bodies[3].gy == 160, "edge: cut by it they stood on the frame's last row: %d", scene.bodies[3].gy);
	lift_by(0, &past, false);
	const VoxBody *left = &scene.bodies[2], *low = &scene.bodies[3];
	CHECK(scene.nbodies == 3 && low->gy == 172 && low->y0 == 140 && low->y1 == 171, "edge: one body on its own feet: %d at row %d", scene.nbodies, low->gy);
	CHECK(left->x0 == -10 && left->x1 == 3 && left->n == 280, "edge: whole to its left: %d pixels from column %d", left->n, left->x0);
	layers.y[3] = 150; layers.w[3] = layers.h[3] = 32;
	lift_by(96, &past, false);
	CHECK(!scene.sprite[vox_sprite(120, 165)], "edge: a chat box's piece is no part of the world");
}

static unsigned red(uint32_t c) { return c & 0xFF; }
static unsigned red_at(int x, int y) { return red(lit.lit[y * VOX_W + x]); }

static void light(void) {
	VoxLook look = voxel_look_default();
	CHECK(voxel_light(&scene, &ground, &look, &lit), "light: a picture");
}

/* The sun from the upper left: each one's shadow lies on the floor to their
 * lower right, in their own shape, softer and fainter the farther from
 * their feet, and one who stands in it takes half of it */
static void test_shadow(void) {
	scene_make();
	lift();
	light();
	unsigned open = red_at(106, 74), near = red_at(125, 71);
	CHECK(near * 5 < open * 4 && red_at(114, 72) * 10 > open * 9, "shadow: to the lower right of who stands, none to their left: %u, %u, open %u", near, red_at(114, 72), open);
	CHECK(red_at(137, 72) * 10 > open * 9 && red_at(120, 95) * 10 > open * 9, "shadow: no longer than they are high: %u %u", red_at(137, 72), red_at(120, 95));
	unsigned own = red_at(121, 52);
	for (int y = 53; y < 68; ++y) if (red_at(121, y) < own) own = red_at(121, y);
	CHECK(own >= 0x5E, "shadow: none of their own on them: %u", own);
	/* (one behind the map's front layer: none on that) */
	for (int y = 70; y < 80; ++y) layers.under[y * VOX_W + 125] = 2;
	layers.bg_prio[2] = 2;
	for (int i = 0; i < VOX_N; ++i) if (layers.obj[i]) layers.prio[i] = 3;
	lift();
	light();
	CHECK(red_at(125, 71) * 10 > open * 9 && red_at(126, 71) * 10 < open * 9, "shadow: none of one behind the map's front layer on that: %u, %u", red_at(125, 71), red_at(126, 71));
	for (int x = 110; x < 124; ++x) layers.under[70 * VOX_W + x] = 2;
	lift();
	light();
	CHECK(red_at(126, 71) * 10 > open * 9, "shadow: ... nor beside it, where it stands before their feet: %u", red_at(126, 71));
	/* (one in front of them, their right half in it) */
	scene_make();
	sprite_put(0, 116, 20, 123, 69, 0x00204060u, 1);
	sprite_put(1, 122, 52, 136, 74, 0x00C0C0C0u, 2);
	lift();
	light();
	unsigned in = red_at(132, 72), out_of = red_at(125, 72);
	CHECK(in * 100 < out_of * 92 && in * 100 > out_of * 78, "shadow: on one who stands in it half as dark: %u, beside it %u", in, out_of);
	/* (... and none on one who stands behind them) */
	floor_make();
	sprite_put(0, 116, 30, 123, 69, 0x00C0C0C0u, 1);
	lift();
	light();
	unsigned alone = red_at(120, 50);
	sprite_put(1, 122, 40, 136, 74, 0x00204060u, 2);
	lift();
	light();
	CHECK(red_at(120, 50) == alone, "shadow: none on one who stands behind: %u, alone %u", red_at(120, 50), alone);
	/* (a spark throws none) */
	floor_make();
	sprite_put(0, 118, 66, 121, 69, 0x00204060u, 1);
	lift();
	light();
	unsigned least = 255;
	for (int y = 66; y < 73; ++y)
		for (int x = 122; x < 126; ++x) if (red_at(x, y) < least) least = red_at(x, y);
	CHECK(least * 20 > red_at(106, 71) * 19, "shadow: none of a few pixels: %u", least);
	/* (BN6's blob, softened) */
	blob_put(5, 112, 80, 127, 85, 1);
	lift();
	light();
	CHECK(red_at(120, 82) * 10 < red_at(106, 82) * 7 && red_at(111, 82) > red_at(112, 82), "shadow: the blob's is a soft one: %u of %u", red_at(120, 82), red_at(106, 82));
}

/* A box of palette 3, its front corner at (119, 84), 31 columns wide and `high` rows */
static void box_put(int high) {
	for (int x = 104; x <= 134; ++x) sprite_put(2, x, 70 + abs(x - 119) / 2 - high, x, 84 - abs(x - 119) / 2, 0x00808080u, 3);
}

/* A box stands on its four edges, not on a line through its front corner:
 * its shadow starts along the edge away from the sun, none lies before the
 * other, and who stands at its side toward the sun is out of it */
static void test_box(void) {
	floor_make();
	sprite_put(0, 100, 56, 103, 71, 0x00C0C0C0u, 1);
	sprite_put(1, 136, 65, 139, 80, 0x00C0C0C0u, 2);
	lift();
	light();
	unsigned open = red_at(130, 84), beside = red_at(102, 58), behind = red_at(138, 76);
	box_put(16);
	lift();
	light();
	CHECK(red_at(131, 81) * 5 < open * 4 && red_at(134, 85) * 5 < open * 4, "box: its shadow starts at its foot: %u %u, open %u", red_at(131, 81), red_at(134, 85), open);
	CHECK(red_at(110, 85) * 10 > open * 9 && red_at(119, 92) * 10 > open * 9, "box: none before it: %u %u", red_at(110, 85), red_at(119, 92));
	CHECK(red_at(102, 58) == beside && red_at(138, 76) * 20 < behind * 19, "box: on who stands behind it, not at its side: %u of %u, %u of %u", red_at(138, 76), behind, red_at(102, 58), beside);
	/* (a battle's floor is seen from its side) */
	lift_by(0, NULL, true);
	light();
	CHECK(red_at(110, 85) * 10 < open * 9, "box: none in a battle: %u", red_at(110, 85));
	floor_make();
	box_put(1);
	lift();
	light();
	CHECK(red_at(130, 83) * 10 > open * 9 && red_at(124, 86) * 10 > open * 9, "box: a flat one lies on the floor: %u %u", red_at(130, 83), red_at(124, 86));
}

/* A platform's sides over the void fall away from the light toward their
 * edge, the one that faces right the most, and a hole in a grating has none */
static void test_sides(void) {
	floor_make();
	memset(ground.floor, 0, sizeof ground.floor);
	memset(scene.map, 0, sizeof scene.map);
	for (int y = 50; y < 125; ++y)
		for (int x = 80; x <= 160; ++x) {
			int far = abs(x - 120) / 2 + abs(y - 80);
			bool floor = far <= 20, rim = y > 80 && abs(x - 120) / 2 + abs(y - 10 - 80) <= 20;
			if (floor || rim || (y > 70 && y <= 90 && abs(x - 120) <= 40)) scene.map[vox_at(x, y)] = GREY;
			if (floor) floor_put(x, y, 1);
		}
	for (int x = 116; x < 124; ++x) scene.map[vox_at(x, 80)] = scene.map[vox_at(x, 81)] = 0;
	lift();
	light();
	unsigned top = red_at(120, 90), left = red_at(100, 100), right = red_at(140, 100);
	CHECK(left < top && right * 4 < left * 3, "sides: darker than the floor, the right one the most: %u, left %u, right %u", top, left, right);
	CHECK(red_at(140, 95) > right, "sides: ... toward their edge");
	CHECK(red_at(120, 79) * 20 > red_at(110, 79) * 19, "sides: none at a grating's hole: %u, %u beside it", red_at(120, 79), red_at(110, 79));
	/* (what hangs from the left one: no band down the side beside it) */
	for (int x = 94; x < 100; ++x)
		for (int y = 95; y < 112; ++y) scene.map[vox_at(x, y)] = GREY;
	lift();
	light();
	int most = 0;
	for (int x = 100; x < 112; ++x) {
		int step = abs((int)red_at(x + 1, 90 + (x + 1 - 80) / 2) - (int)red_at(x, 90 + (x - 80) / 2));
		if (step > most) most = step;
	}
	CHECK(most * 9 < (int)top, "sides: a band of %d beside what hangs from one", most);
}

/* Somebody of ours over those columns and rows, all of it theirs */
static VoxActor actor(int x0, int y0, int x1, int y1, int blob, float there) {
	VoxActor a = { x0, y0, x1 - x0 + 1, y1 - y0 + 1, (x0 + x1 + 1) / 2, y1 - 1, blob, there, { 0 } };
	memset(a.shape, 1, (size_t)(a.w * a.h));
	return a;
}

/* The scene as it is, those of ours on it, lit */
static void light_ours(const VoxActor *actors, int n) {
	voxel_lift(&(VoxFrame){ .layers = &layers, .shown = frame, .first = true, .actors = actors, .nactors = n }, &ground, &scene);
	light();
}

/* Those the engine draws over the picture itself (GutsMan in a battle, the
 * patrol): the floor and who stands before them have the shadow one of BN6's
 * would throw from there, and of themselves the picture has nothing */
static void test_ours(void) {
	static VoxPicture theirs;
	static VoxActor two[2];
	floor_make();
	lift();
	light();
	unsigned open = red_at(120, 60);
	sprite_put(0, 116, 50, 123, 69, 0x00204060u, 1);
	lift();
	light();
	theirs = lit;
	floor_make();
	two[0] = actor(116, 50, 123, 69, 0, 1);
	light_ours(two, 1);
	int off = 0;
	for (int i = 0; i < VOX_N; ++i) {
		int x = i % VOX_W, y = i / VOX_W;
		off += !(x >= 116 && x <= 123 && y >= 50 && y <= 69) && lit.lit[i] != theirs.lit[i];
	}
	CHECK(!off && red_at(120, 60) == open, "ours: a shadow as BN6's own has it: %d pixels are not", off);
	/* (their blob, once they are there wholly) */
	unsigned bare = red_at(112, 68), thrown = red_at(126, 71);
	two[0] = actor(116, 50, 123, 69, 18, 1);
	light_ours(two, 1);
	CHECK(red_at(112, 68) * 10 < bare * 8, "ours: a blob at their feet: %u, %u without", red_at(112, 68), bare);
	two[0].there = 0.5f;
	light_ours(two, 1);
	CHECK(red_at(112, 68) == bare && red_at(126, 71) > thrown + 10 && red_at(126, 71) + 10 < open, "ours: half there, half a shadow and no blob: %u, %u whole", red_at(126, 71), thrown);
	/* (the shadow a battle draws under a giant is their blob, not somebody) */
	two[0] = actor(100, 62, 140, 74, -1, 1);
	light_ours(two, 1);
	CHECK(!scene.nbodies && red_at(112, 68) * 10 < bare * 8 && red_at(136, 65) * 10 < open * 8, "ours: a giant's own shadow under them: %u, %u without", red_at(136, 65), open);
	/* (two, one before the other, and one of BN6's who stands in their shadow) */
	two[0] = actor(116, 50, 123, 69, 0, 1);
	two[1] = actor(119, 54, 126, 73, 0, 1);
	light_ours(two, 2);
	CHECK(scene.nbodies == 2 && scene.bodies[1].n == 160 && scene.bodies[2].n == 160, "ours: each whole where they meet: %d and %d pixels", scene.bodies[1].n, scene.bodies[2].n);
	floor_make();
	sprite_put(1, 122, 52, 136, 74, 0x00C0C0C0u, 2);
	light_ours(NULL, 0);
	unsigned alone = red_at(132, 72);
	two[0] = actor(116, 20, 123, 69, 0, 1);
	light_ours(two, 1);
	CHECK(red_at(132, 72) * 100 < alone * 92 && scene.nbodies == 2, "ours: on who stands in it: %u, %u alone", red_at(132, 72), alone);
	/* (over a blended sprite of BN6's, which stays as it is, and past the frame's edge) */
	memset(layers.sheer, 0, sizeof layers.sheer);
	for (int i = 0; i < VOX_N; ++i) if (layers.obj[i]) layers.sheer[i] = 1;
	two[0] = two[1] = actor(122, 52, 136, 74, 0, 1);
	light_ours(two, 2);
	CHECK(lit.lit[60 * VOX_W + 130] == 0xFFC0C0C0u, "ours: a blended sprite stays as BN6 has it: %08x", (unsigned)lit.lit[60 * VOX_W + 130]);
	floor_make();
	two[0] = actor(-GBA_ASIDE - 6, -GBA_OVER - 9, -1, 40, 0, 1);
	light_ours(two, 1);
	CHECK(scene.nbodies == 1 && scene.bodies[1].x0 == -GBA_ASIDE && scene.bodies[1].y0 == -GBA_OVER, "ours: cut where the lattice ends");
	/* (on a raised floor their feet are at its height) */
	floor_make();
	ground.z[1] = 32;
	for (int gy = 80; gy < 100; ++gy)
		for (int x = 160; x < 180; ++x) floor_put(x, gy, 2);
	two[0] = actor(166, 40, 173, 59, 0, 1);
	light_ours(two, 1);
	CHECK(scene.bodies[1].z == 32 && scene.bodies[1].gy == 92, "ours: on a raised floor: %d high at row %d", scene.bodies[1].z, scene.bodies[1].gy);
}

/* What shines: a light throws no shadow and lights the floor about it, which
 * stays where it is as the camera goes; somebody is none, however bright */
static void test_lamps(void) {
	floor_make();
	lift();
	light();
	unsigned dim = red_at(130, 70);
	CHECK(!lit.glows, "lamps: no glow where nothing shines");
	sprite_put(0, 112, 55, 123, 69, 0x0040E0FFu, 1);
	lift();
	light();
	CHECK(scene.bodies[1].shine >= 1.0f && red_at(130, 70) > dim + 20, "lamps: the floor by it lit: %u, was %u", red_at(130, 70), dim);
	CHECK(red_at(125, 70) * 20 > red_at(110, 70) * 19, "lamps: ... no shadow on it: %u, %u on the other side", red_at(125, 70), red_at(110, 70));
	CHECK(lit.lit[60 * VOX_W + 118] == 0xFF40E0FFu && lit.glows && (lit.glow[60 * VOX_W + 125] & 0xFF), "lamps: its own colour kept, a glow about it");
	voxel_draw(&lit, 1, out);
	CHECK(voxel_pixel(&lit, 60 * VOX_W + 125) == out[60 * VOX_W + 125] && out[60 * VOX_W + 125] != lit.lit[60 * VOX_W + 125], "lamps: a pixel by itself with the glow over it");
	for (int y = 60; y < 100; ++y)
		for (int x = 100; x < 140; ++x) scene.map[vox_at(x, y)] = 0xFFFFFFFFu;
	lift();
	light();
	uint32_t by = lit.lit[70 * VOX_W + 128];
	CHECK(red(by) == 255 && red(by >> 16) + 20 < 255, "lamps: a white floor takes their hue: %08x", (unsigned)by);
	/* (the same light 40 columns to the left of where it was, the camera gone 40 to the right) */
	VoxLook look = voxel_look_default();
	float was[3], here[3], there[3];
	voxel_lamp_at(voxel_lamps(&scene, &look, &lit), 118, 68, was);
	floor_make();
	sprite_put(0, 72, 55, 83, 69, 0x0040E0FFu, 1);
	voxel_lift(&(VoxFrame){ .layers = &layers, .shown = frame, .cam_x = 41 }, &ground, &scene);
	const VoxLamps *l = voxel_lamps(&scene, &look, &lit);
	voxel_lamp_at(l, 77, 68, here);
	voxel_lamp_at(l, 118, 68, there);
	CHECK(here[0] > was[0] * 0.95f && there[0] < was[0] * 0.5f, "lamps: the light on the floor goes with it: %.2f, was %.2f, %.2f left behind", (double)here[0], (double)was[0], (double)there[0]);
	/* (one as large as somebody on a blob of their own is one, unless it is a flame: white, yellow and red) */
	for (int flame = 0; flame < 2; ++flame) {
		floor_make();
		blob_put(5, 105, 78, 130, 83, 1);
		sprite_put(0, 106, 40, 129, 60, 0x0040E0FFu, 1);
		sprite_put(1, 106, 61, 129, 70, flame ? 0x00F0F8FFu : 0x0040E0FFu, 1);
		sprite_put(2, 106, 71, 129, 79, flame ? 0x002020F0u : 0x0040E0FFu, 1);
		lift();
		light();
		CHECK((scene.bodies[1].shine >= 1.0f) == (flame == 1), "lamps: somebody bright is none, a flame is one: %.2f", (double)scene.bodies[1].shine);
	}
	/* (a body's flash as it is hit: the floor spared the most of it, its shadow kept) */
	floor_make();
	sprite_put(0, 112, 40, 123, 69, 0x00FFFFFFu, 15);
	lift_by(0, NULL, true);
	light();
	CHECK(scene.bodies[1].shine <= 0.0f && red_at(128, 71) < dim, "lamps: a hit's flash is no light: %u", red_at(128, 71));
}

/* The sky out of focus: what is on it spread, and what BN6 keeps past the
 * frame's edge none of it. The world's pixels whole at any scale. */
static void test_picture(void) {
	scene_make();
	for (int y = -VOX_UP; y < VOX_H + VOX_DOWN; ++y)
		for (int x = -VOX_LEFT; x < VOX_W + VOX_LEFT; ++x) scene.sky[vox_at(x, y)] = x < 0 || y < 0 || x >= VOX_W || y >= VOX_H ? 0xFFFFFFFFu : x == 40 ? 0xFFF0F0F0u : 0xFF000000u;
	lift();
	light();
	CHECK(!red(lit.sky[80 * VOX_W]) && !red(lit.sky[20]) && !red(lit.sky[VOX_N - 1]), "picture: nothing of what lies past the edge: %u", red(lit.sky[80 * VOX_W]));
	CHECK(red(lit.sky[80 * VOX_W + 40]) < 0xF0 && red(lit.sky[80 * VOX_W + 41]) > 60 && !red(lit.sky[80 * VOX_W + 44]), "picture: a line on the sky spread: %u %u",
		red(lit.sky[80 * VOX_W + 40]), red(lit.sky[80 * VOX_W + 41]));
	voxel_draw(&lit, 3, out);
	int off = 0, steps = 0;
	for (int i = 0; i < VOX_N * 9; ++i) {
		uint32_t c = lit.lit[i / (VOX_W * 9) * VOX_W + i % (VOX_W * 3) / 3];
		off += c && out[i] != c;
	}
	for (int x = 38 * 3; x < 43 * 3; ++x) steps += out[80 * 3 * VOX_W * 3 + x] != out[80 * 3 * VOX_W * 3 + x + 1];
	CHECK(!off && steps > 8, "picture: at 3x the world's pixels whole (%d are not), the sky smooth: %d steps", off, steps);
}

/* `c` as BN6's fade to white leaves it, `by` of 255 */
static uint32_t faded(uint32_t c, unsigned by) {
	uint32_t f = c & 0xFF000000u;
	for (int s = 0; s < 24; s += 8) f |= ((c >> s & 0xFF) + ((255 - (c >> s & 0xFF)) * by + 127) / 255) << s;
	return f;
}

/* The scene lit and drawn, its bodies faded by `by`, its floor and sky by `field` */
static void fade_draw(unsigned by, unsigned field, uint32_t *to) {
	scene_make();
	for (int i = 0; i < VOX_WN; ++i) {
		scene.sky[i] = faded(scene.sky[i], field);
		if (scene.map[i]) scene.map[i] = faded(scene.map[i], field);
	}
	for (int i = 0; i < VOX_N; ++i) frame[i] = faded(frame[i], by);
	lift();
	VoxLook look = voxel_look_default();
	look.veil = (by < field ? by : field) * 0x010101u;
	voxel_light(&scene, &ground, &look, &lit);
	voxel_draw(&lit, 1, to);
}

/* BN6's fade to white lies over the lit picture, not under its light: at
 * its end the picture is white and nothing else (a jack-in's flash showed
 * Lan's room as white card with grey shadows), and halfway there each pixel
 * is halfway */
static void test_white_fade(void) {
	static uint32_t whole[VOX_N], fading[VOX_N];
	fade_draw(0, 0, whole);
	fade_draw(128, 128, fading);
	int off = 0, grey = 0;
	for (int i = 0; i < VOX_N; ++i) {
		uint32_t want = faded(whole[i], 128);
		for (int s = 0; s < 24; s += 8) off += abs((int)(want >> s & 0xFF) - (int)(fading[i] >> s & 0xFF)) > 2;
	}
	fade_draw(255, 255, fading);
	for (int i = 0; i < VOX_N; ++i) grey += fading[i] != 0xFFFFFFFFu;
	CHECK(!off, "fade: %d channels of the half-faded picture are not halfway to white", off);
	CHECK(!grey, "fade: %d pixels of a picture faded to white are not white", grey);
}

/* A flash over the field and its sky alone (Beast Out's) lies over their
 * light as well, and whoever stands there is lit as ever: at its end no
 * shadow and no platform's edge shows on the white */
static void test_field_flash(void) {
	static uint32_t whole[VOX_N], flash[VOX_N];
	fade_draw(0, 0, whole);
	for (unsigned by = 225; by <= 255; by += 30) {
		int off = 0, bodies = 0;
		fade_draw(0, by, flash);
		for (int i = 0; i < VOX_N; ++i) {
			bool body = scene.sprite[vox_sprite(i % VOX_W, i / VOX_W)] != 0;
			uint32_t want = body ? whole[i] : faded(whole[i], by);
			bodies += body;
			for (int s = 0; s < 24; s += 8) off += abs((int)(want >> s & 0xFF) - (int)(flash[i] >> s & 0xFF)) > (body || by == 255 ? 0 : 4);
		}
		CHECK(!off && bodies > 100, "flash: at %u of 255 %d channels are off, %d pixels a body's", by, off, bodies);
	}
}

int test_voxel(void) {
	failures = 0;
	test_layers();
	test_behind();
	test_world();
	test_battle_world();
	test_field_mask();
	test_glitch_field(false);
	test_glitch_field(true);
	test_past();
	test_laid();
	test_lift();
	test_bare();
	test_bodies();
	test_corner();
	test_cut_by_the_edge();
	test_shadow();
	test_box();
	test_ours();
	test_sides();
	test_lamps();
	test_picture();
	test_white_fade();
	test_field_flash();
	return failures;
}
