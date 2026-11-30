---
title: Building
summary: How to build Cyberworld Endless from its source: one script, build.py, with a Docker image per system, and what each command makes.
categories: Project
sources: docs/GUIDE.md, AGENTS.md, docs/code/platforms.md, docs/code/builds.md, build.py
redirects: Building_from_source
hatnote: This page is for developers. To play, see [[Installation]].
infobox:
  Source: [GitHub](https://github.com/saschb2b/Mega-Man-Battle-Network-Cyberworld-Endless)
  Language: C11, with SDL2
  Build script: `build.py` (Python 3)
  Needs: Docker; a Mac with Xcode for macOS and iOS
  Tests without a ROM: `build.py test`
  Licence: MIT ([[Credits]])
---
**Building** Cyberworld Endless from source takes Python 3 and Docker: `build.py` at the repository's root builds every system, each in a Docker image of its own that holds the system's compiler and libraries. The source carries no game data, so a build is not a game until it is given a [[ROMs|ROM]].

## Getting started

```
git clone https://github.com/saschb2b/Mega-Man-Battle-Network-Cyberworld-Endless
cd Mega-Man-Battle-Network-Cyberworld-Endless
python3 build.py
python3 build.py test
python3 build.py run
```

`build.py` alone builds the binaries for this machine and for 64-bit ARM handhelds. `test` runs the unit tests, which need no ROM. `run` builds the Linux desktop binary and plays it in a window, with the ROM from `~/.cache/mmbn-ref/roms` (or the folder `CYBERWORLD_ROM_DIR` names) and its saves in `.build/desktop`. `serve` builds the site and the browser version and serves them on `http://localhost:8080`.

## By system

| System | Command | What it makes |
| --- | --- | --- |
| [[Linux]], [[Steam_Deck]] | `build.py release`, `build.py flatpak` | The AppImage, the `.deb` and the tar.gz; the Flatpak |
| [[PortMaster]] | `build.py package` | The port's folder in PortMaster's layout, and its zip |
| [[Windows]] | `build.py windows` | The installer and the zip (MinGW-w64, NSIS) |
| [[macOS]] | `build.py macos` | The `.dmg`, on a Mac only |
| [[Android]] | `build.py android` | The APK (the NDK and Gradle in Docker) |
| [[iPhone_and_iPad]] | `build.py ios` | The `.ipa`, on a Mac with Xcode |
| [[Browser]] | `build.py serve` | The site and the player (Emscripten) |
| [[New_3DS]] | `build.py 3ds` | The CIA and the `.3dsx` (devkitARM) |
| [[Nintendo_Switch]] | `build.py switch` | The `.nro` (devkitA64) |
| [[PS_Vita]] | `build.py vita` | The VPK (VitaSDK) |
| [[PSP]] | `build.py psp` | The EBOOT, on gpSP in mGBA's place |
| [[PS4]] | `build.py ps4` | The PKG (OpenOrbis) |
| [[PS5]] | `build.py ps5` | The app's folder, zipped |

The server of the [[Net_Square]] is a program of its own in the same repository and needs no ROM; [[Hosting_a_server]] has its ready builds.

## Checks

GitHub Actions builds the targets with warnings as errors, runs the ROM-free tests under the sanitizers and runs `build.py lint`, which holds the code to its baselines. What needs the game stays on the developer's machine: `build.py scenarios` plays the game through scripted courses and checks its state on the way, `build.py tiles` draws every area's layers, and `build.py shot` runs the game headlessly for scripted pictures.

In a build made on the developer's own machine, Select+R opens a developer menu: no random battles, MegaMan cannot be deleted, one-hit enemies, speed, and a skip to the next layer or guardian. The released builds leave it out.

## Rules of the source

- No ROM, save, extracted asset or disassembly file is ever committed. Tables the engine derives from the game are numbers only.
- Only the core's copy of the ROM in memory is patched ([[Engine]]); the player's file is never written.
- Where BN6 has a screen for something, BN6's own code shows it ([[Fidelity]]).
- `AGENTS.md` at the repository's root is the working guide, and `docs/` the knowledge base: how the engine drives the game, where the ROM's data lies and how it was found, and what each file holds.

## See also

- [[Engine]]: how the game is run.
- [[Credits]]: the licences of what a build links.
