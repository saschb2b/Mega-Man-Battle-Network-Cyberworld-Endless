/* A discovery rides with the first Mystery Data of a layer. No roll
 * comes out of the run. See docs/game/pet.md, The Jukebox. */
#include "album.h"

#include <stdbool.h>
#include <stddef.h>
#include <string.h>

int album_slot(const JukeSong *song) { return song->game * ALBUM_SIDE + song->song; }

const JukeSong *album_saved(unsigned id) {
	for (int k = 0; id && k < jukebox_song_count; ++k)
		if ((unsigned)album_slot(&jukebox_songs[k]) + 1 == id) return &jukebox_songs[k];
	return NULL;
}

/* Each family has a signature tune on BN6 alone. */
const JukeSong *album_favourite(int family) {
	static const uint8_t want[] = {
		0, 0x08, 0x06, 0x13, 0x16, 0x0A, 0x07, 0x10, 0x11, 0x12,
		0, 0x14, 0x04, 0, 0x0E, 0x05, 0x21, 0x0F, 0x18, 0x24,
		0x09, 0x22, 0x03, 0x15, 0x23, 0x1C, 0x0B, 0x25, 0x1E, 0x02
	};
	if ((unsigned)family >= sizeof want || !want[family]) return NULL;
	for (int k = 0; k < jukebox_song_count; ++k)
		if (!jukebox_songs[k].game && jukebox_songs[k].song == want[family]) return &jukebox_songs[k];
	return NULL;
}

int album_count(const uint32_t *songs, unsigned games) {
	int n = 0;
	for (int k = 0; k < jukebox_song_count; ++k) {
		const JukeSong *s = &jukebox_songs[k];
		if ((games & (1u << s->game)) && (!songs || songs[album_slot(s)])) ++n;
	}
	return n;
}

/* Every recording has one biggest fan. Related themes on the guest
 * cartridges can become favourites too. */
static bool shares_theme(const JukeSong *s) {
	/* Preserve the original guest matches when a song changes section.
	 * A shared number alone can mean unrelated songs on two cartridges. */
	static const uint8_t bn5[] = { 0x02, 0x03, 0x04, 0x05, 0x0B, 0x0E, 0x0F, 0x10, 0x13, 0x14, 0x15, 0x16, 0x1C, 0x1E };
	static const uint8_t bn4[] = { 0x03, 0x04, 0x05, 0x08, 0x0B, 0x12, 0x13, 0x15, 0x16, 0x1E };
	if (!s->game) return true;
	if (s->game == JUKE_BN5) return memchr(bn5, s->song, sizeof bn5) != NULL;
	return s->game == JUKE_BN4 && memchr(bn4, s->song, sizeof bn4) != NULL;
}

int album_fan(const JukeSong *s) {
	if (shares_theme(s)) for (int i = 1; i <= 29; ++i) {
		const JukeSong *theme = album_favourite(i);
		if (theme && theme->song == s->song) return i;
	}
	int i = album_slot(s) % 27 + 1;
	if (i >= 10) ++i;
	if (i >= 13) ++i;
	return i;
}

const JukeSong *album_find(uint32_t *songs, unsigned games, uint32_t seed, int first) {
	/* Keep the source even for an absent cartridge. Returning to a
	 * checkpoint or switching ROMs cannot farm the same data twice. */
	uint32_t key = seed ? seed : UINT32_MAX;
	for (int i = 0; i < ALBUM_SLOTS; ++i)
		if (songs[i] == key) return NULL;
	const JukeSong *wanted = first && !album_count(songs, games) ? album_favourite(first) : NULL;
	const JukeSong *pick = NULL;
	uint32_t n = 0, roll = key;
	for (int i = 0; i < jukebox_song_count; ++i) {
		const JukeSong *s = &jukebox_songs[i];
		if (!(games & (1u << s->game)) || songs[album_slot(s)]) continue;
		if (s == wanted) { pick = s; break; }
		roll ^= roll << 13;
		roll ^= roll >> 17;
		roll ^= roll << 5;
		if (!(roll % ++n)) pick = s;
	}
	if (pick) songs[album_slot(pick)] = key;
	return pick;
}
