/* test_keynote.h. */
#include "test_keynote.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "achievement_list.h"
#include "jukebox_text.h"
#include "keynote_words.h"

static int failures;
#define CHECK(cond, ...) do { if (!(cond)) { ++failures; printf("FAIL %s:%d: ", __FILE__, __LINE__); printf(__VA_ARGS__); printf("\n"); } } while (0)

/* Whether `s` tells the number `n` between these words */
static bool tells(const char *s, const char *before, int n, const char *after) {
	char want[64];
	snprintf(want, sizeof want, "%s%d%s", before, n, after);
	return strstr(s, want) != NULL;
}

int test_keynote(void (*talk)(const char *what, const char *s)) {
	static const char *const said[] = {
		keynote_morning, keynote_changes, keynote_new_pet, keynote_walking, keynote_slowly, keynote_time, keynote_next, keynote_map,
		keynote_back_row, keynote_megaman, keynote_blue, keynote_pink, keynote_virus, keynote_feed, keynote_songs, keynote_emblems,
		keynote_square, keynote_everybody, keynote_more, keynote_bye, keynote_one_more, keynote_look_up, keynote_capsule, keynote_price,
		keynote_please, keynote_lan, keynote_homework, keynote_rings, keynote_mailed,
	};
	for (size_t i = 0; i < sizeof said / sizeof *said; ++i) talk("the keynote", said[i]);

	/* (one more Emblem, or a song of BN6's named: Dad and Chaud count again) */
	int emblems = 0;
	for (int p = 0; p < LOG_PAGES + LOG_FRIEND_PAGES; ++p) emblems += achievement_log[p].count;
	CHECK(tells(keynote_emblems, "Emblems! ", emblems, " of them!"), "Dad's Emblems are not %d: %s", emblems, keynote_emblems);
	int songs = 0;
	for (int i = 0; i < jukebox_song_count; ++i) songs += jukebox_songs[i].game == 0;
	CHECK(tells(keynote_songs, "I counted ", songs, ".") && tells(keynote_songs, "And ", songs, " songs") && atoi(slide_counted) == songs,
		"the Jukebox has %d songs of BN6's: %s", songs, keynote_songs);
	return failures;
}
