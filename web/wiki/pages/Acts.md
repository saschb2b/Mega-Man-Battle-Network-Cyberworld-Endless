---
title: Acts
summary: An act is three layers of one area that end in a guardian's arena; the short net has three acts and the Cybeast Nest, the endless net six and the Nest.
categories: Gameplay
sources: docs/releases/v0.25.0.md, docs/GUIDE.md, docs/game/progression/structure.md, docs/game/progression/status.md, docs/game/progression/encounter-groups.md, docs/world/home/index.md, src/core/pacing.c, src/net/net_services.c
redirects: Act
image: shots/act-card.png
caption: An act's card: the act, its area, and its guardian, unknown until MegaMan has battled him
infobox:
  Layers: Three an act
  Ends in: A [[Guardians|guardian]]'s arena
  The short net: 3 acts and the Nest
  The endless net: 6 acts and the Nest, a cycle
  After each: [[Home]]
  Since: {{v|0.1.0}}
---
An **act** is three [[Layers|layers]] in the style of one [[Areas|area]], with a [[Guardians|guardian]]'s arena at the end of the third. The short net has three acts and the Cybeast Nest; the [[Endless_Net|endless net]] has six and the Nest, 19 layers a cycle. The act decides how hard the net is: depth sets the difficulty, and the area only its look, its viruses and its Navi.

## The acts

The numbers are the first cycle's. MegaMan's max HP is what the act expects of a run that takes each guardian's HPMemory and buys none. The battle's HP and the hardest hit are the limits every random [[Battles|battle]] of the act is held to.

| Act | Layers | Area | MegaMan's max HP | A battle's virus HP | Hardest hit | Virus versions | Guardian's HP |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 1 | 1 to 3 | An opening area | 100 | 90 to 160 | 30 | V1 | 400 to 600, V1 |
| 2 | 4 to 6 | An opening or middle area | 200 | 150 to 280 | 80 | V1 | 600 to 700, V1 |
| 3 | 7 to 9 | A middle or late area | 300 | 200 to 360 | 120 | V1 to V2 | 800 to 1000, V1 |
| 4 | 10 to 12 | A late area | 400 | 280 to 420 | 160 | V2 | 1000 to 1300 |
| 5 | 13 to 15 | The Undernet | 500 | 350 to 500 | 200 | V2 to V3 | 1100 to 1500, EX |
| 6 | 16 to 18 | The Graveyard | 600 | 400 to 580 | 240 | V3 | 1200 to 2000, EX |
| Nest | 19 | The Underground | 700 | 450 to 650 | 280 | V3, SP | Gregar, 2500 |

In the short net layer 10 is the [[Nest]], paced as a fourth act.

### Areas by act

| Tier | Areas |
| --- | --- |
| Opening | Central Area, the first home computers, Seaside Area |
| Middle | Judge Tree Comp, Green Area, Green HP, the homepages, the second home computers, Sky HP, Aquarium Comp, Robot Control Comp |
| Late | Sky Area, Mr. Weather Comp, ACDC HP, CopyBot's Comp |

A new run avoids the last run's first area once. With [[Battle_Network_5]]'s or [[Battle_Network_4]]'s ROM, their areas dress acts too.

## An act's three layers

| Layer | Battles | What stands there |
| --- | --- | --- |
| First | The easier half of the act's band | Mystery Data; a Net Dealer from act 2 on (on the run's first layer, in half the runs); a bystander who has heard who the guardian is |
| Second | The full band; a Server's challenge may stand there | The Net Dealer and a Recovery Mr.Prog, always; the NaviCust vendor |
| Third | The full band | A Recovery Mr.Prog and the Net Dealer in the room before the arena, then the guardian |

Each layer before the guardian's hides a RegUp, behind a lock or at a detour's end.

## The card

![From act 2 the card names the act's virus family](shots/groups-act-card.png)

A card opens each act. It names the act, its area and the guardian waiting at its end, so the folder can be set for him. A guardian MegaMan has never battled, in any run, is "???", a strong signal he doesn't recognize; a bystander on the act's first layer has heard who it is, and every [[Shops|Net Dealer]] keeps a chip that answers the act and says so. Beside the act's number stands its signature virus family ("Gunner signal"): see [[Encounter_groups]].

## The guardian

A guardian is drawn from the area's own Navis whose HP falls in the act's band, and from all Navis in the band where the area has none. Act 1 meets BlastMan, DiveMan or SpoutMan, and a new run avoids the last run's first guardian once. Colonel appears from act 4. Stepping into the arena saves the run ([[Deletion#The_arena's_door]]), and the Navi logs in for BN6's own boss battle. [[Guardians]] lists them.

His Guardian Data heals MegaMan fully and gives five HPMemory, his Navi chip, a Cross or a Soul by the run's [[Forms|form]], and a draft of NaviCust programs ([[Rewards]]). The second and fourth acts' guardians grow the [[NaviCust]]'s board.

## Home after each

Taking the Guardian Data brings MegaMan [[Home|home]] to [[Lan's_HP]]. The pink pad's ROUTE screen there lists the ways into the next act. For each he reads the area's data and its guardian's signal, naming the Navi once he has battled him, and what he senses on its first layer: a strong virus signal, someone selling programs, a trader's call. Inside the act, its first layer's exit pad asks once more: the second layer as it is, or a risked layer in its place ([[Layers#The_way_on]]). The day goes on with the run in [[Central_Town]]: morning as it begins, afternoon after the first act, evening after the second, night before the Nest.

From the second act, with BN5's ROM, the risked layer at an act's fork can be a layer gone dark, a [[Liberation_Missions|Liberation Mission]]; with BN4's ROM an act's first layer now and then holds a [[Tournament|tournament]] on a ring of its own, off the way, and the arena keeps its guardian. On BN6 alone, an act's first layer from act 2 can also hold SciLab's [[Link_Relay]] off the way, running Real Operation inside BN6's battle engine.

## History

- {{v|0.1.0}}: acts of three layers; a guardian leaves five HPMemory, his chip and a full heal.
- {{v|0.11.0}}: home after every act, and the ways on chosen in Lan's HP.
- {{v|0.21.0}}: the card names the act's virus family.
- {{v|0.25.0}}: every act from the second forks at its first layer's exit pad, on the ROUTE screen; the tournament leaves the guardian's arena for a ring on an act's first layer.
