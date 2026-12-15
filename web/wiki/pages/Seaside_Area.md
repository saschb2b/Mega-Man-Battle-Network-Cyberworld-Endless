---
title: Seaside Area
summary: Seaside Area is one of the three areas a run can open in: one great field with ragged edges, boardwalks and yellow-framed pads, and more arrow lanes than any other area.
categories: Areas, BN6_areas
sources: CHANGELOG.md, docs/world/level-design/identity.md, docs/world/level-design/generator.md, docs/world/level-design/set-pieces.md, docs/world/level-design/props.md, docs/game/progression/structure.md, docs/game/bosses/guardians.md, src/net/net_pieces.c, src/core/pacing.c, src/core/run.c, src/core/rom.c
image: shots/boardwalk-29.png
caption: Yellow boardwalks and broad blue platforms
infobox:
  Game: Battle Network 6
  Acts: 1 and 2
  May come as: [[End_Area]], [[Town_Area]]
  Needs: The BN6 ROM alone
  Layouts: Field, Route
  Set pieces: Arrow lanes, purple Mystery Data, Rush's gaps, Link Navi obstacles, toll barriers, invisible paths
  Guardians' pool: DiveMan, SpoutMan, ElecMan, HeatMan
  Music: Aquarium Comp, as the [[Jukebox]] lists the song
  Since: {{v|0.1.0}}
---

**Seaside Area** is one of the three net areas a [[Run|run]] can open in. Its [[Layers|layers]] are built round one great field with ragged edges, in the tiles of BN6's Seaside Area 1 to 3.

## In a run

It is one of the three opening areas, with [[Central_Area]] and [[RoboDog_Comp]]. The run's seed draws [[Acts|act]] 1 from the three and act 2 from the two left over and the eight middle areas, so it comes in act 1 or act 2: as the act's own area, or in act 2 as the other way at the fork in [[Lan's_HP]].

## Layers

A layer is a field, one big ragged field with comb boardwalks on two or three sides, or a route, a winding chain of platforms on bridges.

Its signature room is the great field itself or a lagoon: the same field round a pool of the void, where Seaside Area 2's field holds a field of arrow panels. A BBS stands past its rim, and the WELCOME sign by the Net Dealer's counter. The 3x3 pads are BN6's own, framed in yellow with green corners.

## Set pieces

A layer holds the [[Set_pieces|set pieces]] BN6's own maps of the area hold: none on a run's first layer, one on half of an act's first layers, always two on its middle layer, one of them a lock, and one on four guardian layers in ten. This area's, the likeliest first:

- Arrow lanes, more often than anywhere else: one-way arrow panels as the quick way back from a far detour.
- Purple Mystery Data, locked until an Unlocker from the Net Dealer opens it.
- Rush's gaps: bone panels over a gap to a pad with one blue Mystery Data, crossed with RushFood.
- Link Navi obstacles in a side path's mouth, here cyberwater and cyclones, cleared by the [[Crosses]] the run holds.
- A cyberbarrier in a side path's mouth that takes a zenny toll, as Seaside Area 2's does.
- From the second act, an invisible path: floor drawn as void from a walkway's tip to a lonely pad with blue Mystery Data, hinted at by a Navi nearby.

## Battles

The random battles are the area's own in BN6, with its battlefields: its panels and, where BN6 set them, rocks and cubes. How hard they are is the act's doing, not the area's: each formation comes at the highest virus version that keeps it inside the act's band ([[Battles]]). One battle a layer is the act's signature family instead, which can be another game's ([[Encounter_groups]]).

With the other games' ROMs read, its layers can come as [[End_Area|BN5's End Area]] or [[Town_Area|BN4's Town Area]] instead.

## Guardians

The area's own Navis are DiveMan, SpoutMan, ElecMan, HeatMan. Its [[Guardians|guardian]] is drawn from those whose HP at the version fought lies in the act's band; when none does, from every Navi in the band, and only then the pool's nearest. No act of a run repeats another's guardian. Acts 1 to 3 fight V1, act 4 EX where it fits.

Where another game's area stands in for it, a Navi of that game guards it in about half of those runs.

## History

- {{v|0.1.0}}: the area is in the first version.
- {{v|0.11.0}}: each layer gets its signature room, here the field or the lagoon.
- {{v|0.29.0}}: Yellow boardwalks run down both sides of the blue field, with wider gaps between crossings.
