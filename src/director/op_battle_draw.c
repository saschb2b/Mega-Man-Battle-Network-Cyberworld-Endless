/* op_battle_draw.h. Operation Battle HUD drawn over BN6's 240x160 battle frame:
 * top-right deck counter in BN6's HP box tiles, stance frame, armed modifier
 * gold battle digits, quarter-ticked Custom Gauge, and a 3-slot bottom Battle
 * Chip cartridge dock showing class (Standard / Mod / Mega / Giga / Dark / PA),
 * 14x14 ROM chip icon, full name, yellow code badge, 5x5 element emblem, live
 * boosted damage preview, rank crest, and 1/2/4-quarter cost & charge meter
 * (docs/game/real-op.md). */
#include "op_battle_draw.h"

#include <stdio.h>
#include <string.h>

#include "bn6.h"
#include "bn6_battle_loop.h"
#include "bn6_chips.h"
#include "bytes.h"
#include "chip_entry.h"
#include "chips.h"
#include "data.h"
#include "field_buttons.h"
#include "gfx.h"
#include "lcd_canvas.h"
#include "minifont.h"
#include "op_battle_state.h"
#include "pet_look.h"
#include "pixfont.h"
#include "platform.h"
#include "rom.h"
#include "rom_text.h"

/* Bottom 3-chip cartridge dock: sits below row 3 enemy HP digits (which end at
 * y = 143); selected slot lifts 1px with a cast shadow so BN6's look_corners
 * stay completely inside 240x160 without clipping. */
#define BAR_Y       144
#define BAR_H       16
#define SLOT_W      78      /* 1 + 78 + 2 + 78 + 2 + 78 + 1 = 240px */
#define SLOT_GAP    2
#define SLOT_X0     1
#define FIELD_TOP   72
#define PANEL_W     40
#define PANEL_H     24

#define CODE_YELLOW rgba(255, 232, 32, 255)
#define CODE_DIM    rgba(216, 196, 112, 255)
#define HUD_OUTLINE rgba(20, 26, 40, 255)
#define HUD_SHADE   rgba(16, 22, 42, 255)
#define HUD_SLATE   rgba(56, 80, 104, 255)
#define HUD_SLATE_D rgba(36, 54, 74, 255)

enum { OP_CLS_STD, OP_CLS_MOD, OP_CLS_MEGA, OP_CLS_GIGA, OP_CLS_DARK, OP_CLS_PA, OP_CLS_COUNT };

typedef struct {
	SDL_Color hi_r, hi_c;       /* top/left metallic highlight (ready / charging) */
	SDL_Color lo_r, lo_c;       /* bottom/right metallic bevel */
	SDL_Color top_r, top_c;     /* inner well upper half */
	SDL_Color bot_r, bot_c;     /* inner well lower half */
	SDL_Color pip_hi, pip_lo;   /* segmented charge bar lit / filling */
	SDL_Color badge_bg, badge_fg;
	char tag;                   /* 'M', 'G', 'D', or 0 */
	uint8_t contacts;           /* 0 none, 1 subtle Mega pins, 2 full Giga/PA gold pins */
} ClassStyle;

static const ClassStyle class_styles[OP_CLS_COUNT] = {
	[OP_CLS_STD] = {
		.hi_r = { 240, 246, 255, 255 }, .hi_c = { 148, 162, 180, 255 },
		.lo_r = { 92, 110, 136, 255 },  .lo_c = { 50, 62, 80, 255 },
		.top_r = { 82, 108, 138, 252 }, .top_c = { 34, 46, 64, 250 },
		.bot_r = { 56, 78, 106, 252 },  .bot_c = { 22, 32, 48, 250 },
		.pip_hi = { 184, 228, 255, 255 }, .pip_lo = { 104, 152, 196, 255 },
	},
	[OP_CLS_MOD] = {
		.hi_r = { 192, 252, 196, 255 }, .hi_c = { 128, 178, 144, 255 },
		.lo_r = { 44, 128, 72, 255 },   .lo_c = { 32, 80, 52, 255 },
		.top_r = { 42, 124, 78, 252 },  .top_c = { 24, 54, 42, 250 },
		.bot_r = { 28, 90, 56, 252 },   .bot_c = { 16, 38, 30, 250 },
		.pip_hi = { 168, 255, 140, 255 }, .pip_lo = { 88, 196, 112, 255 },
	},
	[OP_CLS_MEGA] = {
		.hi_r = { 168, 255, 255, 255 }, .hi_c = { 92, 192, 228, 255 },
		.lo_r = { 16, 108, 188, 255 },  .lo_c = { 14, 68, 124, 255 },
		.top_r = { 20, 134, 224, 252 }, .top_c = { 14, 44, 86, 250 },
		.bot_r = { 12, 88, 172, 252 },  .bot_c = { 8, 28, 60, 250 },
		.pip_hi = { 144, 248, 255, 255 }, .pip_lo = { 48, 184, 244, 255 },
		.badge_bg = { 12, 144, 224, 255 }, .badge_fg = { 224, 255, 255, 255 },
		.tag = 'M', .contacts = 1,
	},
	[OP_CLS_GIGA] = {
		.hi_r = { 255, 196, 220, 255 }, .hi_c = { 204, 118, 152, 255 },
		.lo_r = { 148, 22, 62, 255 },   .lo_c = { 92, 18, 44, 255 },
		.top_r = { 208, 38, 90, 252 },  .top_c = { 66, 18, 40, 250 },
		.bot_r = { 146, 20, 62, 252 },  .bot_c = { 44, 10, 28, 250 },
		.pip_hi = { 255, 228, 104, 255 }, .pip_lo = { 248, 116, 156, 255 },
		.badge_bg = { 172, 20, 64, 255 }, .badge_fg = { 255, 232, 96, 255 },
		.tag = 'G', .contacts = 2,
	},
	[OP_CLS_DARK] = {
		.hi_r = { 232, 168, 255, 255 }, .hi_c = { 156, 104, 188, 255 },
		.lo_r = { 84, 22, 138, 255 },   .lo_c = { 52, 16, 86, 255 },
		.top_r = { 124, 36, 198, 252 }, .top_c = { 42, 16, 68, 250 },
		.bot_r = { 84, 20, 146, 252 },  .bot_c = { 26, 10, 46, 250 },
		.pip_hi = { 236, 160, 255, 255 }, .pip_lo = { 164, 84, 224, 255 },
		.badge_bg = { 92, 22, 156, 255 }, .badge_fg = { 244, 204, 255, 255 },
		.tag = 'D',
	},
	[OP_CLS_PA] = {
		.hi_r = { 255, 248, 168, 255 }, .hi_c = { 224, 188, 104, 255 },
		.lo_r = { 148, 80, 12, 255 },   .lo_c = { 104, 58, 12, 255 },
		.top_r = { 204, 128, 16, 252 }, .top_c = { 76, 50, 14, 250 },
		.bot_r = { 148, 82, 8, 252 },   .bot_c = { 52, 32, 8, 250 },
		.pip_hi = { 255, 248, 144, 255 }, .pip_lo = { 240, 176, 48, 255 },
		.badge_bg = { 168, 92, 8, 255 }, .badge_fg = { 255, 248, 168, 255 },
		.contacts = 2,
	},
};

typedef struct {
	const char *rows[5];
	SDL_Color main, hi;
} ElemGlyph;

/* 5x5 pixel-art emblems for BN6's 11 chip elements (BN6_CHIP_ELEMENT 0..10). */
static const ElemGlyph elem_glyphs[11] = {
	[0] = { { "..#..", ".###.", "##+##", "#+###", ".#+#." }, { 255, 108, 32, 255 }, { 255, 240, 112, 255 } },  /* Fire */
	[1] = { { "..#..", ".###.", "##+##", "#####", ".###." }, { 56, 176, 255, 255 }, { 216, 248, 255, 255 } },  /* Aqua */
	[2] = { { "..##.", ".#+..", "#####", "..+#.", ".##.." }, { 255, 224, 32, 255 }, { 255, 255, 216, 255 } },  /* Elec */
	[3] = { { "..###", ".#+##", "##+#.", ".###.", "#...." }, { 72, 224, 72, 255 },  { 196, 255, 144, 255 } },  /* Wood */
	[4] = { { "..#..", "..+..", "##+##", "..+..", "..#.." }, { 88, 240, 184, 255 }, { 224, 255, 240, 255 } },  /* Plus */
	[5] = { { "...++", "..+#.", ".+#..", "#+#..", ".#..." }, { 160, 216, 248, 255 }, { 248, 252, 255, 255 } }, /* Sword */
	[6] = { { "..#..", ".#+#.", "#+.+#", ".#+#.", "..#.." }, { 128, 240, 88, 255 }, { 255, 232, 88, 255 } },   /* Cursor */
	[7] = { { "+++++", "+###+", "+#+##", "#####", "#####" }, { 184, 136, 72, 255 }, { 236, 200, 136, 255 } },  /* Obstacle */
	[8] = { { ".+++.", "#....", ".##+.", "....#", "###.." }, { 96, 232, 216, 255 }, { 216, 255, 248, 255 } },  /* Wind */
	[9] = { { "+++++", "#+#+#", "#####", "..#..", "..#.." }, { 240, 96, 72, 255 },  { 255, 208, 136, 255 } },  /* Break */
	[10] = { { "..#..", ".#+#.", "#+..#", ".#.#.", "..#.." }, { 168, 184, 204, 255 }, { 232, 240, 248, 255 } }, /* Null */
};

static void mini_shadow(int x, int y, const char *s, SDL_Color c, SDL_Color sh) {
	if (sh.a) minifont_draw(x + 1, y + 1, s, sh, 1);
	minifont_draw(x, y, s, c, 1);
}

/* Crisp 5px-tall bitmap draw for wide letters ('M','W','N','R','K','*') that
 * look cramped in 3x5 minifont; returns pixel advance (0 if caller should use minifont). */
static int wide_glyph(int ch, const char *const **rows) {
	static const char *const gM[5] = { "#...#", "##.##", "#.#.#", "#...#", "#...#" };
	static const char *const gW[5] = { "#...#", "#...#", "#.#.#", "##.##", "#...#" };
	static const char *const gN[5] = { "#..#", "##.#", "#.##", "#..#", "#..#" };
	static const char *const gR[5] = { "###.", "#..#", "###.", "#.#.", "#..#" };
	static const char *const gK[5] = { "#..#", "#.#.", "##..", "#.#.", "#..#" };
	static const char *const gS[5] = { "..#..", "#.#.#", ".###.", "#.#.#", "..#.." };
	if (ch >= 'a' && ch <= 'z') ch += 'A' - 'a';
	switch (ch) {
	case 'M': *rows = gM; return 5;
	case 'W': *rows = gW; return 5;
	case 'N': *rows = gN; return 4;
	case 'R': *rows = gR; return 4;
	case 'K': *rows = gK; return 4;
	case '*': *rows = gS; return 5;
	default: *rows = NULL; return 0;
	}
}

static void draw_rows5(int x, int y, const char *const *rows, int w, SDL_Color c, SDL_Color sh) {
	for (int r = 0; r < 5; ++r)
		for (int k = 0; k < w; ++k)
			if (rows[r][k] == '#') {
				if (sh.a) fill_rect(x + k + 1, y + r + 1, 1, 1, sh);
				fill_rect(x + k, y + r, 1, 1, c);
			}
}

/* Proportional 5px chip name (uses crisp wide M/W/N/R/K + 3x5 minifont), clipped to `max_w`. */
static void draw_chip_name(int x, int y, const char *s, int max_w, SDL_Color c, SDL_Color sh) {
	int dx = 0;
	for (int ch; (ch = text_next(&s)) != 0;) {
		const char *const *rows = NULL;
		char b[4] = "";
		text_put(b, sizeof b, ch);
		int w = wide_glyph(ch, &rows), adv = w ? w : minifont_width(b, 1);
		if (dx + adv > max_w) break;
		if (rows) draw_rows5(x + dx, y, rows, w, c, sh);
		else mini_shadow(x + dx, y, b, c, sh);
		dx += adv + 1;
	}
}

/* Dedicated yellow chip-code badge on Row 1, clear of look_corners on the selected slot. */
static void draw_code_badge(int x, int y, char code, SDL_Color c) {
	fill_rect(x, y, 8, 6, rgba(16, 22, 36, 235));
	if (code == '*') {
		const char *const *rows = NULL;
		wide_glyph('*', &rows);
		draw_rows5(x + 1, y, rows, 5, c, HUD_SHADE);
	} else {
		char cb[2] = { code, 0 };
		look_caps(x + 1, y, cb, c, HUD_SHADE);
	}
}

/* Expand BN6's control-byte version marks (1..6) into letters the small fonts have. */
#define SLOT_NAME (ROM_NAME + 2)
static void expand_chip_name(const char *src, char out[SLOT_NAME]) {
	static const char marks[][3] = { "RV", "BX", "EX", "SP", "FZ", "VP" };
	size_t o = 0;
	out[0] = 0;
	for (int ch; (ch = text_next(&src)) != 0;) {
		if (ch > CHIPS_VP_MARK) { o += text_put(out + o, SLOT_NAME - o, ch); continue; }
		for (const char *m = marks[ch - 1]; *m; ++m) o += text_put(out + o, SLOT_NAME - o, *m);
	}
}

static int chip_class_of(int id, bool pa) {
	if (pa) return OP_CLS_PA;
	const uint8_t *r = chips_record(id);
	if (!r) return OP_CLS_STD;
	if (r[BN6_CHIP_DARK_ID] != 0xFF || (r[BN6_CHIP_EFFECT_FLAGS] & BN6_CHIP_DARK_CLASS)) return OP_CLS_DARK;
	if (op_chip_is_mod(id)) return OP_CLS_MOD;
	int t = r[BN6_CHIP_LIBRARY_TYPE];
	if (t == 2) return OP_CLS_GIGA;
	if (t == 1 || t == 3) return OP_CLS_MEGA;
	return OP_CLS_STD;
}

static void draw_chip_icon(int chip_id, int x, int y) {
	const uint8_t *r = chip_id > 0 ? chips_record(chip_id) : NULL;
	if (!r) return;
	uint32_t at = get32(r + BN6_CHIP_ICON_PTR);
	if (chips_bytes(at, 128)) rom_tiles(at - 0x08000000u, R.layout->chip_icon_pal, x, y, 2, 2, 0);
}

/* Draw a 1x2 tile block from BN6_HUD_HP_BOX at (x, y) using palette bank `bank`. */
static void hud_tile1x2(int tile_idx, int bank, int x, int y, int flip) {
	uint32_t off = BN6_HUD_HP_BOX + (uint32_t)tile_idx * 32u;
	uint32_t pal = BN6_HUD_HP_PAL + (uint32_t)bank * 32u;
	rom_tiles(off, pal, x, y, 1, 2, flip);
}

/* Spatial bracket along the bottom of MegaMan's ordered column on the 3x6 grid. */
static void draw_col_bracket(int x0, int y0) {
	int col = op_ordered_col(OP.hud_front);
	int px = x0 + (col - 1) * PANEL_W;
	int py = y0 + FIELD_TOP + 3 * PANEL_H - 5;
	Uint8 a = OP.col_flash > 0 ? 245 : 165;
	SDL_Color c = OP.col_order == OP_COL_FRONT ? rgba(255, 192, 32, a) :
		OP.col_order == OP_COL_BACK ? rgba(107, 222, 255, a) : rgba(74, 231, 115, a);
	fill_rect(px + 4, py + 1, PANEL_W - 8, 2, c);
	fill_rect(px + 4, py - 1, 2, 2, c);
	fill_rect(px + PANEL_W - 6, py - 1, 2, 2, c);
}

/* Quarter-gauge ticks (25% / 50% / 75%) on BN6's Custom Gauge matching the
 * 1/2/4 quarter-cost segments on each bottom Battle Chip cartridge. */
static void draw_gauge_ticks(int x0, int y0) {
	fill_rect(x0 + 88, y0 + 10, 1, 4, rgba(255, 255, 255, 120));
	fill_rect(x0 + 120, y0 + 8, 1, 7, rgba(255, 255, 255, 220));
	fill_rect(x0 + 152, y0 + 10, 1, 4, rgba(255, 255, 255, 120));
}

/* Draw a gold battle "+NN" boost readout using BN6's real gold battle digits. */
static void draw_gold_boost(int right_x, int y, int val) {
	char s[8];
	int len = snprintf(s, sizeof s, "%d", val);
	int x = right_x - (len + 1) * 7;
	hud_tile1x2(BN6_HUD_GOLD_PLUS, 0, x, y, 0);
	for (int i = 0; i < len; ++i)
		hud_tile1x2(BN6_HUD_GOLD_DIGIT + (s[i] - '0') * 2, 0, x + (i + 1) * 7, y, 0);
}

/* Top-right deck counter in BN6's exact HP box (mirroring MegaMan's top-left HP),
 * plus a fixed-width stance frame mirroring the Emotion Window, and armed gold +boost. */
/* A mode stays active after its cartridge has been spent. Show time remaining
 * for repeating shots, charge gained for FinalGun. */
static void draw_order(int x, int y) {
	char name[ROM_NAME];
	chips_name(OP.mode, name, sizeof name);
	bool charge = OP.mode == XREG4_FINAL_GUN;
	int width = charge ? 46 * (OP_FINAL_CHARGE - OP.mode_ticks) / OP_FINAL_CHARGE : 46 * OP.mode_ticks / OP_MODE_TIME;
	fill_rect(x, y, 65, 16, HUD_OUTLINE);
	fill_rect(x + 1, y + 1, 63, 14, HUD_SLATE_D);
	draw_chip_icon(OP.mode, x + 1, y);
	pixfont_draw(x + 17, y + 2, name, WHITE, HUD_SHADE, PIXFONT_LEFT, 1);
	fill_rect(x + 17, y + 12, 46, 2, HUD_OUTLINE);
	if (width) fill_rect(x + 17, y + 12, width, 2, charge ? LOOK_GOLD : LOOK_EDGE_HI);
}

static void draw_top_status(int x0, int y0) {
	if (OP.mode) draw_order(x0 + 122, y0 + 17);
	int rem = OP.deck_len - OP.deck_pos;
	if (rem < 0) rem = 0;
	if (rem > 99) rem = 99;
	int bank = rem <= 5 ? 2 : 0;
	int bx = x0 + 206, by = y0;
	hud_tile1x2(BN6_HUD_HP_CAP_TILE, bank, bx, by, 0);
	hud_tile1x2(rem >= 10 ? (rem / 10) * 2 : BN6_HUD_HP_BLANK_TILE, bank, bx + 8, by, 0);
	hud_tile1x2((rem % 10) * 2, bank, bx + 16, by, 0);
	hud_tile1x2(BN6_HUD_HP_CAP_TILE, bank, bx + 24, by, 1);

	static const char *const stance[3] = { "BACK", "MID", "FRONT" };
	const char *st = stance[OP.col_order];
	int sw = 48, sx = x0 + 238 - sw, sy = y0 + 17;
	SDL_Color rim = OP.col_flash > 0 ? LOOK_GOLD : LOOK_EDGE_HI;
	SDL_Color inner = OP.col_flash > 0 ? rgba(88, 68, 24, 245) : HUD_SLATE;
	fill_rect(sx + 2, sy, sw - 4, 14, HUD_OUTLINE);
	fill_rect(sx + 1, sy + 1, sw - 2, 12, HUD_OUTLINE);
	fill_rect(sx, sy + 2, sw, 10, HUD_OUTLINE);
	fill_rect(sx + 2, sy + 1, sw - 4, 12, rim);
	fill_rect(sx + 1, sy + 2, sw - 2, 10, rim);
	fill_rect(sx + 2, sy + 2, sw - 4, 10, inner);
	fill_rect(sx + 2, sy + 7, sw - 4, 5, OP.col_flash > 0 ? rgba(64, 48, 16, 245) : HUD_SLATE_D);
	if (OP.col_order > OP_COL_BACK) look_pointer(sx + 5, sy + 2, 3, true, LOOK_GOLD);
	if (OP.col_order < OP_COL_FRONT) look_pointer(sx + sw - 6, sy + 2, 3, false, LOOK_GOLD);
	look_text(sx + sw / 2, sy + 1, st, OP.col_flash > 0 ? LOOK_GOLD : WHITE, HUD_SHADE, TEXT_CENTER);

	int boost = OP.boost_atk + OP.boost_navi;
	if (boost > 0) draw_gold_boost(x0 + 237, y0 + 32, boost);
}

/* ---- Bottom Battle Chip cartridge helpers ---- */

static void draw_elem_glyph(int el, int x, int y, bool lit) {
	if (el < 0 || el >= 11) el = 10;
	const ElemGlyph *g = &elem_glyphs[el];
	SDL_Color cm = g->main, ch = g->hi;
	if (!lit) {
		cm = rgba(cm.r * 3 / 4, cm.g * 3 / 4, cm.b * 3 / 4, 255);
		ch = rgba(ch.r * 3 / 4, ch.g * 3 / 4, ch.b * 3 / 4, 255);
	}
	for (int r = 0; r < 5; ++r)
		for (int c = 0; c < 5; ++c) {
			char chp = g->rows[r][c];
			if (chp == '.') continue;
			fill_rect(x + c + 1, y + r + 1, 1, 1, HUD_SHADE);
		}
	for (int r = 0; r < 5; ++r)
		for (int c = 0; c < 5; ++c) {
			char chp = g->rows[r][c];
			if (chp == '#') fill_rect(x + c, y + r, 1, 1, cm);
			else if (chp == '+') fill_rect(x + c, y + r, 1, 1, ch);
		}
}

/* Segmented 1/2/4-quarter cost & live charge bar (right-aligned to `rx`). */
static void draw_cost_cells(int rx, int y, int cost, int gauge, const ClassStyle *st, bool flash) {
	int qn = cost <= OP_COST_MOD ? 1 : cost <= OP_COST_STD ? 2 : 4;
	int bw = qn * 5 + 1, bx = rx - bw;
	fill_rect(bx, y, bw, 5, HUD_OUTLINE);
	for (int q = 0; q < qn; ++q) {
		int cx = bx + 1 + q * 5, cy = y + 1;
		int q0 = q * OP_COST_MOD, q1 = (q + 1) * OP_COST_MOD;
		fill_rect(cx, cy, 4, 3, rgba(16, 22, 34, 245));
		if (gauge >= q1) {
			SDL_Color c = flash ? rgba(184, 255, 136, 255) : st->pip_hi;
			fill_rect(cx, cy, 4, 1, WHITE);
			fill_rect(cx, cy + 1, 4, 2, c);
		} else if (gauge > q0) {
			int pw = ((gauge - q0) * 4) / OP_COST_MOD;
			if (pw < 1) pw = 1;
			if (pw > 4) pw = 4;
			fill_rect(cx, cy, pw, 3, st->pip_lo);
		}
	}
}

/* Sculpted 9x5 non-color class crest badge ('M', 'G', 'D', or 'PA') on Row 2. */
static void draw_rank_badge(int x, int y, int cls, const ClassStyle *st, bool lit) {
	if (!st->tag && cls != OP_CLS_PA) return;
	SDL_Color bg = lit ? st->badge_bg : rgba(st->badge_bg.r * 2 / 3, st->badge_bg.g * 2 / 3, st->badge_bg.b * 2 / 3, 255);
	SDL_Color fg = lit ? st->badge_fg : rgba(st->badge_fg.r * 3 / 4, st->badge_fg.g * 3 / 4, st->badge_fg.b * 3 / 4, 255);
	fill_rect(x, y, 9, 5, HUD_OUTLINE);
	fill_rect(x + 1, y, 7, 5, bg);
	if (cls == OP_CLS_GIGA) {
		SDL_Color gc = lit ? rgba(255, 224, 96, 255) : rgba(188, 152, 64, 255);
		fill_rect(x, y, 1, 5, gc);
		fill_rect(x + 8, y, 1, 5, gc);
	}
	if (cls == OP_CLS_PA) {
		minifont_draw(x + 1, y, "PA", fg, 1);
		return;
	}
	static const char *const gG[5] = { ".###.", "#....", "#..##", "#...#", ".###." };
	static const char *const gD[5] = { "####.", "#...#", "#...#", "#...#", "####." };
	const char *const *rows = NULL;
	if (st->tag == 'M') wide_glyph('M', &rows);
	else if (st->tag == 'G') rows = gG;
	else if (st->tag == 'D') rows = gD;
	if (rows) draw_rows5(x + 2, y, rows, 5, fg, (SDL_Color){ 0, 0, 0, 0 });
}

/* Bottom rail gold contact pins (BN6 chip card motif for Mega, Giga & PA). */
static void draw_contacts(int sx, int sy, int w, int kind, bool lit) {
	if (!kind) return;
	SDL_Color gold = lit ? rgba(255, 232, 112, 255) : rgba(184, 152, 68, 255);
	SDL_Color dark = lit ? rgba(176, 116, 28, 255) : rgba(116, 80, 24, 255);
	int step = kind == 2 ? 4 : 6;
	for (int x = sx + 18; x + 2 <= sx + w - 4; x += step) {
		fill_rect(x, sy + BAR_H - 2, 2, 1, gold);
		if (kind == 2 && x + 4 <= sx + w - 4) fill_rect(x + 2, sy + BAR_H - 2, 2, 1, dark);
	}
}

typedef struct {
	int sx, sy, cls, fill_w;    /* fill_w < 0: Detailed 2-row well; >= 0: Simple 1-row well */
	bool ready, flash;
} CartDraw;

static SDL_Color mid_tone(SDL_Color a, SDL_Color b) {
	return rgba((a.r + b.r) / 2, (a.g + b.g) / 2, (a.b + b.b) / 2, 250);
}

/* Cartridge housing with Battle Chip chamfered top-left corner, 2-tone metallic
 * well, class-colored bevels, gold corner caps for Giga, and cast shadow on lift. */
static void draw_cartridge(const CartDraw *c) {
	int sx = c->sx, sy = c->sy, cls = c->cls;
	const ClassStyle *st = &class_styles[cls];
	SDL_Color hi = c->flash ? rgba(196, 255, 144, 255) : c->ready ? st->hi_r : st->hi_c;
	SDL_Color lo = c->flash ? rgba(48, 156, 68, 255) : c->ready ? st->lo_r : st->lo_c;
	SDL_Color top = c->flash ? rgba(56, 176, 80, 252) : c->ready ? st->top_r : st->top_c;
	SDL_Color bot = c->flash ? rgba(36, 128, 56, 252) : c->ready ? st->bot_r : st->bot_c;
	/* Outer outline with 2px Battle Chip top-left chamfer and 1px rounded other corners */
	fill_rect(sx + 2, sy, SLOT_W - 3, BAR_H, HUD_OUTLINE);
	fill_rect(sx + 1, sy + 1, SLOT_W - 1, BAR_H - 2, HUD_OUTLINE);
	fill_rect(sx, sy + 2, SLOT_W, BAR_H - 4, HUD_OUTLINE);
	/* Top & left class highlight bevel + bottom & right bevel */
	fill_rect(sx + 2, sy + 1, SLOT_W - 4, 1, hi);
	fill_rect(sx + 1, sy + 2, 1, BAR_H - 4, hi);
	fill_rect(sx + 2, sy + BAR_H - 2, SLOT_W - 4, 1, lo);
	fill_rect(sx + SLOT_W - 2, sy + 2, 1, BAR_H - 4, lo);
	/* Giga & PA gleaming gold top-right corner accent; Mega bright cyan glint */
	if (cls == OP_CLS_GIGA || cls == OP_CLS_PA) {
		SDL_Color gc = c->ready ? rgba(255, 232, 104, 255) : rgba(208, 168, 64, 255);
		fill_rect(sx + SLOT_W - 5, sy + 1, 3, 1, gc);
		fill_rect(sx + SLOT_W - 2, sy + 2, 1, 2, gc);
	} else if (cls == OP_CLS_MEGA && c->ready) {
		fill_rect(sx + SLOT_W - 4, sy + 1, 2, 1, WHITE);
	} else if (cls == OP_CLS_DARK) {
		fill_rect(sx + SLOT_W - 3, sy + 1, 1, 1, HUD_OUTLINE);
		fill_rect(sx + SLOT_W - 2, sy + 2, 1, 1, HUD_OUTLINE);
	}
	/* Icon socket backdrop (dx = 2..15) + separator (dx = 16) + 2-tone info well (dx = 17..75) */
	fill_rect(sx + 2, sy + 1, 14, BAR_H - 2, rgba(16, 22, 34, 250));
	fill_rect(sx + 16, sy + 2, 1, BAR_H - 4, cls >= OP_CLS_MEGA ? hi : lo);
	int well_w = SLOT_W - 19;
	if (c->fill_w < 0) {
		fill_rect(sx + 17, sy + 2, well_w, 6, top);
		fill_rect(sx + 17, sy + 8, well_w, 1, rgba(14, 20, 32, 180));
		fill_rect(sx + 17, sy + 9, well_w, 5, bot);
	} else {
		fill_rect(sx + 17, sy + 2, well_w, 6, top);
		fill_rect(sx + 17, sy + 8, well_w, 6, bot);
		if (!c->ready && c->fill_w > 0) {
			int fw = c->fill_w > well_w ? well_w : c->fill_w;
			fill_rect(sx + 17, sy + 2, fw, 6, mid_tone(st->top_c, st->top_r));
			fill_rect(sx + 17, sy + 8, fw, 6, mid_tone(st->bot_c, st->bot_r));
			fill_rect(sx + 17 + fw - 1, sy + 2, 1, 12, st->pip_lo);
		}
	}
	draw_contacts(sx, sy, SLOT_W, st->contacts, c->ready);
}

/* Format damage or modifier power readout into `out`; sets `*boosted` when armed
 * Atk+ / Navi+ boost will apply to this chip on slot-in. */
static bool format_power(int id, char *out, size_t n, bool *boosted) {
	*boosted = false;
	if (id == BN6_CHIP_ATK10) { snprintf(out, n, "+10"); *boosted = true; return true; }
	if (id == BN6_CHIP_ATK30) { snprintf(out, n, "+30"); *boosted = true; return true; }
	if (id == BN6_CHIP_NAVI20) { snprintf(out, n, "+20"); *boosted = true; return true; }
	const uint8_t *rec = chips_record(id);
	if (!rec) return false;
	uint8_t flags = rec[BN6_CHIP_EFFECT_FLAGS];
	ChipInfo ci;
	chip_info(id, &ci);
	if (!(flags & BN6_CHIP_SHOWS_POWER) || ci.power <= 0 || ci.power > 1000) return false;
	int add = xreg4_operator(id) ? 0 : OP.boost_atk;
	if (flags & BN6_CHIP_NAVI_FLAG) add += OP.boost_navi;
	*boosted = add > 0;
	snprintf(out, n, "%d", ci.power + add);
	return true;
}

/* Trim a chip name so pixfont fits inside `max_w` pixels with breathing room. */
static void fit_pix_name(char *name, int max_w) {
	size_t n = strlen(name);
	while (n > 1 && pixfont_width(name, 1) > max_w) name[--n] = 0;
}

/* Simple content inside a class-coded cartridge: vertically centered mixed-case
 * chip name on the left, yellow code top-right, and impact/damage bottom-right
 * (glowing gold when an armed Atk+/Navi+ modifier applies). */
static void draw_slot_simple(int sx, int sy, int id, int code, bool ready, bool charged) {
	char raw[ROM_NAME] = "", name[SLOT_NAME], pwr[12] = "";
	bool boosted = false;
	bool has_pwr = format_power(id, pwr, sizeof pwr, &boosted);
	int right_w = has_pwr ? minifont_width(pwr, 1) : 5;
	if (right_w < 7) right_w = 7;
	chips_name(id, raw, sizeof raw);
	expand_chip_name(raw, name);
	fit_pix_name(name, SLOT_W - 18 - right_w - 6);
	SDL_Color nc = ready ? WHITE : charged ? rgba(224, 232, 240, 255) : rgba(200, 216, 232, 255);
	pixfont_draw(sx + 18, sy + 4, name, nc, HUD_SHADE, PIXFONT_LEFT, 1);
	draw_code_badge(sx + SLOT_W - 12, sy + 2, code == 26 ? '*' : (char)('A' + code), ready ? CODE_YELLOW : CODE_DIM);
	if (has_pwr) {
		SDL_Color pc = boosted ? rgba(255, 236, 80, 255) :
			ready ? rgba(244, 248, 255, 255) : rgba(188, 204, 220, 255);
		mini_shadow(sx + SLOT_W - 5 - minifont_width(pwr, 1), sy + 9, pwr, pc, HUD_SHADE);
	}
}

/* Detailed 2-row content inside a class-coded cartridge (keeps draw_slot CCN low). */
typedef struct {
	int sx, sy, id, code, cls, cost, gauge;
	bool ready, charged, sel, flash;
} SlotInfo;

static void draw_slot_detailed(const SlotInfo *s) {
	const ClassStyle *st = &class_styles[s->cls];
	char raw[ROM_NAME] = "", name[SLOT_NAME], pwr[12] = "";
	chips_name(s->id, raw, sizeof raw);
	expand_chip_name(raw, name);
	SDL_Color nc = s->ready ? WHITE : s->charged ? rgba(224, 232, 240, 255) : rgba(196, 212, 228, 255);
	draw_chip_name(s->sx + 18, s->sy + 2, name, 46, nc, HUD_SHADE);
	draw_code_badge(s->sx + SLOT_W - 12, s->sy + 2, s->code == 26 ? '*' : (char)('A' + s->code), s->ready ? CODE_YELLOW : CODE_DIM);

	const uint8_t *rec = chips_record(s->id);
	draw_elem_glyph(rec ? rec[BN6_CHIP_ELEMENT] : 10, s->sx + 18, s->sy + 9, s->ready || s->sel);

	bool boosted = false;
	if (format_power(s->id, pwr, sizeof pwr, &boosted)) {
		SDL_Color pc = boosted ? rgba(255, 236, 80, 255) :
			s->ready ? rgba(244, 248, 255, 255) : rgba(188, 204, 220, 255);
		mini_shadow(s->sx + 25, s->sy + 9, pwr, pc, HUD_SHADE);
	}
	draw_rank_badge(s->sx + 43, s->sy + 9, s->cls, st, s->ready || s->sel);
	draw_cost_cells(s->sx + SLOT_W - 3, s->sy + 9, s->cost, s->gauge, st, s->flash);
}

/* Single Battle Chip cartridge in the bottom 3-slot dock. */
static void draw_slot(int x0, int y0, int i, int gauge) {
	bool sel = i == OP.cursor;
	int sx = x0 + SLOT_X0 + i * (SLOT_W + SLOT_GAP);
	int sy = y0 + BAR_Y - (sel ? 1 : 0);
	uint16_t entry = OP.slot[i];
	int cost = op_slot_cost(i);
	bool charged = entry != 0xFFFF && gauge >= cost;
	bool ready = charged && OP.pending_chip == 0xFFFF;
	bool flash = OP.flash_t > 0 && (OP.flash_slot == i || OP.flash_slot < 0);
	int id = entry != 0xFFFF ? (int)chip_entry_id(entry) : 0;
	int cls = entry != 0xFFFF ? chip_class_of(id, OP.pa_id > 0) : OP_CLS_STD;
	bool simple = realop_hud_simple();
	int fill_w = simple ? (entry != 0xFFFF && cost > 0 ? (gauge * (SLOT_W - 19)) / cost : 0) : -1;
	CartDraw cd = { .sx = sx, .sy = sy, .cls = cls, .fill_w = fill_w, .ready = ready, .flash = flash };
	draw_cartridge(&cd);
	if (entry == 0xFFFF) {
		mini_shadow(sx + 40, sy + 6, "---", rgba(140, 160, 184, 220), HUD_SHADE);
	} else {
		draw_chip_icon(id, sx + 1, sy);
		int code = (int)chip_entry_code(entry);
		if (simple) {
			draw_slot_simple(sx, sy, id, code, ready, charged);
		} else {
			SlotInfo si = { sx, sy, id, code, cls, cost, gauge, ready, charged, sel, flash };
			draw_slot_detailed(&si);
		}
	}
	if (sel) look_corners(sx - 1, sy - 1, SLOT_W + 2, BAR_H + 2);
}

/* Glowing golden link bridges fusing all 3 cartridges when a Program Advance is assembled. */
static void draw_pa_links(int x0, int y0, int gauge) {
	if (OP.pa_id <= 0) return;
	bool ready = gauge >= OP_COST_BIG;
	SDL_Color hi = ready ? rgba(255, 248, 168, 255) : rgba(216, 176, 80, 255);
	SDL_Color mid = ready ? rgba(240, 168, 24, 255) : rgba(164, 108, 24, 255);
	for (int i = 0; i < OP_SLOTS - 1; ++i) {
		int gx = x0 + SLOT_X0 + (i + 1) * SLOT_W + i * SLOT_GAP;
		int gy = y0 + BAR_Y + 5;
		fill_rect(gx, gy, SLOT_GAP, 6, HUD_OUTLINE);
		fill_rect(gx, gy + 1, SLOT_GAP, 1, hi);
		fill_rect(gx, gy + 2, SLOT_GAP, 2, mid);
		fill_rect(gx, gy + 4, SLOT_GAP, 1, hi);
	}
}

/* Gold P.A. banner above the 3-chip dock showing the assembled Program Advance & damage. */
static void draw_pa_banner(int x0, int y0, int gauge) {
	if (OP.pa_id <= 0) return;
	char name[ROM_NAME] = "", line[48];
	chips_name(OP.pa_id, name, sizeof name);
	ChipInfo ci;
	chip_info(OP.pa_id, &ci);
	int dmg = ci.power > 0 && ci.power <= 1000 ? ci.power + OP.boost_atk : 0;
	if (dmg > 0) snprintf(line, sizeof line, gauge >= OP_COST_BIG ? "P.A. %s %d!" : "P.A. %s %d", name, dmg);
	else snprintf(line, sizeof line, gauge >= OP_COST_BIG ? "P.A. %s!" : "P.A. %s", name);
	int w = look_text_width(line) + 16;
	int bx = x0 + (240 - w) / 2, by = y0 + BAR_Y - 17;
	fill_rect(bx + 2, by, w - 4, 14, HUD_OUTLINE);
	fill_rect(bx + 1, by + 1, w - 2, 12, HUD_OUTLINE);
	fill_rect(bx, by + 2, w, 10, HUD_OUTLINE);
	fill_rect(bx + 2, by + 1, w - 4, 12, LOOK_GOLD);
	fill_rect(bx + 1, by + 2, w - 2, 10, LOOK_GOLD);
	fill_rect(bx + 2, by + 2, w - 4, 5, rgba(168, 96, 12, 245));
	fill_rect(bx + 2, by + 7, w - 4, 5, rgba(120, 64, 8, 245));
	look_text(bx + w / 2, by + 1, line, CODE_YELLOW, HUD_SHADE, TEXT_CENTER);
}

static void draw_dock(int x0, int y0, int gauge) {
	draw_pa_links(x0, y0, gauge);
	for (int i = 0; i < OP_SLOTS; ++i) draw_slot(x0, y0, i, gauge);
}

/* Only the visible charge matters. Detailed shows four pixels per
 * quarter, the first one lit as soon as the quarter starts filling. */
static int charge_step(int gauge, bool simple) {
	if (!simple) return gauge / (OP_COST_MOD / 4) * 2 + (gauge % OP_COST_MOD != 0);
	/* Each width grows monotonically, so their sum changes whenever
	 * any bar gains a pixel or reaches its cost. */
	int total = 0;
	for (int i = 0; i < OP_SLOTS; ++i) {
		int cost = op_slot_cost(i);
		total += gauge >= cost ? SLOT_W - 19 : gauge * (SLOT_W - 19) / cost;
	}
	return total;
}

/* SDL's software renderer on the New 3DS otherwise paints hundreds of
 * one-pixel letters and emblems on every frame. Reuse one 240x18 dock
 * until a slot, meter or highlight changes. Keep the translucent shadow
 * on the live picture. A renderer without targets draws as before. */
static bool dock_cached(int x, int y, int gauge) {
	static SDL_Texture *tex;
	static int lost;
	static unsigned gen;
	bool simple = realop_hud_simple();
	int key[] = { OP.slot[0], OP.slot[1], OP.slot[2], OP.cursor, OP.pa_id,
		OP.boost_atk, OP.boost_navi, OP.pending_chip, OP.flash_t > 0, OP.flash_slot,
		simple, charge_step(gauge, simple) };
	static int last[sizeof key / sizeof key[0]];
	unsigned colour = lcd_canvas_gen();
	if (lost != P.textures_lost) { tex = NULL; lost = P.textures_lost; }
	if (!tex || gen != colour || memcmp(last, key, sizeof key)) {
		SDL_Texture *was = SDL_GetRenderTarget(P.renderer);
		if (!tex) tex = SDL_CreateTexture(P.renderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_TARGET, CORE_W, BAR_H + 2);
		if (!tex) return false;
		if (SDL_SetRenderTarget(P.renderer, tex)) {
			SDL_DestroyTexture(tex);
			tex = NULL;
			return false;
		}
		SDL_SetRenderDrawColor(P.renderer, 0, 0, 0, 0);
		SDL_RenderClear(P.renderer);
		draw_dock(0, 2 - BAR_Y, gauge);
		SDL_SetRenderTarget(P.renderer, was);
		SDL_SetTextureBlendMode(tex, SDL_BLENDMODE_BLEND);
		memcpy(last, key, sizeof key);
		gen = colour;
	}
	SDL_Rect dst = { x, y + BAR_Y - 2, CORE_W, BAR_H + 2 };
	return SDL_RenderCopy(P.renderer, tex, NULL, &dst) == 0;
}

void director_draw_op_battle(void) {
	if (!OP.hud_front) return;
	int x0 = P.core_x, y0 = P.core_y;
	int gauge = OP.hud_gauge;
	draw_col_bracket(x0, y0);
	draw_gauge_ticks(x0, y0);
	draw_top_status(x0, y0);
	int sx = x0 + SLOT_X0 + OP.cursor * (SLOT_W + SLOT_GAP);
	fill_rect(sx + 2, y0 + BAR_Y + BAR_H - 1, SLOT_W - 4, 1, rgba(12, 16, 28, 220));
	if (!dock_cached(x0, y0, gauge)) draw_dock(x0, y0, gauge);
	draw_pa_banner(x0, y0, gauge);
}
