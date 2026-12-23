/* A silent loop on the glass in Lan's house (tools/house_tv.py), or the
 * keynote the set recorded (house_tape.h, home_mom_records).
 * Only the display copy changes. The original picture stays underneath. */
#include "director_see.h"

#include <stdio.h>
#include <string.h>

#include "bn6.h"
#include "director.h"
#include "director_home.h"
#include "emu.h"
#include "game.h"
#include "house_tape.h"
#include "lan_house.h"

#define GBA_BG1HOFS 0x04000014u
#define GBA_BG1VOFS 0x04000016u
enum { WIDTH = HOUSE_TV_W, HEIGHT = HOUSE_TV_H, HOLD = 5 };
/* The same CTV2 layout tools/house_tv.py writes for an override. */
static const uint8_t intro[] = {
#include "house_tv.inc"
};
enum { HEADER = 8 + 256 * 3, FRAME = WIDTH * HEIGHT };
_Static_assert(sizeof intro == HEADER + 724 * FRAME, "Incomplete TV intro");

static FILE *stream;
static long first, remaining, frames;
static uint32_t palette[256];
static uint8_t pixels[HEIGHT][WIDTH];
static uint32_t glass[HEIGHT][WIDTH];
static int left, top, held;
static bool visible;
static enum { OFF, RECORDED, OVERRIDE, OPENING } program;

bool house_tv_playing(void) { return program != OFF; }

static void close_show(void) {
	if (stream) fclose(stream);
	stream = NULL;
	house_tape_stop();
	program = OFF;
	held = 0;
}

static void set_palette(const uint8_t *rgb) {
	for (int i = 0; i < 256; ++i, rgb += 3)
		palette[i] = rgb[0] | rgb[1] << 8 | rgb[2] << 16;
}

/* CTV1 held exactly three seconds. CTV2 gives the frame count so a
 * truncated file, even one missing a whole frame, never starts. */
static bool open_override(void) {
	char path[544];
	snprintf(path, sizeof path, "%s/house-tv.dat", g_data_dir);
	stream = fopen(path, "rb");
	if (!stream) return false;
	uint8_t magic[4], rgb[256 * 3];
	if (fread(magic, 1, 4, stream) != 4) return false;
	uint32_t count = 36;
	if (!memcmp(magic, "CTV2", 4)) {
		uint8_t n[4];
		if (fread(n, 1, 4, stream) != 4) return false;
		count = n[0] | n[1] << 8 | n[2] << 16 | (uint32_t)n[3] << 24;
	} else if (memcmp(magic, "CTV1", 4)) return false;
	if (!count || fread(rgb, 1, sizeof rgb, stream) != sizeof rgb) return false;
	first = ftell(stream);
	if (first < 0 || fseek(stream, 0, SEEK_END)) return false;
	long end = ftell(stream);
	if (end < first || (uint64_t)(end - first) != (uint64_t)count * sizeof pixels) return false;
	set_palette(rgb);
	frames = count;
	remaining = 0;
	return true;
}

static bool read_override(void) {
	if (!remaining) {
		if (fseek(stream, first, SEEK_SET)) return false;
		remaining = frames;
	}
	--remaining;
	return fread(pixels, 1, sizeof pixels, stream) == sizeof pixels;
}

static void start_intro(void) {
	close_show();
	set_palette(intro + 8);
	frames = (sizeof intro - HEADER) / FRAME;
	remaining = frames;
	program = OPENING;
}

static bool next_recorded(void) {
	const uint16_t *p = home_mom_records() ? house_tape_next() : NULL;
	if (!p) return false;
	program = RECORDED;
	for (int i = 0; i < FRAME; ++i) {
		uint32_t c = p[i];
		glass[i / WIDTH][i % WIDTH] = (c & 31) << 3 | (c & 31 << 5) << 6 | (c & 31 << 10) << 9;
	}
	held = HOUSE_TAPE_HOLD;
	return true;
}

static void next_picture(void) {
	if (next_recorded()) return;
	if (program == RECORDED) close_show();
	if (program == OFF) {
		if (open_override()) program = OVERRIDE;
		else start_intro();
	}
	if (program == OVERRIDE && !read_override()) start_intro();
	if (program == OPENING) {
		if (!remaining) remaining = frames;
		memcpy(pixels, intro + HEADER + (frames - remaining) * FRAME, FRAME);
		--remaining;
	}
	for (int i = 0; i < FRAME; ++i) glass[i / WIDTH][i % WIDTH] = palette[pixels[i / WIDTH][i % WIDTH]];
	held = HOLD;
}

/* BG1 scroll wraps at 256, as in liberation_draw.c. */
static int scroll(int value, int center) {
	return center + ((value - center + 128) & 255) - 128;
}

void house_tv_see(void) {
	visible = false;
	if (!director_in_town() || emu_read8(BN6_MAP_GROUP) != LAN_HOUSE_GROUP ||
		emu_read8(BN6_MAP_NUMBER) != LAN_HOUSE) {
		if (program != OFF) close_show();
		return;
	}
	if (!seen.on_map || seen.fade) return;
	if (!held) next_picture();
	--held;
	/* At the foot of the stairs the glass starts at (40, 79) on
	 * camera (-104, -68). Each pair of columns climbs one pixel. */
	left = -64 - scroll(emu_read16(GBA_BG1HOFS), seen.px + seen.py);
	top = 11 - scroll(emu_read16(GBA_BG1VOFS), (seen.py - seen.px) / 2);
	visible = left > -WIDTH && left < EMU_W && top > -HEIGHT && top - (WIDTH / 2 - 1) < EMU_H;
}

void director_house_tv(uint32_t *px) {
	if (!visible) return;
	for (int x = 0; x < WIDTH; ++x) {
		int u = left + x;
		if (u < 0 || u >= EMU_W) continue;
		for (int y = 0; y < HEIGHT; ++y) {
			int v = top + y - x / 2;
			if (v < 0 || v >= EMU_H || (seen.chat && v >= 96)) continue;
			uint32_t *p = px + v * EMU_W + u;
			*p = (*p & 0xFF000000u) | glass[y][x];
		}
	}
}
