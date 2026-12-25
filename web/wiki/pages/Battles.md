---
title: Battles
summary: A run's battles are BN6's own, fought in BN6's engine; the run decides only which viruses come, held to limits that rise with depth, and adds a few finds to what BN6 pays.
categories: Gameplay
sources: docs/GUIDE.md, docs/game/progression/structure.md, docs/game/progression/status.md, docs/game/progression/encounter-groups.md, docs/game/economy/decided.md, src/core/pacing.c, src/core/loot.c, src/director/battle_floor.c
redirects: Battle, Random_battles
hatnote: This page is about which battles a run brings and what they pay. The battle itself is BN6's and is not described here.
image: shots/battle.png
caption: A random battle: BN6's own
infobox:
  Rolled by: BN6's own step counter
  Viruses: The area's own, and the act's [[Encounter_groups|group]]
  Difficulty: Set by depth, not by the area
  Pay: BN6's reward rows, by Busting Level
  At least: One a layer
  Since: {{v|0.1.0}}
---
A run's **battles** are BN6's: its random encounters, its Custom screen, its Busting Level and its rewards, run from the ROM. What the run decides is which formation comes on which [[Layers|layer]], and that is what this page describes.

## Where battles come from

| Battle | Where |
| --- | --- |
| A random battle | Rolled by BN6's step counter as MegaMan walks. Its formation is one of the area's own, or the act's [[Encounter_groups|encounter group]]. In the Undernet and Sky Area HeelNavis start it instead ([[Area_games]]) |
| A Server's challenge | A marked, optional battle, from the second layer of a run on |
| A [[Guardians|guardian]] | The arena at an act's end, BN6's own boss battle |
| A gate's Navi | A sealed gate's SP Navi; Bass behind the golden gate ([[Super_bosses]]) |
| An event's | A [[Liberation_Missions|Liberation Mission]]'s panels, a [[Tournament|tournament]]'s rounds, a [[Link_Relay]]'s Real Operation test, the [[Rival|rival]]'s duel, a [[Glitch_layer|glitch layer]]'s copy |

In an area of [[Battle_Network_5]] or [[Battle_Network_4]] the random battles are that game's own records, fought in BN6's engine.

Every other layer without a guardian has at least one random battle: a layer still without one a quarter of the way through has BN6's roll read at its best odds, and on the few that still miss it the exit pad stays shut until the battle it owes is fought.

## How they scale

Depth decides how hard a battle is; the area decides which viruses fight. Nothing is multiplied: every virus is one of its game's own, at a version its game has.

Each [[Acts|act]] has a band for the viruses' HP together and a cap on the hardest single hit, both measured against the max HP MegaMan is expected to have by then (the cap is about 40% of it, a third in act 1). For each formation an area offers, the engine takes the highest virus version, up to the act's, at which the formation fits. One that does not fit even at V1 is left out on that layer.

| Act | Virus HP a battle | Hardest hit | Versions |
| --- | --- | --- | --- |
| 1 | 90 to 160 | 30 | V1 |
| 2 | 150 to 280 | 80 | V1 |
| 3 | 200 to 360 | 120 | V1 to V2 |
| 4 | 280 to 420 | 160 | V2 |
| 5 | 350 to 500 | 200 | V2 to V3 |
| 6 | 400 to 580 | 240 | V3 |
| Nest | 450 to 650 | 280 | V3, SP |

After the Nest the band and the cap rise by a quarter each cycle and the versions by one ([[Endless_Net#Cycles]]). [[Threat]] 1 raises the versions by one from act 2.

### Easing in

The first two battles of a run, and every battle on the first layer after a guardian, come from the lower half of the band, with two thirds of its hardest hit and two viruses at most; the run's very first battle keeps one virus alone. The same formation does not come twice in a row, and a battle that shares a family with the last one is a third as likely.

### Other rules

- No battle before the Undernet holds two DarkMechs.
- A rare virus may take one place from act 3 on, in 3% of battles and 2% more each later cycle, and only where the battle still fits the band.
- Areas with few kinds of virus of their own (Sky HP, Green HP, the Aquarium Comp, ACDC HP) borrow some battles from the area they stand in.
- The Gentle helper keeps every battle in the gentler half.

## The Server's challenge

A Server holds a strong virus signal: the next act's band, one version up, fought at the layer's own depth. It is the act's hardest constellation around its signature family. A win pays a pick of one from four, three chips and a [[NaviCust]] program, all named in the offer, on top of BN6's own reward ([[Rewards]]). Running from it leaves it standing: only a win pays. From act 4 it may hold the area's SP Navi instead; on threat 5, from act 1.

## What they pay

Rewards follow the Busting Level as in BN6, uncapped: the reward comes from BN6's own row for one of the enemies. In an encounter group's battle the row read is the signature family's, at the version fought.

Three things are added:

- **The folder's codes.** From act 2 a share of the rewards comes in one of the codes the folder holds most, where the chip comes in it: none in act 1, all of them by the last act before the Nest ([[Zenny#The_opening_plan]]).
- **BugFrags.** A battle won with bugs on the [[NaviCust]]'s board pays a BugFrag a bug level, five at most.
- **A green Mystery Data on the field.** In about one battle in forty a green [[Mystery_Data]] sits on the enemies' side. It breaks at the first hit, from either side; still there when the battle ends, it gives a rare find besides the reward.

![A green Mystery Data on the enemies' side](shots/depth-battle.png)

## History

- {{v|0.1.0}}: BN6's battles, chosen by depth.
- {{v|0.3.0}}: the green Mystery Data on a battlefield.
- {{v|0.17.0}}: a Server pays a pick of three chips.
- {{v|0.21.0}}: encounter groups.
- {{v|0.30.0}}: lookouts and patrols in place of the random battles in the Undernet and Sky Area.
