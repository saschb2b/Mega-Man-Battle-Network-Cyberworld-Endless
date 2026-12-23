---
type: Engine Mechanism
title: "How it is built"
description: "Extra ROMs found by game code and SHA-1 (`src/core/rom.c`), their maps learned and tile sets copied into BN6's free space (BN4's 256-colour ones shown so), areas dressed by `run_dress` or held for review, songs copied by `xsong.c`, and the extra ROMs offered on each platform (BN4's whole since 5 November 2026)."
tags: [multirom, bn5]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-22T23:10:00Z }
---

# How it is built

1. **Extra ROMs** (`src/core/rom.c`, `XR[]`): found in the ROM's folder by
   their header's game code and SHA-1, read and never run
   (`xrom_find`). Each has its layout (`XRomLayout`): its tables, found by
   their structure (`tools/rom_tables.py`) and noted in [ROM data](../rom/overview.md).
   Every edition of BN4 shares one id and one set of area, chip and save
   numbers. The first valid file fills it. `xrom_edition` selects its exact
   code, hash, file name and native layout. For [Blue Moon](../rom/bn4.md#blue-moon),
   `rom_blue_prepare` puts only the shared installers' reads in Red Sun
   coordinates in memory. Desktop imports keep the verified original.
   The browser and phones also keep the original under `bn4bm.gba`.
   The cartridge label is cobalt for Blue Moon and red for Red Sun.
   A Japanese cartridge fills its game's slot the same way. It is laid out
   in memory at the USA edition's addresses before anything reads it
   (`rom_jp_prepare`, BN5's by the DS loader), so nothing below asks for the
   region ([The Japanese cartridges](../rom/japan.md)). `rom_edition` and
   `xrom_edition` say which it was where a name is shown and online.
   An area can still be held alone (`NetAreaDef.held`, the walk's gate), which `run_dress` passes
   over.
2. **A map from any of them** (`area_src_load_x`): the map reader takes
   its maps from the game's ROM; what learns from a map (`tiles_learn.c`,
   `props.c`, `decor.c`, `stairs.c`) works on the decoded map, whichever
   game it came from, and each map keeps where it was read (`AreaSrc.rom`).
3. **Into BN6**: another game's areas (`XRomLayout.areas`, the same
   `NetAreaDef` as BN6's own, numbered after BN6's 19) name the BN6 map
   their layers take over (`over`) and the BN6 area whose layouts and
   furnishings they take (`like`). A layer in another game's tiles copies
   that game's tile set (its two blocks decoded and encoded again, after a
   header of its own) and palette into BN6's in-memory free space
   (`+0x170000`, [Running the game's own logic](../engine/emulation/overview.md)), and the taken-over map's descriptor
   points at them. BN5's tile sets fill the same VRAM as BN6's (their
   first block at 0, the second after it: 31200 bytes against 30496).
   BN4's are 256-colour, to `0xCE00`, which BN6's net leaves room for
   below its chat box's tiles: while a layer in them shows, BG1 and BG2
   are set 256-colour (`netmap_colours`, [BN4 Red Sun's tables](../rom/bn4.md), Net maps in 256 colours).
   The map's backdrop and animations come with them (`xbackdrop_map`):
   the learned map's backdrop (its record, tiles, map and palette) and
   its GFXAnim scripts (colour cycles, the backdrop's turning tiles) are
   copied into `FREE_MAP_BACKDROPS`, and the taken-over map's entries in its
   group's three tables (animation list, backdrop record, scroll
   callbacks) point at them; a layer of BN6's own puts BN6's back. BN4's
   records are 9 words to BN6's 7 (`XRomLayout.bg_words`) and its
   LoadBGAnim is its EnterMapGroup's fifth call, both read so.
4. **Pools by source**: each area, town, song and bystander is an entry
   with the game it came from.
5. **Runs follow the games there**: an area of another game dresses the BN6
   area it is like (`run_dress`): its layouts, guardian and battles are
   that area's, its tiles, name and theme its own. A theme (`xsong`, a song
   in its game's song table) is copied into BN6's free space with what it
   plays on (`src/audio/xsong.c`): its sequence with the pointers moved,
   the voices it selects, their key splits, drum kits and samples, and
   entered in one of BN6's 61 empty song slots, where BN6's own sound
   engine plays it as one of its own (BN5's silently, for
   [the DS's driver](music.md#the-dss-own-sound) to follow); its battles name its game's battle
   themes, copied the same way (`encounter_song`), and its areas' battle
   backgrounds (`encounter_backdrop`). The run's seed picks it,
   with the ROMs present, so nothing is saved (`run_dress`: a coin per
   area, BN5's by the bits 16-30 of one word as ever, BN4's by a second
   word's, BN5's first where both dress one BN6 area, so with all three
   BN4's dresses such an area in a quarter of the runs, and one BN5 has
   none for in half). The [Older nets switch](../game/meta/extras.md)
   is a run choice. It leaves the file requirements in place.
6. **Platforms**. `ROMS_REQUIRED` in `src/core/rom.h` names the slots to
   fill. The launcher, phone
   pickers, PLAY, saved-game Continue and the last check before game
   setup all use the same three bits. A player can supply the files in
   any order. If one goes missing the launcher reopens. On systems with
   no picker, and with explicit paths, startup lists the missing games.
   `launcher_roms.c` gathers a selection or scan before reporting its result.
   The desktop checks each usual folder until all offered slots are full.
   A file pick looks beside it and an explicit folder includes its direct
   subfolders. A copy uses the bytes already checked, under a game-specific
   name with a number on collision. A write failure leaves the ROM usable
   this session and warns the player. A console with several ROM folders
   keeps checking the others for missing games after finding BN6
   (`rom_find_in` on Switch, Vita, PS4, PS5 and PortMaster).
   Phones
   keep copies: Android's `RomLook` (told the codes offered by
   `pick_android.c`) and iOS's `src/core/ios.m` (its table read from the
   layouts: game code, SHA-1, the copy's name), behind the ROMs screen's
   pickers, copy the extra ROMs offered beside BN6's from the folder the
   player chose, and look in it again at each start, so BN5 put there
   later comes in (issue #66). On the desktops, Android and iOS, R on the
   title opens the ROMs screen again to add one (issue #97). The
   browser's play page (`web/play/app.js`) takes BN5's and BN4's files
   beside BN6's, each told by its header's game code and checked by its
   SHA-1, and keeps them in IndexedDB (`rom/bn5ds.nds`, `rom/bn4rs.gba`
   or `rom/bn4bm.gba`). The [browser player](../GUIDE.md#in-a-browser)
   enables Play when all three slots verify. The New 3DS reads both
   additional games, as it has since 0.24.1. See [The 3DS's memory](../engine/emulation/3ds-memory.md)
   for the measured cost.
