---
title: Credits
summary: Who owns and who made what in Cyberworld Endless: Capcom's game, the project's MIT-licensed code, mGBA, SDL2 and the other work it stands on, with each licence.
categories: Project
sources: LICENSE, README.md, docs/code/third-party.md, docs/code/platforms.md, docs/game/fidelity.md, docs/research/sources.md, web/index.html
redirects: Licence, License
---
**Credits** for Cyberworld Endless begin with the game it runs. *Mega Man Battle Network* is © Capcom. Cyberworld Endless is an unofficial fan project, not affiliated with or endorsed by Capcom, and it contains no game data: every battle, chip, sprite, song and line of BN6, BN5 and BN4 that a player sees comes from that player's own [[ROMs]] as the game runs. The pictures on this site are screenshots of the game running from a player's ROM.

## The game

Cyberworld Endless is made by Saschb2b (Sascha Becker): the engine, the generator, the run, the lines its characters say, the site and this wiki. Its code is under the MIT licence, © 2026 Sascha Becker. The source is on [GitHub](https://github.com/saschb2b/Mega-Man-Battle-Network-Cyberworld-Endless), and it is free.

## What it stands on

| Work | By | Licence | Used for |
| --- | --- | --- | --- |
| [mGBA](https://mgba.io) 0.10.5 | Vicki Pfau and mGBA's contributors | MPL-2.0 | The GBA core that runs the games' code ([[Engine]]); its licence ships with every build |
| gpSP (libretro) | Exophase and gpSP's contributors | GPL-2.0 | The GBA core of the [[PSP]] build alone, which is therefore distributed under the GPL's terms |
| [SDL2](https://libsdl.org) | Sam Lantinga and SDL's contributors | zlib | The picture, sound and input on every system |
| [Monocypher](https://monocypher.org) 4.0.2 | Loup Vaillant | CC0-1.0 (or BSD-2-Clause) | The encryption of a save sent by a code ([[Saves]]) |
| Pixelify Sans, Silkscreen | Their project authors | SIL Open Font License 1.1 | The site's and this wiki's letters |
| "UI Success Chime" | SoundShelfStudio, from Pixabay | Pixabay Content License | The two tones of the start's chime |

The console builds are made with the homebrew toolchains of their systems (devkitPro's for the 3DS and the Switch, VitaSDK, pspdev, OpenOrbis and the PS5's native-app template) and link their libraries, libcurl and mbedTLS among them. Each download carries the licences of what it links in its `licenses` folder.

The letters the engine draws on its own screens are a pixel font made for the project. Where a screen shows BN6's letters, they are read from the ROM.

## Research

The [bn6f disassembly](https://github.com/dism-exe/bn6f) of Cybeast Falzar was an invaluable map of the game's data; none of its files are included. Claims about what the original games have and do are checked against the games themselves and against the community's references, The Rockman EXE Zone's wiki first among them. Players who know the games better than the developers have found faults no test did, and their reports are credited in the project's sources.

## The trailers' music

The trailers' tunes are original, written in the manner of a Battle Network song from its habits and never its notes. In the game itself every song is the ROM's.

## See also

- [[Fidelity]]: whose each part of the game is.
- [[Building]]: the source.
- [[Community]]: where to say thanks, or what broke.
