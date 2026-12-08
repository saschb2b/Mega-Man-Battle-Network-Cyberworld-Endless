---
type: Feature
title: "Zipped ROMs"
description: "A ROM kept in a .zip is read as it is, on the desktops and the consoles that share rom.c: the first .gba among the zip's members (stored or deflated) found from its central directory, its header unpacked alone to tell the game, then the whole ROM unpacked straight from the file by the engine's own DEFLATE decoder; what is refused, what the phones and the browser still ask for, and how it is tested."
tags: [engine, rom, launcher, platforms]
generated: { by: claude-code/claude-opus-5-5, at: 2026-12-08T22:52:33Z }
---

# Zipped ROMs

Players keep their ROMs zipped, as No-Intro's sets and most front ends'
folders have them, and [RecompLauncher](recomplauncher.md)'s standard asks
a GBA game to take "the ROM, or zipped". The game reads a `.zip` wherever
it reads a `.gba`: the ROM folder, the ROMs screen's slots and the file
dropped on its window, Downloads and the front ends' folders the desktops
search, `--rom` and `--xrom`, and the other games' ROMs found beside
BN6's ([Other games' ROMs](../multirom/overview.md)). A `.7z` or `.rar` is
still refused with "zipped: unzip it first".

## How a zip is read

`src/core/rom_file.c` is the one way to a ROM's bytes, a `.gba` or a
`.zip`:

- **The member.** The end of the central directory is found in the
  file's last 64 KB, the directory read, and the first entry whose name
  ends in `.gba` (any case, in any folder) is the ROM. A Mac's
  `__MACOSX/` entries and `._` files are passed over. Its local header
  gives where its bytes begin.
- **What is refused.** An encrypted member, zip64, and any method but
  stored (0) and deflated (8). The ROM is 8 MB, far below what needs
  zip64, and every zip tool deflates by default.
- **The header first.** `rom_file_head` unpacks only the first 0xB0
  bytes, as far as the game code at 0xAC, so a folder of other games'
  zips is passed over as quickly as their `.gba`s. A zip with no `.gba`
  in it (an archive among the downloads) is no near miss: `rom_find`
  says nothing of it.
- **The whole ROM.** `rom_file_read` unpacks the member into the ROM's
  8 MB as it reads the file, 4 KB at a time, so a zip costs no memory
  beyond the ROM's own. The SHA-1 that `rom.c` checks then is the
  unpacked ROM's, so a zip's member is held to the same dump as a `.gba`.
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
beside `.gba` (zenity's and kdialog's filters, Windows' open dialog).

Not yet:

- **The 3DS's** other games' ROMs are looked for by `start_3ds.c`'s own
  scan, which takes `.gba` alone; BN6's ROM in a zip is read there.
- **Android and iOS** check a picked file in `RomLook.java` and
  `ios.m` before the game sees it, and tell a zip to be unzipped.
- **The browser** reads the chosen files on its page, `.gba` alone.

## RecompLauncher

`recomplauncher.json`'s three inputs take `gba` and `zip`. The launcher
reads no game code from a zipped ROM (its scanner's own rule), so a zip
picked there is told by the game at its start, by the SHA-1, as any file.

## Tests

`tests/test_rom_file.c` (in `test_core`, [the tests](../code/tests.md)):
raw DEFLATE's fixed, dynamic and stored blocks, a header's worth unpacked
and no more, a stream cut short and a reserved block type refused, junk
of every length under the sanitizers; zips made by Python's `zipfile`
over made-up bytes, with a deflated `.gba` behind a Mac's `._` file and a
readme, a stored one, none, and one cut short.
