/* A base camp scene's sounds and music (camp_stage.h). BN6's, and a song of BN5's:
 * its scripts play it where help comes and where MegaMan's voice is heard
 * again (docs/game/pet.md, the Jukebox's Hope), and here it is what Dr.
 * Hikari knows of the two of them. */
#include "camp_stage.h"

#include "bn5_music.h"
#include "bn6.h"
#include "bn6_sound.h"
#include "emu.h"
#include "gamecall.h"
#include "lan_house.h"
#include "low_note.h"
#include "rom.h"
#include "xsong.h"

void camp_sound(int id) {
	enum { LOUD = 170 };
	if (id == CAMP_LOW) low_note(LOUD);
	else game_call_then_update(BN6_PLAY_SOUND, (uint32_t)id, 0);
}

static int hope(void) { return xsong_install_sound(XROM_BN5_DS_US, BN5_SONG_HOPE, CAMP_HUSH); }

void camp_song_ready(void) { hope(); }

static bool lullaby;   /* what plays is one */

void camp_song(int song) {
	/* (the room's own is named as playing while it is kept quiet: camp_way.c, to_home) */
	emu_write8(BN6_SONG_PLAYING, 0xFF);
	lullaby = song == CAMP_LULLABY;
	camp.lull = (CampRamp){ 0 };
	game_call_then_update(BN6_PLAY_MUSIC, (uint32_t)(lullaby ? LAN_HOUSE_SONG : song == CAMP_HOPE ? hope() : song), 0);
}

/* ---- Lan's room's song, asleep ---- */

/* Written to BN6's own player as the library's m4aMPlayTempoControl,
 * PitchControl and VolumeControl do, over the song as it plays: as it goes
 * to sleep with him it slows and sinks, and in his dream it is a music box's,
 * slow and an octave up, without its drums. In 256ths, and of a semitone. */
enum { SLOWED = 150, SUNK = -5 * 256, BOX = 148, OCTAVE = 12 * 256, DRUMS = 3, ALL = 0x40, PITCH_CHANGED = 0x0C };

static void tempo_to(int u) {
	uint16_t d = emu_read16(BN6_MUSIC_PLAYER + BN6_MPLAY_TEMPO_D), f = (uint16_t)u, i = (uint16_t)(d * (uint32_t)u >> 8);
	if (emu_read16(BN6_MUSIC_PLAYER + BN6_MPLAY_TEMPO_U) == f && emu_read16(BN6_MUSIC_PLAYER + BN6_MPLAY_TEMPO_I) == i) return;
	emu_write(BN6_MUSIC_PLAYER + BN6_MPLAY_TEMPO_U, &f, sizeof f);
	emu_write(BN6_MUSIC_PLAYER + BN6_MPLAY_TEMPO_I, &i, sizeof i);
}

/* A track's, where it is not that already: BN6 clears them as a song begins */
static void track_to(uint32_t t, int pitch, bool heard) {
	uint8_t flags = emu_read8(t + BN6_TRACK_FLAGS), key = (uint8_t)(pitch >> 8), part = (uint8_t)pitch;
	if (!(flags & BN6_TRACK_EXISTS)) return;
	if (emu_read8(t + BN6_TRACK_KEY_X) != key || emu_read8(t + BN6_TRACK_PITCH_X) != part) {
		emu_write8(t + BN6_TRACK_KEY_X, key);
		emu_write8(t + BN6_TRACK_PITCH_X, part);
		flags |= PITCH_CHANGED;
	}
	if (!heard && emu_read8(t + BN6_TRACK_VOL_X)) {
		emu_write8(t + BN6_TRACK_VOL_X, 0);
		flags |= BN6_TRACK_VOL_CHANGED;
	}
	emu_write8(t + BN6_TRACK_FLAGS, flags);
}

void camp_song_tick(void) {
	int k = camp.lull.now;
	if ((!lullaby && !k) || !emu_read32(BN6_MUSIC_PLAYER) || (emu_read32(BN6_MUSIC_STATUS) & BN6_MUSIC_STOPPED)) return;
	tempo_to(lullaby ? BOX : 256 - (256 - SLOWED) * k / 256);
	uint32_t tracks = emu_read32(BN6_MUSIC_PLAYER + BN6_MPLAY_TRACK_LIST);
	for (int i = 0, n = emu_read8(BN6_MUSIC_PLAYER + BN6_MPLAY_TRACK_COUNT); i < n; ++i)
		track_to(tracks + (uint32_t)i * BN6_TRACK_SIZE, lullaby ? OCTAVE : SUNK * k / 256, !lullaby || i != DRUMS);
}

/* ---- and its end ---- */

/* As the library's own m4aMPlayFadeOut begins one: its level down a
 * sixteenth each `each` frames, and the song stopped at its end */
void camp_song_fade(int frames) {
	enum { STEPS = 16, LEVEL = 0x100 };
	uint16_t each = (uint16_t)(frames > STEPS ? frames / STEPS : 1), level = LEVEL;
	emu_write(BN6_MUSIC_PLAYER + BN6_MPLAY_FADE_OC, &each, sizeof each);
	emu_write(BN6_MUSIC_PLAYER + BN6_MPLAY_FADE_OV, &level, sizeof level);
	emu_write(BN6_MUSIC_PLAYER + BN6_MPLAY_FADE_OI, &each, sizeof each);
}
