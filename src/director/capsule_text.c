/* capsule_text.h. */
#include "capsule_text.h"

#include "capsule.h"
#include "save.h"

const char *capsule_saved_words(void) { return save_slot_weekly() ? "Dive saved" : "Run saved"; }
const char *capsule_unsaved_words(void) { return save_slot_weekly() ? "Dive not saved" : "Run not saved"; }

const char capsule_tap[] = "TAP";
const char capsule_accepted[] = "ACCEPTED";
const char capsule_emblem[] = "NEW EMBLEM";
const char capsule_emblems[] = "EMBLEMS";
const char capsule_emblem_does[] = "LOG";
const char capsule_song_new[] = "NEW SONG";
const char capsule_song_does[] = "PLAY";
const char capsule_song_off[] = "Layer's own";
const char capsule_song_none[] = "No songs yet";
const char capsule_song_where[] = "IN MYSTERY DATA";
const char *const capsule_mode_does[3] = { "REPEAT", "IN ORDER", "SHUFFLE" };
const char capsule_back_does[] = "BACK";
const char capsule_play_does[] = "PLAY";
const char capsule_stop_does[] = "STOP";
const char capsule_next_does[] = "NEXT";
const char capsule_list_does[] = "JUKEBOX";
