/* op_battle_draw.h. Operation Battle HUD drawn over BN6's 240x160 battle frame
 * using BN6's own ROM assets: HP box tiles & digits (BN6_HUD_HP_BOX) for the
 * deck counter, gold battle damage digits for modifier boosts, 14x14 ROM chip
 * icons, and BN6's proportional ROM font (look_text / text_draw) inside
 * MMBN-styled rounded chip pills below row 3 (docs/game/real-op.md). */
#include "op_battle_draw.h"

#include <stdio.h>
#include <string.h>

#include "bn6.h"
#include "bn6_battle_loop.h"
#include "bn6_chips.h"
#include "bn6_panels.h"
#include "bytes.h"
#include "chip_entry.h"
#include "chips.h"
#include "data.h"
#include "director_state.h"
#include "emu.h"
#include "gfx.h"
#include "op_battle_state.h"
#include "pet_look.h"
#include "platform.h"
#include "rom.h"

/* Bottom action bar: sits cleanly below BN6's 3-row grid (row 3 lip ends at
 * y = 142) with a 3px cybernet background margin like BN4.5/BN5 Operation Battle. */
#define BAR_Y       145
#define BAR_H       14
#define SLOT_W      78      /* 3 x 78 + 2 x 2 = 238px, centred in 240px */
#define SLOT_GAP    2
#define SLOT_X0     1
#define FIELD_TOP   72
#define PANEL_W     40
#define PANEL_H     24

#define CODE_YELLOW rgba(255, 231, 0, 255)
#define HUD_OUTLINE rgba(32, 40, 56, 255)
#define HUD_SHADE   rgba(24, 32, 64, 255)
#define HUD_SLATE   rgba(56, 80, 104, 255)
#define HUD_SLATE_D rgba(36, 54, 74, 255)

/* Frontmost owned column for the spatial column bracket. */
static int hud_target_col(void) {
	int f = 1;
	for (int x = 1; x <= 6; ++x)
		for (int y = 1; y <= 3; ++y) {
			uint32_t p = BN6_FIELD_PANELS + (uint32_t)(y * BN6_FIELD_COLUMNS + x) * BN6_PANEL_SIZE;
			if (emu_read8(p + BN6_PANEL_ALLIANCE) == 0 && emu_read8(p + BN6_PANEL_TYPE) > BN6_PANEL_HOLE && x > f) f = x;
		}
	if (OP.col_order == OP_COL_BACK) return 1;
	if (OP.col_order == OP_COL_FRONT) return f;
	return f >= 2 ? (f > 3 ? f - 1 : 2) : 1;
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
	int col = hud_target_col();
	int px = x0 + (col - 1) * PANEL_W;
	int py = y0 + FIELD_TOP + 3 * PANEL_H - 5;
	Uint8 a = OP.col_flash > 0 ? 245 : 165;
	SDL_Color c = OP.col_order == OP_COL_FRONT ? rgba(255, 192, 32, a) :
		OP.col_order == OP_COL_BACK ? rgba(107, 222, 255, a) : rgba(74, 231, 115, a);
	fill_rect(px + 4, py + 1, PANEL_W - 8, 2, c);
	fill_rect(px + 4, py - 1, 2, 2, c);
	fill_rect(px + PANEL_W - 6, py - 1, 2, 2, c);
}

/* 50% (Standard) and 25% (Mod/Cycle) threshold ticks on BN6's Custom Gauge. */
static void draw_gauge_ticks(int x0, int y0) {
	fill_rect(x0 + 84, y0 + 10, 1, 4, rgba(255, 255, 255, 110));
	fill_rect(x0 + 120, y0 + 8, 1, 7, rgba(255, 255, 255, 210));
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
static void draw_top_status(int x0, int y0) {
	int rem = OP.deck_len - OP.deck_pos;
	if (rem < 0) rem = 0;
	if (rem > 99) rem = 99;
	/* Mirror MegaMan's top-left HP box at top-right: [left cap][tens][ones][right cap] */
	int bank = rem <= 5 ? 2 : 0;
	int bx = x0 + 206, by = y0;
	hud_tile1x2(BN6_HUD_HP_CAP_TILE, bank, bx, by, 0);
	hud_tile1x2(rem >= 10 ? (rem / 10) * 2 : BN6_HUD_HP_BLANK_TILE, bank, bx + 8, by, 0);
	hud_tile1x2((rem % 10) * 2, bank, bx + 16, by, 0);
	hud_tile1x2(BN6_HUD_HP_CAP_TILE, bank, bx + 24, by, 1);

	/* Fixed-width stance frame (y = 17..30, aligned with MegaMan's Emotion Window) */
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

	/* Armed modifier chip boost (+10/+30/+20) in BN6's real gold battle digits */
	int boost = OP.boost_atk + OP.boost_navi;
	if (boost > 0) draw_gold_boost(x0 + 237, y0 + 32, boost);
}

typedef struct {
	int sx, sy, w, h, fill_w;
	bool sel, ready, pa, flash;
} CapsuleDraw;

/* Rounded MMBN beveled metallic pill (matches BN4.5/BN5 Operation Battle
 * chip tabs and BN6's HP/Custom Gauge palette). */
static void draw_capsule(const CapsuleDraw *c) {
	int sx = c->sx, sy = c->sy, w = c->w, h = c->h, mid = (h - 4) / 2;
	SDL_Color hi = c->pa ? rgba(255, 248, 152, 255) : c->flash ? rgba(184, 248, 120, 255) :
		c->sel && c->ready ? rgba(255, 248, 152, 255) : c->ready ? rgba(152, 240, 248, 255) : rgba(132, 160, 184, 255);
	SDL_Color top = c->pa ? rgba(216, 136, 16, 250) : c->flash ? rgba(56, 176, 72, 250) :
		c->sel && c->ready ? rgba(216, 136, 16, 250) : c->ready ? rgba(32, 144, 216, 250) : HUD_SLATE;
	SDL_Color bot = c->pa ? rgba(156, 84, 8, 250) : c->flash ? rgba(32, 120, 48, 250) :
		c->sel && c->ready ? rgba(160, 84, 8, 250) : c->ready ? rgba(16, 92, 160, 250) : HUD_SLATE_D;
	SDL_Color lo = c->pa || (c->sel && c->ready) ? rgba(112, 56, 8, 255) :
		c->ready ? rgba(16, 64, 120, 255) : rgba(28, 42, 60, 255);
	/* Outer 1px outline with 2px-rounded pill corners */
	fill_rect(sx + 2, sy, w - 4, h, HUD_OUTLINE);
	fill_rect(sx + 1, sy + 1, w - 2, h - 2, HUD_OUTLINE);
	fill_rect(sx, sy + 2, w, h - 4, HUD_OUTLINE);
	/* Crisp top highlight + metallic 2-tone body + lower inner bevel */
	fill_rect(sx + 2, sy + 1, w - 4, 1, hi);
	fill_rect(sx + 1, sy + 2, w - 2, mid, top);
	fill_rect(sx + 1, sy + 2 + mid, w - 2, h - 4 - mid, bot);
	fill_rect(sx + 2, sy + h - 2, w - 4, 1, lo);
	/* Smooth in-body horizontal charge fill while charging toward chip cost */
	if (!c->ready && c->fill_w > 0) {
		int fw = c->fill_w > w - 4 ? w - 4 : c->fill_w;
		fill_rect(sx + 2, sy + 1, fw, 1, rgba(136, 224, 248, 255));
		fill_rect(sx + 2, sy + 2, fw, mid, rgba(44, 112, 168, 245));
		fill_rect(sx + 2, sy + 2 + mid, fw, h - 4 - mid, rgba(28, 76, 128, 245));
	}
	/* Active selection frame: BN6's orange/gold Custom Screen corner brackets */
	if (c->sel) look_corners(sx - 1, sy - 1, w + 2, h + 2);
}

/* Trim a chip name so BN6's proportional ROM font fits inside `max_w` pixels. */
static void fit_rom_name(char *name, int max_w) {
	size_t n = strlen(name);
	while (n > 1 && look_text_width(name) > max_w) name[--n] = 0;
}

/* Single chip capsule in the bottom 3-chip bar (100% BN6 ROM icon + font). */
static void draw_slot(int x0, int y0, int i, int gauge) {
	int sx = x0 + SLOT_X0 + i * (SLOT_W + SLOT_GAP), sy = y0 + BAR_Y;
	uint16_t entry = OP.slot[i];
	int cost = op_slot_cost(i);
	bool ready = entry != 0xFFFF && gauge >= cost && OP.pending_chip == 0xFFFF;
	int fill_w = (entry != 0xFFFF && cost > 0) ? (gauge * (SLOT_W - 4)) / cost : 0;
	if (fill_w > SLOT_W - 4) fill_w = SLOT_W - 4;
	CapsuleDraw cap = {
		.sx = sx, .sy = sy, .w = SLOT_W, .h = BAR_H, .fill_w = fill_w,
		.sel = i == OP.cursor, .ready = ready, .pa = OP.pa_id > 0,
		.flash = OP.flash_t > 0 && (OP.flash_slot == i || OP.flash_slot < 0),
	};
	draw_capsule(&cap);
	if (entry == 0xFFFF) {
		look_text(sx + SLOT_W / 2, sy + 1, "---", rgba(160, 180, 200, 220), HUD_SHADE, TEXT_CENTER);
		return;
	}
	int id = (int)chip_entry_id(entry), code = (int)chip_entry_code(entry);
	/* 14x14 ROM chip icon sits at +1..+14 inside its 16x16 tile block */
	draw_chip_icon(id, sx + 1, sy - 1);
	char name[16] = "";
	chips_name(id, name, sizeof name);
	char cb[2] = { code == 26 ? '*' : (char)('A' + code), 0 };
	int code_w = look_text_width(cb);
	fit_rom_name(name, SLOT_W - 16 - code_w - 2);
	SDL_Color nc = ready ? WHITE : rgba(208, 224, 240, 255);
	SDL_Color cc = ready ? CODE_YELLOW : rgba(216, 204, 136, 255);
	look_text(sx + 16, sy + 1, name, nc, HUD_SHADE, TEXT_LEFT);
	look_text(sx + SLOT_W - 2, sy + 1, cb, cc, HUD_SHADE, TEXT_RIGHT);
}

/* Gold P.A. banner in BN6's bold battle font above the 3-chip bar when ready. */
static void draw_pa_banner(int x0, int y0, int gauge) {
	if (OP.pa_id <= 0) return;
	char name[24] = "", line[40];
	chips_name(OP.pa_id, name, sizeof name);
	snprintf(line, sizeof line, gauge >= OP_COST_BIG ? "P.A. %s!" : "P.A. %s", name);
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

void director_draw_op_battle(void) {
	if (!op_battle_active()) return;
	int x0 = P.core_x, y0 = P.core_y;
	int gauge = emu_read16(BN6_CUSTOM_GAUGE);
	draw_col_bracket(x0, y0);
	draw_gauge_ticks(x0, y0);
	draw_top_status(x0, y0);
	for (int i = 0; i < OP_SLOTS; ++i) draw_slot(x0, y0, i, gauge);
	draw_pa_banner(x0, y0, gauge);
}
