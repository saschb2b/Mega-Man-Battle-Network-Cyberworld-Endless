---
title: Linux
summary: Cyberworld Endless on an x86-64 Linux PC: an AppImage that updates itself, a .deb, a Flatpak or a plain folder, each with a menu entry.
categories: Systems
sources: docs/GUIDE.md, linux/README.md, docs/code/platforms.md, docs/code/builds.md, docs/engine/updates.md
image: shots/launcher-desktop.png
caption: The ROMs screen on a Linux PC, BN6 and BN5 in their slots
infobox:
  Kind: Computer
  File: `cyberworld-endless-x86_64.AppImage`, `cyberworld-endless_amd64.deb`, `cyberworld-endless.flatpak` or `cyberworld-endless-linux-x86_64.tar.gz`
  Needs: x86-64, glibc 2.34 or newer (Ubuntu 22.04, Debian 12, Fedora 35 and later)
  ROMs: Chosen on the [[ROMs_screen|ROMs screen]]; copied to `~/.local/share/cyberworld-endless/rom/`
  Saves: `~/.local/share/cyberworld-endless/`
  Online: All of it
  Updates: The AppImage installs them itself
  Since: {{v|0.1.0}}
---
The **Linux** build of Cyberworld Endless runs on x86-64 distributions with glibc 2.34 or newer and comes four ways: an AppImage, a `.deb`, a Flatpak and a plain archive. The [[Steam_Deck]] runs the same build and has a page of its own.

## Installing

Take one from the [download page](site:download/). The first three add a menu entry and an icon that can be pinned to the dock.

- **AppImage** (any distribution): download `cyberworld-endless-x86_64.AppImage`, make it executable (`chmod +x`, or the file's Properties) and start it. On the first start it offers to add itself to the application menu. It does not need libfuse2.
- **.deb** (Debian, Ubuntu, Mint, Pop!_OS): open `cyberworld-endless_amd64.deb` with the software centre, or `sudo apt install ./cyberworld-endless_amd64.deb`. It is removed like any other package.
- **Flatpak** (any distribution with Flatpak): open `cyberworld-endless.flatpak` with the software centre, or `flatpak install --user cyberworld-endless.flatpak`.
- **Archive**: `cyberworld-endless-linux-x86_64.tar.gz` is the same game as a plain folder. Unpack it anywhere and run `./cyberworld-endless`; `./install.sh` adds it to the menu and `./install.sh --remove` takes it away.

The first start opens the [[ROMs_screen|ROMs screen]]. A ROM in Downloads or in EmuDeck's and RetroDECK's folders is in its slot already. Otherwise choose the file (a file chooser opens where `zenity` or `kdialog` is installed) or drop it on the window. Where there is no file chooser, as in the Flatpak's sandbox, put the file in Downloads: the screen finds it within a few seconds.

## ROMs and saves

The game keeps its copy of each ROM in `~/.local/share/cyberworld-endless/rom/`, and the [[Saves|saves]], `settings.ini`, `keys.ini` and `runlog.txt` in `~/.local/share/cyberworld-endless/` (or `$XDG_DATA_HOME/cyberworld-endless`). The Flatpak's are in `~/.var/app/io.github.saschb2b.Mega-Man-Battle-Network-Cyberworld-Endless/data/cyberworld-endless/`. `--data-dir DIR` keeps them elsewhere.

## Differences

The game opens in a window at the largest whole scale that fits; F11, Alt+Enter or Options' [[Display]] page switches to fullscreen, and the game opens as it was left. `--fullscreen` and `--window` on the command line come first. Started by Steam's Gaming Mode or Big Picture it fills the screen.

It is played with a keyboard or any controller SDL knows. The keyboard's layout is that of Capcom's PC version: W A S D or the arrows, J or X for A, K or Z for B, Q and E for L and R, Enter for START, R or Backspace for SELECT. Keys are positions, and `keys.ini` or Options' [[Controls]] changes them. Escape twice quits, as does holding Back and Start on a controller for a second, twice.

The build brings its own SDL2, which uses X11 or Wayland and PipeWire, PulseAudio or ALSA, whichever the system has. With the Discord app open, friends see the run's progress; the Flatpak reaches both the Discord app and Discord's Flatpak ([[Discord_presence]]).

## Notes

- **Updates.** The AppImage downloads the new AppImage over the old one, under the same file name, so a menu entry or Steam's shortcut keeps working, and starts it. The Flatpak, the `.deb` and the archive open the download page instead. A copy the itch app installed is updated by the itch app ([[Updates]]).
- **Steam.** With Steam installed, the first start from the desktop offers to add the game to Steam with its library artwork. `--add-to-steam` does it later (the AppImage: `./cyberworld-endless-x86_64.AppImage --add-to-steam`); Steam closes for a moment and opens again. The Flatpak's way is on the [[Steam_Deck]] page.
- The Flatpak has network access for online play and the [[Anonymous_statistics|anonymous statistics]] alone; `flatpak override --unshare=network` takes it away, and the game then never asks about statistics.

## History

- {{v|0.1.0}}: the archive, the AppImage, the `.deb` and the Flatpak.
- {{v|0.2.0}}: the game adds itself to Steam with its library artwork.
- {{v|0.22.0}}: the AppImage updates itself.
