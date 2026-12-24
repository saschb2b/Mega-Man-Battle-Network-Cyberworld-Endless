---
type: Tool
title: "Atlas: every layer drawn"
description: "`python3 build.py atlas [BIOMES] [SEEDS]` draws every area's layers in its own tiles without running the game: sheets, seam and defect pictures and a report in `.build/atlas`, failing where a layer is worse than `tests/atlas_baseline.txt`."
tags: [devtools]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-24T03:05:00Z }
---

# Atlas: every layer drawn

```bash
python3 build.py atlas [BIOMES] [SEEDS]
```

Builds each area's layers without running the game (`src/dev/atlas.c`): every
layout the area uses at depth 2, plus its guardian's layer at depth 3, drawn
with the area's own tiles and palettes, the second tile layer over the first
as the game shows them. All 19 areas take about 35 seconds.

Output in `.build/atlas`:

- `sheet_bXX.png`: one sheet per area, each layer small next to a 2x crop of
  its densest part.
- `src_bXX_GG_N.png`: the area's original maps (group, number), the second
  tile layer over the first as well, to hold the layers against; with
  `_zZ`, the view of its floor at height Z brought down to the ground, in
  which the tiles of a raised floor are learned.
- `bXX_lL_dD_sS.png`: each layer whole, at 1x, for zooming in.
- `seams_bXX_...png`: the same with the seams marked in red: tile edges
  along the floor's edges where two tiles meet as no original map shows
  them, or where one draws
  floor up to its own edge above or below an empty tile (the steps along a
  platform's lower edges). Framed magenta, the tiles drawn with other floors
  than they show (their pair's neighbourhood would have shown, over more
  than 3 of their pixels, another panel's top or side face, or another
  floor: a wedge of one floor in the other, an edge cut short), and yellow,
  those off by 3 pixels or fewer. A cyan dot in a tile's corner: set whole
  over the classes' picks (a pad's stamp, an emblem, a stair).
- `defects_bXX.png`: close-ups of the magenta spots of all the area's
  layers, most tiles first, each as drawn and as marked, named by layer and
  place.
- `cells_bXX_...txt`: the layer's floor as text, a row per grid y: `a`
  platform, `b` walkway, `s` walkway floor across a platform, `p` a pad,
  upper case (`*` on void) where a tile drawn off lies; `src_bXX_...txt`
  the original's panels the same way. `offs_bXX_...txt` lists the magenta
  tiles (pixel x, y before the crop, and why, below).
- `report.txt`: a line per layer with its panels, rooms, how many tile picks
  were near misses or fallbacks, how many seams are left, the floor cells
  changed to be drawable and the panels whose neighbourhood no original
  shows ([Level design](../world/level-design/overview.md)), the tiles picked in colours the area's own
  map never shows on its floors (other colours: pieces of another surface,
  0 but for Seaside's yellow panels, `TILES_MORE_COLOURS`), the scenery
  placed, whether a guardian layer has its arena, its stairs, how long
  the layer took to build as the game builds it and its parts' times
  (`parts learn fix pick coords`, milliseconds), and a hash of its
  coordinate data (`coordinates`), which the [layer lab](profiling.md)
  compares between two builds. `learn.txt`: the time each area's maps took
  to learn, where they were learned. Seams, other colours,
  `off near` and `off edge` count the map as drawn, not the tiles a pad's
  or a stair's stamp covers; `off near` and `off edge` are the magenta and
  yellow tiles, `at mouths` the services and navis
  beside a panel-wide stretch of the floor as drawn (the atlas fails on
  any: they stand in the way on), `signature` the room the layer is
  remembered by ([Identity](../world/level-design/identity.md); `none` where its layout
  found it no place), and `arrives` the side of the screen MegaMan arrives
  at and the way he faces there (Arrivals); `lineups` and `junctions` the walks from the arrival
  to the exit (the arena's antechamber) and to each Net Dealer, over the
  floor as drawn: the panels where MegaMan must stop on one exact panel to
  go on (a one-wide walkway entered from wider floor, a turn at a junction
  the floor runs on past; a corner's wall stops him there) and the
  walkways' junctions passed, and the panels walked (`src/dev/lineups.c`;
  [the generator](../world/level-design/generator.md), Navigation).

BIOMES `intoN` and `fromN` draw a Glitch layer's looks instead
(`src/dev/atlas_looks.c`): a layer of every other area as a flip into
area N shows it, or one of N's in every other area's look, side by side
with the layer as built, `look_intoNN_fromFF_dD_sS.png` and a line each in
`report.txt` (its stairs and how the look drew them, `drawn level` or
`drawn as they stand`, the scenery and side pieces each pick set, the
holes left: [the Glitch layer](../game/glitch-layer.md), Checking an
area's look and Heights in a flip).

The build prints the report and flags layers that were not built, guardian
layers without an arena and fallbacks above 1%. A layer whose map's backdrop, as the game would
set it (`xbackdrop_map`), loads its tiles over the layer's own is reported
`BACKDROP OVER TILES` and fails the atlas: no picture here shows a backdrop,
which BN6 draws and turns over the floor in the game ([BN4 Red Sun's tables](../rom/bn4.md), Net maps in 256 colours). Objects are marked: blue the
arrival, green the exit, red the guardian, yellow shops and program
traders, pink the heal pad, white Mystery Data.

`BIOMES` is `all` or a comma list of area numbers (`0,5,13`); `SEEDS` the
number of seeds per layout (default 1). `all` also draws the areas another
game lends a run, where its ROM sits beside BN6's ([Other games' ROMs](../multirom/overview.md)),
numbered after BN6's 19 in the order `src/core/rom.c` lists them (BN5's
from 19), each laid out by the rules of the BN6 area it dresses, its
guardian's layer too; `aN` draws another game's area N alone. `gNN` draws
every map of group 0xNN instead (`src_gNN_N.png`), for choosing the maps
an area learns from. `rSEED,DEPTH,AREA` draws one layer of a run as the
game builds it, to look at one a player saw: run SEED's (hex, as the run
log writes it) layer at DEPTH in area AREA's tiles (`r2269,1,8`: kai8's
RoboDog Comp of 15 November 2026). `pieces` draws nothing: over SEEDS
runs (`DIR:pieces:200`), each normal layer of the net's cycle built as the
game builds it, its area dressed by the run's seed and its kit that
area's, it counts the [set pieces](../world/level-design/set-pieces.md) the act's plan
gave each layer beside those that stand, by the layer's place in its act,
by BN6's areas and the dressed ones and by area, and in which act each
run met its first lock, in `DIR/pieces.txt` (`src/dev/pieces_census.c`). `games` does the same
for [the areas' games](../game/field-games.md): over SEEDS runs, each
layer that plays one, how many pieces it placed, how far apart, how much
of the way they hold, how many of its area's layers go without, and the first six layers of each drawn in letters,
in `DIR/games.txt` (`src/dev/games_census.c`). It builds each layer's map
too and fails where one left a piece off the floor, and counts Sky's
dark layers by the batteries and switches they have. A field of
EvilSpirits it plays twice, by the strikes it was made from and by the
biggest strike each time, and says how many each clears. Its spirits are
drawn by the way a strong one looks and `r` for a red one, the panels it
is struck from by number. Of ChargeMan's stops it counts, by area, the
exits he has, those where his board stands alone and those with no place
for it. With `--net-biome N` it builds that area's
alone, the first two layers of its act for each seed and the two above
each net's Nest.

The seams pictures frame the tiles whose top showed a hole, the
background through a walkable panel ([holes in the floor](../world/level-design/floor-holes.md)):
white where the safety net mended it, blue where it left it; the report's
`voids` and `holes left` count them. With `CYBERWORLD_VOIDS=0` the net is
off, and the layers are drawn with their holes as their tiles left them.

The atlas is also the tiles' regression check: each layer's near misses,
fallbacks, seams, inexact panels, tiles in other colours and tiles drawn off
are compared with `tests/atlas_baseline.txt`, and the build fails (exit 1)
listing every layer that got worse than it by more than a little (2 points
of near misses, 0.15 of fallbacks, a tenth more of the rest). After a change
that improves the tiles, `python3 build.py atlas --baseline` writes the new
numbers; commit them with the change. The baseline holds counts only,
nothing from the ROM.
