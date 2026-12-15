---
title: Set pieces
summary: Set pieces are what a generated layer holds beside its floor, as BN6's own net maps do: Rush's gaps, Link Navi obstacles, Security Cubes, the Undernet's doors, invisible paths, purple Mystery Data, teleports and arrow lanes, each with what it asks and what it guards.
categories: Events, Set_pieces
sources: docs/releases/v0.28.0.md, docs/world/level-design/set-pieces.md, docs/world/level-design/rush-gaps.md, docs/world/level-design/link-navi-obstacles.md, docs/world/level-design/security-cubes.md, docs/world/level-design/undernet-doors.md, docs/world/level-design/invisible-paths.md, docs/world/level-design/purple-data.md, docs/world/level-design/teleports.md, docs/world/level-design/arrow-lanes.md, docs/world/level-design/teaching-set-pieces.md, docs/world/level-design/floor-holes.md, docs/GUIDE.md
redirects: Set_piece, Security_Cube, Arrow_lanes, Invisible_paths, Link_Navi_obstacles, Undernet_doors
image: clips/rush.gif
caption: Rush's gap: two RushFood, two Rushes, and the way to an island's Mystery Data
infobox:
  Kind: A class of things on a layer
  Kinds: Seven, the cube in four forms
  Comes: On [[Layers|layers]] from a run's second; two on every act's middle layer
  How often: A lock on about four layers in ten
  Needs: Its key: RushFood, an Unlocker, a WWW-ID, zenny, a P-Code or a [[Crosses|Cross]]
  Pays: One thing each: a blue [[Mystery_Data]] of the best quality, or a short way back
  Since: {{v|0.8.0}}
---
**Set pieces** are what a generated [[Layers|layer]] holds beside its floor and props, as BN6's own net maps do. There are seven kinds: Rush's gaps, Link Navi obstacles, cubes (in four forms: the Security Cube, the cyberbarrier, and the Undernet's two doors), invisible paths, purple Mystery Data, teleports and arrow lanes. Each [[Areas|area]] repeats the two or three its original maps hold. The way to the exit never needs one: each lock stands on a spur and guards one thing.

A detour costs steps, and steps bring battles; a key costs [[Zenny|zenny]] or a Cross. What a set piece pays is power for the act's guardian or a walk saved, and the generator ties the pay to the cost.

## Locks

Each lock closes a pocket or an island that holds one thing, a blue Mystery Data of the best quality, and names itself and its key when MegaMan presses A at it.

| Set piece | Where | What it asks | In the original games |
| --- | --- | --- | --- |
| Rush's gap | Central, Seaside, Green, Sky, the Undernet, ACDC's homepage; never before a guardian | RushFood, one for each of the gap's one to three panels: Rush comes, eats and lies in the gap for good | BN6: 13 bone panels over 9 gaps |
| Link Navi obstacle | Seaside (geysers, cyclones), Green (cybertrees), Sky (clouds, flames, geysers), the Underground, the Graveyard (all five); none in Central | The Cross of the Navi who clears it in Gregar, brought or won before this layer | BN6: 25 obstacles, each in a pocket's mouth. On BN5's Nebula Area the pillar of flames is BN5's wall of dark flames |
| Security Cube | Comps, homepages, Central | Its P-Code, four digits one bystander on the layer knows, a walk of eight panels or more from the cube | BN6: the gold cube of Central Area 1 and Seaside Area 2. Where BN5 dresses the area, BN5's green Security Cube |
| Cyberbarrier | Seaside | A toll: 200 zenny in act 1 and 100 more an act | BN6: the striped wall its story raises and lifts |
| Number door | The Undernet | How many braziers burn on the layer, picked from three numbers. A wrong number seals it for the layer; B steps back to count | BN6: Undernet 2's "flames of hatred" |
| Skull door | The Undernet | A WWW-ID. One opens every skull door of a run | BN6: the Undernet's doors that only a WWW-ID passes |

![A cybertree in a walkway's mouth, and HeatMan's Cross](clips/obstacle.gif)

Four obstacles in five are of a kind the run can clear; the fifth is a hint for the next run's Cross. A run that can clear none of an area's kinds meets one two layers in five, so the Cross picked in the run's setup is a bet on the net's locks as well as on its battles.

## Hidden and locked data

| Set piece | Where | What it asks | In the original games |
| --- | --- | --- | --- |
| Invisible path | Seaside, Sky, the Undernet and the [[Nest]], from the second act | To be found: floor drawn as void, from a walkway's tip across one to three panels to a lonely pad. Its cue is the tip aimed at the pad, and a bystander who saw a Navi walk out over nothing | BN6: hidden floor in Seaside Area 1, Sky Area 2, Underground 1 and Undernet 2 |
| Purple Mystery Data | Every area but the Secret Area, most in the Graveyard and the Undernet; at the landmark's foot or a long detour's end | An Unlocker. It holds a chip of the rarest tiers, never one the layer's dealer lists, or the run's Spin | BN6: none or one on a map, 20 in Gregar |

![Across what looks like void, to a lonely pad](clips/hidden.gif)

A purple data stands on six in ten of an act's middle layers and three in ten of its guardians' layers, never on an act's first. Three layers in ten that hold one hide an Unlocker in one of their blue data: a lock and its key on one layer.

## Ways back

| Set piece | Where | What it does | In the original games |
| --- | --- | --- | --- |
| Teleport | Green and Central, where the area's maps draw BN6's gem | A pair of gem pads. Either a quick way back from a long detour's end, or the only way to a 4x4 island with one blue Mystery Data | BN6: 18 gems, all in pairs |
| Arrow lane | Seaside the most, then Green, the Undernet, the Underground and the Judge Tree comp; Sky seldom | Carries MegaMan one way across one to five panels of void, from a far detour's end back near the way. It is never a way in | BN6: Seaside Area 2's fields, Sky Area 3's ring. A lane in one of BN5's areas is BN5's arrow art over BN6's ride |

![A gem pad beams MegaMan to an island](clips/teleport.gif)

## Keys

The Net Dealer of an act stocks the keys its layers ask for from his layer on, and names a key whose lock is on his own layer ([[Shops]]).

| Key | Opens | Price |
| --- | --- | --- |
| RushFood | Rush's gaps, one a panel | 300 zenny in act 1 and 100 more an act (BN6's seller asks 3000) |
| Unlocker | Purple Mystery Data | 600 zenny in act 1 and 300 more an act (BN6's 4000 is out of a run's reach) |
| WWW-ID | Every skull door of the run | 2200 zenny in the Undernet's act |
| A Cross | Its Navi's obstacles | Brought in the setup, or won from its guardian |
| A P-Code | Its Security Cube | Free: ask around on the layer |

## How a layer gets them

Which set pieces a layer holds comes from the run's seed and the depth alone, so a dealer earlier in the act knows which keys to stock:

- **None** on a run's first layer or in the Secret Area.
- **One** on half of the acts' first layers.
- **Two** on every act's middle layer, the dealer's, one of them always a lock. The run's second layer is the first to hold one, and each act teaches its locks there.
- **One** on four guardians' layers in ten, and on six in ten of the layers whose exit pad forks to the Undernet.

Never one kind twice on a layer. Over 200 runs, 38.7% of layers hold a lock and 88.5% of the acts' middle layers; every run meets its first lock by act 2.

### What the walk pays

Mystery Data follow BN6's colours. Blue data lie where the detours end, the best of them eight panels off the way or more; green data lie loose. A detour five panels long or more is never left empty. Each layer before a guardian also hides a RegUp, in the first data a set piece keeps where the layer has one, so a skipped spur is Reg memory left behind ([[Folder]]).

## How they are taught

No set piece comes with a manual; the lock and its key are said together.

- **At the piece:** an obstacle, a cube and a door name themselves and their key at A.
- **From the dealer:** he names a key on his list whose lock is on his layer.
- **From L:** MegaMan names Mystery Data he senses behind a lock among the layer's detours, with where the lock stands. He never gives away an invisible path.
- **On the map:** every lock still shut is an Event mark, gone once it opens.

## Events and places

The larger things a run can hold have pages of their own.

| Event | Where | From |
| --- | --- | --- |
| [[Liberation_Missions|Liberation Mission]] | An act's second layer, behind a way at the fork | BN5's Liberation Missions |
| [[Tournament]] | A ring off the way on an act's first layer | BN4's tournaments, its bracket screen and its hologram projector |
| [[Virus_Battler]] | A side path's end on an act's first layer | BN6's Virus Battlers |
| [[Glitch_layer]] | The ??? choice at an act’s first exit | The run's own |
| The [[Rival|rival]]'s duel | An act's second layer | The run's own, on BN6's DeleteTime |

A layer can also hold a gate or a challenge, each described with what it leads to: a Server's strong virus signal ([[Battles]]), the golden gate that three ScrtData open ([[Super_bosses]]), a sealed gate with a Navi's code ([[Guardians]]), a Collector's vault ([[Library]]) and Chaud's official gates ([[Rival]]).

## Notes

- **Holes in the floor are not a set piece.** Where a generated layer's tiles would let the background show through a panel MegaMan walks on, the engine mends the tile from the area's own maps. An invisible path and Rush's gap are void by design.
- No Navi stands within three panels of a piece's A, so that A reaches the piece and not the Navi.
- Sky's three teleport pairs of BN6 are not made yet: the generator has not learned Sky's gem.

## History

- {{v|0.8.0}}: Rush's gaps, Link Navi obstacles, security cubes, the Undernet's doors, invisible paths, purple data, teleports, arrow lanes and the layers' RegUps.
- {{v|0.22.0}}: every act's middle layer holds a lock; BN6's gold Security Cube takes the P-Code, the cyberbarrier the toll and the doors.
- {{v|0.28.0}}: Rush answers at the edge of a gap with RushFood even at the default reach.

## Gallery

![BN6's Security Cube in a walkway's mouth](shots/lock-cube.png)
![The bystander who knows its P-Code](shots/cube-teller.png)
![An Undernet number door](shots/doors-number.png)
![An Undernet skull door](shots/doors-skull.png)
![A purple Mystery Data, locked](shots/purple.png)
![An arrow lane in Seaside Area](clips/arrows.gif)

## See also

- [[Layers]], how a layer is laid out
- [[Mystery_Data]], what the data hold
- [[Shops]], where the keys are sold
