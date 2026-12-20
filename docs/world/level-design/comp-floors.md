---
type: Feature
title: "BN4 Comp floors"
description: "How ElecTower, Meteor, Panel and Dracky dress a generated floor with the original maps’ trusses, sockets, lamps and framed pads."
tags: [world, level-design, tiles, bn4]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-20T20:36:07Z }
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
  This holds on either plane when a truss overlaps a wall. A missing
  tile still goes to repair. Use solid steel on shared edges. A rim
  facing space has clear corners that leave triangles between plates.
* **Meteor, x22 and x41.** The two colours of the same sheet use 82:0's
  three-by-three checker at (1, 9). Count to the next recessed diamond
  or room in both directions. The short connector comes from (-8, 2).
  Longer runs take a leading strip at (0, 4), the paired spines at
  (0, 5) and (0, 6) and the end at (0, 7). The other long end
  at (-2, -7) carries an orange sliver of a switch below the path.
  The planets keep their places in the space beside the floor.
* **Panel, x27, x28 and x34.** The three groups share the big gold field
  and its inset. On 8C:7 a green circuit connects gold pads with
  individual red and blue lamps. Give x27 a green inset with red lamps
  on the small pads and x28 a loop with blue ones. Both have green
  paths. On x34 keep the continuous gold sheet the picker fits to the
  outline and set the big field’s green cross inside. The coloured
  panel supplies both halves of a join where it meets gold. Where two
  gold edges meet above a gap, take the outer tiles of the gold field's
  bottom panel on 8E:0. The similar join on 8C:7 leaves a green speck
  on the inside corner.
* **Dracky, x35.** On 81:3 the rose pads stand on the ground and the
  turquoise ones on the upper plane. Read the latter 64 pixels higher
  and give their colour to complete three-by-three pads. For wider
  rooms, extend the rose frame and set its jewel once in the middle.
  The pale ribs and square joints connect them. Leave the lava off
  ordinary paths.

A frame fits a complete rectangle of walkable cells. Starting with
the broadest keeps a long thin run from cutting through a platform.
Dracky's two-wide paths take pale panels between the frames.
The four quarters of a panel meet along 8-pixel tile boundaries.
Neighbours share the tiles along a diagonal. A side facing open space
also takes the outer half of the join and the wall below it. On Dracky
and ElecTower, a corner can reach into the wall of the platform behind
it. Draw the corner on the front plane there so the feet and hanging
posts remain visible through its clear pixels.
