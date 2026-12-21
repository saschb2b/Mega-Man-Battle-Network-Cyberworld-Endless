/* A short trip to the host's own playground. The core stays on the
 * last frame in the cafe. Read BN6's map, panels and battle skies
 * from the player's game in the same way as the Den and the title. */
#include "cafe_game.h"

#include <stdlib.h>
#include <string.h>
#include "area_src.h"
#include "backdrop.h"
#include "barista.h"
#include "bn6.h"
#include "bn6_panels.h"
#include "controls_prompt.h"
#include "converter.h"
#include "director.h"
#include "gfx.h"
#include "hp_tiles.h"
#include "lcd_canvas.h"
#include "pet_look.h"
#include "platform.h"
#include "rom.h"
#include "text.h"

typedef struct {
	Backdrop sky;
	SDL_Texture *texture;
	int lost;
	unsigned generation;
	uint32_t pixel[240 * 160];
	uint32_t course[];
} Scenery;
static Scenery *scene;

void cafe_scene_end(void) {
	if (!scene) return;
	if (scene->texture && scene->lost == P.textures_lost) SDL_DestroyTexture(scene->texture);
	free(scene);
	scene = NULL;
}

/* Rush Order opens in AsterLand. The shift faces the cafe hatch. */
static bool storefront(uint32_t *p, bool counter) {
	if (counter) return cafe_counter_view(p);
	AreaSrc a = { 0 };
	if (!area_src_load(1, 4, &a)) return false;
	/* Face AsterLand's wall displays from the till. Undo the
	 * two-to-one slope of the LCDs and the endcap marked SALE. */
	for (int y = 0; y < 58; ++y)
		for (int x = 0; x < 240; ++x) {
			int u = x < 160 ? x / 2 : (x - 160) / 2;
			int v = (x < 160 ? 154 : 185) + y / 2 - u / 2;
			u += x < 160 ? 169 : 367;
			uint32_t c = area_src_px(&a, v * 8 * a.tw + u);
			p[y * 240 + x] = c ? c : 0xFF355D83u;
		}
	area_src_free(&a);
	return true;
}

static bool background(const CafeGame *g) {
	if (scene && (scene->lost != P.textures_lost || scene->generation != lcd_canvas_gen())) cafe_scene_end();
	bool init = !scene, room = g->who == FRIEND_TAB || g->who == CAFE_BARISTA;
	if (init) {
		static const int place[CAFE_GAMES] = {
			[FRIEND_ROLL] = 0x04, [FRIEND_GUTS] = 0x09, [FRIEND_GLIDE] = 0x04,
			[FRIEND_MICK] = 0x08, [CAFE_CONVERTER] = 0x09
		};
		scene = calloc(1, sizeof *scene + (g->who == FRIEND_ROLL ? sizeof scene->pixel : 0));
		if (!scene) return false;
		scene->lost = P.textures_lost;
		scene->generation = lcd_canvas_gen();
		if (room) {
			if (!storefront(scene->pixel, g->who == CAFE_BARISTA)) return false;
		} else if (!backdrop_load(&scene->sky, place[g->who])) return false;
		if (g->who == FRIEND_ROLL && !tag_course(scene->course)) return false;
		scene->texture = SDL_CreateTexture(P.renderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, 240, 160);
	}
	if (!scene->texture) return false;
	if (!room) {
		uint8_t dim[160];
		memset(dim, g->who == FRIEND_ROLL ? 3 : 6, sizeof dim);
		backdrop_draw(&scene->sky, g->tick, 0, 0, dim, 1, scene->pixel);
		if (g->who == FRIEND_ROLL) {
			for (int i = 0; i < 240 * 160; ++i) {
				uint32_t p = scene->pixel[i];
				/* Sunset through the gaps between the floating paths. */
				scene->pixel[i] = scene->course[i] ? scene->course[i] :
					0xFF3C1748u + ((p >> 1) & 0x007F7F7Fu) + (unsigned)(i / 240 / 4) * 0x010000;
			}
		}
	}
	if (init || !room) {
		lcd_canvas_pixels(scene->pixel, 240 * 160);
		SDL_UpdateTexture(scene->texture, NULL, scene->pixel, 240 * 4);
	}
	SDL_Rect dst = { P.core_x, P.core_y, 240, 160 };
	SDL_RenderCopy(P.renderer, scene->texture, NULL, &dst);
	return true;
}

/* Five by three cells per panel. Preserve flips and alliance shades. */
void cafe_panel(int x, int y, int type, int side, int row) {
	uint32_t set = gfx_lz_ref(rom_off(BN6_PANEL_TILESET));
	uint32_t at = rom_off(BN6_PANEL_TILES) + 32u * (uint32_t)(type * 6 + side * 3 + row);
	for (int i = 0; i < 15; ++i) {
		unsigned e = rom_u16(at + (unsigned)i * 2);
		unsigned tile = e & 1023, bank = e >> 12;
		if (tile < BN6_TILE_PANELS || !bank || bank > 8 || !set) continue;
		uint32_t pal = rom_off(BN6_PANEL_PALETTES) + (bank - 1) * 32;
		rom_tiles(set + (tile - BN6_TILE_PANELS) * 32, pal, x + i % 5 * 8, y + i / 5 * 8, 1, 1, (e >> 10) & 3);
	}
}
/* The same red variant as the cafe guest (docs/rom/world.md).
 * His field sprite and mugshot have different palette orders. */
int cafe_field_palette(int face) { return face == FACE_MICK_NAVI ? SPRITE_PAL_GROUP + BN6_OW_MICK_PALETTE : 0; }

void cafe_actor(int face, int pose, int time, int x, int y, int jump) {
	Sprite *s = sprite_get(SPR_NPC, face);
	if (!s) return;
	while (pose >= 8 && !sprite_frame_count(s, pose)) pose -= 8;
	int count = sprite_frame_count(s, pose);
	if (!count) return;
	int hold = pose >= 16 ? 4 : pose >= 8 ? 6 : 12;
	fill_rect(x - 9, y - 1, 18, 3, rgba(47, 28, 54, 100));
	fill_rect(x - 6, y - 2, 12, 5, rgba(47, 28, 54, 82));
	sprite_draw_frame(s, pose, time / hold % count, x, y - jump, false, cafe_field_palette(face), FX_NO_SHADOW);
}

/* Red Sun and Blue Moon share the BN4 slot. Only partial test
 * fixtures can start without it. */
Sprite *cafe_gutsman(void) {
	const XRom *bn4 = &XR[XROM_BN4_RED_SUN_US];
	return bn4->data ? sprite_get_rom(bn4->data, bn4->layout->sprite_lists, SPR_NAVI, 2) : NULL;
}

void cafe_burst(int x, int y, int tick, bool water) {
	if (tick < 0 || tick > 22) return;
	for (int i = 0; i < 9; ++i) {
		int dx = (i - 4) * (tick + 2) / 5;
		int dy = tick * (tick - 18 - 3 * (i % 3)) / 6;
		int w = tick < 14 ? 3 : 1;
		fill_rect(x + dx - 1, y + dy, w, w + 1, water ? LOOK_EDGE_LO : LOOK_ORANGE);
		fill_rect(x + dx, y + dy, 1, w, water ? LOOK_EDGE_HI : LOOK_PAGE);
	}
}

void cafe_caption(int x, int y, const char *s, bool gold) {
	x -= look_caps_width(s) / 2;
	for (int i = -1; i <= 1; ++i)
		for (int j = -1; j <= 1; ++j)
			if (i || j) look_caps(x + i, y + j, s, LOOK_EXIT, rgba(0, 0, 0, 0));
	look_caps(x, y, s, gold ? LOOK_PANEL_GOLD : LOOK_PAGE, LOOK_EXIT);
}

void cafe_title(int x, int y, const char *s) {
	text_draw(x - 1, y, s, LOOK_EXIT, TEXT_CENTER);
	text_draw(x + 1, y, s, LOOK_EXIT, TEXT_CENTER);
	text_draw(x, y - 1, s, LOOK_EXIT, TEXT_CENTER);
	text_draw(x, y + 1, s, LOOK_EXIT, TEXT_CENTER);
	text_draw(x, y, s, LOOK_PANEL_GOLD, TEXT_CENTER);
}

/* Keep the prompt attached to the target, even on a long remap. */
void cafe_key(int x, int y, bool lit) {
	int w = control_key_width(BTN_A);
	if (x - w / 2 < P.core_x + 1) x = P.core_x + 1 + w / 2;
	if (x + (w + 1) / 2 > P.core_x + 239) x = P.core_x + 239 - (w + 1) / 2;
	control_key(x - w / 2, y - 6, BTN_A, lit);
}

void cafe_action(int x, int y, const char *verb) {
	int w = control_hint_width(BTN_A, verb);
	fill_rect(x - w / 2 - 3, y - 8, w + 6, 16, rgba(10, 38, 65, 225));
	control_hint(x - w / 2, y - 6, BTN_A, verb);
}

void director_draw_cafe(void) {
	const CafeGame *g = cafe_game_view();
	if (!g) return;
	int x = P.core_x, y = P.core_y;
	SDL_Rect clip = { x, y, 240, 160 };
	gfx_clip(&clip);
	if (!background(g)) fill_rect(x, y, 240, 160, LOOK_NAVY);
	switch (g->who) {
	case CAFE_BARISTA: barista_draw(x, y, g->tick); break;
	case CAFE_CONVERTER: converter_draw(x, y, g->tick); break;
	case FRIEND_ROLL: tag_draw(g, x, y); break;
	case FRIEND_GUTS: quake_draw(g, x, y); break;
	case FRIEND_GLIDE: patrol_draw(g, x, y); break;
	case FRIEND_MICK: crew_draw(g, x, y); break;
	case FRIEND_TAB: shop_draw(g, x, y); break;
	}
	gfx_clip(NULL);
}

/* Keep the same pivot across all his poses. The counter hides
 * MegaMan below the waist, leaving both hands above the back edge. */
void cafe_clerk(int x, int y, int pose, int step) {
	Sprite *spr = sprite_get(SPR_BATTLE, BN6_SPRITES_MEGAMAN);
	int frames = sprite_frame_count(spr, pose);
	if (!frames) return;
	Anim actor = { .spr = spr, .anim = pose, .frame = step % frames };
	anim_portrait(&actor, x, y, 76, 0, 255);
}

/* A call from a partner with no battle body on this cartridge. */
void cafe_call(int face, int x, int y, int tick) {
	Sprite *s = sprite_get(SPR_MUGSHOT, face);
	look_box(x - 23, y - 27, 46, 54, LOOK_NAVY_LO);
	int frames = sprite_frame_count(s, 1);
	bool turn = face != FACE_GUTS && face != FACE_ROLL;
	if (s) sprite_draw_frame(s, frames ? 1 : 0, frames ? tick / 12 % frames : 0, x, y, turn, face == FACE_MICK_NAVI ? SPRITE_PAL_GROUP + 3 : 0, 0);
}

/* Battle sheet 0. Stand, shift panels, recoil, or fire the arm. */
void cafe_mega(int x, int y, int pose, int step, bool flip) {
	Sprite *s = sprite_get(SPR_BATTLE, BN6_SPRITES_MEGAMAN);
	if (!s) return;
	int n = sprite_frame_count(s, pose);
	if (n) sprite_draw_frame(s, pose, step % n, x, y, flip, 0, 0);
}
