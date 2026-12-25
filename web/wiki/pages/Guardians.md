---
title: Guardians
summary: The copied Navis that end each act of a run: their arena and its door, what Guardian Data holds, how one is picked for an act, and who guards which areas in BN6, Battle Network 5 and Battle Network 4.
categories: Guardians
sources: CHANGELOG.md, docs/world/home/lans-hp.md, docs/releases/v0.28.0.md, docs/releases/v0.26.0.md, docs/releases/v0.25.0.md, docs/GUIDE.md, docs/game/bosses/overview.md, docs/game/bosses/guardians.md, docs/game/bosses/sequence.md, docs/game/bosses/bn5-navis.md, docs/game/bosses/bn4-navis.md, docs/game/meta/arena-door.md, docs/game/progression/bn6-data.md, src/core/run.c, src/core/pacing.c, src/layer/guardians.c, src/layer/xguardian.c, src/layer/xguardian_bn4.c, src/core/rom.c
redirects: Guardian, Guardian_Data, Bosses
hatnote: For Bass and the Cybeast, see [[Super_bosses]]; for the Navis of a Liberation Mission's board, see [[Liberation_Missions]].
image: shots/heatman-29.png
caption: HeatMan guards Seaside Area
infobox:
  Kind: Class page
  Met: At the end of every act, on its third layer
  BN6: 17 Navis
  BN5: 14 Navis, with its ROM
  BN4: 9 area Navis, LaserMan and the seasonal ColdMan
  Leaves: Guardian Data
  Lost to: The run ends
---
**Guardians** are the Navis that wait at the end of each [[Acts|act]] of a [[Run|run]]. They are copies: the Endless Net copies everything of the real net, its strongest Navis too, and sets one in an arena on every third [[Layers|layer]]. Deleting him is the way on; being [[Deletion|deleted]] by him ends the run.

Seventeen Navis of BN6's guard its net. With [[Battle_Network_5|Battle Network 5]]'s ROM fourteen of BN5's can stand in their place, and with [[Battle_Network_4|Battle Network 4]]'s nine area Navis, LaserMan and the December guest ColdMan can guard a layer.

## Meeting one

The card at the start of an act names the guardian at its end, so the folder can be set for him. A guardian MegaMan has never battled, in any run, is "???": a strong signal he does not recognize. A bystander on the act's first layer has heard who it is, and every Net Dealer of the act keeps two of a chip that answers him (his weakness, or a hard hitter where he has none) and says so. Once MegaMan has battled a guardian, he knows him for good: the card names him, and on his layer MegaMan warns of his way of fighting.

In [[Lan's_HP]], between the acts, each way on tells the guardian's signal beside the area's, so the next fight is chosen.

### The arena and its door

![The exit pad behind the barrier](shots/threshold-29.png)

A purple barrier blocks the exit beyond the guardian. The last stop before the arena has a [[Healing|heal]] and a [[Shops|Net Dealer]].

The run saves the moment MegaMan steps into the arena: "Run saved". There is no running from a guardian, and a quit inside the fight is no way out either: CONTINUE says "From the arena's door" and starts the fight again with the HP and chips MegaMan walked in with.

Then the staging runs, in BN6's own pieces. The area's music stops, MegaMan steps up to a place beside the guardian's, the Navi logs in, his title card shows his name and epithet, and the two speak. The battle is BN6's own boss battle against that Navi, with every [[Crosses|Cross]], [[Souls|Soul]] and [[DarkChips|DarkChip]] of the run. After it he has a last word and logs out.

### What he remembers

A guardian is a copy built from battle data, and the game keeps a record for each Navi across runs: whether he has been met, how often MegaMan won and how often he did. His first lines follow it: a first meeting, a rematch, revenge for a loss, a stronger version of him, and after that variety by how often the two have met. The record also earns things. Deleting a Navi twice as a guardian, in any runs, earns his code, which opens every sealed gate to his SP version from the third act on. Several [[Starting_folders|starting folders]] open by a guardian's fall.

## Guardian Data

![Guardian Data in the arena](shots/crystal-29.png)

The guardian leaves a crystal in the arena. Take the Guardian Data and finish the reward choice to open the barrier. Walk onto the pad to go home. The rewards are listed below.

| What | Notes |
| --- | --- |
| Five HPMemory | +100 max [[HP]]; four on the ninth [[Threat|threat]] rung |
| His Navi chip | At the version beaten, in `*` where BN6 has it in one and the folder does not use its letter. A Navi of BN5's or BN4's beaten with [[DarkChips#Dark_victories|dark power]] leaves his DS chip |
| His power | A Cross or a Soul, by the run's [[Forms|form]]: his own where his game is the form's, else the one of his kind, else one the run lacks; kept for the rest of the run |
| Full recovery | Back in [[Lan's_HP]], after the greeting |
| A draft of three [[NaviCust]] programs | One from each of three builds, or BugFrags for taking none. The second and fourth acts' guardians also grow the board |

Then the exit pad appears, and it takes MegaMan [[Home|home]].

## How one is picked

Every area has a pool of its own Navis (the tables below). When a run is made, each act takes from its area's pool the Navis whose HP fits the act, at the version the act fights:

| Act | Guardian's HP | Version |
| --- | --- | --- |
| 1 | 400 to 600 | V1 |
| 2 | 600 to 700 | V1 |
| 3 | 800 to 1000 | V1 |
| 4 | 1000 to 1300 | EX where it fits, else V1 |
| 5 (the Undernet) | 1100 to 1500 | EX where it fits |
| 6 (the Graveyard) | 1200 to 2000 | EX where it fits |
| The short net's Nest | 1000 to 1300 | As act 4 |
| The Secret Area, every later cycle | Any | SP |

SlashMan, TenguMan and JudgeMan fit the first Net's act 2 as well: there they come with 700 HP in place of V1's 800.

From the second act on, the area's own Navis that fit are twice as likely as the other Navis that do; in the first act all that fit are alike. No guardian comes twice in a run where another fits, and one MegaMan has never met is preferred.

Two things push the numbers up. Each trip back to an area already won moves the Net's clock, and every guardian after it has a tenth more HP. And the threat rungs bring EX guardians from act 2, and a second guardian below the short net's [[Nest]].

A Navi of another game follows the same bands with his own game's versions: the lowest of V1 to V3 whose HP reaches the band, V2 at least from act 4, SP on later cycles. HP above the band's top is capped as he appears, so the version brings the attacks and the cap keeps the fight's length.

## Battle Network 6

The seventeen, with the areas whose pool holds each. The earliest act is where his V1 fits; a Navi outside his own areas can still come where the band asks for him.

| Guardian | His card | Areas | V1 HP | Earliest act | Cross |
| --- | --- | --- | --- | --- | --- |
| [[BlastMan]] | The Living Blast | Central Area, both home computers, Robot Control Comp, ACDC HP | 400 | 1 | None |
| [[DiveMan]] | Terror of the Deep | Seaside Area, Aquarium HP, Aquarium Comp | 500 | 1 | None |
| [[SpoutMan]] | Keeper of Tides | Seaside Area, Aquarium Comp | 600 | 1 | SpoutCross |
| [[HeatMan]] | Flame of the Expo | Seaside Area, Undernet, Robot Control Comp, ACDC HP | 700 | 2 | HeatCross |
| [[CircusMan]] | Ringmaster of Fear | A home computer, Aquarium HP, CopyBot's Comp | 700 | 2 | None |
| [[SlashMan]] | The Swift Claw | Graveyard, Undernet, Judge Tree Comp, Green HP, the Nest | 800 | 2 | SlashCross |
| [[EraseMan]] | The Deleter | Graveyard, Mr. Weather Comp, Sky HP, the Nest | 800 | 3 | EraseCross |
| [[TenguMan]] | Lord of the Gale | Sky Area, Mr. Weather Comp | 800 | 2 | TenguCross |
| [[JudgeMan]] | Voice of Verdict | Sky Area, a home computer, Judge Tree Comp | 800 | 2 | None |
| [[ElecMan]] | Master of Current | Central Area, Seaside Area, Sky Area, Aquarium Comp | 900 | 3 | ElecCross |
| [[DustMan]] | The Scrap Heap | Graveyard, Sky HP | 900 | 3 | DustCross |
| [[ElementMan]] | Lord of Elements | Sky Area, Aquarium HP, Mr. Weather Comp, Sky HP | 900 | 3 | None |
| [[ChargeMan]] | Engine of Ruin | Central Area, Green Area, Robot Control Comp, ACDC HP | 1000 | 3 | ChargeCross |
| [[TomahawkMan]] | Warrior of Green | Green Area, Judge Tree Comp, Green HP | 1000 | 3 | TomahawkCross |
| [[GroundMan]] | Driller of Depths | Green Area, Green HP | 1000 | 3 | GroundCross |
| [[Colonel]] | The Iron Strategist | Both home computers, CopyBot's Comp | 1200 | 4 | None |
| [[ProtoMan]] | Blade of Justice | Undernet, CopyBot's Comp, the Nest, the Secret Area | 1800 | 6 | None |

Falzar's five (SpoutMan, TomahawkMan, TenguMan, GroundMan, DustMan) have no sprite on Gregar's net, so they stand in their battle sprites. The short net's Nest is guarded by SlashMan, EraseMan or ProtoMan; the endless net's by the Cybeast ([[Super_bosses]]). The Secret Area's first guardian is ProtoMan SP.

## Battle Network 5

With BN5's ROM, on an act one of BN5's areas dresses, a Navi of BN5's guards it in half the runs. From act 2 a second coin of the run's seed puts his [[Team_ProtoMan|Team ProtoMan]] partner in his place. The Undernet's and the Graveyard's acts draw from one pool of every game's Navis that fit, whatever dresses them.

| Guardian | His card | Guards | Earliest act | Soul, and the chips it unites with | Navi chip |
| --- | --- | --- | --- | --- | --- |
| [[KnightMan]] | The Iron Fortress | ACDC Area (for Central Area) | 1 | KnightSoul: Break | His own |
| [[NumberMan]] | Master of the Odds | End Area (for Seaside Area) | 1 | NumberSoul: Plus | His own |
| [[ToadMan]] | Maestro of the Marsh | End Area | 1 | ToadSoul: Aqua | His own |
| [[ShadowMan]] | Blade of the Shadows | Oran Area (for Green Area) | 2 | ShadowSoul: Invisible | His own |
| [[TomahawkMan_(BN5)|TomahawkMan]] | Spirit of the Totem | SciLab (for Sky Area) | 3 | TomahawkSoul: Wood | His own |
| [[Colonel_(BN5)|Colonel]] | Commander of the Old Net | BN5's Undernet | 5 | ColonelSoul: Obstacle | His own |
| [[MagnetMan]], [[SearchMan_(BN5)|SearchMan]], [[Meddy]], [[GyroMan]], [[NapalmMan]], [[DarkProto]] | | Their partners' areas, from act 2 | 2 | Their own: see [[Team_ProtoMan]] | Their own |
| [[LarkMan]] | Talon of Nebula | Acts 5 and 6 alone | 5 | None | His own |
| [[GridMan]] | Bulldozer of Nebula | Acts 5 and 6 alone | 5 | None | His own |

His Navi chip is BN5's V1 of him in the first three acts and his SP from the fourth, or his DS after a win with dark power ([[DarkChips#Dark_victories]]). BN5's Colonel and TomahawkMan are other Navis' copies than BN6's and keep records of their own. A Navi of BN5's gives his Soul in a SOUL BN5 run; in a CROSS run he gives the Cross of his kind.

## Battle Network 4

With BN4's ROM, on an act one of BN4's areas dresses, a Navi of BN4's guards it in half the runs, by a coin where the area has two.

| Guardian | His card | Guards | Acts |
| --- | --- | --- | --- |
| [[GutsMan]] | The Pounding Fist | ACDC Area (for Central Area) | 1, 2 |
| [[AquaMan]] | The Rushing Tide | ACDC Area | 1, 2 |
| [[FireMan]] | The Blazing Furnace | Town Area (for Seaside Area) | 1, 2 |
| [[Roll]] | The Summoning Petal | Town Area | 1, 2 |
| [[WoodMan]] | The Towering Timber | Park Area (for Green Area) | 2, 3 |
| [[ThunderMan]] | The Thundering Cloud | The far countries' net (for Sky Area) | 3, 4 |
| [[WindMan]] | Master of the Wind | The far countries' net | 3, 4 |
| [[SearchMan_(BN4)|SearchMan]] | The Unseen Marksman | BN4's Undernet, in acts 5 and 6's pool | 5, 6 |
| [[JunkMan]] | The Scrapheap Storm | BN4's Undernet, in acts 5 and 6's pool | 5, 6 |
| LaserMan | The Piercing Beam | BN4’s Undernet | 5, 6 |
| ColdMan | The Biting Frost | The deep acts in December | 5, 6 |

Each leaves a Navi chip of their own: V1 in the first three acts, SP from the fourth, or the DS chip after a win with dark power. The run’s [[Forms|form]] determines the other power in Guardian Data. BN4's comps, homepages and Black Earth keep the guardians of the BN6 area they stand in for ([[Areas#Battle_Network_4]]).

BurnerMan, SparkMan, TopMan, MetalMan, KendoMan and VideoMan fight in the [[Tournament|tournament]]'s rounds and guard no area.

## History

- {{v|0.1.0}}: guardians at the end of every act.
- {{v|0.9.0}}: Battle Network 5's six; the save at the arena's door.
- {{v|0.12.0}}: BN5's Navis fought in BN6's engine, with the run's Cross.
- {{v|0.21.0}}: Battle Network 4's nine; LarkMan and GridMan in acts 5 and 6.
- {{v|0.24.0}}: Team ProtoMan's partners.
- {{v|0.25.0}}: every guardian pays in the run's form, a Cross or a Soul; the tournament no longer stands in a guardian's place.
- {{v|0.26.0}}: LaserMan can guard BN4’s Undernet and ColdMan can guard a deep act in December. A crowned route offers a legend in place of the usual guardian.
- {{v|0.28.0}}: a first meeting adds that version to the Battle Lab, even if MegaMan loses. The arena warning always plays.
- {{v|0.29.0}}: A purple barrier seals the exit. Taking Guardian Data opens it. The full heal now comes on returning home. Every guardian of Battle Network 4's leaves a Navi chip of their own.
- {{v|0.30.0}}: SlashMan, TenguMan and JudgeMan guard act 2, too. Busting Levels go by BN6's times for bosses, so an S is within reach.

## Gallery

![The clear path to the exit](shots/exit-29.png)
![HeatMan, the legends and the Cybeast arrive](clips/guardians-29.gif)
![The run saved at the arena's door](shots/arena-save.png)
![One of Battle Network 5's](shots/bn5-guardian-card.png)
![One of Battle Network 4's](shots/bn4-guardian-card.png)
![The area cleared](shots/area-clear.png)
