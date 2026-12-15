---
title: Battle Network 5
summary: What the ROM of Mega Man Battle Network 5 Team Colonel (USA) adds to a run when it stands beside BN6's: six net areas, 25 virus families, its chips, DarkChips and Program Advances, fourteen Navis as guardians and twelve Souls, all fought in BN6's engine.
categories: Project, Other_games
sources: docs/releases/v0.26.0.md, docs/releases/v0.25.0.md, docs/GUIDE.md, docs/multirom/overview.md, docs/multirom/status.md, docs/multirom/how-it-is-built.md, docs/multirom/one-net.md, docs/multirom/families.md, docs/multirom/chip-registry.md, docs/multirom/navis.md, docs/multirom/souls.md, docs/multirom/music.md, docs/multirom/gaps.md, src/core/rom.c, src/core/run.c, src/core/xchips_registry.c, src/core/xchips_pas.c, src/emu/xvirus_bn5.c, src/director/darkchips.h, src/layer/xguardian.c, src/jukebox/jukebox_text.c, src/scenes/scene_title.c
redirects: BN5, Team_Colonel
hatnote: This page is about the optional ROM and what it brings. For the ROM the game cannot do without, see [[ROMs]].
image: shots/bn5-oran.png
caption: Oran Area in a run, in BN5's own tiles
infobox:
  Game: *Mega Man Battle Network 5: Team Colonel* (USA)
  Game code: BRKE
  SHA-1: `5f472f78d8de2df01d5039e045c043cb40969a39`
  Needed: No. BN6's ROM alone plays
  Areas: 6
  Virus families: 25
  Guardians: 14
  Souls: 12
  Songs in the Jukebox: 35
  Not read on: [[PSP]]
  Since: {{v|0.6.0}}
---
**Battle Network 5** joins a run when the ROM of *Mega Man Battle Network 5: Team Colonel* (USA) stands beside BN6's. Its net areas, viruses, chips, Navis and Souls then turn up in the Endless Net in their own tiles and music, and every battle is fought in BN6's engine, where every chip and [[Crosses|Cross]] of the run works. The game needs none of it: without the ROM a run is BN6's alone.

## The ROM

The file is the US Team Colonel, unmodified, dumped from the player's own cartridge. The game tells it by what is in it, not by its name: its size, the game code `BRKE` in its header and its SHA-1, `5f472f78d8de2df01d5039e045c043cb40969a39`. Team ProtoMan, the European and the Japanese versions are refused, each with a line that names it.

| System | Where the ROM goes |
| --- | --- |
| [[PortMaster]] handhelds, [[New_3DS]], [[Nintendo_Switch]], [[PS_Vita]], [[PS4]], [[PS5]] | Beside the BN6 ROM, in the same folder |
| [[Windows]], [[macOS]], [[Linux]], [[Steam_Deck]] | Beside the BN6 ROM, or R on the title for the [[ROMs_screen|ROMs screen]], whose BN5 slot takes it |
| [[Android]], [[iPhone_and_iPad]] | In the folder chosen for the ROMs, or the ROMs screen's slot |
| [[Browser]] | The BN5 slot on the player's page |

Added later, it is found at the next start. As the game starts, a note in the title's top right corner says **BN5 found: its Net joins ours**. The [[PSP]] reads BN6's ROM alone: it has no room for another.

**Older nets** in the run setup's EXTRAS switches the other games' areas, Navis and viruses off and on; the line shows once another game's ROM is read.

## Areas

Six of BN5's net areas stand in for the BN6 [[Areas|areas]] they resemble. Where a run comes to one of those, a coin of the run's seed decides: in about half the runs BN5's area is there in its place.

| BN5's area | In place of | Its guardian |
| --- | --- | --- |
| ACDC Area | Central Area | KnightMan |
| Oran Area | Green Area | ShadowMan |
| SciLab | Sky Area | TomahawkMan |
| End Area | Seaside Area | NumberMan or ToadMan |
| Undernet | The Undernet | Colonel |
| Nebula Area | The Graveyard | None of its own |

Such a layer is drawn in BN5's tiles, with BN5's area music, battle backgrounds and bystanders, and its map objects where it has them, the Security Cube among them. The layout is the generator's, as on every [[Layers|layer]].

## Battles and viruses

The random battles of a BN5 area are BN5's own battle records: its viruses, where they stand and the field they stand on. BN5's battle and boss themes play there.

All 25 of BN5's virus families that BN6 lacks have been moved into BN6's battle engine, each proved against its own game frame by frame: CanGard, Handi, Powie, Bugtank, Dominerd, MetFire, Shakey, NinJoy, Lark, BomBoy, Zomon, Drixol, Batty, Skarab, Draggin, Whirly, Marina, Flashy, Eleogre, Cactikil, WuNote, Appley, BigBrute, TinHawk and Bladia.

Each [[Acts|act]] of a run is about one virus family, named on the act's card, and that family can be BN5's in a BN6 area, more often the deeper the run ([[Encounter_groups]]). Such a battle pays from that family's own rewards. [[Viruses]] lists the families of every game.

## Chips

BN5 has 283 chips. 116 of them BN6 has under the same name, and those stay BN6's. The rest have ids of their own in BN6's chip tables, which the game grows for them: 137 chips BN6 lacks, 7 DarkChips and 20 Program Advances.

Half the chips a layer of BN5's areas hands out, in its Mystery Data and its shops, are BN5's, and in the Undernet's and the Graveyard's acts half come from the other games read. The [[Library]] lists them on BN5's page. [[Chips]] has what is found where.

### DarkChips

Where BN5 dresses an act, the flame of darkness on its middle layer is BN5's own, and it offers BN5's twelve kinds of [[DarkChips]]: BN6's four, the seven BN6 lacks (DarkCirc, DrkLance, DarkWide, DarkMetr, DarkDril, DarkTorn and DrkSonic) and DarkPlus, which BN5's flame alone gives. The price is the run's, as for BN6's: 20 max HP for each battle one is used in.

### Program Advances

Twenty of BN5's [[Program_Advances]] are its own, and fourteen of them form on the Custom screen: InfVulc1, SuprSpr1 to 3, ShakPar1 to 3, CacDanc1 to 3, CsmoPris, WildBird, Football and BigNoise. Ten more (GigaCan1 to 3, H-Burst, LifeSrd, GreatYo, PitHoky, PoisPhar, TimeBom+ and BodyGrd) BN6 has under the same name, and they are BN6's.

## Navis

![A Navi of BN5's guards one of its areas](shots/bn5-guardian.png)

In about half the runs a Navi of Team Colonel's guards the BN5 area he belongs to, in the table above. From act 2 a second coin puts his Team ProtoMan partner in his place:

| Team Colonel | Team ProtoMan |
| --- | --- |
| KnightMan | MagnetMan |
| ShadowMan | GyroMan |
| NumberMan | SearchMan |
| TomahawkMan | NapalmMan |
| ToadMan | Meddy |
| Colonel | DarkProto, BN5's ProtoMan |

Team Colonel's ROM draws none of the first five partners on the net, so they stand there in a HeelNavi's body; their battles are their own. The Undernet's and the Graveyard's acts draw their [[Guardians|guardians]] from both games' Navis, all twelve of these among them, and there alone Nebula's LarkMan and GridMan.

A Team Colonel Navi leaves his Navi chip in his Guardian Data, a partner a chip of his Soul's kind, and LarkMan and GridMan their Navi chips. BN5's five Darkloids, BlizzardMan, ShadeMan, CloudMan, DarkMegaMan and CosmoMan, hold the dark layers of [[Liberation_Missions]].

## Souls

![UNITE on BN6's Custom screen](shots/bn5-unite.png)

Beaten in a run that plays SOUL BN5 as its [[Forms|form]], one of the twelve gives his Soul, and MegaMan can UNITE with it on the Custom screen in every battle after: KnightSoul, ShadowSoul, NumberSoul, TomahawkSoul, ToadSoul and ColonelSoul, and MagnetSoul, GyroSoul, SearchSoul with its SHUFFLE, NapalmSoul, MeddySoul with her capsules, and ProtoSoul. They run in BN6's engine by BN5's rules, Chaos Unison and its Dark Soul included. LarkMan and GridMan have no Soul. [[Souls]] has each one.

## Music

A BN5 area plays BN5's net or Undernet theme, its battles BN5's battle and boss themes, a guardian's prelude there BN5's Before the Boss, and a battle won there BN5's victory songs. Dark layers take BN5's Liberation cues. Players can collect 35 of BN5's songs for the [[Jukebox]].

## Online

Online, BN5's ROM is part of the [[NetPass]]'s full set, with BN6's and [[Battle_Network_4|BN4's]]: the Arena, Trade and DeepNet stamps need all three. In a [[NetBattles|NetBattle]] a MegaMan fights with the BN5 chips in his folder and his Souls. The [[Net_Square]] itself asks for BN6 alone.

## Not moved yet

- BN5's towns, its comps and homepages, and their music.
- Team ProtoMan's own ROM, which is refused; its six Navis and Souls come from Team Colonel's.
- Team ProtoMan's Navi chips, and six of BN5's Program Advances that never form.
- Bass and Nebula Grey, and the DS version's Navis.
- Most of BN5's NaviCust programs; SoulT+1 is in.

## History

- {{v|0.6.0}}: Battle Network 5 joins the runs.
- {{v|0.20.0}}: [[Battle_Network_4]] joins beside it.
- {{v|0.21.0}}: the NetPass's full set becomes three games.
- {{v|0.25.0}}: SOUL BN5 became a form for the whole run.
- {{v|0.26.0}}: DarkMegaMan joined the dark layers. Bass and Nebula Grey can appear on the crowned route.

## Gallery

![SciLab](shots/bn5-scilab.png)
![BN5's Undernet](shots/bn5-undernet.png)
![Nebula Area](shots/bn5-nebula.png)
![BN5's viruses in BN6's engine](shots/bn5-viruses.png)
![A Soul Unison](shots/bn5-soul.png)
![The Library's BN5 page](shots/library-bn5.png)
