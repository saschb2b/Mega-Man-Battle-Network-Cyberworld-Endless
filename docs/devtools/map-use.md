---
type: Measurement
title: "What the layers take from a map"
description: "The atlas counts, per area, how much of each original map its generated layers ever draw (two thirds of the maps' tiles, two fifths of their different tile pictures) and draws each map with the unused tiles tinted; what stays unused, by kind."
tags: [devtools, level-design]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-17T16:33:08Z }
sources:
  - id: tool
    resource: "src/dev/lent.c, src/dev/atlas.c"
    title: "The count and the atlas that runs it"
  - id: run
    resource: "python3 build.py atlas all 6"
    title: "The run the table is from, 13 November 2026"
  - id: layers
    resource: "python3 build.py tiles 2 && python3 tools/map_use.py"
    title: "The per-layer comparison, 13 December 2026"
---

# What the layers take from a map

The owner, 13 November 2026, on BN4's Park Area: the learner "seems to not
fully scan and reuse all details of the original maps, e.g. the yellow
parts"; it should "analyze it fully to fill the generator with all DNA
from the original map". Before changing the learner, this measures what
it leaves behind.

## The measure

The atlas ([the tile test](tile-test.md) runs it) keeps every tile picture
an area's generated layers draw, over all its layouts and seeds, and the
mirror image of each. Then it goes through each of the area's original
maps, tile by tile and layer by layer, and asks whether a layer drew that
picture anywhere (`src/dev/lent.c`). A tile's picture is its 64 pixels as
the game shows them, so the count does not depend on tile numbers or
flips.

```bash
python3 build.py atlas all 6     # .build/atlas/lent_bNN_GG_N.bmp and lent.txt
```

Each map comes out as `lent_bNN_GG_N.bmp` (area, map group and number):
the map as the game draws it, the tiles no layer used tinted red. Its
line in `lent.txt` gives two shares:

- **tiles drawn, used:** of the map's tiles that draw something, how many
  show a picture some layer draws. A plain floor repeated a thousand times
  counts a thousand times.
- **different, used:** of the map's different tile pictures, how many a
  layer draws. This is the share of the map's art that reaches a run.

For [Nebula Area 4](../world/level-design/nebula-tiles.md) the `planes`
line gives the used and drawn tile counts for the ground and for the
bridge with its ramps. The report compares the rear plane and ground
grid in one column and the front plane and grid at 64 in another.
The full map remains the preview. The unused tile overlay and distinct
picture total cover the entire map. A repeated picture counts once in
that total. The front plane’s unused tiles are classified by the
projected treads before counting the rest as raised, even where a
ground panel shares the screen position.

## Each generated layer beside its originals

Run the [tile test](tile-test.md) and then compare its finished atlas.
The second command reads the atlas alone. Keep the report with its
pictures locally, out of git.

```bash
python3 build.py tiles 2
python3 tools/map_use.py
# Open .build/atlas/map-use.html
```

Open an area, then a layer. Switch between the area's original maps
beside it. The seams link marks the joins on that layer. The red tint
under **Unused tiles** marks the original's art missing across the sample.
Each column compares the layer with one original. **Any** pools the
originals and counts each matching position once.

- **Tile groups** measure how often four whole 8×8 tiles, in a square,
  appear together in an original. Slide the square one tile at a time,
  keeping the edges against sky and skipping empty sky. Accept the
  original's combined picture or its back plane alone, also on raised
  floors. Object markers on the generated image can hide matches.
- **Panel patterns** measure how often a panel and its eight neighbours
  have the same arrangement of platform, walkway, pad and empty space.
  In an area with `TILES_NO_PAD_LOOK`, count a pad's underlying material
  on both sides. Previously the source called it a pad even when the
  generated grid called it ordinary floor (#1151). With just this
  correction, Nebula's chain at depth 2, seed 10801 on 48c1b1853 goes
  from 10.6% to 43.1%. Its outline and picture are identical.
  Include the alternate views learned for [roads](../world/level-design/roads.md).
  Count stripes as walkway and skip windows containing an unclassified
  third surface. Compare the grids the atlas reports, which flatten the
  generated layer's heights.
- **Outlines** look two panels out in every direction. All 25 positions
  must agree on floor or empty space. A third surface counts as floor
  here. All three comparisons accept a horizontal reflection.
- **3×3 squares** count solid squares of floor with openings only at
  the middle of a side. Two such squares four panels apart centre to
  centre with floor in the gap have one **single-panel link**. Count
  each link once, in either axis. A row of three squares can have two
  links. **String sizes** count squares in each connected group of two
  or more, largest first. Two links can give one string of three or
  two separate pairs. Count a square once even on a loop or at a fork.
  **Occupied sides** count exits onto floor, including both ends
  of such a link. A **one-panel dock** ends immediately beyond a side.
  A corner or fork one panel farther on rules it out. These are counts
  of floor shapes, independent of the art on them. The counts under
  each original use its base grid, including
  third surfaces. Open a generated layer to see its counts.
- **The fraction** reads in the other direction. Of the original's
  different panel patterns, how many occur on this layer? Expand the
  count below the original for the patterns missing from every layer
  sampled in this area.
- **Patterns less common on generated layers** ranks the five largest
  drops in frequency, in percentage points. For each pattern the first
  line counts its occurrences on the original's base grid, the second
  across all sampled layers in that area. Divide each by the number of
  eligible panels on that side. The base grid avoids counting a second
  reading of the same floor as roads. A layer can mix several maps, so
  these gaps identify places to inspect, without setting a quota.
- **Exclusive groups** are distinct tile groups seen on this layer that
  match only one of the area's originals. A match can arise by chance.
  The [lead map](../world/level-design/lead-map.md) and the other books
  can share whole stretches of floor. These comparisons cannot establish
  which book supplied a tile.

### 13 December 2026, two seeds per layout and the stair cases

The 298 layers across 39 areas matched a median **88.2%** of their tile
groups and **69.3%** of their panel patterns. Looking back at the 68
source maps, every map had a match. Of 473,789 drawn tiles, 349,868
matched (73.8%). Of 49,974 different pictures, 23,144 matched (46.3%).
Of 4,580 different panel patterns, 1,831 were absent. Each original
counts its own distinct pictures and patterns. Other seeds may show more.

On these same seeds before the stair and edge changes, 352,148 drawn
tiles and 23,304 different pictures matched. The cleaner joins cost
160 distinct picture matches in total, including 74 in Weather Comp
and 32 in BN4 Town. The earlier stairs carried pieces of their old
surroundings. Those pieces counted as reuse too. The counts alone
cannot tell which lost matches were fragments.

The median **5×5 outline match was 18.8%**. To see how much the
originals themselves vary, set aside each original in turn and score
both its base grid and each generated layer against the remaining maps
of its area. Take the median layer for each such comparison. Across the
47 comparisons in 18 areas, both medians were 13.7%. The originals
scored higher in 30 of the 47 comparisons. Robot Comp stands out.
Its three originals matched the others at 37%, 76% and 52%, their
corresponding median layers at 15%, 29% and 28%. An exact outline can
miss by a single panel. These numbers point to layouts to inspect
alongside the [generator's navigation measures](../world/level-design/generator.md).
They say little about the length or ease of a journey.

Among the 47 maps in areas with several originals, 46 had at least one
exclusive group in the sample. BN4 ACDC's `90:0` had none on its eight
layers, although 295 of its 659 different single tiles occurred. In
Robot Comp, `80:0` had just one exclusive group on each of six layers.
These are good places to look for art that travels only in pieces.

The whole maps were compared by eye with examples at both ends of each
area's local match range. A few differences worth checking on the next
pass follow.

| Area | What to look for |
| --- | --- |
| Central, Seaside, Green | Central's blue walkways and separate pads carry over. Seaside has less yellow boardwalk along the rims. Green's orange spurs survive, with fewer parallel rungs close together. |
| Sky, Nest | Sky's square platforms recur more clearly than the spokes around the hub. Nest's holes carry over more often than the prominent raised block. |
| Judge Comp | The median panel match is almost 99%, yet just 18.7–28.0% of each map's different pictures appear. The broad tree crowns and branching trunks at the ends were missing from the examples reviewed. |
| Weather Comp | Clouds recur, the pale crossing bands are sparser, and 214 of 318 original panel patterns were absent. Check the rims at the stair crests. |
| CopyBot Comp | All 42 panel patterns occur across the sample, yet only about 73% of tile groups match on the median layer. Check the outlines around spikes and rails. |
| BN5 Nebula, SciLab | Nebula's small connected squares give way to larger solid fields. SciLab's stepped rings are hard to see in the simpler hubs. Check the pad classification as well as the room sizes. |
| BN4 Park | Separate yellow paths recur. Broad pink rooms leave fewer of the original's curved returns. |

For the next edge pass, the 274 ordinary layers in `places.txt` have
8,933 breaks on 5,183 panels where walkways meet rooms, against 12,352
on 14,211 room edge panels. Walkway ends have 1,686 on just 531 panels.
Start with those joins. Inspect whole edges and the role of each missing
piece before reusing it. A fragment of a trunk, a pad or an overhead
crossing can raise the reuse count and still spoil a walkway.

### Town Area, 13 December 2026

Compare the same 40 layers of BN4 Town (`atlas a16 10`) before and
after [the walkway change](tile-test.md), against c7dd0b5aa. All 40
had at least one group exclusive to Town 1 and one exclusive to Town 3
in both builds. Layer means against either source changed as follows.

| Match | Before | After |
| --- | ---: | ---: |
| 2×2 tile groups | 77.6% | 78.7% |
| 3×3 panel patterns | 57.7% | 60.9% |
| 5×5 floor outlines | 6.7% | 7.6% |

Town 1 (`91:0`) contributed 345 then 347 of 498 different pictures,
Town 3 (`91:2`) 201 then 202 of 680. The sample still covered 30 of
Town 1's 32 panel patterns and all 28 of Town 3's. The gain came mostly
from placing familiar pieces together more often. Many of Town 3's
pictures still lie outside the squares it lends.

After [separating the walkway tiles](tile-test.md) on the same 40 layers,
the mean 2×2 match rose from 78.7% to 80.7% and the lowest layer from
70.6% to 74.7%. Town 3 still contributed 202 different pictures.
Town 1 went from 347 to 251 of 498. The loss includes pieces of its warp
that had turned up on plain paths. Of its 5,040 drawn tiles, 4,559 still
matched, down from 4,662.

The floor grids stayed the same. A crossing between two parallel paths
(`b.b/bbb/b.b`, also read reflected) occurs 37 times among 190 eligible
panels in Town 1 and just 7 times among 7,633 in the sample. The two
Town 1 patterns missing altogether (`.../bb./..b` and `b../.b./.b.`)
occur once each in the original. The large difference is how often
the lattice repeats.

### Town's parallel streets, 13 December 2026

Count a pair where two rows of floor run together and the row between
alternates between openings and links for at least five panels. A solid
block or two unrelated paths score zero. The rows run along B in the
original and x on the layer. The source grids from Red Sun show four
spans of nine and one of eight in Town 1, none in Town 3. Town 3 has
two framed squares with centred exits. The [generator](../world/level-design/generator.md)
uses the longest span, trimmed to an odd width that fits the room.
It needs at least seven panels to leave space between the squares.

Before #1146, none of 40 Town layers from 0f0de2047 had a pair.
All eight layers of the new two-seed atlas have a nine-panel pair.
The atlas searches for stairs, so both depth-five seeds changed.
For the six matching seeds alone, breaks fell from 1,742 to 762,
nicks from 863 to 432 and seams from 477 to 147. Floor panels also
fell from 1,127 to 976. The walks to the exit and dealer crossed 25
junctions against 9 and required 33 exact lineups against 27 (#1165).
A lower break count does not measure ease of walking.

### Seaside, Sky and Green, 13 December 2026

Compare `atlas 1,2,3 10` with 58c0d69f7 after [separating the floors
at crossings](tile-test.md). Count the 2×2 groups against each area's
source pictures as above. All 30 Seaside layers kept a group exclusive
to each of the three source maps. All 40 Sky layers kept one exclusive
to each of the two sources. Green has one source. These counts refer to
the maps supplying floor tiles, excluding maps used only for objects.

| Area | Mean group match | Breaks | Nicks | Seams |
| --- | ---: | ---: | ---: | ---: |
| Seaside | 85.23% → 86.58% | 8,177 → 7,210 | 2,623 → 2,144 | 3,124 → 3,566 |
| Sky | 88.03% → 88.13% | 6,321 → 6,245 | 2,973 → 2,934 | 4,088 → 4,073 |
| Green | 88.29% → 88.28% | 4,492 → 4,418 | 3,223 → 3,035 | 2,283 → 2,283 |

The gains concentrate on walkway runs, ends and joins to rooms
(294, 292 and 252 fewer breaks). Pads gained 52 breaks. Seaside
route seed 31807 gained 13 breaks and lost six nicks. All 110 layers
kept their coordinate hashes and none had a hole left.

Some original pictures appear less often or drop out. Of the distinct
pictures in Seaside 1, 2 and 3 the layers used 515, 260 and 432
(previously 527, 255 and 424). Sky 1 and 2 contributed 543 and 507
(previously 551 and 521). Green held at 316. A picture including a
second floor behind the first can drop out when the edge is kept
alone. The two counts answer different questions.

### Robot Control, 13 December 2026

On the atlas grids the three Robot Control sources have a layout
feature no 5×5 window can show in full. Map `80:0` has 18 small
squares and 14 single-panel links, `80:1` has seven and two and
`85:3` has 20 and six. Counted on the original base grids above and
checked against the map pictures. The one-panel links enter square
on through the white arcs.

Against 93340a6d8 over `atlas 11 30`, [pairing existing spurs](../world/level-design/generator.md)
and [drawing the mouths](tile-test.md) took the 90 layers from one
link to 35 on 34 layers. The 30 routes had eight links, crosses 12,
the 30 depth 3 layers 15. The number of intact squares went from 188
to 180. Most layers still lack a pair, and even those with one have
much less of the original grids of squares. Adding extra pads to
every spur in a smaller trial increased breaks by 1,156 on 30 layers.

Mean tile group matches rose from 89.75% to 90.39% and outlines from
33.5% to 34.2%. Panel matches fell from 79.8% to 79.4%. The navigation
count went from 261 lineups and 16 junctions to 259 and four. No floor
holes were left. The wider sample includes the first 30 layers tried.
Distinct tile pictures matched on each source rose from 468 to 500
on `80:0`, 518 to 547 on `80:1` and 524 to 556 on `85:3`.

### Robot Control strings, 17 December 2026

On the same base grids, `80:0` has strings of 11, 3, 2 and 2 squares,
`80:1` has two pairs and `85:3` has a string of 7. The number of
squares with opposite neighbours is 5, 0 and 2 respectively.

On `atlas 11 30` against fe42069eb, group both samples by the
[shape lead](../world/level-design/lead-map.md) the layer seed selects
now. Include depth 3 in the layout actually built. Each cell gives
whole squares / links / strings of at least three. Every such string
in the generated sample was a straight triple.

| Source | Layout | Layers | Before | After |
| --- | --- | ---: | ---: | ---: |
| 80:0 | route | 17 | 40 / 8 / 0 | 42 / 18 / 6 |
| 80:0 | crosses | 13 | 23 / 5 / 0 | 31 / 9 / 4 |
| 80:1 | route | 20 | 36 / 3 / 0 | 36 / 3 / 0 |
| 80:1 | crosses | 10 | 20 / 5 / 0 | 20 / 5 / 0 |
| 85:3 | route | 14 | 34 / 7 / 1 | 29 / 9 / 3 |
| 85:3 | crosses | 16 | 27 / 7 / 0 | 31 / 7 / 1 |
| All | Both | 90 | 180 / 35 / 1 | 189 / 51 / 14 |

Of the 30 forced routes, four had a triple. Five of the 30 forced
crosses and five of the 30 guardian layers had one. Layers without a
link fell from 56 to 53. Required lineups fell from 259 to 239 with
four junctions in each sample. The [generator](../world/level-design/generator.md)
keeps the same number of spurs. The [tile test](tile-test.md) checks
the rims where the way across widens a link.

## What the six-seed run found in November

Six seeds per layout, every area (39 areas, 68 maps): the layers draw
**67%** of the maps' drawn tiles and **42%** of their different tile
pictures (20926 of 49974).

| Area | Maps | Tiles drawn | used | Different pictures | used |
| --- | --- | --- | --- | --- | --- |
| Central | 2 | 10077 | 74% | 1898 | 56% |
| Seaside | 3 | 29247 | 77% | 2053 | 58% |
| Sky | 2 | 14042 | 68% | 3012 | 40% |
| Green | 1 | 8146 | 87% | 937 | 32% |
| Graveyard | 1 | 9201 | 63% | 631 | 41% |
| Undernet | 2 | 19622 | 66% | 2189 | 37% |
| Secret | 1 | 12272 | 79% | 673 | 51% |
| Nest | 2 | 15403 | 66% | 1943 | 28% |
| Comp | 1 | 2220 | 100% | 131 | 100% |
| Homepage | 1 | 1592 | 100% | 139 | 100% |
| Comp B | 1 | 1592 | 100% | 139 | 100% |
| Robot Comp | 3 | 19063 | 44% | 2690 | 40% |
| Aquarium Comp | 4 | 36134 | 75% | 3194 | 35% |
| Judge Comp | 4 | 24971 | 76% | 3623 | 21% |
| Weather Comp | 4 | 36874 | 45% | 2889 | 22% |
| CopyBot Comp | 1 | 4859 | 59% | 794 | 58% |
| ACDC HP | 1 | 1592 | 100% | 139 | 100% |
| Green HP | 1 | 1592 | 100% | 146 | 100% |
| Sky HP | 1 | 1592 | 100% | 139 | 100% |
| BN5 ACDC | 2 | 8584 | 83% | 1328 | 67% |
| BN5 SciLab | 3 | 15226 | 74% | 1933 | 51% |
| BN5 End | 3 | 25382 | 68% | 2920 | 44% |
| BN5 Nebula | 2 | 19007 | 82% | 1967 | 49% |
| BN5 Oran | 2 | 14478 | 71% | 2177 | 42% |
| BN5 Undernet | 2 | 17041 | 91% | 1625 | 75% |
| BN5 dark 1 | 1 | 4888 | 38% | 708 | 29% |
| BN5 dark 2 | 1 | 7206 | 52% | 603 | 33% |
| BN5 dark 3 | 1 | 9102 | 52% | 642 | 30% |
| BN5 dark 4 | 1 | 8233 | 49% | 600 | 32% |
| BN5 dark 5 | 1 | 8830 | 51% | 497 | 40% |
| BN5 dark 6 | 1 | 8987 | 53% | 365 | 61% |
| BN5 dark 7 | 1 | 7740 | 52% | 537 | 41% |
| BN5 dark 8 | 1 | 8445 | 55% | 317 | 66% |
| BN5 dark 9 | 1 | 7862 | 51% | 391 | 52% |
| BN4 ACDC | 3 | 13331 | 57% | 2134 | 35% |
| BN4 Town | 2 | 10893 | 48% | 1178 | 32% |
| BN4 Park | 1 | 6259 | 63% | 837 | 35% |
| BN4 countries | 1 | 7447 | 76% | 677 | 36% |
| BN4 Undernet | 2 | 14757 | 84% | 1179 | 46% |

The home pages and the two plain comps use their one small map entirely.
Everywhere else more than a third of the art never appears, and in the
Judge and Weather Comps four fifths of it.

## What stays unused, by kind

Read off the tinted maps of Park, Central, Sky and Town Area 3:

- **Floor of another kind.** The largest share. The learner reads a map
  as one floor (two materials at most) and skips the rest by hue: Park's
  yellow paths with their bends, stripes and arrow heads; Sky's pink hubs
  and its lower path; all of Town Area 3 but its squares (roads, hubs and
  the lower level, left out on purpose: [the tile test](tile-test.md), A
  border kept whole). None of it has a place in a layer today, because a
  layer has no third kind of floor to put it on.
- **What crosses over or under.** Park's overpasses and the ramps up to
  them, on the map's second layer.
- **Set pieces.** A map's warp pads beyond the one kind a layer sets, its
  gates, the arrows where it leaves for the next map, Central's building.
- **The outside of a turn and of an end.** A rounded bend's outer rim, a
  round end's far side: tiles the learner turns down because the art runs
  past the line a tile may draw up to. The same cause as the notch under a
  Park platform's right corner.

## Where the unused tiles lie, every area

The owner's concern is variety across the whole board, not one map at a
time (13 November 2026). So the measure also says where in its map each
tile picture no layer drew lies (`lent.c`, `place`; `tiles_src_panels`):
by the panel its middle is in as the area's tiles are learned, and by the
walls' heights, since floor at a height is drawn that much higher. Over
all 39 areas, two seeds a layout, layers draw 40% of 49974 different
pictures; of the 29986 they leave:

| Where | Pictures | Share |
| --- | --- | --- |
| Away from any floor | 8357 | 28% |
| Beside the layer's own floor (a panel away at most) | 6721 | 22% |
| On the layer's own floor | 6118 | 20% |
| On floor at another height | 3379 | 11% |
| On floor of another kind | 1790 | 6% |
| On its pads (small platforms on spurs) | 1633 | 5% |
| On ramps between two heights | 1494 | 5% |
| Beside floor of another kind | 494 | 2% |

No one place holds most of it. What the tinted maps show in them is a
few families that come back in area after area, under different places
of this table:

- **A second look of walkway**, a road: Park's orange, BN4's ACDC Area's
  red, BN5's SciLab's at its exits, BN5's End Area's raised highway with
  its ramps, Sky's. It counts as other floor where the area's settings
  skip its hue, as the layer's own floor where they do not, and as raised
  floor where it runs at a height. A road mostly ends in an arrow's head
  at an exit.
- **Pads and hubs of other looks**: BN4's ACDC Area's round red hubs,
  Sky's cross-shaped pads, End Area's domed ones. A layer's pads all take
  the one look.
- **Marks on the floor**: one-way arrows, caps at crossings, Mr. Weather
  Comp's belts of lamps across its field.
- **Things**: the Aquarium's tanks and stepping stones, Mr. Weather Comp's
  clouds. Free-standing scenery (`decor.c`) is a small part: three areas
  have any (Robot Control, the Aquarium, CopyBot). A wider rule for it
  (what is joined to the floor told pixel by pixel) gained 0.3 points and
  took pads' leg labels for scenery; it was dropped.

| Area | Used | Left | On its floor | On its pads | On other floor | Raised | Ramps | Beside a floor | Away |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Judge Comp | 19% | 2947 | 740 | 144 | 565 | 0 | 0 | 1122 | 376 |
| Weather Comp | 21% | 2284 | 952 | 115 | 64 | 139 | 103 | 316 | 595 |
| Aquarium Comp | 35% | 2081 | 87 | 0 | 0 | 360 | 283 | 86 | 1265 |
| Sky | 37% | 1902 | 37 | 11 | 83 | 792 | 204 | 168 | 607 |
| BN5 End | 36% | 1867 | 398 | 82 | 66 | 301 | 127 | 475 | 418 |
| Robot Comp | 38% | 1665 | 318 | 403 | 199 | 0 | 0 | 559 | 186 |
| Undernet | 34% | 1439 | 145 | 2 | 44 | 344 | 106 | 373 | 425 |
| Nest | 26% | 1432 | 155 | 17 | 111 | 380 | 94 | 356 | 319 |
| BN4 ACDC | 34% | 1402 | 791 | 12 | 0 | 0 | 0 | 592 | 7 |
| BN5 Oran | 36% | 1386 | 326 | 71 | 0 | 181 | 126 | 349 | 333 |
| BN5 Nebula | 49% | 996 | 119 | 105 | 165 | 107 | 83 | 181 | 236 |
| BN5 SciLab | 49% | 995 | 510 | 121 | 0 | 0 | 0 | 341 | 23 |
| Seaside | 54% | 951 | 393 | 63 | 1 | 137 | 0 | 181 | 176 |
| Central | 56% | 842 | 49 | 98 | 150 | 204 | 0 | 199 | 142 |
| BN4 Town | 35% | 762 | 142 | 9 | 0 | 5 | 16 | 255 | 335 |
| BN4 Undernet | 46% | 642 | 102 | 36 | 0 | 0 | 25 | 290 | 189 |
| Green | 32% | 636 | 27 | 31 | 177 | 186 | 23 | 111 | 81 |
| BN5 dark 1 | 28% | 507 | 32 | 5 | 0 | 0 | 0 | 56 | 414 |
| BN5 ACDC | 63% | 490 | 216 | 106 | 12 | 0 | 0 | 149 | 7 |
| BN4 Park | 44% | 472 | 59 | 32 | 39 | 0 | 51 | 131 | 160 |
| BN5 dark 3 | 30% | 449 | 18 | 19 | 0 | 0 | 0 | 73 | 339 |
| BN5 Undernet | 73% | 446 | 137 | 87 | 0 | 6 | 18 | 132 | 66 |
| BN4 countries | 36% | 431 | 40 | 15 | 108 | 0 | 40 | 145 | 83 |
| BN5 dark 2 | 32% | 409 | 34 | 0 | 0 | 0 | 0 | 85 | 290 |
| BN5 dark 4 | 32% | 405 | 39 | 0 | 0 | 0 | 0 | 40 | 326 |
| Graveyard | 37% | 400 | 67 | 0 | 6 | 120 | 78 | 61 | 68 |
| CopyBot Comp | 56% | 352 | 34 | 8 | 0 | 59 | 53 | 82 | 116 |
| Secret | 50% | 334 | 19 | 10 | 0 | 58 | 64 | 89 | 94 |
| BN5 dark 7 | 41% | 318 | 26 | 8 | 0 | 0 | 0 | 62 | 222 |
| BN5 dark 5 | 40% | 300 | 32 | 0 | 0 | 0 | 0 | 45 | 223 |
| BN5 dark 9 | 51% | 190 | 34 | 0 | 0 | 0 | 0 | 38 | 118 |
| BN5 dark 6 | 61% | 144 | 31 | 0 | 0 | 0 | 0 | 43 | 70 |
| BN5 dark 8 | 66% | 109 | 9 | 23 | 0 | 0 | 0 | 29 | 48 |

(The comps and homepages that draw all of their one map are left out.)

What it says for the work: [Roads on the way](../world/level-design/roads.md)
is the mechanism for the first family, and it runs in one area, by a hue
named for it. Across the board it has to find each map's second look of
walkway by itself. The second family wants a layer's pads drawn from all
of its maps' pads, by the seed.

## What follows

The first and the last kind share a root: the learner does not know which
piece of a map a pixel belongs to. Told apart (each floor its own piece,
with the art that hangs on it), a rim past the line can be kept with its
floor, and another kind of floor becomes something a layer can be given.
The first step is taken ([the tile test](tile-test.md), The art told
apart by its floor): each pixel of a floor's art now carries the panel it
belongs to, and floor of another kind has art of its own.
Whether a layer should have it is a question for
[the generator](../world/level-design/generator.md) and the owner. Park's
orange and yellow paths are plain floor in the map's data, and assumed so
in play ([Sources](../research/sources.md), BN4's Park Area): a second
look of walkway, which BN4 lays as long straight runs with rounded bends
and striped joints, mostly towards its exits, changing to pink end to end.
So a layer can carry them without a new rule of play, and without a new
layout: some of its walkways drawn as roads. Which ones is the design:

- **The way.** The walkways of the layer's way from arrival to exit as
  roads, the side paths pink: BN4's own habit, and a hint to the way that
  costs no marker.
- **By the seed.** Long straight runs as roads, wherever they lie: variety
  alone.
- **The lanes.** The arrow lanes' panels as roads
  ([Arrow lanes](../world/level-design/arrow-lanes.md)): a road that
  carries MegaMan is ours, not BN4's, as long as BN4's are plain.

The owner chose the way (13 November 2026), and it is built for Park Area:
[Roads on the way](../world/level-design/roads.md). In the tiles, a road
is a piece drawn apart with books of its own, as a platform is: the same
map learned a second time with the road's colours as its walkway and the
pink skipped. Its ends where it meets a walkway are not learned yet.
