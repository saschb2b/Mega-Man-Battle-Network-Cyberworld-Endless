/* test_rom_spare.h. Two views of the test's own bytes stand in for the
 * games; no cartridge is read. */
#include "test_rom_spare.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "bn5.h"
#include "bn5_ds.h"
#include "rom.h"
#include "rom_ds.h"
#include "rom_spare.h"

static int failures;
#define CHECK(cond, ...) do { if (!(cond)) { ++failures; printf("FAIL %s:%d: ", __FILE__, __LINE__); printf(__VA_ARGS__); printf("\n"); } } while (0)

enum { KEPT = 0x01, SPOILED = 0xDB, CARTRIDGE = 32 << 20, CHUNK = 1 << 20 };

static size_t count(const uint8_t *view, uint32_t from, uint32_t to, uint8_t what) {
	size_t n = 0;
	for (uint32_t i = from; i < to; ++i) n += view[i] == what;
	return n;
}

/* What the story shows of BN4: each edition's title on its cartridge (its
 * colours, tiles and map one after the other), the control room in the
 * night crew's lab, MegaMan as he falls into the Net */
static void shown(const uint8_t *four) {
	static const char *const code[] = { "B4WE", "B4BE", "B4WJ", "B4BJ" };
	for (size_t k = 0; k < sizeof code / sizeof *code; ++k) {
		const XRomLayout *x = xrom_edition(code[k]);
		CHECK(x && x->title.pal < x->title.map && !count(four, x->title.pal, x->title.map + 32 * 20 * 2, SPOILED), "a page over %s's title", code[k]);
	}
	CHECK(!count(four, 0x573440, 0x577698, SPOILED), "a page over NAXA's control room");
	CHECK(!count(four, 0x450E50, 0x465D48, SPOILED), "a page over MegaMan");
}

/* Every page of BN5's is empty, none holds a byte the cartridge fills, not
 * even one it fills with zeros; BN4's are those rom_spare.c names. */
static void pages(uint8_t *five, uint8_t *four, uint8_t *chunk) {
	XR[XROM_BN5_DS_US] = XR[XROM_BN4_RED_SUN_US] = (XRom){ 0 };
	CHECK(!rom_spare_page(), "a page without either game");
	XR[XROM_BN5_DS_US].data = five;
	XR[XROM_BN4_RED_SUN_US].data = four;
	memset(five + BN5_DS_VIEW_PICTURE, KEPT, 0x540);   /* (a fixup beside the spans, told by what it holds) */
	uint8_t *first = rom_spare_page();
	CHECK(first && first >= five && first + ROM_SPARE_PAGE <= five + ROM_SIZE, "the first page is not BN5's");
	if (!first) return;
	uint32_t lone = (uint32_t)(first - five) + ROM_SPARE_PAGE + 5;
	five[lone] = KEPT;
	memset(first, SPOILED, ROM_SPARE_PAGE);
	rom_spare_poison();
	CHECK(!rom_spare_page(), "a page left after all were taken");
	CHECK(five[lone] == KEPT, "a page over a byte that is not empty");
	size_t of5 = count(five, 0, ROM_SIZE, SPOILED), of4 = count(four, 0, ROM_SIZE, SPOILED);
	CHECK(of5 % ROM_SPARE_PAGE == 0 && of5 >= 65u * ROM_SPARE_PAGE, "%zu bytes of BN5's in its pages", of5);
	CHECK(of4 == 66u * ROM_SPARE_PAGE, "%zu bytes of BN4's in its pages", of4);
	CHECK(!count(five, BN5_DS_SONGS, BN5_DS_SEQ_END, SPOILED) && !count(five, BN5_DS_SAMPLES, BN5_DS_SAMPLES_END, SPOILED) &&
		!count(five, BN5_CHIP_RECORDS, BN5_CHIP_RECORDS + BN5_CHIPS * BN5_DS_VIEW_CHIP_SIZE, SPOILED), "a page over BN5's songs, samples or records");
	shown(four);
	/* the whole cartridge read again: no piece of it lands in a page */
	DsSource *src = rom_ds_source(&rom_ds_us);
	CHECK(src, "no memory for the cartridge's sound");
	if (!src) return;
	memset(chunk, KEPT, CHUNK);
	unsigned wanted = 0;
	enum { STEP = 32768 };
	for (uint32_t off = 0; off < CARTRIDGE; off += STEP) wanted += rom_ds_feed(src, five, NULL, off, STEP);
	CHECK(count(five, 0, ROM_SIZE, SPOILED) == of5 && wanted > 0 && wanted < CARTRIDGE / STEP / 2, "%u of the cartridge's %d chunks wanted", wanted, CARTRIDGE / STEP);
	unsigned given = 0;
	for (uint32_t off = 0; off < CARTRIDGE; off += STEP) given += rom_ds_feed(src, five, chunk, off, STEP);
	free(src);
	CHECK(given == wanted, "%u chunks taken, %u wanted", given, wanted);
	CHECK(count(five, 0, ROM_SIZE, SPOILED) == of5, "a piece of BN5's cartridge in a page");
}

int test_rom_spare(void) {
	uint8_t *five = calloc(ROM_SIZE, 1), *four = calloc(ROM_SIZE, 1), *chunk = malloc(CHUNK);
	XRom *was = malloc(sizeof XR);
	CHECK(five && four && chunk && was, "no memory for the test");
	if (five && four && chunk && was) {
		memcpy(was, XR, sizeof XR);
		pages(five, four, chunk);
		memcpy(XR, was, sizeof XR);
	}
	free(was);
	free(chunk);
	free(four);
	free(five);
	return failures;
}
