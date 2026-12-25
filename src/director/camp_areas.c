/* Central Area on the lab's great display (camp_stage.h): BN6's own map, as
 * the player's ROM has it, a pixel or less to a tile and made of light. Its
 * copy grows from the corner nearest the first, along the area's own paths
 * and slowly over what lies between them. */
#include "camp_stage.h"

#include <stdlib.h>
#include <string.h>

#include "camp_screens.h"
#include "emu.h"
#include "net_picture.h"
#include "rom.h"

enum { GROUP = 0x90, NUMBER = 0, A_TILE = 65536 / 8 };   /* Central Area 1, a pixel for each tile of it */
enum { ROOT_X = 0, ROOT_Y = 66 };                        /* where its copy begins, in the map's tiles */
enum { SHADES = 64, NONE = 0xFFFF, OVER = 3, FRONT = 14, GLOWS = 5 };

/* One of its two sizes: a shade for each pixel, 0 none, and when its copy
 * reaches it, 1 to 255 */
typedef struct { int w, h; uint8_t *shade, *when; } Plan;
static struct Areas {
	NetPicture *map;
	Plan plan[2];
	uint8_t store[2 * (CAMP_AREA_W * CAMP_AREA_H + CAMP_SMALL_W * CAMP_SMALL_H)];
	uint32_t blue[SHADES], red[SHADES + GLOWS];
} *A;

static uint32_t rgba8888(int r, int g, int b) { return (uint32_t)r << 24 | (uint32_t)g << 16 | (uint32_t)b << 8 | 0xFF; }
static int between(int a, int b, int k, int of) { return a + (b - a) * k / of; }

/* ---- made ---- */

/* The map's tiles taken into `p` by the share of each that falls on a
 * pixel: its light, and whether enough of it is there at all */
static void take(Plan *p, const uint32_t *px, int stride) {
	float light[CAMP_AREA_W * CAMP_AREA_H], low = 1e9f, high = 0;
	float across = (float)CAMP_MAP_W / (float)p->w, down = (float)CAMP_MAP_H / (float)p->h;
	for (int i = 0; i < p->w * p->h; ++i) {
		float x0 = (float)(i % p->w) * across, y0 = (float)(i / p->w) * down, sum = 0, there = 0;
		for (int y = (int)y0; y < CAMP_MAP_H && (float)y < y0 + down; ++y) for (int x = (int)x0; x < CAMP_MAP_W && (float)x < x0 + across; ++x) {
			uint32_t c = px[y * stride + x];
			if (c >> 24) continue;
			float l = (float)x < x0 ? x0 : (float)x, r = (float)(x + 1) > x0 + across ? x0 + across : (float)(x + 1);
			float t = (float)y < y0 ? y0 : (float)y, b = (float)(y + 1) > y0 + down ? y0 + down : (float)(y + 1);
			float k = (r - l) * (b - t);
			there += k;
			sum += k * ((float)(c & 0xFF) * .3f + (float)(c >> 8 & 0xFF) * .55f + (float)(c >> 16 & 0xFF) * .15f);
		}
		light[i] = there >= .45f * across * down ? sum / there : -1;
		if (light[i] < 0) continue;
		if (light[i] < low) low = light[i];
		if (light[i] > high) high = light[i];
	}
	for (int i = 0; i < p->w * p->h; ++i)
		p->shade[i] = light[i] < 0 ? 0 : (uint8_t)(1 + (int)((light[i] - low) * (SHADES - 2) / (high - low + 1)));
}

/* One look at a pixel's neighbour, `cost` the way from there */
static bool nearer(uint16_t *way, int at, int from, int cost) {
	if (way[from] == NONE || way[from] + cost >= way[at]) return false;
	way[at] = (uint16_t)(way[from] + cost);
	return true;
}

/* How far each pixel is from the first along the area's paths, what is
 * empty OVER times as far: swept from both ends until nothing changes */
static void grow(Plan *p) {
	int n = p->w * p->h, w = p->w, root = 0, best = 1 << 20, far = 1;
	uint16_t *way = malloc((size_t)n * sizeof *way);
	if (!way) { memset(p->when, 1, (size_t)n); return; }
	for (int i = 0; i < n; ++i) {
		int off = abs(i % w - ROOT_X * w / CAMP_MAP_W) + abs(i / w - ROOT_Y * p->h / CAMP_MAP_H);
		way[i] = NONE;
		if (p->shade[i] && off < best) { best = off; root = i; }
	}
	way[root] = 0;
	for (bool moved = true; moved;) {
		moved = false;
		for (int i = 0; i < n; ++i) {
			int cost = p->shade[i] ? 1 : OVER;
			if (i % w) moved |= nearer(way, i, i - 1, cost);
			if (i >= w) moved |= nearer(way, i, i - w, cost);
		}
		for (int i = n - 1; i >= 0; --i) {
			int cost = p->shade[i] ? 1 : OVER;
			if (i % w < w - 1) moved |= nearer(way, i, i + 1, cost);
			if (i < n - w) moved |= nearer(way, i, i + w, cost);
		}
	}
	for (int i = 0; i < n; ++i) if (p->shade[i] && way[i] > far) far = way[i];
	for (int i = 0; i < n; ++i) p->when[i] = p->shade[i] ? (uint8_t)(1 + way[i] * 254 / far) : 0;
	free(way);
}

static void take_all(void) {
	uint32_t *px = malloc(sizeof *px * EMU_W * EMU_H);
	if (!px) return;
	memset(px, 0xFF, sizeof *px * EMU_W * EMU_H);   /* (what no tile covers keeps its top byte) */
	net_picture_draw(px, &(NetFloor){ A->map, 0, 0, A_TILE, 0, 0 }, 1, 0, 0);
	uint8_t *at = A->store;
	for (int k = 0; k < 2; ++k) {
		Plan *p = &A->plan[k];
		p->w = k ? CAMP_AREA_W : CAMP_SMALL_W;
		p->h = k ? CAMP_AREA_H : CAMP_SMALL_H;
		p->shade = at;
		p->when = at + p->w * p->h;
		at += 2 * p->w * p->h;
		take(p, px, EMU_W);
		grow(p);
	}
	free(px);
	for (int i = 0; i < SHADES; ++i) A->blue[i] = rgba8888(between(16, 170, i, SHADES), between(60, 240, i, SHADES), between(140, 255, i, SHADES));
	for (int i = 0; i < SHADES + GLOWS; ++i) A->red[i] = rgba8888(between(120, 252, i, SHADES + GLOWS), between(10, 176, i, SHADES + GLOWS), between(36, 140, i, SHADES + GLOWS));
}

bool camp_areas_make(void) {
	if (!A) {
		A = calloc(1, sizeof *A);
		if (A) A->map = net_picture_begin(&(NetPictureOf){ SLOT_BN6, GROUP, NUMBER, 0 });
		return !A || !A->map;
	}
	if (!A->map) return true;   /* (whole, or not to be had) */
	if (!net_picture_step(A->map)) return false;
	take_all();
	net_picture_free(A->map);
	A->map = NULL;
	return true;
}

void camp_areas_drop(void) {
	if (A) net_picture_free(A->map);
	free(A);
	A = NULL;
}

/* ---- drawn ---- */

void camp_area_draw(uint32_t *px, int w, int x, int y, bool large) {
	if (!A || !A->plan[large].shade) return;
	const Plan *p = &A->plan[large];
	for (int j = 0; j < p->h; ++j) for (int i = 0; i < p->w; ++i) {
		int shade = p->shade[j * p->w + i];
		if (shade) px[(y + j) * w + x + i] = A->blue[shade];
	}
}

void camp_area_copy(uint32_t *px, int w, int x, int y, bool large, int grown, int glow) {
	if (!A || !A->plan[large].shade) return;
	const Plan *p = &A->plan[large];
	for (int j = 0; j < p->h; ++j) for (int i = 0; i < p->w; ++i) {
		int shade = p->shade[j * p->w + i], since = grown - p->when[j * p->w + i];
		if (!shade || since < 0) continue;
		uint32_t c = A->red[shade + glow * GLOWS / 257];
		/* (white hot where it has just come to) */
		if (since < FRONT) c = rgba8888(between(255, (int)(c >> 24), since, FRONT), between(240, (int)(c >> 16 & 0xFF), since, FRONT), between(226, (int)(c >> 8 & 0xFF), since, FRONT));
		px[(y + j) * w + x + i] = c;
	}
}
