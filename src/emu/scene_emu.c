/* The running game in the window: the core's frame in the 240x160 view,
 * its sound on the audio device and the port's buttons as GBA keys. */
#include <SDL.h>

#include "audio.h"
#include "boot.h"
#include "cinema.h"
#include "autopilot.h"
#include "debug.h"
#include "devtools.h"
#include "pet.h"
#include "director.h"
#include "emu.h"
#include "fast_forward_game.h"
#include "game.h"
#include "game_hooks.h"
#include "gfx.h"
#include "online_visit.h"
#include "platform.h"
#include "rom.h"
#include "second.h"
#include "tour.h"
#include "xinstall.h"
#ifdef __3DS__
#include "start_3ds.h"
#endif

/* (a part of the frame timed for the frame log, where it is on: platform.h, frame_log_part) */
#define TIMED(name, call) do { \
		uint64_t t0_ = frame_part_begin(); \
		const char *was_ = emu_draw_part; \
		emu_draw_part = name; \
		call; \
		emu_draw_part = was_; \
		frame_part_end(name, t0_); \
	} while (0)


bool emu_resume_requested;
bool emu_from_title;
bool emu_start_in_town;
bool emu_start_at_home;
bool emu_story;

const char *emu_saved_place(uint32_t seed, int depth, bool *home, int *area) { return director_saved_place(seed, depth, home, area); }

static uint32_t keys_from_buttons(void) {
	static const struct { int btn; uint32_t key; } map[] = {
		{ BTN_A, KEY_A }, { BTN_B, KEY_B }, { BTN_SELECT, KEY_SELECT }, { BTN_START, KEY_START },
		{ BTN_RIGHT, KEY_RIGHT }, { BTN_LEFT, KEY_LEFT }, { BTN_UP, KEY_UP }, { BTN_DOWN, KEY_DOWN },
		{ BTN_R, KEY_R }, { BTN_L, KEY_L },
	};
	uint32_t k = 0;
	for (size_t i = 0; i < sizeof map / sizeof *map; ++i)
		if (btn_held(map[i].btn)) k |= map[i].key;
	return k;
}

/* The picture stays black until the run's first map has loaded (the boot
 * state's own screen shows meanwhile: its backdrop is bright green), then
 * fades in. */
#define REVEAL_FRAMES 16
static int revealed;   /* frames since the first map showed, 0 not yet */
static bool started;   /* (the core on its own thread: a frame begun since enter) */

static void enter(void) {
	revealed = 0;
	started = false;
	/* (the second screen, issue #72: the 3DS's bottom one, a display
	 * beside an Android handheld's) */
	platform_second_screen(second_draw, second_changed);
	/* (making a run's net takes a while on a slow machine: twenty seconds
	 * of black on a 3DS read as a hang) */
	platform_begin_frame();
	fill_rect(0, 0, P.w, P.h, BLACK);
	text_draw(P.w / 2, P.h / 2 - 8, "Building the net...", WHITE, TEXT_CENTER);
	platform_present_now();
	if (!emu_init(R.data, ROM_SIZE)) { fprintf(stderr, "the GBA core did not start (too little memory?)\n"); return; }
	devtools_core_started();
	/* (other games' virus families in BN6's battle engine first: the ROM
	 * copy's patches, the same at every boot; docs/multirom/) */
	xinstall_core(dev.xcontrol ? XVIRUS_CONTROL : dev.nofamilies ? XVIRUS_NONE : XVIRUS_FAMILIES,
		dev.xnavicontrol ? XNAVI_CONTROL : dev.nonavis ? XNAVI_NONE : XNAVI_BN5);
#ifdef __3DS__
	/* (what the core's copy and the installs left of the heap, BN5's or
	 * not: 3ds/README.md, Testing on a 3DS) */
	char heap[120];
	start_3ds_heap(heap, sizeof heap);
	printf("3ds: the core started, the installs done; %s\n", heap);
#endif
	game_hooks_install();
	music_ds_install();
	effects_ds_install();
	emu_video_before_frame(emu_picture_prepare);
	cinema_reset();
	if (emu_resume_requested) {
		emu_resume_requested = false;
		game_hooks_after_boot();
		if (director_resume()) online_visit_resumed();
		else {
			/* (a checkpoint that did not load: the title says so, the
			 * run kept as it was, never BN6's own title under the
			 * black, issue #1000) */
			director_stop();
			title_unloaded = true;
			scene_set(&scene_title);
			return;
		}
	} else {
		director_before_boot();
		emu_boot(devtools_boot_from());
		game_hooks_after_boot();
		if (emu_start_in_town) director_start_run();
		else director_start_layer();
		if (emu_start_at_home) director_dev_home();
		emu_start_in_town = emu_start_at_home = false;
	}
	audio_external(emu_audio_read);
}

static void leave(void) {
	director_archive_close();
	if (!title_summary) battle_clip_close();
	music_fast_drop();
	music_carry_drop();
	music_ds_drop();
	effects_ds_drop();
	director_duty_shut();
	pet_leave();
	director_pick_shut();
	director_fork_shut();
	director_requests_shut();
	director_duel_shut();
	director_spar_shut();
	director_den_shut();
	director_camp_shut();
	online_visit_shutdown();
	audio_external(NULL);
	platform_second_screen(NULL, NULL);
}

/* The player's B turned round on the field where Options' Run is Always
 * (field_run.c); the autopilot's keys are its own, B held to run */
static uint32_t field_run(uint32_t keys) { return autopilot_on() ? keys : director_run_keys(keys); }

static uint32_t frame_keys(void) {
	/* (BN6's save holding the RAM masked: the player's keys as they are,
	 * none of ours read from it, save_mask.h) */
	if (save_masked()) return autopilot_on() ? 0 : keys_from_buttons();
	uint32_t keys = autopilot_on() ? autopilot_keys() : capsule_keys(keys_from_buttons());
	/* (in the Net Square the run's own keys rest: docs/online/) */
	if (online_visit_away()) return field_run(online_visit_keys(keys));
	if (director_keynote_on()) return director_keynote_keys(keys);
	/* (the Battle Lab's folder in BN6's own editor, docs/game/battle-lab.md: its keys alone, no screen of ours over it) */
	if (director_lab_editing()) return director_lab_edit_keys(keys);
	/* (the dev menu's keys first: its A is never a dive's A on a diver) */
	keys = director_keys(pet_keys(online_visit_keys(devtools_keys(keys))));
	director_before_keys(keys);
	return field_run(keys);
}

/* What follows a frame of the game: the run's logic on it. Not while
 * BN6's save holds the RAM masked (save_mask.h, issue #734): read then, its
 * bytes are the save's key's bits, and written, they come out inverted by
 * them as it unmasks; the logic takes the frames up once it is whole, the
 * hooks' events still queued. */
static void after_frame(void) {
	if (save_masked()) return;
	xchips_shown_see();
	TIMED("online", online_visit_update());
	if (online_visit_away()) { pet_away(); music_ds_frame(); TIMED("second", second_update()); emu_debug_frame(); return; }
	if (director_keynote_on()) { TIMED("keynote", director_keynote_frame()); music_ds_frame(); TIMED("second", second_update()); emu_debug_frame(); return; }
	director_see();
	director_update();
	director_lab_watch();
	director_hold_watch();
	director_settle_watch();
	pet_update();
	music_ds_frame();
	devtools_update();
	tour_update();
	cinema_update();
	second_update();
	emu_debug_frame();
	/* (deleted, and Dad's base camp sees it: a new game for the scene, as a run's start has) */
	if (!director_camp_boots()) return;
	director_before_boot();
	emu_boot(NULL);
	game_hooks_after_boot();
	director_camp_booted();
}

/* The GBA's reset chord belongs to the run's title (issue #113): checked
 * on the player's mapped buttons before the PET, the map and the cinema
 * take keys, and before the core sees them. The last checkpoint stays as
 * it was, as a quit in a battle leaves it: CONTINUE takes the run up
 * through the director, where BN6's own title would start on the map
 * tables the run has taken over. */
/* The game left for the run's title: a Net Square visit's connection
 * closed, the director stopped, the checkpoint as it stands. */
static void to_title(void) {
	director_archive_close();
	director_keynote_end();
	online_visit_shutdown();
	emu_sync();
	director_stop();
	cinema_reset();
	started = false;
	P.quit_prompt = 0;
	scene_set(&scene_title);
}

static bool soft_reset(void) {
	uint32_t chord = KEY_A | KEY_B | KEY_SELECT | KEY_START;
	static bool from_square;
	if ((keys_from_buttons() & chord) != chord) { from_square = false; return false; }
	/* (in the Net Square: back to the gate's checkpoint, as Leave; the
	 * chord still held after it is no reset, and BN6 never sees it, whose
	 * own soft reset it is) */
	if (from_square) return true;
	director_archive_close();
	if (online_visit_away()) { online_visit_leave(VISIT_END_LEFT); from_square = true; return true; }
	to_title();
	return true;
}

#define SETTLE_MOST 600   /* frames run on at most: a won battle's RESULT paged and the way to the map took about 200 (session 76), a layer's exit to the next layer's map about 250 */

/* The quit's save waits for MegaMan free; on a won battle's way back to
 * the map (its RESULT, the fade, the map's entry) the game is run on to
 * him free first, unseen and unheard, so the battle and its reward are
 * kept with the run, and so through a layer's exit to the next layer
 * (director_settle.c). On the core's own thread, the
 * frame begun last is ended and its logic run first, and the next update
 * begins afresh. */
#define SAVE_RUN_MOST 120   /* frames run on at most for BN6's save to unmask: some eight a trade's took (issue #734) */

/* BN6's save under way at a quit: the game run on through it, unseen and
 * unheard, so that what is kept is read from the RAM whole, and no state is
 * saved with it masked */
static void save_runs_out(void) {
	if (!save_masked()) return;
	if (emu_threaded() && started) after_frame();
	started = false;
	int n = 0;
	for (; n < SAVE_RUN_MOST && save_masked(); ++n) {
		emu_frame_as(0, EMU_FRAME_UNSHOWN | EMU_FRAME_UNHEARD);
		emu_sync();
		after_frame();
	}
	printf("quit: BN6's save run on %d frames, its RAM %s\n", n, save_masked() ? "still masked" : "whole");
}

void emu_keep_run(void) {
	director_archive_close();
	director_keynote_end();
	/* (fast forward's music given back: the game's own kept where it was heard) */
	music_fast_held();
	save_runs_out();
	if (!director_can_suspend() && director_settles()) {
		emu_sync();
		if (emu_threaded() && started) after_frame();
		started = false;
		director_settling(true);
		int n = 0;
		for (; n < SETTLE_MOST && director_settles() && !director_can_suspend(); ++n) {
			emu_frame_as(director_settle_keys(n), EMU_FRAME_UNSHOWN | EMU_FRAME_UNHEARD);
			emu_sync();
			after_frame();
		}
		director_settling(false);
		printf("quit: the game run on %d frames, MegaMan %s\n", n, director_can_suspend() ? "free" : "still held");
	}
	director_suspend();
}

/* Options' Return to title (options.c; docs/engine/settings-screens.md,
 * Return to title): offered wherever the game is the scene but in the Net
 * Square, whose own Leave is the way out of it. */
bool emu_title_offered(void) {
	return scene_current() == &scene_emu && !online_visit_away() && !online_visit_held() && !online_visit_waiting();
}

/* ... where the run goes on from, the quit prompt's own line */
const char *emu_title_where(void) { return director_on_layer() ? director_quit_where() : NULL; }

/* ... and its Yes: the run kept as a quit keeps it, where the soft reset
 * leaves the last checkpoint, then the title on its menu, CONTINUE and
 * SAVES' key a press away */
void emu_to_title(void) {
	emu_keep_run();
	title_menu = true;
	to_title();
}

#define LAB_LOAD_SPEED 24   /* the game's frames to one shown while a set's field comes up: about 200 of BN6's in a sixth of a second */
static int frames_speed(void) { return director_lab_loading() ? LAB_LOAD_SPEED : dev.speed; }
/* whether the i-th of the game's frames to the one shown runs: a speed's count of them (the Lab's ending as its field
 * is up), or fast forward's */
static bool frame_goes_on(int i, int speed) {
	if (i && (director_duel_shown() || director_cafe_playing() || director_duty_playing())) return false;
	return speed > 1 ? i < speed && !director_lab_shown() : fast_forward_goes_on(i);
}

/* the game held under a screen of the engine's this frame, and the scene's
 * own Options and the touch controls' menu (frame_loop.c): its music carried on
 * under it (audio.h, music_carry_held, music_ds_frame), where no screen plays its
 * own (the Jukebox) and no other core sounds (a NetBattle from the Net Square) */
static void held(void) {
	music_fast_held();
	pet_held();
	if (pet_plays_music() || online_visit_held() || online_visit_waiting()) { music_ds_hold(); return; }
	music_ds_frame();
	music_carry_held();
}

/* fast forward's state read before the update's frames (none at the dev
 * menu's speed), and its music: the song at the GBA's pace on the
 * engine's MP2K while it runs (audio.h, music_fast_update) */
static void fast_step(bool dev_fast) {
	if (!dev_fast) fast_forward_update();
	/* The garden's and the run's songs already run at normal speed on the engine's MP2K. */
	music_fast_update(!dev_fast && fast_forward_running() && !pet_plays_music());
}

/* A screen of the run's choices up, a reward pick or the ROUTE screen: its
 * keys the player's, or the autopilot's, which takes a row of each */
static bool choice_screen(void) {
	if (director_duel_shown()) { director_duel_keys(autopilot_on() ? KEY_B : keys_from_buttons()); return true; }
	if (director_requests_shown()) { director_requests_keys(keys_from_buttons()); return true; }
	bool pick = director_pick_shown();
	if (!pick && !director_fork_shown()) return false;
	uint32_t keys = autopilot_on() ? autopilot_keys() : keys_from_buttons();
	if (pick) director_pick_keys(keys);
	else director_fork_keys(keys);
	return true;
}

/* Screens that consume a frame while the GBA is held. The archive can
 * close during an online update, before the screen gets the keys. */
static bool panel_frame(void) {
	if (director_archive_shown()) {
		emu_sync();
		if (online_visit_away()) online_visit_update();
		if (director_archive_shown()) director_archive_update(keys_from_buttons());
		return true;
	}
	if (choice_screen()) return true;
	if (director_cafe_playing()) director_cafe_keys(keys_from_buttons());
	else if (director_duty_playing()) director_duty_keys(keys_from_buttons());
	else if (director_den_shown()) director_den_keys(keys_from_buttons());
	else if (director_spar_shown()) director_spar_keys(keys_from_buttons());
	else if (director_lab_shown()) director_lab_keys(keys_from_buttons());
	else return false;
	return true;
}

static void update(void) {
	emu_drawing = false;
	director_fork_tick();
	if (soft_reset()) return;
	if (battle_clip_update(false)) { music_ds_hold(); return; }
	/* (a NetBattle from the Net Square: the game's core holds still under it) */
	if (online_visit_held()) { music_fast_held(); music_ds_hold(); online_visit_held_frame(keys_from_buttons()); return; }
	/* (the link to the Square dropped: the game's core holds still under the wait) */
	if (online_visit_waiting()) { music_fast_held(); music_ds_hold(); online_visit_wait_frame(); return; }
	if (panel_frame()) { held(); return; }
	/* (the PET's Jukebox or Library up: the game's core, its music with it, holds still under it) */
	if (pet_holds()) {
		held();
		/* (the Library's chip under the cursor on the second screen: read again while the game holds) */
		if (pet_second_follows()) {
			second_update();
			platform_second_screen_draw();
		}
		return;
	}
	if (!autopilot_on() && !devtools_open() && capsule_input()) { held(); return; }
	/* (the second screen first, from what the last update saw: the GBA's
	 * frame runs on beside it, where the reads below would wait for it) */
	TIMED("second screen", platform_second_screen_draw());
	/* (several of the game's frames to one shown: the dev menu's speed, or
	 * fast forward where it may run, fast_forward_game.h) */
	/* (the Battle Lab's builder bringing a set's field up: BN6's battle opening run through at once, lab_battle.h) */
	int speed = frames_speed();
	bool dev_fast = speed > 1;
	/* the core on a thread of its own (emu.c): the frame done taken in,
	 * then the next begun, which runs while this one is drawn; keys, frames
	 * and the logic keep their order */
	if (emu_threaded()) {
		if (devtools_open()) { frame_keys(); held(); return; }
		music_carry_resume();
		fast_step(dev_fast);
		for (int i = 0; frame_goes_on(i, speed); ++i) {
			if (started) TIMED("director", after_frame());
			/* (without its picture where our start menu stands still over it, pet.h; fast forward's own frames
			 * without one stay as they were on this thread, every one drawn) */
			emu_frame_as(cinema_keys(frame_keys()), dev_fast ? 0 : (fast_forward_how(i) & ~(unsigned)EMU_FRAME_UNSHOWN) | pet_frame_how() | director_frame_how());
			started = true;
		}
		if (revealed || director_arrived()) ++revealed;
		return;
	}
	uint32_t keys = frame_keys();
	if (devtools_open()) { held(); return; }   /* the game holds still under the dev menu */
	music_carry_resume();
	fast_step(dev_fast);
	for (int i = 0; frame_goes_on(i, speed); ++i) {
		/* (the way into BN6's folder editor is pressed a frame at a time, run through at once: its keys each frame) */
		if (i && director_lab_editing()) keys = frame_keys();
		emu_frame_as(cinema_keys(keys), dev_fast ? 0 : fast_forward_how(i) | director_frame_how());
		TIMED("director", after_frame());
	}
	if (revealed || director_arrived()) ++revealed;
}

/* The engine's own drawing over the game's picture, each part timed */
static void overlays_draw(void) {
	TIMED("patrol", director_draw_patrol());   /* (they stand on the layer's floor, under every card and note) */
	TIMED("pad", director_draw_leave_light());
	TIMED("cinema", cinema_draw());
	TIMED("camp", director_draw_camp());
	TIMED("request clear", director_draw_request_clear());
	TIMED("map", director_draw_map());
	TIMED("archive", director_draw_archive());
	TIMED("counts", director_draw_counts());
	TIMED("fast forward", fast_forward_draw());
	TIMED("bug note", director_draw_bug_note());
	TIMED("duel", director_draw_duel());
	TIMED("opbattle", director_draw_op_battle());
	TIMED("board", director_draw_board());
	TIMED("echo", director_draw_echo());
	TIMED("tent", director_draw_tent());
	TIMED("dev tools", devtools_draw());
	TIMED("visit", online_visit_draw());
	TIMED("capsule", capsule_draw());
	TIMED("pet", pet_draw());
	TIMED("pick", director_draw_pick());
	TIMED("fork", director_draw_fork());
	TIMED("requests", director_draw_requests());
	TIMED("radio", director_draw_radio());
	TIMED("lab", director_draw_lab());
	TIMED("spar", director_draw_spar());
	TIMED("cafe", director_draw_cafe());
	TIMED("duty", director_draw_duty());
	TIMED("den", director_draw_den());
	battle_clip_draw(P.core_x, P.core_y + CORE_H - 8, false);
}

static void draw(void) {
	emu_drawing = true;   /* (until the frame is shown, frame_log_drawn: the second screen's too) */
	if (!emu_ready()) return;
	if (online_visit_held()) { online_visit_draw(); return; }
	int dx = 0, dy = 0;
	cinema_offset(&dx, &dy);
	if (dx || dy) gfx_clip(&(SDL_Rect){ P.core_x, P.core_y, EMU_W, EMU_H });
	TIMED("picture", emu_picture_draw(P.core_x + dx, P.core_y + dy));
	if (dx || dy) gfx_clip(NULL);
	if (!revealed) { fill_rect(P.core_x, P.core_y, EMU_W, EMU_H, BLACK); return; }
	if (revealed < REVEAL_FRAMES) { P.fx_fade = REVEAL_FRAMES - revealed; P.fx_fade_color = BLACK; }
	if (director_archive_shown()) { director_archive_draw(); return; }
	if (online_visit_away()) { TIMED("square", online_visit_draw()); return; }
	if (director_keynote_shown()) fast_forward_draw();
	else overlays_draw();
	TIMED("keynote", director_keynote_draw());
}

const Scene scene_emu = { "emu", enter, update, draw, leave, held };
