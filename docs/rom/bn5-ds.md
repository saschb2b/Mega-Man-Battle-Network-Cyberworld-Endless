---
type: ROM Map
title: "Double Team DS and the BN5 slot"
description: "Which US Team Colonel data matches Double Team DS directly, where the cartridges differ and what a playable DS source still needs."
tags: [rom, bn5, multirom]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-16T20:06:38Z }
sources:
  - id: ds
    resource: "Mega Man Battle Network 5 Double Team DS (USA), A5TE, SHA-1 251ac54ed93e680a64b2fc51f2b806d6b768acfc"
    title: "The player's DS cartridge"
  - id: colonel
    resource: "Mega Man Battle Network 5 Team Colonel (USA), BRKE, SHA-1 5f472f78d8de2df01d5039e045c043cb40969a39"
    title: "The player's GBA cartridge"
---

# Double Team DS and the BN5 slot

The BN5 slot still needs **Team Colonel (USA) for GBA**. The owner's call
on 16 December 2026 was to offer Double Team DS only when it supplies
[all BN5 content](../multirom/status.md) on its own. No partial mode,
new NetPass stamp or DS-specific save has been added.

## Repeating the comparison

Run `python3 tools/bn5_ds.py DOUBLE.nds COLONEL.gba` with both original
files. The tool checks their sizes and SHA-1s before following any
pointers. It reads them in memory and prints counts. A successful run
means the comparison completed. Gameplay equivalence is still open.

| Data | Result for these two cartridges | How to check |
| --- | --- | --- |
| Identity | 32 MiB, `A5TE` at file offset `0x0C`. The 8 MiB Team Colonel image has no contiguous match. | Search all 32 MiB for the verified GBA file. The four letters `BRKE` elsewhere in the image are insufficient evidence of an embedded cartridge. |
| DS files | 4,053 named files and 4,478 allocation entries. | Read the little-endian header fields in `src/emu/bn5_ds.h`. The filename table pointer at `0x40` gives `0x2C1E00`. Walk the eight-byte directory records from id `0xF000`. The allocation table's offset and size at `0x48` and `0x4C` give `0x2D0200` and `0x8BF0`. Each file id selects an eight-byte start and exclusive end pair. |
| Net maps | All 60 component reads match across 15 maps, counting shared resources once per use. | Follow group `0x90` of [Team Colonel's map and coordinate tables](bn5-world.md). Compare each complete DS file under `data/rom/a/st` with the GBA bytes at the corresponding pointer. DS stage numbers 90 through 94 have 2, 2, 3, 3 and 5 maps respectively. The tool pairs their tile sets, palettes, tile maps and coordinates with GBA slots 0 through 14. |
| Chip art | 244 of 244 icon ranges match in ARM9. 154 of 155 picture ranges and 293 of 294 palette ranges match in the DS card banks. The remaining palette occurs elsewhere. No exact match anywhere for the picture shared by GBA ids 315–317. | Follow all 424 GBA chip records, once per distinct source pointer per field. Compare icons against ARM9 (offset `0x4000`, size `0x160D78`, header fields `0x20` and `0x2C`), pictures and palettes against `data/rom/c/card_pix.bin` and `card_clt.bin`, then search the full image for misses. These matches say nothing about the DS ids or chip effects. |
| Battle routines | Only 5 of 432 distinct Team Colonel ranges match raw bytes anywhere in the DS image. The matches are 18, 30, 484, 22 and 4 bytes long. | Check the GBA CRCs from `xvirus_bn5.c`, `xnavi_bn5.c`, `xchips_bn5.c` and `soulcode_bn5.c`, excluding the BN6 HeatMan control. Search once per distinct range. Overlapping ranges count separately. A short match can be incidental. |
| Music | The file `data/rom/ds/sound_data.sdat` has the SDAT signature and is 4,725,728 bytes long. | Read its allocation entry and signature. The existing [music installer](../multirom/music.md) expects GBA MP2K tracks, voices and samples. No playback conversion has been verified. |

The searches compare the bytes as stored. They do not rule out equivalent
data after decompression, relocation or conversion. Matching the map files
does not exercise the engine's map loader or the battles in those areas.

## What would establish parity

1. Read the DS image directly and verify the same six area sets in the
   running engine, including the backdrops, bystanders and music. Resolve
   the unmatched chip picture and check chip records, text and rewards.
2. Start with one [virus family](virus-families.md), CanGard. Locate both
   ranges its install needs and prove its moves against the GBA reference.
   Repeat for the other families, Navis, chips, Souls and Liberation
   Missions. Include songs and effects in the comparison.
3. With the DS cartridge as the only BN5 input, repeat the gameplay
   scenarios and continue saves across editions in both directions. The
   [Arena's install record](../online/arena/what-runs.md) and starting
   state must agree in a GBA versus DS match. Exercise crew battles too.
4. Only then offer the verified revision in the launchers with its own
   cartridge label, check the low-memory targets, and verify both
   identities give the same server access.
