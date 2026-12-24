---
title: Areas
summary: The 44 areas whose style a layer of a run can take, 19 of Battle Network 6's, 6 of Battle Network 5's and 19 of Battle Network 4's, with the acts each comes in, its music and its guardians.
categories: Areas
sources: docs/releases/v0.29.0.md, docs/releases/v0.28.0.md, docs/world/level-design/overview.md, docs/world/level-design/generator.md, docs/world/level-design/identity.md, docs/world/level-design/bn4-homepages.md, docs/world/level-design/arrivals.md, docs/world/level-design/props.md, docs/world/level-design/heights.md, docs/world/level-design/set-pieces.md, docs/game/progression/structure.md, docs/multirom/one-net.md, docs/multirom/bn4.md, docs/GUIDE.md, src/core/pacing.c, src/core/run.c, src/core/rom.c, src/net/net_layouts.c
redirects: Area, Net_areas
---
**Areas** are the styles a [[Layers|layer]] of the net is built in: every layer of a [[Run|run]] takes the tiles, layouts, battles, music and guardians of one of the original games' net areas. There are 44: 19 of Battle Network 6's (8 net areas, 11 comps and homepages), and with the other games' ROMs read, 6 of [[Battle_Network_5|Battle Network 5]]'s and 19 of [[Battle_Network_4|Battle Network 4]]'s (6 net areas, 13 comps and homepages), which stand in for the BN6 areas they resemble.

![A layer in the style of Sky Area](clips/sky.gif)

## How a layer takes an area's style

No layer is one of Capcom's maps. Each is generated from the run's seed and drawn with what the engine learns from the area's own maps in the player's ROM: its floor and walkway tiles, its pads, stairs, arrow panels and the objects that stand on it.

- **Layouts.** Each area has one to three layouts after its own maps (Central Area's trail and comb, Green Area's ladder of planks, the Graveyard's slabs), and an act's three layers take them in a shuffled order.
- **A signature room.** Every layer has one room to remember it by, its biggest, drawn from a small pool per area: Central Area's crater, Sky Area's ring road, the Undernet's court. The way from the arrival to the exit, or to the guardian's arena, runs through it, and an act does not use one twice while the area has another.
- **Landmarks and props.** The area's own objects furnish the layer as its maps place them: Green Area's giant cybertree, the Undernet's statue between its braziers, the Graveyard's monument and gravestones, rows of cybertrees past a room's rim, the WELCOME sign by the Net Dealer's counter.
- **Arrivals.** An act's three layers arrive at three different sides of the screen, and MegaMan faces along the way's first leg, so the walk does not always run down the screen.
- **Heights.** Where the area's maps climb, a layer raises rooms and reaches them by the area's own stairs or ladders.
- **[[Set_pieces|Set pieces]].** A layer holds the interactables BN6's maps of that area hold (Rush's gaps, teleport pads, security cubes, Link Navi obstacles, arrow lanes, invisible paths, purple Mystery Data, the Undernet's doors), each area repeating its own few.
- **Battles, music and guardians.** The random battles and battlefields are the area's own, held to the act's band ([[Battles]]). The map plays the area's theme, and each area keeps a pool of Navis its [[Guardians|guardian]] is drawn from.

MegaMan walks a layer exactly as BN6 walks him.

## When each comes

The areas whose viruses come late in BN6 come late in a run. The seed draws the four surface [[Acts|acts]] from three tiers:

| Tier | Areas | Acts |
| --- | --- | --- |
| Opening | Central Area, RoboDog Comp, Seaside Area | 1, 2 |
| Middle | Green Area, Judge Tree Comp, Aquarium Comp, Robot Control Comp, Lab Comps, Aquarium HP, Green HP, Sky HP | 2, 3 |
| Late | Sky Area, Mr. Weather Comp, ACDC HP, CopyBot's Comp | 3, 4 |

Act 1 draws from the opening tier, act 2 from opening or middle, act 3 from middle or late, act 4 from late; no area comes twice in a run. From act 2 the fork in [[Lan's_HP]] offers a second area of the same tiers, with a guardian of its own. The short net ends after act 3 at the [[Nest]] on layer 10. The [[Endless_Net|endless net]] goes on through its fourth act to the [[Undernet]] (act 5), the [[Graveyard]] (act 6) and the Cybeast's den on layer 19, then starts again, harder.

Two more places lie off the way: an Undernet side layer, chosen at an act's first exit pad in its second layer's place ([[Layers#The_way_on]]), and the [[Secret_Area]] behind the golden gate.

## Battle Network 6

### Net areas

| Area | Acts | Layouts | Its own | Music | Guardians' pool |
| --- | --- | --- | --- | --- | --- |
| [[Central_Area|Central Area]] | 1, 2 | Trail, Field, Comb | A crater or a plaza; an avenue of cybertrees | The Net | BlastMan, ElecMan, ChargeMan |
| [[Seaside_Area|Seaside Area]] | 1, 2 | Field, Route | A great ragged field or a lagoon; a BBS; arrow lanes, a toll barrier | Aquarium Comp | DiveMan, SpoutMan, ElecMan, HeatMan |
| [[Green_Area|Green Area]] | 2, 3 | Ladder, Route | A grove with the giant cybertree, or a grass plaza; potted bushes; teleports | Judge Tree Comp | TomahawkMan, GroundMan, ChargeMan |
| [[Sky_Area|Sky Area]] | 3, 4 | Hub, Route | A ring road or an octagonal plaza; the longest Rush gaps | Mr.Weather Comp | ElementMan, JudgeMan, TenguMan, ElecMan |
| [[Undernet|Undernet]] | 5; 3 by the short net's dark way; side layers | Web, Catwalks, Crosses | A court with the statue and its braziers, or a great plus; number and skull doors | Undernet | ProtoMan, SlashMan, HeatMan |
| [[Graveyard|Graveyard]] | 6 | Slabs, Web | A slab with a line of holes; the monument, gravestones; all five Link Navi obstacles | Graveyard | EraseMan, DustMan, SlashMan |
| [[Secret_Area|Secret Area]] | Behind the golden gate | Web, Route, Hub | A court with the statue; no set pieces; Bass | Pavilion Comp | ProtoMan SP, then Bass |
| [[Nest|Cybeast Nest]] | Layer 10 (short net), layer 19 (endless net) | Crosses, Slabs | The Underground's plus or its slabs; the run's end | Cybeasts | SlashMan, EraseMan, ProtoMan; the Cybeast Gregar in the endless net |

Music is named as the [[Jukebox]] lists each song.

### Comps and homepages

| Area | Acts | Layouts | Its own | Music | Guardians' pool |
| --- | --- | --- | --- | --- | --- |
| [[RoboDog_Comp]] | 1, 2 | Field, Route, Crosses | Orange fields crossed by green walkways | The Net | CircusMan, BlastMan, Colonel |
| [[Lab_Comps]] | 2, 3 | Crosses, Route, Web | Blue fields, pink walkways | The Net | Colonel, JudgeMan, BlastMan |
| [[Robot_Control_Comp]] | 2, 3 | Route, Crosses | Long white slabs on circuit walkways; robot figures and wires | Robot Control | HeatMan, BlastMan, ChargeMan |
| [[Aquarium_Comp]] | 2, 3 | Catwalks | A maze of water channels between glass pads on legs | Aquarium Comp | ElecMan, SpoutMan, DiveMan |
| [[Judge_Tree_Comp]] | 2, 3 | Catwalks | A maze of brick catwalks, round stump pads, planters | Judge Tree Comp | SlashMan, TomahawkMan, JudgeMan |
| [[Mr._Weather_Comp]] | 3, 4 | Field | One great lavender slab, conveyor belts as walkways, clouds | Mr.Weather Comp | EraseMan, TenguMan, ElementMan |
| [[CopyBot's_Comp]] | 3, 4 | Route, Web, Catwalks | Purple plateaus on pods, reached by ladders; claws | Pavilion Comp | Colonel, CircusMan, ProtoMan |
| [[Aquarium_HP]] | 2, 3 | Hub, Route, Crosses | Pink floors, teal walkways | The Net | CircusMan, ElementMan, DiveMan |
| [[Green_HP]] | 2, 3 | Crosses, Route, Hub | Brown floors, green walkways | The Net | SlashMan, GroundMan, TomahawkMan |
| [[Sky_HP]] | 2, 3 | Crosses, Route, Hub | Purple floors, cyan walkways | The Net | EraseMan, DustMan, ElementMan |
| [[ACDC_HP]] | 3, 4 | Crosses, Route, Hub | Yellow floors, grey walkways | The Net | HeatMan, ChargeMan, BlastMan |

Their set pieces are a security cube with its P-Code and purple Mystery Data; Judge Tree Comp adds arrow lanes and ACDC HP Rush's gaps.

## Battle Network 5

With *Mega Man Battle Network 5: Double Team DS* beside the BN6 ROM, six of BN5's net areas stand in for the BN6 areas they resemble, each in about half the runs that come there. A layer keeps the BN6 area's layouts and set pieces (but teleport pads, whose gem is BN6's) and takes BN5's tiles, music, bystanders, battle backgrounds and battles, the battles fought in BN6's engine. In about half of those runs a Navi of BN5's guards the area, and from act 2 his [[Team_ProtoMan]] partner in half of those; beaten, he gives his [[Souls|Soul]].

| Area | Stands in for | Acts | Its own | Music | Its game's guardians |
| --- | --- | --- | --- | --- | --- |
| [[ACDC_Area_(BN5)|ACDC Area]] | [[Central_Area]] | 1, 2 | Cyan platforms in rims, green walkways | BN5's The Net | KnightMan; MagnetMan |
| [[End_Area|End Area]] | [[Seaside_Area]] | 1, 2 | Yellow roads one panel wide; its pagoda | BN5's The Net | NumberMan or ToadMan; SearchMan, Meddy |
| [[Oran_Area|Oran Area]] | [[Green_Area]] | 2, 3 | Olive circuits and orange octagon hubs; no signature room | BN5's The Net | ShadowMan; GyroMan |
| [[SciLab_Area|SciLab Area]] | [[Sky_Area]] | 3, 4 | Green circuits and pale octagon hubs; no signature room | BN5's The Net | TomahawkMan; NapalmMan |
| [[Undernet_(BN5)|Undernet]] | [[Undernet]] | 5; side layers | Stone plates with lava at their corners; a skull totem | BN5's Undernet | Colonel; DarkProto; the deep acts' pool |
| [[Nebula_Area|Nebula Area]] | [[Graveyard]] | 6 | Purple platforms on cobbled paths; a dark hole | BN5's Undernet | The deep acts' pool, LarkMan and GridMan in it |

## Battle Network 4

With *Mega Man Battle Network 4: Red Sun or Blue Moon* beside the BN6 ROM, BN4's five net areas stand in the same way: each in about half the runs that come there, a quarter where BN5 has an area there too. A layer takes BN4's tiles, music and battle backgrounds; its battles and bystanders are BN6's. In about half the runs one of BN4's Navis guards the area.

| Area | Stands in for | Acts | Its own | Music | Its game's guardians |
| --- | --- | --- | --- | --- | --- |
| [[ACDC_Area_(BN4)|ACDC Area]] | [[Central_Area]] | 1, 2 | White walkways in green rims, framed squares; cyan roads | BN4's The Net | GutsMan, AquaMan |
| [[Town_Area|Town Area]] | [[Seaside_Area]] | 1, 2 | Pale cyan walkways one panel wide; yellow roads | BN4's The Net | FireMan, Roll |
| [[Park_Area|Park Area]] | [[Green_Area]] | 2, 3 | Pink walkways, peach platforms; orange roads | BN4's The Net | WoodMan |
| [[Net_countries|Net countries]] | [[Sky_Area]] | 3, 4 | Green floor in red and yellow rims, cream platforms | BN4's The Net | ThunderMan, WindMan |
| [[Undernet_(BN4)|Undernet]] | [[Undernet]] | 5; side layers | Orange cushion paths, steel-framed plates; horns | BN4's Undernet | SearchMan, JunkMan |

Since {{v|0.29.0}} BN4's comps, its homepages and Black Earth stand in too, by the same coin. Where two share a place, the seed picks one. They take the BN6 area's battles, bystanders and guardians. Judge Tree Comp and Aquarium Comp stay BN6's in every run.

| Area | Stands in for | Acts | Its card | Music |
| --- | --- | --- | --- | --- |
| Panel Comp | [[RoboDog_Comp]], [[Lab_Comps]] | 1 to 3 | Green paths in golden panels | BN4's The Net |
| ToyRobo Comp | [[Robot_Control_Comp]] | 2, 3 | Inside the park's robots | ToyRobo Comp |
| Dracky Comp | [[Robot_Control_Comp]] | 2, 3 | The park after dark | Dracky Comp |
| ElecTower Comp | [[Mr._Weather_Comp]] | 3, 4 | The tower's live wires | ElecTower Comp |
| Meteor Comp | [[CopyBot's_Comp]] | 3, 4 | The net in outer space | Meteor Comp |
| Pink HP | [[Aquarium_HP]] | 2, 3 | Four rings round a garden | BN4's The Net |
| Arrow HP | [[Aquarium_HP]] | 2, 3 | Three arrows out | BN4's The Net |
| Lime HP | [[Green_HP]] | 2, 3 | A long walk in green | BN4's The Net |
| Grid HP | [[Green_HP]] | 2, 3 | A garden of squares | BN4's The Net |
| Amber HP | [[Sky_HP]] | 2, 3 | A staircase in gold | BN4's The Net |
| Ring HP | [[Sky_HP]] | 2, 3 | Five rings in violet | BN4's The Net |
| Aqua HP | [[ACDC_HP]] | 3, 4 | A sea of little crests | BN4's The Net |
| Gold HP | [[ACDC_HP]] | 3, 4 | A circuit in gold | BN4's The Net |
| Black Earth | [[Graveyard]] | 6 | Beyond the old Undernet | BN4's Undernet |

Older nets in the EXTRAS of a run's setup switches both games' areas off.

## History

- {{v|0.1.0}}: layers in the styles of BN6's net areas, comps and homepages.
- {{v|0.6.0}}: BN5's ACDC Area, End Area and Nebula Area.
- {{v|0.9.0}}: BN5's Oran Area, SciLab Area and Undernet; an act's layers arrive at different sides.
- {{v|0.11.0}}: a signature room on every layer, and an act's three layers kept apart.
- {{v|0.20.0}}: BN4's five areas.
- {{v|0.28.0}}: generated paths and landmarks now reflect the area, from the Judge Tree to the nested circuits of SciLab.
- {{v|0.29.0}}: BN4's comps, homepages and Black Earth.

## Gallery

![Mr. Weather Comp](clips/weather.gif)
![BN5's ACDC Area](clips/acdc-bn5.gif)
![Three first layers in BN4's tiles: ACDC Area, Town Area and the net of far countries](shots/bn4-areas.png)
![BN4's ToyRobo Comp](shots/toyrobo-29.png)
![The Undernet](shots/undernet.png)
