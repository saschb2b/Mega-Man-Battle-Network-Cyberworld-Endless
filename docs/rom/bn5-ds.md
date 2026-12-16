---
type: ROM Map
title: "Double Team DS and the BN5 slot"
description: "How the US Double Team DS cartridge supplies the BN5 slot, which bytes match Team Colonel and how to verify the differences."
tags: [rom, bn5, multirom]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-16T20:09:22Z }
sources:
  - id: ds
    resource: "Mega Man Battle Network 5 Double Team DS (USA), A5TE, SHA-1 251ac54ed93e680a64b2fc51f2b806d6b768acfc"
    title: "The player's DS cartridge"
  - id: colonel
    resource: "Mega Man Battle Network 5 Team Colonel (USA), BRKE, SHA-1 5f472f78d8de2df01d5039e045c043cb40969a39"
    title: "The player's GBA cartridge"
---

# Double Team DS and the BN5 slot

Either **Team Colonel (USA)** or **Double Team DS (USA)** fills the
[BN5 slot](../multirom/status.md). The first verified file wins. Both
editions supply the same areas, encounters, chips, Navis, Souls and
Liberation Missions. The owner asked for the whole set, with room for
differences in presentation. The DS cartridge supplies its own music and
one different chip illustration. Sound effects use Gregar. No additional
slot, save format, stamp or balance rule is involved.

## Repeating the comparison

Run `python3 tools/bn5_ds.py DOUBLE.nds COLONEL.gba` with both original
files and a C compiler. Only this comparison needs both. The tool builds
the real loader, refuses a false header with a bad digest, tries the two
orders and compares the prepared records, map resources, art and battle
ranges with the GBA reference. Nothing from either game is written out.

## Direct matches

| Data | Result for these two cartridges | How to check |
| --- | --- | --- |
| Identity | 32 MiB, `A5TE` at file offset `0x0C`. The 8 MiB Team Colonel image has no contiguous match. | Search all 32 MiB for the verified GBA file. The four letters `BRKE` elsewhere in the image are insufficient evidence of an embedded cartridge. |
| DS files | 4,053 named files and 4,478 allocation entries. | Read the little-endian header fields in `src/emu/bn5_ds.h`. The filename table pointer at `0x40` gives `0x2C1E00`. Walk the eight-byte directory records from id `0xF000`. The allocation table's offset and size at `0x48` and `0x4C` give `0x2D0200` and `0x8BF0`. Each file id selects an eight-byte start and exclusive end pair. |
| Net maps | All 60 component reads match across 15 maps, counting shared resources once per use. | Follow group `0x90` of [Team Colonel's map and coordinate tables](bn5-world.md). Compare each complete DS file under `data/rom/a/st` with the GBA bytes at the corresponding pointer. DS stage numbers 90 through 94 have 2, 2, 3, 3 and 5 maps respectively. The tool pairs their tile sets, palettes, tile maps and coordinates with GBA slots 0 through 14. |
| Chip art | 244 of 244 icon ranges match in ARM9. 154 of 155 picture ranges and 293 of 294 palette ranges match in the DS card banks. The remaining palette occurs elsewhere. No exact match anywhere for the picture shared by GBA ids 315–317. | Follow all 424 GBA chip records, once per distinct source pointer per field. Compare icons against ARM9 (offset `0x4000`, size `0x160D78`, header fields `0x20` and `0x2C`), pictures and palettes against `data/rom/c/card_pix.bin` and `card_clt.bin`, then search the full image for misses. These matches say nothing about the DS ids or chip effects. |
| Battle routines | Only 5 of 432 distinct Team Colonel ranges match raw bytes anywhere in the DS image. The matches are 18, 30, 484, 22 and 4 bytes long. | Check the GBA CRCs from `xvirus_bn5.c`, `xnavi_bn5.c`, `xchips_bn5.c` and `soulcode_bn5.c`, excluding the BN6 HeatMan control. Search once per distinct range. Overlapping ranges count separately. A short match can be incidental. |
| Music | The file `data/rom/ds/sound_data.sdat` has the SDAT signature and is 4,725,728 bytes long. | Read its allocation entry and signature. The [music installer](../multirom/music.md) reads MP2K tracks, voices and samples. The conversion and playback checks are below. |

## Preparing the BN5 input

`src/core/rom.c` checks the size, code and complete SHA-1 before the
decoder runs. A loose DS file is read in 64 KiB pieces. During hashing
`rom_ds_feed` copies the selected spans and stages only the cards and sound
data, under 4 MiB beyond the 8 MiB view. A ZIP needs another 32 MiB to
inflate. Prefer the loose file on handhelds. The view is sparse and lives
in memory. Only the original file is kept by the launcher. The game checks
the whole prepared view against SHA-1
`1a6f600c47a5db4be8831ffa5dc0e6263a6d062d` before exposing it. The
differential's GBA guest cannot boot this view.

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
| `rom_ds_fields.inc` | Each row starts with a view offset. The table name identifies the operand, register, field, size or record to rebase. Matched Thumb control flow exposed DS BLX calls, the division helper, literal loads and the toolkit register. `calls`, `operands` and `records` in `rom_ds.c` express the GBA equivalents. | Check 432 distinct recipe ranges, seven more in `xnavi_darkmega.c` and 15 with CRCs in `bn5.h` and `bn5_chips.h`. All 454 match byte for byte. The original 5/432 measures the unconverted input only. |
| `BN5_DS_CHIPS`, `BN5_DS_CHIP_SIZE`, `BN5_DS_VIEW_CHIP_SIZE` | The 424-record run at `0x429E8` was located by matching codes, damage and icon pointers at a 40-byte stride. Expand to 44 bytes. The field at +15 moves to +23. | Compare the first 32 bytes of every record, then every icon, picture and ROM palette. The two RAM palettes are outside that comparison. |
| `BN5_DS_CARD_PIX`, `BN5_DS_VIEW_PICTURE` | The allocation entry for `card_pix.bin` starts at `0xB7F400`. IDs 315–317 give picture 157 (record +36 in 16-byte units), used at view offset `0x731B64`. | Read that field in all three DS records and compare each 1,344-byte picture with the view. Their different DS picture is intentional. |
| Names, faces and panels | `BN5_DS_UPPER_NAMES` at view offset `0x540000` leaves room for the longer bank from `0x132700`. The browser reads Colonel's `face95.bin` at `0x46FE00` and the game follows its relocated pointer. Panel tiles come from `bfpix_LZ.bin` at `0x2DB400`. | Check the upper names through `xrom_bn5_archive`, the face through the launcher and the 26,944 panel bytes after the four-byte inner header. The shared battle archives expand three abbreviations at ids 68, 192 and 218. |
| `BN5_DS_SDAT`, `BN5_DS_SOUND_BYTES` | `sound_data.sdat` starts at `0xFBEC00`. Its FAT at the relative offset in +32 gives size and location for each SSEQ, bank and wave archive. Stage through file 207's end, `0x3AB090` bytes. | Follow sequence ids 1 through `BN5_DS_LAST_MUSIC` (36). Id 10 shares file 1. For each id above 10, subtract one to get the file id. The normal bank and waves are files 123 and 206, the credits' 124 and 207. |
| `BN5_DS_SONGS` to `BN5_DS_SEQ_END`, `BN5_DS_SAMPLES` to `BN5_DS_SAMPLES_END` | Two gaps between the mapped resources, `[0x140000,0x1C9800)` for the table, instruments and sequences and `[0x760000,0x7E0000)` for PCM. | Check the 36 headers and track addresses with the tool, then run each through the [music player](../multirom/music.md). All 36 produced samples and reached a loop or ended within 9,000 frames. |

## In play

Point `CYBERWORLD_ROM_DIR` at a directory containing Gregar, the DS
cartridge and one supported BN4 cartridge. Leave Team Colonel outside it.
Run `python3 build.py scenarios --jobs 6`. All 991 scenarios passed. The focused
run of 251 BN5 and launcher cases also passed, including Liberation Missions, Souls, battles,
the Jukebox and the Library. In a separate check, changing the BN5
cartridge on the restart in `xrom-continue/bn5` preserved End Area, the
layer, acts, HP and zenny in both directions.

For mixed play, give the two peers of `online-arena/netbattle` and
`online-week/crew-battle-named` separate folders differing only in BN5.
Confirm their loaded editions in each log. Both passed against the local
server, including a second run with Blue Moon on the DS side and Red Sun
on the GBA side. The [Arena record](../online/arena/what-runs.md) matched in both
run boundaries and bytes, with and without BN4. The Android emulator accepted all three games from
one folder and loaded them again after a restart. The browser refused a
bad digest and retained the two alternate cartridges on reload. A server
needs the new code and digest pair before a DS player can join it. These checks cover
the content Cyberworld Endless uses. They make no claim of identical DS
and GBA audio, or of running the original DS game.
