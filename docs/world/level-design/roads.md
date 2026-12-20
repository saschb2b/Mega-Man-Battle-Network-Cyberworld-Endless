---
type: Feature
title: "Roads on the way"
description: "Roads: in an area whose map has a second look of walkway, found as it is learned (BN4's Park Area's orange roads, its ACDC Area's cyan, its Town Area's yellow), the walkways of a layer's way from its arrival to its exit are drawn in it, the side paths in the area's walkways; a look alone, no rule of play (`nm_mark_roads`, `TILE_ROAD`, `learn_roads`)."
tags: [world, level-design, tiles]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-20T16:52:02Z }
sources:
  - id: owner-call
    resource: "the owner's answer in the session, 13 November 2026"
    title: "Which walkways a layer draws as roads: the way to the exit"
  - id: park-map
    resource: "docs/rom/bn4.md"
    title: "Park Area 1's coordinate data: its orange paths plain floor"
---

# Roads on the way (built: BN4's Park, ACDC and Town Areas)

BN4's Park Area 1 has two looks of walkway: pink, and orange roads a panel
wide in a pink and blue rim, with rounded bends and striped joints. In the
map's data both are plain floor ([BN4 Red Sun's tables](../../rom/bn4.md),
Park Area 1's coordinate data; in play assumed so,
[Sources](../../research/sources.md), BN4's Park Area). Three of its five
exits lie at the end of an orange road, in an arrow's head. The
[measure of what a layer uses of a map](../../devtools/map-use.md) named
them as the largest kind of floor a layer left out. BN4's ACDC Area has
cyan roads and its Town Area yellow ones, the same motif.

## Which areas have roads

None is named: a road is found in an area's own map as it is learned
(`road_hues`, `src/map/netmap_learn.c`). Its walkways on the ground (floor
a panel wide, in no 2 x 2 block) are counted by their hue. The area's own
walkway hue is the one its settings name, or the one most of its maps'
walkways show; a road is another hue, none of its platforms' and none
next to its walkways' own, shown by a dozen panels, five of them in one
straight run, and mostly in the open (a quarter of its panels at least
with no other floor beside them).

| Area | Its walkways | Its road | Panels, longest run |
| --- | --- | --- | --- |
| BN4's Park Area | pink | orange | 30, 11 |
| BN4's ACDC Area | white | cyan | 15, 8 |
| BN4's Town Area | pale cyan (Town Area 1's) | yellow (Town Area 3's) | 20, 5 |

Every other area's map was surveyed the same way (13 November 2026) and
has none on the ground. What the rule turns down, and why it is right to:

- **A platform's hue a panel wide**: Central's green strips, Robot
  Control's grey.
- **A shade of the walkway's own**: a dark area's blue beside its cyan (16
  panels, a run of 9), which as a road drew no different.
- **A joint's or a pattern's hue**: BN4's Undernet's steel joints (42
  panels, never three in a row), the Undernet's bridges of three hues.
- **A look that lies between other floor**: BN5's Oran Area's brown planks
  between its hubs (34 panels, a run of 6, but an eighth of them in the
  open): as a road it was laid in scraps.

BN6's and BN5's second systems of floor run on raised levels (End Area's
highway, Sky's paths, Seaside's): 84 panels a panel wide at most on any
one level, and no road a layer's ground could take as it stands.

## What a layer does with them

The owner's call (13 November 2026), of three put to him (the way, by the
seed, the arrow lanes): **the walkways of the layer's way from its arrival
to its exit are roads, the side paths stay pink.** Nothing else changes:
the layout, the walls, the battles, what stands where.

The design, by the game-design skill:

- **The dialectic** it serves is the layer's own: push on to the exit, or
  look round for what the side rooms hold. A road says which is which
  without a marker; the choice stays the player's.
- **The loop layer** is the walk across a layer, moment to moment. It
  feeds nothing new: no reward, no cost, no state.
- **The pattern** is the golden path signposted in the world's own colour,
  the way BN4 itself lays its roads towards its exits. It is diegetic and
  costs no HUD.
- **The smell watched** is the one the statistics already show: players
  leave half a layer's data behind. A road makes the short way plainer.
  It is one area of the BN4 set, so the dose is small, and the statistic
  on data taken per layer is the thing to read before another area gets
  roads.

Rooms on the way stay rooms: a road is the look of a walkway, a floor one
panel wide. Where the way was widened to two panels (the generator's cap
on one-wide walkways, [the generator](generator.md), Navigation) it is
platform floor and no road. A pad is no road either.

In Town, leave crossings and the panel on either approach in pale
cyan. Inside a room the pad mask marks the street grid. On the outer
boardwalk, count the four neighbours of each walkway panel on the
route. Three or four neighbours mean a side path meets it there.
The curves reach past the crossing, so a yellow
road ending there cuts the blue rim. At a bend, look two panels along
each arm. If either falls off the walkway, use cyan for the turn.
Trim short runs after those cuts.
The [street grid](generator.md) needs the same edges at every junction.
For #1164 check the [original field](../../devtools/tile-test.md)
below the round end and at the right bend. Both short yellow runs
become cyan after trimming.

## How

- **The way** is the generator's (`ng_mark_way`, the shortest walk from
  the arrival to the exit or the guardian), handed to the map as
  `NetLayout.way`. The legalizer then changes cells, among them a lane of
  a way widened to two, so the map walks it again over the floor as it
  stands, between the same two ends, keeping to the generator's cells
  where it can (`nm_mark_roads`, `src/map/netmap_roads.c`). It reads the layout
  alone, so a layer is the same from its seed.
- **The look** is learned from the area's own map a second time
  (`learn_roads`, `src/map/netmap_learn.c`): the roads' hues as its
  walkways, its walkways as the floor that lends no tiles, no platform
  floor, its panels laid whole whatever the area's own are. Park Area 1 gives 46 whole
  panels and 55 in part, per mirror image.
- **Drawn apart.** A walkway cell on the way is marked `TILE_ROAD` while
  the tiles are picked; the legalizer reads walkway floor as before. Each
  run of road is a piece of its own, after the rooms and before the rest
  of the floor (`src/map/tilemap.c`), picked from the roads' books.
- **Its ends.** Park's map ends a road in an arrow's head or at a pink
  walkway, never at a platform; BN4's ACDC Area 1 and 2 run theirs into
  a square's side through a gate in its rim (seen in their maps as the
  atlas draws them, `src_b34_90_0` and `_1`). A road's rim is wider than
  a tile picked alone may draw. So a road is laid as if it ran on two
  panels under whatever floor it meets (`pieces_floor`), and only its own
  panels' tiles are kept (`road_draws`), behind the room's
  (`stack_road`): its rim runs whole up to a room's edge, and a road of
  three panels between two squares draws whole.
- **No scraps.** A run of road shorter than three panels is walkway
  (`drop_short_runs`, `src/map/netmap_roads.c`): what the way left between two
  stretches of wider floor (a junction widened to a block, a room) was
  all ends, and drew as a block of the road's hue with no rim, in steps
  where it met the walkway (a player's layer, 15 November 2026). Tried
  and dropped: ending a road a panel before the room it meets, at a
  walkway (BN4's ACDC Area 2541 to 2586 breaks over 8 layers: the walkway
  panel between them drew as stubs); learning the area's other maps'
  roads too (no layer changed: Area 1's are drawn a pixel lower, `dv` 4
  against 3, and lend no panel; Area 2's add no shape the layers ask
  for).
- **Only the bends its roads show.** A road turns where its map, or its
  mirror image, has the bend: a panel of road with road on those two
  sides alone (`cut_unseen_bends`, `src/map/netmap_roads.c`, read from
  the road books' neighbourhoods). Elsewhere the bend's panel is walkway
  and the road ends on either side of it, under it, and a side left
  shorter than three panels is walkway too (above). BN4's ACDC Area's map
  has the bends whose inner corner faces the screen's left or right and
  not those facing up or down: laid in pieces, they left the void through
  their inner corner, the navy squares in the cyan a player saw where the
  way turned up into the exit's square, a white walkway joining it there
  (15 November 2026; drawn by hand, all four turnings, with and without
  the walkway). Now that layer's road ends a panel short of the turn, at
  the walkway, and the turn is the walkway's own.
- **Thin books** (`TileGrid.thin`, `src/map/panels_lay.c`). One map's
  roads are a few dozen panels, where an area's walkways are hundreds, and
  a road's rim lies past where a tile picked alone may draw: a panel that
  does not meet its neighbour cannot fall back on single tiles, the rim
  would be a gap. So:
  - **A straight run is laid from one plain panel** (`lay_plain`). Park's
    map has two to six panels between a joint and the next, a bend or an
    end, and all but the middle ones carry the start of what follows.
    Laid on by its map's neighbours and then by whatever suited, a run
    longer than the map's took a panel that did not meet the last at every
    step, and the joint's panel, which meets anything across its gap, at
    each: a ladder of joints. The plain panel is the one of its shape that
    meets itself on both sides, of those one in the open (no other floor's
    art in the tiles round it).
  - **Beside a panel laid whole, its map's own tiles** (`keep_to_whole`),
    set before any tile is judged by how it meets its neighbour: a rim
    tile from another place did not meet the plain panel, and every second
    panel of a run was taken up.
  - A panel taken up is laid again from another that meets what is laid
    round it, or in pieces (`lay_again`, `lay_thin`); what is still open
    round the floor is filled from any panel alike.
  - A road's end lies two panels under what it meets and is never drawn:
    how a panel meets it takes none up (`hidden_end`), and an end's panels
    (an arrow's head, wider than its panel) and those round it lend
    nothing where the floor has no end (`ends_near`).
  - Nothing is picked alone off the road's floor or on a corner's tip
    (`tilemap.c`, `on_floor`).

## ToyRobo Comp

The three [Red Sun maps](../../rom/bn4.md) show a turquoise track,
pink paths and free-standing square platforms. You can see the backdrop
around each platform, right up to the narrow bridge in the middle of a
side. The owner's layer 7 had the opposite problem. Several squares
stood on larger floors. Fitting the frame more carefully still left a
skirt of walkable floor round it.

ToyRobo now keeps the winding route and crossing lattice of
[Robot Control](identity.md), with 3 by 3 stations in place of its long
slabs and broad crosses. The lead map supplies the mix of spur lengths.
A loop between two stations follows the same line if they already share
a bridge. The guardian's approach and paths out to pockets keep to the
middle too. The generator and the map keep the same nine panels, their
corners clear and the links one panel wide. The guardian keeps the full
arena, drawn as a continuous pink floor with blue insets.

The track follows the marked way. Green landings open towards it and
the side stations have blue centres. Each face can take its own rim,
steps or ramp. A single panel between stations fits two half ramps.
The track and the ribbed paths use pieces of both tile planes from
all three maps, read when the area is learned. The balloons and
fireworks remain visible through the gaps. The colours and route are
our wayfinding choice. They imply no new movement rule.

### Check the spacing

With Red Sun USA, `--atlas DIR:a21:50` drew 200 maps, including
50 guardian arenas and 50 stair cases selected by the atlas. Count the
3 by 3 squares of `p` in `cells_b40_*.txt` with no floor immediately
outside either end of any side. All 2,239 ordinary rooms passed. The
[tile test](../../devtools/tile-test.md) found no floor holes and no
objects at mouths. On the first 14 seeds of each layout and 14 guardian
seeds shared with the previous build, the number of breaks fell from
8,440 to 6,065 and nicks from 5,482 to 4,516. The layouts changed too,
from 7,234 panels to 6,006. Direct placement bypasses the generic
picker, so its counts of whole panels and seams are not comparable.

Check the live walk at `--seed 3960276311 --run-depth 7`. From frame
376 run down-right for 52 frames, then up-right for 112. On this seed
12 of 12 rooms have clear rims, up from 3 of 10. Its breaks fell from
246 to 114 and its nicks from 163 to 83.

### Check the rails

A sawtooth along the gold rail came from clipping the last three
pixels of the lower face every 16 pixels. On a slope, both edges need
the corners of one more row of tiles every eight pixels. The straight
pink paths also need a continuous face between their rounded ends.

Compare the finished map with the [originals](../../rom/bn4.md).
On layer 7, check the long straight out of the second station, the bend
at (480, 368) and the upper pink path. On layout 6, depth 2, layer seed
21078, check the other straight and both slopes. Six samples spanning
17,110 pixels matched the originals, including the edges. For the live
climb, use `--net-biome x21 --seed 811 --run-depth 5`. After the arrival,
place the player at (−44, 60) and run up-left to the next station.

## Not mended

- **Bends.** Park's map has each kind of bend once or twice, some only
  beside other floor, which lends its tiles in part. A bend its map shows
  is laid whole where its map's panel fits and in pieces where not: then
  with a nick at its inner corner, a tile past its tip or a gap at it. A
  bend no map shows is no longer laid (above, Only the bends its roads
  show; drawn by hand, `R` in [the tile test's hand
  floor](../../devtools/tile-test.md), A floor drawn by hand).
- **A road's end at a walkway's turn.** Where a road now ends at the
  walkway panel of a cut bend, the road's last panel, laid as if it ran
  on under it, shows a sliver of its hue under that panel's side face
  (kai6's layer, BN4's ACDC Area): the end's tiles kept are the road's
  own panel's, and the tile it shares with the walkway's face is one of
  them.
- **Joints.** A run is plain from end to end. BN4 sets a striped joint
  every few panels; a layer's road has one only where a panel outside a
  run happens to carry it.
- **The tile test's counts.** Park's layers count more breaks with roads
  (per 100 panels 90 before, 96 now): no map of BN4 shows a road at a
  room, so each such join counts, as a walkway's does.
  `tests/atlas_baseline.txt` holds the new counts. With no scraps, Park's
  6 layers count 905 breaks (921), Town's 2722 (2756), ACDC's 8 with its
  rooms framed ([the generator](generator.md), Tile picking) 1808 (2541).
- **Where a road meets a pink walkway** side on, the walkway ends plainly
  at the road's rim; BN4's own change of look end to end (a line across)
  is not learned, as each look's learning skips the panels beside the
  other.
- **The New 3DS's heap** with two more books is not measured
  (`tools/heap3ds.py`).
- **Town Area's roads** are the roughest of the three: its map has 22
  whole panels of road, and its layers count 7% more breaks with them
  (per 100 panels 329 to 352).
- **Raised roads.** A second look of floor on a raised level is not found:
  a layer has no place for it.
