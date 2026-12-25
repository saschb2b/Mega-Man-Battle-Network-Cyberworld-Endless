---
title: PS5
summary: Cyberworld Endless on a jailbroken PS5: a native app from Prospero Store, or its folder copied into /data/homebrew/, online with NetBattles.
categories: Systems
sources: docs/GUIDE.md, ps5/README.md, docs/code/platforms.md, docs/engine/updates.md
redirects: PlayStation_5
image: shots/download-ps5.png
caption: The download page's entry for the PS5
infobox:
  Kind: Console
  File: `cyberworld-endless-ps5.zip`, or from Prospero Store
  Needs: A jailbroken PS5 with ShadowMountPlus
  ROMs: `/data/cyberworld-endless/rom/`, or a USB drive (`roms/gba/`, `roms/nds/`, `gba/`, `nds/` or its top)
  Saves: `/data/cyberworld-endless/`
  Online: All of it
  Updates: Names Prospero Store, which lists the new version
  Since: {{v|0.18.0}}
---
The **PS5** build of Cyberworld Endless is a native PS5 app for a jailbroken PS5: an app folder, `CWEN00001/`, which Prospero Store installs or which is copied by hand. A PS5 whose etaHEN installs PS4 packages can take the [[PS4]]'s package instead.

## Installing

From Prospero Store, the PS5's homebrew store: install **Cyberworld Endless** there.

By hand:

1. Unzip `cyberworld-endless-ps5.zip` from the [download page](site:download/).
2. Copy its `CWEN00001/` folder into `/data/homebrew/` over FTP. ShadowMountPlus registers it as a title.
3. Put the ROMs in `/data/cyberworld-endless/rom/`.
4. Start the game from its tile.

## ROMs and saves

The ROMs go where the PS4's do: `/data/cyberworld-endless/rom/`, or a USB drive, in `roms/gba/` and `roms/nds/`, in `gba/` and `nds/` or at the drive's top. Any file name works. [[Battle_Network_5|BN5 Double Team DS]]'s and [[Battle_Network_4|BN4]]'s (Red Sun or Blue Moon) can be in another of those folders than BN6's.

The [[Saves|saves]], `settings.ini`, `keys.ini` and `log.txt` are in `/data/cyberworld-endless/`, outside the app's folder, so an update keeps them. The PS4's build keeps its own there too.

## Differences

Cross is the GBA's A and Circle its B. The touchpad's press is SELECT, BN6's map: the Create button is the PS5's own, for its screenshots. Options' [[Controls]] moves the rest.

Online play is as on every system: the gate in [[Lan's_HP]], the [[Net_Square]], [[NetBattles]], trades and the [[DeepNet]]. The [[Anonymous_statistics|anonymous statistics]] are asked for as elsewhere.

## Notes

- **Updates.** The title says when a new version is out, and Options' line names Prospero Store, whose listing follows the releases, and the releases page. An update put over the folder by hand keeps the saves ([[Updates]]).
- Homebrew is the only way onto a PS5: a game that runs and patches another game's ROM cannot be a signed title.

## History

- {{v|0.18.0}}: the first PS5 build.
- {{v|0.18.1}}: the app starts, where 0.18.0's was refused at launch, and goes online.
- {{v|0.30.0}}: LCD 3x and Depth lighting run at full speed.
