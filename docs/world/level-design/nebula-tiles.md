---
type: Feature
title: "Nebula Area's tiles"
description: "BN5's Nebula Area drawn on generated layers: its maps' purple plates on one-wide cobbled paths, the breaks its layers showed (rooms wider than a plate drawn as cobbles round a plate), the drawing taken (plates as plain platform floor, lay 31 | 64: 273 to 211 breaks per 100 panels) and what is left."
tags: [world, level-design, tiles, bn5]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-20T15:28:03Z }
sources:
  - id: bn5-maps
    resource: "BN5 Team Colonel (USA), Nebula Area 2 (0x90:13) and Nebula Area 4 (0x90:14), drawn by `--atlas DIR:a3:2`"
    title: "Nebula Area's two maps beside the atlas's six layers, looked at side by side"
---

# Nebula Area's tiles

BN5's Nebula Area dresses an area of BN6's in a run with BN5's ROM beside
BN6's (`src/core/rom.c`, its `bn5_areas` entry). In the
[tile test](../../devtools/tile-test.md) it counted 273 breaks per 100
panels on 15 November 2026, among the three worst areas left after
[Oran Area's pass](oran-tiles.md).

## What its maps draw

Looked at by eye beside the atlas's six layers:

- **Plates**: purple squares of 3 x 3 panels, a star of lines across them,
  purple to their rims, a magenta stone hanging at each corner. Nebula
  Area 2's carry an emblem in their middles, Nebula Area 4's are plain.
- **Paths**: cobbles one panel wide, their stones teal and purple by turns,
  joined to a plate at the middle of its side.
- No floor wider than a path but the plates.

## Nebula Area 4’s crossing (#1149)

The [height records](../../rom/net-maps.md) give the pink crossing a
surface at 64. Reading its lower bound as the surface sampled the map
32 pixels too low. The old grid at 32 showed 13 panels. The grid at 64
has 59 connected panels, including both 3 × 3 plates. The plate at
(404, −52) leads onto the conveyor. The one at (−172, −276) is on
the branch beyond the junction. The two ramps rise from (244, −212)
and (52, 332) to landings at (404, −212) and (52, 172).

The lower path and bridge share world coordinates, including (52, −52).
The ground flood uses the low walls and closes each ramp mouth for the
flood alone. The bridge follows the height cells. Each view reads its
own tile plane. A landing can have its outer corner on the ramp plane.
Arrow triggers exclude conveyor tiles on their own level. Only the
ground contributes to the plate survey below.

The bridge has its own tile choices, including the pale stones and
white corners that the ground palette would discard. A generated
[raised room or terrace](heights.md) already leaves room for its
projection. The picker draws it separately and places the stair over
the join. The generated layout still decides where paths and rooms go.

Run `python3 build.py atlas a3 2` for the two grids and their
[coverage](../../devtools/map-use.md). The `nebula-bridge` scenario
climbs the first ramp on seed 3 at depth 3, crosses the pink path past
the Mystery Data and takes the second ramp back to ground level.

## The breaks it showed

Its plates were learned in their pads' look, so a room of the layout that is
no pad (any room past a plate's 3 x 3, and floor two wide) took its
panels from the paths: a field of cobbles with a plate's middle somewhere
inside, its rims in stones cut off at every tile. A room's edge was the
worst place (1479 of 2969 breaks on 315 of 1086 panels), then where a path
meets a room (496), a room's corners (371) and notches (244).

## The tile pass in November

Two settings of its entry, measured over the atlas (`--atlas DIR:a3:2`,
six layers, 1086 panels):

| Laying | Breaks per 100 panels |
| --- | --- |
| As it was (its pads' look, lay 31) | 273.4 |
| Lay 63 (a room's rim takes no path's piece) | 272.7 |
| Drawn apart, lay 31 | 287.8 |
| Without its pads' look, lay 31 | 224.0 |
| **Without its pads' look, lay 31 \| 64** | **210.9** |

- **Its plates are platform floor** (`TILES_NO_PAD_LOOK`). Learned so, a
  room of any size is drawn as a plate: purple to its rim, stones at its
  corners, the star's lines across its panels. Floor two wide on the way is
  a plated way too, where it was cobbles.
- **`lay` 31 | 64**: the rules beside panels laid whole, but with its pads'
  panels alone laid whole, and it has no pads now, so its floor is picked
  tile by tile and what lies round it (faces, the stones under its
  corners) is laid from its maps' panels. Against lay 31 the pictures are
  the same but for fewer scraps at the joins (224 to 211).

Every layer counts fewer breaks (2969 to 2290); the nicks rose (845 to
973) and the seams on four of the six layers, the lines of two plates'
stars meeting where no map sets two plates side by side. The layouts are
as they were: each layer's coordinate data hashes the same. Its six rows
in `tests/atlas_baseline.txt` were written again.

## Which platforms the generator builds (#1145)

On 13 December 2026 the two ground grids from `--atlas DIR:a3:2` gave
these counts. A centre has floor on all eight sides. To count as a plate,
the nine panels must have open space outside both ends of each side.
Only the middle of a side may connect to a path. Each side votes for the
length of the straight, one-wide run leaving it, stopping before a turn,
a junction or a platform. Runs longer than three are outside the range
of the pad spurs and cast no vote.

| Ground grid | Centres | Plates | One panel | Two | Three |
| --- | ---: | ---: | ---: | ---: | ---: |
| Nebula Area 2 | 15 | 10 | 9 | 4 | 6 |
| Nebula Area 4 | 13 | 11 | 17 | 0 | 2 |

`NetAreaDef.plate_layout` turns this on for Nebula. As the game learns
each map, `layer_measure_plates` counts its ground floor once. Colours
all count as floor. The raised view and the mirror contribute no extra
votes. The [lead map](lead-map.md) for the layer seed supplies both
counts, even if a guardian's arena takes another try.

In the [generator](generator.md), each ordinary platform in a chain of
slabs or a web can be a three-by-three square, with probability given by
plates divided by centres. The other draws keep the layout's own shapes.
The lengths of the pad spurs follow the same map's votes. The web can
take a one-panel link too. Spurs try to leave a platform before branching
from a narrow path. Short dead ends only leave a side with floor behind
it. A missing profile, a map without plates or a Liberation board uses
the usual layout.

Where the lead has one-panel paths, the ring keeps its footprint and
takes a plate at each turn. The seven-wide ring has four plates. The
eleven-wide ring has eight around the outside and a ninth in the middle
on a short spur. The outer loop is still one room. The arena keeps its
own shape, and stairs and path widening still follow.

On the same leads, a slab signature becomes an open group of squares.
Their centres are four panels apart. Area 2 has groups of three with
gaps between them. The generator adds two paths to make an elbow the
player can cross. Area 4 has neighbours joined at the middle of a side,
so its group has four plates and three paths, leaving one side open.
A room eleven panels wide extends the row and each leg by one plate.
The whole group counts as one room. Ordinary platforms still take the
lead's mix of shapes.

A ring could lose its corners again when the tile fitter adjusted the
floor (#1152). Just before fitting, `layer_keep_plates` finds the complete
squares left after widening. It protects the nine panels and the three
positions along each outside edge, including the empty ones. The path
beyond can still change. Only the nine panels count as a pad for floor
cleanup. They keep their usual colours.

Compared with `48c1b1853` on 13 December, the 36 matching layers at
depths 2 and 3 in `--atlas DIR:a3:12` had 210 complete plates after
fitting, up from 84. Breaks per 100 panels fell from 229.0 to 147.4.
The [map-use report](../../devtools/map-use.md) counted the same pad
materials on both sides (#1151). The share of five-by-five outlines
seen in the originals rose from 14.2% to 31.4% on average. Stair samples
at depth 5 choose their seeds by the presence of stairs and are outside
this comparison.

On the walks to the exit and dealer the atlas counted 13 narrow
junctions, down from 21, and 133 exact stops, up from 117 (#1153).
The web at depth 2, seed 18720, has a wider approach next to the ring.
Its seams fell from 203 to 160, but the fitter missed an exact match
on 102 of 145 panels, formerly 74 of 122 (#1154).

## Walks through open groups (#1145, #1153)

On 20 December, `--atlas DIR:a3:40` gave 120 matching floors at depths
2 and 3. Against `3bc3e258d` the 45 slab signatures gained 73 complete
plates after fitting (157 to 230). Five-by-five outlines found on either
ground grid rose from 23.2% to 32.7% of their panels. Breaks per 100
panels fell from 192.3 to 161.8. The 75 rings kept their floor plans.

Across all 120 floors the exit and dealer walks went from 418 exact
stops and 27 narrow junctions in 7,172 panels to 405 and 22 in 7,110.
The chains gained five stops, the webs lost six and the guardian floors
lost twelve. All 40 arenas fit. On the chain at seed 34558, the walks
went from five stops and five narrow junctions to three stops and none.
Player movement and the rules for widening a path are unchanged.

The depth-five stair samples are selected separately. At seed 50413
the new floor has 141 panels instead of 127. Its stair still connects
the raised plate. The long two-wide link has broken edges, with 225
breaks across the floor, up from 177. The second sample now uses seed
58332. Both floors are in the [tile test](../../devtools/tile-test.md).

## White emblems on wide rooms

Nebula Area 2's twelve pale emblems each occupy their own centre.
Neither ground map has a pair on adjacent panels. A generated platform
wider than three can have several interior panels that each look like a
centre to the tile picker. Chain seed 50396 had a band of fourteen
adjoining emblems even after the slab change.

`nm_paste_stars` uses Area 4's plain centre where two ground centres
share a side. Only opaque tiles in the middle of the plate are replaced.
An isolated plate keeps the lead map's centre, the raised crossing keeps
its own tiles and the guardian's floor has its own pass.

On the same 120 floors, adjoining emblems appeared on 27 floors before
the layout change and 25 after it. After the drawing change none had a
pair. The check sampled the pale colour on all four arms of each emblem
and looked for another centre 32 pixels across and 16 up or down.
All 160 coordinate hashes and floor materials matched the layout-only
build, including the 40 stair samples.

## The guardian's floor (#1155)

The protected five-wide and seven-wide floors used to repeat the middle
of a plate across nine panels. Setting four centres apart left pieces of
the emblem at the joins. Instead, `nm_paste_stars` keeps the fitted floor
and sets one star over its middle before the floor coverage check.
`rim_star` takes the centre from the lead map, including the emblem on
Area 2. Area 4 supplies the plain ground and the lines between that
centre and the rim. Each diagonal repeats two tiles across for one down.
Only fully opaque tile pairs replace the picks. The rim, the path onto
it and the guardian's position stay where the generator put them.

Against `d2cb685b93d0`, all 40 coordinate hashes in `atlas a3 10` matched.
The 30 layers without a guardian drew identically. On the ten guardian
floors the [tile test](../../devtools/tile-test.md) counted 2,129 breaks
(down from 2,501) and 979 smaller nicks (up from 854). At depth 3, seed
209480 lost 61 breaks and gained 29 nicks around one complete emblem.
Seed 104751 lost ten breaks and six nicks. Both lost the same 48 nearby
mismatches where whole tiles replaced the picks.

## What the November pass left

- **A plate's star in ordinary rooms wider than a plate**: each panel of a
  wide room takes a plate's panel, so the stars' lines repeat and cross
  where two plates' panels meet. BN5 has no plate larger than 3 x 3 to lend
  a wide room's middle.
- **A room's edge** (1084 breaks on 315 panels, from 1479): a plate's rim
  where a layout's room is no plate's size, a stone or half a star's line
  cut at a tile.
- **Where a path meets a room** (520 on 224, from 496): a path's cobbles
  end in steps against a plate's rim, which BN5 joins at a plate's side
  middle only.
