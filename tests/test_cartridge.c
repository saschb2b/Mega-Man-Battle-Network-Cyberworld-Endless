/* A game's ROM told by its header whatever its file's size (BN5's a DS
 * card's, the others' GBA cartridges'), another DS game's file no near miss,
 * and the label printed from a game's title, all on made-up bytes. See
 * docs/rom/bn5-ds.md and docs/rom/graphics.md. */
#include "test_cartridge.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "bn5_ds.h"
#include "bytes.h"
#include "launcher_label.h"
#include "lz.h"
#include "rom.h"

static int failures;
#define CHECK(cond, ...) do { if (!(cond)) { ++failures; printf("FAIL %s:%d: ", __FILE__, __LINE__); printf(__VA_ARGS__); printf("\n"); } } while (0)

/* ---- a ROM by its header ---- */

enum { SMALL = 0x400 };   /* a file far too small for the game it names: trimmed */
static uint8_t file[SMALL];

static void header(const char *gba_code, const char *ds_code) {
	memset(file, 0, sizeof file);
	memcpy(file + 0xAC, gba_code, 4);
	memcpy(file + BN5_DS_CODE, ds_code, 4);
	if (strcmp(ds_code, "MEGA") != 0) put16(file + BN5_DS_LOGO_SUM, 0xCF56);   /* (a GBA header has its title there) */
}

static bool found_in(char *dir, const char *name, char *msg, size_t n) {
	char path[96];
	snprintf(path, sizeof path, "%s/%s", dir, name);
	FILE *f = fopen(path, "wb");
	CHECK(f && fwrite(file, 1, sizeof file, f) == sizeof file, "cannot write %s", path);
	if (f) fclose(f);
	bool found = rom_find(dir, msg, n);
	remove(path);
	return found;
}

static void test_headers(void) {
	header("BR5E", "MEGA");
	CHECK(!memcmp(rom_code(file), "BR5E", 4), "a GBA cartridge's code stands at 0xAC");
	header("\1\2\3\4", "A5TE");
	CHECK(!memcmp(rom_code(file), "A5TE", 4), "Double Team DS's stands at 0x0C");
	header("\1\2\3\4", "A5TJ");
	CHECK(!memcmp(rom_code(file), "A5TJ", 4), "and Twin Leaders'");

	char dir[] = "/tmp/cw_cart_XXXXXX", msg[600], path[96];
	if (!mkdtemp(dir)) { CHECK(false, "no folder to test in"); return; }
	/* (every game out, so that each is looked for and none is taken for in) */
	Rom six = R;
	XRom others[XROM_COUNT];
	memcpy(others, XR, sizeof others);
	R = (Rom){ 0 };
	memset(XR, 0, sizeof XR);

	header("\0\0\0\0", "ZZZE");
	CHECK(!found_in(dir, "another.nds", msg, sizeof msg) && !rom_find_close && !strncmp(msg, "Put your Mega Man", 17),
		"another DS game is no near miss for BN6 (%s)", msg);
	header("ZZZE", "MEGA");
	CHECK(!found_in(dir, "short.gba", msg, sizeof msg) && rom_find_close && strstr(msg, "short.gba is not an 8 MB GBA ROM"),
		"a GBA file of another size says so (%s)", msg);

	uint8_t byte = 0;
	R.data = &byte;
	header("\0\0\0\0", "A5TE");
	snprintf(path, sizeof path, "%s/bn5.nds", dir);
	FILE *f = fopen(path, "wb");
	CHECK(f && fwrite(file, 1, sizeof file, f) == sizeof file, "cannot write %s", path);
	if (f) fclose(f);
	CHECK(!xrom_load(path) && !XR[XROM_BN5_DS_US].data, "a trimmed Double Team DS isn't taken");
	const char *why = rom_problem();
	CHECK(why && strstr(why, "BN5 Double Team DS"), "and the ROM check names it (%s)", why ? why : "nothing");
	R.data = NULL;
	CHECK(!rom_load_file(path, msg, sizeof msg) && strstr(msg, "Double Team DS") && !strstr(msg, "GBA"),
		"BN5's card given as BN6 is named, never called a bad GBA ROM (%s)", msg);
	remove(path);
	rmdir(dir);

	static const char *const codes[] = { "A5TE", "A5TJ", "B4WE", "B4WJ", "B4BE", "B4BJ" };
	for (size_t i = 0; i < sizeof codes / sizeof *codes; ++i) {
		const XRomLayout *l = xrom_edition(codes[i]);
		CHECK(l && l->title.tiles && l->title.map && l->title.pal, "%s has a title for its label", codes[i]);
	}
	R = six;
	memcpy(XR, others, sizeof others);
}

/* ---- the label ---- */

enum { TILES = 0, MAP = 0x2000, PAL = 0x3000, WORLD = 0x4000, WIDE = 242, HIGH = 100, RED = 0x001F, WHITE = 0x7FFF };
static uint8_t cartridge[WORLD];
static uint32_t label[HIGH * WIDE];

/* A title all red, with four white dots: tile 1's, in its top left corner,
 * drawn as it is, mirrored, upside down and both, side by side from tile
 * (4, row) on */
static void title(XRomLayout *l, bool ds, int row) {
	uint8_t tiles[4 + 2 * 64];
	memset(tiles, 1, sizeof tiles);
	memset(tiles, 0, 4);          /* (what a GBA title keeps before its tiles) */
	tiles[4 + 64] = 2;
	memset(cartridge, 0, sizeof cartridge);
	if (ds) memcpy(cartridge + TILES, tiles + 4, sizeof tiles - 4);
	else CHECK(lz_literal(tiles, sizeof tiles, cartridge + TILES) < MAP, "the made-up tiles overrun");
	put16(cartridge + PAL + 2, RED);
	put16(cartridge + PAL + 4, WHITE);
	for (int i = 0; i < 4; ++i) put16(cartridge + MAP + 2 * (row * 32 + 4 + i), (uint16_t)(1 | i << 10));
	l->title.tiles = TILES;
	l->title.map = MAP;
	l->title.pal = PAL;
}

static bool dot(int x, int y) { return label[y * WIDE + x] == 0xFFFFFFFFu; }

static int whites(int w, int h) {
	int n = 0;
	for (int y = 0; y < h; ++y)
		for (int x = 0; x < w; ++x) {
			uint32_t c = label[y * WIDE + x];
			if (c == 0xFFFFFFFFu) ++n;
			else CHECK(c == 0xFFFF0000u, "a colour of no palette at (%d, %d): %08X", x, y, c);
		}
	return n;
}

static void test_label(void) {
	XRom five = XR[XROM_BN5_DS_US], four = XR[XROM_BN4_RED_SUN_US];
	XRomLayout ds = *xrom_edition("A5TE"), gba = *xrom_edition("B4WE");

	/* BN5's shows its title from column 6, 242 wide round row 96: a label
	 * that wide has a pixel for each */
	title(&ds, true, 12);
	XR[XROM_BN5_DS_US] = (XRom){ .data = cartridge, .layout = &ds };
	CHECK(label_print(SLOT_BN5, label, WIDE, WIDE, HIGH), "a DS title printed");
	CHECK(whites(WIDE, HIGH) == 4 && dot(32 - 6, 50) && dot(47 - 6, 50) && dot(48 - 6, 57) && dot(63 - 6, 57),
		"the DS title's tiles where its map has them, turned as it says");
	/* at half the size a white dot is a quarter of its pixel, as light: 0x88 of
	 * 255, where the palette's numbers alone would give a dim 0x40 */
	CHECK(label_print(SLOT_BN5, label, WIDE, WIDE / 2, HIGH / 2) && label[25 * WIDE + 13] == 0xFFFF8888u,
		"a small label keeps bright lines bright (%08X)", label[25 * WIDE + 13]);

	title(&gba, false, 5);
	XR[XROM_BN4_RED_SUN_US] = (XRom){ .data = cartridge, .layout = &gba };
	CHECK(label_print(SLOT_BN4, label, WIDE, 236, 60), "a GBA title printed");
	CHECK(whites(236, 60) == 4 && dot(32 - 2, 10) && dot(47 - 2, 10) && dot(48 - 2, 17) && dot(63 - 2, 17),
		"the GBA title unpacked, past the four bytes before its tiles");

	XR[XROM_BN4_RED_SUN_US] = (XRom){ 0 };
	label[0] = 0x12345678u;
	CHECK(!label_print(SLOT_BN4, label, WIDE, 236, 60) && label[0] == 0x12345678u, "no cartridge, no label");
	XR[XROM_BN5_DS_US] = five;
	XR[XROM_BN4_RED_SUN_US] = four;
}

int test_cartridge(void) {
	test_headers();
	test_label();
	return failures;
}
