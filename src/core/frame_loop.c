/* frame_loop.h: each frame's scenes, input, update, sound and drawing, and
 * the wait for the next. */
#include "frame_loop.h"

#include <signal.h>
#include <stdlib.h>
#include <string.h>
#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#endif

#include "audio.h"
#include "capture.h"
#include "devtools.h"
#include "director.h"
#include "emu.h"
#include "frame_pace.h"
#include "game.h"
#include "gfx.h"
#include "online_visit.h"
#include "options.h"
#include "platform.h"
#include "rom.h"
#include "start_console.h"
#include "touch.h"

static const Scene *current, *pending;
static bool game_on;

const Scene *scene_current(void) { return current; }

void (*frame_watch)(void);
void (*quit_watch)(void);

void scene_set(const Scene *s) { pending = s; }
void frame_loop_game_on(void) { game_on = true; }

static struct {
	bool headless;
	uint64_t max_frames;
	uint64_t last;
	double acc;       /* (smooth motion's: the time not played yet) */
	FramePace pace;
} loop;

/* After one Escape: a strip over the picture until the second quits. */
static void quit_prompt_draw(void) {
	if (P.quit_prompt <= 0 || !R.data) return;
	/* (a run is saved from its first layer on: where MegaMan stands when he
	 * is free to move, or after a won battle's RESULT once he is, else at
	 * the last checkpoint) */
	bool saved = director_on_layer();
	int y = P.core_y + CORE_H - 30;
	fill_rect(0, y, P.w, saved ? 26 : 14, rgba(0, 0, 0, 200));
#ifdef __ANDROID__
	const char *again = P.quit_pad ? "Hold SELECT+START again to quit" : "Press Back again to quit";
#else
	const char *again = P.quit_pad ? "Hold SELECT+START again to quit" : "Press Esc again to quit";
#endif
	text_draw(P.w / 2, y + 2, again, WHITE, TEXT_CENTER);
	if (saved) text_draw(P.w / 2, y + 14, director_quit_where(), rgba(170, 200, 255, 255), TEXT_CENTER);
}

/* The scene's frame with no button down: another device's question over a
 * NetBattle, a dive or the Net Square, where others play on, takes the keys
 * and lets the game go on under it */
static void update_unpressed(void) {
	uint32_t *const keys[] = { &P.held, &P.pressed, &P.released, &P.repeat, &P.menu_held, &P.menu_pressed, &P.menu_repeat };
	enum { KEYS = sizeof keys / sizeof *keys };
	uint32_t were[KEYS];
	for (int i = 0; i < KEYS; ++i) { were[i] = *keys[i]; *keys[i] = 0; }
	current->update();
	for (int i = 0; i < KEYS; ++i) *keys[i] = were[i];
}

static bool others_play_on(void) { return online_visit_active() || online_visit_held() || online_visit_waiting(); }

/* One game frame: scenes, input, update, sound, drawing. False once the
 * frame budget of a headless run is spent. */
static bool game_frame(void) {
	if (pending) {
		if (current && current->leave) current->leave();
		current = pending;
		pending = NULL;
		if (current->enter) current->enter();
	}
	uint64_t t0 = SDL_GetPerformanceCounter();
	capture_input();
	platform_poll();
	capture_taps();
	/* (the touch controls' menu and the controls screen pause the game
	 * under them) */
	if (game_on) launcher_share_frame();
	bool over = options_shown() || touch_paused();
	bool beside = options_question_only() && !touch_paused() && others_play_on();
	if (options_shown()) options_update();
	else if (current && current->update && !touch_paused()) current->update();
	if (beside && current && current->update) update_unpressed();
	else if (over && current && current->held) current->held();
	audio_frame();
	if (frame_watch) frame_watch();
	uint64_t t1 = SDL_GetPerformanceCounter();
	platform_begin_frame();
	if (current && current->draw) current->draw();
	uint64_t part = frame_part_begin();
	platform_apply_effects();
	frame_part_end("effects", part);
	part = frame_part_begin();
	options_draw();
	frame_part_end("options", part);
	quit_prompt_draw();
	if (devtools_shot[0]) { platform_save_canvas(devtools_shot); devtools_shot[0] = 0; }
	capture_shots();
	platform_frame_parts(t1 - t0, SDL_GetPerformanceCounter() - t1);
	platform_end_frame();
	return !(loop.max_frames && P.frame >= loop.max_frames);
}

/* Seconds since the last call, from the performance counter. */
static double elapsed(void) {
	uint64_t now = SDL_GetPerformanceCounter();
	double dt = (double)(now - loop.last) / (double)SDL_GetPerformanceFrequency();
	loop.last = now;
	return dt;
}

/* Smooth motion (settings.ini), where a frame cannot stand a whole number
 * of refreshes (a display at a multiple of 60 Hz shows each for as long as
 * the next without it) */
static bool smooth(void) {
	int hz = platform_refresh();
	return !loop.headless && P.blend && (hz <= 0 || !frame_pace_stands(hz));
}

/* ... at each refresh of the display, the game frames due (two at most),
 * not shown, then the last two mixed by how far the next one is due. */
static bool blend_frames(void) {
	P.slow = 0;
	P.lets_go = false;
	if (loop.acc > 0.1) loop.acc = 1.0 / 60.0;
	for (int n = 0; n < 2 && loop.acc >= 1.0 / 60.0; ++n) {
		loop.acc -= 1.0 / 60.0;
		P.skip_present = true;
		bool go = game_frame();
		P.skip_present = false;
		if (!go || P.quit) return false;
	}
	platform_present_blend(loop.acc * 60.0);
	return true;
}

/* The game frames due now, 60 a second (frame_pace.h): paced by the
 * display's refreshes, or by the clock where others play on and in a
 * headless game's visit to them. False as the game ends. */
static bool paced_frames(void) {
	PaceHow how = {
		.stands = loop.headless ? 0 : frame_pace_stands(platform_refresh()),
		.clock = loop.headless || others_play_on(),
		/* (the GBA core on a thread of its own sets the pace: a frame
		 * played unshown would cost it a whole frame, drawn aside) */
		.shown = emu_threaded(),
	};
#ifdef __EMSCRIPTEN__
	how.called = true;
#endif
	PaceStep now = frame_pace(&loop.pace, elapsed(), how);
	P.slow = frame_pace_slow(&loop.pace);
	P.lets_go = frame_pace_lets_go(&loop.pace);
	P.lost = (unsigned)(frame_pace_lost(&loop.pace) * 1000 / 60);
	if (now == PACE_WAIT) SDL_Delay(1);
	if (now == PACE_AGAIN && !how.called) platform_present_now();
	if (now == PACE_WAIT || now == PACE_AGAIN) return true;
	if (now == PACE_TWO) {
		P.skip_present = true;
		bool go = game_frame();
		P.skip_present = false;
		if (!go || P.quit) return false;
	}
	return game_frame();
}

#ifndef __EMSCRIPTEN__
/* The native loop: 60 game frames a second (as fast as it can headless). */
static bool step(void) {
#ifdef CW_IOS
	/* (sent to the background: the run kept where MegaMan stands, as a
	 * quit keeps it, for iOS may end the app there unasked; and nothing
	 * drawn, which iOS refuses an app it cannot see, till it comes back) */
	if (P.background) {
		static bool kept;
		if (!kept && current == &scene_emu) emu_keep_run();
		kept = true;
		SDL_Delay(50);
		platform_poll();
		if (!P.background) { kept = false; loop.last = SDL_GetPerformanceCounter(); loop.acc = 0; frame_pace_reset(&loop.pace); }
		return true;
	}
#endif
	if (smooth()) {
		loop.acc += elapsed();
		uint64_t t0 = SDL_GetPerformanceCounter();
		if (!blend_frames()) return false;
		/* (a display that does not hold a present to its refresh: a
		 * millisecond at least between them) */
		if ((SDL_GetPerformanceCounter() - t0) * 1000 < SDL_GetPerformanceFrequency()) SDL_Delay(1);
		return true;
	}
	/* (a Net Square visit at the clock's pace: headless clients meet there;
	 * and a dive's party's field, which runs at the clock's pace, so that a
	 * batch of frames lasts as long headless as on a screen) */
	if (!loop.headless || online_visit_active() || online_visit_held() || (getenv("CYBERWORLD_AUDIO_DUMP") && !audio_offline())) return paced_frames();
	return game_frame();
}
#else
/* The browser's frame, called once a refresh (60, 120 or 144 a second). */
static void web_frame(void) {
	/* (the page's menu open: nothing runs, and the time it held is not caught up) */
	if (P.paused) { elapsed(); loop.acc = 0; frame_pace_reset(&loop.pace); return; }
	bool go;
	if (smooth()) { loop.acc += elapsed(); go = blend_frames(); }
	else go = paced_frames();
	if (!go || P.quit) { emscripten_cancel_main_loop(); platform_shutdown(); }
}
#endif

#ifndef __EMSCRIPTEN__
/* The game's end: BN6's core's thread (emu.c) */
static void cores_quit(void) { battle_clip_close(); emu_quit(); }

/* SIGTERM or SIGINT (a launcher closing the port, a terminal's Ctrl+C):
 * the loop ends at a frame's end and the run is kept */
static volatile sig_atomic_t quit_signal;
#ifndef CW_CONSOLE
static void on_quit_signal(int sig) { (void)sig; quit_signal = 1; }
#endif
#endif

/* The loop itself: quit signals heard, remote play's pipes opened, and at
 * its end the run kept where MegaMan stands. */
int frame_loop(bool headless, uint64_t max_frames) {
#if defined(_WIN32)
	signal(SIGTERM, on_quit_signal);
	signal(SIGINT, on_quit_signal);
#elif !defined(__EMSCRIPTEN__) && !defined(CW_CONSOLE)
	/* (no SA_RESTART: a remote game waiting in read() wakes up to quit) */
	struct sigaction sa;
	memset(&sa, 0, sizeof sa);
	sa.sa_handler = on_quit_signal;
	sigaction(SIGTERM, &sa, NULL);
	sigaction(SIGINT, &sa, NULL);
#endif
	if (!capture_start()) return 1;
	loop.headless = headless;
	loop.max_frames = max_frames;
	loop.last = SDL_GetPerformanceCounter();
#ifdef __EMSCRIPTEN__
	/* the browser calls in once per display frame */
	emscripten_set_main_loop(web_frame, 0, 1);
#else
	while (!P.quit && !quit_signal && step()) {}
	/* a run on a layer is kept where MegaMan stands (a Net Square visit's
	 * connection closed first: its gate's checkpoint stays) */
	launcher_share_end();
	online_visit_shutdown();
	if (current == &scene_emu) emu_keep_run();
	if (quit_watch) quit_watch();
	/* (the game's song carried under a screen let go before its core: the
	 * sound's thread reads that core's ROM, audio.h) */
	music_carry_drop();
	cores_quit();
#endif
	platform_shutdown();
	return capture_code();
}
