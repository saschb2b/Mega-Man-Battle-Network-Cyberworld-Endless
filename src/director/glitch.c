/* The run's Glitch layer, the director's part (glitch.h; docs/game/glitch-layer.md).
 *
 * The stage is the share of the layer's Mystery Data taken (BN6's own
 * flags, which a CONTINUE restores): its data lie at the ends of its
 * detours. The other areas breaking through its floor (glitch_field.c)
 * also grow towards the copy. Neither the generator nor the game lends
 * the glitch random numbers. The draw reads only the update's picture. */
#include "glitch.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "bass_field.h"
#include "bn6.h"
#include "bn6_fields.h"
#include "debug.h"
#include "devtools.h"
#include "director.h"
#include "director_layer.h"
#include "director_state.h"
#include "emu.h"
#include "flags.h"
#include "gba_layers.h"
#include "gba_tiles.h"
#include "glitch_field.h"
#include "glitch_words.h"
#include "lean.h"
#include "net_shapes.h"
#include "npc_sprite.h"
#include "platform.h"
#include "talk.h"

#define CAM_X 120          /* where the camera's point shows */
#define CAM_Y 80
#define BOX_TOP 96         /* a chat box's rows, left whole */

/* The share of the layer's Mystery Data taken (in hundredths) each stage
 * begins at, the first data taken stage 1's */
static const int stage_at[GLITCH_STAGES] = { 0, 1, 30, 55, 80 };
/* Frames between glitches at each stage, from and to */
static const int gap_lo[GLITCH_STAGES] = { 300, 180, 100, 60, 30 }, gap_hi[GLITCH_STAGES] = { 600, 360, 220, 140, 80 };

enum { FX_NONE, FX_TEAR, FX_SLIP, FX_TURN, FX_FLIP };

#define LOOK_MOSAIC 12     /* the warp's new look under BN6's mosaic as it comes, clearing over the glitch */
#define LOOK_SET 2         /* frames its loop stays pointed at the new look's snippet */

static struct {
	bool on;            /* a Glitch layer */
	bool warp;          /* a layer holding its warp, or a Glitch layer its copy */
	int wx, wy, wz;     /* ... its world place */
	int stage, said;    /* its stage, and the stages said */
	int share;          /* the share of its Mystery Data taken, in hundredths */
	uint32_t rng;       /* its own numbers */
	int next;           /* D.frame of the next glitch */
	int fx, fx_left;    /* the glitch under way */
	int fx_len;         /* ... and its length */
	uint32_t fx_seed;
	GlitchField field;
	int mx, my;
	int look;           /* the warp's colours, turned one of three ways */
	int look_k;         /* its look now (D.objs.look_sprite: the warp's pad, the copy's form) */
	int look_set, blur, blur_len;   /* frames of its new look's snippet, and of its mosaic clearing */
	int box_w, box_up, box_down;    /* the box its glitches are drawn in, round its foot */
	int jitter;         /* frames left of a small jitter between its glitches */
	uint32_t jitter_seed;
	bool box, shown, bass;
	uint8_t mask[EMU_W * EMU_H];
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

/* The two tips of the circuit in net_glitch.c, from its mouth. */
static void arm_ends(void) {
	const NetHeart *a = &layer.heart;
	if (!a->radius) return;
	G.field.arms = true;
	int dx = dir_dx[a->dir], dy = dir_dy[a->dir];
	for (int i = 0; i < 2; ++i) {
		int k = a->radius + 1 + i, s = i ? a->radius : -a->radius, wx, wy;
		netmap_world(a->x + k * dx - s * dy, a->y + k * dy + s * dx, &wx, &wy);
		G.field.tip[i].x = wx + wy - (G.wx + G.wy);
		G.field.tip[i].y = (wy - wx) / 2 - (G.wy - G.wx) / 2;
	}
}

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
			G.wz = layer.level[(int)layer.obj[i].y][(int)layer.obj[i].x] ? layer.rise : 0;
			/* (a pad flat on the floor, a Navi standing) */
			bool pad = layer.obj[i].type == OBJ_EXIT;
			G.box_w = pad ? 36 : 18;
			G.box_up = pad ? 30 : 52;
			G.box_down = pad ? 22 : 10;
		}
	bass_field_begin(&G.wx, &G.wy, &G.wz);
	arm_ends();
	G.field.seed = run.layer_seed;
	G.next = roll(gap_lo[0], gap_hi[0]);
	G.look = 1;
	if (G.on) glitch_looks_make(&G.field, D.layer_tiles, dev.glitch_look, dev.glitch_looks);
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

/* The warp's next look: another current in the ring, under BN6's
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
	emu_write_data(w->look + 1, was, sizeof was);
	emu_write_data(w->look + 6, m, 2);
	if (G.on && emu_debug_on()) fprintf(stderr, "glitch: the copy's body now look %d, list %d sprite %#x\n", G.look_k, list, sprite);
	G.look_set = LOOK_SET;
	/* Leave the new form legible during a long floor flip. */
	if (G.on && frames > LOOK_MOSAIC) frames = LOOK_MOSAIC;
	G.blur = G.blur_len = frames + LOOK_SET;
}

/* Each frame: the warp's loop pointed at its new look's snippet, then at
 * its mosaic clearing, then back at itself. Written as data: a frame of the
 * mosaic each, gpSP would start its translations over in every one. */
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
		emu_write_data(w->blur + 1, m, 2);
		target = w->blur;
	}
	const uint8_t to[4] = { (uint8_t)target, (uint8_t)(target >> 8), (uint8_t)(target >> 16), (uint8_t)(target >> 24) };
	if (emu_read32(w->jump_at) != target) emu_write_data(w->jump_at, to, sizeof to);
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

/* Only compatible tile formats can take over the map in VRAM. */
static bool can_flip(void) { return G.field.n && !G.field.looks[0].overlay_only; }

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
	int near = heart_near(), s = shown_stage(near), kinds = s >= 2 ? 3 + can_flip() : s >= 1 ? 2 : 1;
	G.fx = FX_TEAR + roll(0, kinds - 1);
	G.fx_left = G.fx == FX_FLIP ? roll(10 + 20 * (s - 2), 30 + 50 * (s - 2)) : roll(2, 4 + 2 * s);
	G.fx_len = G.fx_left;
	G.fx_seed = next_rng();
	if (G.fx == FX_FLIP) { glitch_look_flip(roll(0, G.field.n - 1)); ++G.flips; }
	/* (the music drags while the floor is another area's, stalled at its
	 * edge from stage 3: Its sound) */
	G.stall = G.fx == FX_FLIP && s >= 3 ? roll(4, 4 + 4 * (s - 2)) : 0;
	G.drag = roll(0x90, 0xD0);
	warp_look_next(G.fx_left);
	/* (the warp's: every three to seven seconds) */
	G.next = D.frame + G.fx_left + (G.on ? roll(gap_lo[s], gap_hi[s]) * (2 * HEART_REACH - near) / (2 * HEART_REACH) : roll(180, 420));
}

/* BG1's actual scroll at the picture's centre, unwrapped towards MegaMan.
 * Use the same coordinates for the cuts, their contents and the copy. */
static int scroll(unsigned value, int near) {
	return near + (int)((value - (unsigned)near + 128u) & 255u) - 128;
}

/* The blended floor can have exactly the same top byte as a sprite.
 * Take the mask from the core while its video memory is still ours to
 * read, before the next emulated frame begins. */
static void see_field(void) {
	uint8_t io[0x20], oam[0x400];
	const uint8_t *vram = emu_memory(0x06000000u, 0x18000);
	if (!vram) return;
	emu_read_bytes(0x04000000u, io, sizeof io);
	GbaBg bg = gba_bg(io, 1);
	int px = bn6_player_x(), py = bn6_player_y(), pz = bn6_player_z();
	GlitchField *f = &G.field;
	f->x = scroll(bg.hofs, px + py) - CAM_X;
	f->y = scroll(bg.vofs, (py - px) / 2 - pz) - CAM_Y;
	f->sx = G.wx + G.wy - f->x;
	f->sy = (G.wy - G.wx) / 2 - G.wz - f->y;
	if (!G.on && !G.bass && (f->sx <= -G.box_w || f->sx >= EMU_W + G.box_w || f->sy <= -G.box_down || f->sy >= EMU_H + G.box_up)) return;
	emu_read_bytes(0x07000000u, oam, sizeof oam);
	gba_field_mask(&(GbaVideo){ vram, oam, io, NULL }, G.mask);
	G.shown = true;
	if (G.bass) return;
	G.mx = px + py - f->x;
	G.my = (py - px) / 2 - pz - f->y;
	f->strength = 8 + G.stage * 7 + 64 * heart_near() / HEART_REACH;
	f->shown = glitch_look_shown();
	f->slip = G.fx == FX_SLIP ? (G.fx_seed & 1 ? 8 : -8) : 0;
	f->turn = G.fx == FX_TURN;
	int in = G.fx_len - G.fx_left, edge = in < G.fx_left ? in : G.fx_left;
	f->surge = G.fx == FX_NONE ? 0 : G.fx == FX_FLIP ? (edge < 6 ? 6 - edge : 0) : 2 + G.stage;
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

void glitch_update(void) {
	G.shown = false;
	bool map = on_map();
	G.bass = bass_field_update(map);
	if (G.bass) {
		++G.field.tick;
		if (P.skip_present && !P.blend) return;
		G.box = emu_read8(BN6_CHATBOX) != 0;
		see_field();
		return;
	}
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
	if (dev.glitch_hold && G.on && can_flip()) {
		if (glitch_look_shown() != 0) glitch_look_flip(0);
		G.fx = FX_NONE;
		return;
	}
	schedule();
	glitch_music(G.fx != FX_FLIP || glitch_look_shown() < 0 ? 0x100 : G.fx_len - G.fx_left < G.stall ? 0 : G.drag);
	warp_jitter();
	if (!(++G.field.tick & 127)) glitch_note(heart_near(), HEART_REACH);
	/* A catch-up frame on the PSP still runs the game and the schedule.
	 * Only a picture that will be shown or blended needs its mask. */
	if (LEAN_SPARSE_GLITCH && P.skip_present && !P.blend) return;
	G.box = emu_read8(BN6_CHATBOX) != 0;
	see_field();
}

void glitch_battle(int *depth, bool *mixed) {
	if (!G.on || G.settled) return;
	if (G.stage >= 2) *mixed = true;
	if (G.stage >= 3) *depth += 3;
}

void glitch_describe(FILE *f) {
	bass_field_describe(f);
	static const char *const fx[] = { "none", "tear", "slip", "turn", "flip" };
	fprintf(f, "glitchwarp %s\n", G.warp && !G.on ? "here" : "none");
	if (G.warp && !G.on) fprintf(f, "glitchpad %d\n", D.objs.glitch_warp.jump_at ? G.look_k : -1);
	if (!G.on) return;
	int depth = run.depth, look = glitch_look_shown();
	bool mixed = false;
	glitch_battle(&depth, &mixed);
	fprintf(f, "glitchstage %d\nglitchshare %d\nglitchsaid %d\nglitchlooks %d\nglitchflips %d\nglitchfx %s\n", G.stage, G.share, G.said, G.field.n, G.flips, fx[G.fx]);
	fprintf(f, "glitchsignal %d\n", G.shown ? G.field.strength : 0);
	if (look < 0) fprintf(f, "glitchlook own\n");
	else fprintf(f, "glitchlook %d\n", look);
	fprintf(f, "glitchbattles %s\nglitched %s\n", depth != run.depth ? "deeper" : mixed ? "mixed" : "own", G.settled ? "settled" : "on");
	if (G.warp)
		fprintf(f, "copy %s\n", flag_get(LAYER_COPY_TAKEN_FLAG) ? "taken" : flag_get(LAYER_COPY_WON_FLAG) ? "deleted"
			: glitch_copy_fighting() ? "fighting" : "waiting");
}

void glitch_settle(void) {
	G.settled = true;
	G.shown = false;
	G.fx = FX_NONE;
}

/* ---- the frame ---- */

static uint32_t hash(uint32_t a, uint32_t b) {
	uint32_t h = (a ^ 0x85EBCA6Bu) * 0xC2B2AE35u ^ b * 0x27D4EB2Fu;
	return h ^ h >> 15;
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

static inline PictureInk turned(PictureInk k, int way) {
	uint32_t p = picture_colour(k), r = p & 0xFF, g = p >> 8 & 0xFF, b = p >> 16 & 0xFF, a = p & 0xFF000000u;
	if (way == 1) return picture_ink(a | g | b << 8 | r << 16);
	if (way == 2) return picture_ink(a | b | r << 8 | g << 16);
	return picture_ink(a | (255 - r) | (255 - g) << 8 | (255 - b) << 16);
}

/* (a steady row of the box: in-place sprite recolour, no scanline copy) */
static void warp_row_still(PictureInk *dst, const uint8_t *mask, int x0, int x1, bool mm_y, bool hp_y) {
	for (int x = x0; x < x1; ++x) {
		if (!mask[x] || megaman_x(x, mm_y, hp_y)) continue;
		if (mask[x] == GBA_LAYER_OBJ) dst[x] = turned(dst[x], G.look);
	}
}

/* (a row of the box shifted `dx` round within [x0, x1), its sprite's
 * colours turned, MegaMan's box left) */
static void warp_row_shift(PictureInk *dst, const uint8_t *mask, int x0, int x1, int dx, bool mm_y, bool hp_y) {
	PictureInk row[EMU_W];
	int w = x1 - x0;
	memcpy(row, dst + x0, (size_t)w * sizeof *row);
	for (int x = x0; x < x1; ++x) {
		if (!mask[x] || megaman_x(x, mm_y, hp_y)) continue;
		int fx = x - dx;
		if (fx < x0) fx += w;
		else if (fx >= x1) fx -= w;
		if (fx < x0) fx = x0;
		else if (fx >= x1) fx = x1 - 1;
		if (!mask[fx] || megaman_x(fx, mm_y, hp_y)) continue;
		PictureInk c = row[fx - x0];
		dst[x] = mask[fx] == GBA_LAYER_OBJ ? turned(c, G.look) : c;
	}
}

/* (a row of the box split by colour and sprite-turned in one pass) */
static void warp_row_split(PictureInk *dst, const uint8_t *mask, int x0, int x1, int d, bool mm_y, bool hp_y) {
	PictureInk row[EMU_W];
	int w = x1 - x0;
	memcpy(row, dst + x0, (size_t)w * sizeof *row);
	for (int x = x0; x < x1; ++x) {
		if (!mask[x] || megaman_x(x, mm_y, hp_y)) continue;
		int i = x - x0;
		uint32_t l = picture_colour(row[i - d < 0 ? 0 : i - d]), r = picture_colour(row[i + d >= w ? w - 1 : i + d]), c = picture_colour(row[i]);
		PictureInk s = picture_ink((c & 0xFF00FF00u) | (l & 0xFFu) | (r & 0xFF0000u));
		dst[x] = mask[x] == GBA_LAYER_OBJ ? turned(s, G.look) : s;
	}
}

static void warp_frame(void) {
	int x0 = G.field.sx - G.box_w < 0 ? 0 : G.field.sx - G.box_w, x1 = G.field.sx + G.box_w > EMU_W ? EMU_W : G.field.sx + G.box_w;
	int y0 = G.field.sy - G.box_up < 0 ? 0 : G.field.sy - G.box_up, y1 = G.field.sy + G.box_down, bottom = G.box ? BOX_TOP : EMU_H;
	if (y1 > bottom) y1 = bottom;
	if (x0 >= x1 || y0 >= y1) return;
	PictureInk *px = emu_picture_inks();
	bool glitch = G.fx == FX_TEAR || G.fx == FX_SLIP, split = glitch && (G.field.tick & 1);
	if (!glitch && !G.jitter) {
		for (int y = y0; y < y1; ++y)
			warp_row_still(px + y * EMU_W, G.mask + y * EMU_W, x0, x1, y >= G.my - 34 && y <= G.my + 4, y < HP_H);
		return;
	}
	for (int y = y0; y < y1; ++y) {
		PictureInk *dst = px + y * EMU_W;
		bool mm_y = y >= G.my - 34 && y <= G.my + 4, hp_y = y < HP_H;
		uint32_t h = hash(glitch ? G.fx_seed : G.jitter_seed, (uint32_t)y >> 2);
		if (split) warp_row_split(dst, G.mask + y * EMU_W, x0, x1, 2 + (int)(h >> 12 & 1), mm_y, hp_y);
		else {
			int dx = glitch ? (int)(h >> 8 & 15) - 8 : h % 5 == 0 ? (int)(h >> 8 & 3) - 2 : 0;
			if (dx) warp_row_shift(dst, G.mask + y * EMU_W, x0, x1, dx, mm_y, hp_y);
			else warp_row_still(dst, G.mask + y * EMU_W, x0, x1, mm_y, hp_y);
		}
	}
}

/* Only the ground under Bass is part of the title shot. */
static bool field_visible(void) {
	if (!G.shown) return false;
	int cover = director_cover();
	if (G.bass) return !D.town && cover != COVER_AWAY;
	return cover == COVER_NONE || cover == COVER_CHAT;
}

void director_glitch_frame(void) {
	if (!field_visible() || !(G.bass || G.on || G.warp)) return;
	int rows = G.box && !G.bass ? BOX_TOP : EMU_H;
	if (LEAN_SPARSE_GLITCH && G.on && !G.bass)
		glitch_sparse_draw(&G.field, &(GlitchPicture){ 0, 0, EMU_W, rows, EMU_W, emu_picture_inks(), G.mask });
	else if (G.on || G.bass) {
		GbaWindow w = { 0, 0, EMU_W, rows, EMU_W, emu_picture_pixels(), NULL };
		if (G.bass) bass_field_draw(&G.field, &w, G.mask, NULL);
		else if (!LEAN_SPARSE_GLITCH) glitch_field_draw(&G.field, &w, G.mask, NULL);
	}
	if (G.warp) warp_frame();
}

void glitch_world(const GbaWindow *win, const uint32_t *lut) {
	if (!field_visible()) return;
	if (G.bass) bass_field_draw(&G.field, win, NULL, lut);
	if (G.on) glitch_field_draw(&G.field, win, NULL, lut);
}
