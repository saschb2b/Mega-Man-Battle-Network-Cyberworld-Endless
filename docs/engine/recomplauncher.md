---
type: Feature
title: "RecompLauncher"
description: "How RecompLauncher sets the game up and starts it from recomplauncher.json at the top of each desktop release: the player's BN6 ROM (and BN5's and BN4's, optional) checked by game code and CRC32 and passed as --rom and --xrom, the data folder as {data}, Options' display, sound and fast forward on the launcher's page, the saves it backs up, and what the game leaves to the launcher when RECOMPLAUNCHER=1 (its own updates, the ROMs screen, the menu entry and Steam offer)."
tags: [engine, platforms, launcher, release]
generated: { by: claude-code/claude-opus-5-5, at: 2026-12-08T22:52:33Z }
---

# RecompLauncher

[RecompLauncher](https://recomplauncher.com) installs, updates and starts
PC recomps and ports from their GitHub releases; Cyberworld Endless is
listed there as `mega-man-battle-network-cyberworld-endless`. What the
launcher does with the game comes from one file, `recomplauncher.json` at
the repository's root, which `build.py` copies to the top of every
desktop release (RecompLauncher's own guide:
https://github.com/elripalda/RecompLauncher/blob/main/docs/DEVELOPERS.md).
The schema it is checked against is
https://recomplauncher.com/schema/recomplauncher.json.

## What the player gets

The launcher's Easy Setup asks for the player's ROM and sets the game up:

| Input | Role | Checked by |
| --- | --- | --- |
| `game`: Battle Network 6: Cybeast Gregar (USA), `.gba` or `.zip` | the game | game code `BR5E` at `0xAC`, and the dump's size and CRC32 for the verified badge |
| `bn5`: Battle Network 5: Team Colonel (USA), `.gba` or `.zip` | optional add-on | game code `BRKE`, size and CRC32 |
| `bn4`: Battle Network 4: Red Sun or Blue Moon (USA), `.gba` or `.zip` | optional add-on | `B4WE` (CRC32 `2120695c`) or `B4BE` (`758a46e9`), 8 MiB |

The CRC32s were computed from the copies whose SHA-1 is the one
`src/core/rom.c` pins for each game, so they name the same dumps the game
itself accepts (`ROM_BN6_GREGAR_US`, `XROM_BN5_COLONEL_US`,
`XROM_BN4_RED_SUN_US`). BN5 and BN4 are asked for as add-ons (`"role":
"dlc"`): the launcher's roles have none closer for another game's ROM
that lends a run its areas ([Other games' ROMs](../multirom/overview.md)).

A zipped ROM is taken as well ([Zipped ROMs](zipped-roms.md)); the
launcher reads no game code from inside a zip, and the game checks its
SHA-1 at the start as for any file.

Play then starts:

```
cyberworld-endless --data-dir {data} --rom=BN6 --xrom=BN5 --xrom=BN4
```

each `--xrom` left out where the player picked no file. `{data}` is
`recompdata` in the game's folder, which the launcher backs up, moves and
keeps through updates; the game writes its saves, `settings.ini` and
everything else there, as with any `--data-dir`. The launcher's page shows
the game's Display and Audio lines and Fast forward from `settings.ini`
(the same keys Options writes, [The GBA's screen](lcd.md) and
[The sound out](sound-out.md)), backs up `savedata/` (the files
[Portable saves](saves.md) carries, What travels), and has a button
opening it. `network.ini`'s local secret is left out of the backups,
which can go to the launcher's cloud: it never leaves the device.

## The game's side

- **`--rom FILE` and `--xrom FILE`** (`src/core/main.c`, `rom_given`):
  BN6's file is read as a `--rom-dir` folder's would be (the other games'
  ROMs beside it read with it), then each `--xrom` (one a game, up to
  four), then the other games' ROMs in the data folder's `rom/`, where the
  title's ROMs screen keeps what the player adds there. `--rom=FILE` and
  `--xrom=FILE` work in one argument too, as the launcher passes an
  optional file. A wrong file says why, as a wrong one in a folder does.
  Neither marks a start as a developer's.
- **The ROMs screen** does not open by itself where `--rom` gave the ROM,
  as with `--rom-dir`: the launcher has asked for it already. The title's
  ROMs entry still opens it.
- **Under `RECOMPLAUNCHER=1`**, which the launcher sets for every game it
  starts: the game neither looks for nor offers an update
  (`src/update/update.c`, settle: its way is none, so Options has no
  Updates line), since the launcher installs every release over the
  game's folder and a copy that replaced itself would break its version
  tracking ([The game's own updates](updates.md)); no menu entry and no
  Steam offer (`desktop_start`); and `RECOMPLAUNCHER_MODE=bigpicture`
  counts as a big screen, so the game starts filling it, unless
  `settings.ini` keeps the player's own choice.

Without the new arguments and the launcher's environment, the game starts
as it always did.

## The release

`build.py` puts `recomplauncher.json` at the top of the Windows zip and
the Linux tar.gz (inside their one top folder, which the launcher
unwraps), at the AppImage's root (the launcher reads it there and runs
the AppImage unpacked, its `AppRun` with `APPDIR` set and `APPIMAGE` not),
and beside the app in `cyberworld-endless-macos.zip`, made with the .dmg
for the launcher, which installs a zip and not a disk image.
`start.program` names each system's program, the first that exists run:
`cyberworld-endless.exe`, `Cyberworld Endless.app`, the AppImage, the
tar.gz's `cyberworld-endless`. `system` gives the oldest each runs on:
Windows 10, glibc 2.34, macOS 11.

## Checked, and not

Checked on Linux with the host build: a plain start unchanged; a start
as the launcher makes it (`RECOMPLAUNCHER=1`, `--data-dir`, `--rom=`,
both `--xrom=`) reading all three ROMs and reaching the title, the
updater standing down; BN5's file given as `--rom` refused with its
reason. The file was validated against the schema. Not tried: the
launcher itself, the Windows and macOS builds under it, and the macOS zip
(built on a Mac only, CI's job).

A player who played through RecompLauncher before this release kept the
data in the system's usual folder (`~/.local/share/cyberworld-endless/`
on Linux, `%LOCALAPPDATA%` on Windows: the [player's guide](../GUIDE.md));
under the launcher the game now keeps it in `{data}`, and the CHANGELOG
tells them how to bring their progress over through SAVES.
