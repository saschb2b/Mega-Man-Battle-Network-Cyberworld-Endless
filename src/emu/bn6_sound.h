/* BN6 Cybeast Gregar (USA)'s sound engine, part of bn6.h's addresses (it
 * includes this): MP2K, Nintendo's "m4a", as the game runs it and the
 * engine's own player follows it (src/audio/mp2k*.c): its RAM, its tables
 * in the ROM, its routines. Names follow the bn6f disassembly where it
 * names them; docs/rom/sound.md, BN6's sound engine, says how each was found
 * and how to verify it. */
#ifndef CW_BN6_SOUND_H
#define CW_BN6_SOUND_H

/* RAM */
#define BN6_SOUND_INFO        0x030045C0u /* SoundInfo ("Smsh", the BIOS's pointer at 0x03007FF0 reads it): +0x04 the DMA's count, +0x05 the reverb, +0x06 4 channels, +0x07 master volume 15, +0x08 rate index 3, +0x0B the ring's 9 frames, +0x10 176 samples a frame, +0x50 the channels, +0x350 the mix's ring */
#define BN6_SOUND_CHANS       (BN6_SOUND_INFO + 0x50) /* its DirectSound channels, 0x40 bytes each */
#define BN6_SOUND_PCM_FREQ    (BN6_SOUND_INFO + 0x14) /* s32: the mix's rate in Hz, 10512 (above its half the GBA's mix holds only images) */
#define BN6_SOUND_DMA_COUNT   (BN6_SOUND_INFO + 0x04) /* u8: the frames till the ring's DMA starts again, from BN6_SOUND_DMA_PERIOD down to 1 */
#define BN6_SOUND_DMA_PERIOD  (BN6_SOUND_INFO + 0x0B) /* u8: the ring's frames, 9 */
#define BN6_SOUND_PER_FRAME   (BN6_SOUND_INFO + 0x10) /* s32: the mix's samples a frame, 176 */
#define BN6_SOUND_RING        (BN6_SOUND_INFO + 0x350) /* s8 x 1584: the mix's ring, right (DMA A); a frame's part at its frame's index x BN6_SOUND_PER_FRAME */
#define BN6_SOUND_RING_LEFT   (BN6_SOUND_RING + 0x630) /* s8 x 1584: ... left (DMA B) */
#define BN6_SOUND_CGB_CHANS   0x03005600u /* the PSG's four CgbChannels, 0x40 bytes each */
#define BN6_SOUND_MAX_CHANS   (BN6_SOUND_INFO + 0x06) /* u8: its DirectSound channels in use, 4 */
#define BN6_SOUND_REVERB      (BN6_SOUND_INFO + 0x05) /* u8: the reverb, 13 at the start (a song's header may set its own) */
#define BN6_SOUND_C15         (BN6_SOUND_INFO + 0x0A) /* u8: CgbSound's count to its extra envelope step, 14 down to 0 */
#define BN6_CGB_CHAN_COUNT    4    /* the PSG's channels at BN6_SOUND_CGB_CHANS, its squares, wave and noise */
/* a channel (SoundChannel, CgbChannel alike to +0x2C; src/audio/mp2k_state.h) */
#define BN6_CHAN_SIZE         0x40
#define BN6_CHAN_STATUS       0x00 /* u8: 0 silent, else it plays (the envelope's phase in its low bits) */
#define BN6_CHAN_START        0x80 /* ... a note begun since the last frame */
#define BN6_CHAN_TYPE         0x01 /* u8: 0 a sample (8 its fixed pitch), 1-2 the PSG's squares, 3 its wave, 4 its noise */
#define BN6_CHAN_ATTACK       0x04 /* u8: its attack (the PSG's: the envelope steps a volume up takes, 0 none) */
#define BN6_CHAN_KEY          0x08 /* u8: the note's key */
#define BN6_CHAN_ENV          0x09 /* u8: the envelope's volume, 0-255 (the PSG's 0-15) */
#define BN6_CHAN_VELOCITY     0x12 /* u8: the note's velocity, 0-127 (the track's volume apart: Options' Effects off leaves it) */
#define BN6_CHAN_CUR          0x28 /* u32: a sample's next byte's address (signed 8-bit, in the ROM); the PSG's wave loaded */
#define BN6_CHAN_TRACK        0x2C /* u32: its track (MusicPlayerTrack, in a player's BN6_MPLAY_TRACKS) */
#define BN6_SOUND_JUMP_TABLE  0x03005570u /* MPlayJumpTable: the commands 0xB1-0xCE, then the library's own calls (36 words) */

/* a player's row in BN6_MPLAYS (bn6.h), 12 bytes: +0 its MusicPlayerInfo */
#define BN6_MPLAY_ROW         12
#define BN6_MPLAY_TRACKS      0x04 /* its tracks (MusicPlayerTrack, BN6_TRACK_SIZE each) in EWRAM */
/* its MusicPlayerInfo */
#define BN6_MPLAY_SONG        0x00 /* u32: the song it plays, its header's address (a lower priority's start refused leaves it) */
#define BN6_MPLAY_CLOCK       0x0C /* u32: its clock, 0 as a song starts on it */
#define BN6_MPLAY_TEMPO_D     0x1C /* u16: its tempo as the song sets it (150 at a song's start) */
#define BN6_MPLAY_TEMPO_U     0x1E /* u16: its tempo's factor in 256ths (0x100 at a song's start: m4aMPlayTempoControl's) */
#define BN6_MPLAY_TEMPO_I     0x20 /* u16: the two worked out, D x U >> 8, which MPlayMain adds each frame */
#define BN6_MPLAY_FADE_OI     0x24 /* u16: a fade's frames a step (m4aMPlayFadeOut's), 0 none under way */
#define BN6_MPLAY_FADE_OC     0x26 /* u16: ... those left to its next step */
#define BN6_MPLAY_FADE_OV     0x28 /* u16: ... its level now, 0x100 to 0 by 0x10 a step, bit 0 a fade that pauses the song at its end, bit 1 one that comes in */
#define BN6_MPLAY_TRACK_LIST  0x2C /* u32: its tracks' address, the status's low bits those that play */
/* a song's entry in the song table (RomLayout.song_table), 8 bytes */
#define BN6_SONG_ROW          8
#define BN6_SONGS_EMPTY_SLOT  0x26 /* the first of BN6's own empty slots (bn6_families.h BN6_SONGS_EMPTY_FIRST): the shared header of no tracks, player 0 */
#define BN6_SONG_COUNT        0x1DA /* its entries (474): the shared empty header (0x0815AE18) and the sounds' data follow it */
/* Two of BN6's songs a run gives a place of its own (docs/multirom/bn6-gaps.md, Music) */
#define BN6_SONG_SORROW       0x0D        /* bn6f's SONG_SAD: BN6's sad scenes (its opening in ACDC Town): a lost run's summary on the title */
#define BN6_SONG_SHOWDOWN     0x22        /* bn6f's SONG_CROSSOVER_BATTLE: the music byte of BN6's story record 0, no other battle's: Chaud's netbattle */
/* ... and the cafe's small games (src/director/cafe_music.c; where each plays: docs/game/pet.md, The Jukebox) */
#define BN6_SONG_SKY_TOWN     0x07        /* group 0x05's first map */
#define BN6_SONG_ROBOT_CONTROL 0x10       /* group 0x80, Robot Control Comp */
#define BN6_SONG_EXPO         0x25        /* bn6f's SONG_EXPO: the Expo's opening day */
#define BN6_SONG_GOOD_TIMES   0x0E        /* the light scenes' song (the Jukebox's name for it) */
#define BN6_SONG_PAVILION     0x18        /* the Expo's pavilions */
#define BN6_SONG_FANFARE      0x1F        /* a battle's win, by its options, else Victory 0x19 */
/* the five words that name the table, one a routine of the sound engine's that takes a song's number (m4aSongNumStart,
 * StartOrChange, StartOrContinue, Stop and Continue, in the library's order: each ldr r1,=table; lsls r0,#16; lsrs r0,#13;
 * adds r0,r1, no bound on the number): song_table.h points them at the grown copy */
#define BN6_SONG_TABLE_REF_START 0x0815049Cu
#define BN6_SONG_TABLE_REF_CHANGE 0x081504D0u
#define BN6_SONG_TABLE_REF_CONTINUE 0x0815051Cu
#define BN6_SONG_TABLE_REF_STOP 0x08150570u
#define BN6_SONG_TABLE_REF_RESUME 0x081505A4u
#define BN6_SONG_HEADER       0x00 /* u32: its header's address */
#define BN6_SONG_PLAYER       0x04 /* u16: the player it plays on */
#define BN6_MPLAY_TRACK_COUNT 0x08 /* u8: how many */
/* a track (MusicPlayerTrack) */
#define BN6_TRACK_SIZE        0x50
#define BN6_TRACK_FLAGS       0x00 /* u8: 0x80 it plays; 0x03 its volume changed (BN6_TRACK_VOL_SET, and its notes told), 0x0C its pitch */
#define BN6_TRACK_VOL_SET     0x01 /* ... its volume to be worked out again (TrkVolPitSet), from +0x12 and +0x13 by its pan */
#define BN6_TRACK_VOL_CHANGED 0x03 /* ... and its notes given it after (ChnVolSetAsm) */
#define BN6_TRACK_EXISTS      0x80 /* ... it plays: its player's frame runs it */
#define BN6_TRACK_KEY_X       0x0B /* s8: its player's pitch (keyShiftX), semitones up (m4aMPlayPitchControl, 0x08151564) */
#define BN6_TRACK_PITCH_X     0x0D /* u8: ... and 256ths of one (pitX) */
#define BN6_TRACK_VOL_RIGHT   0x10 /* u8: its volume worked out, right and left, which its notes take (ChnVolSetAsm) */
#define BN6_TRACK_VOL_LEFT    0x11 /* u8: ... and left */
#define BN6_TRACK_VOL         0x12 /* u8: its own volume (vol), times BN6_TRACK_VOL_X shifted right 5 in TrkVolPitSet */
#define BN6_TRACK_VOL_X       0x13 /* u8: its player's (volX), 0x40 all of it: a fade's, or m4aMPlayVolumeControl's (0x081514FC) */
#define BN6_TRACK_PAN         0x14 /* s8: its pan (pan), twice it with BN6_TRACK_PAN_X added */
#define BN6_TRACK_PAN_X       0x15 /* s8: its player's (panX) */
#define BN6_TRACK_MOD_M       0x16 /* s8: its LFO's value now (modM): the volume's (x (modM + 128) >> 7) where BN6_TRACK_MOD_T is 1, the pan's where 2 */
#define BN6_TRACK_MOD_T       0x18 /* u8: what its LFO moves (modT): 0 the pitch, 1 the volume, 2 the pan */

/* the library's tables in the ROM */
#define BN6_M4A_JUMP_TEMPLATE 0x081C1F68u /* gMPlayJumpTableTemplate, copied to BN6_SOUND_JUMP_TABLE (MEMACC and XCMD put in at the start) */
#define BN6_M4A_SCALE_TABLE   0x081C1FF8u /* gScaleTable: a key's exponent and mantissa, 179 bytes */
#define BN6_M4A_FREQ_TABLE    0x081C20ACu /* gFreqTable: 12 words */
#define BN6_M4A_CGB_SCALE_TABLE 0x081C20F4u /* gCgbScaleTable: the PSG's keys, 132 bytes */
#define BN6_M4A_CGB_FREQ_TABLE 0x081C2178u /* gCgbFreqTable: 12 halfwords */
#define BN6_M4A_NOISE_TABLE   0x081C2190u /* gNoiseTable: the noise channel's NR43 by key, 60 bytes */
#define BN6_M4A_CGB3_VOL_TABLE 0x081C21CCu /* the wave channel's NR32 by envelope volume, 16 bytes */
#define BN6_M4A_CLOCK_TABLE   0x081C21DCu /* gClockTable: a wait's or a note's ticks, 49 bytes */
#define BN6_M4A_XCMD_TABLE    0x081C2210u /* XCMD's twelve sub-commands */

/* its routines */
#define BN6_PLAY_MUSIC        0x080005D4u /* PlayMusic: r0 the song, started unless BN6_SONG_PLAYING names it already (0x63 stops the music) */
#define BN6_M4A_SOUND_MAIN    0x0814F754u /* SoundMain: the players, CgbSound, then the mixer copied to IWRAM 0x03005700 (SoundMainRAM, 0x0814F7D8) */
#define BN6_M4A_MPLAY_MAIN    0x0814FDB0u /* MPlayMain: a music player's frame */
#define BN6_M4A_PLY_NOTE      0x081500A8u /* ply_note: a note given a channel by priority */
#define BN6_M4A_SONG_START    0x08150474u /* m4aSongNumStart: the song table's entry on its player (MPlayStart 0x08150C54) */
#define BN6_M4A_ALL_STOP      0x081505A8u /* m4aMPlayAllStop: every player stopped, its notes cut (MPlayStop 0x08150D38). All of BN6's stops of an effect come to it: PlayMusic's 0x63, and 0x08000784, a scene's end */
#define BN6_M4A_CGB_SOUND     0x08151058u /* CgbSound: the PSG's envelopes and registers */
#define BN6_M4A_TRK_VOL_PIT_SET 0x08150E40u /* TrkVolPitSet: r0 the player, r1 its track; the track's volume worked out where its flags ask (BN6_TRACK_VOL_SET), then its pitch */
#define BN6_M4A_SOUND_MODE    0x0800059Cu /* the word m4aSoundMode is given at the start: 0x0093040D (4 channels, rate 3) */

#endif
