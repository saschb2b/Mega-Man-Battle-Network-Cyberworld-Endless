/* settings.ini read at the start (startup.c's player_files), made with
 * the defaults where it is missing. */
#ifndef CW_START_SETTINGS_H
#define CW_START_SETTINGS_H

/* settings.ini at `path`: its lines set, or the file written with the defaults */
void settings_load(const char *path);
/* A start that reads no settings.ini (headless, not --dev settings): A's
 * reach wide, the reach every scripted route was timed on (the
 * scenarios', the screenshots', the trailers'); a player's BN6's own */
void settings_unread(void);

#endif
