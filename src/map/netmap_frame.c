/* Project the bounds of all floor cells onto the screen axes. See
 * docs/world/level-design/generator.md, the tile map buffer. */
#include "netmap_frame.h"

#include <stdlib.h>

#include "bn6.h"

MapPlace nm_place;

typedef struct { int u0, u1, v0, v1; } Extent;

static Extent bounds(const NetLayout *lay) {
	Extent e = { 1 << 30, -(1 << 30), 1 << 30, -(1 << 30) };
	for (int y = 0; y < lay->gh; ++y)
		for (int x = 0; x < lay->gw; ++x) {
			if (!lay->cell[y * lay->gw + x]) continue;
			if (x - y < e.u0) e.u0 = x - y;
			if (x - y > e.u1) e.u1 = x - y;
			if (x + y < e.v0) e.v0 = x + y;
			if (x + y > e.v1) e.v1 = x + y;
		}
	return e;
}

static int furthest(int a, int b) { return abs(a) > abs(b) ? abs(a) : abs(b); }

/* netmap_world's X + Y and (Y - X) / 2 at the four extremes.
 * Keep the tile phase of the source and all the room above the stairs. */
static bool size_of(Extent e, const Learned *source, int rise, int *tw, int *th) {
	int u = nm_place.ex + nm_place.ey + 32 - 32 * (nm_place.gx0 - nm_place.gy0);
	int v = nm_place.ey - nm_place.ex - 32 * (nm_place.gx0 + nm_place.gy0);
	int umax = furthest(u + 32 * e.u0, u + 32 * e.u1);
	int vmax = furthest((v + 32 * e.v0) / 2, (v + 32 * e.v1) / 2);
	*tw = 2 * ((umax + 64 + 7) / 8) + (source->tw & 1);
	*th = 2 * ((vmax + 48 + rise + 7) / 8) + (source->th & 1);
	return *tw <= 255 && *th <= 255 && *tw * *th * 4 <= BN6_TILEMAP_MAX;
}

bool nm_frame_size(const NetLayout *lay, const Learned *source, int *tw, int *th) {
	Extent e = bounds(lay);
	return e.u0 <= e.u1 && size_of(e, source, lay->rise, tw, th);
}

/* A step of one panel in both grid coordinates shifts one screen axis
 * alone, keeping the panel phase. Round the midpoint to such a step. */
static int steps(int delta) { return (delta + (delta < 0 ? -32 : 32)) / 64; }

bool nm_centre(const NetLayout *lay, const Learned *source, bool final) {
	Extent e = bounds(lay);
	if (e.u1 < e.u0) return false;
	int cu = (e.u0 + e.u1) / 2, cv = (e.v0 + e.v1) / 2;
	nm_place.gx0 = (cu + cv) / 2;
	nm_place.gy0 = (cv - cu) / 2;
	int tw, th;
	if (final && !size_of(e, source, lay->rise, &tw, &th)) {
		/* Preserve the placement of every map that already fit. At the
		 * limit count the source map's offset in the projection too. */
		int du = steps(nm_place.ex + nm_place.ey + 32 + 16 * (e.u0 + e.u1) - 32 * (nm_place.gx0 - nm_place.gy0));
		int dv = steps(nm_place.ey - nm_place.ex + 16 * (e.v0 + e.v1) - 32 * (nm_place.gx0 + nm_place.gy0));
		nm_place.gx0 += du + dv;
		nm_place.gy0 += dv - du;
	}
	return true;
}
