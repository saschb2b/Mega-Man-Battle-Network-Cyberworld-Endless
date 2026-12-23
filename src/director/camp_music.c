/* A base camp scene's music (camp_stage.h). BN6's songs, and one of BN5's:
 * its scripts play it where help comes and where MegaMan's voice is heard
 * again (docs/game/pet.md, the Jukebox's Hope), and here it is what Dr.
 * Hikari knows of the two of them. */
#include "camp_stage.h"

#include "bn5_music.h"
#include "bn6.h"
#include "bn6_sound.h"
#include "emu.h"
#include "gamecall.h"
#include "rom.h"
#include "xsong.h"

static int hope(void) { return xsong_install_sound(XROM_BN5_DS_US, BN5_SONG_HOPE, CAMP_HUSH); }

void camp_song_ready(void) { hope(); }

void camp_song(int song) {
	/* (the room's own is named as playing while it is kept quiet: camp.c, to_home) */
	emu_write8(BN6_SONG_PLAYING, 0xFF);
	game_call_then_update(BN6_PLAY_MUSIC, (uint32_t)(song == CAMP_HOPE ? hope() : song), 0);
}

/* As the library's own m4aMPlayFadeOut begins one: its level down a
 * sixteenth each `each` frames, and the song stopped at its end */
void camp_song_fade(int frames) {
	enum { STEPS = 16, LEVEL = 0x100 };
	uint16_t each = (uint16_t)(frames > STEPS ? frames / STEPS : 1), level = LEVEL;
	emu_write(BN6_MUSIC_PLAYER + BN6_MPLAY_FADE_OC, &each, sizeof each);
	emu_write(BN6_MUSIC_PLAYER + BN6_MPLAY_FADE_OV, &level, sizeof level);
	emu_write(BN6_MUSIC_PLAYER + BN6_MPLAY_FADE_OI, &each, sizeof each);
}
