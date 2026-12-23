/* The small light on the pad MegaMan has left by (docs/game/unknown-caller.md,
 * The first run). It comes in from the side and stops where he stood, a
 * moment after he is gone. It stands there alone in the dark the next layer
 * is made in, however long that takes, and drops after him before the next
 * picture comes up, so the way there takes no frame longer. The Net's own
 * layers have it, in the runs that tell the story.
 *
 * Its clock is its own: the way out is over once the next layer is made
 * (director_leave.c), and the director's frame ends early where a scene at
 * the lab begins (camp.c). */
#include "director_leave.h"

#include "bn6_fields.h"
#include "bn6_look.h"
#include "camp.h"
#include "director.h"
#include "director_state.h"
#include "emu.h"
#include "gfx.h"
#include "map_label.h"
#include "platform.h"

/* Frames from his step on the pad: his beam takes him from 10 to 13, and
 * BN6's fade has the screen black at 18, or some twenty later behind a
 * guardian. The next layer is made in the third frame of the black, so a
 * machine that takes a second over it shows the light standing there. */
enum { SETS_OUT = 5, THERE = 18, LAST = 150 };
/* ... and frames of the black, whose end is 20 to 23 of them on, by the next map */
enum { DROPS = 11, GONE = 19 };
enum { FROM_U = 136, FROM_V = 44, OVER = 6, DOWN = 110 };   /* the way it comes, how high over the floor it stops, and how far it drops, in the picture's pixels */
enum { TRAIL = 3, APART = 2 };                              /* where it was, so many frames apart */

static struct {
	bool on, found;     /* under way; his place in the picture known */
	int t, dark;        /* the frame, and how many of them have been black */
	int u, v, z, from;  /* where he stood in the picture, his floor's height, the side it comes from */
} L;

void leave_light(bool on) {
	L.on = on && camp_story_on();
	L.found = false;
	L.t = L.dark = 0;
	L.z = L.on ? bn6_player_z() : 0;
	L.from = ((unsigned)run.depth ^ run.seed) & 1 ? 1 : -1;
}

void leave_light_frame(void) {
	int camera[3];
	if (!L.on) return;
	++L.t;
	/* (while the layer he leaves is still the map) */
	if (L.t < SETS_OUT && map_label_camera(camera)) {
		map_label_floor(bn6_player_x(), bn6_player_y(), L.z, camera, &L.u, &L.v);
		L.found = true;
	}
	/* (never on the next picture, should that come up sooner) */
	bool black = emu_read16(BN6_FADE_LEVEL) >= 0x100;
	if (L.dark >= GONE || (L.dark && !black) || L.t > LAST) L.on = false;
	if (black) ++L.dark;
}

const char *leave_light_is(void) {
	return !L.on || !L.found || L.t < SETS_OUT ? "none" : L.t < THERE ? "comes" : L.dark <= DROPS ? "there" : "drops";
}

/* ---- the picture ---- */

static void disc(int x, int y, int r, SDL_Color c) {
	for (int j = -r; j <= r; ++j) {
		int w = 0;
		while ((w + 1) * (w + 1) + j * j <= r * r + r) ++w;
		fill_rect(x - w, y + j, 2 * w + 1, 1, c);
	}
}

/* Where it is in frame `t`, the black's `dark`th: fast at first, and it
 * stops; then down, faster and faster */
static void place(int t, int dark, int *x, int *y) {
	int left = t < THERE ? 256 - (t - SETS_OUT) * 256 / (THERE - SETS_OUT) : 0, far = left * left / 256;
	int down = dark > DROPS ? (dark - DROPS) * 256 / (GONE - DROPS) : 0;
	*x = P.core_x + L.u + L.from * FROM_U * far / 256;
	*y = P.core_y + L.v - OVER - FROM_V * (far * far / 256) / 256 + DOWN * (down * down / 256) / 256;
}

void director_draw_leave_light(void) {
	static const struct { int r, a; } soft[] = { { 10, 22 }, { 7, 30 }, { 4, 58 }, { 2, 120 } };
	int x, y;
	if (!L.on || !L.found || L.t < SETS_OUT) return;
	gfx_clip(&(SDL_Rect){ P.core_x, P.core_y, EMU_W, EMU_H });
	for (int k = TRAIL; k > 0; --k) {
		int was = L.t - k * APART, dark = L.dark - k * APART;
		if (was < SETS_OUT || (was >= THERE && dark <= DROPS)) continue;
		place(was, dark, &x, &y);
		disc(x, y, 1, rgba(255, 214, 92, 150 - 40 * k));
	}
	place(L.t, L.dark, &x, &y);
	for (size_t k = 0; k < sizeof soft / sizeof *soft; ++k) disc(x, y, soft[k].r, rgba(255, 222, 112, soft[k].a));
	disc(x, y, 1, rgba(255, 246, 204, 255));
	gfx_clip(NULL);
}
