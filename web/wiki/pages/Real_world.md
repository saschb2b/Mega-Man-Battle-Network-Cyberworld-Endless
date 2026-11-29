---
title: Real world
summary: The real world is the part of a run outside the net: Lan's room and house, Central Town, AsterLand and the Cyber Academy, eight of the 37 real-world maps in BN6's ROM. The other towns are not visited.
categories: Home
sources: docs/world/overworld.md, docs/world/step-out.md, docs/world/bn5-town.md, docs/world/home/central-town.md, docs/world/home/asterland-and-academy.md, docs/multirom/status.md, docs/game/fidelity.md
image: shots/home-room.png
caption: Lan's room, where every run begins
infobox:
  Kind: The world outside the net
  In a run: 8 of BN6's 37 real-world maps
  Town: [[Central_Town]]
  Walked by: Lan
  Way into the net: Lan's PC
  Since: {{v|0.1.0}}
---
The **real world** is the part of a [[Run|run]] outside the net, where the player walks Lan and not MegaMan. In a run it is [[Home|home]] and nothing else: Lan's room and house, [[Central_Town]], AsterLand and the Cyber Academy, eight of the 37 real-world maps in BN6's ROM. The run itself happens in the net, and Lan never travels.

## The maps of a run

| Place | Maps | What it is for |
| --- | --- | --- |
| Lan's room | 1 | A run begins here; R at the PC jacks MegaMan in to [[Lan's_HP]] |
| Lan's house | 1 | The stairs and the front door |
| Central Town | 1 | The town, its people and its news |
| AsterLand | 1 | The [[Home_shop|home shop]], the Chip Trader, the Request BBS |
| The Cyber Academy | 4 | The foyer, the 1F and 2F hallways, class 6-1 |

Each is BN6's map as it stands, with its furniture, its checks, its doors and its music. BN6's people and story scripts are left out. The people who stand there, and what they say, are the run's own. Doors the run does not use stay shut.

## What works as in BN6

A reads a check or talks to a person at BN6's own reach. Doors and stairs are BN6's warps. Lan's "Jack in! MegaMan, Execute!!" at his PC is BN6's jack-in, and "MegaMan, jack out?" its jack-out, which sets Lan down where he jacked in.

What differs is small. R away from the PC has MegaMan say which way it is. L asks MegaMan, who names the way on from each place and what the town holds this visit. Central Town is drawn in the hour of the day ([[Home#Time_of_day|Home]]), which BN6 does not have.

## The other towns

BN6's ROM holds seven places outside the net: ACDC Town, Central Town, the Cyber Academy, Seaside Town, Green Town, Sky Town and the Expo Site. A run uses four of Central Town's five maps (all but the bathroom) and four of the Academy's eleven.

The others are not in a run. The LevBus does not run, the road to the Expo Site is closed, and no layer leads out into a town. Until {{v|0.10.0}} a run began in one of four towns, Central Town and ACDC Town cut into pieces and set out anew for each run, Seaside Town and Green Town whole, and Lan jacked in at the town's landmark. When Central Town became every run's home, the others left the runs. The engine can still build them.

### Stepping out through a CopyBot

This is not in the game. It is a design the project has written down for bringing the other towns back: a link on a layer puts MegaMan, not Lan, in that area's own town, where he walks as BN6's CopyBot walks him and goes back into the net through one of its devices. BN6 has the pieces for it, among them the flag that makes its real-world walker MegaMan. Nothing of it is built, and a run today has no such link.

### Towns from BN5 and BN4

[[Battle_Network_5]] and [[Battle_Network_4]] lend a run their net [[Areas|areas]], viruses, chips and Navis. Their towns are not in a run. A stop at BN5's Oran Isle on the way into an act was built on a branch and held back: the cut from MegaMan deep in the net to Lan in another city read as odd. Home is BN6's Central Town with any set of ROMs.

## Notes

- A run cannot be entered from the real world except through Lan's PC. The town has no jack-in point of its own, and the Academy's PCs do nothing.
- The engine patches only its own copy of the ROM in memory. The real world's maps are read from the player's ROM, and none of them is in the download.
- [[Fidelity]] lists what of the town is BN6's and what is the engine's.

## History

- {{v|0.1.0}}: a run begins in the real world, in Central Town or ACDC Town, each cut from BN6's own map and set out anew for each run.
- {{v|0.3.0}}: Seaside Town and Green Town, whole, as the third and fourth starting towns.
- {{v|0.11.0}}: Central Town is every run's home, with Lan's house, AsterLand and the Cyber Academy open. The other towns are no longer a run's.

## Gallery

![Lan at his PC](shots/home-pc.png)
![Central Town, out of the front door](shots/town-central.png)
![Class 6-1 in the Cyber Academy](shots/home-academy.png)
![With a second screen: the PET at home, in Lan's room](shots/second-town.png)
