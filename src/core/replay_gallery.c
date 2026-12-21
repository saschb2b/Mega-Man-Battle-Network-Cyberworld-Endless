/* The Navi Log reads completed exports, independently of saves and of
 * the live battle tape. Only the visible page owns preview textures. */
#include "replay_gallery.h"
#if CW_BATTLE_CLIPS
#include <dirent.h>
#include <errno.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#include "android_call.h"
#include "audio.h"
#include "clip_mov.h"
#include "compat.h"
#include "controls_prompt.h"
#include "game.h"
#include "pet_panel.h"
#include "pixfont.h"
#include "replay_player.h"
#include "touch.h"

enum {
	PAGE = 4, LINES = 7, DWELL = 24,
	GRID_X = 80, GRID_Y = 30, CELL_W = 74, CELL_H = 60,
	DETAIL_X = 6, DETAIL_W = 68, ACTION_Y = 96, PAGE_Y = 135,
};
typedef struct { char name[32]; } Clip;
typedef struct { SDL_Texture *image; unsigned seconds; } Preview;
static struct {
	Clip *clips;
	int count, at, generation, loaded;
	Preview page[PAGE];
	ReplayMovie *sample;
	SDL_Texture *motion;
	int dwell;
	unsigned frames;
	SDL_Point pointer;
	bool outside;
	bool open, file, copied;
	const char *action, *error;
	char lines[24][96];
	int rows, top;
} G;

static const char *stamp(const char *name) { return name + (name[0] == 'w' ? 4 : 5); }

static bool clip_name(const char *name) {
	if (strncmp(name, "win-", 4) && strncmp(name, "loss-", 5)) return false;
	const char *s = stamp(name);
	if (strlen(s) != 23 || strcmp(s + 19, ".mov")) return false;
	for (int i = 0; i < 19; ++i) {
		if (i == 8 || i == 15) { if (s[i] != '-') return false; }
		else if (s[i] < '0' || s[i] > '9') return false;
	}
	return true;
}

static int newest(const void *left, const void *right) {
	const Clip *a = left, *b = right;
	int order = strcmp(stamp(b->name), stamp(a->name));
	return order ? order : strcmp(b->name, a->name);
}

static void movie_path(char path[640], const char *name) {
	snprintf(path, 640, "%s/replays/%.31s", g_data_dir, name);
}

static void scan(void) {
	char path[640];
	movie_path(path, "");
	DIR *dir = opendir(path);
	if (!dir) {
		if (errno != ENOENT) G.error = "Can't open replays";
		return;
	}
	int room = 0;
	for (struct dirent *e; (e = readdir(dir));) {
		if (!clip_name(e->d_name)) continue;
		movie_path(path, e->d_name);
		struct stat st;
		if (stat(path, &st) || !S_ISREG(st.st_mode) || !st.st_size) continue;
		if (G.count == room) {
			room = room ? room * 2 : 32;
			Clip *clips = realloc(G.clips, sizeof *clips * room);
			if (!clips) { G.error = "Can't load all clips"; break; }
			G.clips = clips;
		}
		memcpy(G.clips[G.count++].name, e->d_name, strlen(e->d_name) + 1);
	}
	closedir(dir);
	if (G.count) qsort(G.clips, G.count, sizeof *G.clips, newest);
}

static void stop_sample(void) {
	replay_close(G.sample);
	if (G.motion) SDL_DestroyTexture(G.motion);
	G.sample = NULL;
	G.motion = NULL;
	G.dwell = 0;
	G.frames = 0;
}

static void clear_page(void) {
	stop_sample();
	for (int i = 0; i < G.loaded; ++i)
		if (G.page[i].image) SDL_DestroyTexture(G.page[i].image);
	memset(G.page, 0, sizeof G.page);
	G.loaded = 0;
	G.generation = P.textures_lost;
}

static void load_thumbnail(void) {
	int at = G.at / PAGE * PAGE + G.loaded;
	if (at >= G.count || G.loaded == PAGE) return;
	char path[640];
	movie_path(path, G.clips[at].name);
	Preview *p = &G.page[G.loaded++];
	ReplayMovie *movie = replay_open(path, true);
	if (!movie) return;
	p->seconds = replay_length(movie) / CLIP_RATE;
	p->image = replay_thumbnail(movie, NULL);
	replay_close(movie);
}

/* Keep the four stills. Only the focused cell needs a moving texture.
 * The video-only reader never takes over the menu's sound or controls. */
static void preview(void) {
	if (G.generation != P.textures_lost) clear_page();
	load_thumbnail();
	if (G.outside || G.dwell < 0 || !G.page[G.at % PAGE].image) return;
	if (G.dwell < DWELL) { ++G.dwell; return; }
	if (!G.sample) {
		char path[640];
		movie_path(path, G.clips[G.at].name);
		G.sample = replay_open(path, true);
	}
	G.dwell = DWELL - 1; /* A 30 fps movie on the 60 Hz menu clock. */
	SDL_Texture *frame = G.sample ? replay_thumbnail(G.sample, G.motion) : NULL;
	if (!frame) {
		stop_sample();
		G.dwell = -1; /* Keep the still until the player changes selection. */
		return;
	}
	G.motion = frame;
	++G.frames;
}

bool gallery_open(void) { return G.open; }
bool gallery_grid(void) { return G.open && !G.file && !replay_playing(); }

#if defined(__ANDROID__) || defined(__APPLE__)
static bool share(bool present) {
	char path[640];
	movie_path(path, G.clips[G.at].name);
#ifdef __ANDROID__
	return android_call_bool_string(present ? "shareReplay" : "canShareReplay", path);
#else
	return replay_share_apple(path, present);
#endif
}
#endif

/* Check once per selection. Touch, Start and drawing use the same answer. */
static void choose_action(void) {
#if defined(__ANDROID__) || defined(__APPLE__)
	G.action = share(false) ? "Share" : NULL;
#else
	G.action = "File";
#endif
}

void gallery_toggle(void) {
	if (G.open) {
		clear_page();
		free(G.clips);
		memset(&G, 0, sizeof G);
	} else {
		G.open = true;
		G.pointer = (SDL_Point){ -1, -1 };
		scan();
		if (G.count) choose_action();
	}
}

bool gallery_back(void) {
	if (replay_playing()) replay_stop();
	else if (G.file) { G.file = false; G.error = NULL; }
	else return false;
	audio_sfx(SFX_CANCEL);
	return true;
}

static void select_clip(int at) {
	if (at < 0 || at >= G.count || at == G.at) return;
	if (at / PAGE != G.at / PAGE) clear_page();
	else stop_sample();
	G.at = at;
	choose_action();
	G.error = NULL;
	audio_sfx(SFX_CURSOR);
}

static void turn(int by) {
	int pages = (G.count + PAGE - 1) / PAGE;
	int first = (G.at / PAGE + pages + by) % pages * PAGE;
	select_clip(SDL_min(first + G.at % PAGE, G.count - 1));
}

static void play(void) {
	stop_sample();
	char path[640];
	movie_path(path, G.clips[G.at].name);
	G.error = replay_play(path) ? NULL : "Can't play clip";
	if (G.error) audio_sfx(SFX_ERROR);
}

static void file_action(void) {
	if (!G.action) return;
	stop_sample();
	G.error = NULL;
#if defined(__ANDROID__) || defined(__APPLE__)
	if (!share(true)) { G.action = NULL; return; }
#else
	char path[640];
	movie_path(path, "");
	G.file = true;
	G.copied = false;
	G.top = 0;
	G.rows = pixfont_wrap(path, 207, 1, G.lines, 24);
#endif
	audio_sfx(SFX_SELECT);
}

static void copy_path(void) {
#ifdef CW_DESKTOP
	char path[640], utf8[2048];
	movie_path(path, G.clips[G.at].name);
#ifdef _WIN32
	for (char *p = path; *p; ++p) if (*p == '/') *p = '\\';
#endif
	G.copied = !SDL_SetClipboardText(cw_path_utf8(path, utf8, sizeof utf8));
	G.error = G.copied ? NULL : "Can't copy path";
	audio_sfx(G.copied ? SFX_SELECT : SFX_ERROR);
#endif
}

static void scroll(int by) {
	G.top = SDL_max(0, SDL_min(G.top + by, G.rows - LINES));
}

static int cell_at(SDL_Point p) {
	SDL_Rect cells = { GRID_X, GRID_Y, CELL_W * 2, CELL_H * 2 };
	if (!SDL_PointInRect(&p, &cells)) return -1;
	int i = G.at / PAGE * PAGE + (p.x - GRID_X) / CELL_W + (p.y - GRID_Y) / CELL_H * 2;
	return i < G.count ? i : -1;
}

/* A parked mouse must never pull focus back from a controller. */
static void hover(void) {
#ifdef CW_DESKTOP
	SDL_Point p;
	if (touch_shown()) return;
	platform_pointer(&p.x, &p.y);
	if (p.x == G.pointer.x && p.y == G.pointer.y) return;
	G.pointer = p;
	int at = cell_at((SDL_Point){ p.x - P.core_x, p.y - P.core_y });
	G.outside = at < 0;
	if (G.outside) stop_sample();
	else select_clip(at);
#endif
}

void gallery_update(void) {
	if (replay_playing()) {
		if (btn_pressed(BTN_A)) replay_pause();
		if (!replay_advance()) {
			replay_stop();
			G.error = "Can't play clip";
			audio_sfx(SFX_ERROR);
		}
	} else if (G.file) {
		if (btn_repeat(BTN_UP)) scroll(-1);
		else if (btn_repeat(BTN_DOWN)) scroll(1);
		else if (btn_pressed(BTN_A)) copy_path();
	} else if (G.count) {
		hover();
		if (btn_pressed(BTN_LEFT | BTN_RIGHT | BTN_UP | BTN_DOWN | BTN_L | BTN_R)) G.outside = false;
		if (btn_repeat(BTN_LEFT)) select_clip((G.at + G.count - 1) % G.count);
		else if (btn_repeat(BTN_RIGHT)) select_clip((G.at + 1) % G.count);
		else if (btn_repeat(BTN_UP)) select_clip(SDL_max(0, G.at - 2));
		else if (btn_repeat(BTN_DOWN)) select_clip(SDL_min(G.count - 1, G.at + 2));
		else if (btn_pressed(BTN_L)) turn(-1);
		else if (btn_pressed(BTN_R)) turn(1);
		else if (btn_pressed(BTN_A)) play();
		else if (btn_pressed(BTN_START)) file_action();
		if (gallery_grid()) preview();
	}
}

static SDL_Rect file_target(void) {
	return (SDL_Rect){ DETAIL_X + LOOK_FRAME, ACTION_Y - 15, DETAIL_W - 2 * LOOK_FRAME, 31 };
}

#ifdef CW_DESKTOP
static const char *copy_label(void) { return G.copied ? "Copied" : "Copy path"; }

static SDL_Rect copy_target(void) {
	int w = control_tag_width(BTN_A, copy_label()) + 8;
	return (SDL_Rect){ 229 - w, 20, w, 18 };
}
#endif

static void grid_tap(SDL_Point p) {
	SDL_Rect action = file_target();
	if (SDL_PointInRect(&p, &action)) { file_action(); return; }
	if (p.x >= DETAIL_X && p.x < DETAIL_X + DETAIL_W && p.y >= PAGE_Y - 13 && G.count > PAGE) {
		turn(p.x < DETAIL_X + DETAIL_W / 2 ? -1 : 1);
		return;
	}
	int at = cell_at(p);
	if (at < 0) return;
	G.outside = false;
	if (G.at == at) play();
	else select_clip(at);
}

void gallery_tap(int x, int y) {
	SDL_Point p = { x, y };
	if (replay_playing()) {
		if (replay_paused() && y < 25 && x < 30) gallery_back();
		else replay_pause();
	} else if (G.file) {
		if (y < 16) { gallery_back(); return; }
#ifdef CW_DESKTOP
		SDL_Rect copy = copy_target();
		if (SDL_PointInRect(&p, &copy)) { copy_path(); return; }
#endif
		if (y >= 56 && y < 74 && x >= 192) scroll(x < 209 ? -LINES : LINES);
		else if (y >= 74) scroll(y < 110 ? -LINES : LINES);
	} else if (G.count) grid_tap(p);
}

static void label(int cx, int y, const char *s, SDL_Color ink) {
	pixfont_draw(cx, y, s, ink, LOOK_SHADE, PIXFONT_CENTER, 1);
}

static void file_draw(int x, int y) {
	look_window(x + 6, y + 15, 228, REPLAY_WINDOW_H, 0, false);
	look_title(x + 15, y + 26, "File", LOOK_GOLD);
#ifdef CW_DESKTOP
	SDL_Rect r = copy_target();
	control_tag(x + r.x + r.w - 4, y + r.y + 6, BTN_A, copy_label());
#endif
	pixfont_draw(x + 15, y + 40, G.clips[G.at].name, LOOK_TEXT, LOOK_SHADE, PIXFONT_LEFT, 1);
	look_rule(x + 15, y + 54, 210, LOOK_EDGE);
	look_title(x + 15, y + 61, "Folder", LOOK_GOLD);
	if (G.top) look_vertical_arrow(x + 197, y + 61, false);
	if (G.top + LINES < G.rows) look_vertical_arrow(x + 213, y + 61, true);
	for (int i = 0; i < LINES && i + G.top < G.rows; ++i)
		pixfont_draw(x + 15, y + 74 + i * PIXFONT_LINE, G.lines[i + G.top], LOOK_TEXT, LOOK_SHADE, PIXFONT_LEFT, 1);
}

/* Start acts on this movie. A long binding can take its own line
 * without pushing the action outside the details panel. */
static void shortcut(int x, int y) {
	const char *action = G.action;
	if (!action) return;
	SDL_Rect r = file_target();
	int cx = x + r.x + r.w / 2, cy = y + r.y + r.h / 2;
	int width = control_tag_width(BTN_START, action);
	if (width <= r.w - 2) control_tag(cx + width / 2, cy - 3, BTN_START, action);
	else {
		control_key(cx - control_key_width(BTN_START) / 2, cy - 11, BTN_START, false);
		look_caps(cx - look_caps_width(action) / 2, cy + 5, action, LOOK_GOLD, LOOK_SHADE);
	}
}

static void details(int x, int y) {
	const char *name = G.clips[G.at].name, *s = stamp(name);
	char line[40];
	int cx = x + DETAIL_X + DETAIL_W / 2;
	look_tag(cx - 24, y + 29, 48, 11, name[0] == 'w' ? "WIN" : "LOSS", LOOK_BAND);
	snprintf(line, sizeof line, "%.4s-%.2s-%.2s", s, s + 4, s + 6);
	label(cx, y + 50, line, LOOK_TEXT);
	snprintf(line, sizeof line, "%.2s:%.2s:%.2s", s + 9, s + 11, s + 13);
	label(cx, y + 64, line, LOOK_TEXT);
	shortcut(x, y);
	if (G.count > PAGE) {
		look_rule(x + 14, y + 118, 52, LOOK_EDGE);
		snprintf(line, sizeof line, "%d/%d", G.at / PAGE + 1, (G.count + PAGE - 1) / PAGE);
		pet_panel_note(cx, y + PAGE_Y - 2, line, LOOK_TEXT);
		look_arrow(x + 13, y + PAGE_Y - 4, false);
		look_arrow(x + 59, y + PAGE_Y - 4, true);
	}
}

static void grid(int x, int y) {
	details(x, y);
	for (int i = 0; i < PAGE && G.at / PAGE * PAGE + i < G.count; ++i) {
		SDL_Rect r = { x + GRID_X + 4 + CELL_W * (i % 2), y + GRID_Y + 3 + CELL_H * (i / 2), 66, 44 };
		fill_rect(r.x - 1, r.y - 1, r.w + 2, r.h + 2, LOOK_EDGE);
		if (G.page[i].image) {
			SDL_Texture *image = G.at % PAGE == i && G.motion ? G.motion : G.page[i].image;
			SDL_RenderCopy(P.renderer, image, NULL, &r);
			char duration[24];
			unsigned sec = G.page[i].seconds;
			snprintf(duration, sizeof duration, PIXFONT_PLAY " %u:%02u", sec / 60, sec % 60);
			label(r.x + 33, r.y + 47, duration, G.at % PAGE == i ? LOOK_GOLD : LOOK_TEXT);
		} else {
			fill_rect(r.x, r.y, r.w, r.h, LOOK_NAVY_LO);
			label(r.x + 33, r.y + 18, i < G.loaded ? "No preview" : "...", LOOK_TEXT);
		}
		if (G.at % PAGE == i) look_corners(r.x - 3, r.y - 3, r.w + 6, r.h + 6);
	}
}

void gallery_draw(int x, int y) {
	if (replay_playing()) { replay_draw(x, y); return; }
	if (G.error) {
		int w = look_caps_width(G.error) + 10;
		look_band_space(x, y, CORE_W, "Navi Log", 71 + w);
		look_tag(x + 71, y + 3, w, 9, G.error, LOOK_NAVY_LO);
	}
	if (G.file) { file_draw(x, y); return; }
	look_window(x + DETAIL_X, y + 15, DETAIL_W, REPLAY_WINDOW_H, 0, false);
	if (!G.count) {
		/* Empty film frame in the same slot as a movie's details. */
		look_slot(x + 17, y + 68, 46, 34);
		for (int i = 0; i < 7; ++i) {
			fill_rect(x + 20 + i * 6, y + 71, 3, 3, LOOK_EDGE);
			fill_rect(x + 20 + i * 6, y + 96, 3, 3, LOOK_EDGE);
		}
		pixfont_draw(x + 41, y + 78, PIXFONT_PLAY, LOOK_GOLD, LOOK_SHADE, PIXFONT_CENTER, 2);
		label(x + 154, y + 70, "No replays yet", LOOK_GOLD);
		label(x + 154, y + 90, "Choose Save video", LOOK_TEXT);
		label(x + 154, y + 102, "after a battle.", LOOK_TEXT);
		return;
	}
	if (!G.error) {
		char count[32];
		snprintf(count, sizeof count, "%d / %d", G.at + 1, G.count);
		int w = SDL_max(51, pixfont_width(count, 1) + 10);
		look_box(x + 78, y + 1, w, 13, LOOK_NAVY_LO);
		label(x + 78 + w / 2, y + 4, count, LOOK_TEXT);
	}
	grid(x, y);
}

void gallery_describe(FILE *f) {
	const char *mode = replay_playing() ? (replay_paused() ? "paused" : "playing") : G.file ? "file" : "grid";
	fprintf(f, "category Replays\nreplays %d\nreplay %s\npreviewcount %d\n", G.count, mode, G.loaded);
	fprintf(f, "previewframes %u\n", G.frames);
	if (G.count) fprintf(f, "movie %s\n", G.clips[G.at].name);
	if (G.error) fprintf(f, "replayerror %s\n", G.error);
}
#endif
