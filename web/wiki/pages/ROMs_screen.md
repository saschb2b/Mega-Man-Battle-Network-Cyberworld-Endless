---
title: ROMs screen
summary: The ROMs screen is the game's first screen on a PC, a Mac and a phone: three cartridge slots that take the player's ROM files, check them and say where the saves are kept.
categories: Setup
sources: docs/releases/v0.27.0.md, docs/GUIDE.md, docs/code/screens.md, docs/engine/saves.md, src/launcher/launcher_text.c
redirects: Launcher
hatnote: For the files themselves and their checksums, see [[ROMs]].
image: shots/launcher-desktop.png
caption: Two cartridges in, each with its game's face from the player's own ROM
infobox:
  Opens: First start, then Options → Game → ROMs or R at the title
  Systems: [[Windows]], [[macOS]], [[Linux]], [[Steam_Deck]], [[Android]], [[iPhone_and_iPad]]
  Slots: BN6 (needed), BN5, BN4
  Since: {{v|0.11.0}}
---
The **ROMs screen** is where the game takes the player's [[ROMs|ROM files]] on a PC, a Mac, an Android device, an iPhone or an iPad. It has three cartridge slots, BN6 Cybeast Gregar (needed), BN5 Team Colonel and BN4 Red Sun (both optional), each an open spot until its ROM is in, and **PLAY** starts the game as soon as BN6 is.

## Putting a ROM in

![The BN4 slot still open, its line saying what the ROM would add](shots/launcher-bn4-line.png)

Choose a slot with a tap, a click or A, and pick the file in the system's own file chooser (on Linux, `zenity` or `kdialog`), or drop it on the window. On a phone or tablet, pick the folder the ROMs are in: one folder with all of them fills every slot at once. **FILES INSTEAD** there takes the files themselves, for ROMs a folder chooser cannot reach.

A ROM the game finds by itself is in its slot already: it looks in Downloads, in EmuDeck's and RetroDECK's folders and in its own `rom` folder. Where there is no file chooser (a Steam Deck's Gaming Mode, a Linux PC without `zenity` or `kdialog`, such as the Flatpak's sandbox), put the file in Downloads, and the screen finds it within a few seconds; **LOOK AGAIN** on an open slot looks at once.

Each file is checked by its SHA-1, and one that is not right is named with the reason, such as "BN6 Cybeast Falzar, not Gregar" ([[ROMs#What_is_refused]]). A cartridge that is in shows its game's face on its label, drawn from the player's ROM as the screen opens; the cartridge around it is the project's own drawing.

## Later starts

Later starts go straight to the title. The screen comes back by itself only when BN6 is missing, or when BN5 or BN4 has gone. To add a ROM later, open Options → Game → ROMs on the title, or press R, and choose the file; **DONE** goes back to the title.

## Where the saves are

The screen also says where the [[Saves|saves]] are kept. On a PC or a Mac that is the data folder, which uninstalling leaves alone. On a phone or tablet, where uninstalling the app deletes its files, it names the folder that keeps a copy for a reinstall: the ROM folder chosen here, or another chosen in SAVES ([[Saves#The_automatic_copy]]). ROMs chosen as files leave no folder for the copy until one is chosen.

SAVES opens over this screen as it opens over the title, so a copy found in the ROM folder after a reinstall can be brought back before the first run.

## Other systems

The handhelds and the consoles have no ROMs screen: the game reads its `rom` folder and the card's usual GBA folders as it starts, and names the folder where it found none ([[Installation]]). The [[Browser|browser]] player has the three slots on its own page.

## History

- {{v|0.11.0}}: the ROMs screen, and a copy of the saves in the ROM folder on a phone.
- {{v|0.20.0}}: the third slot, BN4 Red Sun.
- {{v|0.27.0}}: Options → Game opens ROMs from the title where available. R still works. Desktop builds can read a .gba inside a .zip.

## Gallery

![On a desktop](shots/launcher-desktop.png)
![On a phone held upright](shots/launcher-phone.png)
![A file that is no ROM, refused with its reason](shots/launcher-refused.png)
![Two slots before, three with BN4](shots/compare-launcher-bn4.png)
