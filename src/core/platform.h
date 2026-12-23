/* Window, logical canvas, input and timing. */
#ifndef PLATFORM_H
#define PLATFORM_H

#include <SDL.h>
#include <stdbool.h>
#include <stdint.h>

/* The battle view is the GBA's 240x160. The canvas grows to fill the
 * screen at the largest whole-number scale that still fits that view:
 * 1280x960 -> 256x192 at 5x, 1920x1080 -> 320x180 at 6x. */
#define CORE_W 240
#define CORE_H 160

/* The desktop builds' application ID: the .desktop file's name and the
 * window's class, so a dock matches the window to its pinned icon. */
#define APP_ID "io.github.saschb2b.Mega-Man-Battle-Network-Cyberworld-Endless"

#include "buttons.h"

typedef struct {
	SDL_Window *window;
	SDL_Renderer *renderer;
	SDL_Texture *canvas;
	SDL_Texture *detail; /* PET page over the field, only on frames that need it */
	int density;         /* its pixels per logical pixel, 0 on the normal canvas */
	int screen_w, screen_h;
	int w, h;          /* logical canvas */
	int scale;
	float fill;         /* (settings.ini's screen) the canvas shown at this scale to fill the screen, not a whole one; 0 whole */
	float fill_y;       /* ... and down: the same, but stretched (display.h), where the canvas is the picture alone */
	SDL_Texture *sharp; /* ... drawn whole-scaled into this first, then smoothly to its size */
	int core_x, core_y; /* top-left of the centered 240x160 core */
	float dp;          /* screen pixels to a dp (a 160th of an inch): the touch controls' sizes */
	uint32_t held, pressed, released, repeat;
	int repeat_timer[16];
	/* The same for a screen that must never lock (the controls screen):
	 * the pads' own buttons (pads_menu_held), never their map, with the
	 * keys, the touch controls and scripted input as above. */
	uint32_t menu_held, menu_pressed, menu_repeat;
	int menu_timer[16];
	bool quit;
	bool headless;
	bool forced;       /* a fixed size (--size, headless): the window never relays out */
	bool fullscreen;
	uint64_t frame;
	bool keyboard_last; /* last input came from the keyboard */
	bool skip_present;  /* this frame is played, not shown: the loop catching up (frame_loop.c) */
	bool blend;         /* smooth motion (settings.ini): each refresh a mix of the last two frames */
	double slow;        /* how much longer a frame lasts now than a 60th of a second, as a share of one (frame_pace.h) */
	bool lets_go;       /* what a hitch takes is let go, no frame played for it (frame_pace.h): the core's sound makes up for it (emu_sound.c) */
	unsigned lost;      /* ... and how much that was so far, in milliseconds */
	bool paused;        /* the browser page's menu open over the game: no frames, no sound (cw_set_paused) */
	int quit_prompt;    /* frames left of "Esc again to quit" after one Escape */
	bool quit_pad;      /* ... opened by a controller's SELECT+START, held */
	bool background;    /* the app sent to the background (SDL_APP_*): on iOS the loop draws nothing then (frame_loop.c) */
	int textures_lost;  /* the renderer's resets (SDL_RENDER_DEVICE_RESET): a texture made before the last is gone */
	/* Full-screen effects, set by the scene each frame while drawing and
	 * applied to the canvas before it is shown (the GBA's MOSAIC register and
	 * palette fades). fade is 0..16 toward fade_color. */
	int fx_mosaic;
	int fx_fade;
	SDL_Color fx_fade_color;
	SDL_Texture *fx_copy;
} Platform;

extern Platform P;

/* One frame of scratch space on the main thread. The intro, title,
 * game and Options each upload their pixels before the next draws. */
uint32_t *platform_pixels(void);

/* A fullscreen window at the desktop's size, or a resizable one at the
 * largest whole scale that fits; F11 or Alt+Enter switch between them. */
bool platform_init(int force_w, int force_h, bool headless, bool fullscreen);
void platform_shutdown(void);
void platform_poll(void);
/* The keyboard's buttons: the defaults (docs in platform.c), then path
 * (keys.ini in the data folder), which is written with the defaults when
 * it does not exist yet. */
void platform_load_keys(const char *path);
/* The keyboard's map for the controls screen: each GBA button's keys
 * (scancodes) in order, the first its MAIN, 0 after the last. Got, the
 * defaults, put in play and written to keys.ini; a button's keys in words
 * ("J, X"; NULL: the map in play), and its key in a slot (0 none). Escape
 * and F11 are no button's. The GBA's ten buttons in buttons.h's order,
 * then the engine's own, which may have no key: fast forward's (KEYS_FAST,
 * BTN_FAST) and the capsule's (KEYS_CAPSULE, BTN_CAPSULE). */
#define KEYS_PER 4
#define KEYS_FAST 10
#define KEYS_CAPSULE 11
#define KEYS_ROWS 12
typedef struct { uint16_t slot[KEYS_ROWS][KEYS_PER]; } KeyMap;
void platform_keys_get(KeyMap *k);
void platform_keys_default(KeyMap *k);
void platform_keys_set(const KeyMap *k);
void platform_keys_label(const KeyMap *k, int gba, char *out, size_t n);
int platform_keys_slot(const KeyMap *k, int gba, int slot);
bool platform_key_free(int scancode);
/* `scancode` put in GBA button `gba`'s slot (MAIN 0, ALSO 1; past its
 * last, after it), taken from any other button: the button it was taken
 * from (one left with none takes the key replaced, the two swap),
 * KEYS_ALONE for none, KEYS_REFUSED where it was another GBA button's
 * only key and none was replaced. A slot cleared, false where it is a GBA
 * button's last. */
enum { KEYS_ALONE = -1, KEYS_REFUSED = -2 };
int platform_keys_set_slot(KeyMap *k, int gba, int slot, int scancode);
bool platform_keys_clear_slot(KeyMap *k, int gba, int slot);
/* This frame's keys pressed (scancodes, at most `most`): "press a key"
 * on the controls screen. */
int platform_keys_pressed(int *out, int most);
/* A finger at screen pixel (x, y): to the controls screen while it is
 * open, else the touch controls (platform_poll's, and --taps' in tests). */
void platform_finger(uint32_t type, SDL_FingerID id, float x, float y);
/* ... before those: true where a screen that takes taps (below) took it.
 * The mouse, moved, its left button let go or off the window. Where both
 * were, forgotten; and a screen pixel as the canvas pixel under it
 * (src/core/platform_taps.c). */
bool platform_taps_finger(uint32_t type, SDL_FingerID id, float x, float y);
void platform_mouse(const SDL_Event *e);
void platform_taps_forget(void);
void platform_canvas_point(float sx, float sy, int *x, int *y);
void platform_begin_frame(void);
/* From here the PET can use a finer grid. Positions and taps stay logical. */
void platform_detail_begin(void);
void platform_detail_reset(void);
void platform_detail_snapshot(void);
void platform_end_frame(void);
/* Apply fx_mosaic and fx_fade to the canvas (called once the scene has drawn). */
void platform_apply_effects(void);
/* Copy the current canvas into P.fx_copy (used by mosaic and Options' preview). */
void platform_grab_canvas(void);
bool platform_save_canvas(const char *path);
/* Files were written: in a browser, keep them (IndexedDB); elsewhere nothing. */
void platform_persist(void);
/* The canvas laid out again for the display's settings (display.h): the
 * scale changed, logged where it moved */
void platform_relayout(void);
/* The desktops' window over the whole screen, borderless, or back
 * (nothing elsewhere) */
void platform_set_fullscreen(bool on);
/* Smooth motion on or off, its kept frames let go */
void platform_set_smooth(bool on);
/* Smooth motion: the display refreshed with the game's last two frames
 * mixed, `w` (0-1) of the newer; the loop's frames were played unshown. */
void platform_present_blend(double w);
/* The refreshes a second of the display the window is on, as the system
 * tells it (59 for 59.94; 0 where it does not), asked anew after the
 * window's events (platform_window.c) */
int platform_refresh(void);
/* --frame-log (or CYBERWORLD_FRAME_LOG): a line a second of the frames'
 * pacing on stdout */
extern bool platform_frame_log;
/* A played frame's update and drawing, in performance-counter ticks, for
 * the frame log's split */
void platform_frame_parts(uint64_t update, uint64_t draw);
/* A part of a frame's work (`name` a string that lives as long as the
 * game: its address is its key), `ticks` performance-counter ticks long:
 * the frame log's line names the dearest parts' means a frame, for finding
 * what keeps a system from its 60 frames (frame_log.c) */
void frame_log_part(const char *name, uint64_t ticks);
/* The GPU's time drawing the last frame (the 3DS's, citro3d's measure),
 * and a count of the frame's (`name` keyed as a part's: the 3D's bodies,
 * its quads), the line's means a frame of each */
#ifdef __3DS__
void frame_log_gpu(float ms);
void frame_log_count(const char *name, int n);
#endif
/* ... a part begun (its counter, 0 with the frame log off) and ended */
static inline uint64_t frame_part_begin(void) { return platform_frame_log ? SDL_GetPerformanceCounter() : 0; }
static inline void frame_part_end(const char *name, uint64_t begun) {
	if (platform_frame_log) frame_log_part(name, SDL_GetPerformanceCounter() - begun);
}
/* The canvas as drawn so far on the display at once, before a long wait
 * (no frame counted; none headless). */
/* A picture under the canvas (voxel mode's, src/emu/voxel_scene.c): at
 * each present `fn` tells it, `canvas` the canvas's place on the screen, or
 * false where there is none now: w by h pixels (ABGR8888, opaque), and their
 * own place, within the canvas's; `made` counts the pictures, from 1 (a
 * present may show one again, frame_pace.h: its pixels are not sent twice).
 * The canvas is laid over it, clear where its pixels' alpha is 0. */
typedef struct { const uint32_t *px; int w, h; SDL_Rect at; unsigned made; } PlatformPicture;
typedef bool (*PlatformUnder)(const SDL_Rect *canvas, PlatformPicture *out);
void platform_set_under(PlatformUnder fn);
void platform_present_now(void);
/* Draws from here onto the canvas as last shown, not cleared: a word over
 * the still picture before a long wait (then platform_present_now). */
void platform_draw_over(void);
/* --dpi: the screen's density taken as given (tests of the touch controls). */
void platform_set_dpi(float dpi);
/* A screen that takes the pointer itself (the launcher, src/launcher/): the
 * touch controls put away while it does (and back as they were after,
 * unless a key or a button was pressed meanwhile: touch_own_screen),
 * each finger's lift and each left click kept at its canvas pixel for
 * platform_tap, which hands out the last one once, and the canvas laid out
 * as a menu's: the largest whole scale that leaves it 240 x 160 or more, or
 * 160 x 240 on a screen held upright. */
void platform_own_taps(bool on);
/* ... whether one is up */
bool platform_own_screen(void);
/* ... its canvas 240 x 160 or more on a screen held upright too (the Net
 * Square's fields, src/online/online_field.c, 240 across): set before
 * platform_own_taps(true), put back after platform_own_taps(false). */
void platform_own_wide(bool on);
bool platform_tap(int *x, int *y);
/* A screen over the game that takes taps on the picture while the touch
 * controls stay (the Net Square's emote strip, src/online/emote_strip.c):
 * a finger that comes down on the picture, on none of the controls, and a
 * left click, kept at its canvas pixel for platform_tap as above. */
void platform_picture_taps(bool on);
/* ... where the mouse is over it, or a finger on it: its canvas pixel;
 * false where neither is */
bool platform_pointer(int *x, int *y);
/* A part of the canvas a tap acts on while the game runs on around it (the
 * capsule, src/director/capsule.h), given again each frame it takes them: a
 * finger that comes down there, on none of the touch controls and whether
 * or not they are shown, and a left click. Its last tap, once. */
void platform_tap_zone(SDL_Rect r);
bool platform_zone_tap(int *x, int *y);
/* A file dropped on the window this frame (a desktop's): its path, once
 * (SDL's, UTF-8: the one who takes it makes it the program's own on
 * Windows, compat.h's cw_path_from_utf8). */
const char *platform_drop_peek(void);
bool platform_dropped(char *path, size_t n);
/* platform_poll hands over SDL's allocated path and clears last frame's. */
void platform_drop_add(char *path);
void platform_drop_clear(void);
/* Escape or Android's Back asks `back` first while it is set (true: it
 * took the press); NULL for none */
void platform_on_back(bool (*back)(void));
/* What an iPhone's notch, rounded corners and home bar cover of the
 * canvas's edges, in its pixels; 0 elsewhere. */
void platform_safe_edges(int *top, int *left, int *bottom, int *right);
/* The next frame shown saved whole as the player sees it, the touch
 * controls on it (--screen-shot), where the canvas's shots have the game
 * alone. */
void platform_shot_screen(const char *path);
/* The second screen (the 3DS's bottom one, issue #9; on Android a display
 * beside the game's, the AYN Thor's lower screen): `draw` fills w x h every
 * few frames, SECOND_W x SECOND_H on the 3DS and at least that on Android,
 * false for black; NULL for none, which blacks the screen. Elsewhere it is
 * drawn only for --second-shot. */
#define SECOND_W 320
#define SECOND_H 240
typedef bool (*SecondScreen)(int w, int h);
/* ... and `changed`, where given, whether its picture would differ from
 * the last one drawn: where not, none is drawn (but once a second) */
typedef bool (*SecondChanged)(void);
void platform_second_screen(SecondScreen draw, SecondChanged changed);
/* Whether the memory the second screen draws into now still holds the
 * last picture drawn there (the 3DS's bottom screen's): what did not
 * change need not be drawn again */
bool platform_second_screen_kept(void);
/* Draws it where it is shown (the 3DS's bottom screen, Android's second
 * display), every few frames: at a frame's update, before the game is
 * read, where the core's own thread still runs the GBA's frame. */
void platform_second_screen_draw(void);
/* ... at the next frame too, whatever its pace (a new panel, its title's
 * slide). */
void platform_second_screen_soon(void);
/* The second screen's picture now, into a BMP (--second-shot), at the
 * 3DS's size or the one set (--second-size WxH: an Android display's, to
 * 640 x 480) */
bool platform_save_second_screen(const char *path);
void platform_second_shot_size(int w, int h);
/* A tap on the second screen (the 3DS's bottom one, Android's second
 * display, or --second-taps), once: its pixel in the w x h picture last
 * drawn there (issue #178: the Net Square's palette). */
bool platform_second_tap(int *x, int *y, int *w, int *h);
/* ... one given (Android's display, a test's), at (x, y) of a w x h
 * picture (0 x 0: the size --second-shot draws at) */
void platform_second_tap_at(int x, int y, int w, int h);
/* Inject buttons for scripted tests; merged with real input. */
void platform_inject(uint32_t buttons);
/* Whether a game controller is connected (a PC without one is told its keys). */
bool platform_pad_present(void);

static inline bool btn_pressed(uint32_t b) { return (P.pressed & b) != 0; }
static inline bool btn_held(uint32_t b) { return (P.held & b) != 0; }
static inline bool btn_released(uint32_t b) { return (P.released & b) != 0; }
/* Pressed, or held long enough to auto-repeat (menus). */
static inline bool btn_repeat(uint32_t b) { return (P.repeat & b) != 0; }

#endif
