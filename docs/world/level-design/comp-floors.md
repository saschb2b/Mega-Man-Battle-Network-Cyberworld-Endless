---
type: Feature
title: "BN4 Comp floors"
description: "How ElecTower, Meteor, Panel and Dracky dress a generated floor with the original maps’ trusses, sockets, lamps and framed pads."
tags: [world, level-design, tiles, bn4]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-20T16:35:32Z }
sources:
  - id: bn4-comp
    resource: "Mega Man Battle Network 4 Red Sun (USA), 80:0–1, 82:0–4, 8C:0 and 7, 8D:0, 8E:0 and 81:3"
    title: "Original maps decoded by area_src and compared with generated layers in the tile atlas"
---

# BN4 Comp floors

The [generator](generator.md) settles the walkable cells first. The ordinary
tile books still teach the legalizer which shapes the maps support.
`src/map/comp.c` reads panels in the player's [BN4 ROM](../../rom/bn4.md)
and dresses that finished floor. A missing map or a staircase leaves the
ordinary picker in charge. ToyRobo shares Dracky's group and keeps its
own drawing.

## What to look for

I checked the following features on the source maps in the
[tile atlas](../../devtools/tile-test.md). Coordinates below are panel
(A, B) relative to each map's grid origin. These are choices of where
to use the art on a generated layer.

* **ElecTower, x20.** The sockets on 80:0 turn the trusses, with live red
  runs and silver ones. Give the way its red trusses and the branches
  silver. A solid rim encloses mesh, with the steel inset from (0, -2)
  on larger platforms. The [hole repair pass](floor-holes.md) would fill
  the grating with unrelated bits of plate. The tower now records which
  pixels each sample leaves transparent inside the original walls. Only
  those pixels in that tile, reflected with it, may show the backdrop.
  A missing tile still goes to repair.
* **Meteor, x22 and x41.** The two colours of the same sheet use 82:0's
  three-by-three checker at (1, 9), the plain connector at (0, -5)
  and paired spines at (0, 5) and (0, 6). Keep the recessed diamond at
  turns and forks. Leave the planets off the floor.
* **Panel, x27, x28 and x34.** The three groups share the big gold field
  and its inset. On 8C:7 a green circuit connects gold pads with
  individual red and blue lamps. Carry its green over a narrow path,
  with the gold rim belonging to the room. Keep each lamp on one panel.
* **Dracky, x35.** On 81:3 the rose pads stand on the ground and the
  turquoise ones on the upper plane. Read the latter 64 pixels higher
  and give their colour to complete three-by-three pads. For wider
  rooms, extend the rose frame and set its jewel once in the middle.
  The pale ribs and square joints connect them. Leave the lava off
  ordinary paths.

The four quarters of a panel meet along 8-pixel tile boundaries.
Neighbours share the tiles along a diagonal. A side facing open space
also takes the outer half of the join and the wall below it.
