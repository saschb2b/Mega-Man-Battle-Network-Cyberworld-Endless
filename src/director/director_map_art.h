/* Visual art and geometry for the layer's map (director_map.c,
 * director_map_art.c): biome cyber-palettes, world-locked cyber grid,
 * 3D extruded isometric panels, floor features (stairs, arrow lanes,
 * teleport and arrival pads), animated way-on trace, and MMBN pixel-art
 * map icons. Everything draws via fill_rect / fill_rects so it renders
 * identically on the main screen and into the second screen's memory. */
#ifndef CW_DIRECTOR_MAP_ART_H
#define CW_DIRECTOR_MAP_ART_H

#include <SDL.h>
#include <stdbool.h>
#include <stdint.h>

#include "gfx.h"

/* The layer's map viewport and isometric projection: a grid step is
 * s pixels across and s / 2 down (u = x - y across, v = x + y down). */
typedef struct {
	int bx, by, bw, bh;      /* viewport inside its frame */
	int ox, oy, cu, cv, s;   /* viewport middle, grid point there, step (4, 6, 8) */
	int mx, my;              /* MegaMan's panel */
} MapView;

static inline int map_x(const MapView *m, int x, int y) { return m->ox + (x - y - m->cu) * m->s; }
static inline int map_y_raw(const MapView *m, int x, int y) { return m->oy + (x + y - m->cv) * (m->s / 2); }
static inline int map_elev(const MapView *m, bool raised) { return raised ? (m->s >= 8 ? 4 : m->s >= 6 ? 3 : 2) : 0; }
static inline bool map_inside(const MapView *m, int sx, int sy, int pad) {
	return sx - pad >= m->bx && sy - pad >= m->by && sx + pad < m->bx + m->bw && sy + pad < m->by + m->bh;
}

/* Biome-tuned cyberworld palette for the map canvas and 3D walkways. */
typedef struct {
	SDL_Color void_bg, grid_line, grid_node;
	SDL_Color floor_top, floor_hi, floor_seam, floor_rim, floor_side, floor_dark;
	SDL_Color raise_top, raise_hi, raise_seam, raise_rim, raise_side, raise_dark;
	SDL_Color counter_col;
} MapPalette;

/* An untaken Mystery Data's crystal there, by its MYSTERY_* colour */
SDL_Color map_art_mystery(int colour);

/* Marker kinds shown on the map and in its legend. */
enum { MAP_YOU, MAP_CREW, MAP_DIVER, MAP_EXIT, MAP_HEAL, MAP_SHOP, MAP_TRADER, MAP_BOSS, MAP_EVENT, MAP_RIVAL, MAP_VAULT, MAP_SEALED, MAP_KEYS };

const MapPalette *map_art_palette(int biome, int side_kind, bool dark);
void map_art_backdrop(const MapView *m, const MapPalette *pal, int frame, bool glitch, bool has_md);
void map_art_panels(const MapView *m, const MapPalette *pal);
void map_art_features(const MapView *m, int frame);
void map_art_way(const MapView *m, const int16_t (*legs)[4], int nlegs, SDL_Color c, int frame);
void map_art_arrow(const MapView *m, int ex, int ey, int size, SDL_Color c, bool pulse, int frame);
void map_art_icon(int x, int y, int kind, SDL_Color c, int frame, bool on_map);
void map_art_sensed(int x, int y, int kind, SDL_Color c, int frame);
void map_art_megaman(int x, int y, int face, int frame);
void map_art_crystal(int x, int y, SDL_Color c, bool done, int a, bool sparkle, int frame);
/* What is in the marked Mystery Data, on a pill beside each (director_map_finds.c) */
void map_finds(const MapView *m);
void map_art_pill(int x, int y, int w, int h, SDL_Color edge, SDL_Color fill);

#endif
