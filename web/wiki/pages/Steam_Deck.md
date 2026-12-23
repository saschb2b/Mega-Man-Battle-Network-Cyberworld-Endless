---
title: Steam Deck
summary: Cyberworld Endless on a Steam Deck: the Linux build as a Flatpak from Discover, added to Steam with its artwork by one command in Konsole.
categories: Systems
sources: docs/GUIDE.md, linux/README.md, docs/code/platforms.md, docs/engine/updates.md
redirects: Deck
infobox:
  Kind: Handheld
  File: `cyberworld-endless.flatpak` (or the AppImage)
  Needs: Desktop Mode once, to install
  ROMs: Found in EmuDeck's or RetroDECK's folders, or in Downloads
  Saves: `~/.var/app/io.github.saschb2b.Mega-Man-Battle-Network-Cyberworld-Endless/data/cyberworld-endless/`
  Online: All of it
  Updates: The Flatpak opens the download page; the AppImage installs them itself
  Since: {{v|0.1.0}}
---
The **Steam Deck** runs the [[Linux]] build of Cyberworld Endless, best as a Flatpak, the way SteamOS installs software. One command adds it to Steam with its library artwork, and in Gaming Mode Steam hands it the Deck's controls.

## Installing

1. In Desktop Mode, download `cyberworld-endless.flatpak` from the [download page](site:download/) and open it: Discover installs it, and the runtime it needs from Flathub.
2. Add it to Steam with one command ([[#Adding_it_to_Steam|below]]).
3. Return to Gaming Mode: the game is in the library under **Non-Steam**.
4. The ROMs: with EmuDeck or RetroDECK there is nothing to do. Otherwise put the `.gba` and `.nds` files, or their `.zip`s, into Downloads.

## Adding it to Steam

Open **Konsole** in Desktop Mode and paste:

```bash
python3 "$(flatpak info --show-location io.github.saschb2b.Mega-Man-Battle-Network-Cyberworld-Endless)/files/share/cyberworld-endless/steam/add-to-steam.py"
```

The script asks to close Steam for a moment, as Steam reads its games only when it starts, adds the game and opens Steam again. The game is then in the library under Non-Steam with its own capsules, banner, logo and icon, all drawn for it and none from the ROM. Run the command again after reinstalling; `--remove` at its end takes the entry away. An entry made earlier by Steam's own **Add to Steam** keeps its place and play time and gets the artwork.

Without the artwork: right-click **Cyberworld Endless** in the application menu and choose **Add to Steam**.

The AppImage works too: right-click it, **Properties**, **Permissions**, **Is executable**, and start it once in Desktop Mode. It offers to add itself to the application menu and to Steam, with the artwork.

## ROMs and saves

The game looks in the `gba` and `nds` folders of `Emulation/roms` and `retrodeck/roms`, on the Deck and on its SD card, finds the ROMs by their contents and keeps copies of its own. A ROM in Downloads is found by the [[ROMs_screen|ROMs screen]] within a few seconds, in Gaming Mode too, which has no file chooser. In Desktop Mode the file can be chosen there.

The [[Saves|saves]] live in `~/.var/app/io.github.saschb2b.Mega-Man-Battle-Network-Cyberworld-Endless/data/cyberworld-endless/` (the AppImage's in `~/.local/share/cyberworld-endless/`) and survive SteamOS updates.

## Differences

In Gaming Mode the game fills the screen, at 5x (1200x800) on the Deck's 1280x800.

The Deck's A, B, L1 and R1 are the GBA's A, B, L and R, the Menu button (☰) is START and the View button (⧉) is SELECT. To quit, hold View and Menu for a second, then again, or use the Steam button's **Exit Game**.

On a Deck OLED, set the game's refresh rate to 60 Hz (the **...** button, **Performance**, **Refresh Rate**, with the per-game profile on). The game runs at the GBA's 60 frames a second, which the OLED's 90 Hz shows for one refresh or two in turn, a slight judder. Or keep 90 Hz and turn on Smooth motion in Options' [[Display]] page.

## Notes

- **Updates.** The Flatpak's copy opens the download page: install the new Flatpak over the old one in Desktop Mode. The AppImage installs a new version itself, under the same file name, so Steam's shortcut keeps working ([[Updates]]).
- The statistics name the Deck as a system of its own ([[Anonymous_statistics]]).

## History

- {{v|0.1.0}}: the Flatpak; in Gaming Mode the game fills the screen at 5x.
- {{v|0.2.0}}: the game adds itself to Steam with its library artwork.
