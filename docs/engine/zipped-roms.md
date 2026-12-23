---
type: Feature
title: "Zipped ROMs"
description: "How the engine reads the first .gba or .nds from a ZIP, which systems accept it, how the browser checks it and when a player needs to extract it first."
tags: [engine, rom, launcher, platforms]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-23T06:30:00Z }
---

# Zipped ROMs

Players keep their ROMs zipped, as No-Intro's sets and most front ends'
folders have them, and [RecompLauncher](recomplauncher.md)'s standard asks
a GBA game to take "the ROM, or zipped". The game reads a `.zip` wherever
it reads a `.gba` or `.nds`: the ROM folder, the ROMs screen's slots and the file
dropped on its window, Downloads and the front ends' folders the desktops
search, `--rom` and `--xrom`, and the other games' ROMs found beside
BN6's ([Other games' ROMs](../multirom/overview.md)). A `.7z` or `.rar` is
refused with a request to extract the ROM first.

## How a zip is read

`src/core/rom_file.c` is the one way to a ROM's bytes, a `.gba`, `.nds` or a
`.zip`:

- **The member.** The end of the central directory is found in the
  file's last 64 KB, the directory read, and the first entry whose name
  ends in `.gba` or `.nds` (any case, in any folder) is the ROM. A Mac's
  `__MACOSX/` entries and `._` files are passed over. Its local header
  gives where its bytes begin.
- **What is refused.** An encrypted member, zip64, and any method but
  stored (0) and deflated (8). Each ROM is at most 32 MiB, far below what needs
  zip64, and every zip tool deflates by default.
- **The header first.** `rom_file_head` unpacks only the first 0xB0
  bytes, as far as the game code at 0xAC for GBA or 0x0C for DS, so a folder of other games'
  zips is passed over as quickly as their `.gba`s. A zip with no `.gba` or `.nds`
  in it (an archive among the downloads) is no near miss: `rom_find`
  says nothing of it.
- **The whole ROM.** `rom_file_read` unpacks a GBA member into its
  ROM buffer. [Double Team DS](../rom/bn5-ds.md) goes through
  `rom_file_chunks`. Loose files and stored and deflated members feed
  the same digest and data preparation in 32 KiB chunks. The last 32 KiB
  of output are also DEFLATE's history, so a ZIP needs no second 32 MiB
  buffer. The SHA-1 check covers the same uncompressed bytes either way.
  A start that has checked the cartridge before asks for [some of the
  chunks](../rom/bn5-ds.md#preparing-the-bn5-input): a loose or stored
  file's others are passed over unread, a deflated one's are unpacked and
  not looked at.
  The zip's CRC32 is not checked: the SHA-1 says more.

`src/core/inflate.c` is DEFLATE (RFC 1951) after the shape of Mark
Adler's puff: canonical Huffman tables decoded a bit at a time, the three
kinds of block. mGBA is built without its dependencies
(`-DDISABLE_DEPS=ON`) and only the Switch and the 3DS link zlib, so a
decoder of the game's own keeps zlib out of every build. It is slower than
zlib's, a fraction of a second for a ROM on a PC, once at a start.

## Where it holds

The desktops (Linux, Windows, macOS), PortMaster, the Switch, the Vita, the
PSP, the PS4 and the PS5 all find their ROM through `rom.c`, so a zip in
their ROM folder works there. The desktops' file choosers show `.zip`
beside `.gba` and `.nds` (zenity's and kdialog's filters, Windows' open dialog).

The New 3DS checks zipped extra ROMs with the same reader as BN6 in
`start_3ds.c`, keeping its own order for loading them.

The [browser player](../GUIDE.md#in-a-browser) stages one ZIP at a time
in temporary memory. `cw_rom_unpack` in `src/core/rom.c` reads the first
`.gba` or `.nds` and the page checks it as it would a loose file. The temporary
files go away after each attempt. Only the checked ROM goes to IndexedDB.
For archives over 40 MiB the page asks for an extracted file to limit
memory use. Where Web Crypto is unavailable the engine computes the SHA-1.

The Android and iOS pickers still ask for extracted `.gba` or `.nds` files.
`RomLook.java` and `ios.m` check a picked file before the game sees it.

## RecompLauncher

`recomplauncher.json`'s inputs for BN6 and BN4 take `gba` and `zip`, BN5's `nds` and `zip`. The launcher
reads no game code from a zipped ROM (its scanner's own rule), so a zip
picked there is told by the game at its start, by the SHA-1, as any file.

## Tests

`tests/test_rom_file.c` (in `test_core`, [the tests](../code/tests.md)):
raw DEFLATE's fixed, dynamic and stored blocks, a header's worth unpacked
and no more, a stream cut short and a reserved block type refused, junk
of every length under the sanitizers; zips made by Python's `zipfile`
over made-up bytes, with a deflated `.gba` behind a Mac's `._` file and a
readme, stored GBA and DS members, none, and one cut short. A repeated
pattern checks back-references across two output windows and a short tail.
