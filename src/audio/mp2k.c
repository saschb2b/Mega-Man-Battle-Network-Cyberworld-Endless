/* MP2K, BN6's sound engine (mp2k.h): its start, its songs, its frame. */
#include "mp2k.h"

#include <string.h>

#include "bn6.h"
#include "gba_sound.h"
#include "mp2k_state.h"
#include "mp2k_tune.h"
#include "rom.h"
#include "sound_heard.h"

Mp2k M;

/* SoundInfo as BN6's start leaves it: SoundInit's master volume 15 and the
 * ring of 1584 samples, then m4aSoundMode with BN6's word (BN6_M4A_SOUND_MODE,
 * 0x0093040D): any reverb bits its reverb (13), 4 DirectSound channels, rate
 * 3, which is 176 samples a frame (romlab: docs/rom/sound.md, The sound's mix) */
#define BN6_PER_FRAME 176
#define BN6_MASTER_VOLUME 15

/* the game's ROM copy, as its core holds it (mp2k_game_rom) */
static uint8_t (*game_byte)(uint32_t addr);

void mp2k_game_rom(uint8_t (*read8)(uint32_t addr)) { game_byte = read8; }

/* the ROM of index `rom` (mp2k_state.h), NULL where it is not there */
static const uint8_t *rom_data(int rom) {
	if (rom <= 0) return R.data;
	return rom - 1 < XROM_COUNT && XR[rom - 1].layout ? XR[rom - 1].data : NULL;
}

void mp2k_read(int rom) {
	M.game = rom == MP2K_ROM_GAME && game_byte;
	M.data = M.game ? NULL : rom_data(rom);
}

uint8_t mp2k_u8(uint32_t addr) {
	if (M.game) return game_byte(addr);
	return rom_is_ptr(addr) && M.data ? M.data[addr - 0x08000000] : 0;
}

uint32_t mp2k_u32(uint32_t addr) {
	return (uint32_t)mp2k_u8(addr) | (uint32_t)mp2k_u8(addr + 1) << 8 | (uint32_t)mp2k_u8(addr + 2) << 16 |
		(uint32_t)mp2k_u8(addr + 3) << 24;
}

uint8_t mp2k_lib_u8(uint32_t addr) {
	return rom_is_ptr(addr) && R.data ? R.data[addr - 0x08000000] : 0;
}

uint32_t mp2k_lib_u32(uint32_t addr) {
	return (uint32_t)mp2k_lib_u8(addr) | (uint32_t)mp2k_lib_u8(addr + 1) << 8 | (uint32_t)mp2k_lib_u8(addr + 2) << 16 |
		(uint32_t)mp2k_lib_u8(addr + 3) << 24;
}

/* where BN6 would keep the PET's tracks: nowhere, past all of its own, so
 * no address of the game's is one of them (mp2k_track_at) */
#define PET_TRACKS_AT 0xF0000000u

/* the players as m4aSoundInit opens them, in BN6_MPLAYS's order (each
 * opened becomes the chain's head, so the first runs first), then the PET's */
static void players_open(void) {
	int first = 0;
	for (int p = 0; p < MP2K_PLAYERS; ++p) {
		uint32_t row = BN6_MPLAYS + (uint32_t)p * 12;
		bool pet = p == MP2K_PET;
		Mp2kPlayer *pl = &M.players[p];
		memset(pl, 0, sizeof *pl);
		pl->tracks = pet ? MP2K_PET_TRACKS : mp2k_lib_u8(row + 8);
		pl->check_priority = pet ? 0 : mp2k_lib_u8(row + 10);
		pl->status = (uint32_t)PLAYER_PAUSE;
		pl->first = first;
		for (int i = 0; i < pl->tracks && first + i < MP2K_TRACKS; ++i) {
			memset(&M.tracks[first + i], 0, sizeof M.tracks[0]);
			M.tracks[first + i].chan = MP2K_NONE;
			M.tracks[first + i].addr = (pet ? PET_TRACKS_AT : mp2k_lib_u32(row + 4)) + (uint32_t)i * 0x50;
		}
		first += pl->tracks;
	}
}

bool mp2k_init(void) {
	if (!R.data || !R.layout) return false;
	memset(&M, 0, sizeof M);
	M.data = R.data;
	M.song_table = 0x08000000 + R.layout->song_table;
	M.clock_table = BN6_M4A_CLOCK_TABLE;
	M.scale_table = BN6_M4A_SCALE_TABLE;
	M.freq_table = BN6_M4A_FREQ_TABLE;
	M.cgb_scale_table = BN6_M4A_CGB_SCALE_TABLE;
	M.cgb_freq_table = BN6_M4A_CGB_FREQ_TABLE;
	M.noise_table = BN6_M4A_NOISE_TABLE;
	M.cgb3_vol_table = BN6_M4A_CGB3_VOL_TABLE;
	uint32_t mode = mp2k_lib_u32(BN6_M4A_SOUND_MODE);
	M.reverb = mode & 0xFF ? mode & 0x7F : 0;
	M.max_chans = (uint8_t)(mode >> 8 & 0xF);
	if (M.max_chans > MP2K_DS_MAX) M.max_chans = MP2K_DS_MAX;
	M.master_volume = mode >> 12 & 0xF ? mode >> 12 & 0xF : BN6_MASTER_VOLUME;
	M.per_frame = BN6_PER_FRAME;
	M.dma_period = MP2K_RING / BN6_PER_FRAME;
	M.dma_counter = M.dma_period;
	M.div_freq = (16777216u / 10512u + 1) >> 1;
	for (int i = 0; i < MP2K_CHANS; ++i) M.chans[i].track = M.chans[i].prev = M.chans[i].next = MP2K_NONE;
	/* (MPlayExtender: the PSG's channels' types and their NR51 bits) */
	static const uint8_t masks[MP2K_CGB] = { 0x11, 0x22, 0x44, 0x88 };
	for (int i = 0; i < MP2K_CGB; ++i) {
		CGB_CHAN(i)->type = (uint8_t)(i + 1);
		CGB_CHAN(i)->pan_mask = masks[i];
	}
	players_open();
	gba_sound_reset();
	M.ready = true;
	return true;
}

/* ---- songs ---- */

/* song `song` of ROM `rom`: the player its table names (BN5's 32 players
 * are BN6's, docs/rom/) and its header, the ROM left being read */
static Mp2kPlayer *player_of(int rom, int song, uint32_t *header) {
	if (!M.ready || rom == MP2K_ROM_GAME || song < 0 || song >= MP2K_SONGS || !rom_data(rom)) return NULL;
	mp2k_read(rom);
	uint32_t row = (rom ? 0x08000000 + XR[rom - 1].layout->song_table : M.song_table) + (uint32_t)song * 8;
	unsigned p = mp2k_u8(row + 4);
	if (header) *header = mp2k_u32(row);
	return p < MP2K_PET && rom_is_ptr(mp2k_u32(row)) ? &M.players[p] : NULL;
}

uint32_t mp2k_header_of(int rom, int song) {
	uint32_t header = 0;
	return player_of(rom, song, &header) ? header : 0;
}

/* (m4aSoundMode with the song's reverb, where it sets one) */
void mp2k_player_reverb(const Mp2kPlayer *pl) {
	uint8_t reverb = mp2k_u8(pl->song + 3);
	if (reverb & 0x80) M.reverb = reverb & 0x7F;
}

/* MPlayStart: an effects' player keeps a song of higher priority playing */
void mp2k_player_start(Mp2kPlayer *pl, int rom, uint32_t header) {
	Mp2kTrack *first = &M.tracks[pl->first];
	bool idle = (!pl->song || !(first->flags & TRK_START)) && (!(pl->status & 0xFFFF) || (pl->status & (uint32_t)PLAYER_PAUSE));
	if (pl->check_priority && !idle && pl->priority > mp2k_u8(header + 2)) return;
	pl->status = 0;
	pl->song = header;
	pl->rom = (uint8_t)rom;
	pl->loops = 0;
	pl->tone = mp2k_u32(header + 4);
	pl->priority = mp2k_u8(header + 2);
	pl->clock = 0;
	pl->tempo_d = pl->tempo_i = 150;
	pl->tempo_u = 0x100;
	pl->tempo_c = 0;
	pl->fade_oi = 0;
	memset(pl->cut, 0, sizeof pl->cut);
	int count = mp2k_u8(header);
	for (int i = 0; i < pl->tracks; ++i) {
		Mp2kTrack *t = &M.tracks[pl->first + i];
		mp2k_track_stop(t);
		t->flags = i < count ? TRK_EXIST | TRK_START : 0;
		t->chan = MP2K_NONE;
		if (i < count) t->cmd = mp2k_u32(header + 8 + 4 * (uint32_t)i);
	}
	mp2k_player_reverb(pl);
}

void mp2k_song_start_in(int rom, int song) {
	uint32_t header = 0;
	Mp2kPlayer *pl = player_of(rom, song, &header);
	if (pl) mp2k_player_start(pl, rom, header);
	mp2k_read(0);
}

void mp2k_song_start(int song) { mp2k_song_start_in(0, song); }

/* (one under way goes on down from its level: the library's own would
 * start over, loud again) */
void mp2k_player_fade(Mp2kPlayer *pl, int speed) {
	pl->fade_ov = (uint16_t)(pl->fade_oi ? pl->fade_ov & ~3 : 64 << 2);
	pl->fade_oc = pl->fade_oi = (uint16_t)speed;
}

void mp2k_song_fade_in(int rom, int song, int speed) {
	Mp2kPlayer *pl = player_of(rom, song, NULL);
	mp2k_read(0);
	if (pl) mp2k_player_fade(pl, speed);
}

void mp2k_song_fade(int song, int speed) { mp2k_song_fade_in(0, song, speed); }

/* m4aMPlayStop: the player paused, its tracks' channels off */
void mp2k_player_stop(Mp2kPlayer *pl) {
	pl->status |= (uint32_t)PLAYER_PAUSE;
	for (int i = 0; i < pl->tracks; ++i) mp2k_track_stop(&M.tracks[pl->first + i]);
}

void mp2k_song_stop_in(int rom, int song) {
	Mp2kPlayer *pl = player_of(rom, song, NULL);
	mp2k_read(0);
	if (pl) mp2k_player_stop(pl);
}

void mp2k_music_stop(void) {
	if (M.ready) mp2k_player_stop(&M.players[MP2K_MUSIC]);
}

/* (a song begun and not yet ticked is on too: MPlayStart leaves its status
 * 0 till MPlayMain's first tick, which over the held game runs only while
 * the engine is busy) */
bool mp2k_player_on(const Mp2kPlayer *pl) {
	if (!pl->song || (pl->status & (uint32_t)PLAYER_PAUSE)) return false;
	return (pl->status & 0xFFFF) || (pl->tracks && (M.tracks[pl->first].flags & TRK_START));
}

bool mp2k_song_playing(int song) {
	const Mp2kPlayer *pl = player_of(0, song, NULL);
	mp2k_read(0);
	return pl && mp2k_player_on(pl);
}

/* the player that plays song `song` of ROM `rom`, where that song is its song */
static const Mp2kPlayer *player_playing(int rom, int song) {
	uint32_t header = 0;
	const Mp2kPlayer *pl = player_of(rom, song, &header);
	mp2k_read(0);
	return pl && pl->song == header && pl->rom == rom && mp2k_player_on(pl) ? pl : NULL;
}

int mp2k_song_loops(int rom, int song) {
	const Mp2kPlayer *pl = player_playing(rom, song);
	return pl ? pl->loops : -1;
}

int mp2k_player_levels(const Mp2kPlayer *pl, uint8_t *out, int max) {
	int n = pl->tracks < max ? pl->tracks : max;
	for (int i = 0; i < n; ++i) {
		const Mp2kTrack *t = &M.tracks[pl->first + i];
		int level = 0;
		/* (its channels' loudness: the envelope by the louder side's volume) */
		for (int c = t->chan, guard = 0; c != MP2K_NONE && guard < MP2K_CHANS; c = M.chans[c].next, ++guard) {
			const Mp2kChan *ch = &M.chans[c];
			if (!(ch->status & CHN_ON)) continue;
			int side = ch->right > ch->left ? ch->right : ch->left;
			int env = c >= MP2K_DS_MAX ? ch->env * 17 : ch->env;
			int v = env * side / 255;
			if (v > level) level = v;
		}
		out[i] = (uint8_t)(level > 255 ? 255 : level);
	}
	return n;
}

int mp2k_song_levels(int rom, int song, uint8_t *out, int max) {
	const Mp2kPlayer *pl = player_playing(rom, song);
	return pl ? mp2k_player_levels(pl, out, max) : 0;
}

/* ---- a song taken apart ---- */

/* ... the same, to change something of it */
static Mp2kPlayer *player_at(int rom, int song) {
	const Mp2kPlayer *pl = player_playing(rom, song);
	return pl ? &M.players[pl - M.players] : NULL;
}

void mp2k_song_part(int rom, int song, int track, int level) {
	Mp2kPlayer *pl = player_at(rom, song);
	if (!pl || track < 0 || track >= pl->tracks || track >= MP2K_PART_TRACKS || pl->cut[track] == SOUND_SHARE_ALL - level) return;
	pl->cut[track] = (uint16_t)(SOUND_SHARE_ALL - level);
	M.tracks[pl->first + track].flags |= TRK_VOLCHG;
}

void mp2k_song_pace(int rom, int song, int factor) {
	Mp2kPlayer *pl = player_at(rom, song);
	if (!pl || pl->tempo_u == factor) return;
	pl->tempo_u = (uint16_t)factor;
	pl->tempo_i = (uint16_t)((pl->tempo_d * (uint32_t)factor) >> 8);
}

void mp2k_song_from(int rom, int song, int tick) {
	Mp2kPlayer *pl = player_at(rom, song);
	if (!pl) return;
	mp2k_read(rom);
	mp2k_player_skip((int)(pl - M.players), tick + 1 - (int)pl->clock);
	mp2k_read(0);
}

int mp2k_song_place(int rom, int song) {
	const Mp2kPlayer *pl = player_playing(rom, song);
	return pl ? ((int)pl->clock - 1) * TUNE_TICK + pl->tempo_c : MP2K_NO_PLACE;
}

bool mp2k_busy(void) {
	for (int p = 0; p < MP2K_PLAYERS; ++p)
		if (mp2k_player_on(&M.players[p])) return true;
	for (int i = 0; i < MP2K_CHANS; ++i)
		if (M.chans[i].status & CHN_ON) return true;
	return false;
}

/* ---- a frame ---- */

/* m4aSoundVSync: the ring's DMA counted down, from the top again at 0 */
static void vsync(void) {
	if (--M.dma_counter == 0) M.dma_counter = M.dma_period;
}

/* (SoundMain: the slice a frame mixes at the DMA's count) */
static int slice_at(int count) { return count > 1 ? M.dma_period - (count - 1) : 0; }

void mp2k_frame(void) {
	if (!M.ready) return;
	vsync();
	M.slice = slice_at(M.dma_counter);   /* (the ring's next) */
	mp2k_players_frame();
	mp2k_cgb_frame();
	mp2k_mix_frame();
	mp2k_read(0);
}

const int8_t *mp2k_mix_right(void) { return &M.ring[0][M.slice * M.per_frame]; }
const int8_t *mp2k_mix_left(void) { return &M.ring[1][M.slice * M.per_frame]; }
int mp2k_per_frame(void) { return M.per_frame; }

/* the ring's place of the slice mixed `back` frames before the one at `slice` */
static size_t slice_before(int slice, int back) { return (size_t)((slice - back + M.dma_period) % M.dma_period * M.per_frame); }

const int8_t *mp2k_mix_before(int side, int back) { return &M.ring[side][slice_before(M.slice, back)]; }

bool mp2k_ring_in(const int8_t ring[2][MP2K_RING], int count) {
	if (!M.ready || count < 1 || count > M.dma_period) return false;
	for (int side = 0; side < 2; ++side) memcpy(M.ring[side], ring[side], MP2K_RING);
	M.dma_counter = (uint8_t)count;
	M.slice = slice_at(count);
	return true;
}

void mp2k_ring_out(int8_t ring[2][MP2K_RING], int count) {
	for (int side = 0; side < 2; ++side)
		for (int back = 0; back < M.dma_period; ++back)
			memcpy(ring[side] + slice_before(slice_at(count), back), M.ring[side] + slice_before(M.slice, back), (size_t)M.per_frame);
}

/* (a change of its share: its tracks that play work their volume out again) */
void mp2k_player_louder(Mp2kPlayer *pl) {
	for (int i = 0; i < pl->tracks; ++i) {
		Mp2kTrack *t = &M.tracks[pl->first + i];
		if (t->flags & TRK_EXIST) t->flags |= TRK_VOLCHG;
	}
}

void mp2k_shares_set(int music, int effects) {
	int cut[2] = { SOUND_SHARE_ALL - music, SOUND_SHARE_ALL - effects };
	bool changed[2] = { cut[0] != M.cut[0], cut[1] != M.cut[1] };
	M.cut[0] = cut[0];
	M.cut[1] = cut[1];
	for (int p = 0; p < MP2K_PLAYERS; ++p)
		if (changed[p >= MP2K_MUSIC ? 0 : 1]) mp2k_player_louder(&M.players[p]);
}
