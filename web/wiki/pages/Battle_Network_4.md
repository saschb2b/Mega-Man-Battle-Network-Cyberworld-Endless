---
title: Battle Network 4
summary: What the ROM of Mega Man Battle Network 4 Red Sun (USA) adds to a run when it stands beside BN6's: five net areas, nine virus families, 77 chips and seventeen Program Advances, guardians and legends, and a tournament of three Navis in a row on BN4's own bracket.
categories: Project, Other_games
sources: docs/releases/v0.26.0.md, docs/releases/v0.25.0.md, docs/GUIDE.md, docs/multirom/overview.md, docs/multirom/status.md, docs/multirom/bn4.md, docs/multirom/bn4-chips.md, docs/multirom/bn4-navis.md, docs/multirom/bn4-souls.md, docs/multirom/bn4-tournament.md, docs/multirom/families.md, docs/multirom/gaps.md, docs/game/meta/forms.md, src/core/rom.c, src/core/run.c, src/core/run_tourney.c, src/core/xchips_registry_bn4.c, src/core/xchips_pas_bn4.c, src/core/xchips.h, src/emu/xvirus_bn4.c, src/layer/bracket.c, src/layer/xguardian_bn4.c, src/jukebox/jukebox_text.c, src/scenes/title_setup.c
redirects: BN4, Red_Sun
hatnote: This page is about the optional ROM and what it brings. For the ROM the game cannot do without, see [[ROMs]].
image: shots/bn4-acdc.png
caption: BN4's ACDC Area in a run
infobox:
  Game: *Mega Man Battle Network 4: Red Sun* (USA)
  Game code: B4WE
  SHA-1: `a97e96a7da03abd70f7953328e511b9fa29179f1`
  Needed: No. BN6's ROM alone plays
  Areas: 5
  Virus families: 9
  Guardians: 9 area Navis, plus LaserMan and the seasonal ColdMan
  Chips that play: 77, and 17 Program Advances
  Songs in the Jukebox: 34
  Not read on: [[PSP]]
  Since: {{v|0.20.0}}
---
**Battle Network 4** joins a run when the ROM of *Mega Man Battle Network 4: Red Sun* (USA) stands beside BN6's. Its net areas, viruses, chips and Navis turn up in the Endless Net as the older Net, fought in BN6's engine, and now and then a layer holds its tournament. It goes in wherever [[Battle_Network_5]] does, with it or without it.

## The ROM

The file is the US Red Sun, unmodified, dumped from the player's own cartridge. The game tells it by its size, the game code `B4WE` in its header and its SHA-1, `a97e96a7da03abd70f7953328e511b9fa29179f1`, never by its name. Blue Moon and the Japanese versions are refused, each with a line that names it.

It goes where BN5's ROM goes: beside the BN6 ROM on a handheld or a console, the BN4 slot of the [[ROMs_screen|ROMs screen]] (R on the title) on a PC, a Mac, a phone or a tablet, and its slot on the player's page in the [[Browser|browser]]. The title's note then says **BN4 found: its Net joins ours**, or with both, **BN5 + BN4 found: both join ours**. A [[New_3DS]] reads both extra ROMs since {{v|0.24.1}}; the [[PSP]] reads BN6's alone.

**Older nets** in the run setup's EXTRAS switches the other games' areas, Navis and viruses off and on.

## Areas

BN4's five net areas stand in for the BN6 [[Areas|areas]] they resemble. A coin of the run's seed decides for each: with BN4 alone, its area is there in about half the runs that come to that place. Where BN5 has an area for the same place its coin is tossed first, so BN5's is there in half the runs, BN4's in a quarter and BN6's own in a quarter.

| BN4's area | In place of | Its guardians |
| --- | --- | --- |
| ACDC Area | Central Area | GutsMan or AquaMan |
| Town Area | Seaside Area | FireMan or Roll |
| Park Area | Green Area | WoodMan |
| The net of far countries | Sky Area | ThunderMan or WindMan |
| Undernet | The Undernet | SearchMan or JunkMan |

Such a layer is drawn in BN4's tiles, which keep their 256 colours, before BN4's own backdrop. It plays BN4's net theme, or its Undernet's, and its battles BN4's battle backgrounds and battle themes. Its bystanders are BN6's, as are a guardian's prelude and the victory songs.

## Battles and viruses

The random battles of a BN4 area are BN6's. BN4's viruses come by another road: nine of its families that neither BN6 nor BN5 has are moved into BN6's battle engine and join the families an [[Acts|act]] can be about, or stand beside the act's virus, in every game's areas ([[Encounter_groups]]): Billy, Spikey, Shrimpy, Walla, Elmperor, CirKill, VolGear, Kilby and MagTect. MegaMan names them as the older Net's the first time. Each pays from BN4's own rewards.

BN4's Mettaur and Melody are moved too, for Roll's battle alone, which calls them. [[Viruses]] lists the families of every game.

## Chips

BN4 has 388 chip records. The game's registry holds 174 chips and 19 Program Advances among them that neither BN6 nor BN5 has under the same name.

| Chips of BN4's own | Count |
| --- | --- |
| Play in BN6's battles | 77: 73 Standard, 4 Mega |
| Dark chips, moved but never handed out | 8 |
| Not moved yet | 89 |

Half the chips a layer of BN4's areas hands out are BN4's, and the [[Library]] lists them on BN4's page. A chip of BN4's that does not play yet is never left as a dead card: where a battle's reward would be one, it pays 200 zenny. BN4's dark chips stay out of a run. [[Chips]] has what is found where.

### Program Advances

Seventeen of BN4's [[Program_Advances]] form on the Custom screen: HeatSprd, BubSprd, FlmCros1 to 3, PitRng1 to 3, BstFang1 to 3, PitHoky1 to 3 and MagShok1 to 3. DarkNeo and P.Driver do not form yet.

## Navis

![A Navi of BN4's guards its area](shots/bn4-guardian-fight.png)

In half the runs where BN4 dresses an area, one of that area's Navis guards it, in the table above; a second coin picks between two. In the Undernet's and the Graveyard's acts the area's two join the pool the [[Guardians|guardians]] are drawn from.

| Navi | His Guardian Data's chip |
| --- | --- |
| GutsMan | His own Navi chip, its SP from act 4 |
| AquaMan | SpoutMan's |
| FireMan | HeatMan's |
| Roll | CircusMan's |
| WoodMan | TomahawkMan's |
| ThunderMan | ElecMan's |
| WindMan | TenguMan's |
| SearchMan | EraseMan's |
| JunkMan | DustMan's |
| LaserMan | His own, in BN4’s Undernet |
| ColdMan | His own, in December |

In the endless net, crowned routes can lead to [[Super_bosses#Legends|Bass or Duo]].

Eight of them leave the Navi chip of a BN6 Navi of their kind, since their own chips are among those not moved yet.

## The tournament

![BN4's bracket screen, with a run's Navis on it](shots/bn4-bracket.png)

BN4's ROM also brings a [[Tournament|tournament]]. On an act's first layer, about one act in four from act 2, a Mr.Prog runs one on a ring of its own, off the way: three Navis in a row, entered once or left alone. The rounds are shown on BN4's own bracket screen, moved into BN6 with BN4's tournament song, under the names of BN4's own tournaments, and each one a run wins makes the next a bigger one: the Den Battle Tournament, the Eagle, the Red Sun, then the Free Tournament.

The entrants are BN6's Navis, BN5's six where its ROM is read, and sixteen of BN4's: the nine guardians and BurnerMan, SparkMan, TopMan, ColdMan, MetalMan, KendoMan and VideoMan. None is the act's guardian, who waits in his arena as ever. A round lost leaves MegaMan with 1 HP and out of it, and the run goes on; only the champion is paid, in Navi chips and a full heal. **Tournament** in the run setup's EXTRAS switches it off.

## Souls

BN4's twelve Souls, Red Sun's six and Blue Moon's six, which Red Sun's ROM also holds, are moved onto the same form of BN6's engine that BN5's [[Souls]] run on. A run plays them as its form: SOUL BN4 on the setup's FORM row, which opens once a Navi of BN4's has fallen as a guardian, with the BN5 ROM beside BN4's ([[Forms#The_FORM_row]]). There a Navi of BN4's gives his own Soul.

## Music

BN4's net and Undernet themes, its battle and boss themes and its tournament song play in a run. Players can collect 34 of BN4's songs for the [[Jukebox]].

## Online

BN4's ROM is the third game of the [[NetPass]]'s full set: the Arena, Trade and DeepNet stamps need BN6's, BN5's and BN4's. A BN4 chip that plays can be traded and fought with in a [[NetBattles|NetBattle]].

## Not moved yet

- 89 of BN4's own chips, two Program Advances and its dark chips in a run.
- Six of BN4's eighteen new Navis.
- BN4's own battle records and bystanders on its areas, and its towns.
- Blue Moon's ROM, which is refused.

## History

- {{v|0.20.0}}: Battle Network 4 joins the runs.
- {{v|0.21.0}}: it joins the NetPass's full set.
- {{v|0.24.1}}: the New 3DS reads BN4's ROM beside BN5's.
- {{v|0.25.0}}: SOUL BN4 became a form for the whole run. The tournament moved to its own ring.
- {{v|0.26.0}}: LaserMan and the December guest ColdMan can guard deep acts. Four more Navis joined the tournament. Bass and Duo can appear on a crowned route.

## Gallery

![Town Area](shots/bn4-town.png)
![The net of far countries](shots/bn4-countries.png)
![A chip of BN4's in a BN6 battle](shots/bn4-chip-meteors.png)
![HeatSprd, a Program Advance of BN4's](shots/bn4-pa-heatsprd.png)
![A round of the tournament](clips/bn4-tourney.gif)
![The Library's BN4 page](shots/library-bn4.png)
