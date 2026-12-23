/* Double Team DS (USA), see tools/bn5_ds.py. File offsets in the
 * NDS header and the archive index. _JP_ names Rockman EXE 5 DS (Japan)
 * where it differs. See docs/rom/bn5-ds.md. */
#ifndef CW_BN5_DS_H
#define CW_BN5_DS_H

#define BN5_DS_SIZE          0x02000000u
#define BN5_DS_SDAT           0xFBEC00u
#define BN5_DS_SOUND_BYTES    0x3AB090u    /* through music bank 2's SWAR */
#define BN5_DS_BANKS          83           /* instrument banks, each with a wave archive */
#define BN5_DS_JP_SDAT        0x11FA600u
#define BN5_DS_JP_SOUND_BYTES 0x34F270u
#define BN5_DS_JP_BANKS       84
#define BN5_DS_SONGS          0x140000u
#define BN5_DS_SEQ_END        0x1C9800u
#define BN5_DS_SAMPLES        0x760000u
#define BN5_DS_SAMPLES_END    0x7E0000u
#define BN5_DS_LAST_MUSIC     41
#define BN5_DS_SFX_FIRST      101
#define BN5_DS_SFX_LAST       418
#define BN5_DS_SFX_COUNT      289
#define BN5_DS_SFX_ARCHIVE    41   /* SDAT files, one SSAR and its effects bank */
#define BN5_DS_SFX_BANK       42
#define BN5_DS_SFX_WAVES      125
#define BN5_DS_VOICE_COUNT    242  /* nonzero-bank SSAR sequences */
#define BN5_DS_JP_VOICE_COUNT 273
#define BN5_DS_STREAM         208  /* SDAT file after the music SWARs */
#define BN5_DS_OTENKO_SPRITE  0x605200u
#define BN5_DS_CARD_PIX       0xB7F400u
#define BN5_DS_VIEW_PICTURE   0x731B64u
#define BN5_DS_CHIPS          0x429E8u
#define BN5_DS_CHIP_SIZE      40
#define BN5_DS_VIEW_CHIP_SIZE 44
#define BN5_DS_UPPER_NAMES    0x540000u
/* Slot-2 battle music selection in A5TE, file offsets in ARM9. */
#define BN5_DS_SLOT_CODES     0xD0014u
#define BN5_DS_SLOT_TEST      0x4EF8u
#define BN5_DS_SLOT_FLAGS     0xCFFFCu
#define BN5_DS_SLOT_SET       0x4E4Cu
#define BN5_DS_SLOT_BATTLE    0x926F6u
#define BN5_DS_MAP_MUSIC      0x10BB94u   /* its map-music lists, a word a chapter (tools/bn5_songs.py --ds) */
/* The sound driver's tables in the code of its second processor, a song's
 * own volume's and the instruments the game loads for each song, 127 bytes a
 * song. The engine works the tables out itself (src/audio/ds_channel.c,
 * docs/rom/ds-sound.md), tools/bn5_ds.py reads them. */
#define BN5_DS_ARM7           0x29AE00u
#define BN5_DS_DRIVER_SINE    0x2AA2CCu
#define BN5_DS_DRIVER_LEVELS  0x2AA2F0u
#define BN5_DS_DRIVER_SHIFTS  0x2AA3F0u
#define BN5_DS_DRIVER_ORDER   0x2AA3F4u
#define BN5_DS_DRIVER_ATTACKS 0x2AA404u
#define BN5_DS_SONG_LEVELS    0x1412B4u
#define BN5_DS_SONG_PROGRAMS  0x141884u
/* The verification tool checks these against the FAT and the prepared view.
 * The two teams' original HP rows are reference material only. */
#define BN5_DS_LIB_MISSIONS   0xF179Cu   /* one opening mission, then two records per board */
#define BN5_DS_LIB_HUD_MASKS  0x111C14u
#define BN5_DS_LIB_HUD_DIGITS 0x15DCE00u
#define BN5_DS_LIB_NAVI_HP    0xF1DB8u
/* The L view's words (libe_cockpit00.bin), a sprite as Team Colonel's at BN5_LIB_LVIEW_SPRITE but longer, so it
 * has a place of its own in the view. Its list 0's third object (BN5_DS_LVIEW_BACK) is the key that goes back. */
#define BN5_DS_VIEW_LVIEW     0x7E6600u
#define BN5_DS_LVIEW_BACK     2
#define BN5_DS_SOUL_FACES     0x4A6300u
#define BN5_DS_SOUL_PALS      0x4A2AC0u
#define BN5_DS_VIEW_PL00      0x1C9800u
#define BN5_DS_VIEW_PSHL58    0x75CE10u
#define BN5_DS_VIEW_PL0D      0x751000u
#define BN5_DS_VIEW_SOL_TIME  0x75CE00u
#define BN5_DS_SOL_TIME       0x41770u
#define BN5_DS_PL00_SIZE      0x6174u
#define BN5_DS_PSHL58_SIZE    0x243Cu
#define BN5_DS_PL0D_SIZE      0x8F2Cu
#define BN5_DS_VIEW_FACES     0x7411FCu
#define BN5_DS_VIEW_PALS      0x742ADCu
#define BN5_DS_VIEW_LISTS     0x03272Cu
/* Five cels of the opening (data/rom/db/op300a laid out by op300b, 410a, 411a, 412a, 413a),
 * their files whole: the tiles, then in a table of its own each one's
 * palette and, BN5_DS_CEL_MAP after it, its map (src/gfx/cel.c) */
#define BN5_DS_CEL_BOARD      0x481600u
#define BN5_DS_CEL_BURSTS_IN  0x4F8400u
#define BN5_DS_CEL_ARM_PAST   0x493400u
#define BN5_DS_CEL_AIMS       0x5C0200u
#define BN5_DS_CEL_FIRES      0x6CCE00u
#define BN5_DS_CEL_SMALL      0x60DA00u
#define BN5_DS_CEL_STEP       0xA60u
#define BN5_DS_CEL_MAP        0x230u
/* Dr. Hikari's field sprite (data/rom/a/man05.bin), Team Colonel's own at list 5's 0x27, and five of its
 * portraits with a mood, which that has none of, one every BN5_DS_MOOD_STEP: face05, 44, 43, 45 and
 * Lan's 34 (src/layer/xpeople.c). Each has the face still, blinking and speaking as whole frames */
#define BN5_DS_HIKARI         0x4A8000u
#define BN5_DS_HIKARI_SIZE    0x5B1Cu
#define BN5_DS_MOODS          0x4ADC00u
#define BN5_DS_MOOD_STEP      0x1A00u
/* The title's picture (data/rom_usa/a/title.bin, .srn and .clt, a Japanese
 * cartridge's data/rom/a/): on its card on the ROMs screen */
#define BN5_DS_TITLE          0x126E00u
#define BN5_DS_TITLE_BYTES    0xBE80u     /* 762 tiles, the USA one's 761 and a tile of padding */
#define BN5_DS_TITLE_PAL      0x132C80u
#define BN5_DS_TITLE_MAP      0x132E80u   /* 32 x 24 */
#define BN5_DS_CODE          0x0Cu
#define BN5_DS_LOGO_SUM      0x15Cu  /* the logo's checksum, 0xCF56 on every DS card */
#define BN5_DS_ARM9          0x20u
#define BN5_DS_ARM9_RAM       0x28u  /* ARM9 load address, used by the chip icons */
#define BN5_DS_ARM9_SIZE     0x2Cu
#define BN5_DS_FNT           0x40u
#define BN5_DS_FAT           0x48u
#define BN5_DS_FAT_SIZE      0x4Cu
#define BN5_DS_ROOT          0xF000u
#define BN5_DS_RECORD_SIZE   8u

#endif
