---
title: ROMs screen
summary: The ROMs screen is the game's first screen on a PC, a Mac and a phone: three cartridge slots that take the player's ROM files, check them and say where the saves are kept.
categories: Setup
sources: docs/releases/v0.27.0.md, docs/GUIDE.md, docs/code/screens.md, docs/engine/saves.md, docs/engine/rom-sharing.md, src/launcher/launcher_text.c
redirects: Launcher
hatnote: For the files themselves and their checksums, see [[ROMs]].
image: shots/launcher-desktop.png
caption: Blue Moon in the BN4 slot beside Gregar and Double Team DS
infobox:
  Opens: First start, then Options → Game → ROMs or R at the title
  Systems: [[Windows]], [[macOS]], [[Linux]], [[Steam_Deck]], [[Android]], [[iPhone_and_iPad]]
  Slots: BN6, BN5, BN4 (all required)
  Since: {{v|0.11.0}}
---
The **ROMs screen** is where the game takes the player's [[ROMs|ROM files]] on a PC, a Mac, an Android device, an iPhone or an iPad. **PLAY** is available once all three slots are ready. BN6 and BN4 go in as Game Boy Advance cartridges, BN5 Double Team DS as a DS card. Either BN4, Red Sun or Blue Moon, fills the third slot: the first one found.

## Putting a ROM in

![The BN4 slot still open, its line saying what the ROM would add](shots/launcher-bn4-line.png)

On a desktop, **CHOOSE FILES** or an empty slot opens the file picker. Selecting one supported ROM finds the others beside it. **ADD FOLDER** checks a folder and its immediate subfolders. Files or folders can also be dropped on the ROMs screen or the title.

On a phone or tablet, **ADD FOLDER** remembers a folder. **ADD FILES** accepts multiple .gba or .nds files. BN5 and BN4 stay ready if added before BN6.

A ROM the game finds by itself is in its slot already: it looks in Downloads, in EmuDeck's and RetroDECK's folders and in its own `rom` folder. Where there is no file chooser (a Steam Deck's Gaming Mode, a Linux PC without `zenity` or `kdialog`, such as the Flatpak's sandbox), put the file in Downloads, and the screen finds it within a few seconds. **SCAN AGAIN** checks immediately.

Each file is checked by its SHA-1, and one that is not right is named with the reason, such as "BN6 Cybeast Falzar, not Gregar" ([[ROMs#What_is_refused]]). A cartridge that is in carries its game's title picture on its label, read from the player's ROM as the screen opens; the cartridge around it is the project's own drawing.

## From another computer

![A device without the ROMs has found a computer that shares them](shots/copy-from-30.png)

A computer that has all three ROMs shares them with the other devices on its network while the game is open there. A device that lacks some finds it within a few seconds and shows **COPY FROM** and the computer's name. Press it and answer **Yes** on the computer: the missing ROMs come over, each checked by its SHA-1 like a file added by hand.

Linux, Windows and macOS share. They, Android and [[PortMaster]] handhelds can copy, a handheld with A on its ROM CHECK. The question comes up on the computer over whatever its player is doing, a battle included, and the game waits under it. Online it goes on. No answer within a minute is a no.

The copy stays on the local network, and every one is asked for. **STOP SHARING** on the computer's ROMs screen turns it off. Where nothing appears, both devices have to be on the same network, not a guest one, and a firewall has to let the game through, or port 27913 for UDP and TCP.

## Later starts

Later starts go straight to the title. If any file goes missing the screen reopens before play. To check the files, open Options → Game → ROMs on the title, or press R, and choose the file; **DONE** goes back to the title.

## Where the saves are

The screen also says where the [[Saves|saves]] are kept. On a PC or a Mac that is the data folder, which uninstalling leaves alone. On a phone or tablet, where uninstalling the app deletes its files, it names the folder that keeps a copy for a reinstall: the ROM folder chosen here, or another chosen in SAVES ([[Saves#The_automatic_copy]]). ROMs chosen as files leave no folder for the copy until one is chosen.

SAVES opens over this screen as it opens over the title, so a copy found in the ROM folder after a reinstall can be brought back before the first run.

## Other systems

The handhelds and the consoles have no ROMs screen: the game reads its `rom` folder and the card's usual GBA and DS folders as it starts, and names the folder where it found none ([[Installation]]). A PortMaster handheld says so on its ROM CHECK, which can also copy them from a computer. The [[Browser|browser]] player has the three slots on its own page.

## History

- {{v|0.11.0}}: the ROMs screen, and a copy of the saves in the ROM folder on a phone.
- {{v|0.20.0}}: the third slot, BN4 Red Sun.
- {{v|0.27.0}}: Options → Game opens ROMs from the title where available. R still works. Desktop builds can read a .gba inside a .zip.
- {{v|0.29.0}}: The screen counts ready cartridges. Desktops accept multiple files or a folder, including drops on the title.
- {{v|0.30.0}}: COPY FROM brings the ROMs over from a computer on the same network. BN5 is shown as the DS card it is, each cartridge with its game's title picture.

## Gallery

![On a desktop](shots/launcher-desktop.png)
![On a phone held upright](shots/launcher-phone.png)
![A file that is no ROM, refused with its reason](shots/launcher-refused.png)
![Two slots before, three with BN4](shots/compare-launcher-bn4.png)
