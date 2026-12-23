/* Taps on the picture, a finger's or the mouse's (platform.h: platform_tap,
 * platform_picture_taps, platform_tap_zone), beside the touch controls,
 * which keep their own fingers (touch.h). */
#include "platform.h"

#include "touch.h"

static bool picture_taps;
static int tap_x = -1, tap_y = -1, point_x = -1, point_y = -1;

/* The zone (platform_tap_zone): kept for a frame after it was given, so one
 * its screen stops giving is gone; the finger down in it, its tap */
static struct {
	SDL_Rect r;
	bool given;
	uint64_t frame;
	bool down;
	SDL_FingerID finger;
	bool tapped;
	int tx, ty;
} zone;

void platform_canvas_point(float sx, float sy, int *x, int *y) {
	float kx = P.fill > 0 ? P.fill : (float)P.scale, ky = P.fill > 0 ? P.fill_y : (float)P.scale;
	float ox = ((float)P.screen_w - (float)P.w * kx) / 2, oy = ((float)P.screen_h - (float)P.h * ky) / 2;
	*x = (int)((sx - ox) / kx);
	*y = (int)((sy - oy) / ky);
}

void platform_taps_forget(void) { tap_x = tap_y = point_x = point_y = -1; }

void platform_picture_taps(bool on) {
	picture_taps = on;
	if (!platform_own_screen()) platform_taps_forget();
}

bool platform_tap(int *x, int *y) {
	if (tap_x < 0) return false;
	*x = tap_x;
	*y = tap_y;
	tap_x = tap_y = -1;
	return true;
}

bool platform_pointer(int *x, int *y) {
	*x = point_x;
	*y = point_y;
	return point_x >= 0;
}

/* ---- the zone ---- */

void platform_tap_zone(SDL_Rect r) {
	zone.r = r;
	zone.given = true;
	zone.frame = P.frame;
}

bool platform_zone_tap(int *x, int *y) {
	bool was = zone.tapped;
	*x = zone.tx;
	*y = zone.ty;
	zone.tapped = false;
	return was;
}

static bool in_zone(int x, int y) {
	if (!zone.given || P.frame > zone.frame + 1) return false;
	return SDL_PointInRect(&(SDL_Point){ x, y }, &zone.r);
}

static void zone_lifted(int x, int y) {
	zone.tapped = in_zone(x, y);
	zone.tx = x;
	zone.ty = y;
}

/* A finger that comes down in it, on none of the touch controls: a tap
 * where it lifts, unless it slid out. The first touch is one too, and
 * brings no controls up. */
static bool zone_finger(uint32_t type, SDL_FingerID id, float sx, float sy) {
	int x, y;
	platform_canvas_point(sx, sy, &x, &y);
	if (type == SDL_FINGERDOWN && !zone.down && in_zone(x, y) && !touch_on_control(sx, sy)) {
		zone.finger = id;
		zone.down = true;
	}
	if (!zone.down || zone.finger != id) return false;
	if (type == SDL_FINGERUP) {
		zone.down = false;
		zone_lifted(x, y);
	}
	return true;
}

/* ---- the events ---- */

/* A finger on none of the touch controls while picture_taps is set (the
 * emote strip): its taps the screen's, as a screen of its own takes them */
static bool picture_finger(uint32_t type, SDL_FingerID id, float x, float y) {
	static SDL_FingerID held;
	static bool holding;
	if (!picture_taps) return holding = false;
	if (type == SDL_FINGERDOWN && !holding && touch_shown() && !touch_takes(type, id, x, y)) { held = id; holding = true; }
	if (!holding || held != id) return false;
	if (type == SDL_FINGERUP) holding = false;
	return true;
}

bool platform_taps_finger(uint32_t type, SDL_FingerID id, float x, float y) {
	if (zone_finger(type, id, x, y)) return true;
	/* (a screen that takes its own taps, or the picture's: where on the
	 * canvas a finger is, and where it lifted) */
	if (!platform_own_screen() && !picture_finger(type, id, x, y)) return false;
	if (type == SDL_FINGERUP) {
		platform_canvas_point(x, y, &tap_x, &tap_y);
		point_x = point_y = -1;
	} else platform_canvas_point(x, y, &point_x, &point_y);
	return true;
}

/* (a finger's own mouse aside) */
void platform_mouse(const SDL_Event *e) {
	if (e->type == SDL_WINDOWEVENT) { point_x = point_y = -1; return; }
	bool motion = e->type == SDL_MOUSEMOTION;
	if ((motion ? e->motion.which : e->button.which) == SDL_TOUCH_MOUSEID) return;
	if (!motion && e->button.button != SDL_BUTTON_LEFT) return;
	int ww = 0, wh = 0, x, y;
	SDL_GetWindowSize(P.window, &ww, &wh);
	/* (the window's points as the renderer's pixels: a high-DPI window's differ) */
	float kx = ww > 0 ? (float)P.screen_w / (float)ww : 1, ky = wh > 0 ? (float)P.screen_h / (float)wh : 1;
	if (motion) platform_canvas_point((float)e->motion.x * kx, (float)e->motion.y * ky, &x, &y);
	else platform_canvas_point((float)e->button.x * kx, (float)e->button.y * ky, &x, &y);
	if (!motion && in_zone(x, y)) { zone_lifted(x, y); return; }
	if (!platform_own_screen() && !picture_taps) return;
	if (motion) { point_x = x; point_y = y; }
	else { tap_x = x; tap_y = y; }
}
