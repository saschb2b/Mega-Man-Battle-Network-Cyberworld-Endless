/* A Glitch layer's other looks (glitch.h; docs/game/glitch-layer.md): the
 * layer's own floor picked again in other areas' tiles (netmap_look), and
 * flipped in by BN6's own renderer. A flip writes the look's tile sets
 * into VRAM and its colours into BN6's palette buffer in one step, and its
 * tile map into the buffer BN6 draws the map from (and the screen maps
 * where the picture shows it) in the next: the frame between, one area's
 * tile map read with the other's tiles, is the corruption a GBA really
 * shows, kept as the flip's edge. The way back writes what the look
 * covered, read before it came. Sprites, the walls and the layer's
 * objects never change; a map entered again (after a battle) is BN6's own
 * afresh. All of it in the director's update, never in a draw. */
#include "glitch.h"

#include <SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "bn6.h"
#include "bn6_fields.h"
#include "bn6_map.h"
#include "director_state.h"
#include "emu.h"
#include "gamecall.h"
#include "glitch_field.h"
#include "netmap.h"
#include "rom.h"
#include "run.h"
#include "xbackdrop.h"

/* (the looks made as the layer begins: learning an area's maps takes
 * about a second on a New 3DS, whose heap keeps one area learned at a time,
 * docs/engine/emulation/3ds-memory.md) */
#if defined(__3DS__) || defined(CW_HEAP_3DS) || defined(__PSP__) || defined(CW_HEAP_PSP)
#define LOOKS 2
#else
#define LOOKS 3
#endif
#define VRAM 0x06000000u
#define PALETTE_SIZE 0x1A0    /* the 13 banks BN6 copies at a map's entry (bn6f decompAndCopyMapTiles_8030472) */
#define GBA_BG2HOFS 0x04000018u
#define GBA_BG2VOFS 0x0400001Au

static struct {
	NetmapLook look[LOOKS];
	uint32_t colours[256 * LOOKS];
	int n;
	int shown;            /* the look on screen, -1 the layer's own */
	int step;             /* 0 none; 1 the tiles written, the map next */
	int want;             /* the look the step leads to */
	/* (what the looks cover, as it was before one came) */
	uint32_t lo, hi;      /* the VRAM they write */
	uint32_t *vram;
	size_t vram_cap;
	uint8_t pal[PALETTE_SIZE];
	uint16_t *map;
	size_t map_bytes, map_cap;
	bool kept;
	/* (the backdrops: each look's area's BGAnimData record, the map's own,
	 * whether a look's is on BG3 now, and a queued async LoadBGAnimData) */
	uint32_t bg[LOOKS], own_bg;
	bool bg_on, bg_pending, bg_want;
} L;

void glitch_looks_free(void) {
	if (L.bg_pending) game_call_cancel();
	for (int k = 0; k < L.n; ++k) netmap_look_free(&L.look[k]);
	free(L.vram);
	free(L.map);
	memset(&L, 0, sizeof L);
	L.shown = -1;
}

/* (area `a` among the `n` in `out` or the layer's own: not taken again) */
static bool taken(const int *out, int n, int a, int own) {
	bool seen = a == own;
	for (int j = 0; j < n; ++j) seen |= out[j] == a;
	return seen;
}

/* (the areas a look may come from: those that draw the run's areas this
 * run, BN6's and another net's, the layer's own left out; in an order of
 * the layer's seed, after the `nfirst` in `first`, any area (glitchlook=,
 * another game's area N as -1 - N), first) */
static int candidates(int *out, int max, int own, const int *first, int nfirst) {
	int n = 0;
	for (int k = 0; k < nfirst && n < max; ++k) {
		int a = first[k] < 0 ? NET_AREAS - 1 - first[k] : first[k];
		if (!taken(out, n, a, own)) out[n++] = a;
	}
	int forced = n;
	for (int b = 0; b < BIOME_COUNT && n < max; ++b) {
		int a[2] = { run_dress(b), b };
		for (int i = 0; i < 2; ++i)
			if (!taken(out, n, a[i], own) && n < max) out[n++] = a[i];
	}
	uint32_t h = run.layer_seed | 1;
	for (int i = n - 1; i > forced; --i) {
		h ^= h << 13; h ^= h >> 17; h ^= h << 5;
		int j = forced + (int)(h % (uint32_t)(i - forced + 1)), t = out[i];
		out[i] = out[j];
		out[j] = t;
	}
	return n;
}

void glitch_looks_make(GlitchField *field, int own, const int *first, int nfirst) {
	glitch_looks_free();
	int areas[2 * BIOME_COUNT + 4], n = candidates(areas, 2 * BIOME_COUNT + 4, own, first, nfirst < 4 ? nfirst : 4), got[LOOKS];
	uint32_t t0 = SDL_GetTicks();
	for (int i = 0; i < n && L.n < LOOKS; ++i)
		if (netmap_look(areas[i], &L.look[L.n])) {
			L.bg[L.n] = xbackdrop_area_record(areas[i]);
			/* (another game's look in the colours its own layer shows, its
			 * palette scripts' first frames: a bank its map stores blank,
			 * BN5's Undernet's skull totems', is coloured by its script) */
			xbackdrop_palette_first(areas[i], L.look[L.n].gfx.pal, L.look[L.n].gfx.npal);
			const AreaVram *g = &L.look[L.n].gfx;
			for (unsigned j = 0; j < g->npal / 2 && j < 256; ++j) {
				unsigned c = (unsigned)g->pal[2 * j] | (unsigned)g->pal[2 * j + 1] << 8;
				L.colours[256 * L.n + j] = gba_shown(c);
			}
			got[L.n++] = areas[i];
		}
	field->looks = L.look;
	field->colours = L.colours;
	field->n = L.n;
	L.own_bg = xbackdrop_map_record(D.group, D.number);
	printf("glitch: %d looks of other areas (", L.n);
	for (int k = 0; k < L.n; ++k) printf("%s%d", k ? ", " : "", got[k]);
	printf(") in %u ms\n", (unsigned)(SDL_GetTicks() - t0));
	L.lo = 0xFFFFFFFFu;
	for (int k = 0; k < L.n; ++k)
		for (int b = 0; b < 2; ++b) {
			const AreaVram *g = &L.look[k].gfx;
			if (!g->tiles[b]) continue;
			if (g->vram[b] < L.lo) L.lo = g->vram[b];
			if (g->vram[b] + g->n[b] > L.hi) L.hi = (uint32_t)(g->vram[b] + g->n[b]);
		}
	L.hi = (L.hi + 3) & ~3u;
}

int glitch_look_shown(void) { return L.shown; }

/* (VRAM takes 32-bit-aligned spans through bulk emu_write) */
static void vram_write(uint32_t at, const uint8_t *p, size_t n) {
	size_t aligned = n & ~(size_t)3u;
	if (aligned) emu_write(VRAM + at, p, aligned);
}

/* What the looks cover, read as it is (the layer's own, its colours
 * cycled as far as they are); buffers are reused across flips on the layer */
static void keep_own(int tw, int th) {
	size_t vram_bytes = L.hi > L.lo ? (size_t)(L.hi - L.lo) : 0;
	size_t map_bytes = (size_t)tw * (size_t)th * 4u;
	if (vram_bytes > L.vram_cap) {
		uint32_t *v = realloc(L.vram, vram_bytes);
		if (!v) { L.kept = false; return; }
		L.vram = v;
		L.vram_cap = vram_bytes;
	}
	if (map_bytes > L.map_cap) {
		uint16_t *m = realloc(L.map, map_bytes);
		if (!m) { L.kept = false; return; }
		L.map = m;
		L.map_cap = map_bytes;
	}
	L.map_bytes = map_bytes;
	L.kept = (!vram_bytes || L.vram) && (!map_bytes || L.map);
	if (!L.kept) return;
	if (vram_bytes) emu_read_bytes(VRAM + L.lo, (uint8_t *)L.vram, (uint32_t)vram_bytes);
	emu_read_bytes(BN6_BG_PALETTE, L.pal, PALETTE_SIZE);
	if (map_bytes) emu_read_bytes(BN6_MAP_TILEMAP + BN6_MAP_TILEMAP_HEAD, (uint8_t *)L.map, (uint32_t)map_bytes);
}

/* The screen maps where the picture shows the tile map (and a tile round
 * it), both layers: BG1 and BG2 scroll alike (bn6_map.h) */
static void screen_refresh(int tw, int th, const uint16_t *map) {
	int px = bn6_player_x(), py = bn6_player_y();
	int u = px + py + 4 * tw - 120, v = (py - px) / 2 + 4 * th - 80;
	int cu = (emu_read16(GBA_BG2HOFS) & 0x1FF) - 376 + 4 * tw, cv = (emu_read16(GBA_BG2VOFS) & 0x1FF) + 176 + 4 * th;
	u += ((cu - u) % 256 + 256 + 128) % 256 - 128;
	v += ((cv - v) % 256 + 256 + 128) % 256 - 128;
	int tx0 = (u >> 3) - 1, ty0 = (v >> 3) - 1, ox = ((376 - 4 * tw) >> 3) & 31, oy = ((-176 - 4 * th) >> 3) & 31;
	uint16_t row[32];
	size_t plane = (size_t)tw * (size_t)th;
	for (int layer_k = 0; layer_k < 2; ++layer_k) {
		uint32_t screen = layer_k ? BN6_BG2_SCREEN : BN6_BG1_SCREEN;
		const uint16_t *src = map + (size_t)layer_k * plane;
		for (int ty = ty0; ty < ty0 + 22; ++ty) {
			if (ty < 0 || ty >= th) continue;
			const uint16_t *srow = src + (size_t)ty * (size_t)tw;
			for (int k = 0; k < 32; ++k) {
				int tx = tx0 + k;
				row[(tx + ox) & 31] = tx >= 0 && tx < tw ? srow[tx] : 0;
			}
			emu_write(screen + 64u * (uint32_t)((ty + oy) & 31), row, sizeof row);
		}
	}
}

void glitch_look_flip(int k) {
	if (k >= L.n || k == L.shown || (L.step && k == L.want) || !on_map()) return;
	int tw = emu_read8(BN6_MAP_TILEMAP_W), th = emu_read8(BN6_MAP_TILEMAP_H);
	if (k >= 0 && (tw != L.look[k].tw || th != L.look[k].th)) return;
	if (L.shown < 0) keep_own(tw, th);
	if (!L.kept) return;
	/* (the tiles and colours first: the frame between keeps the map) */
	if (k >= 0) {
		const AreaVram *g = &L.look[k].gfx;
		for (int b = 0; b < 2; ++b) if (g->tiles[b]) vram_write(g->vram[b], g->tiles[b], g->n[b]);
		emu_write(BN6_BG_PALETTE, g->pal, g->npal < PALETTE_SIZE ? g->npal : PALETTE_SIZE);
	} else {
		vram_write(L.lo, (const uint8_t *)L.vram, L.hi - L.lo);
		emu_write(BN6_BG_PALETTE, L.pal, PALETTE_SIZE);
	}
	/* (the sky with the floor: the look's area's backdrop on BG3, its tiles,
	 * map and bank 0, queued onto the next normal frame through BN6's own
	 * LoadBGAnimData so the flip never stalls for an extra synchronous frame) */
	if (L.bg_pending) { game_call_cancel(); L.bg_pending = false; }
	uint32_t bg = k >= 0 ? L.bg[k] : L.bg_on ? L.own_bg : 0;
	if (bg && L.own_bg && game_call_queue(BN6_LOAD_BG_ANIM_DATA, bg, 0)) {
		L.bg_pending = true;
		L.bg_want = k >= 0;
	}
	L.want = k;
	L.step = 1;
}

/* (a map entered again, after a battle: BN6's own tile map back in its
 * buffer, whatever look was shown) */
static void map_entered(void) {
	if (L.shown < 0 || L.step) return;
	const uint16_t *map = L.look[L.shown].map;
	const uint8_t *mem = emu_memory(BN6_MAP_TILEMAP + BN6_MAP_TILEMAP_HEAD, (uint32_t)L.map_bytes);
	for (size_t k = 0; k < L.map_bytes / 2; k += 97) {
		uint16_t cur;
		if (mem) memcpy(&cur, mem + 2 * k, 2);
		else cur = emu_read16(BN6_MAP_TILEMAP + BN6_MAP_TILEMAP_HEAD + 2 * (uint32_t)k);
		if (cur != map[k]) { L.shown = -1; L.bg_on = false; return; }
	}
}

void glitch_look_update(void) {
	if (!on_map()) {
		if (L.bg_pending) { game_call_cancel(); L.bg_pending = false; }
		return;
	}
	if (L.bg_pending && game_call_queued_done()) {
		L.bg_on = L.bg_want;
		L.bg_pending = false;
	}
	map_entered();
	if (L.step != 1 || L.bg_pending) return;
	int tw = emu_read8(BN6_MAP_TILEMAP_W), th = emu_read8(BN6_MAP_TILEMAP_H);
	const uint16_t *map = L.want >= 0 ? L.look[L.want].map : L.map;
	if ((size_t)tw * (size_t)th * 4u == L.map_bytes) {
		emu_write(BN6_MAP_TILEMAP + BN6_MAP_TILEMAP_HEAD, map, L.map_bytes);
		screen_refresh(tw, th, map);
	}
	L.shown = L.want;
	L.step = 0;
}
