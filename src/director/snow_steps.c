/* A short trail in Central Town's December snow (docs/game/seasons/december.md).
 * Keep the steps in the floor's coordinates. Walking, not drawing, lays
 * them down, even on a frame the machine skips. */
#include "director_home.h"

#include <stdlib.h>

#include "bn6.h"
#include "bn6_fields.h"
#include "director.h"
#include "director_state.h"
#include "emu.h"
#include "flags.h"
#include "home_words.h"
#include "save.h"
#include "talk.h"

enum { PRINTS = 6, STRIDE = 9, LIFE = 90 };
typedef struct { int u, v, dx, dy, age; } Print;
static struct {
	Print print[PRINTS];
	int n, next, u, v, cam_u, cam_v;
	bool here, left, heard;
} trail;

int home_snow_count(void) { return trail.n; }

/* The most recent December, including a December run continued in January.
 * Check once when Lan is free outdoors. An interrupted arrival can retry. */
void home_snow_talk(void) {
	if (!trail.here || trail.heard || !flag_get(BN6_FLAG_PLAYER_CAN_MOVE)) return;
	int year = season_december_year();
	if (profile.snow_year != year) {
		if (!talk_start(home_snow_words(), FACE_LAN)) return;
		profile.snow_year = (uint16_t)year;
		profile_save();
	}
	trail.heard = true;
}

static int direction(int delta) { return (delta > 0) - (delta < 0); }

/* BG1's scroll wraps every 256 pixels. Choose the copy near Lan. */
static int camera(int at, int scroll) { return at + ((scroll - at + 128) & 255) - 128; }

void home_snow_update(void) {
	if (run_season() != SEASON_DECEMBER || !on_map() || emu_read8(BN6_WARP_PENDING) || bn6_screen_faded() || !bn6_snowing()) {
		trail.here = false;
		trail.n = 0;
		return;
	}
	int x = bn6_player_x(), y = bn6_player_y(), u = x + y, v = (y - x) / 2;
	trail.cam_u = camera(u, emu_read16(0x04000014u));
	trail.cam_v = camera(v, emu_read16(0x04000016u));
	int du = u - trail.u, dv = v - trail.v;
	if (!trail.here || abs(du) + abs(dv) > STRIDE * 2) {
		if (!trail.here) trail.heard = false;
		trail.here = true;
		trail.next = trail.n = 0;
		trail.left = false;
		trail.u = u;
		trail.v = v;
		return;
	}
	for (int k = 0; k < trail.n; ++k) {
		int i = (trail.next + PRINTS - 1 - k) % PRINTS;
		if (++trail.print[i].age >= LIFE) { trail.n = k; break; }
	}
	if (du * du + 2 * dv * dv < STRIDE * STRIDE) return;
	int dx = direction(du), dy = direction(dv), side = trail.left ? 2 : -2;
	trail.print[trail.next] = (Print){ trail.u - dy * side, trail.v + dx * side, dx, dy, 0 };
	trail.next = (trail.next + 1) % PRINTS;
	if (trail.n < PRINTS) ++trail.n;
	trail.left = !trail.left;
	trail.u = u;
	trail.v = v;
}

/* Whether the frame shows bare snow at pixel `i` */
static bool snow_at(int i) {
#ifdef CW_GPSP
	/* gpSP has no layer tags. Stay on light snow away from the chat. */
	const uint16_t *own = emu_video_own();
	uint32_t c = own ? picture_colour(own[i]) : emu_video()[i];
	return (c & 255) >= 160 && (c >> 16 & 255) >= 200 && !(D.tint_box && i >= 96 * EMU_W);
#else
	return (emu_video()[i] >> 24 & 0x38) == 0x18;
#endif
}

/* A pressed toe and a heel. Darken the snow itself, keeping its hour
 * and the joints between bricks. Only touch the exposed floor. */
static uint32_t pressed(uint32_t c, int weight) {
	unsigned r = (c & 255) * (256 - weight) >> 8;
	unsigned g = (c >> 8 & 255) * (256 - weight * 4 / 5) >> 8;
	unsigned b = (c >> 16 & 255) * (256 - weight / 2) >> 8;
	return (c & 0xFF000000u) | r | g << 8 | b << 16;
}

static void press(uint32_t *world, int stride, int x, int y, int weight) {
	if ((unsigned)x >= EMU_W || (unsigned)y >= EMU_H || !snow_at(y * EMU_W + x)) return;
	if (world) {
		world[y * stride + x] = pressed(world[y * stride + x], weight);
		return;
	}
	PictureInk *at = emu_picture_inks() + y * EMU_W + x;
	*at = picture_ink(pressed(picture_colour(*at), weight));
}

void director_snow_steps(uint32_t *world, int stride) {
	if (!D.active || !D.town || !trail.n) return;
	for (int k = 0; k < trail.n; ++k) {
		const Print *p = &trail.print[(trail.next + PRINTS - 1 - k) % PRINTS];
		int x = EMU_W / 2 + p->u - trail.cam_u, y = EMU_H / 2 + p->v - trail.cam_v;
		int weight = (144 - 12 * k) * (LIFE - p->age) / LIFE;
		/* The sole is foreshortened along the street's diagonals. */
		for (int i = 0; i < 2; ++i) {
			press(world, stride, x + i, y, weight);
			press(world, stride, x + i + p->dx, y + p->dy, weight);
			press(world, stride, x + i - 2 * p->dx, y - p->dy, weight * 3 / 4);
		}
	}
}
