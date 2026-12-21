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
#include "compat.h"
#include "controls_prompt.h"
#include "game.h"
#include "pet_panel.h"
#include "pixfont.h"
#include "replay_player.h"

enum { PAGE = 4, LINES = 7 };
typedef struct { char name[32]; } Clip;
typedef struct { SDL_Texture *image; unsigned seconds; } Preview;
static struct {
	Clip *clips;
	int count, at, generation, loaded;
	Preview page[PAGE];
	bool open, file, copied;
	const char *error;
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

static void clear_page(void) {
	for (int i = 0; i < G.loaded; ++i)
		if (G.page[i].image) SDL_DestroyTexture(G.page[i].image);
	memset(G.page, 0, sizeof G.page);
	G.loaded = 0;
	G.generation = P.textures_lost;
}

static void preview(void) {
	if (G.generation != P.textures_lost) clear_page();
	int at = G.at / PAGE * PAGE + G.loaded;
	if (at >= G.count || G.loaded == PAGE) return;
	char path[640];
	movie_path(path, G.clips[at].name);
	Preview *p = &G.page[G.loaded++];
	p->image = replay_thumbnail(path, &p->seconds);
}

bool gallery_open(void) { return G.open; }
bool gallery_grid(void) { return G.open && !G.file && !replay_playing(); }

void gallery_toggle(void) {
	if (G.open) {
		clear_page();
		free(G.clips);
		memset(&G, 0, sizeof G);
	} else {
		G.open = true;
		scan();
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
	G.at = at;
	G.error = NULL;
	audio_sfx(SFX_CURSOR);
}

static void turn(int by) {
	int pages = (G.count + PAGE - 1) / PAGE;
	int first = (G.at / PAGE + pages + by) % pages * PAGE;
	select_clip(SDL_min(first + G.at % PAGE, G.count - 1));
}

static void play(void) {
	char path[640];
	movie_path(path, G.clips[G.at].name);
	G.error = replay_play(path) ? NULL : "Can't play clip";
	if (G.error) audio_sfx(SFX_ERROR);
}

#if defined(__ANDROID__) || defined(__APPLE__)
#define FILE_ACTION "Share"
#else
#define FILE_ACTION "File"
#endif

static void file_action(void) {
	char path[640];
	movie_path(path, G.clips[G.at].name);
#ifdef __ANDROID__
	G.error = android_call_bool_string("shareReplay", path) ? NULL : "Can't share clip";
#elif defined(__APPLE__)
	G.error = replay_share_apple(path) ? NULL : "Can't share clip";
#else
	movie_path(path, "");
	G.file = true;
	G.error = NULL;
	G.copied = false;
	G.top = 0;
	G.rows = pixfont_wrap(path, 207, 1, G.lines, 24);
#endif
	audio_sfx(G.error ? SFX_ERROR : SFX_SELECT);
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

void gallery_tap(int x, int y) {
	if (replay_playing()) {
		if (replay_paused() && y < 25 && x < 100) gallery_back();
		else replay_pause();
	} else if (G.file) {
		if (y < 16 || (y >= 130 && x < 110)) gallery_back();
		else if (y >= 130) copy_path();
		else scroll(y < 75 ? -LINES : LINES);
	} else if (G.count) {
		if (y >= 133) {
			if (x < CORE_W / 2) play();
			else file_action();
		} else if (x >= 80 && y >= 30 && x < 228 && y < 130) {
			int at = G.at / PAGE * PAGE + (x - 80) / 74 + (y - 30) / 50 * 2;
			if (G.at == at) play();
			else select_clip(at);
		} else if (x < 75 && y >= 100) turn(x < 41 ? -1 : 1);
	}
}

static void label(int cx, int y, const char *s, SDL_Color ink) {
	pixfont_draw(cx, y, s, ink, LOOK_SHADE, PIXFONT_CENTER, 1);
}

static void file_draw(int x, int y) {
	look_window(x + 6, y + 15, 228, 119, 0, false);
	look_title(x + 14, y + 24, "Folder", LOOK_GOLD);
	for (int i = 0; i < LINES && i + G.top < G.rows; ++i)
		pixfont_draw(x + 14, y + 36 + i * PIXFONT_LINE, G.lines[i + G.top], LOOK_TEXT, LOOK_SHADE, PIXFONT_LEFT, 1);
	if (G.rows > LINES) {
		char range[48];
		snprintf(range, sizeof range, "%d-%d / %d", G.top + 1, G.top + LINES, G.rows);
		pixfont_draw(x + 222, y + 24, range, LOOK_TEXT, LOOK_SHADE, PIXFONT_RIGHT, 1);
	}
	look_rule(x + 14, y + 114, 211, LOOK_EDGE);
	label(x + 120, y + 118, G.clips[G.at].name, LOOK_GOLD);
	control_tag(x + 10 + control_tag_width(BTN_B, "Back"), y + 141, BTN_B, "Back");
#ifdef CW_DESKTOP
	control_tag(x + 230, y + 141, BTN_A, G.copied ? "Copied" : "Copy path");
#endif
}

static void details(int x, int y) {
	const char *name = G.clips[G.at].name, *s = stamp(name);
	char line[40];
	look_window(x + 6, y + 15, 68, 120, 0, false);
	int cx = x + 40;
	bool win = name[0] == 'w';
	look_tag(cx - 24, y + 25, 48, 11, win ? "WIN" : "LOSS", LOOK_BAND);
	snprintf(line, sizeof line, "%.4s-%.2s-%.2s", s, s + 4, s + 6);
	label(cx, y + 44, line, LOOK_TEXT);
	snprintf(line, sizeof line, "%.2s:%.2s:%.2s", s + 9, s + 11, s + 13);
	label(cx, y + 56, line, LOOK_TEXT);
	unsigned sec = G.page[G.at % PAGE].seconds;
	if (sec) {
		snprintf(line, sizeof line, PIXFONT_PLAY " %u:%02u", sec / 60, sec % 60);
		label(cx, y + 79, line, LOOK_GOLD);
	}
	look_rule(x + 14, y + 100, 52, LOOK_EDGE);
	snprintf(line, sizeof line, "%d/%d", G.at / PAGE + 1, (G.count + PAGE - 1) / PAGE);
	pet_panel_note(cx, y + 114, line, LOOK_TEXT);
	if (G.count > PAGE) {
		look_arrow(x + 13, y + 112, false);
		look_arrow(x + 59, y + 112, true);
	}
}

static void grid(int x, int y) {
	details(x, y);
	for (int i = 0; i < PAGE && G.at / PAGE * PAGE + i < G.count; ++i) {
		SDL_Rect r = { x + 84 + 74 * (i % 2), y + 33 + 50 * (i / 2), 66, 44 };
		fill_rect(r.x - 1, r.y - 1, r.w + 2, r.h + 2, LOOK_EDGE);
		if (G.page[i].image) SDL_RenderCopy(P.renderer, G.page[i].image, NULL, &r);
		else {
			fill_rect(r.x, r.y, r.w, r.h, LOOK_NAVY_LO);
			label(r.x + 33, r.y + 18, i < G.loaded ? "No preview" : "...", LOOK_TEXT);
		}
		if (G.at % PAGE == i) look_corners(r.x - 3, r.y - 3, r.w + 6, r.h + 6);
	}
	control_tag(x + 11 + control_tag_width(BTN_A, "Play"), y + 141, BTN_A, "Play");
	control_tag(x + 229, y + 141, BTN_START, FILE_ACTION);
}

void gallery_draw(int x, int y) {
	if (replay_playing()) { replay_draw(x, y); return; }
	if (G.error) {
		int w = look_caps_width(G.error) + 10;
		look_band_space(x, y, CORE_W, "Navi Log", 71 + w);
		look_tag(x + 71, y + 3, w, 9, G.error, LOOK_NAVY_LO);
	}
	if (G.file) { file_draw(x, y); return; }
	if (!G.count) {
		look_window(x + 6, y + 15, 68, 120, 0, false);
		/* Empty film frame in the same slot as a movie's details. */
		look_slot(x + 17, y + 52, 46, 34);
		for (int i = 0; i < 7; ++i) {
			fill_rect(x + 20 + i * 6, y + 55, 3, 3, LOOK_EDGE);
			fill_rect(x + 20 + i * 6, y + 80, 3, 3, LOOK_EDGE);
		}
		pixfont_draw(x + 41, y + 62, PIXFONT_PLAY, LOOK_GOLD, LOOK_SHADE, PIXFONT_CENTER, 2);
		label(x + 154, y + 58, "No replays yet", LOOK_GOLD);
		label(x + 154, y + 79, "Choose Save video", LOOK_TEXT);
		label(x + 154, y + 91, "after a battle.", LOOK_TEXT);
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
	if (G.count) fprintf(f, "movie %s\n", G.clips[G.at].name);
	if (G.error) fprintf(f, "replayerror %s\n", G.error);
}
#endif
