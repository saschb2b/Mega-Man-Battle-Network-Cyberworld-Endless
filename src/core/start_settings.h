/* settings.ini read at the start (startup.c's player_files), made with
 * the defaults where it is missing. */
#ifndef CW_START_SETTINGS_H
#define CW_START_SETTINGS_H

/* settings.ini at `path`: its lines set, or the file written with the defaults */
void settings_load(const char *path);

#endif
