---
title: PSP
summary: Cyberworld Endless on a PSP-2000 or later with custom firmware: all three ROMs, offline play and the gpSP core.
categories: Systems
sources: docs/GUIDE.md, psp/README.md, docs/code/platforms.md, docs/engine/emulation/psp-and-ds.md, docs/engine/updates.md
redirects: PlayStation_Portable
image: shots/psp-title.png
caption: The title at the PSP's 480x272
infobox:
  Kind: Handheld
  File: `cyberworld-endless-psp.zip`
  Needs: A PSP-2000, PSP-3000, PSP Go or PSP Street with custom firmware (6.61 PRO or ARK-4)
  ROMs: `PSP/GAME/cyberworld-endless/rom/`, or `ms0:/ROMS/GBA`, `ms0:/ROMS`, `ms0:/PSP/GAME/gpSP`
  Saves: Beside the EBOOT, in `PSP/GAME/cyberworld-endless/`
  Online: None
  Updates: By hand: the new zip over the old folder
  Since: {{v|0.22.0}}
---
The **PSP** build of Cyberworld Endless runs on a PSP-2000, PSP-3000, PSP Go or PSP Street with custom firmware (6.61 PRO or ARK-4). It plays offline on the gpSP core and needs the same three [[ROMs]] as every other system.

## Installing

1. Unpack `cyberworld-endless-psp.zip` from the [download page](site:download/) onto the memory stick's root. The game lands in `PSP/GAME/cyberworld-endless/` (on a PSP Go's own memory, `ef0:/PSP/GAME/`).
2. Put all three ROMs (Gregar, Double Team DS and either Red Sun or Blue Moon) in `PSP/GAME/cyberworld-endless/rom/`.
3. Start it from the XMB, under Game, Memory Stick.

## ROMs and saves

The ROMs can also stay where PSP players keep GBA games: `ms0:/ROMS/GBA`, `ms0:/ROMS` or `ms0:/PSP/GAME/gpSP`. Any file name works.

The [[Saves|saves]], `settings.ini`, `keys.ini` and `log.txt` are beside the EBOOT.

## Differences

![A layer on the PSP](shots/psp-layer.png)

**Offline.** No online play: no [[Net_Square]], [[NetBattles]], trades, [[DeepNet]] or cloud saves. A save still moves to and from another system as a file ([[Saves]]).

**Not on a PSP either:** the [[Anonymous_statistics|anonymous statistics]] (it never asks), the [[Second_screen|second screen]], rumble and Depth lighting.

**The picture.** The PSP's 480x272 screen holds the GBA's 240x160 once whole, so the game fills the screen smoothly instead.

**Controls.** Cross is the GBA's A and Circle its B, with L and R, START and SELECT, and the D-pad or the analog nub. Options' [[Controls]] moves them.

HOME's Exit Game ends the game at once, so a run goes on from its last checkpoint (a layer's start, a guardian arena's door).

## Notes

- **Another core.** mGBA's interpreter takes 19 to 25 ms of the PSP's 16.7 ms frame; gpSP's dynarec, written for the PSP's CPU, takes about 7. So the PSP's build runs BN6 on gpSP. gpSP is GPL-2.0, which makes this build GPL: its zip carries the licenses and a `SOURCE.txt` that says where the source is.
- **Updates.** The PSP does not look for a new version. A new release is the new zip unpacked over the old folder; the saves beside the EBOOT stay.
- A PSP-1000 has 32 MB of memory, not the 64 the game needs, and is not supported.
- The build has been played in PPSSPP, not yet on a PSP. Reports are welcome ([[Reporting_bugs]]).

## History

- {{v|0.22.0}}: the first PSP build.
- {{v|0.30.0}}: all three games fit its memory, a new area takes about 12 seconds, CONTINUE no longer closes the game, and prompts say Start and Select instead of Options and Share.
