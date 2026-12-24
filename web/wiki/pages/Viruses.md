---
title: Viruses
summary: The virus families a run's random battles draw on, 29 of BN6's, 25 of Battle Network 5's and 17 of Battle Network 4's, with the act each can join and what its own reward row pays.
categories: Viruses
sources: docs/game/virus-partner.md, docs/GUIDE.md, docs/game/progression/bn6-data.md, docs/game/progression/encounter-groups.md, docs/game/progression/encounter-groups-measured.md, docs/multirom/families.md, docs/multirom/status.md, src/core/group_pool.c, src/core/loot.c, src/emu/xvirus_bn5.c, src/emu/xvirus_bn4.c
redirects: Virus, Virus_families
hatnote: For battle groups see [[Encounter_groups]]. For virus teams see [[Virus_Battler]]. For partners and evolution see [[Virus_Den]].
image: shots/bn5-viruses.png
caption: Battle Network 5's viruses in a BN6 battle
infobox:
  Kind: Class page
  Families: 71 with every ROM read
  BN6: 29
  BN5: 25
  BN4: 17, fifteen of them fought on their own
  Engine: BN6's, for every one of them
---
**Viruses** are the foes of a [[Run|run]]'s random [[Battles|battles]]. They are the original games' own: BN6's 29 families, and with [[Battle_Network_5|Battle Network 5]]'s or [[Battle_Network_4|Battle Network 4]]'s ROM beside BN6's, 25 and 17 more, each moved into BN6's battle engine so that every [[Crosses|Cross]], [[Chips|chip]] and [[Souls|Soul]] of the run works against it.

A family's own data (its HP, its attacks, its versions' names) is its game's; [The Rockman EXE Zone's wiki](https://www.therockmanexezone.com/wiki/) has it. This page says when a run meets a family and what it pays.

## In a run

How hard a battle is depends on how deep the run is, not on the area. A layer's battles hold the viruses of its [[Areas|area]], but at the versions the [[Acts|act]] takes: V1 at first, then V2, V3 and SP as the run goes down. A battle never holds more than MegaMan can be expected to handle at that point, and the first battles of a run and the first after each [[Guardians|guardian]] are gentler.

Each act is also about one family, its signature, named on the act's card ("BombCorn signal"): the first layer meets it alone, the second beside a partner, the third in a battle built around it. The signature can come from any game whose ROM is read, more often from outside the area the deeper the run is. [[Encounter_groups]] has the rules.

A family can join an act once two things hold:

- **Its place in its own game is reached.** A family its game keeps for the surface can come from act 1; one of its Undernet from act 3; one of its last areas (BN6's Graveyard, BN5's Nebula Area) from act 5. After the first cycle of the [[Endless_Net|endless net]], all are in.
- **One of its versions fits the act**: no more HP than the act's battles carry, and no hit past the act's cap.

That gives each act this many families to draw on:

| ROMs read | Act 1 | Act 2 | Acts 3 and 4 | Acts 5, 6 and the Nest |
| --- | --- | --- | --- | --- |
| BN6 alone | 11 | 15 | 22 | 27 |
| BN6 and BN5 | 25 | 31 | 44 | 51 |
| BN6 and BN4 | 24 | 28 | 37 | 42 |
| All three | 38 | 44 | 59 | 66 |

Five families are left out of these acts: those their games bind to special panels or keep for a place the acts do not reach, and the two of BN4's that only a Navi summons.

## Rewards

A random battle pays as BN6 pays: the Busting Level picks an entry from the reward row of one of the viruses fought, a chip, zenny or HP. Every family keeps its own game's row, wherever it is met.

In a battle built around an act's signature, the pick is handed the signature alone, at the version fought. So a signature from another area or another game opens a row the area's own battles never pay from. Where a row names a dark chip, the battle pays 200 zenny in its place ([[Chips#Other_games'_chips]]).

The tables below give, of the ten entries a healthy MegaMan draws from, how many are chips, at a family's first and at its top version.

## Battle Network 6

BN6's 29 families fight where BN6 sets them. The areas a run walks, with the families their battles mostly hold:

| Area | Mostly |
| --- | --- |
| Robot Control Comp | Mettaur, Gunner, Champy, OldStov |
| Central Area | Mettaur, Gunner, Champy, OldStov, Swordy, Quaker |
| Aquarium HP, Aquarium Comp | Piranha, Puffy, Quaker, StarFish |
| Seaside Area | Piranha, Puffy, Swordy |
| Judge Tree Comp | Armadill, Cragger, HonyBmbr, Shrubby |
| Green Area, Green HP | BombCorn, HonyBmbr, Armadill |
| Mr. Weather Comp | Catack, FgtrPlne, PulsBulb, ScarCrow |
| Sky Area, Sky HP | FgtrPlne, ScarCrow, Catack, Gunner |
| Undernet | BigHat, SnakeArm, DarkMech |
| The Nest | HeadyA, Nghtmare, ErthDrgn |

Sixteen of the 29 are the surface's, six the Undernet's and seven the Graveyard's and deeper. Most rows hold two to five chips in ten.

Each of the 29, with the first act of a first cycle that can hold it: its place in BN6 reached, and its V1 inside the act's HP and under its cap on a hit.

| Family | Element | Its game sets it on | Joins from | Chips in ten, V1 to top |
| --- | --- | --- | --- | --- |
| Mettaur | None | The surface | Act 1 | 4 to 3 |
| Piranha | Aqua | The surface | Act 1 | 3 |
| HeadyA | None | The Graveyard and deeper | Act 5 | 3 |
| Swordy | None; Fire and Aqua in its later versions | The surface | Act 1 | 3 to 2 |
| KillrEye | Elec | The Undernet | Act 3 | 4 to 2 |
| Quaker | None | The surface | Act 1 | 3 |
| Catack | None | The surface | Act 2 | 2 |
| Champy | Fire | The surface | Act 2 | 5 to 3 |
| WindBox | None | A place the acts do not reach | Never joins | 3 |
| Trumpy | None | The surface | Act 3 | 5 to 4 |
| OldStov | Fire | The surface | Act 1 | 4 to 3 |
| HntdCndl | Fire | The Undernet | Act 3 | 3 to 4 |
| Kettle | None | The Graveyard and deeper | Act 5 | 0 to 2 |
| Puffy | Aqua | The surface | Act 2 | 2 |
| StarFish | Aqua | The surface | Act 1 | 3 to 2 |
| ErthDrgn | Fire; Elec and Aqua in its later versions | The Graveyard and deeper | Act 5 | 2 |
| ScarCrow | Elec | The surface | Act 2 | 3 to 2 |
| PulsBulb | Elec | The Undernet | Act 3 | 3 |
| BigHat | None | The Undernet | Act 3 | 3 to 2 |
| BombCorn | Wood | The surface | Act 1 | 5 to 3 |
| Shrubby | Wood | The Graveyard and deeper | Act 5 | 5 to 2 |
| HonyBmbr | Wood | The surface | Act 1 | 4 to 3 |
| Gunner | None | The surface | Act 1 | 3 to 2 |
| FgtrPlne | None | The surface | Act 1 | 2 |
| DarkMech | None | The Undernet | Act 3 | 2 |
| SnakeArm | None | The Undernet | Act 3 | 2 |
| Armadill | None | The surface | Act 1 | 3 |
| Cragger | None | The Graveyard and deeper | Act 5 | 2 |
| Nghtmare | None | The Graveyard and deeper, on special panels alone | Never joins | 3 |

## Battle Network 5

All 25 of Team Colonel's families that were moved. On a layer one of BN5's areas dresses, the random battles are BN5's own records; elsewhere a family comes as an act's signature or its partner.

| Family | Element | Its game sets it on | Chips in ten, V1 to top |
| --- | --- | --- | --- |
| CanGard | None | The surface | 5 to 3 |
| Handi | None | The surface | 3 to 2 |
| Powie | None | The surface | 4 to 2 |
| BugTank | None | The surface | 2 |
| Dominerd | None | Nebula Area | 3 |
| MetFire | Fire | The surface | 2 |
| Shakey | Elec | The Undernet | 4 to 3 |
| Ninjoy | None | No area a run takes | 4 to 3 |
| Lark | Aqua | The Undernet | 4 to 3 |
| Bomboy | None | No area a run takes | 2 |
| Zomon | None | No area a run takes | 4 to 2 |
| Drixol | None | The surface | 4 to 2 |
| Batty | None | The surface | 3 |
| Skarab | None | The Undernet | 3 to 2 |
| Draggin | Fire | The Undernet | 2 |
| Whirly | Aqua | The surface | 4 to 3 |
| Marina | Aqua | The surface, on special panels alone: never joins | 3 to 2 |
| Flashy | Elec | Nebula Area | 4 to 2 |
| Eleogre | Elec | The Undernet | 3 |
| Cactikil | Wood | The surface | 5 to 3 |
| WuNote | Wood | The Undernet | 3 to 2 |
| Appley | Wood | No area a run takes | 2 |
| BigBrute | None | No area a run takes | 8 |
| TinHawk | None | No area a run takes | 8 |
| Bladia | None | No area a run takes | 8 |

## Battle Network 4

Fifteen of BN4's families fight on their own. BN4's areas keep BN6's battles, so its families come as an act's signature or partner, in BN6's areas and in BN5's too. MegaMan names them as the older Net's the first time.

| Family | Element | Its game sets it on | Chips in ten, V1 to top |
| --- | --- | --- | --- |
| Billy | Elec | The surface | 5 to 3 |
| Spikey | Fire | The surface | 5 to 2 |
| Shrimpy | Aqua | The surface | 5 to 3 |
| Walla | None | The surface | 3 to 2 |
| Elmperor | None | The Undernet | 3 to 4 |
| CirKill | None | The surface | 2 |
| VolGear | Fire | The surface | 2 |
| Kilby | Wood | The surface | 3 to 2 |
| MagTect | Elec | The surface | 3 to 2 |
| Spidy | Wood | The Undernet | 4 |
| Boomer | None | The surface | 4 to 3 |
| Dharma | None | The surface | 4 to 2 |
| Weather | None | The surface | 3 to 4 |
| Moloko | None | The surface | 2 |
| Gaia | None | The surface | 2 |
| Mettaur, Melody | None | Summoned by a Navi alone | Never an act's signature |

## History

- {{v|0.12.0}}: Battle Network 5's families fight in BN6's engine.
- {{v|0.21.0}}: every act has its virus, named on its card, and its battles pay from that family's row; Battle Network 4's nine families join the acts.
- {{v|0.29.0}}: six more of Battle Network 4's: Spidy, Boomer, Dharma, Weather, Moloko and Gaia.

## Gallery

![An act's card names its signature](shots/groups-act-card.png)
![The third layer's battle, built around the signature](shots/groups-beat-3-fight.png)
![VolGear, one of Battle Network 4's](shots/bn4-volgear.png)
![MegaMan meets the older Net's viruses](shots/bn4-old-viruses.png)
