---
title: ROMs
summary: The ROM files Cyberworld Endless takes (Battle Network 6 Cybeast Gregar, and optionally Battle Network 5 Team Colonel or Double Team DS and Battle Network 4 Red Sun or Blue Moon, all USA), their SHA-1s, what the game refuses and why, and why no game is included.
categories: Setup
sources: docs/releases/v0.27.0.md, docs/GUIDE.md, docs/game/fidelity.md, docs/multirom/index.md, src/core/rom.c, src/launcher/launcher_text.c, web/play/index.html
redirects: ROM
hatnote: For the screen that takes the files, see [[ROMs_screen]]. For what the two optional games add to a run, see [[Battle_Network_5]] and [[Battle_Network_4]].
image: shots/launcher-bn4-line.png
caption: BN6 and BN5 in their slots, BN4's still open
infobox:
  Needed: *Mega Man Battle Network 6: Cybeast Gregar* (USA)
  Optional: *Battle Network 5: Team Colonel or Double Team DS* (USA), *Battle Network 4: Red Sun or Blue Moon* (USA)
  Format: Unmodified `.gba` (8 MiB) or `.nds` (32 MiB)
  Checked by: SHA-1
  Included: None: the player's own
---
**ROMs** are the game files Cyberworld Endless runs from. It needs one, *Mega Man Battle Network 6: Cybeast Gregar* (USA), as an unmodified `.gba` file dumped from the player's own cartridge, and takes two more if they are there: *Battle Network 5: Team Colonel or Double Team DS* (USA) and *Battle Network 4: Red Sun or Blue Moon* (USA). No download and no page of the project contains one.

## The files

| Game | Needed | Game code | SHA-1 |
| --- | --- | --- | --- |
| *Mega Man Battle Network 6: Cybeast Gregar* (USA) | Yes | `BR5E` | `89fe0bac4fd3d2ab1d2ca35e87ef8b1294a84cd6` |
| *Mega Man Battle Network 5: Team Colonel* (USA) | No | `BRKE` | `5f472f78d8de2df01d5039e045c043cb40969a39` |
| *Mega Man Battle Network 5: Double Team DS* (USA) | No | `A5TE` | `251ac54ed93e680a64b2fc51f2b806d6b768acfc` |
| *Mega Man Battle Network 4: Red Sun* (USA) | No | `B4WE` | `a97e96a7da03abd70f7953328e511b9fa29179f1` |
| *Mega Man Battle Network 4: Blue Moon* (USA) | No | `B4BE` | `5e017c803ddc768efb8010314b46bc17e9757f71` |

The file's name does not matter: the game reads the game code in the file's header, then the whole file's SHA-1, and takes it only where both are right. Each GBA file is 8 MiB. Double Team DS is 32 MiB.

A PC, a Mac, the browser, PortMaster handhelds and consoles can read one game per .zip. The Android and iOS apps need the extracted .gba or .nds.

The optional ROMs can go beside BN6 or in other folders the game checks. When one is found, that game's areas, viruses, chips and Navis join the [[Run|runs]], fought in BN6's engine, and a note in the title's top right corner says "BN5 found" or "BN4 found" as the game starts. One added later is found at the next start.

## What is refused

The game explains why it refused a file. Nothing else happens: no file of the player's is changed.

| The file is | The game says |
| --- | --- |
| The other version (Cybeast Falzar, Team ProtoMan) | Its name, and which one works: "BN6 Cybeast Falzar, not Gregar" |
| Another region's (Europe's, or Japan's ロックマンエグゼ) | Its name, and "not the USA version" |
| The right game, but patched, trimmed or a bad dump | "changed: patched, trimmed or a bad dump" |
| A .zip in the Android or iOS picker, a browser ZIP over 40 MiB, or a .7z or .rar anywhere | Extract the ROM first |
| Wrong file size | Check for an unmodified 8 MiB GBA or 32 MiB DS cartridge |
| Another GBA game | "not a supported ROM", with its game code |

Cybeast Falzar, other regions and the Legacy Collection's version do not work yet. The reason is the same for all of them: the engine reads BN6's data and calls its code at addresses it has located in one version of one game, and every other version has them elsewhere. A patched file fails for the same reason, whatever the patch does.

## Where the file goes

On a PC, a Mac, an Android device, an iPhone or an iPad the [[ROMs_screen|ROMs screen]] takes files or folders. A desktop also accepts drops on the window. It also looks by itself in Downloads and in EmuDeck's and RetroDECK's folders. In the [[Browser|browser]] the player's page has the same three slots.

On a handheld or a console the file goes into the game's own `rom` folder, or stays where GBA games are kept on the card: [[Installation]] names the folders for each system.

## Why no game is included

Because the ROM is the game. BN6's battles, chips, viruses, PET, shops and music all run from it on an embedded mGBA core; Cyberworld Endless builds the net around them and keeps the run going. No download and no page holds Capcom's data, so without the ROM there is no game. It is an unofficial fan project, not affiliated with or endorsed by Capcom. [[Fidelity]] goes through whose each part is.

## What happens to the file

The game reads the file and never writes it. What it changes, it changes in its copy in memory.

The browser does not upload it. The player's page checks each file, BN6's, and BN5's and BN4's if they are added, and keeps them, with the saves, in the browser's own storage (IndexedDB) on the device. The next visit starts straight away, and **Forget all** in its menu removes them.

Nothing else carries a ROM away either. A save file holds none ([[Saves]]), and the [[Anonymous_statistics|anonymous statistics]] send neither the ROMs nor their hashes.

## History

- {{v|0.1.0}}: Cybeast Gregar (USA).
- {{v|0.6.0}}: Battle Network 5: Team Colonel (USA), optional.
- {{v|0.11.0}}: the ROMs screen takes the files on a PC, a Mac and a phone.
- {{v|0.20.0}}: Battle Network 4: Red Sun (USA), optional.
- {{v|0.24.1}}: the New 3DS reads both optional ROMs; before, one of them.
- {{v|0.27.0}}: the desktop, PortMaster handhelds and consoles can read .gba files inside .zip archives.
- {{v|0.29.0}}: The browser reads ZIPs. On New 3DS the extra ROMs can stay zipped too.

## See also

- [[Troubleshooting]], for a ROM the game does not find or take
- [[Engine]], for how the game is driven from the ROM
