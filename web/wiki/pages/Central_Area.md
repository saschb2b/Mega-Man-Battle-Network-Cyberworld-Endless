---
title: Central Area
summary: Central Area is one of the three areas a run can open in: green fields, framed pads and catwalks, laid out as a trail, a comb or a field round a crater.
categories: Areas, BN6_areas
sources: docs/world/level-design/identity.md, docs/world/level-design/generator.md, docs/world/level-design/set-pieces.md, docs/world/level-design/props.md, docs/game/progression/structure.md, docs/game/bosses/guardians.md, src/net/net_pieces.c, src/core/pacing.c, src/core/run.c, src/core/rom.c
image: shots/identity-central.png
caption: A layer of Central Area
infobox:
  Game: Battle Network 6
  Acts: 1 and 2
  May come as: [[ACDC_Area_(BN5)]], [[ACDC_Area_(BN4)]]
  Needs: The BN6 ROM alone
  Layouts: Trail, Field, Comb
  Set pieces: Rush's gaps, purple Mystery Data, security cubes, teleports
  Guardians' pool: BlastMan, ElecMan, ChargeMan
  Music: The Net
  Since: {{v|0.1.0}}
---

**Central Area** is BN6's first net area and one of the three a [[Run|run]] can open in. Its [[Layers|layers]] are green fields and framed pads on catwalks, in the tiles of Central Area 1 and 2.

## In a run

It is one of the three opening areas, with [[RoboDog_Comp]] and [[Seaside_Area]]. The run's seed draws [[Acts|act]] 1 from the three and act 2 from the two left over and the eight middle areas, so it comes in act 1 or act 2: as the act's own area, or in act 2 as the other way at the fork in [[Lan's_HP]].

## Layers

A layer takes one of three layouts. The trail, after Central Area 1, is a path two or three panels wide that winds down the screen, pads hung off its sides on short catwalks. The comb, after Central Area 2, is a row of one-wide catwalks off a walkway, pads on the short ones and a plaza on the middle one. The field is one big field with boardwalks round it. An act's three layers take them in a shuffled order.

Every layer has one room to remember it by, its signature, and the way to the exit runs through it. Central Area's is a field round a crater, after Central Area 3's pit, or a wide plaza, after Central Area 1's big field. An avenue of cybertrees frames it past its back rim, as Green Area 2 frames its giant tree. The 3x3 pads are BN6's own, cut whole from its maps: a pale frame with violet corners round a blue recess. The WELCOME sign stands by the Net Dealer's counter.

## Set pieces

A layer holds the [[Set_pieces|set pieces]] BN6's own maps of the area hold: none on a run's first layer, one on half of an act's first layers, always two on its middle layer, one of them a lock, and one on four guardian layers in ten. This area's, the likeliest first:

- Rush's gaps: bone panels over a gap to a pad with one blue Mystery Data, crossed with RushFood.
- Purple Mystery Data, locked until an Unlocker from the Net Dealer opens it.
- A security cube in a side path's mouth, opened by a P-Code that one bystander on the layer knows.
- A pair of teleport pads, a quick way back from a long detour or the only way to an island with blue Mystery Data.

## Battles

The random battles are the area's own in BN6, with its battlefields: its panels and, where BN6 set them, rocks and cubes. How hard they are is the act's doing, not the area's: each formation comes at the highest virus version that keeps it inside the act's band ([[Battles]]). One battle a layer is the act's signature family instead, which can be another game's ([[Encounter_groups]]).

With the other games' ROMs read, its layers can come as [[ACDC_Area_(BN5)|BN5's ACDC Area]] or [[ACDC_Area_(BN4)|BN4's ACDC Area]] instead.

## Guardians

The area's own Navis are BlastMan, ElecMan, ChargeMan. Its [[Guardians|guardian]] is drawn from those whose HP at the version fought lies in the act's band; when none does, from every Navi in the band, and only then the pool's nearest. No act of a run repeats another's guardian. Acts 1 to 3 fight V1, act 4 EX where it fits.

Where another game's area stands in for it, a Navi of that game guards it in about half of those runs.

## History

- {{v|0.1.0}}: the area is in the first version.
- {{v|0.11.0}}: each layer gets its signature room, here the crater or the plaza, and an act's three layers differ.
