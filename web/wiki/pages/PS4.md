---
title: PS4
summary: Cyberworld Endless on a PS4 with GoldHEN: a package its Package Installer takes, the ROMs on the internal drive or a USB drive, online with NetBattles.
categories: Systems
sources: docs/GUIDE.md, ps4/README.md, docs/code/platforms.md, docs/engine/updates.md
redirects: PlayStation_4
image: shots/download-ps4.png
caption: The download page's entry for the PS4
infobox:
  Kind: Console
  File: `cyberworld-endless.pkg`
  Needs: A PS4 with GoldHEN
  ROMs: `/data/cyberworld-endless/rom/`, or a USB drive (`roms/gba/`, `roms/nds/`, `gba/`, `nds/` or its top)
  Saves: `/data/cyberworld-endless/`
  Online: All of it
  Updates: By hand: the new package
  Since: {{v|0.18.0}}
---
The **PS4** build of Cyberworld Endless is a package for a PS4 with GoldHEN, installed from its Package Installer, with its tile on the home screen. A jailbroken [[PS5]] that installs PS4 packages (etaHEN) takes the same file, though the PS5 has a build of its own.

## Installing

1. Copy `cyberworld-endless.pkg` from the [download page](site:download/) to a USB drive, or send it over the network.
2. Install it from GoldHEN's Package Installer (on a PS5, from etaHEN's).
3. Put the ROMs in `/data/cyberworld-endless/rom/` on the internal drive, which GoldHEN's FTP reaches.
4. Start the game from its tile.

## ROMs and saves

The ROMs can also stay on a USB drive: in `roms/gba/` and `roms/nds/`, in `gba/` and `nds/` or at the drive's top (`/mnt/usb0/`). Any file name works. [[Battle_Network_5|BN5 Double Team DS]]'s and [[Battle_Network_4|BN4]]'s (Red Sun or Blue Moon) can be in another of those folders than BN6's.

The [[Saves|saves]], `settings.ini`, `keys.ini` and `log.txt` are in `/data/cyberworld-endless/`.

## Differences

Cross is the GBA's A and Circle its B, with L1 and R1, OPTIONS for START, and the D-pad or the left stick. Options' [[Controls]] moves them and sets SELECT.

Closing the game from the home screen ends it at once, so a run goes on from its last checkpoint.

Online play is as on every system: the gate in [[Lan's_HP]], the [[Net_Square]], [[NetBattles]], trades and the [[DeepNet]]. The [[Anonymous_statistics|anonymous statistics]] are not sent from this build, and it never asks.

## Notes

- **Updates.** The PS4's build does not look for a new version: it has no way to ask. A new release is the new package installed over the old one; the saves in `/data/cyberworld-endless/` stay ([[Updates]]).
- Homebrew is the only way onto a PS4: a game that runs and patches another game's ROM cannot be a signed title.

## History

- {{v|0.18.0}}: the first PS4 build.
