---
type: ROM Map
title: "Double Team DS and the BN5 slot"
description: "How the US Double Team DS cartridge supplies the BN5 slot, which bytes match Team Colonel and how to verify the differences."
tags: [rom, bn5, multirom]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-24T05:05:00Z }
sources:
  - id: ds
    resource: "Mega Man Battle Network 5 Double Team DS (USA), A5TE, SHA-1 251ac54ed93e680a64b2fc51f2b806d6b768acfc"
    title: "The player's DS cartridge"
  - id: colonel
    resource: "Mega Man Battle Network 5 Team Colonel (USA), BRKE, SHA-1 5f472f78d8de2df01d5039e045c043cb40969a39"
    title: "The player's GBA cartridge"
---

# Double Team DS and the BN5 slot

**Double Team DS (USA)** or its Japanese edition, [Twin Leaders](#twin-leaders-japan),
fills the [BN5 slot](../multirom/status.md). The launcher identifies the 32 MiB
`A5TE` image by SHA-1 `251ac54ed93e680a64b2fc51f2b806d6b768acfc`.
One cartridge supplies both teams. The GBA Team Colonel image is a
development reference for the battle comparisons and the addresses
used in the rest of the BN5 map.

## Repeating the comparison

Run `python3 tools/bn5_ds.py DOUBLE.nds COLONEL.gba` with both original
files and a C compiler. Only this comparison needs both. The tool builds
the real loader, refuses a false header with a bad digest, rejects both GBA codes
and a duplicate and compares the prepared records, map resources, art and battle
ranges with the GBA reference. What the [Liberation boards](#liberation-pieces-and-sprites)
read is held whole. Nothing from either game is written out.

## Direct matches

| Data | Result for these two cartridges | How to check |
| --- | --- | --- |
| Identity | 32 MiB, `A5TE` at file offset `0x0C`. The 8 MiB Team Colonel image has no contiguous match. | Search all 32 MiB for the verified GBA file. The four letters `BRKE` elsewhere in the image are insufficient evidence of an embedded cartridge. |
| DS files | 4,053 named files and 4,478 allocation entries. | Read the little-endian header fields in `src/emu/bn5_ds.h`. The filename table pointer at `0x40` gives `0x2C1E00`. Walk the eight-byte directory records from id `0xF000`. The allocation table's offset and size at `0x48` and `0x4C` give `0x2D0200` and `0x8BF0`. Each file id selects an eight-byte start and exclusive end pair. |
| Net maps | All 60 component reads match across 15 maps, counting shared resources once per use. | Follow group `0x90` of [Team Colonel's map and coordinate tables](bn5-world.md). Compare each complete DS file under `data/rom/a/st` with the GBA bytes at the corresponding pointer. DS stage numbers 90 through 94 have 2, 2, 3, 3 and 5 maps respectively. The tool pairs their tile sets, palettes, tile maps and coordinates with GBA slots 0 through 14. |
| Liberation boards | All nine maps, origins and 1,862 panel records match, including the end markers. | Start at ARM9 file offset `0xF179C`. The first mission has one record, each later one has two. Step by `0x5C`. Compare bytes 0–1 and 6–7 with the corresponding GBA mission. Follow the pointer at +16 relative to the ARM9 load address, adding the ARM9 file offset. Compare four bytes per panel up to the first `0xFF` kind. Repeat through the prepared view's GBA pointers. |
| Liberation Order Points, `BN5_DS_LIB_HUD_DIGITS` and `BN5_DS_LIB_HUD_MASKS` | Searching A5TE for Team Colonel's ten 32-byte digits at `0x7E4704` and the first 68 bytes of the bar table at `0x53240` gives one match each, at `0x15DCE00` and `0x111C14` respectively. | Run `tools/bn5_ds.py`. For each count from zero to eight, compare the prepared digit at `0x7E4704 + 32 × count` and the four-byte mask at `0x53240 + 8 × count` with Team Colonel. The previous spans missed both reads at one point. |
| Chip art | 244 of 244 icon ranges match in ARM9. 154 of 155 picture ranges and 293 of 294 palette ranges match in the DS card banks. The remaining palette occurs elsewhere. No exact match anywhere for the picture shared by GBA ids 315–317. | Follow all 424 GBA chip records, once per distinct source pointer per field. Compare icons against ARM9 (offset `0x4000`, size `0x160D78`, header fields `0x20` and `0x2C`), pictures and palettes against `data/rom/c/card_pix.bin` and `card_clt.bin`, then search the full image for misses. These matches say nothing about the DS ids or chip effects. |
| Battle routines | Only 5 of 460 distinct Team Colonel ranges match raw bytes anywhere in the DS image. The matches are 18, 30, 484, 22 and 4 bytes long. | Check the GBA CRCs from `xvirus_bn5.c`, `xnavi_bn5.c`, `xchips_bn5.c` and `soulcode_bn5.c`, excluding the BN6 HeatMan control. Search once per distinct range. Overlapping ranges count separately. A short match can be incidental. |
| Map music, `BN5_DS_MAP_MUSIC` | The same 28 chapter lists as Team Colonel's, naming the same song for every map: 3,283 map entries over all chapters, no difference. | Run `python3 tools/bn5_songs.py --ds DOUBLE.nds`. The table is at ARM9 file offset `0x10BB94`, found by the bytes of ACDC Town's row (`03 04 04 04 04 04 04 05`) and the pointers back to it. A word a chapter up to 0x63 leads to eight-byte entries, the map group then a pointer to a song byte per map, up to a group of `0xFF`. The tool also prints the SDAT's own name for each sequence (the SYMB block at +16), which agree with [the Jukebox's names](../game/pet.md#the-jukebox). |
| Music | The file `data/rom/ds/sound_data.sdat` has the SDAT signature and is 4,725,728 bytes long. | Read its allocation entry and signature. A run plays its songs and effects on [the DS's own sound driver](ds-sound.md). The [music installer](../multirom/music.md) also makes MP2K copies, which the game keeps the songs' time with. Their checks are below. |

## Preparing the BN5 input

`src/core/rom.c` checks the size, code and complete SHA-1 before the
decoder runs. Both loose and zipped DS files stream through 32 KiB
windows. During hashing, `rom_ds_feed` copies the selected spans and
stages only the cards and sound data, under 4 MiB beyond the 8 MiB view.
A deflated member uses a rolling history for back references.
The view is sparse and lives
in memory. Only the original file is kept by the launcher. The game checks
the whole prepared view against SHA-1
`36c33b5f6f9c956467397266dce905782279f4c6` before exposing it. The
differential's GBA guest cannot boot this view.

**Checked whole once.** A start that found the file good keeps two sums of
it beside the other ROMs' hashes (`rom_hashes.txt`): of the 32 KiB chunks
the view takes something from, two fifths of the file, and of the view made
of them. A later start, the file as long and as old as it was, reads those
chunks alone and holds both sums against the kept ones. Where one differs,
another file or a build that makes the view another way, the whole file is
hashed as on the first day. A PSP's second start spent 5 of its 6 seconds
on that hash.

**Both teams' cards.** A match somewhere in the file does not establish
which chip owns a picture. The GBA reference points BigHook and OmegaRkt
at the same picture. Following the DS records separates them. Record 308
points to `0xBB0780` and 305 to `0xBAFD00`. HolyDrem (307) takes
`0xBB0240`. The [folder check](chips.md) exercises the installed cards.

The nine extra spans fill `0x75B000` through `0x75CDFF` in the existing
view. They supply six icons and six palettes (301–303, 307–308, 314) and
five pictures (the same IDs except 301). The PSP page allocator reserves
these spans with the other DS data. This gap is too small for a 32 KiB
gpSP page. A host test compiled with `__PSP__` wrote to every returned
page and counted 75 pages both before and after the change, with no
overlap. No extra ROM buffer is needed.

**Liberation floors.** The first three boards previously had partial
panel lists. The six remaining boards had no list in the prepared view.
Without the list the floor learner inferred a different outline from the
map walls. The complete lists use one more 32 KiB page of the view.
That left 74 spare pages, and 73 with the three Crosses. The [cels,
rooms and people of the story](#people) took eight more: the same host
check finds [65 spare pages](../engine/emulation/psp-and-ds.md).

The addresses below are file offsets unless marked as positions in the
view. `src/emu/bn5_ds.h` names the boundaries. The three numerical tables
beside `rom_ds.c` are the fine-grained map. They are part of the source.
To extend them, identify the new consumer's reads in the GBA reference,
look for its resource in the filename and allocation tables or its Thumb
routine in ARM9 and overlays, then check the resulting bytes against the
same consumer's original address range and CRC before updating the view
digest. A new ROM revision needs its own checks.

| Input or view | Location and interpretation | Verification |
| --- | --- | --- |
| `rom_ds_spans.inc` | `ds_span` rows are DS file offset, view offset, byte count, ordered by source. Matches came from complete resource reads and runs of matching instructions between relocations. | Follow both ends in the verified images. The loader splits spans at chunk boundaries. Test the final view through the consumers below. |
| `rom_ds_links.inc` | `ds_call` names a Thumb BL site and destination. `ds_pointer` gives a view offset and a pointer in the engine's address space. | Compare branch targets after undoing the PC displacement and follow the pointers from the existing BN5 tables. |
| `rom_ds_fields.inc` | Each row starts with a view offset. The table name identifies the operand, register, field, size or record to rebase. Matched Thumb control flow exposed DS BLX calls, the division helper, literal loads and the toolkit register. `calls`, `operands` and `records` in `rom_ds.c` express the GBA equivalents. | Check 460 distinct recipe ranges, seven more in `xnavi_darkmega.c` and 15 with CRCs in `bn5.h` and `bn5_chips.h`. All 482 match byte for byte. The original 5/460 measures the unconverted input only. |
| `BN5_DS_CHIPS`, `BN5_DS_CHIP_SIZE`, `BN5_DS_VIEW_CHIP_SIZE` | The 424-record run at `0x429E8` was located by matching codes, damage and icon pointers at a 40-byte stride. Expand to 44 bytes. The field at +15 moves to +23. | Compare the first 32 bytes of every record, then every icon, picture and ROM palette. For the two RAM palettes compare with the DS palette bank below. |
| Both teams' cards, `BN5_DS_ARM9_RAM` | Read records 301–314 at the stride above. The word at +32 points into ARM9. Subtract the load address from header field `0x28` and add the file offset from `0x20`. The two halfwords at +36 and +38 count 16-byte units into `data/rom/c/card_pix.bin` and `card_clt.bin`. | `tools/bn5_ds.py` follows each prepared pointer and compares the 128-byte icon, 1,344-byte picture and 32-byte palette with the corresponding DS record. This check is independent of the GBA art pointers. |
| `BN5_DS_OTENKO_SPRITE` | Find Team Colonel sprite 3:49 by its complete bytes at DS file offset `0x605200`. | Follow `BN5_DS_VIEW_LISTS` to list 3, entry 0x49 in the view. Compare all `0x689` bytes at `0x3264E4` with that file range and the reference. |
| Palettes for LeaderR and ChaosL | DS card field +38 in units of 16 bytes from `card_clt.bin` at `0xB7CC00` gives `0xB7EF40` and `0xB7EF60`. The original GBA pointers refer to RAM. | Follow prepared pointers at `0x217AC` and `0x217D8` to `0x735D84` and `0x735DA4`. Compare each 32-byte palette with the DS bank. |
| `BN5_DS_CARD_PIX`, `BN5_DS_VIEW_PICTURE` | The allocation entry for `card_pix.bin` starts at `0xB7F400`. IDs 315–317 give picture 157 (record +36 in 16-byte units), used at view offset `0x731B64`. | Read that field in all three DS records and compare each 1,344-byte picture with the view. Their different DS picture is intentional. |
| `BN5_DS_TITLE`, `BN5_DS_TITLE_MAP`, `BN5_DS_TITLE_PAL`, `BN5_DS_TITLE_BYTES` | The title's picture is three files: `data/rom_usa/a/title.bin` (48,704 bytes, 761 tiles in 256 colours, not packed) at `0x1692C00`, `title00.srn` (a 32 × 24 map) at `0x169EE00` and `title00.clt` (256 colours) at `0x169EC00`. Twin Leaders has them in `data/rom/a/` at `0x99A400` (48,768 bytes), `0x9A6600` and `0x9A6400`. The view keeps them at `0x126E00`, `0x132E80` and `0x132C80`, which neither team's layout uses. | `tools/bn5_ds.py` compares each file with the view in either edition. Drawn, they are the edition's own title, which the ROMs screen prints on [its card](graphics.md). |
| `BN5_DS_CODE`, `BN5_DS_LOGO_SUM` | A DS card's header has its game code at `0x0C`, inside what is the title in a GBA cartridge's, and at `0x15C` the checksum of the logo before it, `0xCF56`. `rom_code` tells BN5's card by the code whatever the file's size, and `rom_find` passes over any other DS game by the checksum. | Read both in either edition: `A5TE` or `A5TJ`, then `56 CF`. The seven GBA ROMs at hand have `0x1004` or `0xE00F` there. |
| Names, faces and panels | `BN5_DS_UPPER_NAMES` at view offset `0x540000` leaves room for the longer bank from `0x132700`. Colonel's face is `face95.bin` at `0x46FE00`, which the game follows by its relocated pointer. Panel tiles come from `bfpix_LZ.bin` at `0x2DB400`. | Check the upper names through `xrom_bn5_archive`, the face by its pointer in list 8 and the 26,944 panel bytes after the four-byte inner header. The shared battle archives expand three abbreviations at ids 68, 192 and 218. |
| `BN5_DS_SDAT`, `BN5_DS_SOUND_BYTES` | `sound_data.sdat` starts at `0xFBEC00`. Its FAT at the relative offset in +32 gives size and location for each SSEQ, bank and wave archive. Stage through file 207's end, `0x3AB090` bytes. | Follow sequence ids 1 through `BN5_DS_LAST_MUSIC` (41). Id 10 shares file 1. For each id above 10, subtract one to get the file id. The normal bank and waves are files 123 and 206, the credits' 124 and 207. The [songs' records and the driver that plays them](ds-sound.md) have a page of their own. |
| `BN5_DS_SONGS` to `BN5_DS_SEQ_END`, `BN5_DS_SAMPLES` to `BN5_DS_SAMPLES_END` | Two gaps between the mapped resources, `[0x140000,0x1C9800)` for the table, instruments and sequences and `[0x760000,0x7E0000)` for PCM. | Check the 41 music headers and track addresses with the tool, then run each through the [music player](../multirom/music.md). All 41 produced samples and reached a loop or ended within 9,000 frames. |
| `BN5_DS_SFX_ARCHIVE`, `BN5_DS_SFX_BANK`, `BN5_DS_SFX_WAVES` | SDAT file 41 is the SSAR at relative offset `0x389C0`. Bank 0 uses file 42 at `0x3E6A0`, its wave archive file 125 at `0x42700`. | Read the INFO offset at SDAT +24, then the first entries of tables 1, 2 and 3. Follow those file IDs through the FAT. The bank's halfword at INFO entry +4 selects wave archive 0. |
| `BN5_DS_VOICE_COUNT` | 242 populated SSAR rows with nonzero bank, from row 500 through row 871 with gaps. | At SSAR +28 read the row count. Traverse the 12-byte rows at +32, skipping offset `0xffffffff` and bank zero. Follow bank +4 in each row through INFO tables 2 and 3. Bank N uses files 42 + N and 125 + N. |
| `BN5_DS_STREAM` | INFO table 7's sole entry names SDAT file 208 at relative offset `0x3AB0A0`, 879,400 bytes. | Follow the file ID through the FAT. The STRM signature, HEAD at +16 and DATA at +96 bound the playback parameters and the stereo blocks. |
| `BN5_DS_SFX_FIRST`, `BN5_DS_SFX_LAST`, `BN5_DS_SFX_COUNT` | The 289 bank-0 effects have IDs 101–365, 367–371 and 400–418. | At SSAR +28 read 872 rows. Each row at +32 + 12 × ID starts with the offset into the command stream (SSAR +`0x2900`, given at +24), then a bank halfword, volume, two priorities and player. Skip offset `0xFFFFFFFF`, dummy rows 0 and 100 and the voice banks. |
| `BN5_DS_SLOT_TEST`, `BN5_DS_SLOT_CODES` | ARM9 file offset `0x4EF8` tests the inserted cartridge. Its literal at `0x4FD4` points to the nine US cartridge codes at `0xD0014`. | Follow the comparisons at `0x4F34`. The test at `0x4F58` converts index 6 (4.5) into the no-match value 11. |
| `BN5_DS_SLOT_SET`, `BN5_DS_SLOT_FLAGS`, `BN5_DS_SLOT_BATTLE` | `0x4E4C` resets the flags at `0xCFFFC` and sets the one for the recognized game. The Thumb selector at `0x926F6` reads battle song +2. | Follow the flags 117 through 123 to the seven checks starting at `0x92700`. When the ordinary theme is 21 the checks select 37 (`BN5_SONG_BN1_BATTLE`), 38, 39, 39, 40, 40 and 41 in order. |
| `BN5_DS_VIEW_LISTS` | View `0x03272C`, lists 6 and 8, slots `0x40–0x44`. Match the filenames in `data/rom/b/` by adding `0x50` to each slot. | Follow both pointer lists after preparing the view. Compare the five bodies byte for byte and the faces by frame as below. |
| `BN5_DS_SOUL_FACES`, `BN5_DS_VIEW_FACES` | `kokoro_pix.bin` + `0x900` at `0x4A6300` maps to view `0x7411FC`. | Compare twelve consecutive 256-byte emotion portraits. The six before Colonel now have art. |
| `BN5_DS_SOUL_PALS`, `BN5_DS_VIEW_PALS` | `kokoro_clt.bin` + `0xC0` at `0x4A2AC0` maps to view `0x742ADC`. | Compare twelve consecutive 32-byte palettes in the same order. |
| `BN5_DS_LIB_NAVI_HP` | ARM9 at file offset `0xF1DB8`, twelve rows of ten little-endian halfwords. | Locate the six Team Colonel rows by matching GBA offset `0x4F968` at DS `0xF1E30`. The preceding six have ids lower by six and all nine mission values in common with their partners. |
| `BN5_GUEST_SONGS` | GBA bus address `0x08155BF4` in the differential guest only. | Follow the original song player's table pointer and step by eight bytes per song. The DS view uses `BN5_DS_SONGS` instead. |

The [census](../multirom/status.md) follows INFO lists 0, 1, 2, 3 and
7 through all 209 SDAT files. Read the file ID as a halfword. Wave
archives 81 and 82 have flags above it. At +56 the SBNK and SWAR
counts precede the entries at +60. The 83 wave archives hold 493
samples. Their instrument references divide them into 80 for effects,
127 for music and 286 for voices. Voice calls (242) are distinct from
samples. File 208 is an 879,400-byte STRM outside `BN5_DS_SOUND_BYTES`.
The loader keeps the call index and the stream's file range.
The [sound test](#the-ds-sound-test) reads the compressed data on demand.

The credits (song 29) leave program zero blank. Its twelve zero bytes
do not name a sample. The song packer includes program zero by default,
so this used to stop the copy even though the Jukebox could play the
source. Check the DS sequence selections and the independent packing
test in `tools/census_audio.py`. The blank entry stays zero in the copy.

## The GBA's songs beside the DS's

A player who has a GBA version too can have
[its music](../multirom/music.md#bn5s-music-from-the-gba). `src/audio/bn5_gba.c`
lays its songs out in the prepared view, after the view was checked and
never in a kept file.

| Data | Location and interpretation | How to check |
| --- | --- | --- |
| The GBA's song table | Team Colonel (USA) has it at file offset `0x155BF4`, eight bytes a song: the header's bus address, then two halfwords for its players. Music has `0x001F001F` there, player 31 twice. Read as one bit a row from row 0 on, that is none, nine songs, none, 26 songs, none. The gap in the middle is 0x0A. `SHAPE` in `bn5_gba.c` is these 38 rows, and any other edition's table is looked for by them. | Step through the file by words, one bit for each `0x001F001F`, with a row's bits eight bytes apart. The pattern stands once in Team Colonel. |
| What the songs use | All 35 with their voices and samples lie in the 576 KB (`0x90000`) from `0x140000`. In another edition the same amount is read from 64 KB before its table, rounded down to 32 KB. | Pack every song from that part alone. `xsong_pack_all` refuses a pointer that leaves it. |
| Rows `0x1B1` to `0x1D4` of `BN5_DS_SONGS` | Empty in the prepared view, whose last row is effect `0x1A2`. GBA song N gets row `0x1B0` + N, with `0x1C3` for ACDC Area's `0x13`. | `--bn5-music gba --render-song x0/0x1C3:20:PATH`, or `python3 tools/mp2k_verify.py x0/13` against the cartridge playing it. |
| From `rom_ds_music_end` to `BN5_DS_SEQ_END` | Zeroes after the DS's sequences and tables, 356,800 bytes on A5TE. Team Colonel's 35 songs take 264,788 of them, what they share laid out once. The PSP's page allocator leaves the whole span to `BN5_DS_SEQ_END` alone. | Compare the end of the last song laid out with `BN5_DS_SEQ_END`. A song that doesn't fit turns the GBA's music down as a whole. |

## The DS sound test

Only the developer's `--rom-content` check plays these clips.
The [PET's Jukebox](../game/pet.md#the-jukebox) lists songs alone. The startup pass in `rom_ds_music.c` indexes the calls in SSAR
order while the verified SDAT header and voice archives are in memory.
Read the sequence base at SSAR +24, then add each row's offset. All
318 notes select a program with command `0x81` and play key 60 at
velocity 127. The 242 calls reach all 286 sampled voices across 80 banks.
Each has one to three notes. A nonzero duration advances to the next
note at the default 120 bpm, 48 ticks per beat. The final zero duration
plays the wave through its end. These timing and level choices are
an adaptation. The DS hardware mix has not been compared.

The stereo stream's fields at +24 give format 2, no loop and two
channels. The halfword at +28 gives 32,728 Hz. Eight words from +32
give loop start, sample count, data offset, block count and the byte
and sample counts for a normal and a final block. There are 858 pairs
of 512-byte blocks, then one pair of 351-byte blocks. Per channel this
is 858 × 1,016 + 693 = 872,421 samples. Each block resets the IMA ADPCM
predictor and step index. A mono note uses one decoder and mirrors the
output. A stereo block uses both. `ds_clips.c` decodes on the device clock,
interpolating at 48 kHz with the fractional position carried between
blocks. The report reads the file before mixing.
A raw NDS needs at most 58,028 compressed bytes for a selected call
or 879,400 for the stream. For a ZIP the decoder can reuse a single
1,958,448-byte range across calls. Stopping playback frees it.

**Verification on A5TE.** A separate INFO walk resolved each program
and calculated its playback length. A sanitizer run checked all 243
outputs down to the last frame, including 1,279,523 stereo frames for
the stream. Every entry produced audio. The stream had distinct left
and right channels. All sample hashes matched between raw, stored ZIP
and deflated ZIP inputs. Recheck audibility with `--rom-content` and
the music-only page order with `home-pet/jukebox-music-only`.

## Battle themes and sound effects

The five extra battle themes use SDAT files 36–40 and music bank 81.
The Slot-2 flags correspond to BN1, BN2, both editions of BN3, both
editions of BN4 and 4.5. The last arrangement remains in the US data
even though the code check excludes its cartridge. The
[Jukebox](../game/pet.md#the-jukebox) lists 40 distinct DS songs.
The title and ID 10 share file 1. In a playback probe all five new
themes reached their first loop in 3,259, 2,280, 1,921, 1,871 and 1,945
MP2K frames respectively.

The SSAR holds 533 populated entries. Bank 0 provides the effects.
Its 419 program slots include 80 sampled voices, seven pulse programs
and a noise program. The other 80 banks hold 242 voice calls, separate
from the effects. `tools/bn5_ds.py` checks the archive against the view.
The 289 effects use 273 single-track, 15 two-track and one three-track
sequence. A run plays them [on the DS's own driver](../multirom/music.md#the-sound-effects).
Each also has a copy for BN6's engine. There the adapter handles note
waits, plays a zero-duration sample to its end or holds its loop, and maps
the pulse and noise programs to the PSG. Envelope shapes, modulation and
pitch bends are approximations.

The two music banks and one effects bank use 514,332 bytes of the
524,288-byte PCM region, measured at the end of `rom_ds_music`.
[Higher-rate percussion](../multirom/music.md) accounts for the increase
from 489,656 bytes. The loader stages the same three banks and the
converter's 48,128-byte allocation stays the same. Only installed
sounds use space in Gregar's song region. The voice calls and stereo
stream read from the cartridge on demand.

The [content check](../multirom/status.md) starts each effect from
silence. For the 37 effects assigned slots in Gregar it also compares
300 stereo frames from the view and the relocated copy, hashing every
sample in each frame. The 33 assignments in use are installed by
the game. The check installs the four reserved IDs 111, 281, 297 and 363
itself. The MP2K player assignments come from the Team Colonel table.
The DS sound data comes entirely from A5TE.

## Double Team DS Crosses

These are separate from the twelve Soul records. Follow A5TE's ARM9 at
file offset `0x9E1C`. With no Soul active, variant 3 at +0x4C uses sprite
13 in the table at `0xD04E4`. At `0x71E8C` variants 1 and 2 add companion
5. The table at `0x289404` gives it list 0x0C, sprite 0x58. Team Colonel's
`0x0800DDFC` gives the palette as 20 plus five times the variant, hence
Gold 25 and Silver 30.

| A5TE file in `data/rom/a/` | File offset | Bytes | Prepared offset | Use |
| --- | --- | --- | --- | --- |
| `pl00.bin` | `0x55FC00` | `0x6174` | `0x1C9800` | Complete MegaMan body, including the last seven bytes |
| `pshl58.bin` | `0x615000` | `0x243C` | `0x75CE10` | Bass armour, matches Colonel at `0x3354F4` |
| `pl0d.bin` | `0x5B9800` | `0x8F2C` | `0x751000` | SolCross body |

`tools/bn5_ds.py` compares each complete file with the loaded view and
the first two with Colonel. In the running game the three use sprite
list 0 entries `0x82` through `0x84`, companion kind 62 for the armour.
UNITE shows the verified hand icons for Bass, BassAnly and GunDelS1
(BN5 records 301, 306 and 32) in the expanded picture table. The turn
count stays beside MegaMan's face.

The power dispatch at `0xD0628 + 4 × (power − 0x40)` leads to `0xADF0`,
`0xADF8` and `0xAE20`. The timing rows at `0x41338 + 10 × power` each
hold five little-endian halfwords.

| DS power | Attack | Charge frames | Gregar route |
| --- | --- | --- | --- |
| `0x68` | `0xAAA4`, six shots, family `0x2E` | 110, 100, 90, 80, 70 | Power `0x92` at `0x08012633`, family `0x5D` |
| `0x69` | `0xAAC4`, rolling attack, family `0x47` | 140, 130, 120, 110, 100 | Power `0x93` at `0x0801263B`, family `0x38` |
| `0x6C` | GunDelS1, chip 32, family `0x2F` | 130 at every level | Copy power `0x6C` at `0x08012441` (chip 15, family `0x37`) to `0xF8` |

Gregar already has both Bass timings. The loader puts Sol's ten bytes
at `0x41770` into `0x75CE00` for that separate power. The regular chip
keeps its timing. The [special starting powers](../game/meta/forms.md#double-team-ds-crosses)
use these attacks for a timed UNITE in Cyberworld Endless.

## Bodies and dialogue

The allocation entries for the bystander, five extra Navis and CosmoMan
give the following file offsets. The last two columns locate the
resources through the prepared lists, in bytes from the start of the view.

| Navi | Files (hex suffix) | man | face | Body in view | Face in view |
| --- | --- | --- | --- | --- | --- |
| Yellow bystander | 8e | 0x527C00 | 0x46EC00 | 0x500000 | 0x505140 |
| GyroMan | 90 | 0xABB200 | 0xA9F800 | 0x3A0000 | 0x3D57A0 |
| SearchMan | 91 | 0xAC9E00 | 0xAA0E00 | 0x3AEA18 | 0x3D6C28 |
| NapalmMan | 92 | 0xAD3C00 | 0xAA2000 | 0x3B864C | 0x3D7C78 |
| MagnetMan | 93 | 0xADD000 | 0xAA3200 | 0x3C1984 | 0x3D8CD0 |
| Meddy | 94 | 0xAE9400 | 0xAA4C00 | 0x3CDCB4 | 0x3DA51C |
| CosmoMan | 9e | 0x543800 | 0x476E00 | 0x470AD8 | 0x502E9C |

Slot 62 had Mr. Prog's `man85.bin` with the yellow Navi's `face8e.bin`
(#1330). The duplicate body pointers at view offsets `0x32C8C` and
`0x32C90` now share the 0x2E9C bytes of `data/rom/a/man8e.bin`.
`tools/bn5_ds.py` compares the whole sprite with its allocation.
On End Area, depth 2, seed 1, use `by npc` and talk to the bystander.

CosmoMan's body was there, but the pointer to his face led to Team
Colonel's place for it, which the view does not fill. A Navi whose face
or body is refused stands as BN6's HeelNavi without a mugshot, so CosmoMan
did on his own board. `--npc-anims FILE` now fails where a sprite of a
game in its slot is refused ([the check](../devtools/npc-anims.md)).

GyroMan's dialogue showed stray tiles across the board and text. DS
portraits store rest, blinking and speech as separate animations. BN6
expects three subanimations on a single frame with one tile bank.
`face_pack` collects each object's tile run, reuses identical runs and
writes the three scripts in memory. The source cartridge stays untouched.
`tools/bn5_ds.py` walks both layouts independently, comparing palette,
object order, coordinates, shape, size, tile bytes, delay and end flags.
All 308 frames of the 17 portraits at slots 60, 62 and 64–78 matched.
In a dark board at depth 5, seed 6, `--dev dark,souls=128,god`, select
GyroMan and open his command to see the speaking portrait.

## Chips and battle code

The [five additional rewards](chips-code.md#five-ds-rewards) bring
the direct recipe count from 447 to 460. Locate the three summoned
attacks from the support and Navi entries, then check their callees
and the kind 1, 3 and 4 dispatch pointers. The DS GunDelEX state
machine starts near ARM9 file offset `0x4B4B4`. Follow its beam
dispatch to the overlay near `0x283334` and compare the 20 bytes at
`0xEA234` with the shot and duration tables. The adapter rebases
the calls and restores the register save around the indirect call.
`tools/bn5_ds.py` compares the complete installed ranges with Team
Colonel. Only the DS cartridge supplies the BN5 slot during play.

Following the new Navi records through their dispatch tables adds
15 distinct recipe ranges to the earlier 432. The new view dispatch
pointers are entries 12, 13, 14, 18, 49 and 60 of kind 1 at `0x3958`,
87 and 103 of kind 3 at `0x3B80`, and 67 of kind 4 at `0x3F60`.
Follow the paired SP and DS power references at `0xE728 + 4 * index`
for indices 2–7 and 24–29. ProtoMan's effect 0x33 uses four bytes at
DS `0x28BA80` in view `0xDFE48`. Check the generator's destinations
against the GBA tables and run the `chip_team_*` battle comparisons.
The sixteen attacks with separate records matched for 300 fight frames
each. ProtoMan and ProtoMan SP share Gregar's records. The three
VideoMan checks also passed after moving BN4's overlapping dispatch slots.

## Liberation HP reference

The rows occur in the order below and then again with id + 6. These
are reference values only. By the owner's decision Team ProtoMan keeps
the [board's median HP](../game/liberation/building/cross-navis-team.md).

| Id | Navi | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 1 | ProtoMan | 200 | 300 | 350 | 400 | 450 | 500 | 600 | 700 | 800 |
| 5 | MagnetMan | 400 | 400 | 500 | 550 | 600 | 650 | 700 | 800 | 900 |
| 2 | GyroMan | 250 | 250 | 250 | 300 | 350 | 400 | 500 | 600 | 700 |
| 4 | NapalmMan | 300 | 300 | 300 | 300 | 350 | 400 | 500 | 600 | 700 |
| 3 | SearchMan | 300 | 300 | 300 | 300 | 300 | 350 | 450 | 550 | 650 |
| 6 | Meddy | 300 | 300 | 300 | 300 | 300 | 300 | 400 | 500 | 600 |

## Liberation pieces and sprites

The view is zero wherever no span reaches, and nothing says so to what
reads there. 0.29.0 had the spans its playthroughs had read. A player's
picture of the L view (December 2026) showed two empty panels where BN5
has the view's keys and phases. The same gap was in every range below. The
team's Navis had no HP from the third act on, so none of them joined.
In the HP box the digits 6, 7 and 9 were holes that BN6's own showed
through, so a Navi's 276 over MegaMan's 1098 read 298, and under a unit 6
and 9 were left out. The tally, the icons of a key and of zenny, the last
frames of BigBrute's flame and the lines of the Darkloid's heal were
missing.

Each is now the whole file, or the whole table in ARM9. Offsets are in
the two cartridges and in the view. The files are in `data/rom/a/`,
the last three on the USA cartridge in `data/rom_usa/a/`.

| Read by the boards | File | USA | Japan | View | Bytes |
| --- | --- | --- | --- | --- | --- |
| HP per mission, ids 7–12 (`BN5_LIB_NAVI_HP`) | ARM9 | `0xF1E30` | `0xF0754` | `0x4F968` | `0x78` |
| Item kinds (`BN5_LIB_ITEM_KINDS`) | ARM9 | `0xF3F38` | `0xF285C` | `0x51924` | `0x30` |
| Digits under a unit (`BN5_LIB_DIGITS`) | `em_hp_num.bin` | `0x3FCA00` | `0x44EC00` | `0x6F7DEC` | `0x280` |
| HP box and its digits (`BN5_LIB_HP_BOX`) | `petplhp.bin` + `0x60` | `0x55F460` | `0x5DCE60` | `0x6D5964` | `0x340` |
| Text, the tally among it (`BN5_LIB_TEXT`) | `liberate.msg` | `0x15DAA00` | `0x50FC00` | `0x7E866C` | `0x7AA`, Japan `0x655` |
| L view's arrows, digits and cross (`BN5_LIB_LVIEW_ARROWS`) | `libe_ckpt_cam.pix` | `0x15DC200` | `0x511200` | `0x7E4B64` | `0x440` |
| L view's words (`BN5_DS_VIEW_LVIEW`) | `libe_cockpit00.bin` | `0x15DE600` | `0x513600` | `0x7E6600` | `0x4D8`, Japan `0x4D0` |

| Sprite, by list and number | File | USA | Japan | View | Bytes |
| --- | --- | --- | --- | --- | --- |
| Outline of the faced panel, 7:15 | `set0f.bin` | `0x628800` | `0x6BCA00` | `0x48A5E0` | `0xD98` |
| Heart, 7:24 and 9:60 | `set18.bin` | `0x62CA00` | `0x6C0C00` | `0x48DF40` | `0x2B8` |
| Key, 7:25 | `set19.bin` | `0x62CE00` | `0x6C1000` | `0x48E1F8` | `0x274` |
| Zenny, 7:37 | `set25.bin` | `0x62FC00` | `0x6C3E00` | `0x4907AC` | `0x274` |
| BugFrags, 7:38 (on no board of ours) | `set26.bin` | `0x630000` | `0x6C4200` | `0x490A20` | `0x274` |
| Order Points, 7:41 and 9:61 | `set29.bin` | `0x633400` | `0x6C7600` | `0x492EF8` | `0x470` |
| Chip, 7:83 and 9:62 | `set53.bin` | `0x63FE00` | `0x6D4000` | `0x49D508` | `0x2EC` |
| Shield, 9:63 | `set79.bin` | `0x64B600` | `0x6DF800` | `0x4A6A74` | `0x164` |
| Major Hit, 9:64 | `set7a.bin` | `0x64B800` | `0x6DFA00` | `0x4A6BD8` | `0x260` |
| BigBrute's flame, 7:56 | `shl03.bin` | `0x661200` | `0x6F5400` | `0x33A1B4` | `0x135C` |
| A blow, 7:58 | `efc04.bin` | `0x3BD200` | `0x40DA00` | `0x37CBF8` | `0xD9C` |
| A guardian's warp, 7:59 | `efc0d.bin` | `0x3CAC00` | `0x41B400` | `0x389E68` | `0x11F0` |
| The Darkloid's heal, 7:120 | `pshl12.bin` | `0x5DAA00` | `0x659E00` | `0x2FF3AC` | `0xFB8` |

To check them, run `tools/bn5_ds.py` with either DS cartridge. Its `PIECES` and
`SPRITES` name each range and its length, and it compares every byte with
Team Colonel. The two texts are compared with the cartridge's own files.
It reads the engine's sources for the `BN5_LIB_` names in use and fails on
one it does not list, so a new read cannot be a silent zero again. Taking any one of
the spans out fails it by the piece's name.

**The L view's words.** The DS help says "L or R … Back" where Team Colonel says
"L Back". On our boards R passes play to the next Navi, so `lview_keys`
(`rom_ds.c`) moves the DS's own L into the R's place and ends the list
before "L or". The sprite is longer than Team Colonel's at
`0x7E4274`, so it has a place of its own in the view.

## People

[The base camp](../game/base-camp.md) and [the jack-in](../world/home/jack-in.md)
use art that Team Colonel has as well (the rooms, his figure) and art it
hasn't (the moods, the cels). All of it is copied whole from the files
of the DS, the same bytes in either edition.

| What | Files in `data/rom/` | USA | View | Bytes |
| --- | --- | --- | --- | --- |
| Three rooms of SciLab, `0x01:00`, `:03` and `:04` (`src/map/sci_lab.c`) | `a/st0100`, `st0103`, `st0104`: `.clb` the colours, `.pib` the tiles, `.srb` the map | `0x6A6400`, `0x6B2A00`, `0x6B5E00` | where Team Colonel's room table points | 36,804 in all |
| Dr. Hikari (`BN5_DS_HIKARI`) | `a/man05.bin` | `0x4C9400` | `0x4A8000`, Team Colonel's list 5, number `0x27` | `0x5B1C` |
| Dr. Hikari troubled (`BN5_DS_MOODS`) | `a/face05.bin` | `0x405E00` | `0x4ADC00` | `0x18AC` |
| ... shouting | `a/face44.bin` | `0x459200` | `0x4AF600` | `0x1128` |
| ... hurt | `a/face43.bin` | `0x457800` | `0x4B1000` | `0x184C` |
| ... smiling | `a/face45.bin` | `0x45A400` | `0x4B2A00` | `0x188C` |
| Lan startled | `a/face34.bin` | `0x441000` | `0x4B4400` | `0x198C` |
| The opening's cels (`BN5_DS_CEL_*`, `src/gfx/cel.c`) | `db/op300a` laid out by `op300b`, `op410a` to `op413a` | `0xBFEC00` and on | `src/emu/bn5_ds.h` | 179,308 in all |

**His poses.** 38 animations. The first 25 are the ones BN6's own Dr.
Hikari (list 5, `0x25`) has, a few pixels apart, so one figure can do for
both. After them: `0x19` and `0x22` lying on the floor, the head to the
left or right, `0x1A` to `0x1D` bent over a console facing each way,
`0x1E` to `0x21` the same held still, `0x23` and `0x24` tied up, `0x25`
knocked down. The bent ones don't fit his desk's height, so he types
standing.

**Whose head it is.** The figure is three people. In every pose piece 3 is
Dr. Hikari's head, 4 a fair-haired colleague's and 5 a brown-haired one's,
laid over each other with the last on top. BN6's figure has two of them.
Both games leave out the heads of whoever isn't meant
([the people who share a sprite](graphics.md)), and `src/world/camp_room.c`
does the same: without pieces 4 and 5 he's himself, and BN6's `0x35`
without piece 3, in palette 1, is the clerk. In the first pictures of the
lab he had his colleague's pale face. The owner saw it at once.

**The faces.** A mood is a portrait of its own, with the three animations
any BN6 portrait has: still, blinking, speaking. Its frames each bring
their own tiles where BN6's share one set, so `src/layer/xpeople.c` folds
the shared ones together before it adds the portrait to BN6's list 8.
Files `30` to `42` are Lan's, Mayl's, Dex's and Yai's in that order, `43`
to `45` and `05` Dr. Hikari's. MegaMan's (`80` and `AC` to `B1`) aren't
used: a player's [own colours](../game/looks.md) wouldn't reach them.

**Where they go in BN6.** Its sprite lists 1, 3, 5 and more are moved to
longer tables as the core starts (`src/emu/xvirus_grow.c`), so an entry is written
where the core has the list then. Written into the table of the ROM it
does nothing, and BN6 draws its white dot in the sprite's place. The
new entries take numbers that all point at one placeholder sprite in
BN6: list 5's `0x27` (at `0x084DC040`), list 8's `0x1F`, `0x21` and `0x23`
to `0x25` (at `0x084F6BBC`).

`tools/bn5_ds.py` compares every one of these with the cartridge's own
file, and the rooms with Team Colonel too.

## In play

Point `CYBERWORLD_ROM_DIR` at Gregar, Double Team DS and one supported
BN4 cartridge. Run `python3 build.py scenarios --jobs 6`. The loader
test separately checks both rejected GBA codes, the digest and duplicate
handling. Check a guardian, each teammate's dialogue, the Library and
the Jukebox in the game. The songs and the assigned BN5 effects play on
[the DS's sound driver](ds-sound.md). The checks cover the portions of BN5
that Cyberworld Endless uses.

## Twin Leaders (Japan)

Rockman EXE 5 DS: Twin Leaders, `A5TJ`, 32 MiB, SHA-1
`91c0e8cbab2b1887e73f9f0275514965f51f29b8`, holds the same code, art and
sound at other places. The tables above stay the USA cartridge's.
`rom_ds_jp.inc` says where this file keeps the same bytes, and the loader
reads them as if they came from there.

| Table | What it says | How to check it |
| --- | --- | --- |
| `jp_piece` | 110 runs equal in both files: this one's offset, the USA one's, bytes | Compare the two files at both offsets. |
| `jp_words` | 15 texts of its own, each at the view's place for the USA text: names, descriptions, the missions' words, the L view's and the tally, and the Darkloids' lines | Find the archive in the filename table (`chipname0.msg` and its like) and compare it string by string. |
| `jp_table` | Three tables of offsets into those texts, raised from one entry on where a text's upper half moved | Follow the last entry to its string. |
| `jp_half` | 50 halfwords of the view that no run brings | Follow each to its routine or record in Team Colonel. |
| `BN5_DS_JP_SDAT`, `BN5_DS_JP_SOUND_BYTES`, `BN5_DS_JP_BANKS`, `BN5_DS_JP_VOICE_COUNT` | `sound_data.sdat` at `0x11FA600`, `0x34F270` bytes through music bank 2's waves, 84 banks and 273 voice calls | Read the SDAT header as above. |

The prepared view, SHA-1 `bad9f52dd903c62fb4ef497715e235d85055711b`, is the
USA one but for the texts, the sprites with the Liberation banners' and L
view's words and each chip's place in the alphabet. `python3 tools/bn5_ds.py TWIN_LEADERS.nds`
checks maps, the boards' pieces and sprites, the portraits, all 482 code ranges,
424 chip records, seven text archives, the songs and what the story uses. The
checks above of the Crosses and the Darkloids' lines run on Double Team only.
*Assumed:* its songs and effects come out of the DS's driver as Double Team's
do. It keeps them in the same lists, but no Twin Leaders was at hand to hear
them. What both Japanese slots share is in
[The Japanese cartridges](japan.md).
