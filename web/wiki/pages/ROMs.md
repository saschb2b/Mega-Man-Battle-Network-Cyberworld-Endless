---
title: ROMs
summary: The ROM files Cyberworld Endless takes (Battle Network 6 Cybeast Gregar, Battle Network 5 Double Team DS and Battle Network 4 Red Sun or Blue Moon, from the USA or Japan), their SHA-1s, what the game refuses and why, and why no game is included.
categories: Setup
sources: docs/releases/v0.27.0.md, docs/GUIDE.md, docs/game/fidelity.md, docs/multirom/index.md, src/core/rom.c, src/launcher/launcher_text.c, web/play/index.html
redirects: ROM
hatnote: For the screen that takes the files, see [[ROMs_screen]]. For what BN5 and BN4 add to a run, see [[Battle_Network_5]] and [[Battle_Network_4]].
image: shots/launcher-bn4-line.png
caption: BN6 and BN5 in their slots, BN4's still open
infobox:
  Needed: *Mega Man Battle Network 6: Cybeast Gregar*
  Also required: *Battle Network 5: Double Team DS*, *Battle Network 4: Red Sun or Blue Moon*
  Regions: USA or Japan, in any mix
  Format: Unmodified `.gba` (8 MiB) or `.nds` (32 MiB)
  Checked by: SHA-1
  Included: None: the player's own
---
**ROMs** are the game files Cyberworld Endless runs from. Bring unmodified dumps of BN6 Cybeast Gregar, BN5 Double Team DS and either BN4 Red Sun or Blue Moon. Each can be the USA or the Japanese release. No download or page includes ROMs.

## The files

One file for each of the three games:

| Game | Release | Game code | SHA-1 |
| --- | --- | --- | --- |
| BN6 | *Mega Man Battle Network 6: Cybeast Gregar* (USA) | `BR5E` | `89fe0bac4fd3d2ab1d2ca35e87ef8b1294a84cd6` |
| BN6 | *Rockman EXE 6: Dennoujuu Gregar* (Japan) | `BR5J` | `48472efa4657db47cd3b6d146d9fe9fe730c4439` |
| BN5 | *Mega Man Battle Network 5: Double Team DS* (USA) | `A5TE` | `251ac54ed93e680a64b2fc51f2b806d6b768acfc` |
| BN5 | *Rockman EXE 5 DS: Twin Leaders* (Japan) | `A5TJ` | `91c0e8cbab2b1887e73f9f0275514965f51f29b8` |
| BN4 | *Mega Man Battle Network 4: Red Sun* (USA) | `B4WE` | `a97e96a7da03abd70f7953328e511b9fa29179f1` |
| BN4 | *Mega Man Battle Network 4: Blue Moon* (USA) | `B4BE` | `5e017c803ddc768efb8010314b46bc17e9757f71` |
| BN4 | *Rockman EXE 4: Tournament Red Sun* (Japan) | `B4WJ` | `7efe1b77c39b58e1400af5392bec313003fa7861` |
| BN4 | *Rockman EXE 4: Tournament Blue Moon* (Japan) | `B4BJ` | `c4302ada1ff652c740dff51df6dec801fd5b7854` |

The file's name does not matter: the game reads the game code in the file's header, then the whole file's SHA-1, and takes it only where both are right. Each GBA file is 8 MiB. The DS file is 32 MiB.

A PC, a Mac, the browser, PortMaster handhelds and consoles can read one game per .zip. The Android and iOS apps need the extracted .gba or .nds.

Put the ROMs together or in separate folders the game checks. BN5 and BN4 bring their areas, viruses, chips and Navis into [[Run|runs]]. All battles run in BN6's engine.

## The Japanese releases

Every game's ROM can be the USA or the Japanese one, in any mix. A run is the same with either: the same nets, chips, shops and rewards from the same [[Seeds|seed]]. Records and unlocks count with both. A [[Saves|saved run]] goes on after BN5's or BN4's ROM was changed for the other region's, but needs the BN6 ROM it began with: with the other one CONTINUE says "THE RUN DID NOT LOAD. IT IS KEPT." and leaves it alone. What a ROM says stays as it is: with the Japanese BN6 its battles, chips and PET are in Japanese, while the lines Cyberworld Endless adds are English.

Online, the [[Net_Square]], [[Trade_Central|trades]] and the [[DeepNet]] take players with ROMs from either region together. A [[NetBattles|NetBattle]] needs both players to have each game from the same region.

## What is refused

The game explains why it refused a file. Nothing else happens: no file of the player's is changed.

| The file is | The game says |
| --- | --- |
| The other version (Cybeast Falzar, or Team Colonel or Team ProtoMan in Double Team DS's place) | Its name, and which one works: "BN6 Cybeast Falzar, not Gregar" |
| Europe's release | Its name, and "not the USA or Japanese version" |
| The right game, but patched, trimmed or a bad dump | "changed: patched, trimmed or a bad dump" |
| A .zip in the Android or iOS picker, a browser ZIP over 40 MiB, or a .7z or .rar anywhere | Extract the ROM first |
| Wrong file size | Check for an unmodified 8 MiB GBA or 32 MiB DS cartridge |
| Another GBA game | "not a supported ROM", with its game code |

Cybeast Falzar, the European releases and the Legacy Collection's versions do not work. The reason is the same for all of them: the engine reads a game's data and calls its code at places it has located in the releases above, and every other version has them elsewhere. A patched file fails for the same reason, whatever the patch does.

## Where the file goes

On a PC, a Mac, an Android device, an iPhone or an iPad the [[ROMs_screen|ROMs screen]] takes files or folders. A desktop also accepts drops on the window. It also looks by itself in Downloads and in EmuDeck's and RetroDECK's folders. In the [[Browser|browser]] the player's page has the same three slots.

On a handheld or a console the file goes into the game's own `rom` folder, or stays where GBA and DS games are kept on the card: [[Installation]] names the folders for each system.

## Why no game is included

Because the ROM is the game. BN6's battles, chips, viruses, PET, shops and music all run from it on an embedded mGBA core; Cyberworld Endless builds the net around them and keeps the run going. No download and no page holds Capcom's data, so without the ROM there is no game. It is an unofficial fan project, not affiliated with or endorsed by Capcom. [[Fidelity]] goes through whose each part is.

## What happens to the file

The game reads the file and never writes it. What it changes, it changes in its copy in memory.

The browser does not upload it. The player's page checks all three ROMs and keeps them, with the saves, in the browser's own storage (IndexedDB) on the device. The next visit starts straight away, and **Forget all** in its menu removes them.

Nothing else carries a ROM away either. A save file holds none ([[Saves]]), and the [[Anonymous_statistics|anonymous statistics]] send neither the ROMs nor their hashes.

## History

- {{v|0.1.0}}: Cybeast Gregar (USA).
- {{v|0.6.0}}: Battle Network 5: Team Colonel (USA), optional.
- {{v|0.11.0}}: the ROMs screen takes the files on a PC, a Mac and a phone.
- {{v|0.20.0}}: Battle Network 4: Red Sun (USA), optional.
- {{v|0.24.1}}: the New 3DS reads both optional ROMs; before, one of them.
- {{v|0.27.0}}: the desktop, PortMaster handhelds and consoles can read .gba files inside .zip archives.
- {{v|0.29.0}}: The browser reads ZIPs. On New 3DS the extra ROMs can stay zipped too.
- {{v|0.30.0}}: the Japanese releases of all three games, alone or mixed with the USA ones.

## See also

- [[Troubleshooting]], for a ROM the game does not find or take
- [[Engine]], for how the game is driven from the ROM
