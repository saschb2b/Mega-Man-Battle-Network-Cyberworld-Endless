/* A local silent loop on the glass in Lan's house (tools/house_tv.py).
 * Only the display copy changes. The original picture stays underneath. */
#include "director_see.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "bn6.h"
#include "director.h"
#include "emu.h"
#include "game.h"
#include "lan_house.h"

#define GBA_BG1HOFS 0x04000014u
#define GBA_BG1VOFS 0x04000016u
enum { WIDTH = 32, HEIGHT = 18, FRAMES = 36, HOLD = 5 };
typedef struct {
	uint32_t palette[256];
	uint8_t pixels[FRAMES][HEIGHT][WIDTH];
} Show;

static Show *show;
static int left, top;
static unsigned tick;
static bool visible;

static Show *load_show(void) {
	char path[544];
	snprintf(path, sizeof path, "%s/house-tv.dat", g_data_dir);
	FILE *f = fopen(path, "rb");
	if (!f) return NULL;
	uint8_t header[4 + 256 * 3];
	Show *s = malloc(sizeof *s);
	if (!s || fread(header, 1, sizeof header, f) != sizeof header || memcmp(header, "CTV1", 4) ||
		fread(s->pixels, 1, sizeof s->pixels, f) != sizeof s->pixels || fgetc(f) != EOF) {
		free(s);
		s = NULL;
	}
	fclose(f);
	if (s) for (int i = 0; i < 256; ++i) {
		const uint8_t *rgb = header + 4 + 3 * i;
		s->palette[i] = rgb[0] | rgb[1] << 8 | rgb[2] << 16;
	}
	return s;
}

/* BG1 scroll wraps at 256, as in liberation_draw.c. */
static int scroll(int value, int center) {
	return center + ((value - center + 128) & 255) - 128;
}

void house_tv_see(void) {
	static bool tried;
	visible = false;
	if ((tried && !show) || !director_in_town() || !seen.on_map || seen.fade ||
		emu_read8(BN6_MAP_GROUP) != LAN_HOUSE_GROUP || emu_read8(BN6_MAP_NUMBER) != LAN_HOUSE) return;
	if (!tried) {
		tried = true;
		show = load_show();
		if (!show) return;
	}
	/* At the foot of the stairs the glass starts at (40, 79) on
	 * camera (-104, -68). Each pair of columns climbs one pixel. */
	left = -64 - scroll(emu_read16(GBA_BG1HOFS), seen.px + seen.py);
	top = 11 - scroll(emu_read16(GBA_BG1VOFS), (seen.py - seen.px) / 2);
	tick = (tick + 1) % (FRAMES * HOLD);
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
			*p = (*p & 0xFF000000u) | show->palette[show->pixels[tick / HOLD][y][x]];
		}
	}
}
