/* The run's Glitch layer, the director's part (glitch.h; docs/game/glitch-layer.md).
 *
 * The stage is the share of the layer's Mystery Data taken (BN6's own
 * flags, which a CONTINUE restores): its data lie at the ends of its
 * detours, so the layer comes apart the further he explores it. Each glitch is decided in the update, on numbers
 * of its own (the generator's and the game's left alone), and drawn over
 * the frame read-only: rows of the floor torn sideways, blocks of it
 * slipped by a tile, its colours turned. On the layer holding the warp the
 * same glitches stay round the warp. Sprites, the chat box and BN6's own
 * picture underneath are never changed by a draw. */
#include "glitch.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "bn6.h"
#include "bn6_fields.h"
#include "bn6_forms.h"
#include "debug.h"
#include "devtools.h"
#include "director.h"
#include "director_layer.h"
#include "director_state.h"
#include "emu.h"
#include "flags.h"
#include "glitch_words.h"
#include "mapslot.h"
#include "net.h"
#include "netmap.h"
#include "npc_sprite.h"
#include "run.h"
#include "talk.h"

#define CAM_X 120          /* where the camera's point shows */
#define CAM_Y 80
#define BOX_TOP 96         /* a chat box's rows, left whole */
#define ZONE 30            /* the warp's glitch: this many rows above and below it */
#define GBA_OBJ_PALETTE 0x05000200u   /* the sprites' 256 colours */

/* The share of the layer's Mystery Data taken (in hundredths) each stage
 * begins at, the first data taken stage 1's */
static const int stage_at[GLITCH_STAGES] = { 0, 1, 30, 55, 80 };
/* Frames between glitches at each stage, from and to */
static const int gap_lo[GLITCH_STAGES] = { 300, 180, 100, 60, 30 }, gap_hi[GLITCH_STAGES] = { 600, 360, 220, 140, 80 };

enum { FX_NONE, FX_TEAR, FX_SLIP, FX_TURN, FX_FLIP };

#define FLIP_EDGE 6        /* a flip's frames in and out under the mosaic */
#define LOOK_MOSAIC 12     /* the warp's new look under BN6's mosaic as it comes, clearing over the glitch */
#define LOOK_SET 2         /* frames its loop stays pointed at the new look's snippet */

static struct {
	bool on;            /* a Glitch layer */
	bool warp;          /* a layer holding its warp, or a Glitch layer its copy */
	int wx, wy;         /* ... its world place */
	int floor;          /* the layer's floor panels */
	int stage, said;    /* its stage, and the stages said */
	int share;          /* the share of its Mystery Data taken, in hundredths */
	uint32_t rng;       /* its own numbers */
	int next;           /* D.frame of the next glitch */
	int fx, fx_left;    /* the glitch under way */
	int fx_len;         /* ... and its length */
	uint32_t fx_seed;
	/* (for the draw: where the warp shows, a chat box open, on the map, the
	 * sprites' colours, a bit each of BGR555) */
	int sx, sy, mx, my;
	int look;           /* the warp's colours, turned one of three ways */
	int look_k;         /* its look now (D.objs.look_sprite: the warp's pad, the copy's form) */
	int look_set, blur, blur_len;   /* frames of its new look's snippet, and of its mosaic clearing */
	int box_w, box_up, box_down;    /* the box its glitches are drawn in, round its foot */
	int jitter;         /* frames left of a small jitter between its glitches */
	uint32_t jitter_seed;
	unsigned tick;      /* the update's frames, for a glitch's alternating frames */
	bool box, shown;
#ifdef CW_GPSP
	uint8_t sprite[32768 / 8];
#endif
	bool settled;       /* the copy deleted: the glitch gone */
	int stall, drag;    /* a flip's first frames with the music stalled, and its tempo's factor after (glitch_music) */
	int flips;          /* the flips since the layer began (a state's words) */
} G;

static uint32_t next_rng(void) {
	G.rng ^= G.rng << 13;
	G.rng ^= G.rng >> 17;
	G.rng ^= G.rng << 5;
	return G.rng;
}

static int roll(int lo, int hi) { return lo + (int)(next_rng() % (uint32_t)(hi - lo + 1)); }

void glitch_layer_begin(void) {
	memset(&G, 0, sizeof G);
	glitch_music_whole();
	G.on = run.side_kind == LAYER_GLITCH;
	G.rng = run.layer_seed ^ 0x9E3779B9u;
	if (!G.rng) G.rng = 1;
	/* (the pad that glitches: the exit pad of the layer whose fork leads to
	 * the Glitch layer, docs/game/ways-on.md, its own look first) */
	bool fork = run.side_kind == LAYER_NORMAL && !layer.boss_layer && !layer.dark && run_glitch_at(run.depth);
	if (fork) G.look_k = 1;
	for (int i = 0; i < layer.nobj; ++i)
		if ((fork && layer.obj[i].type == OBJ_EXIT) || layer.obj[i].type == OBJ_COPY) {
			G.warp = true;
			netmap_world((int)layer.obj[i].x, (int)layer.obj[i].y, &G.wx, &G.wy);
			/* (a pad flat on the floor, a Navi standing) */
			bool pad = layer.obj[i].type == OBJ_EXIT;
			G.box_w = pad ? 36 : 18;
			G.box_up = pad ? 30 : 52;
			G.box_down = pad ? 22 : 10;
		}
	for (int y = 0; y < MAP_H; ++y)
		for (int x = 0; x < MAP_W; ++x) G.floor += layer.cell[y][x] == C_PATH;
	G.next = roll(gap_lo[0], gap_hi[0]);
	G.look = 1;
	if (G.on) glitch_looks_make(D.layer_tiles, dev.glitch_look, dev.glitch_looks);
	else glitch_looks_free();
}

/* The stage from the layer's Mystery Data taken, BN6's own flags (so a
 * CONTINUE keeps it): each data taken deepens the glitch; never lower
 * than it was */
static void measure(void) {
	if (dev.glitch_stage > 0) { G.stage = dev.glitch_stage - 1 < GLITCH_STAGES ? dev.glitch_stage - 1 : GLITCH_STAGES - 1; return; }
	int taken = 0;
	for (int k = 0; k < D.objs.nmd; ++k) taken += flag_get(MAPSLOT_MD_FLAG + k);
	int share = D.objs.nmd ? (taken * 100 + D.objs.nmd - 1) / D.objs.nmd : 0, s = 0;
	G.share = share;
	while (s + 1 < GLITCH_STAGES && share >= stage_at[s + 1]) ++s;
	if (s > G.stage) G.stage = s;
}

/* The warp's next look: a pad of another kind the map loaded, under BN6's
 * mosaic (its talker's look snippet, npc_talker_looks); on a Glitch layer
 * its copy's, another of its forms' bodies (Its copy), at a block slipped
 * or a flip, and never while a box is open */
static void warp_look_next(int frames) {
	const NpcLooks *w = &D.objs.glitch_warp;
	if (!w->jump_at || !w->look || !w->blur) return;
	if (G.on && (G.settled || (G.fx != FX_SLIP && G.fx != FX_FLIP) || emu_read8(BN6_CHATBOX))) return;
	int other[GLITCH_LOOKS], n = 0;
	for (int k = 0; k < GLITCH_LOOKS; ++k)
		if (k != G.look_k && (D.objs.glitch_looks >> k & 1)) other[n++] = k;
	if (!n) return;
	G.look_k = other[roll(0, n - 1)];
	int list = D.objs.look_list[G.look_k], sprite = D.objs.look_sprite[G.look_k];
	uint8_t was[4] = { (uint8_t)sprite, (uint8_t)(list * 4), 0x16, (uint8_t)npc_sprite_stand(list, sprite, D.objs.look_anim[G.look_k]) },
		m[2] = { LOOK_MOSAIC, LOOK_MOSAIC };
	emu_write(w->look + 1, was, sizeof was);
	emu_write(w->look + 6, m, 2);
	if (G.on && emu_debug_on()) fprintf(stderr, "glitch: the copy's body now look %d, list %d sprite %#x\n", G.look_k, list, sprite);
	G.look_set = LOOK_SET;
	G.blur = G.blur_len = frames + LOOK_SET;
}

/* Each frame: the warp's loop pointed at its new look's snippet, then at
 * its mosaic clearing, then back at itself */
static void warp_look_step(void) {
	const NpcLooks *w = &D.objs.glitch_warp;
	if (!w->jump_at) return;
	uint32_t target = w->loop;
	if (G.look_set > 0) {
		--G.look_set;
		target = w->look;
	} else if (G.blur > 0) {
		--G.blur;
		int size = G.blur > 2 ? LOOK_MOSAIC * (G.blur - 2) / G.blur_len : 0;
		uint8_t m[2] = { (uint8_t)size, (uint8_t)size };
		emu_write(w->blur + 1, m, 2);
		target = w->blur;
	}
	if (emu_read32(w->jump_at) != target) emu_write32(w->jump_at, target);
}

/* Between the warp's glitches, now and then a frame or two of a few rows
 * slipped a pixel or two: it never quite holds still */
static void warp_jitter(void) {
	if (G.on || G.fx != FX_NONE) return;
	if (G.jitter > 0) { --G.jitter; return; }
	if (roll(0, 59)) return;
	G.jitter = roll(1, 2);
	G.jitter_seed = next_rng();
}

/* How near the heart MegaMan is, 0 (HEART_REACH world units off or more,
 * walking across) to HEART_REACH at the copy: the glitch thickens towards
 * it, a warmer and colder that leads to the heart (docs/game/glitch-layer.md,
 * Towards the heart) */
#define HEART_REACH 448
static int heart_near(void) {
	if (!G.on || !G.warp) return 0;
	int d = abs(bn6_player_x() - G.wx) + abs(bn6_player_y() - G.wy);
	return d < HEART_REACH ? HEART_REACH - d : 0;
}

/* The stage the glitch shows: the layer's, a stage more from a third of the
 * way in to the heart and two from two thirds; its battles and words keep
 * the layer's own */
static int shown_stage(int near) {
	int s = G.on ? G.stage + (3 * near >= HEART_REACH) + (3 * near >= 2 * HEART_REACH) : 0;
	return s < GLITCH_STAGES ? s : GLITCH_STAGES - 1;
}

/* The next glitch: torn rows first, blocks slipped from stage 1, colours
 * turned from stage 2; longer the further the layer has come apart, and
 * nearer each other near the heart */
static void schedule(void) {
	if (G.fx_left > 0) { --G.fx_left; return; }
	/* (a flip over: the layer's own back; the warp's new colours) */
	if (G.fx == FX_FLIP) glitch_look_flip(-1);
	if (G.fx != FX_NONE) G.look = 1 + (G.look + roll(0, 1)) % 3;
	G.fx = FX_NONE;
	if (D.frame < G.next) return;
	int near = heart_near(), s = shown_stage(near), kinds = s >= 2 ? 3 + (glitch_looks() > 0) : s >= 1 ? 2 : 1;
	G.fx = FX_TEAR + roll(0, kinds - 1);
	G.fx_left = G.fx == FX_FLIP ? roll(10 + 20 * (s - 2), 30 + 50 * (s - 2)) : roll(2, 4 + 2 * s);
	G.fx_len = G.fx_left;
	G.fx_seed = next_rng();
	if (G.fx == FX_FLIP) { glitch_look_flip(roll(0, glitch_looks() - 1)); ++G.flips; }
	/* (the music drags while the floor is another area's, stalled at its
	 * edge from stage 3: Its sound) */
	G.stall = G.fx == FX_FLIP && s >= 3 ? roll(4, 4 + 4 * (s - 2)) : 0;
	G.drag = roll(0x90, 0xD0);
	warp_look_next(G.fx_left);
	/* (the warp's: every three to seven seconds) */
	G.next = D.frame + G.fx_left + (G.on ? roll(gap_lo[s], gap_hi[s]) * (2 * HEART_REACH - near) / (2 * HEART_REACH) : roll(180, 420));
}

/* (the warp on the screen, from BN6's camera as it is drawn) */
static void warp_on_screen(void) {
	uint32_t cam = emu_read32(BN6_TOOLKIT + BN6_TOOLKIT_CAMERA);
	int cx = (int32_t)emu_read32(cam + BN6_CAMERA_RENDER_X) >> 16, cy = (int32_t)emu_read32(cam + BN6_CAMERA_RENDER_Y) >> 16;
	int cz = (int32_t)emu_read32(cam + BN6_CAMERA_RENDER_Z) >> 16;
	int cam_u = cx + cy, cam_v = (cy - cx) / 2 - cz;
	G.sx = G.wx + G.wy - cam_u + CAM_X;
	G.sy = (G.wy - G.wx) / 2 - cam_v + CAM_Y;
	int px = bn6_player_x(), py = bn6_player_y(), pz = bn6_player_z();
	G.mx = px + py - cam_u + CAM_X;
	G.my = (py - px) / 2 - pz - cam_v + CAM_Y;
}

/* The stage's words, once each from stage 2, when nothing else is said */
static void stage_words(void) {
	if (G.said >= G.stage || D.beat[0] || talk_busy() || emu_read8(BN6_CHATBOX) || D.area_card) return;
	const char *w = glitch_stage_words(G.said + 1);
	if (!w || talk_start(w, FACE_MEGAMAN)) ++G.said;
}

/* (the run log's stdout: the stage a Glitch layer was left at, for the
 * stages' tuning, docs/game/glitch-layer.md) */
static void left_at(void) {
	static uint32_t told;
	if (!G.on || told == run.layer_seed || D.objs.exit_x == 0) return;
	int px = bn6_player_x(), py = bn6_player_y();
	if (abs(px - D.objs.exit_x) + abs(py - D.objs.exit_y) > 48) return;
	told = run.layer_seed;
	printf("glitch: at the exit at stage %d, %d%% of its data taken%s\n", G.stage, G.share, G.settled ? ", the copy deleted" : "");
}

static void glitch_stage_step(void) {
	if (!G.on || G.settled) return;
	/* (the copy deleted before a quit: a CONTINUE makes the layer anew, its
	 * glitch with it, and the game's flag says it had settled; without this
	 * the layer glitched again, its battles a stage's again, for a copy
	 * that was gone: tests/scenarios' extras_glitch) */
	if (flag_get(LAYER_COPY_WON_FLAG)) { glitch_settle(); return; }
	measure();
	stage_words();
}

#ifdef CW_GPSP
static void gpsp_sprite_palette(void) {
	if (G.fx == FX_NONE) return;
	uint8_t pal[512];
	emu_read_bytes(GBA_OBJ_PALETTE, pal, sizeof pal);
	memset(G.sprite, 0, sizeof G.sprite);
	for (uint32_t i = 0; i < 256; ++i) {
		int c = (pal[2 * i] | (pal[2 * i + 1] << 8)) & 0x7FFF;
		G.sprite[c >> 3] |= (uint8_t)(1u << (c & 7));
	}
}
#endif

void glitch_update(void) {
	G.shown = false;
	bool map = on_map();
	if (map) left_at();
	if ((!G.on && !G.warp) || !map) {
		if (G.on) glitch_look_update();
		return;
	}
	glitch_stage_step();
	glitch_look_update();
	warp_look_step();
	if (G.settled) {
		if (glitch_look_shown() >= 0) glitch_look_flip(-1);
		glitch_music(0x100);
		G.fx = FX_NONE;
		return;
	}
	/* (dev, glitchhold: the first look held on the floor, the rest still,
	 * for a capture of an area's look: docs/game/glitch-layer.md) */
	if (dev.glitch_hold && G.on && glitch_looks() > 0) {
		if (glitch_look_shown() != 0) glitch_look_flip(0);
		G.fx = FX_NONE;
		return;
	}
	schedule();
	glitch_music(G.fx != FX_FLIP || glitch_look_shown() < 0 ? 0x100 : G.fx_len - G.fx_left < G.stall ? 0 : G.drag);
	warp_jitter();
	++G.tick;
	G.box = emu_read8(BN6_CHATBOX) != 0;
	if (G.warp) warp_on_screen();
#ifdef CW_GPSP
	gpsp_sprite_palette();
#endif
	G.shown = true;
}

void glitch_battle(int *depth, bool *mixed) {
	if (!G.on || G.settled) return;
	if (G.stage >= 2) *mixed = true;
	if (G.stage >= 3) *depth += 3;
}

void glitch_describe(FILE *f) {
	static const char *const fx[] = { "none", "tear", "slip", "turn", "flip" };
	fprintf(f, "glitchwarp %s\n", G.warp && !G.on ? "here" : "none");
	if (!G.on) return;
	int depth = run.depth, look = glitch_look_shown();
	bool mixed = false;
	glitch_battle(&depth, &mixed);
	fprintf(f, "glitchstage %d\nglitchshare %d\nglitchsaid %d\nglitchlooks %d\nglitchflips %d\nglitchfx %s\n", G.stage, G.share, G.said, glitch_looks(), G.flips, fx[G.fx]);
	if (look < 0) fprintf(f, "glitchlook own\n");
	else fprintf(f, "glitchlook %d\n", look);
	fprintf(f, "glitchbattles %s\nglitched %s\n", depth != run.depth ? "deeper" : mixed ? "mixed" : "own", G.settled ? "settled" : "on");
	if (G.warp)
		fprintf(f, "copy %s\n", flag_get(LAYER_COPY_TAKEN_FLAG) ? "taken" : flag_get(LAYER_COPY_WON_FLAG) ? "deleted"
			: glitch_copy_fighting() ? "fighting" : "waiting");
}

void glitch_settle(void) {
	G.settled = true;
	G.fx = FX_NONE;
}

/* ---- the frame ---- */

/* (a pixel of the map's layers: on mGBA its top byte tags each pixel's layer
 * directly, BG1=0x18 and BG2=0x28, sprites clear 0x08, BG0 is HUD text, BG3
 * and backdrop are 0xF8/0xFC; on gpSP, fall back to the OBJ palette table) */
#ifndef CW_GPSP
static inline bool floor_px(uint32_t c) {
	uint32_t tag = c & 0x38000000u;
	return tag == 0x18000000u || tag == 0x28000000u;
}
static inline bool sprite_px(uint32_t c) { return !(c & 0x08000000u); }
#else
static inline bool floor_px(uint32_t c) {
	if (c >> 24 == 0xF8) return false;
	int k = (int)((c & 0xFF) >> 3 | (c >> 11 & 0x1F) << 5 | (c >> 19 & 0x1F) << 10);
	return !(G.sprite[k >> 3] >> (k & 7) & 1);
}
static inline bool sprite_px(uint32_t c) { return c >> 24 != 0xF8 && !floor_px(c); }
#endif

static uint32_t hash(uint32_t a, uint32_t b) {
	uint32_t h = (a ^ 0x85EBCA6Bu) * 0xC2B2AE35u ^ b * 0x27D4EB2Fu;
	return h ^ h >> 15;
}

/* Rows torn sideways in bands, a band's rows all by one offset */
static void tear(uint32_t *px, int y0, int y1) {
	uint32_t row[EMU_W];
	for (int band = y0 / 6; band * 6 < y1; ++band) {
		uint32_t h = hash(G.fx_seed, (uint32_t)band);
		if (h % 3) continue;
		int dx = (int)(h >> 8 & 31) - 16;
		if (!dx) continue;
		int start = band * 6 < y0 ? y0 : band * 6, end = band * 6 + 6 < y1 ? band * 6 + 6 : y1;
		int fx0 = dx > 0 ? EMU_W - dx : -dx;
		for (int y = start; y < end; ++y) {
			uint32_t *dst = px + y * EMU_W;
			memcpy(row, dst, sizeof row);
			for (int x = 0, fx = fx0; x < EMU_W; ++x) {
				uint32_t from = row[fx];
				if (++fx == EMU_W) fx = 0;
				if (floor_px(dst[x]) && floor_px(from)) dst[x] = from;
			}
		}
	}
}

/* Blocks of 8 by 8 slipped by a tile, as a tile map read a tile off */
static void slip(uint32_t *px, int y0, int y1) {
	for (int by = y0 / 8; by * 8 < y1; ++by) {
		int ey = by * 8 + 8 < y1 ? by * 8 + 8 : y1;
		for (int bx = 0; bx < EMU_W / 8; ++bx) {
			uint32_t h = hash(G.fx_seed, (uint32_t)(by * 64 + bx));
			if (h % 7) continue;
			int sx = (h >> 8 & 1) ? 8 : -8;
			int x0 = bx * 8, x1 = x0 + 8;
			if (x0 + sx < 0) x0 = -sx;
			if (x1 + sx > EMU_W) x1 = EMU_W - sx;
			for (int y = by * 8; y < ey; ++y) {
				uint32_t *dst = px + y * EMU_W;
				for (int x = x0; x < x1; ++x) {
					uint32_t from = dst[x + sx];
					if (floor_px(dst[x]) && floor_px(from)) dst[x] = from;
				}
			}
		}
	}
}

/* Colours turned round in bands, red to green to blue */
static void turn(uint32_t *px, int y0, int y1) {
	for (int band = y0 / 10; band * 10 < y1; ++band) {
		if (hash(G.fx_seed, (uint32_t)band) & 1) continue;
		int start = band * 10 < y0 ? y0 : band * 10, end = band * 10 + 10 < y1 ? band * 10 + 10 : y1;
		for (int y = start; y < end; ++y) {
			uint32_t *dst = px + y * EMU_W;
			for (int x = 0; x < EMU_W; ++x) {
				uint32_t c = dst[x];
				if (floor_px(c)) dst[x] = (c & 0xFF000000u) | (c & 0xFF) << 8 | (c >> 8 & 0xFF) << 16 | (c >> 16 & 0xFF);
			}
		}
	}
}

/* A flip's edges under BN6's mosaic, as the title changes its backdrops:
 * blocks of `n` by `n`, each its first pixel's colour (block-stepped with
 * no per-pixel modulo on ARM11) */
static void mosaic(uint32_t *px, int y0, int y1, int n) {
	for (int by = y0; by < y1; by += n) {
		int ey = by + n < y1 ? by + n : y1;
		for (int bx = 0; bx < EMU_W; bx += n) {
			uint32_t from = px[by * EMU_W + bx];
			if (!floor_px(from)) continue;
			int ex = bx + n < EMU_W ? bx + n : EMU_W;
			for (int y = by; y < ey; ++y) {
				uint32_t *dst = px + y * EMU_W;
				for (int x = bx; x < ex; ++x)
					if (floor_px(dst[x])) dst[x] = from;
			}
		}
	}
}

/* The warp's own look, and the copy's (its sprite and what stands round
 * it, MegaMan's box left alone): its colours turned one of three ways,
 * never the Undernet's purple nor the guardian's own, the way changed with
 * each glitch; in a glitch, its rows torn sideways, sprite and all */

/* (MegaMan's box, and BN6's HP window in the corner, left alone) */
#define HP_W 48
#define HP_H 18

static inline bool megaman_x(int x, bool mm_y, bool hp_y) {
	return (mm_y && abs(x - G.mx) <= 12) || (hp_y && x < HP_W);
}

static inline uint32_t turned(uint32_t c, int way) {
	uint32_t r = c & 0xFF, g = c >> 8 & 0xFF, b = c >> 16 & 0xFF, a = c & 0xFF000000u;
	if (way == 1) return a | g | b << 8 | r << 16;
	if (way == 2) return a | b | r << 8 | g << 16;
	return a | (255 - r) | (255 - g) << 8 | (255 - b) << 16;
}

/* (a steady row of the box: in-place sprite recolour, no scanline copy) */
static void warp_row_still(uint32_t *dst, int x0, int x1, bool mm_y, bool hp_y) {
	for (int x = x0; x < x1; ++x) {
		if ((mm_y || hp_y) && megaman_x(x, mm_y, hp_y)) continue;
		uint32_t c = dst[x];
		if (sprite_px(c)) dst[x] = turned(c, G.look);
	}
}

/* (a row of the box shifted `dx` round within [x0, x1), its sprite's
 * colours turned, MegaMan's box left) */
static void warp_row_shift(uint32_t *dst, int x0, int x1, int dx, bool mm_y, bool hp_y) {
	uint32_t row[EMU_W];
	int w = x1 - x0;
	memcpy(row, dst + x0, (size_t)w * sizeof *row);
	for (int x = x0; x < x1; ++x) {
		if ((mm_y || hp_y) && megaman_x(x, mm_y, hp_y)) continue;
		int fx = x - dx;
		if (fx < x0) fx += w;
		else if (fx >= x1) fx -= w;
		if (fx < x0) fx = x0;
		else if (fx >= x1) fx = x1 - 1;
		if ((mm_y || hp_y) && megaman_x(fx, mm_y, hp_y)) continue;
		uint32_t c = row[fx - x0];
		dst[x] = sprite_px(c) ? turned(c, G.look) : c;
	}
}

/* (a row of the box split by colour and sprite-turned in one pass) */
static void warp_row_split(uint32_t *dst, int x0, int x1, int d, bool mm_y, bool hp_y) {
	uint32_t row[EMU_W];
	int w = x1 - x0;
	memcpy(row, dst + x0, (size_t)w * sizeof *row);
	for (int x = x0; x < x1; ++x) {
		if ((mm_y || hp_y) && megaman_x(x, mm_y, hp_y)) continue;
		int i = x - x0;
		uint32_t l = row[i - d < 0 ? 0 : i - d], r = row[i + d >= w ? w - 1 : i + d], c = row[i];
		uint32_t s = (c & 0xFF00FF00u) | (l & 0xFFu) | (r & 0xFF0000u);
		dst[x] = sprite_px(s) ? turned(s, G.look) : s;
	}
}

static void warp_frame(uint32_t *px) {
	int x0 = G.sx - G.box_w < 0 ? 0 : G.sx - G.box_w, x1 = G.sx + G.box_w > EMU_W ? EMU_W : G.sx + G.box_w;
	int y0 = G.sy - G.box_up < 0 ? 0 : G.sy - G.box_up, y1 = G.sy + G.box_down, bottom = G.box ? BOX_TOP : EMU_H;
	if (y1 > bottom) y1 = bottom;
	if (x0 >= x1 || y0 >= y1) return;
	bool glitch = G.fx == FX_TEAR || G.fx == FX_SLIP, split = glitch && (G.tick & 1);
	if (!glitch && !G.jitter) {
		for (int y = y0; y < y1; ++y)
			warp_row_still(px + y * EMU_W, x0, x1, y >= G.my - 34 && y <= G.my + 4, y < HP_H);
		return;
	}
	for (int y = y0; y < y1; ++y) {
		uint32_t *dst = px + y * EMU_W;
		bool mm_y = y >= G.my - 34 && y <= G.my + 4, hp_y = y < HP_H;
		uint32_t h = hash(glitch ? G.fx_seed : G.jitter_seed, (uint32_t)y >> 2);
		if (split) warp_row_split(dst, x0, x1, 2 + (int)(h >> 12 & 1), mm_y, hp_y);
		else {
			int dx = glitch ? (int)(h >> 8 & 15) - 8 : h % 5 == 0 ? (int)(h >> 8 & 3) - 2 : 0;
			if (dx) warp_row_shift(dst, x0, x1, dx, mm_y, hp_y);
			else warp_row_still(dst, x0, x1, mm_y, hp_y);
		}
	}
}

/* The frame's glitches over the picture (`px`, the core's frame with
 * mGBA's layer byte on top): read-only, the update decided them */
void director_glitch_frame(uint32_t *px) {
	if (!G.shown) return;
	if (G.warp && G.sx > -G.box_w && G.sx < EMU_W + G.box_w && G.sy > -G.box_down && G.sy < EMU_H + G.box_up) warp_frame(px);
	if (!G.on || G.fx == FX_NONE) return;
	if (G.fx == FX_FLIP) {
		int in = G.fx_len - G.fx_left, edge = in < G.fx_left ? in : G.fx_left;
		if (edge < FLIP_EDGE) mosaic(px, 0, G.box ? BOX_TOP : EMU_H, 2 * (FLIP_EDGE - edge));
		return;
	}
	int y1 = G.box ? BOX_TOP : EMU_H;
	if (G.fx == FX_TEAR) tear(px, 0, y1);
	else if (G.fx == FX_SLIP) slip(px, 0, y1);
	else turn(px, 0, y1);
}

