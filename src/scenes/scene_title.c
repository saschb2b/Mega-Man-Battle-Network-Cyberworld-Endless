/* The title screen. The logo is the original's (docs/rom/), taken
 * from its 256-colour picture without the 6, the CYBEAST GREGAR plate and
 * the Cybeast; in the 6's place the engine draws an infinity mark in the
 * 6's colours, and under BATTLE NETWORK the subtitle CYBERWORLD ENDLESS in
 * the plate's. Behind it the battle backgrounds of the areas a run passes
 * through take turns, scrolling and animated as in battle. PRESS START,
 * NEW GAME / CONTINUE, the cursor and the copyright line are the game's,
 * RUNS and OPTIONS set from the same lettering (title_menu.h). RUNS
 * opens the PET's list (title_runs.h). */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "audio.h"
#include "options.h"
#include "backdrop.h"
#include "title_runs.h"
#include "game.h"
#include "gfx.h"
#include "platform.h"
#include "rom.h"
#include "meta.h"
#include "save.h"
#include "saves.h"
#include "saves_cloud.h"
#include "second.h"
#include "title_menu.h"
#include "navi_log.h"
#include "title_setup.h"
#include "text.h"
#include "title_summary.h"
#include "title_version.h"

#include "weekly.h"

#define T (R.layout->title)
#define LIFT_START 8     /* the prompt lights up first */
#define MENU_AFTER (LIFT_START + TITLE_LIFT_FRAMES)
#define LIFT_PX 14       /* room for the notice above the name */
#define LEAVE_WHITE 24   /* jacking in: the net rushes by into white... */
#define LEAVE_FRAMES 40  /* ...which fades to black */
#define SHOW_FRAMES 600  /* each backdrop's turn */
#define SWAP_FRAMES 12   /* mosaic out and in between them */
#define LOGO_UP 6        /* the logo's resting lift on PRESS START */
#define LOGO_BOTTOM 95   /* below: the CYBEAST GREGAR plate */
#define LOGO_END 0x50    /* banks 0-4 draw the logo, 5-6 the blue, 7-13 the Cybeast */

/* The areas of a run, in the order of their acts (the BIOME_* numbers):
 * Central, Seaside, Sky, Green, Graveyard, Undernet, Secret Area, Nest. */
static const uint8_t cycle[] = { 0x09, 0x0B, 0x04, 0x0D, 0x14, 0x0F, 0x13, 0x15 };
#define NCYCLE (int)(sizeof cycle / sizeof *cycle)

bool title_summary;
bool title_setup;
bool title_menu;
bool title_runs;
bool title_unloaded;
uint32_t title_seed;
char title_cause[48];
char title_cause_short[40];
char title_learned[24];
bool title_new_best;
bool title_won;
TitleEnd title_end;

static struct {
	int t, pressed, menu, leaving, cursor, choice;
	TitleRuns list;
	int slot;             /* personal destination, -1 for a weekly CONTINUE */
	int dive;             /* an unfinished dive's layer, CONTINUE's before the normal run's (issue #759); 0 none */
	bool summary;         /* the finished run's summary (title_summary.c), its area's picture after it */
	int next;             /* the cycle's next backdrop */
	int shown_at;         /* frame the backdrop came in */
	bool first;           /* the first backdrop fades in instead */
	int jack_v, jack_y;   /* jacking in: the backdrop's speed and offset, 1/16 pixel */
	int lift;             /* the backdrop's own darkening: a bright one more (the Sky's pale clouds took the logo's white) */
	uint16_t new_marks;   /* marks the run just over earned: they blink in after its summary */
	bool unloaded;        /* back from a CONTINUE whose checkpoint did not load: the note says so */
	SDL_Texture *tex;
} S;

/* the "BN5 found" note (found_words): from the title's frame FOUND_AT, on
 * its first entry only, so a run's end does not say it again */
#define FOUND_AT 30
#define FOUND_LEN 150
/* ... and the last update's word (title_version_note), after it where both are said */
#define UPDATED_LEN 180
/* ... and that CONTINUE's checkpoint did not load (issue #1000) */
#define UNLOADED_LEN 420
static int entries;

static Backdrop bd;
static uint8_t logo[160][256];   /* palette indices of the logo, 0 none */
static uint32_t logo_col[256];
static bool logo_ready;

/* ------------------------------------------------------------------ */
/* The logo */

/* Keep just the emblem above the name (four stray background pixels
 * shared its colours), then follow the italic N and BATTLE NETWORK's K. */
static int six_left(int y) {
	if (y < 47) return 80;
	if (y < 54) return 177 - (y - 44) / 2;
	if (y < 82) return 171 - (y - 54) / 3;
	return 175;
}

/* the dark rim the 6 has around its outline */
static bool rim(uint8_t v) { return v == 0x01 || v == 0x02 || (v >= 0x16 && v <= 0x1C); }

#define OUTLINE 0x13   /* black */

/* Puts a mask (1 fill, 2 outline) into the logo at (x0, y0): its fill in
 * graded rows (or a light top edge with `bevel`), a black outline and rings. */
static void stamp(const uint8_t *m, int w, int h, int x0, int y0, const uint8_t *fill, int nfill,
                  uint8_t bevel, const uint8_t *ring, int nring) {
#define AT(r, c) ((r) >= 0 && (r) < h && (c) >= 0 && (c) < w ? m[(r) * w + (c)] : 0)
	int reach = nring + 1;
	for (int r = -reach; r < h + reach; ++r)
		for (int c = -reach; c < w + reach; ++c) {
			int X = x0 + c, Y = y0 + r;
			if (X < 0 || X >= 256 || Y < 0 || Y >= 160) continue;
			uint8_t v = AT(r, c);
			if (v == 2) { logo[Y][X] = OUTLINE; continue; }
			if (v == 1) {
				logo[Y][X] = bevel && !AT(r - 1, c) ? bevel : fill[r * nfill / h];
				continue;
			}
			int d = reach + 1;
			for (int dr = -reach; dr <= reach; ++dr)
				for (int dc = -reach; dc <= reach; ++dc) {
					int k = abs(dr) > abs(dc) ? abs(dr) : abs(dc);
					if (k < d && AT(r + dr, c + dc)) d = k;
				}
			if (d == 1) logo[Y][X] = OUTLINE;
			else if (d - 2 < nring) logo[Y][X] = ring[d - 2];
		}
#undef AT
}

/* CYBERWORLD ENDLESS in bold capitals, leaning like the logo. */
static const struct { char ch; const char *rows[9]; } glyphs[] = {
	{ 'C', { ".#####.", "##...##", "##.....", "##.....", "##.....", "##.....", "##.....", "##...##", ".#####." } },
	{ 'Y', { "##...##", "##...##", "##...##", ".##.##.", "..###..", "..###..", "..###..", "..###..", "..###.." } },
	{ 'B', { "######.", "##...##", "##...##", "##...##", "######.", "##...##", "##...##", "##...##", "######." } },
	{ 'E', { "#######", "##.....", "##.....", "##.....", "######.", "##.....", "##.....", "##.....", "#######" } },
	{ 'R', { "######.", "##...##", "##...##", "##...##", "######.", "##.##..", "##..##.", "##...##", "##...##" } },
	{ 'W', { "##...##", "##...##", "##...##", "##.#.##", "##.#.##", "##.#.##", "##.#.##", "#######", ".##.##." } },
	{ 'O', { ".#####.", "##...##", "##...##", "##...##", "##...##", "##...##", "##...##", "##...##", ".#####." } },
	{ 'L', { "##.....", "##.....", "##.....", "##.....", "##.....", "##.....", "##.....", "##.....", "#######" } },
	{ 'D', { "######.", "##...##", "##...##", "##...##", "##...##", "##...##", "##...##", "##...##", "######." } },
	{ 'N', { "##...##", "###..##", "####.##", "##.####", "##..###", "##...##", "##...##", "##...##", "##...##" } },
	{ 'S', { ".######", "##.....", "##.....", "##.....", ".#####.", ".....##", ".....##", ".....##", "######." } },
};
#define GLYPH_H 9
#define GLYPH_ADV 8
#define SPACE_ADV 5
#define LEAN 3          /* rows per pixel of slant */

static void build_subtitle(void) {
	const char *s = "CYBERWORLD ENDLESS";
	int w = (GLYPH_H - 1) / LEAN - 1;   /* the slant, less the last letter's gap */
	for (const char *p = s; *p; ++p) w += *p == ' ' ? SPACE_ADV : GLYPH_ADV;
	uint8_t *m = calloc((size_t)w * GLYPH_H, 1);
	if (!m) return;
	int x = 0;
	for (const char *p = s; *p; ++p) {
		if (*p == ' ') { x += SPACE_ADV; continue; }
		for (size_t g = 0; g < sizeof glyphs / sizeof *glyphs; ++g) {
			if (glyphs[g].ch != *p) continue;
			for (int r = 0; r < GLYPH_H; ++r)
				for (int k = 0; glyphs[g].rows[r][k]; ++k)
					if (glyphs[g].rows[r][k] == '#') m[r * w + x + k + (GLYPH_H - 1 - r) / LEAN] = 1;
		}
		x += GLYPH_ADV;
	}
	/* the plate's colours: green, white in the middle, green (its rows'
	 * palette indices), a black outline, a dark and a grey rim */
	static const uint8_t fill[] = { 0x24, 0x35, 0x24, 0x2C, 0x2D, 0x2D, 0x2C, 0x24, 0x35 };
	static const uint8_t ring[] = { 0x18, 0x27 };
	stamp(m, w, GLYPH_H, (CORE_W - w) / 2, 98, fill, (int)sizeof fill, 0, ring, 2);
	free(m);
}

/* Position around the two loops for a glint to follow. Use the same
 * nearest point as the stroke, so the light passes under at the crossing. */
enum { LOOP_W = 96, LOOP_H = 52, LOOP_X = 201 - LOOP_W / 2, LOOP_Y = 62 - LOOP_H / 2, LOOP_STEPS = 160 };
enum { GLINT_START = 44, GLINT_TRAIL = 20 };
static uint8_t arc[LOOP_H][LOOP_W];   /* 0 outside the gold, 1 at the left turn */

/* The infinity mark: a lemniscate of Bernoulli drawn as a thick stroke,
 * slanted like the logo, the stroke from the upper right to the lower left
 * crossing over the other one; the size of MEGAMAN's letters beside it (at
 * the 6's size it stood over them and outweighed the name). */
static void build_infinity(void) {
	enum { W = LOOP_W, H = LOOP_H, N = 360 };
	const float A = 23.8f, B = 40.8f, RAD = 3.6f, SLANT = 0.42f;
	const float rad2 = RAD * RAD, near2 = (RAD + 1.2f) * (RAD + 1.2f);
	static float seg[2][N + 1][2];
	for (int s = 0; s < 2; ++s)
		for (int i = 0; i <= N; ++i) {
			float t = (float)M_PI * (s + (float)i / N), sn = sinf(t), cs = cosf(t), k = 1.0f + sn * sn;
			seg[s][i][0] = A * cs / k;
			seg[s][i][1] = B * sn * cs / k;
		}
	static uint8_t m[H][W];
	memset(m, 0, sizeof m);
	for (int r = 0; r < H; ++r) {
		float py = (float)(r - H / 2);
		for (int c = 0; c < W; ++c) {
			float px = (float)(c - W / 2) + py * SLANT;
			if (fabsf(px) > A + RAD + 2.0f) continue;
			float d[2] = { near2 + 1.0f, rad2 + 1.0f };
			int nearest[2] = { 0 };
			for (int s = 0; s < 2; ++s)
				for (int i = 0; i <= N; ++i) {
					float dx = px - seg[s][i][0], dx2 = dx * dx;
					if (dx2 >= d[s]) continue;
					float dy = py - seg[s][i][1], q = dx2 + dy * dy;
					if (q < d[s]) { d[s] = q; nearest[s] = i; }
				}
			if (d[0] <= rad2) m[r][c] = 1;
			else if (d[1] <= rad2) m[r][c] = d[0] <= near2 && fabsf(px) < 2 * RAD + 2 ? 2 : 1;
			if (m[r][c] == 1) {
				int i = d[0] <= rad2 ? N + nearest[0] : nearest[1];
				arc[r][c] = (uint8_t)(1 + i * LOOP_STEPS / (2 * N));
			}
		}
	}
	/* rows of the 6's colours from top to bottom (palette indices) */
	static const uint8_t fill[] = { 0x3E, 0x3E, 0x3D, 0x3D, 0x3D, 0x3C, 0x41, 0x42, 0x45, 0x45,
	                                0x44, 0x44, 0x39, 0x33, 0x31, 0x30, 0x30, 0x2F, 0x2F, 0x2E };
	static const uint8_t ring[] = { 0x18, 0x02 };
	int top = H, bottom = 0;
	for (int r = 0; r < H; ++r)
		for (int c = 0; c < W; ++c)
			if (m[r][c]) { if (r < top) top = r; bottom = r; }
	if (top > bottom) return;
	stamp(&m[top][0], W, bottom - top + 1, LOOP_X, LOOP_Y + top, fill, (int)sizeof fill,
	      0x46, ring, 2);
}

static bool build_logo(void) {
	size_t n = 0;
	uint8_t *tiles = lz77_decompress(R.data + T.bg_tiles, ROM_SIZE - T.bg_tiles, &n);
	if (!tiles) return false;
	memset(logo, 0, sizeof logo);
	for (int ty = 0; ty < 20; ++ty)
		for (int tx = 0; tx < 32; ++tx) {
			uint16_t e = rom_u16(T.bg_map + (uint32_t)(ty * 32 + tx) * 2);
			size_t at = 4 + (size_t)(e & 0x3FF) * 64;
			if (at + 64 > n) continue;
			for (int y = 0; y < 8; ++y)
				for (int x = 0; x < 8; ++x) {
					int X = tx * 8 + ((e & 0x400) ? 7 - x : x), Y = ty * 8 + ((e & 0x800) ? 7 - y : y);
					uint8_t v = tiles[at + y * 8 + x];
					if (v < LOGO_END && Y <= LOGO_BOTTOM && X < six_left(Y)) logo[Y][X] = v;
				}
		}
	free(tiles);
	/* the 6's rim where it leant against the N */
	for (int y = 44; y < 82; ++y)
		for (int x = six_left(y) - 1; x > 0 && rim(logo[y][x]); --x) logo[y][x] = 0;
	build_subtitle();
	build_infinity();
	for (int i = 0; i < 256; ++i) logo_col[i] = bgr555(i < 0xE0 ? rom_u16(T.bg_pal + (uint32_t)i * 2) : 0);
	return true;
}

/* ------------------------------------------------------------------ */

/* How bright a backdrop is undimmed: the mean of its channels, 0-31. */
static int brightness(void) {
	static uint32_t px[240 * 160];
	backdrop_draw(&bd, 0, 0, 0, NULL, 1, px);
	long sum = 0;
	for (int i = 0; i < 240 * 160; ++i) sum += ((px[i] >> 16 & 255) + (px[i] >> 8 & 255) + (px[i] & 255)) / 3;
	return (int)(sum / (240 * 160) * 31 / 255);
}

static void show(int id) {
	backdrop_load(&bd, id);
	S.shown_at = S.t;
	int b = brightness();
	S.lift = b > 10 ? b - 10 : 0;
}

static void show_next(void) {
	show(cycle[S.next]);
	S.next = (S.next + 1) % NCYCLE;
}

/* Starts the cycle at an area: its own place in it, or its backdrop first. */
static void show_area(int b) {
	if (b >= 0 && b < NCYCLE) { S.next = b; show_next(); }
	else { show(biome_backdrop(b, 0)); S.next = 0; }
}

static void enter(void) {
	SDL_Texture *tex = S.tex;
	memset(&S, 0, sizeof S);
	S.tex = tex;
	++entries;
	if (!logo_ready) logo_ready = build_logo();
	bool failed_personal = title_unloaded && !save_slot_weekly();
	weekly_leave();
	title_runs_read(&S.list);
	S.slot = S.list.free_slot;
	if (failed_personal) S.list.slots[profile.personal].readable = false;
	S.dive = weekly_unfinished();
	S.cursor = S.list.count || S.dive ? TITLE_CONTINUE_ROW : TITLE_NEW_ROW; /* CONTINUE when there is one */
	S.summary = title_summary;
	title_summary = false;
	S.first = true;
	title_setup_reset();
	/* (the second screen: the PET at rest, issue #79) */
	platform_second_screen(second_title_draw, second_title_changed);
	platform_second_screen_soon();
	if (S.summary) {
		title_summary_open();
		show_area(run.biome);
	}
	else if (S.list.slots[S.list.latest].readable) show_area(S.list.slots[S.list.latest].run.biome);
	else show_next();
	/* (a won run's summary to BN6's staff roll theme, the title's after:
	 * the Nest's fall went from the exit pad to the title's own tune; a
	 * lost run's to BN6's Sorrow, its sad scenes' theme) */
	audio_music(!S.summary ? MUS_TITLE : title_won ? MUS_CREDITS : MUS_SORROW);
	if (title_setup) {
		title_setup = false;
		S.pressed = S.menu = 1;
		if (S.slot >= 0) title_setup_open(S.list.count != 0);
		else title_runs_open(&S.list, RUNS_FULL);
	}
	/* (back from SAVES: the menu it was opened from; back from a CONTINUE
	 * that did not load, the menu, its note over it) */
	S.unloaded = title_unloaded;
	if (title_menu || title_runs || title_unloaded) S.pressed = S.menu = 1;
	title_menu = title_unloaded = false;
	/* (the anonymous statistics' question, once: the first start where the
	 * build can send, after the start's screens, issue #104) */
	if (entries == 1) options_first_start();
}

static void jack_in(void);

/* SELECT, on the title and its menu: Options, as the menu's OPTIONS
 * (a quiet shortcut the hint no longer names: the row is what shows);
 * with L held, the developer's sprite gallery, which SELECT alone opened
 * before. R: the ROMs' screen, the launcher, to add BN5 after the first
 * start (issue #97), where the build has one. L alone: SAVES (saves.h),
 * kept off the menu's ROM-drawn rows. True when it took the press. */
static bool select_pressed(void) {
	if (btn_pressed(BTN_R) && launcher_open()) {
		audio_sfx(SFX_SELECT);
		return true;
	}
	if (saves_key()) return true;
	if (!btn_pressed(BTN_SELECT)) return false;
	if (!btn_held(BTN_L)) {
		options_open();
		audio_sfx(SFX_SELECT);
		return true;
	}
	scene_set(&scene_gallery);
	return true;
}

/* The menu's keys but NEW GAME's and CONTINUE's: SELECT's and L's and R's
 * (select_pressed), the cursor's, and OPTIONS chosen, the last row
 * (options.h). True where they took the frame, NEW GAME and CONTINUE
 * left to `ok`. */
static bool menu_input(bool ok) {
	if (select_pressed()) return true;
	if (btn_pressed(BTN_B)) {
		S.pressed = S.menu = 0;
		S.cursor = S.list.count || S.dive ? TITLE_CONTINUE_ROW : TITLE_NEW_ROW;
		audio_sfx(SFX_CANCEL);
		return true;
	}
	int rows = title_menu_rows(S.list.count || S.dive);
	if (btn_repeat(BTN_UP) || btn_repeat(BTN_DOWN)) {
		S.cursor = (S.cursor + (btn_repeat(BTN_UP) ? rows - 1 : 1)) % rows;
		audio_sfx(SFX_CURSOR);
	}
	if (!ok) return true;
	if (S.cursor == rows - 2) { navi_log_open(FACE_MEGAMAN); return true; }
	if (S.cursor != rows - 1) return false;
	options_open();
	audio_sfx(SFX_SELECT);
	return true;
}

/* True where a non-modifier, non-system physical key was pressed this frame */
static bool any_key_pressed(void) {
	int keys[8], n = platform_keys_pressed(keys, 8);
	for (int i = 0; i < n; ++i) {
		int k = keys[i];
		if (k == SDL_SCANCODE_ESCAPE || k == SDL_SCANCODE_AC_BACK || k == SDL_SCANCODE_F11) continue;
		if (k >= SDL_SCANCODE_LCTRL && k <= SDL_SCANCODE_RGUI) continue;
		return true;
	}
	return false;
}

/* PRESS START / PRESS ANY KEY: shortcuts first (L/R/SELECT), then any
 * button or key after a brief beat */
static void press_start(void) {
	if (select_pressed()) return;
	if (S.t <= 20) return;
	if (btn_held(BTN_L)) return;
	bool btn = (P.pressed & ~(BTN_L | BTN_R | BTN_SELECT)) != 0;
	if (btn || any_key_pressed()) {
		S.pressed = S.t;
		audio_sfx(SFX_SELECT);
	}
}

/* (a first run starts as the net comes: nothing to choose yet. A run
 * given up for a NEW GAME counts as none, but what it opened is there: a
 * first run deleted ElecMan, and the setup with his Cross never came) */
static bool setup_wanted(void) { return S.list.count || profile.runs > 0 || meta_setup_has_choice(); }

/* ---- the title's marks (docs/game/meta/): BN6's own sprites, where its title
 * draws them, loaded with the copyright line (tiles from OBJ tile 0x180,
 * palettes from OBJ bank 5: docs/rom/) ---- */

static const struct { int bit, x, y, tile, w, h, bank; } mark_parts[] = {
	{ MARK_WIN, 4, 2, 0x280, 4, 2, 9 }, { MARK_WIN, 4, 18, 0x288, 2, 1, 9 },
	{ MARK_STD, 44, 4, 0x220, 4, 2, 8 }, { MARK_MEGA, 84, 4, 0x230, 4, 2, 8 }, { MARK_GIGA, 124, 4, 0x240, 4, 2, 8 },
	{ MARK_PA, 164, 4, 0x250, 4, 2, 8 }, { MARK_THREAT, 204, 4, 0x260, 4, 2, 8 },
	{ MARK_SECRET, 142, 20, 0x210, 4, 2, 7 }, { MARK_SECRET, 142, 36, 0x218, 2, 1, 7 },
	{ MARK_NEST, 64, 20, 0x200, 4, 2, 7 }, { MARK_NEST, 64, 36, 0x208, 2, 1, 7 },
};

#define MARK_ARRIVE 96   /* frames a new mark blinks, 4 on and 4 off */

/* Smooth ease-out lift (0..LIFT_PX) as the title opens into its menu */
static int logo_lift_px(void) {
	if (S.menu) return LIFT_PX;
	if (!S.pressed) return 0;
	int u = S.t - S.pressed - LIFT_START;
	int span = MENU_AFTER - LIFT_START;
	if (u <= 0) return 0;
	if (u >= span) return LIFT_PX;
	return (LIFT_PX * u * (2 * span - u) + span * span / 2) / (span * span);
}

static void marks_draw(int x0, int y0, int notice) {
	/* Slide the marks clear as the menu opens or a notice fades in. */
	int rise = logo_lift_px() * 48 / LIFT_PX;
	if (notice * 48 / 255 > rise) rise = notice * 48 / 255;
	if (rise >= 48) return;
	uint32_t copy = gfx_lz_ref(T.copy_tiles) + 4;
	for (unsigned i = 0; i < sizeof mark_parts / sizeof *mark_parts; ++i) {
		if (!(profile.marks & mark_parts[i].bit)) continue;
		if ((S.new_marks & mark_parts[i].bit) && S.t < MARK_ARRIVE && (S.t / 4) % 2) continue;
		int y = mark_parts[i].y - rise;
		if (y + mark_parts[i].h * 8 <= 0) continue;
		rom_tiles(copy + (uint32_t)(mark_parts[i].tile - 0x180) * 32, T.copy_pal + (uint32_t)(mark_parts[i].bank - 5) * 32,
			x0 + mark_parts[i].x, y0 + y, mark_parts[i].w, mark_parts[i].h, 0);
	}
}

static void summary_update(void) {
	if (!title_summary_update()) return;
	S.summary = false;
	audio_music(MUS_TITLE);
	S.t = S.shown_at = 0;
	S.new_marks = meta_marks_new();
	if (S.new_marks) audio_sfx(SFX_REVEAL);
}

/* Jacking in: MegaMan's fall into the net, then the run (CONTINUE's, or a
 * new one as the setup has it) */
static void leave_step(void) {
	++S.leaving;
	if (S.jack_v < 96) S.jack_v += 4;
	S.jack_y += S.jack_v;
	if (S.leaving <= LEAVE_FRAMES) return;
	/* (an unfinished dive first, straight back in at its checkpoint, its link taken up as it starts: the owner's call
	 * of 22 November 2026, issue #759; the normal run's CONTINUE again once it ends) */
	if (S.choice == 1 && S.slot < 0 && weekly_continue()) return;
	bool ready = S.choice ? personal_resume(S.slot) : personal_start(S.slot);
	if (!ready) {
		S.leaving = S.jack_v = S.jack_y = 0;
		audio_music(MUS_TITLE);
		title_runs_read(&S.list);
		title_runs_open(&S.list, RUNS_ERROR);
		return;
	}
	if (S.choice) emu_resume_requested = true;
	else {
		/* (a seed typed on the setup: the run made on it as it is, never
		 * varied by this profile's last runs, so that anyone's is the same;
		 * docs/game/meta/seeded-runs.md) */
		uint32_t seed;
		bool typed = title_setup_seed(&seed);
		if (typed) run_new(seed);
		else run_new_varied(title_seed ? title_seed++ : rng_next() ^ (uint32_t)SDL_GetTicks());
		title_setup_apply();
		profile_seed_begun(typed);
		meta_run_begun();
		emu_start_in_town = true;
	}
	scene_set(&scene_emu);
}

static void begin_new(void) {
	S.choice = 0;
	S.slot = S.list.free_slot;
	if (S.slot < 0) {
		title_runs_open(&S.list, RUNS_FULL);
		audio_sfx(SFX_SELECT);
		return;
	}
	title_setup_reset();
	if (setup_wanted()) {
		title_setup_open(S.list.count != 0);
		audio_sfx(SFX_SELECT);
	} else jack_in();
}

static void runs_input(void) {
	int result = title_runs_update(&S.list);
	if (result == RUNS_BACK) {
		if (!S.list.count && !S.dive) S.cursor = TITLE_NEW_ROW;
	} else if (result == RUNS_NEW) {
		S.cursor = TITLE_RUNS_ROW;
		begin_new();
	} else if (result == RUNS_RESUME) {
		S.choice = 1;
		S.cursor = TITLE_CONTINUE_ROW;
		S.slot = S.list.order[S.list.at];
		jack_in();
	}
}

/* The setup's screens: its own input, then the runs list where its row asks. */
static void setup_step(void) {
	if (title_setup_update()) jack_in();
	else if (!title_setup_shown() && S.cursor == TITLE_RUNS_ROW) title_runs_open(&S.list, RUNS_INFO);
}

/* The menu's pick: a new run, the runs list, or CONTINUE the latest run. */
static void menu_choice(void) {
	if (!S.cursor) { begin_new(); return; }
	if (S.cursor == TITLE_RUNS_ROW || (!S.dive && !S.list.slots[S.list.latest].readable)) {
		title_runs_open(&S.list, RUNS_INFO);
		audio_sfx(SFX_SELECT);
		return;
	}
	S.choice = 1;
	S.slot = S.dive ? -1 : S.list.latest;
	jack_in();
}

static void update(void) {
	++S.t;
	if (!S.leaving && !S.summary && !S.list.open && !title_setup_shown() && launcher_title_drop()) return;
	saves_tick();
	if (S.leaving) {
		leave_step();
		return;
	}
	if (title_setup_shown()) { setup_step(); return; }
	if (!S.summary && S.t - S.shown_at >= SHOW_FRAMES) { S.first = false; show_next(); }
	if (S.summary) { summary_update(); return; }
	if (title_runs && !saves_cloud_settling()) {
		title_runs = false;
		S.cursor = TITLE_RUNS_ROW;
		S.pressed = S.menu = 1;
		title_runs_open(&S.list, RUNS_INFO);
		return;
	}
	if (S.list.open) { runs_input(); return; }
	if (!S.pressed) { press_start(); return; }
	if (!S.menu) {
		if (S.t - S.pressed >= MENU_AFTER) S.menu = S.t;
		return;
	}
	/* (the cloud's pull as the game starts: the saves CONTINUE takes may be
	 * another system's, saves_cloud.h; a few seconds at most) */
	if (saves_cloud_settling()) return;
	if (menu_input(btn_pressed(BTN_A) || btn_pressed(BTN_START))) return;
	menu_choice();
}

/* The title in the state's words (capture.c), a fact a line: the step it
 * is on, the row its menu's cursor is on, the saved run CONTINUE takes
 * (its layer, 0 none), the list's selection, what
 * the profile holds (its runs, best layer and marks), and the setup's own
 * lines (the summary's are title_summary_describe's). Reads only. */
void title_describe(FILE *f) {
	const char *step = S.leaving ? "leaving" : title_setup_shown() ? "setup" : S.summary ? "summary" : !S.pressed ? "start"
		: !S.menu ? "opening" : S.list.open ? "runs" : "menu";
	const char *cursor = "options";
	if (S.cursor == TITLE_NEW_ROW) cursor = "new";
	else if (S.cursor == title_menu_rows(S.list.count || S.dive) - 2) cursor = "navi-log";
	else if (S.cursor == TITLE_RUNS_ROW && (S.list.count || S.dive)) cursor = "runs";
	else if (S.cursor == TITLE_CONTINUE_ROW && (S.list.count || S.dive)) cursor = "continue";
	const SavedRun *top = &S.list.slots[S.list.latest];
	fprintf(f, "title %s\ncursor %s\nsaved %d\ndivesaved %d\n", step, cursor, top->run.depth ? top->run.depth : S.list.count ? -1 : 0, S.dive);
	title_runs_describe(&S.list, f);
	fprintf(f, "runs %d\nbest %d\nmarks %03x\n", profile.runs, profile.best_depth, profile.marks);
	title_setup_describe(f);
}

/* NEW GAME or CONTINUE chosen: the jack-in sound, and away */
static void jack_in(void) {
	/* the game plays 0x9D for NEW GAME and 0x9C for CONTINUE and stops the music */
	audio_play_song(S.choice == 1 ? 0x9C : 0x9D, false);
	audio_music(MUS_NONE);
	S.leaving = 1;
}

/* ------------------------------------------------------------------ */

/* Mix two opaque colours in 256 steps. Red and blue share a multiply. */
static uint32_t mix(uint32_t a, uint32_t b, uint32_t t) {
	uint32_t rb = (a & 0xFF00FF) * (256 - t) + (b & 0xFF00FF) * t;
	uint32_t g = (a & 0xFF00) * (256 - t) + (b & 0xFF00) * t;
	return 0xFF000000u | ((rb >> 8) & 0xFF00FF) | ((g >> 8) & 0xFF00);
}

/* A reflection across the name, then one trip around the infinity mark.
 * The dark outlines stay intact even at the brightest point. */
static uint32_t logo_pixel(int x, int y, int beat) {
	uint8_t v = logo[y][x];
	uint32_t c = logo_col[v];
	if (beat > GLINT_START + (LOOP_STEPS + GLINT_TRAIL) / 2 || v == OUTLINE || rim(v)) return c;
	if (x >= LOOP_X && x < LOOP_X + LOOP_W && y >= LOOP_Y && y < LOOP_Y + LOOP_H) {
		int pos = arc[y - LOOP_Y][x - LOOP_X];
		if (pos) {
			int age = (beat - GLINT_START) * 2 - pos;
			if (age < 0 || age > GLINT_TRAIL) return c;
			return mix(c, 0xFFFFFF, (uint32_t)(GLINT_TRAIL - age) * (240u / GLINT_TRAIL));
		}
	}
	int d = abs(x + y / 2 - (beat - 10) * 6);
	return d < 12 ? mix(c, 0xFFFFFF, (uint32_t)(12 - d) * 14) : c;
}

/* A brief point of light as the glint turns the upper right bend. */
static void sparkle(uint32_t *px, int up, int beat) {
	int size = 6 - abs(beat - (GLINT_START + 34));
	if (size <= 0) return;
	uint32_t *centre = px + (LOOP_Y + 8 - up) * CORE_W + LOOP_X + 70;
	*centre = 0xFFFFFFFF;
	for (int i = 1; i <= size; ++i) {
		uint32_t c = i == size ? 0xFFFFDE63 : 0xFFFFFFFF;
		centre[-i * CORE_W] = centre[i * CORE_W] = c;
		if (i < size) centre[-i] = centre[i] = c;
	}
}

static uint32_t shade_pixel(uint32_t a, uint32_t inv, uint32_t brb, uint32_t bg) {
	uint32_t rb = (a & 0xFF00FFu) * inv + brb;
	uint32_t g = (a & 0xFF00u) * inv + bg;
	return 0xFF000000u | ((rb >> 8) & 0xFF00FFu) | ((g >> 8) & 0xFF00u);
}

/* Keep the motion and colour behind the name. Fade the field into
 * midnight blue under the small type, even on the brightest backgrounds. */
static void compose(uint32_t *px, int lift) {
	int beat = S.t % 300, up = LOGO_UP + lift;
	bool glint = beat <= GLINT_START + (LOOP_STEPS + GLINT_TRAIL) / 2;
	const uint32_t sh_rb = (0x06102Au & 0xFF00FFu) * 220u, sh_g = (0x06102Au & 0xFF00u) * 220u;
	for (int y = 0; y < CORE_H; ++y) {
		int ly = y + up;
		uint32_t shade = (uint32_t)(48 + y / 2 + lift * 2 + (y > 116 ? (y - 116) * 2 : 0));
		uint32_t inv = 256u - shade, brb = (0x06102Au & 0xFF00FFu) * shade, bg = (0x06102Au & 0xFF00u) * shade;
		uint32_t *row = px + y * CORE_W;
		if (ly - 2 >= CORE_H) {
			for (int x = 0; x < CORE_W; ++x) row[x] = shade_pixel(row[x], inv, brb, bg);
			continue;
		}
		const uint8_t *lrow = ly < CORE_H ? logo[ly] : NULL;
		const uint8_t *srow = logo[ly - 2];
		for (int x = 0; x < CORE_W; ++x) {
			if (lrow && lrow[x]) row[x] = glint ? logo_pixel(x, ly, beat) : logo_col[lrow[x]];
			else if (srow[x]) row[x] = shade_pixel(row[x], 36u, sh_rb, sh_g);
			else row[x] = shade_pixel(row[x], inv, brb, bg);
		}
	}
	sparkle(px, up, beat);
}

static void render(void) {
	static uint32_t px[CORE_W * CORE_H];
	uint8_t dim[CORE_H];
	memset(dim, 1 + S.lift, sizeof dim);
	int k = S.t - S.shown_at, mosaic = 1;
	if (!S.leaving) {
		if (k < SWAP_FRAMES && !S.first) mosaic = SWAP_FRAMES - k;
		else if (k > SHOW_FRAMES - SWAP_FRAMES) mosaic = k - (SHOW_FRAMES - SWAP_FRAMES);
	}
	backdrop_draw(&bd, k, 0, S.jack_y >> 4, dim, mosaic, px);
	compose(px, logo_lift_px());
	lcd_canvas_pixels(px, 240 * 160);
	if (!S.tex) {
		S.tex = SDL_CreateTexture(P.renderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, 240, 160);
		SDL_SetTextureScaleMode(S.tex, SDL_ScaleModeNearest);
	}
	SDL_UpdateTexture(S.tex, NULL, px, 240 * 4);
}

/* Other ROMs found beside BN6's, said once at startup. The note's age
 * goes into *t even with no other ROM, for the update note that follows. */
static bool found_words(char *s, size_t len, int *t) {
	int n = 0;
	s[0] = 0;
	*t = entries == 1 ? S.t - FOUND_AT : 0;
	for (int i = 0; i < XROM_COUNT; ++i)
		if (XR[i].data && xrom_offered(i)) {
			size_t m = strlen(s);
			snprintf(s + m, len - m, "%s%s", m ? " + " : "", XR[i].layout->tag);
			++n;
		}
	if (!s[0]) return false;
	/* (and what it lends: "BN5 found" told a playtester nothing of his
	 * run, session 62; its areas, towns, songs and Navis join the net's,
	 * docs/multirom/) */
	size_t m = strlen(s);
	/* (two or more: what each lends is not one Net, and the line must fit the picture's width) */
	snprintf(s + m, len - m, n > 1 ? " found: both join ours" : " found: its Net joins ours");
	return true;
}

/* The note in the state's words (capture.c; tests/scenarios' xrom_*):
 * `found` what it says, "nothing" where BN6's ROM stands alone, and
 * `foundnote` whether it is up now, due (the title's first frames), gone,
 * or none */
void title_found_describe(FILE *f) {
	char s[64];
	int t;
	bool any = found_words(s, sizeof s, &t);
	fprintf(f, "found %s\nfoundnote %s\n", any ? s : "nothing", !any ? "none" : t <= 0 ? (entries == 1 ? "due" : "gone") : t < FOUND_LEN ? "up" : "gone");
	fprintf(f, "unloaded %s\n", S.unloaded && S.t < UNLOADED_LEN ? "up" : "none");
}

/* Only the topmost notice gets the line. A failed CONTINUE takes
 * precedence over sync, then the ROMs found and the last update. */
static bool top_note(char *s, size_t n, int *t, int *len) {
	if (S.unloaded && S.t < UNLOADED_LEN) {
		snprintf(s, n, "%s", saves_unloaded_note());
		*t = S.t;
		*len = UNLOADED_LEN;
		return true;
	}
	if (saves_cloud_note(s, n, t, len)) return true;
	if (entries != 1 || S.t <= FOUND_AT) return false;
	if (found_words(s, n, t)) {
		*len = FOUND_LEN;
		if (*t < FOUND_LEN) return true;
		*t -= FOUND_LEN;
	}
	*len = UPDATED_LEN;
	return *t > 0 && *t < UPDATED_LEN && title_version_note(s, n);
}

static void top_draw(int x0, int y0) {
	char s[160];
	int t, len, alpha = 0;
	if (top_note(s, sizeof s, &t, &len))
		alpha = t < 8 ? t * 255 / 8 : len - t < 16 ? (len - t) * 255 / 16 : 255;
	marks_draw(x0, y0, alpha);
	if (alpha > 0) title_note_draw(x0, y0, s, alpha);
}

/* the menu as it stands: CONTINUE an unfinished dive's before the normal run's (issue #759) */
static TitleMenu menu_now(void) {
	int frame = S.menu ? S.t - S.menu : S.t - S.pressed - MENU_AFTER;
	const SavedRun *s = &S.list.slots[S.list.latest];
	TitleMenu m = { S.list.count || S.dive, s->readable ? s->run.depth : 0, s->home, S.cursor, frame, S.dive != 0, S.list.count };
	if (S.dive) { m.saved_depth = S.dive; m.saved_home = false; }
	return m;
}

/* The five choices use the footer's space. As the logo lifts, slide
 * the build, record and copyright down together, clipped to the GBA
 * picture even on a taller display. B brings back the start prompt. */
static void footer_draw(int x, int y) {
	int slide = S.list.count || S.dive ? 2 * logo_lift_px() : 0;
	if (slide == 2 * LIFT_PX) return;
	SDL_Rect clip = { x, y, CORE_W, CORE_H };
	if (slide) gfx_clip(&clip);
	uint32_t copy = gfx_lz_ref(T.copy_tiles) + 4;
	for (int i = 0; i < 8; ++i) rom_tiles(copy + (uint32_t)i * 16 * 32, T.copy_pal, x + i * 32, y + 126 + slide, 4, 4, 0);
	title_version_draw(x, y + slide, S.list.deepest, S.menu);
	if (slide) gfx_clip(NULL);
}

static void draw(void) {
	int x0 = P.core_x, y0 = P.core_y;
	if (P.w != CORE_W || P.h != CORE_H || S.leaving > LEAVE_WHITE) fill_rect(0, 0, P.w, P.h, BLACK);
	if (S.leaving > LEAVE_WHITE) {
		/* into the net: the white fades to black */
		int a = 255 - (S.leaving - LEAVE_WHITE) * 255 / (LEAVE_FRAMES - LEAVE_WHITE);
		fill_rect(x0, y0, CORE_W, CORE_H, rgba(255, 255, 255, a < 0 ? 0 : a));
		return;
	}
	/* (the setup over the title as Options is, BN6's PET screen over it all) */
	if (S.list.open) { title_runs_draw(&S.list, x0, y0); return; }
	if (title_setup_shown()) { title_setup_draw(x0, y0); return; }
	/* (and the run's summary, the title's picture after it) */
	if (S.summary) { title_summary_draw(x0, y0); return; }
	render();
	SDL_Rect dst = { x0, y0, 240, 160 };
	SDL_RenderCopy(P.renderer, S.tex, NULL, &dst);

	footer_draw(x0, y0);
	top_draw(x0, y0);

	if (!S.menu && (!S.pressed || S.t - S.pressed < LIFT_START)) {
		title_prompt_draw(x0, y0, S.t, S.pressed != 0);
	} else {
		TitleMenu m = menu_now();
		title_menu_draw(x0, y0, &m);
	}
	if (S.first && S.t < 16 && !S.summary) { P.fx_fade = 16 - S.t; P.fx_fade_color = BLACK; }
	if (S.leaving) fill_rect(x0, y0, CORE_W, CORE_H, rgba(255, 255, 255, S.leaving * 255 / LEAVE_WHITE));
}

/* (the second screen's PET at its pace, then the title's frame, and the
 * updater's: its look at the start, the game ended once a download is in place) */
static void tick(void) {
	platform_second_screen_draw();
	update();
	title_version_tick(S.menu && !S.list.open);
}

const Scene scene_title = { "title", enter, tick, draw, NULL, NULL };
