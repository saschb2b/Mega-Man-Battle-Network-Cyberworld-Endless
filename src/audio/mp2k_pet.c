/* The PET's own music player on the engine's MP2K (mp2k.h, mp2k_pet_start):
 * past BN6's 32, its tracks after theirs, so the PET's song keeps its place
 * while BN6's music player plays another (the game's music carried under a
 * screen or fast forward: mp2k_carry.h; a small game's). */
#include "mp2k.h"

#include "mp2k_state.h"
#include "sound_heard.h"

static Mp2kPlayer *pet(void) { return &M.players[MP2K_PET]; }

void mp2k_pet_start(int rom, int song) {
	uint32_t header = mp2k_header_of(rom, song);
	if (header) mp2k_player_start(pet(), rom, header);
	mp2k_read(0);
}

void mp2k_pet_fade(int speed) {
	if (M.ready) mp2k_player_fade(pet(), speed);
}

void mp2k_pet_hold(bool held) {
	Mp2kPlayer *pl = pet();
	if (!M.ready || !pl->song) return;
	if (held) {
		mp2k_player_stop(pl);
		return;
	}
	/* (m4aMPlayContinue; the song's reverb again, which another may have changed since) */
	pl->status &= 0xFFFF;
	mp2k_read(pl->rom);
	mp2k_player_reverb(pl);
	mp2k_read(0);
}

void mp2k_pet_follow(int level, int tempo) {
	Mp2kPlayer *pl = pet();
	if (!M.ready) return;
	if (tempo != pl->tempo_u) {
		pl->tempo_u = (uint16_t)tempo;
		pl->tempo_i = (uint16_t)((pl->tempo_d * (uint32_t)tempo) >> 8);
	}
	if (level == SOUND_SHARE_ALL - M.pet_cut) return;
	M.pet_cut = SOUND_SHARE_ALL - level;
	mp2k_player_louder(pl);
}

int mp2k_pet_state(uint8_t *levels, int max, int *tracks) {
	const Mp2kPlayer *pl = pet();
	bool on = M.ready && mp2k_player_on(pl);
	*tracks = on ? mp2k_player_levels(pl, levels, max) : 0;
	return on ? pl->loops : -1;
}
