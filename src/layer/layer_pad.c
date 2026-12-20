/* A layer's exits wear the rings at either end of Lan's HP. A floor
 * sprite has two 32x32 objects, one 16-colour bank per frame. The HP
 * rim's six colours are the same in both banks of its map, so both
 * halves fit beside the animated core. See docs/rom/net-maps.md. */
#include "layer_objs.h"

#include <stddef.h>
#include <stdlib.h>
#include <string.h>

#include "bn6.h"
#include "bn6_map.h"
#include "bytes.h"
#include "emu.h"
#include "hp_tiles.h"
#include "rom.h"

#define BUS 0x08000000u
enum { PAD_LIST = 7, OBJECT_BYTES = 20 };
typedef struct {
	uint8_t header[4], animation[GLITCH_LOOKS][4], frame[GLITCH_LOOKS][HP_LINK_STEPS][BN6_LOOK_FRAME_SIZE];
	uint8_t size[4], tiles[32][32], bank[4], pal[HP_LINK_STEPS][32];
	uint8_t sub[12], objects[HP_LINK_STEPS][OBJECT_BYTES];
} PadSprite;

/* Frame offsets begin just after the header, at the animation table. */
#define PAD_OFFSET(field) ((uint32_t)(offsetof(PadSprite, field) - offsetof(PadSprite, animation)))

/* Keep the pad's existing footprint. Sample the 70x44 painted pixels
 * at the centres of 56x32 destination pixels, allowing for tile flips. */
static void pixels(PadSprite *sprite, const HpTiles *art, bool home) {
	for (int y = 0; y < 32; ++y)
		for (int x = 4; x < 60; ++x) {
			int u = HP_TW * 4 - 35 + (2 * (x - 4) + 1) * 70 / (2 * 56);
			int v = HP_TH * 4 - 22 + (2 * y + 1) * 44 / 64;
			int entry = art->map[0][v / 8 * HP_TW + u / 8];
			int i = ((u & 7) ^ (entry & 0x400 ? 7 : 0)) + 8 * ((v & 7) ^ (entry & 0x800 ? 7 : 0));
			int ink = art->tiles[entry & 1023][i / 2] >> ((i & 1) * 4) & 15;
			/* Wind the two arms at final resolution so a turn never
			 * disappears between adjacent rows of the smaller pad. */
			if (!home && ink >= BN6_HP_EXIT_FIRST && ink < BN6_HP_EXIT_FIRST + BN6_HP_EXIT_COLOURS)
				ink = hp_link_ink((x - 31.5) * 70 / 56, (y - 15.5) * 44 / 32 + 2, true);
			int tile = x / 32 * 16 + y / 8 * 4 + x / 8 % 4;
			sprite->tiles[tile][y % 8 * 4 + x % 8 / 2] |= (uint8_t)(ink << ((x & 1) * 4));
		}
}

static void colours(PadSprite *sprite, const HpTiles *art, bool home, int step) {
	uint8_t *p = sprite->pal[step];
	const uint8_t *base = art->pal[BN6_HP_BLUE_BANK];
	memcpy(p, base, 32);
	if (!home) hp_link_colours(p, (unsigned)step);
	else for (int i = 0; i < BN6_HP_EXIT_COLOURS; ++i)
		memcpy(p + 2 * (BN6_HP_EXIT_FIRST + i), base + 2 * (BN6_HP_EXIT_FIRST + (i + step) % BN6_HP_EXIT_COLOURS), 2);
}

/* The Glitch fork keeps its colour shifts and torn rows. Between
 * tears its current can reverse or jump between opposite phases. */
static void cycle(PadSprite *s, int anim, int n) {
	static const int ticks[GLITCH_LOOKS] = { 8, 5, 4 };
	put32(s->animation[anim], PAD_OFFSET(frame) + (uint32_t)(anim * sizeof s->frame[0]));
	for (int k = 0; k < n; ++k) {
		int phase = anim == 1 ? n - 1 - k : anim == 2 ? k / 2 + (k & 1) * (n / 2) : k;
		uint8_t *f = s->frame[anim][k];
		put32(f + BN6_LOOK_FRAME_TILES, PAD_OFFSET(size));
		put32(f + BN6_LOOK_FRAME_PALS, PAD_OFFSET(bank));
		put32(f + BN6_LOOK_FRAME_SUB, PAD_OFFSET(sub));
		put32(f + BN6_LOOK_FRAME_OAM, PAD_OFFSET(objects) + (uint32_t)phase * OBJECT_BYTES);
		f[16] = (uint8_t)ticks[anim];
		if (k == n - 1) f[BN6_LOOK_FRAME_FLAGS] = 0xC0;
	}
}

/* Read the game's exit's object pair. Its right half mirrored the left.
 * Give that half its own tiles for the spiral. Each frame selects one
 * bank of the sprite, the native animator doing the cycling. */
static void frames(PadSprite *s, const uint8_t *original, const HpTiles *art, bool home) {
	const uint8_t *data = original + 4, *first = data + get32(data);
	memcpy(s->header, original, 4);
	s->header[0] = 32;
	s->header[3] = GLITCH_LOOKS;
	put32(s->size, sizeof s->tiles);
	put32(s->bank, 32);
	memcpy(s->sub, data + get32(first + BN6_LOOK_FRAME_SUB), sizeof s->sub);
	int n = home ? BN6_HP_EXIT_COLOURS : HP_LINK_STEPS;
	for (int k = 0; k < n; ++k) {
		colours(s, art, home, k);
		uint8_t *obj = s->objects[k];
		memcpy(obj, data + get32(first + BN6_LOOK_FRAME_OAM), OBJECT_BYTES);
		obj[9] = 16;
		obj[12] &= 0xBF;
		obj[8] = obj[13] = (uint8_t)(k << 4);
	}
	for (int anim = 0; anim < GLITCH_LOOKS; ++anim) cycle(s, anim, n);
}

int layer_pad_sprite(LayerObjs *out, bool home) {
	out->exit_link = LINK_ORIGINAL;
	uint32_t list = get32(R.data + R.layout->sprite_lists + PAD_LIST * 4) - BUS;
	uint32_t entry = list + BN6_PAD_SLOT * 4;
	if (get32(R.data + entry) != BN6_SPRITE_PLACEHOLDER) return BN6_PAD_TEMPLATE;
	HpTiles *art = calloc(1, sizeof *art);
	if (!art || !hp_ring_tiles(art)) { free(art); return BN6_PAD_TEMPLATE; }
	PadSprite sprite = {0};
	pixels(&sprite, art, home);
	uint32_t from = get32(R.data + list + BN6_PAD_TEMPLATE * 4) - BUS;
	frames(&sprite, R.data + from, art, home);
	free(art);
	uint32_t at = mapslot_alloc(&sprite, sizeof sprite);
	if (!at) return BN6_PAD_TEMPLATE;
	emu_write32(BUS + entry, at);
	out->exit_link = home ? LINK_HOME : LINK_NET;
	return BN6_PAD_SLOT;
}
