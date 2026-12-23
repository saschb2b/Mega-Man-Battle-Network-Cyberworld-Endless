---
title: Fidelity
summary: What in Cyberworld Endless is Battle Network 6's own, running from the ROM, what the engine generates in the game's formats, what it adds where BN6 has nothing, and the few places where it departs from BN6 on purpose.
categories: Project
sources: docs/game/fidelity.md, docs/GUIDE.md, docs/game/meta/library.md, docs/game/pet-menu.md, docs/multirom/overview.md, AGENTS.md
redirects: Original_and_new
hatnote: For how the engine drives the game, see [[Engine]].
---
**Fidelity** is the project's word for whose each part of the game is. A thing is *original* where BN6's own code and data run from the player's ROM, *generated* where the engine builds it in the game's own formats, and *adapted* where BN6 has nothing to use and the engine draws its own. The rule behind it: where BN6 has a screen or a routine for something, the game drives BN6's own and never redraws a copy.

That is also why no download holds the game. BN6's battles, chips, viruses, PET, shops and music all run from the [[ROMs|ROM]], so without it there is nothing to play, and no page or file of the project carries Capcom's data.

## Original

![A battle is BN6's own, from the Custom screen to the result](shots/battle.png)

These run from the ROM as BN6 runs them.

| Part | What is BN6's |
| --- | --- |
| [[Battles]] | The battle engine, the Custom screen, the viruses and their battles (each area's own random battles), the battlefield's panels, rewards and Busting Levels |
| [[Chips]] and the [[Folder|folder]] | Every chip's record, code and behaviour, [[Program_Advances]], the folder editor |
| [[MegaMan]] | His walk, collision and camera on the net, his HUD, the [[NaviCust]], the [[Crosses]] and [[Beast_Out]] |
| The [[PET]] | Its screens, the chat box, the text engine, every mugshot |
| [[Shops]] and traders | The shop screen, the Chip Trader and the BugFrag Trader with their own prize pools, healing |
| [[Guardians]] | The Navis' sprites and boss battles, the HPMemory and Navi chips they leave |
| [[Super_bosses]] | Bass and the Cybeast in BN6's own story battles, with their music and scenes' sounds |
| Places | Lan's room and house, [[Lan's_HP]], AsterLand and the Cyber Academy: BN6's own maps as they stand |
| Jacking in | BN6's jack-in from Lan's PC and its jack-out, and the warp pads between layers |
| Music and sound | Every song and effect, played by BN6's own sound engine |
| The [[Virus_Battler]] | BN6's minigame, its screens, card and prizes |

The people in those places are BN6's generic sprites; BN6's own cast and story scripts are left out.

## Generated

![A layer in the style of Central Area: the tiles are the area's own, the layout is new](shots/central.png)

A [[Layers|layer]] is a map in BN6's own format that BN6's own overworld code walks, but no map of Capcom's.

| Part | How it is made |
| --- | --- |
| Floors | Tiles learned from one original map per [[Areas|area]], set out along a layout the generator makes from the run's seed |
| Walls | Wall cells in the game's coordinate format, in the shapes the original maps use |
| Signature rooms | Each layer is built round one room after its area's landmarks: Central Area 3's crater, Sky Area 3's ring road, Green Area 2's grove |
| Props and counters | The originals' own map objects (cybertrees, statues, gravestones, the Net Dealer's counter), placed by the originals' rules |
| What stands there | Navis, Mystery Data and exit pads: BN6's sprites, placed by the engine in the game's NPC script |
| The [[Central_Town|town]] | Central Town's or ACDC Town's own map cut into pieces and set out again for the run |
| The title | BN6's logo, backgrounds, menu and sounds, with the infinity mark in the 6's place drawn by the engine |

Where the generated maps walk worse than Capcom's, the maps change, not MegaMan: he walks as BN6 walks him, with no lining-up help and no sliding onto a walkway. A walking assist was tried and removed for feeling unlike BN6.

## Adapted

These are the engine's own, for what BN6 has no screen or text for.

| Part | What it is |
| --- | --- |
| The [[Run|run]]'s structure | The acts, the short and the [[Endless_Net|endless net]], [[Threat|threat]], what [[Unlocks|carries over]] |
| The [[Story|story]] | The Endless Net's premise, the scenes at SciLab, Lan's and MegaMan's words, the guardians as copies: written for the run, told in BN6's chat box with its mugshots and BN5's of Dr. Hikari. The lab is put together from rooms of BN5's and BN4's |
| What people say | Every line of a bystander, a shop Navi, a guardian or a townsperson, written in the game's text script |
| The run's setup and summary | Screens of the engine's in the look of BN6's PET screens, measured from the game pixel by pixel |
| The layer map | Drawn by the engine: the floor MegaMan has seen and marks for what he senses |
| The [[Jukebox]], [[Options]], [[Saves|SAVES]], the [[ROMs_screen|ROMs screen]] | Screens BN6 never had, in the PET's look |
| The [[Second_screen|second screen]] | The 3DS's lower screen and a second display on Android, as the DS games' PETs follow theirs |
| [[Fast_forward]], rumble, the town's hour | Additions that leave BN6's frames as they are |
| The picture | 240x160 at a whole-number scale, or filled where the player or the screen's shape asks |

## From the other games

With [[Battle_Network_5]]'s or [[Battle_Network_4]]'s ROM read, their areas, songs, viruses, chips, Navis and [[Souls]] join a run. The data and code are theirs, read from the player's ROMs, and moved into BN6's battle engine by the project, each proved against its own game frame by frame. Pairing them with a run (which area stands in for which, what a Navi of another game pays) is the project's.

Falzar's Navis, Crosses and Gigas are in Gregar's ROM and play in runs. Where Gregar lacks a face or a Cross's row for them, the engine makes one from the Navi's own battle sprite as the game starts.

## Online

The [[Net_Square]] is built the same way as a layer, from BN6's own nets and sprites, and [[NetBattles]] are BN6's battle engine on both players' games. The server never runs the game and holds none of it. The screens around it ([[Trade_Central]], the cards) are the engine's, in the PET's look.

## Departures from BN6

A few things differ from BN6 by the developer's decision, each named so that a player knows it is no accident.

![The PET's menu in two columns, every piece BN6's own](shots/pet-menu-columns.png)

- **The [[Library]]** is a screen of the engine's, measured from BN6's pixel for pixel, with a page per game. BN6's own Library holds BN6's chips alone and counts them against chips no run gives. It is the one screen of BN6's the game redraws.
- **The PET's start menu** is BN6's menu laid out again in two columns to make room for the run's entries. Every piece is BN6's, drawn from the game as it runs, and BN6's own menu runs underneath, so each entry opens as BN6 opens it.
- **[[DarkChips]]** are BN6's own four, run by BN6's own code, but BN6 never hands them out this way: the flame that offers them and the 20 max HP a dark battle costs are the run's.
- **ProtoMan's cross** has one slip of BN6's mended: a touch at the end of his crossing dash could leave him on no panel, so that every attack passed through him. A hook gives him his panel back.
- **A's reach** on the net is BN6's own as it comes. Options' A's reach on Wide widens it, and A then turns MegaMan to a Navi or Mystery Data near him ([[Controls#A's_reach]]).

## Notes

- The lines the run adds are English. What a ROM says is in its own language: English from the USA releases, Japanese from [[ROMs#The_Japanese_releases|Japan's]].
- Only Sky and Undernet layers raise rooms: their maps are the only ones with a stair two panels square.
- What the originals draw in front of their floors on the second tile layer (bridges, ornaments, overlapping corners) is left out of generated floors.
- Lan's house is empty of his family, and most of the town's doors lead nowhere.

## See also

- [[Engine]]: how the game is run and directed.
- [[Credits]]: who owns and who made what.
- [[Cyberworld_Endless]]: the game as a whole.
