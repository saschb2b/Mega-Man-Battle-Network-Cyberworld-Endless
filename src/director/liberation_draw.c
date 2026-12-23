/* A liberation's board drawn over the game (liberation.h): BN6 has no
 * board, so the drawing is ours (AGENTS.md). The dark panels are the
 * layer's own floor recoloured where it shows, pixel by pixel in the
 * frame (no Capcom picture kept: BN5's own board tiles, read from its ROM,
 * are a later stage's), the sprites and chat boxes left as they are: a
 * pixel in one of the sprites' colours, or under an open chat box, is not
 * the floor's. Where the floor lies comes from the map layer's scroll,
 * which follows MegaMan (BG1's: x + y and (y - x) / 2 of the world, as
 * docs/rom/liberation.md's row for BN6's camera says). With BN5's ROM the board
 * is BN5's own look (liberation_look.c), and the panel MegaMan faces is
 * outlined by BN5's own sprite, read from its ROM. The corner's phase, par
 * and Order Points, the banner and the command menu in BN6's PET look
 * (pet_look.h). Reads only: draws change nothing. */
#include "liberation.h"

#include <stdio.h>
#include <string.h>

#include "bn5_liberation.h"
#include "bn6_fields.h"
#include "cinema.h"
#include "director.h"
#include "director_state.h"
#include "emu.h"
#include "gfx.h"
#include "guardians.h"
#include "liberation_boxes.h"
#include "liberation_pick.h"
#include "liberation_pieces.h"
#include "liberation_roulette.h"
#include "liberation_state.h"
#include "liberation_team.h"
#include "liberation_words.h"
#include "netmap.h"
#include "pet_look.h"
#include "platform.h"
#include "rom.h"

/* The GBA's own registers and memory BN6's map is drawn by: the map's
 * first layer's scroll (BG1, its walkway floor: x + y and (y - x) / 2 of
 * the world at the picture's middle, mod 256: BN6 scrolls a screen map of
 * 32 by 32 tiles, and the scroll's ninth bit goes by the map's size and
 * place, 0 or 256 on either axis from layer to layer, read on nine dark
 * layers' captures) and the sprites' palettes */
#define GBA_BG1HOFS     0x04000014u
#define GBA_BG1VOFS     0x04000016u
#define GBA_BG_PALETTE  0x05000000u
#define GBA_OBJ_PALETTE 0x05000200u
#define BOX_TOP 96        /* a chat box's first row (scene_emu.c's TINT_BOX_TOP) */
#define CAM_X  120        /* where MegaMan's place shows, the scroll's own (calibrated on a capture) */
#define CAM_Y  80
#define OUTLINE_DOWN 6    /* the outline's origin below the panel's centre: on its look's diamond (8 down, the OBJs' 2 above it) */
#define POP_DOWN 6        /* an item's icon's origin below its panel's centre, its shadow on the look's diamond */

static struct {
	bool on;               /* the board shows */
	int cam_u, cam_v;      /* the camera: x + y and (y - x) / 2 of the world at the picture's middle */
	bool box;              /* a chat box open */
	bool look;             /* the board in BN5's own look (liberation_look.c) */
	int blink;             /* frames seen, for the faced panel's blink */
	uint8_t sprite[4096];  /* the sprites' colours, a bit each of BN6's 15-bit colours */
	uint8_t bg[4096];      /* ... and the backgrounds' */
	int fx, fy;            /* the panel MegaMan faces, -1 none */
	Anim outline;          /* ... outlined by BN5's own sprite, its ripple from the menu's opening */
	int out_x, out_y;      /* ... the panel it ripples on, -1 none */
	int out_t;             /* ... frames since */
	Anim pop[LIB_POPS];    /* the items' icons freed (LB.pop) */
	bool pop_on[LIB_POPS];
	Anim effect;           /* the Darkloids' phase's effect (LB.fx), */
	int effect_n;          /* ... the one begun last, -1 none */
	int hp[LIB_TEAM];           /* each teammate's HP, and where he stands in the world: MegaMan's are the game's, */
	int wx[LIB_TEAM], wy[LIB_TEAM];   /* ... read here, not as the team's HP is drawn (a read then waits for the next frame) */
} S;

/* (the state's words: the pixels the last picture recoloured, all and the
 * faced panel's; the drawing's own count, nothing of the game's) */
static int shown_dark, shown_faced;

static int describe_sprite(FILE *f, const char *name, const Anim *a) {
	if (a) fprintf(f, " %s%s", name, anim_shows(a) ? "" : ":blank");
	return a != NULL;
}

/* BN5's sprites over the board now: what a view of its cartridge lacks
 * reads as zeros, and draws nothing without a word (docs/rom/bn5-ds.md) */
static void describe_art(FILE *f) {
	static const char *const items[BN5_LIB_ITEM_KIND_COUNT] = { "heart", "key", "orderpoints", "zenny", "bugfrags", "chip" };
	int fx = LB.effect.sprite, n = 0;
	fputs("boardart", f);
	if (S.on) {
		n += describe_sprite(f, "outline", S.out_x >= 0 ? &S.outline : NULL);
		for (int i = 0; i < LIB_POPS; ++i) n += describe_sprite(f, items[LB.pop[i].kind % BN5_LIB_ITEM_KIND_COUNT], S.pop_on[i] ? &S.pop[i] : NULL);
		n += describe_sprite(f, fx == BN5_LIB_WARP_SPRITE ? "warp" : fx == BN5_LIB_FLAME_SPRITE ? "flame" : fx == BN5_LIB_HEAL_SPRITE ? "heal" : "blow",
			S.effect_n >= 0 ? &S.effect : NULL);
		n += describe_sprite(f, "roulette", lib_roulette_icon());
	}
	fputs(n ? "\n" : " none\n", f);
}

void lib_draw_describe(FILE *f) {
	fprintf(f, "darkshown %d\nfacedshown %d\n", shown_dark, shown_faced);
	describe_art(f);
	lib_boxes_describe(f);
}

/* (x mod 256, near `near`) */
static int unwrap(int v, int near) {
	int d = ((v - near) % 256 + 256 + 128) % 256 - 128;
	return near + d;
}

static Sprite *bn5_sprite(int index) {
	const XRom *x = &XR[XROM_BN5_DS_US];
	return x->data ? sprite_get_rom(x->data, x->layout->sprite_lists, BN5_LIB_SPRITE_LIST, index) : NULL;
}

/* BN5's outline of the faced panel (sprite list 7's, BN5_LIB_OUTLINE): its
 * ripple, while the command window is open over a panel to liberate */
static void see_outline(void) {
	int u = S.fx >= 0 ? lib_unit_at(S.fx, S.fy) : 0;
	bool free = u < 0 && (lib_liberable(&LB.b, S.fx, S.fy) || LB.b.kind[S.fy][S.fx] == LIB_BONUS);
	if (!S.look || S.fx < 0 || LB.step != LIB_STEP_MENU || !free) { S.out_x = S.out_y = -1; return; }
	if (S.fx != S.out_x || S.fy != S.out_y) { anim_play(&S.outline, bn5_sprite(BN5_LIB_OUTLINE), BN5_LIB_OUTLINE_RIPPLE); S.out_t = 0; }
	else if (++S.out_t > BN5_LIB_OUTLINE_DELAY) anim_update(&S.outline);
	S.out_x = S.fx;
	S.out_y = S.fy;
}

/* The items' icons over their freed panels: each kind's own sprite (its
 * index BN5_LIB_ITEM_KINDS' +5) */
static void see_pops(void) {
	const XRom *x = &XR[XROM_BN5_DS_US];
	for (int i = 0; i < LIB_POPS; ++i) {
		bool on = S.look && x->data && i < LB.npops;
		if (on) {
			Sprite *spr = bn5_sprite(x->data[BN5_LIB_ITEM_KINDS - 0x08000000u + 8u * (uint32_t)LB.pop[i].kind + BN5_LIB_ICON_OF]);
			if (!S.pop_on[i] || S.pop[i].spr != spr) anim_play(&S.pop[i], spr, 0);
			else anim_update(&S.pop[i]);
		}
		S.pop_on[i] = on;
	}
}

/* The Darkloids' phase's effect over the board (a guardian's warp, a
 * blow's), BN5's own sprite, from its first frame as each begins */
static void see_fx(void) {
	if (!S.look || LB.effect.sprite < 0) { S.effect_n = -1; return; }
	if (S.effect_n != LB.effect.n) anim_play(&S.effect, bn5_sprite(LB.effect.sprite), LB.effect.anim);
	else anim_update(&S.effect);
	S.effect_n = LB.effect.n;
}

void lib_see(void) {
	S.on = lib_on() && on_map() && director_arrived();
	if (!S.on) return;
	int px = bn6_player_x(), py = bn6_player_y();
	S.cam_u = unwrap(emu_read16(GBA_BG1HOFS) & 0xFF, px + py);
	S.cam_v = unwrap(emu_read16(GBA_BG1VOFS) & 0xFF, (py - px) / 2);
	/* (the camera's place while the board pans it: the picture's middle,
	 * which the scroll's wrap reads a half turn off far from MegaMan) */
	if (lib_camera_place(&px, &py)) { S.cam_u = px + py; S.cam_v = (py - px) / 2; }
	S.box = emu_read8(BN6_CHATBOX) != 0;
	S.look = lib_look_on();
	for (int k = 0; k < LB.b.team.n && k < LIB_TEAM; ++k) {
		S.hp[k] = lib_mate_hp(k);
		lib_mate_world(k, &S.wx[k], &S.wy[k]);
	}
	++S.blink;
	memset(S.sprite, 0, sizeof S.sprite);
	memset(S.bg, 0, sizeof S.bg);
	for (uint32_t i = 0; i < 256; ++i) {
		int c = emu_read16(GBA_OBJ_PALETTE + 2 * i) & 0x7FFF, b = emu_read16(GBA_BG_PALETTE + 2 * i) & 0x7FFF;
		S.sprite[c >> 3] |= (uint8_t)(1u << (c & 7));
		S.bg[b >> 3] |= (uint8_t)(1u << (b & 7));
	}
	S.fx = S.fy = -1;
	if (LB.step == LIB_STEP_MENU || (LB.step == LIB_STEP_MOVE && lib_faced_takes())) lib_faced(&S.fx, &S.fy);
	see_outline();
	see_pops();
	see_fx();
}

/* A dark panel's colour: the floor's, sunk into Nebula's purple */
static uint32_t recolour(uint32_t c, int kind, bool faced) {
	unsigned r = c & 0xFFu, g = c >> 8 & 0xFFu, b = c >> 16 & 0xFFu;
	switch (kind) {
	case LIB_DARK: case LIB_ITEM: r = ((r * 3u * 205u) >> 11) + 40u; g = ((g * 205u) >> 10) + 6u; b = ((b * 4u * 205u) >> 11) + 70u; break;
	case LIB_RING: case LIB_BOSS: r = ((r * 3u * 205u) >> 11) + 92u; g = ((g * 342u) >> 11) + 4u; b = ((b * 3u * 205u) >> 11) + 60u; break;
	case LIB_HOLE: r = ((r * 342u) >> 11) + 18u; g = (g * 205u) >> 11; b = ((b * 205u) >> 10) + 34u; break;
	case LIB_BONUS: r = (r >> 1) + 120u; g = (g >> 1) + 100u; b >>= 2; break;
	case LIB_TRAP: r = ((r * 3u * 205u) >> 11) + 120u; g = ((g * 205u) >> 10) + 20u; b = ((b * 3u * 205u) >> 11) + 40u; break;
	case LIB_BAR: r = ((r * 342u) >> 10) + 110u; g = ((g * 342u) >> 10) + 110u; b = ((b * 342u) >> 10) + 130u; break;
	default: break;
	}
	if (faced) { r = (r + 255u) >> 1; g = (g + 230u) >> 1; b = (b + 120u) >> 1; }
	if (kind < 0) { r = (r + 3u * 255u) >> 2; g >>= 2; b >>= 2; }   /* (a unit's reach, lit as BN5 lights it red) */
	return (c & 0xFF000000u) | (b > 255u ? 255u : b) << 16 | (g > 255u ? 255u : g) << 8 | (r > 255u ? 255u : r);
}

static int colour15(uint32_t c) { return (int)((c & 0xFF) >> 3 | (c >> 11 & 0x1F) << 5 | (c >> 19 & 0x1F) << 10); }

static bool sprite_colour(uint32_t c) {
	int k = colour15(c);
	return S.sprite[k >> 3] >> (k & 7) & 1;
}

/* ... one of the sprites' the backgrounds have none of */
static bool sprite_only(uint32_t c) {
	int k = colour15(c);
	return sprite_colour(c) && !(S.bg[k >> 3] >> (k & 7) & 1);
}

static uint32_t mix(uint32_t a, uint32_t b, int w) {
	uint32_t c = a & 0xFF000000u;
	for (int s = 0; s < 24; s += 8) c |= (((a >> s & 0xFF) * (uint32_t)w + (b >> s & 0xFF) * (uint32_t)(16 - w)) / 16) << s;
	return c;
}

/* A guardian rising on its DarkHole as BN5 shows it (BN5_LIB_RETURN_RISE):
 * its sprite in OBJ mosaic, blocks of size + 1 pixels from the screen's
 * corner each its first pixel's colour, fading in as it sharpens. Ours
 * over the frame's pixels about him: a sprite's told by its colours (the
 * sprites' that no background has), the floor under a block its first
 * floor pixel's */
static void rise_mosaic(void) {
	int u = LB.rise_unit, m = LB.rise_mosaic + 1, w = 16 - LB.rise_mosaic;
	if (!S.on || u < 0 || LB.rise_mosaic <= 0) return;
	uint32_t *px = emu_picture_pixels();
	int sx = LB.ux[u] + LB.uy[u] - S.cam_u + CAM_X, sy = (LB.uy[u] - LB.ux[u]) / 2 - S.cam_v + CAM_Y;
	int x0 = sx - 32 < 0 ? 0 : (sx - 32) / m * m, y0 = sy - 56 < 0 ? 0 : (sy - 56) / m * m;
	for (int by = y0; by < sy + 16 && by < EMU_H; by += m)
		for (int bx = x0; bx < sx + 32 && bx < EMU_W; bx += m) {
			uint32_t first = px[by * EMU_W + bx], floor = first;
			bool solid = sprite_only(first), found = !solid;
			for (int y = by; y < by + m && y < EMU_H && !found; ++y)
				for (int x = bx; x < bx + m && x < EMU_W && !found; ++x)
					if (!sprite_only(px[y * EMU_W + x])) { floor = px[y * EMU_W + x]; found = true; }
			for (int y = by; y < by + m && y < EMU_H; ++y)
				for (int x = bx; x < bx + m && x < EMU_W; ++x)
					if (solid || sprite_only(px[y * EMU_W + x])) px[y * EMU_W + x] = solid ? mix(first, floor, w) : floor;
		}
}

void director_tint_board(void) {
	rise_mosaic();
	shown_dark = shown_faced = 0;
	if (!S.on || S.look) return;
	uint32_t *px = emu_picture_pixels();
	for (int y = 0; y < (S.box ? BOX_TOP : EMU_H); ++y)
		for (int x = 0; x < EMU_W; ++x) {
			uint32_t c = px[y * EMU_W + x];
			/* (the backdrop's layer, and the sprites) */
			if ((c >> 24) == 0xF8 || sprite_colour(c)) continue;
			int u = x - CAM_X + S.cam_u, v = 2 * (y - CAM_Y + S.cam_v), gx, gy;
			if (!netmap_panel((u - v) / 2, (u + v) / 2, &gx, &gy) || gx < 0 || gy < 0 || gx >= MAP_W || gy >= MAP_H) continue;
			int k = LB.b.kind[gy][gx];
			bool faced = gx == S.fx && gy == S.fy;
			if (LB.reach_lit && LB.reach[gy][gx] && k != LIB_VOID && !S.look) { px[y * EMU_W + x] = recolour(c, -1, false); continue; }
			/* (BN5's own look, where it lies on the board: only the faced panel's light) */
			if (k == LIB_VOID || (!faced && (k == LIB_CLEAN || S.look))) continue;
			px[y * EMU_W + x] = recolour(c, k, faced);
			++shown_dark;
			shown_faced += faced;
		}
}

/* The corner: the phase against the par, and the Order Points as pips,
 * its box as wide as its words (liberation_boxes.c) */
static void corner_box(char phase[24], char par[24], LibBox *o) {
	snprintf(phase, 24, "%s %d", lib_label_phase, LB.phase);
	snprintf(par, 24, "%s %d", lib_label_par, LB.b.par);
	lib_corner_box(phase, par, lib_label_op, LIB_OP_MAX, EMU_W - 4, 4, o);
}

int director_board_corner(void) {
	if (!S.on) return EMU_W;
	if (S.look && lib_pieces_on()) return LIB_GAUGE_X;
	char phase[24], par[24];
	LibBox o;
	corner_box(phase, par, &o);
	return o.box.x;
}

static void draw_corner(void) {
	char phase[24], par[24];
	LibBox o;
	corner_box(phase, par, &o);
	look_box(P.core_x + o.box.x, P.core_y + o.box.y, o.box.w, o.box.h, LOOK_NAVY);
	int x = P.core_x, y = P.core_y;
	look_caps(x + o.words[0].x, y + o.words[0].y, phase, LB.phase > LB.b.par ? LOOK_ORANGE : LOOK_TEXT, LOOK_SHADE);
	look_caps(x + o.words[1].x, y + o.words[1].y, par, LOOK_GOLD, LOOK_SHADE);
	look_caps(x + o.words[2].x, y + o.words[2].y, lib_label_op, LOOK_TEXT, LOOK_SHADE);
	for (int i = 0; i < LIB_OP_MAX; ++i)
		fill_rect(x + o.words[3].x + i * LIB_PIP_STEP, y + o.words[3].y, LIB_PIP_STEP - 2, LOOK_CAPS_H, i < LB.op ? LOOK_GOLD : LOOK_NAVY_LO);
}

static void draw_banner(void) {
	int w = 150, x = P.core_x + (EMU_W - w) / 2, y = P.core_y + 52;
	int t = LB.banner_t, slide = t < 8 ? (8 - t) * 20 : 0;
	look_band(x - slide, y, w, LB.enemy_banner ? lib_label_enemy_phase : lib_label_player_phase);
	char s[32];
	snprintf(s, sizeof s, "%s %d   %s %d", lib_label_phase, LB.phase, lib_label_par, LB.b.par);
	SDL_Rect f = look_box(x + 16 + slide, y + LOOK_BAND_H + 2, w - 32, 11, LOOK_NAVY);
	look_caps(f.x + (f.w - look_caps_width(s)) / 2, f.y + 2, s, LOOK_TEXT, LOOK_SHADE);
}

/* What MegaMan faces, for the menu's top line */
static void faced_label(char *s, size_t n) {
	int fx, fy;
	lib_faced(&fx, &fy);
	int u = lib_unit_at(fx, fy);
	if (u == 0) snprintf(s, n, "%s", guardian(LB.darkloid)->name);
	else if (u > 0) snprintf(s, n, "%s", lib_unit_name(LB.b.unit[u].kind));
	else if (fx >= 0 && fy >= 0 && fx < MAP_W && fy < MAP_H) snprintf(s, n, "%s", lib_faced_label(LB.b.kind[fy][fx]));
	else s[0] = 0;
}

static int menu_lines(const char **lines, bool *can, int *cursor);

/* The PET look's command menu, as wide and tall as its words
 * (liberation_boxes.c): its band, the label of what MegaMan faces, the
 * commands; the box under it (o) */
static void draw_menu(LibBox *o) {
	char s[40];
	faced_label(s, sizeof s);
	const char *lines[LIB_CMDS];
	bool can[LIB_CMDS];
	int cursor = 0, n = menu_lines(lines, can, &cursor);
	lib_menu_box(s, lines, n, EMU_W - LIB_MENU_RIGHT, LIB_MENU_Y, o);
	int x = P.core_x + o->box.x, y = P.core_y + o->box.y;
	look_band(x, y, o->box.w, lib_label_menu);
	look_window(x, y + LOOK_BAND_H, o->box.w, o->box.h - LOOK_BAND_H, 0, false);
	look_caps(P.core_x + o->words[0].x, P.core_y + o->words[0].y, s, LOOK_GOLD, LOOK_SHADE);
	for (int c = 0; c < n; ++c) {
		const SDL_Rect *at = &o->words[1 + c];
		look_text(P.core_x + at->x, P.core_y + at->y, lines[c], can[c] ? LOOK_TEXT : LOOK_DIM, LOOK_SHADE, TEXT_LEFT);
		if (c == cursor) look_cursor(P.core_x + o->field.x + LIB_MENU_CURSOR_X, P.core_y + at->y + 1);
	}
}

/* The panel MegaMan faces, outlined as BN5's board outlines it */
static void draw_faced(void) {
	if (S.out_x < 0 || S.out_t < BN5_LIB_OUTLINE_DELAY) return;
	int wx, wy;
	netmap_world(S.out_x, S.out_y, &wx, &wy);
	anim_draw(&S.outline, P.core_x + wx + wy - S.cam_u + CAM_X, P.core_y + (wy - wx) / 2 - S.cam_v + CAM_Y + OUTLINE_DOWN, false, 0, 0);
}

/* The items freed, popped over their panels as BN5's: up 8, then down 2 */
static void draw_pops(void) {
	for (int i = 0; i < LIB_POPS; ++i) {
		if (!S.pop_on[i]) continue;
		int wx, wy, t = LB.pop[i].t, lift = t < BN5_LIB_ICON_POP ? 0 : t < BN5_LIB_ICON_POP + 5 ? 8 : 6;
		netmap_world(LB.pop[i].x, LB.pop[i].y, &wx, &wy);
		anim_draw(&S.pop[i], P.core_x + wx + wy - S.cam_u + CAM_X, P.core_y + (wy - wx) / 2 - S.cam_v + CAM_Y + POP_DOWN - lift, false, 0, 0);
	}
}

/* The Darkloids' phase's effect at its world place, BN5's sprite's own
 * origin, `up` over it; shaken with the picture, as BN5's world's OBJs are */
static void draw_fx(void) {
	if (S.effect_n < 0 || LB.effect.sprite < 0) return;
	int dx, dy;
	cinema_offset(&dx, &dy);
	anim_draw(&S.effect, P.core_x + dx + LB.effect.x + LB.effect.y - S.cam_u + CAM_X, P.core_y + dy + (LB.effect.y - LB.effect.x) / 2 - S.cam_v + CAM_Y - LB.effect.up,
		false, LB.effect.pal, 0);
}

/* The harm of a blow over each Navi it hurt, as BN5 shows a Navi's (its
 * yellow digits) */
static void draw_harm(void) {
	if (!LB.harm || !S.look) return;
	for (int k = 0; k < LB.b.team.n; ++k) {
		if (k >= LIB_TEAM || !(LB.harm_mates >> k & 1)) continue;
		int wx = S.wx[k], wy = S.wy[k], dx, dy;
		cinema_offset(&dx, &dy);
		lib_piece_harm(LB.harm, wx + wy - S.cam_u + CAM_X + dx, (wy - wx) / 2 - S.cam_v + CAM_Y + dy);
	}
}

/* Each unit's HP under it as BN5 shows a unit's not in play (its white
 * digits, their top this far under its place on the floor: BN5 lays a
 * unit's OBJs 82 down from its camera's, its floor 80), while it stands on
 * the board (under a chat box, none of it shows: director_draw_board) */
#define HP_DOWN 2

static void draw_hp(void) {
	if (!S.look) return;
	for (int u = 0; u < LB.b.nunits; ++u)
		if (LB.hp_max[u] && !LB.b.unit[u].gone && !LB.hidden[u])
			lib_piece_hp(LB.hp_shown[u], LB.ux[u] + LB.uy[u] - S.cam_u + CAM_X, (LB.uy[u] - LB.ux[u]) / 2 - S.cam_v + CAM_Y + HP_DOWN);
}

/* The team's HP as BN5's board shows it: the Navi in play's in the box at
 * the top left, each other's under him (romlab, mission 2); in the
 * Darkloids' phase none is in play, so every Navi's is under him */
static void draw_team_hp(void) {
	bool theirs = lib_megaman_hp_shown();
	int in_play = lib_in_play();
	if (!theirs && in_play >= 0 && in_play < LIB_TEAM) lib_piece_hp_box(S.hp[in_play]);
	for (int k = 0; k < LB.b.team.n && k < LIB_TEAM; ++k) {
		if ((!theirs && k == in_play) || LB.b.mate[k].out) continue;
		int wx = S.wx[k], wy = S.wy[k];
		lib_piece_hp(S.hp[k], wx + wy - S.cam_u + CAM_X, (wy - wx) / 2 - S.cam_v + CAM_Y - BN5_LIB_HP_DOWN);
	}
}

/* The menu's lines: Liberation, the Navi in play's command (none for
 * KnightMan, whose StoneBody is always on), Pass; into lines and can, and
 * the cursor's line; how many */
static int menu_lines(const char **lines, bool *can, int *cursor) {
	int command = lib_mate_command(lib_in_play()), n = 0;
	for (int c = 0; c < LIB_CMDS; ++c) {
		if (c == LIB_CMD_LONGSWRD && command == LIB_DO_NONE) continue;
		if (c == LB.menu) *cursor = n;
		can[n] = LB.can[c];
		lines[n++] = lib_command_label(c, command);
	}
	return n;
}

/* The command window as BN5's, its lines BN5's commands */
static void draw_window(void) {
	const char *lines[LIB_CMDS];
	bool can[LIB_CMDS];
	int cursor = 0, n = menu_lines(lines, can, &cursor);
	lib_piece_window(lines, can, n, cursor);
}

void director_draw_board(void) {
	if (!S.on) return;
	/* (BN5's own pieces where its ROM is there, else the PET's look) */
	bool bn5 = S.look && lib_pieces_on();
	/* (what stands on the board stays in the game's picture, a unit's HP
	 * at its edge never out in the screen's border, and goes under an open
	 * chat box, as BN6's own sprites do: an item freed at MegaMan's feet
	 * popped over the line that names it, its shadow over the words) */
	SDL_Rect within = { P.core_x, P.core_y, EMU_W, S.box ? BOX_TOP : EMU_H };
	gfx_clip(&within);
	draw_faced();
	draw_pops();
	draw_hp();
	draw_fx();
	if (bn5) draw_team_hp();
	draw_harm();
	gfx_clip(NULL);
	if (bn5) lib_piece_gauge(LB.op);
	else draw_corner();
	/* (L held, as BN5's map view: the phase and its target, its keys) */
	if (bn5 && lib_viewing()) lib_piece_phases(LB.phase, LB.b.par, S.blink);
	if (LB.step == LIB_STEP_BANNER) {
		if (bn5 && lib_piece_banner_frames()) lib_piece_phase_banner(LB.enemy_banner, LB.phase, LB.banner_t);
		else draw_banner();
	}
	/* (the board won: BN5's SUCCESS! in the same band) */
	if (bn5 && LB.step == LIB_STEP_CLEAR) lib_piece_clear_banner(LB.banner_t - BN5_LIB_CLEAR_BAND);
	if (bn5 && LB.cheer && LB.cheer_t >= LIB_CHEER_WAIT) lib_piece_cheer(LB.cheer, LB.cheer_t - LIB_CHEER_WAIT);
	if (LB.step == LIB_STEP_MENU) {
		/* (what the battle stakes: under the menu, or with BN5's window at
		 * the top left under the HP box, clear of the Navi in play, whom
		 * BN6's camera holds at the picture's middle: above BN5's window it
		 * stood over him) */
		if (bn5) {
			draw_window();
			lib_stakes_draw(true, LIB_STAKES_X, LIB_STAKES_Y, true);
		} else {
			LibBox menu;
			draw_menu(&menu);
			lib_stakes_draw(false, menu.box.x + menu.box.w, menu.box.y + menu.box.h + LIB_MENU_GAP, false);
		}
	}
	/* (a BonusPanel's flashes and roulette, over everything as BN5's) */
	if (bn5) lib_roulette_draw();
	/* (the team picked on arrival: the PET's screen over the board) */
	if (LB.step == LIB_STEP_PICK) lib_pick_draw();
}
