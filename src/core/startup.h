/* The start's data folder, ROMs and the player's files in it (startup.c),
 * for main.c and the no-ROM screens. */
#ifndef CW_STARTUP_H
#define CW_STARTUP_H

#include <stdbool.h>
#include <stddef.h>

/* The desktop builds (host, linux) open a window and keep their files in
 * the user's data folder; the handheld port fills the screen and keeps them
 * beside itself (its launcher passes --data-dir and --rom-dir). */
#ifdef CW_DESKTOP
#define DESKTOP true
#else
#define DESKTOP false
#endif
#ifdef CW_IOS
#define IOS true
#else
#define IOS false
#endif

/* Where the game's own output goes: on Android, whose apps' stdout and
 * stderr go nowhere, to logcat under "Cyberworld" (the online lines, the
 * Arena's hashes and stalls, frame_log's); elsewhere where it went */
void startup_output(void);
/* The arguments as the program's own paths: SDL hands them over as UTF-8
 * whatever Windows' code page is (compat.h); elsewhere as they came */
void startup_args(int argc, char **argv);
/* The ROMs read, said at the start */
void say_roms(void);
void data_dir_setup(bool given);
/* Local ROM folders, in search order, before looking in Downloads. */
int desktop_rom_dirs(char dirs[4][600]);
/* (desktops) The window the start opens over the whole screen:
 * settings.ini's fullscreen where one was kept (Options' Display, Alt+Enter),
 * else on a big screen (`big`: desktop_big_screen) */
bool startup_fullscreen(bool big);
/* The ROM at the start (not the 3DS's): --rom-dir's, else the platform's */
bool start_rom(const char *rom_dir, char *msg, size_t msglen);
/* The sound's command-line flags, over settings.ini's (-1 where one is
 * not given): --sound's SoundFilter, --low-pass's level, --output's
 * SoundOutput, --music's and --effects' levels (sound_heard.h),
 * --bn5-music's cartridge (1 gba, 0 ds: bn5_gba.h) */
typedef struct { int filter, low_pass, output, music, effects, bn5_gba; } SoundArgs;
#define SOUND_ARGS_NONE { -1, -1, -1, -1, -1, -1 }

/* The player's files in the data folder, none headless (a test's input is
 * its own): the keys, the controllers' map, the settings, the touch
 * controls; --pad's virtual controller with pad.ini, headless too;
 * --smooth-motion's on or off (`smooth_arg`, -1 for neither) and
 * the sound's flags (`sound`, SoundArgs: headless too) and
 * --screen's scale (`screen_arg`, display.h's word, headless too) over
 * settings.ini; then the anonymous statistics' session (analytics_net.h),
 * a player's own where `plain` (no test's or developer's option) */
void player_files(bool headless, int smooth_arg, const SoundArgs *sound, const char *screen_arg, bool plain);
/* ... the sound's flags (--sound, --low-pass, --output, --music,
 * --effects and --bn5-music) into `sound`: true where `flag` was one */
bool player_sound_flag(SoundArgs *sound, const char *flag, const char *val);
/* ... and the GBA's screen's flags (display_arg's), set at once and kept
 * over settings.ini's lines: true where `flag` was one */
bool player_screen_flag(const char *flag, const char *val);

#endif
