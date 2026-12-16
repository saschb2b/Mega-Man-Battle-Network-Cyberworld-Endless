---
title: Cyberworld Endless
summary: Cyberworld Endless is a roguelike that runs Mega Man Battle Network 6 from the player's own ROM and builds a new net around it on every run, with online play in the Net Square.
categories: Project
sources: docs/releases/v0.28.0.md, docs/releases/v0.27.0.md, docs/releases/v0.26.0.md, docs/releases/v0.25.0.md, docs/releases/v0.22.0.md, README.md, docs/GUIDE.md, docs/game/fidelity.md, docs/code/platforms.md, CHANGELOG.md
redirects: Cyberworld, Mega_Man_Battle_Network_Cyberworld_Endless
hatnote: This page is about the game as a whole. For how one playthrough goes, see [[Run]]; for getting it onto a system, see [[Installation]].
image: shots/title.png
caption: The title screen, the infinity mark in the 6's place
infobox:
  Developer: Saschb2b
  Genre: Roguelike
  Runs: *Mega Man Battle Network 6: Cybeast Gregar* (USA), from the player's own [[ROMs|ROM]]
  Optional: [[Battle_Network_5|Battle Network 5: Double Team DS]] and [[Battle_Network_4|Battle Network 4: Red Sun or Blue Moon]] (USA)
  Engine: C11 and SDL2 around an embedded mGBA core
  Systems: [[Windows]], [[macOS]], [[Linux]], [[Steam_Deck]], [[Android]], [[iPhone_and_iPad]], [[PortMaster]], [[New_3DS]], [[Nintendo_Switch]], [[PS_Vita]], [[PSP]], [[PS4]], [[PS5]], [[Browser]]
  First version: {{v|0.1.0}} (27 September 2026)
  Newest version: [{{version}}](site:versions/) ({{version_date}})
  Licence: MIT (the code); mGBA under MPL-2.0
  Price: Free
---
**Cyberworld Endless** is a roguelike for *Mega Man Battle Network 6: Cybeast Gregar*, made by Saschb2b. It runs BN6 itself from the player's own ROM on an embedded emulator and directs it: the battles, chips, PET, shops and music are the original game's, and the net MegaMan walks is generated anew for every [[Run|run]], one [[Layers|layer]] at a time. Players' games meet in the [[Net_Square]].

No download and no page of the project holds Capcom's data. Without the ROM there is no game: see [[ROMs]] for the file it asks for and how it checks it.

## Premise

A new stretch of net has opened under the town: the Endless Net. Its paths change every time someone jacks in, it only goes down, and everything in it is copied from the real net, the [[Guardians|guardians]] too. Lan's dad calls the first time; after that Lan and MegaMan talk it over as they go.

## Gameplay

![MegaMan on a generated layer](shots/net.png)

A run begins in Lan's room, at his PC, and leads through [[Lan's_HP]] into the net. Each layer is laid out in the style of one of BN6's [[Areas|areas]], with its [[Viruses|viruses]], [[Shops|shops]], [[Mystery_Data]] and the [[Set_pieces|set pieces]] BN6's own maps hold. Every third layer ends in a Navi's arena. A guardian that falls leaves Guardian Data: HPMemory, his chip, his [[Crosses|Cross]] where he has one, and a [[NaviCust]] program to choose.

After each of the three [[Acts|acts]] MegaMan comes [[Home|home]] to [[Central_Town]], which remembers the run. The fourth stop is the [[Nest|Cybeast Nest]] on layer 10, and its guardian's fall wins the run: about an hour for the short net. A win opens the [[Endless_Net|endless net]], nineteen layers down through the Undernet and the Graveyard to the Cybeast's den, then around again, harder.

When MegaMan is [[Deletion|deleted]], the run ends. [[Unlocks]] include [[Starting_folders|starting folders]], [[Forms|forms]] and [[Threat|threat]] levels. A partner raised in the [[Virus_Den]] keeps its growth. Choose a form it has learned, then call it into battle with its VP chip.

### Events

A run can hold more than layers and guardians: a [[Liberation_Missions|Liberation Mission]] on a layer gone dark, a [[Glitch_layer|glitch layer]], a [[Tournament|tournament]] on a ring off the way, the [[Virus_Battler]], and a duel with the [[Rival|rival]].

### Other games

With *Mega Man Battle Network 5: Double Team DS* (USA) beside the BN6 ROM, BN5's areas, viruses, chips and Navis join the runs in their own tiles and music, fought in BN6's engine, and a run can play BN5's [[Souls]] as its form. *Mega Man Battle Network 4: Red Sun or Blue Moon* (USA) adds BN4's areas, viruses, chips and Navis the same way. [[Battle_Network_5]] and [[Battle_Network_4]] say what each ROM brings.

## Online

The gate in Lan's HP leads to the [[Net_Square]], a plaza on a server for eight players a channel. They talk in [[Emotes|phrases and emotes]] from a fixed list, never free text; trade one spare chip for one at [[Trade_Central]]; and fight [[NetBattles]] with rollback, which others watch from the stands. Every Monday each server opens one net for everyone, the week's [[DeepNet]]. The [[NetPass]] shows what a player's ROMs open there.

Nothing in the Square makes a run stronger: the one thing that comes home is a traded chip. Anyone can [[Hosting_a_server|host a server]].

## Systems

| System | Online |
| --- | --- |
| [[Browser]], [[Windows]], [[macOS]], [[Linux]], [[Steam_Deck]] | All of it |
| [[Android]], [[iPhone_and_iPad]] | All of it |
| Handhelds with [[PortMaster]] | All of it |
| [[Nintendo_Switch]], [[PS_Vita]], [[PS4]], [[PS5]] (custom firmware) | All of it |
| [[New_3DS]] | All but NetBattles |
| [[PSP]] | None: BN6's net, offline |

[[Installation]] has the way onto each of them, and [[Saves]] how a run moves between them.

## What is BN6's and what is new

The project calls a thing *original* where BN6's own code and data run from the ROM (a battle, the Custom screen, a shop, a song), *generated* where the engine builds it in the game's formats (a layer's map), and *adapted* where BN6 has nothing to use and the engine draws its own (the run's setup, the summary). [[Fidelity]] goes through the game element by element.

## Development

The engine is written in C11 with SDL2, and BN6's code runs on an embedded [mGBA](https://mgba.io) core. It patches only its copy of the ROM in memory, never the player's file. The source is on [GitHub](https://github.com/saschb2b/Mega-Man-Battle-Network-Cyberworld-Endless) under the MIT licence; [[Engine]] describes how it drives the game and [[Building]] how to build it.

Mega Man Battle Network is © Capcom. Cyberworld Endless is an unofficial fan project, not affiliated with or endorsed by Capcom.

## History

- {{v|0.1.0}}: the first version.
- {{v|0.6.0}}: Battle Network 5 joins the runs.
- {{v|0.13.0}}: the Net Square, the game's online play.
- {{v|0.15.0}}: Liberation Missions.
- {{v|0.20.0}}: Battle Network 4 joins the runs.
- {{v|0.22.0}}: players can dive the weekly DeepNet together.
- {{v|0.25.0}}: ROUTE shows the forks. Runs gained forms and shareable seeds.
- {{v|0.26.0}}: the older Net’s legends and the first seasonal event.
- {{v|0.27.0}}: Real Operation, a new map and a two-tab run summary.
- {{v|0.28.0}}: new area landmarks and guardian practice after a first meeting.
- {{v|0.29.0}}: raise a Virus Pet in the Den, evolve it and bring it into battle.

Every release, with its notes, is on the [versions page](site:versions/).

## Gallery

![A run begins at Lan's PC](shots/home-pc.png)
![A layer in the style of Sky Area](clips/sky.gif)
![HeatMan guards the way out of Seaside Area](shots/heatman-29.png)
![The new signs in Net Square](clips/square-29.png)
