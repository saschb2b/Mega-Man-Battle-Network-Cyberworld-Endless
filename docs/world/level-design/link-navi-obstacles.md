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
cyberwater, a cybertree, a pillar of flames, a cyclone or a cloud, which two
of Gregar's Link Navis clear each. A layer sets one the same way:

- **Its kind is its area's own** (`layer_block_kind` in `net_pieces.c`):
  Seaside's geysers and cyclones, Green's trees, Sky's clouds, flames and
  geysers, the Underground's clouds, cyclones and flames under the Nest,
  all five in the Graveyard; none in Central, as in BN6.
- **Every Cross held in this run counts**, including a spare on the
  [Forms screen](../../game/meta/forms-screen.md) and a Cross just won on
  this layer. When MegaMan checks the obstacle, its script tests each
  helper's Cross flag in order. With neither, he names both. With either,
  the first one he has answers. The pairs are Gregar's
  ([Link Navi obstacles and security cubes](../../rom/net-maps.md)).

  | Obstacle | First helper | Second helper |
  | --- | --- | --- |
  | Cloud or geyser | ElecMan | EraseMan |
  | Cybertree | HeatMan | SlashMan |
  | Flames | HeatMan | ChargeMan |
  | Cyclone | SlashMan | ChargeMan |

- **Placement uses an estimate.** `layer_crosses` in `net_pieces.c`
  counts the starting Cross alone or, without one, the earlier Gregar
  Link Navi guardians. Where the area offers a match, four picks in
  five favour a match. Where it offers none, two picks in five place
  an obstacle anyway. The estimate keeps the layout independent of
  rewards earned during play. It can miss [a guardian's actual
  reward](../../game/meta/forms.md) or predict a Cross in a Soul run.
  Using it to decide the talk once left a cloud shut with both ElecCross
  and EraseCross in Forms (`tests/scenarios/layer_locks.py`).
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
  two helpers' replies leave room for every NPC's talk. MegaMan names the
  obstacle, and with the Cross, the
  Navi's mugshot says "Leave it to me!" over his sound, and the obstacle
  opens, for good (its present flag is kept in the run's state).
- **Another game's look**: on Nebula Area's layers (BN5's, [Other games' ROMs](../../multirom/overview.md))
  the pillar of flames is BN5's wall of dark flames, standing across the
  walkway either way, "A wall of dark flames" in MegaMan's words; the same
  Crosses clear it, and it burns out as BN5's does.

Over the tests' 300 layers (their guardians Cross navis), 13 hold one.
