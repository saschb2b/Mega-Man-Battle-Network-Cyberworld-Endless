/* Headless runs' input and pictures (build.py shot, tools/play.py):
 * scripted buttons, fingers and keys, the random-input bot, remote play's
 * batches over a pipe, and the canvas, the screen and the second screen
 * saved at given frames. */
#include "capture.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
/* (remote play: where a pipe can be made, mkfifo) */
#if !defined(__EMSCRIPTEN__) && !defined(_WIN32) && !defined(__3DS__) && !defined(__SWITCH__) && !defined(__vita__) && \
	!defined(__PSP__) && !defined(CW_PS5)
#define REMOTE_PLAY 1
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>
#endif

#include "debug.h"
#include "devtools.h"
#include "director.h"
#include "director_hold.h"
#include "display.h"
#include "emu.h"
#include "flags.h"
#include "game.h"
#include "online_chat.h"
#include "padmap.h"
#include "pads.h"
#include "platform.h"
#include "screen_name.h"
#include "soulproxy.h"
#include "swap_dev.h"
#include "talk.h"
#include "voxel_scene.h"
#include "walk_watch.h"
#include "xbracket.h"

/* ---- scripted input and captures for headless tests ---- */
/* A step holds buttons for some frames; one of no frames takes a picture
 * or writes the state instead (remote play). */
typedef struct { int frames; uint32_t buttons; uint64_t pad; int key; char shot[160], second[160], state[160], dump[160], foes[64], swap[48], status[48], xrecord[32], bracket[64], chip[24], trade[40], reconnect[16], by[16], board[16], camera[8], drop[160], look[32], keynote[24]; int place[4], flags[3], stap[3], cross, folder, emote, sig, onehit; unsigned hold; bool asked, placed, flagged, battle, held, lab, ahead, home; } InputStep;
/* (the steps taken from the heap by the first script, as only headless
 * tests and remote play have one: a megabyte no game holds otherwise) */
#define SCRIPT_MAX 1024
static InputStep *script;
static int script_len, script_pos, script_left;

/* "UP+A": the GBA's buttons injected as held, "AHEAD" the d-pad the way
 * MegaMan faces as each frame begins, "ASKED" the key the area's game asks
 * for (area_game.h); "pad.x", "pad.-lefty" a
 * virtual controller's (--pad), and "key.K" a key, through SDL as a
 * player's are (the controls screen and the maps in tests) */
static void parse_buttons(const char *s, InputStep *step) {
	static const struct { const char *n; uint32_t b; } names[] = {
		{ "UP", BTN_UP }, { "DOWN", BTN_DOWN }, { "LEFT", BTN_LEFT }, { "RIGHT", BTN_RIGHT },
		{ "A", BTN_A }, { "B", BTN_B }, { "L", BTN_L }, { "R", BTN_R }, { "START", BTN_START }, { "SELECT", BTN_SELECT },
		{ "FAST", BTN_FAST },
		{ "CAPSULE", BTN_CAPSULE },
	};
	char buf[128];
	snprintf(buf, sizeof buf, "%s", s);
	char *save = NULL;
	for (char *t = strtok_r(buf, "+", &save); t; t = strtok_r(NULL, "+", &save)) {
		int in = !SDL_strncasecmp(t, "pad.", 4) ? padmap_input(t + 4) : PAD_NONE;
		/* (a raw joystick's: --pad raw, "pad.b9", "pad.h0.1") */
		if (in == PAD_NONE && !SDL_strncasecmp(t, "pad.", 4)) in = padmap_input_of(PAD_FAMILY_RAW, t + 4);
		if (in != PAD_NONE) step->pad |= (uint64_t)1 << in;
		if (!SDL_strncasecmp(t, "key.", 4)) step->key = SDL_GetScancodeFromName(t + 4);
		/* (the d-pad held the way MegaMan faces: a walk on from the "by" step, wherever the layer's seed laid it) */
		if (!strcmp(t, "AHEAD")) step->ahead = true;
		if (!strcmp(t, "ASKED")) step->asked = true;
		for (size_t i = 0; i < sizeof names / sizeof *names; ++i)
			if (!strcmp(t, names[i].n)) step->buttons |= names[i].b;
	}
}

/* a step that takes MegaMan somewhere: "sig" (the layer's signature), "glitch"
 * (by the Glitch warp), "guardian" (the run's next guardian's layer); 0 none */
static int sig_step(const char *tok) {
	static const char *const names[] = { "sig", "glitch", "guardian" };
	for (int k = 0; k < 3; ++k)
		if (!strcmp(tok, names[k])) return k + 1;
	return 0;
}

/* a step of one word with no argument: "battle", "home" */
static bool bare_step(const char *tok, InputStep *s) {
	if (!strcmp(tok, "battle")) s->battle = true;
	else if (!strcmp(tok, "home")) s->home = true;
	else return false;
	return true;
}

/* "place X Y FACING", or "place X Y FACING panel": at the centre of the
 * panel that holds (X, Y), a wall beside it never nudging MegaMan across a
 * panel's edge (director_dev_place_panel); false where it is not whole */
static bool place_parse(const char *words, InputStep *s) {
	char panel[8] = "";
	int n = sscanf(words, "%d %d %d %7s", &s->place[0], &s->place[1], &s->place[2], panel);
	s->place[3] = n == 4 && !strcmp(panel, "panel");
	return n >= 3;
}

/* a dev step that takes its words whole ("foes SPEC", "status SPEC",
 * "swap FORMS", "xrecord ADDR", "chip ID CODE [N]" or "chip ID", "cross F", "folder K", "onehit", "wipe", "by NAME"), into its step;
 * false where `tok` is none */
static bool text_step(const char *tok, InputStep *s) {
	/* (onehit 1: every foe held at 1 HP; 2, wipe: every foe's HP 0) */
	if (!strcmp(tok, "onehit")) s->onehit = 1;
	else if (!strcmp(tok, "wipe")) s->onehit = 2;
	else if (!strncmp(tok, "foes ", 5)) snprintf(s->foes, sizeof s->foes, "%s", tok + 5);
	/* (the foes as the Battle Lab's test battle: lab_battle.h) */
	else if (!strncmp(tok, "lab ", 4)) { snprintf(s->foes, sizeof s->foes, "%s", tok + 4); s->lab = true; }
	else if (!strncmp(tok, "swap ", 5)) snprintf(s->swap, sizeof s->swap, "%s", tok + 5);
	else if (!strncmp(tok, "status ", 7)) snprintf(s->status, sizeof s->status, "%s", tok + 7);
	else if (!strncmp(tok, "xrecord ", 8)) snprintf(s->xrecord, sizeof s->xrecord, "%s", tok + 8);
	/* (BN4's bracket screen moved into BN6: xbracket.h) */
	else if (!strncmp(tok, "bracket ", 8)) snprintf(s->bracket, sizeof s->bracket, "%s", tok + 8);
	else if (!strncmp(tok, "chip ", 5)) snprintf(s->chip, sizeof s->chip, "%s", tok + 5);
	/* (MegaMan beside the layer's first of a kind: director_dev_by) */
	else if (!strncmp(tok, "by ", 3)) snprintf(s->by, sizeof s->by, "%s", tok + 3);
	/* (on a dark layer's board, beside the nearest panel of a kind: director_dev_board) */
	else if (!strncmp(tok, "board ", 6)) snprintf(s->board, sizeof s->board, "%s", tok + 6);
	/* (BN6's camera left still, as a hold never let go left it: issue #1016's guard) */
	else if (!strncmp(tok, "camera ", 7)) snprintf(s->camera, sizeof s->camera, "%s", tok + 7);
	/* (MegaMan's look, "P,P,P,C,C,C" or "plain", into the slot worn: dev_look_step) */
	else if (!strncmp(tok, "look ", 5)) snprintf(s->look, sizeof s->look, "%s", tok + 5);
	/* (SciLab's keynote, "SCENE": from its start, or from that scene of it: director_dev_keynote) */
	else if (!strncmp(tok, "keynote ", 8)) snprintf(s->keynote, sizeof s->keynote, "%s", tok + 8);
	else if (!strncmp(tok, "cross ", 6)) s->cross = (int)strtol(tok + 6, NULL, 0);
	else if (!strncmp(tok, "folder ", 7)) s->folder = (int)strtol(tok + 7, NULL, 0);
	/* (Trade Central's screens in a run: trade_preview.h) */
	else if (!strncmp(tok, "trade ", 6)) snprintf(s->trade, sizeof s->trade, "%s", tok + 6);
	/* (the wait for a dropped link over the game: reconnect_preview.c) */
	else if (!strncmp(tok, "reconnect ", 10)) snprintf(s->reconnect, sizeof s->reconnect, "%s", tok + 10);
	/* (a file dropped on the window, through SDL as a player's is: the ROMs
	 * screen's a ROM, the title's and SAVES' a .cwsave) */
	else if (!strncmp(tok, "drop ", 5)) snprintf(s->drop, sizeof s->drop, "%s", tok + 5);
	/* (an emote sent in the Net Square, as the strip sends it: online_chat_emote) */
	else if (!strncmp(tok, "emote ", 6)) s->emote = 1 + (int)strtol(tok + 6, NULL, 0);
	/* (a tap on the second screen at its pixel, --second-size's or the 3DS's: the Square's palette) */
	else if (!strncmp(tok, "stap ", 5)) s->stap[2] = sscanf(tok + 5, "%d %d", &s->stap[0], &s->stap[1]) == 2;
	else return false;
	return true;
}

/* (... its steps that name something: a dev step's words) */
static bool named_step(const InputStep *s) {
	return s->foes[0] || s->swap[0] || s->status[0] || s->xrecord[0] || s->bracket[0] || s->chip[0] || s->trade[0] || s->reconnect[0] ||
		s->dump[0] || s->by[0] || s->board[0] || s->camera[0] || s->drop[0] || s->look[0] || s->keynote[0];
}

/* whether a step is one of the dev steps (no buttons, no frames of its own) */
static bool dev_step(const InputStep *s) {
	return s->placed || s->flagged || s->battle || s->home || s->cross || s->folder || s->sig || s->held ||
		s->onehit || s->emote || s->stap[2] || named_step(s);
}

/* "30:,2:A,10:,2:RIGHT" -> steps of (frames, buttons). */
/* the script's steps, from the heap at the first; false where there is none */
static bool script_room(void) {
	if (!script) script = calloc(SCRIPT_MAX, sizeof *script);
	return script != NULL;
}

static void parse_script(const char *spec) {
	if (!script_room()) return;
	char *copy = strdup(spec);
	char *tok = strtok(copy, ",");
	for (; tok && script_len < 512; tok = strtok(NULL, ",")) {
		char *colon = strchr(tok, ':');
		memset(&script[script_len], 0, sizeof script[script_len]);
		InputStep *s = &script[script_len];
		s->frames = atoi(tok);
		/* (remote play's dev steps too, as "0:place X Y FACE", "0:flags
		 * FROM TO 1|0", "0:battle", "0:foes 200@52/01@43", "0:xrecord
		 * 811DD90", "0:status freeze 90", "0:cross 8", "0:sig" and "0:glitch": a scripted
		 * capture of a set piece puts MegaMan at it, of a battle starts the
		 * layer's next, one of the given foes or one of BN5's records in BN6's
		 * engine, of a status gives the battle's enemies one, of a cross
		 * commits the next Cross chosen as that form, of a layer's signature
		 * puts him in it, of the Glitch warp or its copy by it; "300:battle" waits its 300 frames first; "0:dump
		 * PREFIX" the video memory, as remote play's) */
		if (colon && !strncmp(colon + 1, "dump ", 5)) snprintf(s->dump, sizeof s->dump, "%s", colon + 6);
		else if (colon && !strncmp(colon + 1, "place ", 6)) s->placed = place_parse(colon + 7, s);
		else if (colon && !strncmp(colon + 1, "flags ", 6)) s->flagged = sscanf(colon + 7, "%i %i %i", &s->flags[0], &s->flags[1], &s->flags[2]) == 3;
		else if (colon && bare_step(colon + 1, s)) {}
		else if (colon && text_step(colon + 1, s)) {}
		else if (colon && sig_step(colon + 1)) s->sig = sig_step(colon + 1);
		else if (colon && !strncmp(colon + 1, "stuck ", 6)) s->held = (s->hold = held_parse(colon + 7)) != 0;
		else if (colon) parse_buttons(colon + 1, s);
		if (dev_step(s) && s->frames > 0 && script_len + 1 < 512) {
			script[script_len + 1] = *s;
			script[script_len + 1].frames = 0;
			*s = (InputStep){ .frames = s->frames };
			++script_len;
		}
		++script_len;
	}
	if (tok) {   /* a script past the table's limit is refused, not cut short: it would pass for a game that stood still */
		int given = 1;
		for (const char *c = spec; *c; ++c) given += *c == ',';
		fprintf(stderr, "--input: %d steps; the limit is 512 (a capture never runs a script cut short)\n", given);
		exit(2);
	}
	free(copy);
	script_left = script_len ? script[0].frames : 0;
}

/* --taps "FRAME:X,Y[>X2,Y2];...": a finger at screen pixel (X, Y) at
 * FRAME, held six frames, or dragged to (X2, Y2) over twenty, then lifted
 * (the touch controls, their menu and its editor in headless tests) */
typedef struct { int frame, x0, y0, x1, y1; bool drag; } Tap;
static Tap taps[32];
static int ntaps;

static void parse_taps(const char *spec) {
	char *copy = strdup(spec), *save = NULL;
	for (char *t = strtok_r(copy, ";", &save); t && ntaps < 32; t = strtok_r(NULL, ";", &save)) {
		Tap *p = &taps[ntaps];
		int n = sscanf(t, "%d:%d,%d>%d,%d", &p->frame, &p->x0, &p->y0, &p->x1, &p->y1);
		if (n < 3) continue;
		p->drag = n == 5;
		if (!p->drag) { p->x1 = p->x0; p->y1 = p->y0; }
		++ntaps;
	}
	free(copy);
}

void capture_taps(void) {
	for (int i = 0; i < ntaps; ++i) {
		const Tap *t = &taps[i];
		int len = t->drag ? 20 : 6, f = (int)P.frame - t->frame;
		if (f < 0 || f > len) continue;
		uint32_t type = f == 0 ? SDL_FINGERDOWN : f == len ? SDL_FINGERUP : SDL_FINGERMOTION;
		platform_finger(type, 900 + i, t->x0 + (t->x1 - t->x0) * (float)f / len, t->y0 + (t->y1 - t->y0) * (float)f / len);
	}
}

static uint32_t bot_seed;
static uint32_t bot_buttons;

/* Random-input bot for soak tests: never pauses, mashes everything else. */
static void bot_tick(void) {
	if (P.frame % 6 == 0) {
		bot_seed = bot_seed * 1103515245u + 12345u;
		uint32_t r = bot_seed >> 8;
		bot_buttons = 0;
		static const uint32_t dirs[8] = { BTN_UP, BTN_DOWN, BTN_LEFT, BTN_RIGHT, BTN_UP | BTN_RIGHT, BTN_DOWN | BTN_LEFT, 0, BTN_RIGHT };
		bot_buttons |= dirs[r & 7];
		if ((r >> 3) % 3 == 0) bot_buttons |= BTN_A;
		if ((r >> 5) % 4 == 0) bot_buttons |= BTN_B;
		if ((r >> 7) % 9 == 0) bot_buttons |= BTN_L;
	}
	platform_inject(bot_buttons);
}

/* What a player sees, in words (remote play's state file). */
static void write_state(const char *path) {
	FILE *f = fopen(path, "w");
	if (!f) return;
	fprintf(f, "frame %llu\nscene %s\n", (unsigned long long)P.frame, scene_current() ? scene_current()->name : "none");
	fprintf(f, "screen %s\n", screen_name());
	fprintf(f, "uidensity %d\n", P.density ? P.density : 1);
	if (scene_current() == &scene_emu) director_describe(f);
	walk_watch_describe(f);
	voxel_scene_describe(f);
	/* (online play's lines: the visit, the Square, a trade, a NetBattle) */
	if (scene_current() == &scene_emu) online_screen_describe(f);
	/* (the title's step and its menu's row: a scenario's way through it) */
	if (scene_current() == &scene_title) title_describe(f);
	title_summary_describe(f);
	battle_clip_describe(f);
	if (scene_current() == &scene_title) title_unloaded_describe(f);
	screens_describe(f);
	fclose(f);
}

/* The steps that put MegaMan somewhere on the layer: in its signature, by
 * the Glitch warp, beside something that stands on it, beside a panel of a
 * dark layer's board */
static void place_steps(const InputStep *s) {
	if (s->sig == 1) director_dev_signature();
	if (s->sig == 2) director_dev_glitch();
	if (s->sig == 3) director_dev_guardian();
	if (s->by[0]) director_dev_by(s->by);
	if (s->board[0]) director_dev_board(s->board);
	if (!strcmp(s->camera, "still")) director_dev_camera_still();
	if (s->look[0]) dev_look_step(s->look);
	if (s->keynote[0]) director_dev_keynote(s->keynote);
}

/* A step's dev steps on the game: a battle, foes, a record of BN5's, a
 * status, a chip, the form the next Cross chosen takes (soulproxy.h), the
 * signature, the run saved with MegaMan held (a CONTINUE's recovery, issue
 * #23), its enemies held at 1 HP */
static void emu_steps(const InputStep *s) {
	if (s->battle) director_dev_battle();
	if (s->home && !director_dev_go_home()) fprintf(stderr, "home: only from a layer's map\n");
	if (s->foes[0] && s->lab) director_dev_lab(s->foes);
	else if (s->foes[0]) director_dev_foes(s->foes);
	if (s->swap[0]) swap_dev_step(s->swap);
	if (s->xrecord[0]) director_dev_xrecord(s->xrecord);
	if (s->bracket[0]) xbracket_dev_step(s->bracket);
	if (s->status[0]) director_dev_status(s->status);
	if (s->chip[0]) director_dev_chip(s->chip);
	if (s->folder) director_dev_folder(s->folder);
	if (s->cross) soulproxy_cross(s->cross);
	place_steps(s);
	if (s->held) director_dev_hold(s->hold);
	/* (every enemy held at 1 HP from now on, as --dev onehit: a long fight's end) */
	if (s->onehit == 1) devtools_parse("onehit");
	/* (every enemy's HP 0 from now on: each deleted, the battle won, whatever stands where) */
	if (s->onehit == 2) devtools_parse("wipe");
	if (s->trade[0]) trade_preview(s->trade);
	if (s->reconnect[0]) reconnect_preview(s->reconnect);
	if (s->emote) online_chat_emote(s->emote - 1);
	if (s->stap[2]) platform_second_tap_at(s->stap[0], s->stap[1], 0, 0);
}

/* A file dropped on the window, as SDL says a player's: the event's path
 * is SDL's to free (platform.c does) */
static void drop_file(const char *path) {
	SDL_Event e = { .type = SDL_DROPFILE };
	e.drop.file = SDL_strdup(path);
	if (e.drop.file && SDL_PushEvent(&e) != 1) SDL_free(e.drop.file);
}

/* A picture asked for: the canvas as it stands, or in a film's take the
 * screen as this frame shows it, depth lighting under the canvas and all */
static void save_picture(const char *path) {
	if (display_film()) platform_shot_screen(path);
	else platform_save_canvas(path);
}

/* The steps of no frames at the script's position: pictures, states. */
static void script_actions(void) {
	while (script_pos < script_len && script[script_pos].frames == 0) {
		InputStep *s = &script[script_pos];
		if (s->shot[0]) save_picture(s->shot);
		if (s->second[0]) platform_save_second_screen(s->second);
		if (s->state[0]) write_state(s->state);
		if (s->dump[0]) emu_debug_dump(s->dump);
		if (s->placed) (s->place[3] ? director_dev_place_panel : director_dev_place)(s->place[0], s->place[1], s->place[2]);
		if (s->drop[0]) drop_file(s->drop);
		if (scene_current() == &scene_emu) emu_steps(s);
		/* (event flags FROM..TO set, then as they were: finding what a flag does) */
		if (s->flagged && scene_current() == &scene_emu) {
			static bool was[FLAG_COUNT];
			for (int f = s->flags[0] < 0 ? 0 : s->flags[0]; f <= s->flags[1] && f < FLAG_COUNT; ++f)
				if (s->flags[2]) { was[f] = flag_get(f); flag_set(f); }
				else if (was[f]) flag_set(f);
				else flag_clear(f);
		}
		if (++script_pos < script_len) script_left = script[script_pos].frames;
	}
}

#ifdef REMOTE_PLAY
/* ---- remote play (tools/play.py): the game waits for batches of steps on
 * DIR/in and answers each on DIR/out once its frames have run ---- */
static int remote_in = -1, remote_out = -1;
static bool remote_answer;   /* a batch has run: answer before the next */

static bool remote_open(const char *dir) {
	char in[600], out[600];
	snprintf(in, sizeof in, "%s/in", dir);
	snprintf(out, sizeof out, "%s/out", dir);
	mkfifo(in, 0600);
	mkfifo(out, 0600);
	/* (both ends read-write: no end of file between the client's calls) */
	remote_in = open(in, O_RDWR);
	remote_out = open(out, O_RDWR);
	return remote_in >= 0 && remote_out >= 0;
}

/* One line: "N BUTTONS" holds them N frames, "shot PATH", "second PATH"
 * (the second screen's picture), "state PATH",
 * "dump PREFIX" (the video memory, emu_debug_dump), "place X Y FACING [panel]", "flags FROM TO 1" (set; 0: back as they were),
 * "battle" (the layer's next random battle, director_dev_battle), "home"
 * (the run home between acts, director_dev_go_home), "foes
 * SPEC" (a battle of these foes, director_dev_foes), "xrecord ADDR" (a
 * record of BN5's in BN6's engine, director_dev_xrecord), "status SPEC" (the
 * battle's enemies given a status, director_dev_status), "chip ID CODE
 * [N]" (a chip in the folder's first entries and the pack,
 * director_dev_chip), "cross F" (the next Cross chosen committed as form
 * F, soulproxy_cross), "sig"
 * (MegaMan in the layer's signature, director_dev_signature), "glitch"
 * (by the Glitch warp or its copy, director_dev_glitch), "guardian" (on
 * to the run's next guardian's layer, the dev menu's, director_dev_guardian), "stuck MASK"
 * (the run saved with BN6 holding MegaMan so, director_dev_hold), "quit";
 * items apart by ';'. */
static void remote_parse(char *line) {
	script_len = script_pos = 0;
	if (!script_room()) return;
	for (char *tok = strtok(line, ";\n"); tok && script_len < SCRIPT_MAX; tok = strtok(NULL, ";\n")) {
		while (*tok == ' ') ++tok;
		InputStep *s = &script[script_len];
		memset(s, 0, sizeof *s);
		if (!strncmp(tok, "shot ", 5)) snprintf(s->shot, sizeof s->shot, "%s", tok + 5);
		else if (!strncmp(tok, "second ", 7)) snprintf(s->second, sizeof s->second, "%s", tok + 7);
		else if (!strncmp(tok, "state ", 6)) snprintf(s->state, sizeof s->state, "%s", tok + 6);
		else if (!strncmp(tok, "dump ", 5)) snprintf(s->dump, sizeof s->dump, "%s", tok + 5);
		else if (!strncmp(tok, "place ", 6)) s->placed = place_parse(tok + 6, s);
		else if (!strncmp(tok, "flags ", 6)) s->flagged = sscanf(tok + 6, "%i %i %i", &s->flags[0], &s->flags[1], &s->flags[2]) == 3;
		else if (bare_step(tok, s)) {}
		else if (text_step(tok, s)) {}
		else if (sig_step(tok)) s->sig = sig_step(tok);
		else if (!strncmp(tok, "stuck ", 6)) s->held = (s->hold = held_parse(tok + 6)) != 0;
		else if (!strncmp(tok, "quit", 4)) { P.quit = true; return; }
		else {
			char buttons[128] = "";
			if (sscanf(tok, "%d %127s", &s->frames, buttons) < 1 || s->frames <= 0) continue;
			parse_buttons(buttons, s);
		}
		++script_len;
	}
	script_left = script_len ? script[0].frames : 0;
}

/* Between batches: the answer to the last, then the next (blocking). */
static void remote_tick(void) {
	for (;;) {
		script_actions();
		if (script_pos < script_len || P.quit) return;
		if (remote_answer) {
			char ok[64];
			int n = snprintf(ok, sizeof ok, "ok %llu\n", (unsigned long long)P.frame);
			if (write(remote_out, ok, (size_t)n) < 0) { P.quit = true; return; }
			remote_answer = false;
		}
		static char line[1 << 17];   /* (a sheet of pictures names every one) */
		int n = 0;
		while (n < (int)sizeof line - 1) {
			char c;
			if (read(remote_in, &c, 1) != 1) { P.quit = true; return; }
			if (c == '\n') break;
			line[n++] = c;
		}
		line[n] = 0;
		remote_parse(line);
		remote_answer = true;
	}
}
#endif

/* The script's key, held as SDL's events say a player's is */
static void script_key(int key) {
	static int held;
	if (key == held) return;
	SDL_Event e;
	memset(&e, 0, sizeof e);
	for (int k = 0; k < 2; ++k) {
		int sc = k ? key : held;
		if (!sc) continue;
		e.type = k ? SDL_KEYDOWN : SDL_KEYUP;
		e.key.state = k ? SDL_PRESSED : SDL_RELEASED;
		e.key.keysym.scancode = (SDL_Scancode)sc;
		e.key.keysym.sym = SDL_GetKeyFromScancode((SDL_Scancode)sc);
		SDL_PushEvent(&e);
	}
	held = key;
}

void capture_input(void) {
	walk_watch_frame();
	if (bot_seed) { bot_tick(); return; }
#ifdef REMOTE_PLAY
	if (remote_in >= 0) remote_tick();
#endif
	script_actions();
	bool done = script_pos >= script_len;
	pads_virtual_hold(done ? 0 : script[script_pos].pad);
	script_key(done ? 0 : script[script_pos].key);
	if (done) { platform_inject(0); return; }
	/* (UP first, clockwise: BN6's eight facings) */
	static const uint32_t ahead[8] = { BTN_UP, BTN_UP | BTN_RIGHT, BTN_RIGHT, BTN_DOWN | BTN_RIGHT, BTN_DOWN, BTN_DOWN | BTN_LEFT, BTN_LEFT, BTN_UP | BTN_LEFT };
	static const uint32_t asked[8] = { BTN_A, BTN_B, BTN_L, BTN_R, BTN_UP, BTN_RIGHT, BTN_DOWN, BTN_LEFT };
	bool emu = scene_current() == &scene_emu;
	unsigned ask = script[script_pos].asked && emu ? director_dev_asked() : 0;
	uint32_t keys = script[script_pos].buttons | (script[script_pos].ahead && emu ? ahead[director_dev_facing() & 7] : 0);
	for (int k = 0; k < 8; ++k) keys |= ask >> k & 1 ? asked[k] : 0;
	platform_inject(keys);
	if (--script_left <= 0 && ++script_pos < script_len) script_left = script[script_pos].frames;
}

typedef struct { uint64_t frame; char path[256]; } Shot;
static Shot shots[64], screen_shots[16], second_shots[16];
static int shot_count, screen_shot_count, second_shot_count;
/* --shot-range A:B:PREFIX: frames A to B, each into PREFIX's file of its
 * number; --second-shot-range the second screen's alike (a clip of both) */
typedef struct { uint64_t a, b; char prefix[200]; } Range;
static Range range = { 1, 0, "" }, second_range = { 1, 0, "" };
/* --watch ADDR:LEN: with --shot-range, these bytes of the core's memory after each frame of the range appended to
 * PREFIX.w (romlab's watch: tools/xbracket.py aligns two games' frames by them) */
static uint32_t watch_at, watch_len;

static void parse_range(const char *spec, Range *r) {
	unsigned long long ra = 0, rb = 0;
	if (sscanf(spec, "%llu:%llu:%199s", &ra, &rb, r->prefix) == 3) { r->a = ra; r->b = rb; }
}

/* the range's file for this frame, false outside it */
static bool range_path(const Range *r, char *path, size_t n) {
	if (P.frame < r->a || P.frame > r->b) return false;
	snprintf(path, n, "%s%05llu.bmp", r->prefix, (unsigned long long)P.frame);
	return true;
}

static void parse_shots(const char *spec, Shot *into, int *count, int most) {
	char *copy = strdup(spec);
	for (char *tok = strtok(copy, ","); tok && *count < most; tok = strtok(NULL, ",")) {
		char *colon = strchr(tok, ':');
		if (!colon) continue;
		into[*count].frame = strtoull(tok, NULL, 10);
		snprintf(into[*count].path, sizeof into[*count].path, "%s", colon + 1);
		++*count;
	}
	free(copy);
}

/* --pad KIND: a virtual controller (pads_virtual), and pad.ini in the
 * data folder read and written as a player's, headless too */
static const char *pad_kind;

/* --shot FRAME:PATH,... saves the canvas; --screen-shot the screen as the
 * player sees it, the touch controls on it; --second-shot the second
 * screen, the 3DS's bottom one (on any target, for a check), at
 * --second-size's WxH (an Android display's); --pad */
static bool test_option(const char *a, const char *v) {
	if (!strcmp(a, "--pad")) pad_kind = v;
	else if (!strcmp(a, "--shot")) parse_shots(v, shots, &shot_count, 64);
	else if (!strcmp(a, "--screen-shot")) parse_shots(v, screen_shots, &screen_shot_count, 16);
	else if (!strcmp(a, "--second-shot")) parse_shots(v, second_shots, &second_shot_count, 16);
	else if (!strcmp(a, "--second-size")) {
		int w = SECOND_W, h = SECOND_H;
		sscanf(v, "%dx%d", &w, &h);
		platform_second_shot_size(w, h);
	} else return false;
	return true;
}

#ifdef REMOTE_PLAY
static const char *remote_dir;   /* --remote: remote play's pipes' folder */
#endif

bool capture_option(const char *a, const char *v) {
	if (!strcmp(a, "--input")) parse_script(v);
	else if (!strcmp(a, "--taps")) parse_taps(v);
	else if (!strcmp(a, "--shot-range")) parse_range(v, &range);
	else if (!strcmp(a, "--second-shot-range")) parse_range(v, &second_range);
	else if (!strcmp(a, "--watch")) {
		unsigned at = 0, len = 0;
		if (sscanf(v, "%x:%x", &at, &len) == 2 && len <= 0x400) { watch_at = at; watch_len = len; }
	}
#ifdef REMOTE_PLAY
	else if (!strcmp(a, "--remote")) remote_dir = v;
#endif
	else if (!strcmp(a, "--bot")) bot_seed = (uint32_t)strtoul(v, NULL, 0) | 1;
	else return test_option(a, v);
	return true;
}

bool capture_start(void) {
#ifdef REMOTE_PLAY
	if (remote_dir && !remote_open(remote_dir)) { fprintf(stderr, "--remote: cannot open the pipes in %s\n", remote_dir); return false; }
#endif
	return true;
}

/* the watched bytes appended to the range's PREFIX.w */
static void watch_save(void) {
	char path[220];
	snprintf(path, sizeof path, "%s.w", range.prefix);
	FILE *f = fopen(path, P.frame == range.a ? "wb" : "ab");
	if (!f) return;
	for (uint32_t i = 0; i < watch_len; ++i) fputc(emu_ready() ? emu_read8(watch_at + i) : 0, f);
	fclose(f);
}

/* The wiggles in the frames --shot-range recorded: a recording with one is
 * none (the owner, 25 December 2026), and the run ends saying so */
static int range_wiggles;

static void range_walk(void) {
	static int before;
	if (P.frame == range.a) before = walk_wiggles();
	range_wiggles = walk_wiggles() - before;
}

int capture_code(void) {
	if (!range_wiggles) return 0;
	fprintf(stderr, "--shot-range: he wiggles %d times in it (docs/devtools/headless-shot.md, A walk recorded)\n", range_wiggles);
	return 3;
}

void (*capture_drawn)(void);
/* a 3D shot (stereo_scene.h, set by the emu layer, which dev may read) */
extern void (*stereo_shot_drawn)(void);

void capture_shots(void) {
	if (capture_drawn) { capture_drawn(); capture_drawn = NULL; }
	if (stereo_shot_drawn) { stereo_shot_drawn(); stereo_shot_drawn = NULL; }
	for (int i = 0; i < shot_count; ++i)
		if (shots[i].frame == P.frame) save_picture(shots[i].path);
	for (int i = 0; i < screen_shot_count; ++i)
		if (screen_shots[i].frame == P.frame) platform_shot_screen(screen_shots[i].path);
	for (int i = 0; i < second_shot_count; ++i)
		if (second_shots[i].frame == P.frame) platform_save_second_screen(second_shots[i].path);
	char path[256];
	if (range_path(&range, path, sizeof path)) {
		save_picture(path);
		if (watch_len) watch_save();
		range_walk();
	}
	if (range_path(&second_range, path, sizeof path)) platform_save_second_screen(path);
}

const char *capture_pad_kind(void) { return pad_kind; }
