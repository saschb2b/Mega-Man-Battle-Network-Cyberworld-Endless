---
type: Feature
title: "Link Navi obstacles"
description: "Link Navi obstacles (issue #42): BN6's geysers, cybertrees, flames, cyclones and clouds in a pocket's mouth, each area's own kind, opened by the run's Crosses (`layer_block_kind`, `ng_plan_obstacle`, `blockers.c`)."
tags: [world, level-design]
generated: { by: claude-code/claude-opus-5-5, at: 2026-11-15T15:31:48Z }
---

# Link Navi obstacles (built, issue #42)

BN6 sets 25 obstacles in its nets, each in the mouth of a pocket that holds
one thing (a SubMemory, Attack+1, HP+100, Sky's purple data): a geyser of
cyberwater, a cybertree, a pillar of flames, a cyclone or a cloud, each with
two helpers in Gregar and two in Falzar. A layer uses both pairs.

- **Its kind is its area's own** (`layer_block_kind` in `net_pieces.c`):
  Seaside's geysers and cyclones, Green's trees, Sky's clouds, flames and
  geysers, the Underground's clouds, cyclones and flames under the Nest,
  all five in the Graveyard; none in Central, as in BN6.
- **Every Cross held in this run counts**, including a spare on the
  [Forms screen](../../game/meta/forms-screen.md) and a Cross just won on
  this layer. When MegaMan checks the obstacle, its script tests each
  helper's Cross flag in order. The first match answers. With no
  match MegaMan names all four. There is no need to change the five
  battle slots. The obstacle keeps its look and its helpers for the
  whole visit, even after a guardian hands over another Cross.

  | Obstacle | Gregar | Falzar |
  | --- | --- | --- |
  | Geyser | ElecMan, EraseMan | SpoutMan, GroundMan |
  | Cybertree | HeatMan, SlashMan | TomahawkMan, GroundMan |
  | Flames | HeatMan, ChargeMan | SpoutMan, TenguMan |
  | Cyclone | SlashMan, ChargeMan | TenguMan, DustMan |
  | Cloud | ElecMan, EraseMan | TomahawkMan, DustMan |

  The generator and the map's check share `block_helpers`, in the
  [order of BN6's checks](../../rom/net-maps.md). Each Cross has two
  uses. DustMan vacuums up a cloud or a cyclone. GroundMan plugs a
  geyser or uproots a tree.
- **Placement favours the Crosses on entry.** `layer_crosses` uses the
  starting Cross and `run.cross_layer`, saved when the layer was made.
  On the same seed in the Nest, Heat alone can draw flames where Dust
  alone draws a cloud. With a match in the area, four picks in five
  favour one. With none, including in a Soul run, two in five still
  offer an optional obstacle. No required path depends on it.
  The [week's net](../../online/shared-dive.md) plans from the seed's
  earlier Link Navi guardians so every diver sees the same map.
  Pre-Forms runs keep their starting Cross alone or the earlier guardians'
  Crosses. Using that forecast for the actual check once left a cloud
  standing with both ElecCross and EraseCross in Forms
  (`tests/scenarios/layer_locks.py`).
- **Its pocket** (`ng_plan_obstacle` in `net_set_pieces.c`): a walkway's first panel
  off a wider floor, off the way, whose closing cuts off 6 to 40 panels and
  nothing the way, a service or the guardian needs; seen from the way
  (its mouth near it). The pocket lies ahead of the mouth, the floor
  before it the arrival's: BN6's walls hold MegaMan back from that floor
  alone, and a pocket measured behind its mouth (8 of 37 obstacles and
  cubes over the tests' layers) let him walk in and never out (issue
  #111). Nothing else is placed in it; its one thing, a blue
  data of the best quality, lies where it ends. Where the floor leaves
  no such pocket (379 of 894 obstacles and cubes planned over 200 runs
  stood nowhere, nearly every mouth closing off fewer than six panels),
  one is carved: a walkway two panels long off a platform's edge, off
  the way and as near it as fits, to a 3x3 pad of its own, the void a
  panel round them as round a Rush gap's island, the lock in the
  walkway's first panel and its one thing on the pad (`carve_pocket`;
  [Set pieces](set-pieces.md), How often).
- **The map** (`blockers.c`, `netmap.c`): BN6's own obstacle (handler 3)
  where BN6 sets one in a walkway's mouth, a line of wall cells across the
  walkway flagged with its slot, and its check cells where the engine's A
  probe lands from the floor before it; the check runs the layer's talk
  from the map's own archive. The checks have a separate archive so the
  four helpers' replies leave room for every NPC's talk. MegaMan names
  the obstacle. With a matching Cross he asks the Navi for help, the
  Navi answers in person and the obstacle stays open (the run keeps its
  present flag). Falzar's five use the same portraits as their guardians.
- **Another game's look**: on Nebula Area's layers (BN5's, [Other games' ROMs](../../multirom/overview.md))
  the pillar of flames is BN5's wall of dark flames, standing across the
  walkway either way, "A wall of dark flames" in MegaMan's words; the same
  Crosses clear it, and it burns out as BN5's does.

Over the tests' 300 layers (their guardians Cross navis), 13 hold one.
