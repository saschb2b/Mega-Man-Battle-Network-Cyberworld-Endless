/* test_keynote.h. */
#include "test_keynote.h"

#include <stdio.h>
#include <string.h>

#include "achievement_view.h"
#include "jukebox_text.h"
#include "keynote_words.h"
#include "rom.h"

static int failures;
#define CHECK(cond, ...) do { if (!(cond)) { ++failures; printf("FAIL %s:%d: ", __FILE__, __LINE__); printf(__VA_ARGS__); printf("\n"); } } while (0)

/* Whether `s` tells the number `n` between these words */
static bool tells(const char *s, const char *before, int n, const char *after) {
	char want[64];
	snprintf(want, sizeof want, "%s%d%s", before, n, after);
	return strstr(s, want) != NULL;
}

/* `words` counted with all three cartridges in, as whoever watches has them */
static void counted_with_all(char *out, size_t n, const char *words, KeynoteCount what) {
	uint8_t byte = 0, *was = R.data, *others[XROM_COUNT];
	R.data = &byte;
	for (int x = 0; x < XROM_COUNT; ++x) { others[x] = XR[x].data; XR[x].data = &byte; }
	keynote_counted(out, n, words, what);
	R.data = was;
	for (int x = 0; x < XROM_COUNT; ++x) XR[x].data = others[x];
}

int test_keynote(void (*talk)(const char *what, const char *s)) {
	static const char *const said[] = {
		keynote_morning, keynote_changes, keynote_new_pet, keynote_walking, keynote_slowly, keynote_time, keynote_next, keynote_map,
		keynote_back_row, keynote_megaman, keynote_blue, keynote_pink, keynote_virus, keynote_feed, keynote_songs, keynote_emblems,
		keynote_square, keynote_everybody, keynote_more, keynote_bye, keynote_one_more, keynote_look_up, keynote_capsule, keynote_price,
		keynote_please, keynote_lan, keynote_homework, keynote_rings, keynote_mailed,
	};
	/* (what the Navi Log and the Jukebox hold is counted as the show is on: every song of every cartridge) */
	char s[256], emblems[256], songs[256], slide[8];
	counted_with_all(emblems, sizeof emblems, keynote_emblems, KEYNOTE_EMBLEMS);
	CHECK(tells(emblems, "Emblems! ", achievement_total(), " of them!"), "Dad's Emblems are not %d: %s", achievement_total(), emblems);
	counted_with_all(songs, sizeof songs, keynote_songs, KEYNOTE_SONGS);
	CHECK(tells(songs, "I counted ", jukebox_song_count, ".") && tells(songs, "And ", jukebox_song_count, " songs"), "the Jukebox has %d songs: %s",
		jukebox_song_count, songs);
	counted_with_all(slide, sizeof slide, slide_counted, KEYNOTE_SONGS);
	CHECK(tells(slide, "", jukebox_song_count, ""), "the screen counts %s songs", slide);

	for (size_t i = 0; i < sizeof said / sizeof *said; ++i) {
		keynote_counted(s, sizeof s, said[i], KEYNOTE_NO_COUNT);
		talk("the keynote", said[i] == keynote_songs ? songs : said[i] == keynote_emblems ? emblems : s);
	}
	return failures;
}
