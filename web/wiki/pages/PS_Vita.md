---
title: PS Vita
summary: Cyberworld Endless on a PlayStation Vita or PlayStation TV with HENkaku or h-encore: a .vpk VitaShell installs, with its bubble, online with NetBattles.
categories: Systems
sources: docs/GUIDE.md, vita/README.md, docs/code/platforms.md, docs/engine/updates.md
redirects: Vita, PlayStation_Vita
image: shots/download-vita.png
caption: The download page's entry for the PS Vita
infobox:
  Kind: Handheld
  File: `cyberworld-endless.vpk`
  Needs: Custom firmware (HENkaku or h-encore) and VitaShell
  ROMs: `ux0:data/cyberworld-endless/rom/`, or `ux0:roms/gba/`, `ux0:roms/nds/`, `ux0:roms/`, `ux0:data/gba/`
  Saves: `ux0:data/cyberworld-endless/`
  Online: All of it
  Updates: Shows a QR code to the release
  Since: {{v|0.18.0}}
---
The **PS Vita** build of Cyberworld Endless is a `.vpk` for a PlayStation Vita or PlayStation TV with custom firmware (HENkaku or h-encore). VitaShell installs it, and the game gets its bubble and LiveArea on the home screen.

## Installing

1. Copy `cyberworld-endless.vpk` from the [download page](site:download/) to the memory card.
2. Install it from VitaShell (Cross on the file).
3. Put the ROMs in `ux0:data/cyberworld-endless/rom/`.
4. Start the game from its bubble.

## ROMs and saves

The ROMs can also stay where Vita players keep GBA and DS games: `ux0:roms/gba/`, `ux0:roms/nds/`, `ux0:roms/` or `ux0:data/gba/`. Any file name works. [[Battle_Network_5|BN5 Double Team DS]]'s and [[Battle_Network_4|BN4]]'s (Red Sun or Blue Moon) can be in another of those folders than BN6's.

The [[Saves|saves]], `settings.ini`, `keys.ini` and `log.txt` are in `ux0:data/cyberworld-endless/`.

## Differences

Cross is the GBA's A and Circle its B, with L and R, START and SELECT, and the D-pad or the left stick. Options' [[Controls]] moves them. A touch on the front screen shows the touch controls, as on a phone.

Closing the game from the LiveArea ends it at once, as it does every Vita game. The run then goes on from its last checkpoint (a layer's start, a guardian arena's door), not from where MegaMan stood.

Depth lighting is not offered on the Vita ([[Display]]), and the Vita has no rumble motor.

Online play goes over the Vita's Wi-Fi: the gate in [[Lan's_HP]], the [[Net_Square]], [[NetBattles]], trades and the [[DeepNet]].

## Notes

- **Updates.** The title says when a new version is out, and the update box's **QR code** shows the release's page as a code for a phone's camera. The new VPK is installed from VitaShell over the old one, and the saves are kept ([[Updates]]).
- Homebrew is the only way onto a Vita: a game that runs and patches another game's ROM cannot be a signed title.

## History

- {{v|0.18.0}}: the first PS Vita build.
- {{v|0.24.1}}: a slowdown since 0.24.0 on the Vita, fixed.
