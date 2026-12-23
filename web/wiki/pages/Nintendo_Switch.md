---
title: Nintendo Switch
summary: Cyberworld Endless on a Switch with Atmosphère: a .nro started from the Homebrew Menu, online with NetBattles, and updates it installs itself.
categories: Systems
sources: docs/GUIDE.md, switch/README.md, docs/code/platforms.md, docs/engine/updates.md
redirects: Switch
image: shots/download-switch.png
caption: The download page's entry for the Switch
infobox:
  Kind: Handheld and console
  File: `cyberworld-endless.nro`
  Needs: Custom firmware (Atmosphère)
  ROMs: `sdmc:/switch/cyberworld-endless/rom/`, or `sdmc:/roms/gba/`, `sdmc:/roms/nds/`, `sdmc:/roms/`, `sdmc:/gba/`, `sdmc:/nds/`
  Saves: `sdmc:/switch/cyberworld-endless/`
  Online: All of it
  Updates: Installs them itself
  Since: {{v|0.18.0}}
---
The **Nintendo Switch** build of Cyberworld Endless is a `.nro` for the Homebrew Menu of a Switch with custom firmware (Atmosphère). It is the same game as on every other system, online with [[NetBattles]] included.

## Installing

1. Copy `cyberworld-endless.nro` from the [download page](site:download/) into `sdmc:/switch/cyberworld-endless/` on the SD card.
2. Put the ROMs in `sdmc:/switch/cyberworld-endless/rom/`.
3. Open the Homebrew Menu by holding R while starting a game, and start **Cyberworld Endless** there.

Opened that way, the game has a title's whole memory. Opened from the Album, the Menu runs it as an applet, with less; `log.txt`'s first line says which, and how much it had.

## ROMs and saves

The ROMs can also stay where Switch players keep GBA and DS games: `sdmc:/roms/gba/`, `sdmc:/roms/nds/`, `sdmc:/roms/`, `sdmc:/gba/` or `sdmc:/nds/`. Any file name works. [[Battle_Network_5|BN5 Double Team DS]]'s and [[Battle_Network_4|BN4]]'s (Red Sun or Blue Moon) can be in another of those folders than BN6's.

The [[Saves|saves]], `settings.ini`, `keys.ini` and `log.txt` are in `sdmc:/switch/cyberworld-endless/`.

## Differences

The GBA's buttons are on the Switch's buttons of the same names: A, B, L and R, Plus for START and Minus for SELECT, with the D-pad or the left stick. Options' [[Controls]] moves them.

HOME closes the game as any homebrew, and a run is kept where MegaMan stands.

Online play goes over the console's own Wi-Fi: the gate in [[Lan's_HP]], the [[Net_Square]], NetBattles, trades and the [[DeepNet]].

## Notes

- **Updates.** **Update now** downloads the new `.nro` beside the old one; the game ends, puts it in the old file's place and has the Homebrew Menu start it again. The saves stay as they are ([[Updates]]).
- Homebrew is the only way onto a Switch: a game that runs and patches another game's ROM cannot be a signed title.

## History

- {{v|0.18.0}}: the first Switch build.
- {{v|0.21.2}}: a crash as a run started, fixed.
- {{v|0.22.0}}: the `.nro` updates itself.
