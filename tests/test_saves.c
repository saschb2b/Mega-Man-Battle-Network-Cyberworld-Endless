/* The SAVES screen (src/saves/) driven as a player drives it, by its
 * scene's update with presses, over invented saves: the real transfer
 * code (backup*.c, mirror.c), the pickers and the drawing stubbed (no ROM,
 * no dialog, no window). Its views, buttons, words, answers and Undo. */
#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#include "audio.h"
#include "backup_internal.h"
#include "cloud_link.h"
#include "compat.h"
#include "gfx.h"
#include "guardians.h"
#include "mirror.h"
#include "pick.h"
#include "pet_look.h"
#include "pixfont.h"
#include "platform.h"
#include "rivals.h"
#include "rom.h"
#include "save.h"
#include "save_format.h"
#include "save_queue.h"
#include "save_work.h"
#include "saves.h"
#include "saves_actions.h"
#include "saves_cloud.h"
#include "saves_draw.h"
#include "saves_home.h"
#include "saves_state.h"
#include "saves_text.h"
#include "second_frame.h"
#include "touch.h"
#include "weekly.h"

Platform P;
Rom R;
XRom XR[XROM_COUNT];
char g_data_dir[512];
bool emu_resume_requested, emu_from_title, title_menu, title_runs;
const Scene scene_title = { .name = "title" };
const Scene scene_intro = { .name = "intro" };
const Scene scene_emu = { .name = "emu" };
const Scene scene_launcher = { .name = "launcher" };

static int failures;
#define CHECK(cond, ...) do { if (!(cond)) { ++failures; printf("FAIL %s:%d: ", __FILE__, __LINE__); printf(__VA_ARGS__); printf("\n"); } } while (0)

static const Scene *current = &scene_title;
static Uint32 ticks = 5000;
static bool load_ok = true, picker_open, picker_ended, automatic, cancelled;
static int exports, imports;
static unsigned capabilities = SAVES_CAN_AUTO | SAVES_CAN_FOLDER;
static PickResult ended;
static char place[600], shown[64][160];
static int shown_count;

Uint32 SDL_GetTicks(void) { return ticks; }
const Scene *scene_current(void) { return current; }
void scene_set(const Scene *scene) {
	if (current && current->leave) current->leave();
	current = scene;
	if (scene && scene->enter) scene->enter();
}
void platform_persist(void) { mirror_note(); }
void platform_own_taps(bool on) { (void)on; }
void platform_on_back(bool (*back)(void)) { (void)back; }
void platform_second_screen(SecondScreen draw, SecondChanged changed) { (void)draw; (void)changed; }
bool platform_tap(int *x, int *y) { (void)x; (void)y; return false; }
bool platform_dropped(char *path, size_t n) { (void)path; (void)n; return false; }
void touch_release(void) { }
void save_init(void) { }
void rivals_load(void) { }
void audio_sfx(Sfx effect) { (void)effect; }
bool personal_resume(int slot) { return load_ok; }
const NetAreaDef *net_area_def(int area) {
	static const NetAreaDef def = { .name = "ACDC Area" };
	(void)area;
	return &def;
}
const char *guardian_area_original_name(int area) { (void)area; return "ACDC Area"; }

void pixfont_draw(int x, int y, const char *text, SDL_Color color, SDL_Color shade, int align, int scale) {
	(void)x; (void)y; (void)color; (void)shade; (void)align; (void)scale;
	if (shown_count < 64) snprintf(shown[shown_count++], sizeof shown[0], "%s", text);
}
int pixfont_width(const char *text, int scale) { return (int)strlen(text) * 5 * scale; }
int pixfont_wrap(const char *text, int w, int scale, char lines[][96], int most) {
	int n = 0, per = w / (5 * scale);
	for (const char *p = text; *p && n < most; ++n) {
		snprintf(lines[n], 96, "%.*s", per, p);
		p += strlen(lines[n]);
	}
	return n;
}
void fill_rect(int x, int y, int w, int h, SDL_Color color) { (void)x; (void)y; (void)w; (void)h; (void)color; }
void fill_rects(const SDL_Rect *r, int n, SDL_Color c) { (void)r; (void)n; (void)c; }
SDL_Rect look_box(int x, int y, int w, int h, SDL_Color fill) { (void)fill; return (SDL_Rect){ x + 3, y + 3, w - 6, h - 6 }; }
void look_pill(int x, int y, int w) { (void)x; (void)y; (void)w; }
void look_button(int x, int y, int w, int h) { (void)x; (void)y; (void)w; (void)h; }
int look_title_width(const char *s) { return (int)strlen(s) * 7; }
void look_title(int x, int y, const char *s, SDL_Color c) { (void)x; (void)y; (void)s; (void)c; }
void look_stripes(int sx, int y, int right, int h) { (void)sx; (void)y; (void)right; (void)h; }
/* (home's PET parts: the tabs' names and the small capitals counted as words drawn) */
void look_caps(int x, int y, const char *s, SDL_Color c, SDL_Color shade) {
	(void)x; (void)y; (void)c; (void)shade;
	if (shown_count < 64) snprintf(shown[shown_count++], sizeof shown[0], "%s", s);
}
int look_caps_width(const char *s) { return (int)strlen(s) * 6; }
int look_hint_width(const char *key, const char *what) { return look_caps_width(key) + 6 + look_caps_width(what); }
void look_hint(int x, int y, const char *key, const char *what) {
	look_caps(x, y, key, (SDL_Color){ 0 }, (SDL_Color){ 0 });
	look_caps(x, y, what, (SDL_Color){ 0 }, (SDL_Color){ 0 });
}
void look_tabs(int x, int y, int w, int count, int shown_page, const char *const *names) {
	(void)x; (void)y; (void)w; (void)shown_page;
	for (int i = 0; i < count; ++i) look_caps(0, 0, names[i], (SDL_Color){ 0 }, (SDL_Color){ 0 });
}
SDL_Rect look_window(int x, int y, int w, int h, int top, bool bar) { (void)top; (void)bar; return (SDL_Rect){ x + 5, y + 5, w - 10, h - 10 }; }
SDL_Rect look_info(int x, int y, int w, int h, const char *label) { (void)label; return (SDL_Rect){ x + 2, y + 1, w - 4, h - 3 }; }
void look_arrow(int x, int y, bool right) { (void)x; (void)y; (void)right; }
void look_cursor(int x, int y) { (void)x; (void)y; }
void look_choice(int x, int y) { (void)x; (void)y; }
void look_pointer(int x, int y, int size, bool left, SDL_Color c) { (void)x; (void)y; (void)size; (void)left; (void)c; }

/* the pickers: a place folder of plain files, choosers that end when told */
unsigned pick_saves_capabilities(void) { return capabilities; }
bool pick_saves_auto_enabled(void) { return automatic && (capabilities & SAVES_CAN_AUTO); }
void pick_saves_auto(bool on) { automatic = on; }
bool pick_busy(void) { return false; }
bool pick_saves_busy(void) { return picker_open; }
void pick_saves_cancel(void) { cancelled = true; picker_open = false; }
bool pick_saves_import(void) { ++imports; picker_open = true; return true; }
bool pick_saves_export(const char *from) {
	++exports;
	char to[800];
	snprintf(to, sizeof to, "%s/%s", place, BACKUP_NAME);
	size_t n = 0;
	uint8_t *b = backup_read_file(from, &n);
	bool ok = b && backup_write_file(to, b, n);
	free(b);
	picker_open = true;
	memset(&ended, 0, sizeof ended);
	ended.status = ok ? 1 : -2;
	snprintf(ended.text, sizeof ended.text, "%s", to);
	picker_ended = true;
	return true;
}
bool pick_saves_choose_folder(void) { picker_open = true; return true; }
bool pick_saves_done(PickResult *r) {
	if (!picker_ended) return false;
	*r = ended;
	picker_ended = picker_open = false;
	return true;
}
bool pick_saves_place(char *name, size_t n) { snprintf(name, n, "%s", place); return true; }
bool pick_saves_scope(char *out, size_t n) { snprintf(out, n, "%s", place); return true; }
int pick_saves_read(uint8_t **bytes, size_t *n) {
	char path[800];
	snprintf(path, sizeof path, "%s/%s", place, BACKUP_NAME);
	if (access(path, F_OK)) return 0;
	*bytes = backup_read_file(path, n);
	return *bytes ? 1 : -1;
}
bool pick_saves_stat(uint64_t *size, int64_t *mtime) { (void)size; (void)mtime; return false; }
bool pick_saves_put(const uint8_t *bytes, size_t n) {
	char path[800];
	snprintf(path, sizeof path, "%s/%s", place, BACKUP_NAME);
	return backup_write_file(path, bytes, n);
}

static void remove_tree(const char *path) {
	DIR *dir = opendir(path);
	if (!dir) { remove(path); return; }
	for (struct dirent *e; (e = readdir(dir));) {
		if (!strcmp(e->d_name, ".") || !strcmp(e->d_name, "..")) continue;
		char child[1400];
		snprintf(child, sizeof child, "%s/%s", path, e->d_name);
		remove_tree(child);
	}
	closedir(dir);
	cw_rmdir(path);
}

static bool blob(const char *path, uint32_t magic, const void *value, uint32_t size) {
	uint8_t *bytes = malloc(12 + size);
	if (!bytes) return false;
	backup_put32(bytes, magic);
	backup_put32(bytes + 4, size);
	backup_put32(bytes + 8, backup_fnv(value, size, 2166136261u));
	memcpy(bytes + 12, value, size);
	bool ok = backup_write_file(path, bytes, size + 12);
	free(bytes);
	return ok;
}

/* invented saves in `dir`: `runs` runs, best `best`, a run on layer `depth` (0: none) */
static bool progress(const char *dir, int runs, int best, int depth) {
	char path[700];
	snprintf(path, sizeof path, "%s/savedata", dir);
	remove_tree(path);
	cw_mkdir(path);
	Profile p = { .runs = runs, .best_depth = best, .music_volume = 2, .sfx_volume = 3 };
	snprintf(path, sizeof path, "%s/savedata/profile.sav", dir);
	bool ok = blob(path, PROFILE_MAGIC, &p, sizeof p);
	if (!depth) return ok;
	Run r = { .active = true, .seed = 7, .depth = depth };
	snprintf(path, sizeof path, "%s/savedata/run.sav", dir);
	ok = ok && blob(path, RUN_MAGIC, &r, sizeof r);
	snprintf(path, sizeof path, "%s/savedata/run.state", dir);
	static const uint8_t state[] = { 1, 7, 3, 9 };
	return ok && backup_write_file(path, state, sizeof state);
}

/* another device's saves as a .cwsave at `path` */
static bool file_of(const char *base, const char *path, int runs, int best, int depth) {
	char other[700];
	snprintf(other, sizeof other, "%s/other", base);
	remove_tree(other);
	cw_mkdir(other);
	size_t n = 0;
	uint8_t *b = progress(other, runs, best, depth) ? backup_pack(other, 1700000000u, &n) : NULL;
	bool ok = b && backup_write_file(path, b, n);
	free(b);
	remove_tree(other);
	return ok;
}

static void press(uint32_t button) {
	P.pressed = P.repeat = button;
	scene_saves.update();
	P.pressed = P.repeat = 0;
}

static bool shows(int action);

/* the cursor put on `action`, shown, then A */
static bool choose(int action) {
	if (!shows(action)) return false;
	SV.focus = action;
	press(BTN_A);
	return true;
}

static bool shows(int action) {
	int list[SAVES_ACTIONS], n = saves_actions(list);
	for (int i = 0; i < n; ++i) if (list[i] == action) return true;
	return false;
}

static void open_home(void) {
	current = &scene_title;
	CHECK(saves_open(), "saves: opens over the title");
	press(0);
}

static bool drawn(const char *text) {
	shown_count = 0;
	Saves before = SV;
	saves_draw();
	CHECK(!memcmp(&before, &SV, sizeof SV), "saves: drawing changes nothing");
	for (int i = 0; i < shown_count; ++i) if (strstr(shown[i], text)) return true;
	return false;
}

static int local_runs(void) {
	BackupInfo info;
	return backup_local_info(g_data_dir, &info) ? info.runs : -1;
}

static void test_home(void) {
	capabilities = 0;
	open_home();
	CHECK(current == &scene_saves && SV.view == SAVES_HOME && SV.page == SAVES_PAGE_FILE && SV.focus == SAVES_EXPORT,
		"saves: home on FILE alone where the system has no network, the cursor on Export");
	press(BTN_DOWN);
	CHECK(SV.focus == SAVES_IMPORT, "saves: under Export is Import");
	press(BTN_DOWN);
	CHECK(SV.focus == SAVES_EXPORT, "saves: the list wraps round");
	press(BTN_UP);
	CHECK(SV.focus == SAVES_IMPORT, "saves: ... both ways");
	press(BTN_UP);
	CHECK(shows(SAVES_EXPORT) && shows(SAVES_IMPORT) && !shows(SAVES_UNDO) && !shows(SAVES_AUTO) && !shows(SAVES_FOLDER),
		"saves: the browser's home shows only what it can do");
	capabilities = SAVES_CAN_AUTO | SAVES_CAN_FOLDER;
	CHECK(shows(SAVES_AUTO) && shows(SAVES_FOLDER), "saves: the copy's row and FOLDER where the system has them");
	CHECK(drawn("THIS DEVICE") && drawn("Layer 4, Act 2") && !drawn("3 runs"), "saves: the GBA's 160 rows: the strip names this device's run alone");
	P.h = 240;
	CHECK(drawn("Layer 4, Act 2") && drawn("3 runs, best Layer 9") && !drawn("0 runs"), "saves: a taller canvas: the run and the record");
	P.h = 160;
	CHECK(drawn("Export") && drawn("Auto-copy") && drawn("Off"), "saves: the page's lines, a value at the right");
	press(BTN_B);
	CHECK(current == &scene_title && title_menu, "saves: B goes back to the title's menu");
	current = &scene_emu;
	CHECK(!saves_open() && current == &scene_emu, "saves: never opened in a run");
}

static void test_rows(void) {
	char rows[4][64];
	BackupInfo i = { .runs = 0, .best = 0, .run_depth = 2, .run_act = 1 };
	int n = saves_rows(&i, false, false, rows);
	bool zero = false;
	for (int k = 0; k < n; ++k) zero |= strstr(rows[k], "0 runs") || strstr(rows[k], "best 0");
	CHECK(n >= 1 && !strcmp(rows[0], "Layer 2, Act 1") && !zero, "saves: no '0 runs' beside a Layer 2 run");
	BackupInfo none = { 0 };
	CHECK(saves_rows(&none, false, false, rows) == 1 && !strcmp(rows[0], "No runs yet"), "saves: no runs yet");
	CHECK(saves_rows(&i, true, true, rows) == 1 && !strcmp(rows[0], "Damaged"), "saves: a damaged file's column says only so");
	BackupInfo many = { .runs = 1, .best = 3, .run_depth = 82, .checkpoints = 2, .depths = { 82, 0, 7 } };
	CHECK(saves_rows(&many, false, false, rows) == 3 && !strcmp(rows[0], "2 saved runs") && !strcmp(rows[1], "L82  L7"),
		"saves: two active layers with a gap in the middle");
	char note[180];
	saves_compare_note(&many, true, false, NULL, note, sizeof note);
	CHECK(strstr(note, "all 2 saved runs") && strstr(note, "UNDO IMPORT"), "saves: replacement is for the whole set");
	BackupInfo one = { .runs = 1, .best = 3 };
	saves_rows(&one, false, false, rows);
	CHECK(!strcmp(rows[0], "1 run, best Layer 3"), "saves: one run, not '1 runs' (%s)", rows[0]);
}

/* An unfinished weekly dive is in the saves and named with them (a player
 * looked for theirs here, 23 December 2026: the run's Layer 1 stood
 * there): beside the run on the strip, a row of its own in a panel, and
 * the cursor on the side that has one where the rest is even. */
static void test_dive(const char *base) {
	char rows[4][64], brief[64], path[700];
	BackupInfo dive = { .dive_depth = 5 }, both = { .run_depth = 1, .run_act = 1, .checkpoints = 1, .depths = { 1 }, .dive_depth = 5 };
	CHECK(saves_rows(&dive, false, false, rows) == 1 && !strcmp(rows[0], "Weekly Dive L5"), "saves: a dive alone is no 'No runs yet' (%s)", rows[0]);
	CHECK(saves_rows(&both, false, false, rows) == 2 && !strcmp(rows[0], "Layer 1, Act 1") && !strcmp(rows[1], "Weekly Dive L5"),
		"saves: the run, then the dive (%s)", rows[1]);
	BackupInfo many = { .run_depth = 82, .checkpoints = 2, .depths = { 82, 0, 7 }, .dive_depth = 10 };
	saves_rows(&many, false, false, rows);
	saves_brief(&many, brief, sizeof brief);
	CHECK(!strcmp(rows[1], "L82  L7  Weekly L10") && !strcmp(brief, "2 runs  Weekly L10"), "saves: a dive beside several runs (%s; %s)", rows[1], brief);
	WeeklyRecord w = { .week = 2963, .running = 1, .seed = 0x5eed };
	Run r = { .active = true, .seed = 0x5eed, .depth = 5 };
	snprintf(path, sizeof path, "%s/savedata/weekly.sav", g_data_dir);
	CHECK(blob(path, WEEKLY_MAGIC, &w, sizeof w), "saves: an invented dive");
	mirror_note();
	open_home();
	CHECK(SV.here.dive_depth == 1 && drawn("L4  Weekly L1"), "saves: a dive with no checkpoint yet is on its first layer");
	snprintf(path, sizeof path, "%s/savedata/weekly-run.sav", g_data_dir);
	CHECK(blob(path, RUN_MAGIC, &r, sizeof r), "saves: ... and one further down");
	mirror_note();
	open_home();
	CHECK(SV.here.run_depth == 4 && SV.here.dive_depth == 5 && drawn("L4  Weekly L5"), "saves: the slim strip names both");
	P.h = 240;
	CHECK(drawn("Layer 4, Act 2") && drawn("Weekly Dive L5") && drawn("3 runs, best Layer 9"), "saves: a taller one has the dive in the area's place");
	P.h = 160;
	char file[700];
	snprintf(file, sizeof file, "%s/in.cwsave", base);
	CHECK(file_of(base, file, 3, 9, 4), "saves: a file as far as this device, without the dive");
	saves_import(file);
	press(0);
	CHECK(SV.view == SAVES_COMPARE && SV.focus == SAVES_KEEP, "saves: ... the cursor on the side with the dive");
	press(BTN_B);
	w.running = 0;
	snprintf(path, sizeof path, "%s/savedata/weekly.sav", g_data_dir);
	CHECK(blob(path, WEEKLY_MAGIC, &w, sizeof w), "saves: the dive over");
	mirror_note();
	open_home();
	CHECK(!SV.here.dive_depth && !drawn("Weekly"), "saves: a dive that is over is not named");
	remove(path);
	snprintf(path, sizeof path, "%s/savedata/weekly-run.sav", g_data_dir);
	remove(path);
	mirror_note();
	open_home();
}

static void test_import_undo(const char *base) {
	char file[700];
	snprintf(file, sizeof file, "%s/in.cwsave", base);
	CHECK(file_of(base, file, 12, 20, 2), "saves: a file with more progress");
	open_home();
	saves_import(file);
	press(0);
	CHECK(SV.view == SAVES_COMPARE && SV.focus == SAVES_TAKE && shows(SAVES_KEEP) && shows(SAVES_TAKE),
		"saves: compared, the cursor on the side with more progress (the file's)");
	CHECK(drawn("THIS DEVICE") && drawn("THE FILE") && drawn("USE THOSE"), "saves: both sides and the answers shown");
	CHECK(strstr(SV.note, "replaces your Layer 4 run") != NULL, "saves: the note says what is replaced: %s", SV.note);
	press(BTN_A);
	CHECK(SV.view == SAVES_RESULT && local_runs() == 12 && strstr(SV.note, "UNDO IMPORT brings back your Layer 4 run") &&
		shows(SAVES_UNDO) && shows(SAVES_CONTINUE), "saves: imported, the result offers CONTINUE and UNDO IMPORT: %s", SV.note);
	char now[700], old[700];
	snprintf(now, sizeof now, "%s/savedata/profile.sav", g_data_dir);
	snprintf(old, sizeof old, "%s/savedata.old/profile.sav", g_data_dir);
	size_t on = 0;
	uint8_t *before = backup_read_file(old, &on);
	XR[XROM_BN4_RED_SUN_US].data = NULL;
	CHECK(choose(SAVES_UNDO) && SV.view == SAVES_RESULT && SV.undone && local_runs() == 3 && !strcmp(saves_label(SAVES_UNDO), "UNDO"),
		"saves: UNDO IMPORT at once, no preview; the result offers UNDO");
	CHECK(shows(SAVES_DONE) && !shows(SAVES_CONTINUE), "saves: no CONTINUE from the launcher with a missing cartridge");
	XR[XROM_BN4_RED_SUN_US].data = R.data;
	size_t nn = 0;
	uint8_t *after = backup_read_file(now, &nn);
	CHECK(before && after && on == nn && !memcmp(before, after, on), "saves: Undo brings the saves back byte for byte");
	free(before);
	free(after);
	CHECK(choose(SAVES_UNDO) && local_runs() == 12 && !SV.undone, "saves: UNDO again puts the import back");
	press(BTN_B);
	CHECK(SV.view == SAVES_HOME && SV.undo && !shows(SAVES_UNDO), "saves: home's UNDO IMPORT is START's, no line of a page");
	press(BTN_START);
	CHECK(saves_home_asking() == SAVES_UNDO && !saves_home_yes() && local_runs() == 12, "saves: START asks first, No chosen");
	press(BTN_A);
	CHECK(saves_home_asking() < 0 && local_runs() == 12, "saves: No changes nothing");
	press(BTN_START);
	press(BTN_LEFT);
	press(BTN_A);
	CHECK(local_runs() == 3, "saves: Yes brings the saves from before the import back");
	press(BTN_B);

	/* a second import: the saves Undo held kept as a file */
	CHECK(file_of(base, file, 30, 30, 0), "saves: another file");
	saves_import(file);
	press(0);
	press(BTN_A);
	char replaced[700];
	snprintf(replaced, sizeof replaced, "%s/saves-replaced-1.cwsave", g_data_dir);
	CHECK(local_runs() == 30 && access(replaced, F_OK) == 0, "saves: a second import keeps the replaced Undo as saves-replaced-1.cwsave");
	press(BTN_B);
}

static void test_keep_and_refuse(const char *base) {
	char file[700];
	snprintf(file, sizeof file, "%s/less.cwsave", base);
	CHECK(file_of(base, file, 1, 2, 0), "saves: a file with less progress");
	int runs = local_runs();
	open_home();
	saves_import(file);
	press(0);
	CHECK(SV.view == SAVES_COMPARE && SV.focus == SAVES_KEEP, "saves: the cursor on this device's, more progress");
	press(BTN_A);
	CHECK(SV.view == SAVES_HOME && local_runs() == runs, "saves: KEEP THESE keeps this device's");
	uint8_t junk[64] = "CWSAVE1\n not a carrier";
	snprintf(file, sizeof file, "%s/junk.cwsave", base);
	CHECK(backup_write_file(file, junk, sizeof junk), "saves: a damaged file");
	saves_import(file);
	press(0);
	const char *kept = strstr(SV.note, "Your saves are kept.");
	CHECK(SV.view == SAVES_COMPARE && !shows(SAVES_TAKE) && shows(SAVES_DONE) && kept && !strstr(kept + 1, "Your saves are kept.") &&
		strstr(SV.note, "Not a saves file, or damaged."), "saves: refused with one reason, DONE only: %s", SV.note);
	CHECK(drawn("Damaged"), "saves: the damaged column says so");
	press(BTN_A);
	CHECK(SV.view == SAVES_HOME && local_runs() == runs, "saves: the refusal changed nothing");
}

static void test_place_file(const char *base) {
	automatic = true;
	char file[700];
	snprintf(file, sizeof file, "%s/%s", place, BACKUP_NAME);
	CHECK(file_of(base, file, 50, 50, 0), "saves: another device's file in the copy's place");
	mirror_rescan();
	current = &scene_title;
	saves_tick();
	press(0);
	CHECK(current == &scene_saves && SV.view == SAVES_COMPARE && SV.from_place && strstr(SV.note, "KEEP THESE writes this device's saves over the copy"),
		"saves: the title opens the place's file's comparison, KEEP THESE named plainly: %s", SV.note);
	for (int i = 0; i < 30; ++i) press(0);   /* (one that opened by itself waits half a second) */
	choose(SAVES_KEEP);
	char receipts[700];
	snprintf(receipts, sizeof receipts, "%s/saves-receipts.txt", g_data_dir);
	save_queue_wait();
	size_t n = 0;
	uint8_t *r = backup_read_file(receipts, &n);
	CHECK(r && strstr((const char *)r, "folder ") != NULL, "saves: the answer kept in saves-receipts.txt");
	free(r);
	mirror_rescan();
	current = &scene_title;
	saves_tick();
	CHECK(current == &scene_title, "saves: an answered file does not open again");
	automatic = false;
}

static void test_export(void) {
	open_home();
	int before = exports;
	CHECK(choose(SAVES_EXPORT) && exports == before + 1, "saves: EXPORT hands the file to the picker");
	press(0);
	char out[700], staged[700];
	snprintf(out, sizeof out, "%s/%s", place, BACKUP_NAME);
	snprintf(staged, sizeof staged, "%s/saves-export.tmp", g_data_dir);
	CHECK(SV.view == SAVES_RESULT && strstr(SV.note, "Exported to") && access(staged, F_OK) != 0,
		"saves: the export's result, its staged file gone: %s", SV.note);
	/* (the export's bytes are this device's own where they turn up) */
	size_t n = 0;
	uint8_t *b = backup_read_file(out, &n);
	automatic = true;
	mirror_rescan();
	CHECK(b && !mirror_incoming(), "saves: a manual export writes the receipt: its file is no incoming saves");
	automatic = false;
	free(b);
	press(BTN_B);
	press(BTN_B);
}

static void test_busy(void) {
	open_home();
	CHECK(choose(SAVES_IMPORT) && SV.busy && picker_open, "saves: IMPORT opens the picker");
	CHECK(!strcmp(SV.said, saves_waiting(SAVES_IMPORT)), "saves: home's line says what the picker waits for: \"%s\"", SV.said);
	press(BTN_A);
	CHECK(SV.busy, "saves: nothing chosen while the picker is open");
	press(BTN_B);
	CHECK(cancelled && !picker_open, "saves: B lets go of a picker's wait (the browser's page)");
	memset(&ended, 0, sizeof ended);
	ended.status = -1;
	picker_ended = true;
	press(0);
	CHECK(!SV.busy && SV.view == SAVES_HOME, "saves: a cancelled picker leaves home as it was");
	CHECK(!strcmp(SV.said, saves_cancelled(SAVES_IMPORT)), "saves: ... and says so: \"%s\"", SV.said);
	press(BTN_B);
}

/* This device's saves there but unreadable: said so, never "no saves" */
static void test_unreadable(const char *base) {
	char file[700], dir[700], path[800];
	snprintf(file, sizeof file, "%s/in.cwsave", base);
	CHECK(file_of(base, file, 2, 3, 0), "saves: a file for the unreadable device");
	snprintf(g_data_dir, sizeof g_data_dir, "%.400s/broken", base);
	snprintf(dir, sizeof dir, "%s", g_data_dir);
	snprintf(path, sizeof path, "%s/savedata", dir);
	cw_mkdir(dir);
	cw_mkdir(path);
	snprintf(path, sizeof path, "%s/savedata/profile.sav", dir);
	CHECK(cw_mkdir(path) == 0, "saves: a profile that cannot be read");
	mirror_note();
	open_home();
	saves_import(file);
	press(0);
	CHECK(SV.unreadable && strstr(SV.note, "cannot be read") && !strcmp(saves_label(SAVES_TAKE), "USE THOSE") && drawn("Damaged"),
		"saves: unreadable saves are said so, not called none: %s", SV.note);
	press(BTN_B);
	press(BTN_B);
}

/* A cloud link of the test's own: what it pulled, and what SAVES pushed
 * and told it */
static struct {
	CloudState st;
	uint8_t *pulled;
	size_t pulled_n;
	uint32_t pulled_gen;
	int pulls, pushes;
	uint32_t pushed_from;
} FC;
static void fc_state(CloudState *out) {
	FC.st.pulled = FC.pulled != NULL;
	*out = FC.st;
}
static bool fc_create(void) { return FC.st.linked = true; }
static bool fc_join(const uint8_t *bytes, size_t n) { (void)bytes; return n == 36 && (FC.st.linked = true); }
static uint8_t *fc_link_bytes(size_t *n) { *n = 0; return NULL; }
static void fc_unlink(void) { FC.st.linked = false; }
static bool fc_pull(void) { ++FC.pulls; return true; }
static bool fc_push(uint8_t *saves, size_t n, uint32_t from, uint32_t hash) {
	(void)n;
	(void)hash;
	free(saves);
	++FC.pushes;
	FC.pushed_from = from;
	return true;
}
static bool fc_drop(void) { FC.st.linked = false; return true; }
static uint8_t *fc_take(size_t *n, uint32_t *generation) {
	uint8_t *b = FC.pulled;
	*n = FC.pulled_n;
	*generation = FC.pulled_gen;
	FC.pulled = NULL;
	return b;
}
static void fc_synced(uint32_t generation, uint32_t hash) {
	FC.st.generation = generation;
	FC.st.hash = hash;
}
static void fc_wait(uint32_t ms) { (void)ms; }
static const CloudLink FAKE_CLOUD = { fc_state, fc_create, fc_join, fc_link_bytes, fc_unlink, fc_pull, fc_push, fc_drop, fc_take, fc_synced, fc_wait };

/* (another device's saves pulled from the slot at `generation`) */
static bool pull_of(const char *base, int runs, int best, int depth, uint32_t generation) {
	char file[700];
	snprintf(file, sizeof file, "%s/cloud.cwsave", base);
	if (!file_of(base, file, runs, best, depth)) return false;
	FC.pulled = backup_read_file(file, &FC.pulled_n);
	FC.pulled_gen = generation;
	return FC.pulled != NULL;
}

static uint32_t local_hash(void) {
	BackupInfo info;
	mirror_note();
	return mirror_local(&info) ? info.hash : 0;
}

/* Saves kept in step: the start's pull, a slot's newer saves taken in
 * where this device stood still, compared where both moved on, KEEP
 * THESE pushing this device's from the slot's generation */
static void test_cloud(const char *base) {
	snprintf(g_data_dir, sizeof g_data_dir, "%.400s/cloudy", base);
	cw_mkdir(g_data_dir);
	CHECK(progress(g_data_dir, 3, 9, 4), "cloud: this device's saves");
	cloud_link_set(&FAKE_CLOUD);
	saves_cloud_start();
	current = &scene_title;
	saves_tick();
	CHECK(!FC.pulls, "cloud: nothing pulled where this device has no slot");
	FC.st.linked = true;
	FC.st.generation = 3;
	FC.st.hash = local_hash();
	saves_tick();
	CHECK(FC.pulls == 1 && saves_cloud_settling(), "cloud: the start's pull, CONTINUE waiting for it");
	CHECK(pull_of(base, 7, 12, 6, 4), "cloud: another device's saves pulled");
	saves_tick();
	CHECK(local_runs() == 7 && FC.st.generation == 4 && !saves_cloud_settling(), "cloud: taken in where this device stood still (%d runs, generation %u)",
		local_runs(), (unsigned)FC.st.generation);
	CHECK(backup_can_undo(g_data_dir), "cloud: ... UNDO IMPORT after it");
	char text[160];
	int frame, len;
	CHECK(saves_cloud_note(text, sizeof text, &frame, &len) && strstr(text, "Cloud: Layer 6 from"), "cloud: the title says which run came, and from where: %s", text);
	CHECK(pull_of(base, 7, 12, 6, 4) && (saves_tick(), FC.st.generation == 4 && current == &scene_title),
		"cloud: the same saves pulled again change nothing");
	CHECK(progress(g_data_dir, 8, 12, 2), "cloud: this device moves on");
	local_hash();
	CHECK(pull_of(base, 9, 14, 7, 5), "cloud: ... and so does the slot");
	saves_tick();
	CHECK(current == &scene_saves && SV.view == SAVES_COMPARE && SV.from_cloud, "cloud: both moved on: the comparison");
	CHECK(!strcmp(saves_label(SAVES_TAKE), "USE THOSE") && !strcmp(saves_panel_title(true), "THE CLOUD") && strstr(SV.note, "KEEP THESE sends"),
		"cloud: ... in the cloud's words: %s", SV.note);
	press(BTN_START);   /* (one that opened by itself takes no press for half a second) */
	CHECK(SV.view == SAVES_COMPARE && FC.pushes == 0, "cloud: a START mashed through the title answers nothing");
	for (int i = 0; i < 30; ++i) press(0);
	CHECK(choose(SAVES_KEEP) && FC.pushes == 1 && FC.pushed_from == 5 && local_runs() == 8,
		"cloud: KEEP THESE pushes this device's from the slot's generation (%d pushes, from %u)", FC.pushes, (unsigned)FC.pushed_from);
	press(BTN_B);

	/* a save pushed once it rests, packed beside the frame */
	int pushes = FC.pushes;
	FC.st.generation = 6;
	FC.st.hash = local_hash();
	CHECK(progress(g_data_dir, 9, 12, 3), "cloud: another save here");
	mirror_note();
	mirror_tick();
	CHECK(save_work_free(), "cloud: nothing packed before the saves rest");
	ticks += 4000;
	mirror_tick();
	CHECK(!save_work_free() && FC.pushes == pushes, "cloud: packed beside the frame that began it");
	save_work_wait();
	CHECK(FC.pushes == pushes + 1 && FC.pushed_from == 6, "cloud: ... then pushed from the slot's generation (%d pushes, from %u)", FC.pushes - pushes, (unsigned)FC.pushed_from);
	/* a pack that a pull taken in outdates: never pushed over it */
	CHECK(progress(g_data_dir, 10, 12, 3), "cloud: a save whose pack is under way ...");
	mirror_note();
	ticks += 4000;
	mirror_tick();
	CHECK(!save_work_free() && progress(g_data_dir, 20, 30, 9), "cloud: ... as another device's saves are taken in");
	mirror_note();
	fc_synced(7, 0);
	save_work_wait();
	CHECK(FC.pushes == pushes + 1, "cloud: the outdated pack is not pushed from the slot's new generation");
	ticks += 4000;
	mirror_tick();
	save_work_wait();
	CHECK(FC.pushes == pushes + 2 && FC.pushed_from == 7, "cloud: ... these saves are, once they rest (%d pushes, from %u)", FC.pushes - pushes, (unsigned)FC.pushed_from);
	mirror_note();
	mirror_flush();
	CHECK(FC.pushes == pushes + 3 && save_work_free(), "cloud: the app going away has them packed and pushed before it goes");
	cloud_link_set(NULL);
	save_queue_quit();
}

int main(void) {
	char base[128];
	snprintf(base, sizeof base, "build/host/test-saves-%d", (int)getpid());
	remove_tree(base);
	cw_mkdir(base);
	snprintf(g_data_dir, sizeof g_data_dir, "%s/device", base);
	snprintf(place, sizeof place, "%s/place", base);
	cw_mkdir(g_data_dir);
	cw_mkdir(place);
	P.w = 240;
	P.h = 160;
	R.data = (uint8_t *)base;   /* Verified slots, no ROM bytes used. */
	for (int x = 0; x < XROM_COUNT; ++x) XR[x].data = R.data;
	bool made = progress(g_data_dir, 3, 9, 4);
	CHECK(made, "saves: invented local saves");
	if (made) {
		test_rows();
		test_home();
		test_dive(base);
		test_import_undo(base);
		test_keep_and_refuse(base);
		test_place_file(base);
		test_export();
		test_busy();
		test_unreadable(base);
		test_cloud(base);
	}
	free(SV.bytes);
	remove_tree(base);
	if (failures) return 1;
	printf("saves: three views, hidden buttons, the comparison's answers, Undo at once, the place's file kept by an answer\n");
	return 0;
}
