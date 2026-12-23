---
title: New 3DS
summary: Cyberworld Endless on a New 3DS, New 3DS XL or New 2DS XL with Luma3DS: a HOME Menu title FBI installs from a QR code, the PET on the bottom screen, the 3D slider's depth, and online play without NetBattles.
categories: Systems
sources: docs/releases/v0.28.0.md, docs/releases/v0.27.0.md, docs/GUIDE.md, 3ds/README.md, docs/code/platforms.md, docs/engine/updates.md, CHANGELOG.md
redirects: 3DS, Nintendo_3DS
image: shots/minimap-second.png
caption: Both screens on the net: the game above, the layer's map below
infobox:
  Kind: Handheld
  File: `cyberworld-endless.cia` (HOME Menu) or `cyberworld-endless.3dsx` (Homebrew Launcher)
  Needs: A New 3DS, New 3DS XL or New 2DS XL with Luma3DS; FBI for the CIA
  ROMs: `sdmc:/3ds/cyberworld-endless/rom/`, or `sdmc:/roms/gba/`, `sdmc:/roms/nds/`, `sdmc:/roms/`, `sdmc:/gba/`, `sdmc:/nds/`
  Saves: `sdmc:/3ds/cyberworld-endless/`
  Online: All but [[NetBattles]]
  Updates: The `.3dsx` installs them itself; the CIA shows a QR code
  Since: {{v|0.4.0}}
---
The **New 3DS** build of Cyberworld Endless runs on a New 3DS, New 3DS XL or New 2DS XL with custom firmware (Luma3DS), as a title on the HOME Menu or from the Homebrew Launcher. The game plays on the top screen and the bottom one is the PET beside it. The older 3DS and 2DS are too slow for it.

## Installing

For the HOME Menu:

1. Open **FBI**, choose **Remote Install**, then **Scan QR Code**.
2. Scan the code on the [download page's 3DS entry](site:download/#3ds). FBI downloads `cyberworld-endless.cia` from the newest release and installs it, with its icon and banner.

Or copy the CIA to the SD card and install it from FBI's SD browser. FBI's Titles list deletes it again.

For the Homebrew Launcher, copy `cyberworld-endless.3dsx` to `sdmc:/3ds/` and start it there. It is the same game, with the same saves.

## ROMs and saves

Put the ROMs in `sdmc:/3ds/cyberworld-endless/rom/`, or leave them where 3DS players keep GBA and DS games: `sdmc:/roms/gba/`, `sdmc:/roms/nds/`, `sdmc:/roms/`, `sdmc:/gba/` or `sdmc:/nds/`. Any file name works. [[Battle_Network_5|BN5 Double Team DS]]'s and [[Battle_Network_4|BN4]]'s (Red Sun or Blue Moon) can be in another of those folders than BN6's. The start takes a few seconds, as the game reads and checks all three.

The [[Saves|saves]], `settings.ini`, `keys.ini` and `log.txt` are in `sdmc:/3ds/cyberworld-endless/`.

## Differences

**The two screens.** The bottom screen is the PET beside the game, framed like BN6's own PET screens, with HP, Zenny and BugFrags. On the net it shows the layer's map, always open; in the folder editor the whole folder; in a battle the chip under the Custom screen's cursor and the fight; in the NaviCustomizer the program under the cursor and what RUN would bring. [[Second_screen]] lists every panel.

**The picture.** It fills the top screen's height at 1.5x, its pixels mixed at their edges. Options' [[Display]] page sets **Scale**: **Integer** shows it sharp at 1x in the middle, **Stretch** over the top screen's whole width.

**3D depth.** With the 3D slider up, the net sinks into the screen: the background far behind, the floor tilted away, MegaMan and the viruses upright at their depth, the HUD and chat boxes at the glass. It is Display's **3D depth** line, on as it comes; off, the slider does nothing. Smooth motion and LCD 3x are not offered on the 3DS.

**Speed.** The game runs at full speed, 60 frames a second. The first NEW GAME boots BN6 once, about 15 seconds of black screen, and a new run's first layer takes about 20 seconds to make ("Building the net..."), as does CONTINUE's.

**Controls.** The 3DS's buttons are the GBA's, with the D-Pad or the Circle Pad. HOME pauses as for any game.

**Online.** The [[Net_Square]], trades and the week's [[DeepNet]] work as everywhere. Fighting and watching NetBattles are unavailable: running a NetBattle's two GBAs takes about 26 ms a frame there, half again what a frame has. The referee still calls the channel's battles to it.

## Notes

- **Updates.** The `.3dsx` updates itself: it downloads the new file beside it, the game ends and puts it in the old one's place, and the Homebrew Launcher comes back to start it again. The CIA shows the release's page as a QR code for a phone's camera, where the new CIA is ([[Updates]]).
- An old 3DS or 2DS is not supported: the GBA core alone takes longer than a frame there.
- The HOME Menu's banner plays a few seconds of the current trailer's music.

## History

- {{v|0.4.0}}: the first 3DS build, a `.3dsx` and a CIA with the download page's QR code.
- {{v|0.10.0}}: the bottom screen is the PET beside the game.
- {{v|0.12.0}}: BN5's ROM is read on the 3DS too.
- {{v|0.13.0}}: the Net Square, without NetBattles.
- {{v|0.20.0}}: BN4's ROM, one of the two extra ROMs at a time.
- {{v|0.22.0}}: 3D depth at full speed; the `.3dsx` updates itself.
- {{v|0.24.1}}: BN5's and BN4's ROMs are read together.
- {{v|0.27.0}}: battles gained perspective, the lower screen gained the isometric map, and layers load faster.
- {{v|0.28.0}}: fixed the depth of enemies and their HP in 3D battles, and pauses on Glitch layers.

## Gallery

![A battle: the Custom screen above, the chip under its cursor below](shots/second-battle.png)
![The folder editor above, the whole folder below](shots/second-folder.png)
![The NaviCustomizer above, the program under the cursor below](shots/second-navicust.png)
![The title with BN5's and BN4's ROMs found](shots/3ds-both-roms.png)
