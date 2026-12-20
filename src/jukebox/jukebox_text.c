/* jukebox_text.h. Each song is named for where it plays: its maps' music
 * lists, its battles' records, the scripts and code that start it
 * (docs/game/pet.md, The Jukebox, says which are verified and how; BN5's
 * read by tools/bn5_songs.py, BN4's by tools/bn4_songs.py). Community
 * music lists identify themes the script searches missed. Keep table
 * order stable for album_find's seeded picks. The player filters by kind. */
#include "jukebox_text.h"

#include <stdio.h>

const JukeSong jukebox_songs[] = {
	/* Battle Network 6 */
	{ 0, 0x03, JUKE_TOWNS, "Central Town" },
	{ 0, 0x04, JUKE_TOWNS, "Indoors" },
	{ 0, 0x05, JUKE_TOWNS, "Cyber Academy" },
	{ 0, 0x06, JUKE_TOWNS, "Seaside Town" },
	{ 0, 0x07, JUKE_TOWNS, "Sky Town" },
	{ 0, 0x08, JUKE_TOWNS, "Green Town" },
	{ 0, 0x24, JUKE_TOWNS, "ACDC Town" },
	{ 0, 0x25, JUKE_TOWNS, "The Expo" },
	{ 0, 0x13, JUKE_NET, "The Net" },
	{ 0, 0x10, JUKE_NET, "Robot Control" },
	{ 0, 0x11, JUKE_NET, "Aquarium Comp" },
	{ 0, 0x12, JUKE_NET, "Judge Tree Comp" },
	{ 0, 0x0A, JUKE_NET, "Mr.Weather Comp" },
	{ 0, 0x18, JUKE_NET, "Pavilion" },
	{ 0, 0x20, JUKE_NET, "Pavilion Comp" },
	{ 0, 0x09, JUKE_NET, "Graveyard" },
	{ 0, 0x14, JUKE_NET, "Undernet" },
	{ 0, 0x21, JUKE_NET, "Cybeasts" },
	{ 0, 0x15, JUKE_BATTLES, "Virus Busting" },
	{ 0, 0x1C, JUKE_BATTLES, "Before the Boss" },
	{ 0, 0x16, JUKE_BATTLES, "Boss Battle" },
	{ 0, 0x22, JUKE_BATTLES, "Crossover" },
	{ 0, 0x17, JUKE_BATTLES, "Final Battle" },
	{ 0, 0x23, JUKE_STORY, "Shark Chase" },
	{ 0, 0x02, JUKE_STORY, "Villains" },
	{ 0, 0x0B, JUKE_STORY, "Something's Up" },
	{ 0, 0x0C, JUKE_STORY, "Crisis" },
	{ 0, 0x0D, JUKE_STORY, "Sorrow" },
	{ 0, 0x0E, JUKE_STORY, "Good Times" },
	{ 0, 0x0F, JUKE_STORY, "Transmission" },
	{ 0, 0x01, JUKE_SCREENS, "Title" },
	{ 0, 0x1E, JUKE_SCREENS, "NaviCust" },
	{ 0, 0x19, JUKE_SCREENS, "Victory" },
	{ 0, 0x1F, JUKE_SCREENS, "Fanfare" },
	{ 0, 0x1A, JUKE_SCREENS, "Defeat" },
	{ 0, 0x1B, JUKE_SCREENS, "Game Over" },
	{ 0, 0x1D, JUKE_SCREENS, "Credits" },
	/* Battle Network 5 Double Team DS */
	{ 1, 0x03, JUKE_TOWNS, "ACDC Town" },
	{ 1, 0x04, JUKE_TOWNS, "Indoors" },
	{ 1, 0x05, JUKE_TOWNS, "SciLab" },
	{ 1, 0x13, JUKE_NET, "The Net" },
	{ 1, 0x10, JUKE_NET, "Main Comp" },
	{ 1, 0x14, JUKE_NET, "Undernet" },
	{ 1, 0x22, JUKE_NET, "Liberation" },
	{ 1, 0x15, JUKE_BATTLES, "Virus Busting" },
	{ 1, 0x1C, JUKE_BATTLES, "Before the Boss" },
	{ 1, 0x16, JUKE_BATTLES, "Boss Battle" },
	{ 1, 0x17, JUKE_BATTLES, "Final Battle" },
	{ 1, 0x02, JUKE_STORY, "Nebula" },
	{ 1, 0x0B, JUKE_STORY, "A Stranger" },
	{ 1, 0x0C, JUKE_STORY, "Crisis" },
	{ 1, 0x0D, JUKE_STORY, "Sorrow" },
	{ 1, 0x0E, JUKE_STORY, "Hope" },
	{ 1, 0x0F, JUKE_STORY, "Transmission" },
	{ JUKE_BN5, JUKE_BEACH_DAY, JUKE_TOWNS, "Beach Day" },
	{ 1, 0x23, JUKE_STORY, "Challenge" },
	{ 1, 0x01, JUKE_SCREENS, "Title" },
	{ 1, 0x1E, JUKE_SCREENS, "NaviCust" },
	{ 1, 0x19, JUKE_SCREENS, "Victory" },
	{ 1, 0x1F, JUKE_SCREENS, "Fanfare" },
	{ 1, 0x24, JUKE_SCREENS, "One-Turn Win" },
	{ 1, 0x18, JUKE_SCREENS, "Area Liberated" },
	{ 1, 0x1A, JUKE_SCREENS, "Defeat" },
	{ 1, 0x1B, JUKE_SCREENS, "Game Over" },
	{ 1, 0x1D, JUKE_SCREENS, "Credits" },
	{ 1, 0x07, JUKE_TOWNS, "Queen Bohemia" },
	{ 1, 0x08, JUKE_TOWNS, "End City" },
	{ 1, 0x09, JUKE_TOWNS, "Nebula Base" },
	{ 1, 0x11, JUKE_NET, "Drill Comp" },
	{ 1, 0x12, JUKE_NET, "Factory Comp" },
	{ 1, 0x20, JUKE_NET, "Ship Comp" },
	{ 1, 0x21, JUKE_NET, "Gargoyle Comp" },
	/* Battle Network 4 Red Sun */
	{ 2, 0x02, JUKE_TOWNS, "ACDC Town" },
	{ 2, 0x03, JUKE_TOWNS, "Indoors" },
	{ 2, 0x04, JUKE_TOWNS, "ElecTown" },
	{ 2, 0x05, JUKE_TOWNS, "Den Dome" },
	{ 2, 0x08, JUKE_TOWNS, "Space Center" },
	{ 2, 0x12, JUKE_NET, "The Net" },
	{ 2, 0x0F, JUKE_NET, "ElecTower Comp" },
	{ 2, 0x13, JUKE_NET, "Undernet" },
	{ 2, 0x21, JUKE_BATTLES, "Tutorial" },
	{ 2, 0x14, JUKE_BATTLES, "Virus Busting" },
	{ 2, 0x1B, JUKE_BATTLES, "Before the Boss" },
	{ 2, 0x15, JUKE_BATTLES, "Boss Battle" },
	{ 2, 0x17, JUKE_BATTLES, "Tournament Bout" },
	{ 2, 0x16, JUKE_BATTLES, "Final Battle" },
	{ 2, 0x01, JUKE_STORY, "Nebula" },
	{ 2, 0x0A, JUKE_STORY, "Something's Up" },
	{ 2, 0x0B, JUKE_STORY, "Emergency" },
	{ 2, 0x0C, JUKE_STORY, "Sorrow" },
	{ 2, 0x0D, JUKE_STORY, "Hope" },
	{ 2, 0x06, JUKE_TOWNS, "Castillo" },
	{ 2, 0x07, JUKE_TOWNS, "Netopia" },
	{ 2, 0x09, JUKE_STORY, "Tournament" },
	{ 2, 0x1F, JUKE_STORY, "Champion" },
	{ 2, 0x00, JUKE_SCREENS, "Title" },
	{ 2, 0x0E, JUKE_SCREENS, "Jack In" },
	{ 2, 0x1D, JUKE_SCREENS, "NaviCust" },
	{ 2, 0x18, JUKE_SCREENS, "Victory" },
	{ 2, 0x1E, JUKE_SCREENS, "Fanfare" },
	{ 2, 0x19, JUKE_SCREENS, "Defeat" },
	{ 2, 0x1A, JUKE_SCREENS, "Game Over" },
	{ 2, 0x1C, JUKE_SCREENS, "Credits" },
	{ 2, 0x10, JUKE_NET, "ToyRobo Comp" },
	{ 2, 0x11, JUKE_NET, "Meteor Comp" },
	{ 2, 0x20, JUKE_NET, "Dracky Comp" },
	/* Double Team DS's alternate battle themes, in cartridge order. */
	{ 1, 0x25, JUKE_BATTLES, "BN1 Battle" },
	{ 1, 0x26, JUKE_BATTLES, "BN2 Battle" },
	{ 1, 0x27, JUKE_BATTLES, "BN3 Battle" },
	{ 1, 0x28, JUKE_BATTLES, "BN4 Battle" },
	{ 1, 0x29, JUKE_BATTLES, "BN4.5 Battle" },
};
const int jukebox_song_count = (int)(sizeof jukebox_songs / sizeof *jukebox_songs);

const char *const jukebox_kind_names[JUKE_KINDS] = { "Towns", "The Net", "Battles", "Story", "Screens" };
const char *const jukebox_game_tags[JUKE_GAMES] = { "BN6", "BN5", "BN4" };
const char *const jukebox_mode_names[3] = { "Repeat", "In order", "Shuffle" };

const char jukebox_title[] = "Jukebox";
const char jukebox_now_label[] = "NOW PLAYING";
const char jukebox_idle_label[] = "COLLECTION";
const char jukebox_empty[] = "No songs yet";
const char *const jukebox_find[3] = { "Find songs in", "Mystery Data", "on the Net." };

void jukebox_number_words(char *out, int n, int song) { snprintf(out, (size_t)n, "No. %02X", song); }

void jukebox_loops_words(char *out, int n, int loops) {
	if (loops <= 0) snprintf(out, (size_t)n, "%s", "");
	else snprintf(out, (size_t)n, "x%d", loops);
}

const char jukebox_mono[] = "MONO", jukebox_stereo[] = "STEREO";

JukeSong jukebox_entry(int index, char title[JUKE_TITLE_MOST + 1]) {
	if (index < jukebox_song_count) return jukebox_songs[index];
	uint8_t id = (uint8_t)(index - jukebox_song_count);
	if (id) snprintf(title, JUKE_TITLE_MOST + 1, "Voice %03d", id);
	else snprintf(title, JUKE_TITLE_MOST + 1, "DS Stream");
	return (JukeSong){ JUKE_BN5, id, JUKE_KINDS, title };
}

void jukebox_clip_page(char *out, int n, int page) {
	snprintf(out, (size_t)n, "DS Audio %d", page);
}
