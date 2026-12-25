/* Graphics decoded from the ROM, plus drawing helpers on the logical canvas. */
#ifndef GFX_H
#define GFX_H

#include <SDL.h>
#include <stdbool.h>
#include <stdint.h>

/* (the canvas's colours: what is drawn here takes the GBA's with Options'
 * Colour correction, and so does what a scene draws there itself) */
#include "lcd_canvas.h"

enum {
	SPR_BATTLE = 0,   /* MegaMan, crosses, beast forms */
	SPR_VIRUS = 1,
	SPR_NAVI = 2,
	SPR_ATTACK = 3,   /* chip and buster effects */
	SPR_EFFECT = 4,
	SPR_HIT = 5,
	SPR_NPC = 6,
	SPR_OBJECT = 7,   /* overworld objects */
	SPR_MUGSHOT = 8,
	SPR_GUI = 9,
};

typedef struct Sprite Sprite;

typedef struct {
	Sprite *spr;
	int anim, frame;
	int timer;
	bool done;       /* reached the last frame of a non-looping animation */
	bool fresh;      /* started this frame: the next update leaves it alone */
} Anim;

enum {
	FX_FLASH = 1,       /* white hit flash */
	FX_GHOST = 2,       /* half transparent */
	FX_DARK = 4,
	FX_HALF = 8,        /* half-size field visitors, anchored at the feet */
	FX_NO_SHADOW = 16,  /* the Den draws a single shadow at ground level */
};

bool gfx_init(void);
Sprite *sprite_get(int category, int index);
/* ... another game's (its ROM's bytes, its sprite list table: rom.h's
 * XRomLayout), read the same way: the launcher's BN5 cartridge */
Sprite *sprite_get_rom(const uint8_t *rom, uint32_t lists, int category, int index);
int sprite_anim_count(const Sprite *s);
int sprite_frame_count(const Sprite *s, int anim);

void anim_play(Anim *a, Sprite *s, int anim);
void anim_update(Anim *a);
/* Draws with the sprite origin at (x, y). pal selects a palette bank. */
void anim_draw(const Anim *a, int x, int y, bool flip, int pal, int fx);
/* Whether the animation it plays has a pixel to show, in any of its frames
 * (another game's, read from a view of its ROM, may lack its data) */
bool anim_shows(const Anim *a);
/* The form's complete set of palette banks, including accessories. */
int virus_palette(int ai, int form);
/* Animation sharing the body's pivot, or -1 for a single sprite. */
int virus_part(int ai, int pose);
void virus_portrait(const Anim *a, int ai, int ticks, SDL_Point at, int size, int pal, int alpha);
/* Centre the idle pose inside a square and keep its pivot as it moves. */
void anim_portrait(const Anim *a, int x, int y, int size, int pal, int alpha);
/* Keep the sprite's own pivot and a whole-number scale, flipped
 * in the frame cache so a large fighter can face the player. */
void sprite_draw_scaled(const Anim *a, int x, int y, int scale, bool flip, int alpha);
/* pal = SPRITE_ROM_PAL + offset draws every object with that ROM palette
 * (the game loads some effects in palettes of their own). */
#define SPRITE_ROM_PAL 0x1000000
/* A plain white silhouette, as the game flashes hit and deleted sprites. */
#define SPRITE_WHITE 0x2000000
/* pal = SPRITE_PAL_PAST + n draws every object in the n-th palette from
 * the frame's own, past what its block counts (BN5's effects choose
 * theirs so, by their variant: BN5_LIB_HEAL_PAL). */
#define SPRITE_PAL_PAST 0x3000000
/* The battle sprite's per-object bank within a version's group, allowing
 * groups past the first palette (docs/rom/virus-families.md). */
#define SPRITE_PAL_GROUP 0x5000000
/* OBJ mosaic block size (0/1 off) and alpha (255 opaque) for sprite draws,
 * as the GBA's MOSAIC and BLDALPHA registers; callers restore them. */
extern int gfx_obj_mosaic;
extern int gfx_obj_alpha;
void sprite_draw_frame(Sprite *s, int anim, int frame, int x, int y, bool flip, int pal, int fx);
/* ... its shape alone, without its shadow: 1 for each pixel it puts, `most`
 * by `most` at the most, a row after a row in `out`. Its box about the
 * origin; w 0 where it has none, or one too large. */
SDL_Rect sprite_shape(Sprite *s, int anim, int frame, bool flip, int fx, int most, uint8_t *out);
/* ... in a palette of the caller's, 16 colours as the GBA's (MegaMan's
 * look on its screen: his colours as the core's ROM copy holds them) */
void sprite_draw_palette(Sprite *s, int anim, int frame, int x, int y, bool flip, const uint8_t pal[32]);
/* ... drawn into memory (gfx_draw_into's), `scale` times as large, its
 * origin at (x, y): a face on the second screen */
void sprite_draw_into(Sprite *s, int anim, int frame, int x, int y, int pal, int scale);
/* ... as large as it is, in a palette of the caller's (sprite_draw_palette's), built anew at each call */
void sprite_draw_into_as(Sprite *s, int anim, int frame, int x, int y, const uint8_t pal[32]);

/* A tile reference for LZ77 block `lz` (add the offset into its data,
 * which starts with the game's 4-byte size word) for rom_tiles. */
uint32_t gfx_lz_ref(uint32_t lz);
/* A tile's 32 bytes (4bpp) as rom_tiles reads them, NULL where it has none */
const uint8_t *gfx_tile_bytes(uint32_t tile);
/* A block of consecutive tiles (w x h tiles, row-major, as sprites use). */
void rom_tiles(uint32_t first, uint32_t pal, int x, int y, int w, int h, int flip);
/* ... `scale` times as large, unflipped (a chip's card on the second screen) */
void rom_tiles_scaled(uint32_t first, uint32_t pal, int x, int y, int w, int h, int scale);
/* ROM tiles dropped because the tile texture cache was full (0 when it resets before filling) */
int gfx_tile_drops(void);
/* Text in the game's bold battle font. Height 12 on screen. */
enum { TEXT_LEFT = 0, TEXT_CENTER = 1, TEXT_RIGHT = 2 };
int text_width(const char *s);
void text_draw(int x, int y, const char *s, SDL_Color c, int align);
/* ... as BN6 sets its lists: each letter in its own 8-pixel cell from (x, y), where the font's tile has it (a narrow
 * letter in its middle), `shade` under it. Its letters are read from the ROM as they are drawn. */
void text_draw_cells(int x, int y, const char *s, SDL_Color c, SDL_Color shade);
void text_drawf(int x, int y, SDL_Color c, int align, const char *fmt, ...) __attribute__((format(printf, 5, 6)));
/* The same font `scale` times as large, for title cards. */
void text_draw_scaled(int x, int y, const char *s, SDL_Color c, int align, int scale);
#define TEXT_H 12

/* Primitives. */
void fill_rect(int x, int y, int w, int h, SDL_Color c);
/* n rectangles of one colour in one call (a call each costs on a 3DS) */
void fill_rects(const SDL_Rect *r, int n, SDL_Color c);
/* Drawing into memory instead of through the renderer: fill_rect,
 * fill_rects, text_draw and rom_tiles write RGBA8888 pixels, w x h,
 * `pitch` bytes a row, at px, blended as the software renderer blends,
 * until px is NULL. Nothing else draws there. (The 3DS's bottom screen: the renderer's calls
 * and reading its pixels back took more than a frame there, issue #9.) */
bool gfx_in_memory(void);
void gfx_draw_into(uint32_t *px, int w, int h, int pitch);
/* Sprites drawn from here kept inside `r` (the canvas's, or the memory's
 * while drawing into it), NULL for none again: an icon's cell */
void gfx_clip(const SDL_Rect *r);
/* ... inside `r` and what stands already, which `was` keeps for gfx_clip
 * (w 0 nothing did); false: none of it shows, and nothing has changed */
bool gfx_clip_within(const SDL_Rect *r, SDL_Rect *was);

static inline SDL_Color rgba(int r, int g, int b, int a) { SDL_Color c = { (Uint8)r, (Uint8)g, (Uint8)b, (Uint8)a }; return c; }
#define WHITE rgba(255, 255, 255, 255)
#define BLACK rgba(0, 0, 0, 255)

static inline uint32_t bgr555(uint16_t c) {
	uint32_t r = c & 31, g = (c >> 5) & 31, b = (c >> 10) & 31;
	r = (r << 3) | (r >> 2); g = (g << 3) | (g >> 2); b = (b << 3) | (b >> 2);
	return 0xFF000000u | r << 16 | g << 8 | b;
}

#endif
