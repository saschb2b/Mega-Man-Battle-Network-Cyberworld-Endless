---
type: Tool
title: "Tile test: clean tiles in every area"
description: "`python3 build.py tiles [SEEDS]` runs the atlas over every area and layout, lists each area's breaks in its picture, tiles drawn off and seams per 100 panels with reasons, and fails where a layer got worse than the baseline."
tags: [devtools]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-20T20:36:07Z }
---

# Tile test: clean tiles in every area

Start a round of tile work with pictures, not this table: contact sheets
of each area's densest break windows and a whole layer of every area,
beside its original maps (`--atlas` writes `src_bNN_*.bmp`). The count
ranks areas but missed what an eye saw at once (Robot Control's rooms all
white slabs where its maps have teal pads, its count the best of all and
rising when fixed; BN4's squares bitten by walkway tiles), while three
count-driven guesses gained nothing. A rule is taken where it counts
better and looks right (`CYBERWORLD_RULES=N`), and a count that rises for
a change that looks right is said plainly. The owner judges floors by eye
against the original. A round writes gigabytes of pictures into the
worktree's `.build/`: clear it when the PR merges.

```bash
python3 build.py tiles [SEEDS] [--baseline]
```

The atlas of every area and layout (2 seeds each by default, about three
minutes), and in the areas that have stairs (twelve, [Heights](../world/level-design/heights.md))
as many layers that climb one, then a table per area: its layers and panels, the
breaks in its picture, the tiles drawn with other floors than they show and
the seams per 100 panels, the tiles whose top showed a hole (`holes`: the
background through a walkable panel, [holes in the floor](../world/level-design/floor-holes.md))
and those of them the safety net could not mend (`left`), and why the
tiles were drawn off (`src/map/tiles.h`, `TILE_WHY_*`):

- `unseen`: no pair of the area's maps at that place in a panel shows what
  the tile shows. A shape its maps never draw: learn from more maps
  (`net_area.more`) or lay what the original lacks; the layout stays
  (the owner's call, 2026-11-13: room shapes are never limited to what
  an area's art draws).
- `pixels`: pairs that show it cover the floor wrongly here (the pixel
  test: faces and legs of another height or length).
- `plain`: they do not look like the area's plain floor well inside it.
- `ranked`: one would have done and lost to a nearer neighbourhood or a
  seam.

The seams count what the classes pick; what a player sees best is the
pictures against the area's own maps (`src_bNN_*.png`). A sweep of them
found what the numbers missed: arenas paved with walkway tiles
(`TILES_ARENA_FLOOR`; `TILES_ARENA_DRAWN` where the arena's layout must
stay as the legalizer made it: the Undernet's), edges whose own rim tiles failed the plain test and
were stood in for by inner panels (`TILES_RIMMED`), decorated panels
whose pieces turned up elsewhere (`skip_styles` with `SKIP_ANY_PIXEL`,
`SKIP_PALE`), and two floors sharing a hue told apart by shape
(`TILES_WALK_NARROW`).

How much of each original map the layers draw at all is counted beside
these: [what the layers take from a map](map-use.md).

## Breaks: the picture itself

The off tiles and the seams say how far a tile's pair was seen from its
place. Neither says whether the picture holds together: BN4's Park Area
read 0.0 tiles off with blocks of walkway floor all over its platforms (12
November 2026, the owner's captures of seeds 3 and 6), each tile right for
its panels and wrong beside its neighbour. So the finished picture, what
is pasted over the picks with it, is held to the originals' edge by edge
(`src/map/breaks.c`, kept only by the atlas): across every tile edge lie 8
pixels on each side, a strip, and the area's maps show a set of them at
their own tile edges, as drawn and as their first layer alone draws them.
A strip of the layer's is held to the nearest of those with the same
pixels on one side; the pixels of its other side that differ by more than
a shade (3 steps of a 5-bit channel) are what breaks there.

- **break**: half the edge or more (4 of 8 pixels). A block of another
  floor or shade against this one, a rim cut off.
- **nick**: fewer. A panel's line or light cut short.

Both are listed per layer in the report and held by the baseline, but
for the edges of a side piece's foot set over a floor's art (the
Aquarium's tanks: its maps stand them on landings of another colour, so
the layer's floor under the foot shows strips no map does;
[side pieces](../world/level-design/side-pieces.md)), which are left out;
the breaks are yellow in the `seams_*.png` pictures, and `breaks_*.txt` lists
each tile's (x, y, bits: 1 right, 2 below, 4 and 8 a nick there). Strict
equality of strips read 368 per 100 panels in Central, every one a pixel
or two of its panels' lights, so the count takes the nearest strip and
tells the two sizes apart.

What they found, and what the pick does about it
([the generator](../world/level-design/generator.md), Tile picking): inside
a floor two whole tiles were never held to each other, so each took its
place's most common look; the pick now pays for a strip no map shows.
Over the atlas's 278 layers the breaks fell from 218 to 116 per 100
panels and no area rose: Central 124 to 56 (its fields' lights no longer
cut), Sky 228 to 107, the Graveyard 107 to 40, Robot Control 134 to 25,
the Aquarium 235 to 56 (its glass pads stand on their legs again, not on
the water's wall), BN5's ACDC Area 318 to 142, BN4's ACDC Area 637 to
249. What is left is mostly where two floors join as no map joins them
(a pasted pad's rim, a walkway's mouth) and the areas below.

Still far from clean, each a call of its own rather than the pick's:

- **BN4's Park Area** (304): its one platform never touches a walkway
  (a conveyor crosses it, and the wall rings count the larger half as a
  hole), and its upper edges carry a wall 8 pixels above the floor's
  edge, which the pixel test takes for something drawn off the floor. Its
  platforms are drawn apart, as BN4's ACDC squares are
  (`NET_APART_PLATFORMS`, the owner's call of 13 November 2026): a
  rectangular room comes out as the platform itself, whole, the walkways
  ending at its rim, where flush its rim was walkway floor in steps
  against its field (285 breaks then: two tiles laid over each other at
  every such end count more than the steps did, and read better). Not
  clean: a room three panels wide has a field one panel wide, which the
  platform never shows, and where the way runs two wide beside a room it
  is walkway floor, a block's edge against the room's field (seed 6's
  first room). Tried and dropped: its walls' inner rings as floor
  (`TILES_INNER_WALLS`: the conveyor's pieces came along), a tile let draw
  the wall's height over the floor's upper edges (the walkways' round
  studs came along, and no wall).
- **BN4's net countries** (195): its green floor is clean now, but a
  cream platform's frame gives way to plain cream in places: plain floor
  continues anything plain. Taking a tile's own neighbourhood first,
  whatever it meets, kept the frames and cost more than it won (116 to
  139 breaks per 100 panels over all areas, the seams 84 to 111).
- **BN4's Town Area** (488), **BN5's Oran Area** (529), **CopyBot Comp**
  (288), **Seaside** (279), **BN4's and BN5's Undernet** (303, 248),
  **Nebula Area** (248): not looked into here. Oran and Nebula had passes
  of their own since ([Oran Area's tiles](../world/level-design/oran-tiles.md),
  [Nebula Area's tiles](../world/level-design/nebula-tiles.md)).
- **CopyBot Comp** (278 on 15 November 2026, the worst left): its rooms'
  edges (1740 of 4053 breaks on 280 of 1459 panels, 6.2 a panel), where a
  walkway meets a room (854) and a room's corners (624). Its maps' only
  rooms are raised plateaus: a purple pool in a ring of cyan stone over a
  tall wall of purple ovals, reached by a dock and a ladder. A generated
  room stands level with its walkways, so its rim panels draw the
  plateau's ring on their inner half and the walkways' cream and legs on
  their outer, the ring's outer edge in steps all round. Tried and
  dropped: drawn as one floor (247, the pools in the walkways' red
  pattern, the stone ring gone), its pads apart (243, the pool a blob of
  purple in steps), every flag and lay of its entry (none nearer than
  273 with the ring kept). The [later pool pass](#gold-corners-steel-hubs-and-copybot-rims)
  takes the outer edge and wall together from a raised plateau.
- **BN4's Town Area** (249 on 15 November 2026): where a walkway meets a
  room (833 of 2734 breaks) and **a room's inside** (647 on 142 panels,
  4.6 a panel: the playtester's pale patches over a big platform, seed
  1016 at depth 3). Its maps' rooms are Town Area 3's squares of 3 x 3,
  whose middle panel is light blue in a ring of white panels, and one big
  square whose inside is all light blue but for a road across it. Every
  panel inside a generated room wider than 3 x 3 is laid whole as a small
  square's middle, which brings the ring's white into its corners: a
  checker of white wedges over the light blue. A room drawn by hand
  (`CYBERWORLD_FLOOR`, 7 x 7 of `P`) shows it alone. Tried and dropped:
  such panels left to the tile picker (arrows and rim pieces inside, 168
  breaks to 185 on the hand floor), every flag and lay of its entry.

## A floor drawn by hand, and the original as the bar

`CYBERWORLD_FLOOR=FILE build/host/cyberworld --headless --rom-dir ROMS
--data-dir DIR --atlas OUT:hN` draws the floor FILE describes (rows of
`.` void, `#` floor, `P` a pad's floor, `R` floor on the layer's way, one
run with two ends, a road where the area has one
([roads](../world/level-design/roads.md)); at most some 24 by 18 panels, the
tile map's size) in area N's tiles as it stands, no cell changed, as
`hand_bNN.bmp`, its breaks marked in `seams_hand_bNN.bmp`
(`src/dev/atlas.c`, `hand_floor`). It answers what an area's art can draw
at all: a sheet of rectangles of every size, a sheet of walkways with their
turns, ends and joins. And `CYBERWORLD_ATLAS_RUN=S` with `--atlas
OUT:aN` draws another game's area N's first layer of a run of seed S, the
one `build.py shot --scene emu --seed S --net-biome xN` walks: a player's
layer from their seed. The atlas also writes each original map's first tile
layer alone (`src1_*.bmp`) beside the map as the game draws it.

The originals themselves count no break: the strips are theirs. So the bar
for a generated layer is 0, and what a layer counts is what it draws that
no map of its area shows. Two things keep layers from it (13 November
2026, measured on hand-drawn floors of BN4's Park and Town Areas):

- **The learner's reading of a map.** BN4's Park Area's one platform
  lies whole on the first tile layer, but a conveyor crosses over its
  middle and the walls give it as two halves: each half ended, under the
  conveyor, in an edge that is none, so "a room's end" was learned as plain
  floor cut off, and the wall standing 8 pixels over its upper edges failed
  the pixel test. Read as one platform (`TILES_UNDER`, `TILES_INNER_WALLS`)
  and laid panel by panel ([whole panels](../world/level-design/generator.md)),
  a rectangle four panels wide or more comes out as BN4's platform, three
  of its four corners exact. Town Area 3's lower paths pass under its
  floors the same way, and its two maps measure side faces of 17 and 10
  pixels, so the walkway lattice of Town Area 1 lends its panels nothing.
- **The layouts.** Park's platform is four panels wide; a room three wide,
  a way two wide beside a room, an L of two rooms have no panel in BN4
  (the first has its tiles all the same: Panels lent tile by tile, below).
  Town's maps have walkways one wide and squares of three by three joined
  at the middles of their sides; a walkway's dead end, a square of another
  size and two squares side by side have none. Laying whole panels changes
  nothing there: over all 39 areas it left the breaks where they were
  (116.8 per 100 panels with it on everywhere), which is the measure of
  how much of the rest is layout.

Whole panels were first on for Park Area (breaks 304 to 263 per 100
panels) and BN5's Oran Area (529 to 438) alone; switched on everywhere
they left the total where it was, the Graveyard's slabs losing their upper
rims (40 to 59), BN4's ACDC Area gaining breaks (249 to 272).

The layouts stay as they are (the owner's call, 13 November 2026: no
area's rooms are held to the shapes its art draws). So what is left is the
tiles'.

## Panels lent tile by tile

A panel laid only where a map has its whole 3 x 3 leaves most of a map
unused, and three readings were wrong besides (13 November 2026, on
hand-drawn floors again, each cause traced to the map panel laid or left
out):

- **Park's rim under its conveyor was void.** `TILES_UNDER` took a panel
  passing under the conveyor for floor only in the platforms' hue; the
  platform's rim, a walkway's by its hue, was a hole there, so both long
  sides ended in mid-air and their panels lent nothing.
- **A panel was lent whole or not at all.** Park's left corner draws 4
  pixels past where a tile may, in one of its sixteen tiles; its lower-left
  end has a conveyor one panel off. Both were left out, and a room's left
  corner was a plain wedge. A tile shows only the panels it lies on or
  beside, so panels are now kept in part and laid piece by piece
  ([the generator](../world/level-design/generator.md), Tile picking):
  every rectangle, three wide, three by three or five wide, comes out as
  BN4's platform with its four corners.
- **What lies round a floor was laid by its own neighbourhood.** A void
  panel above an upper edge has the same 3 x 3 under a platform's wall as
  under a walkway's rim; Park's upper edges were scalloped with walkways'
  rims. It is laid now as a map lays it beside the floor laid there.
- **Park's small rooms were pads**, drawn in the look of its map's one
  pad, its Navi's round hub (`TILES_NO_PAD_LOOK` now).
- **The Graveyard's upper rims.** Its maps set the rim of some upper edges
  on the second tile layer. A tile that draws nothing on the first passed
  as a tile of nothing, and laid over a slab's upper edge it took the rim
  away. Such a tile is taken from both layers now.
- **Town Area 3's lower paths were its walkways.** They pass under its
  roads inside their walls' rings, three rings deep, which reads as floor.
  `TILES_OUTER_FLOOR` leaves them out. The 17 pixels its side faces
  measure are no error: they are its squares', which stand on a base, its
  walkways' in Town Area 1 measure 10; panels are lent whatever the faces.

Breaks per 100 panels, the atlas's 2 seeds: Park Area 263 to 172, BN5's
Oran Area 438 to 341, and with whole panels now on there, BN4's countries
195 to 115 (small rooms platforms too), BN4's Undernet 303 to 262, BN5's
Undernet 248 to 195. Town Area 488 to 468, its look about the same.

Where they stay off, each looked at with them on:

- **The Graveyard** (40, 52 with them): the upper rims are back, but its
  slabs gain breaks where a pad's room or a walkway joins them, shapes its
  maps do not have.
- **Sky** (107, 88 with them): fewer breaks and the wrong picture. Its
  glass catwalks come out as its fields' framed squares.
- **BN5's ACDC Area** (142, 165): its circuits' walkways lose their rims
  to panels from its wide circuit field.
- **BN4's ACDC Area** (249, 306): its squares come out complete, both
  marks and the base, but the walkways take an end stud or a connector at
  every other panel.

What BN4's Park map has no tiles for, drawn tile by tile as before: the
tip under a platform's bottom corner (its one bottom corner carries a
walkway's end, so a room shows two tiles of it there), the inner corner of
an L of two rooms, a room two panels wide (no field: two rims).

Park's walkways changed with them: a dead end is BN4's round end pad now,
and some straight runs repeat BN4's connector piece. A way's end at a room
took that pad or an arrow head too, since rooms are drawn apart and the
walkway's own view sees a dead end there; the room then covered half of it
(the owner, 13 November 2026: "its circle is not round and cut off"). Such
an end is no dead end, and no panel is laid there now (A border kept
whole).

## A border kept whole

With panels laid, the layers' borders showed teeth (the owner, 13 November
2026: "jigsaw edges around the areas, and inside open areas"): a wall or a
slab's band present in one tile and missing in the next, all along an
edge. The cause is one and general. A border's art runs past the line a
tile may draw up to: 3 pixels beside a floor's edge, 8 over an upper edge
where a wall is let stand. BN4's Park Area's wall, drawn on a slope, is 8
pixels over the edge at one end of a tile and 12 at the other; its Town
Area's squares stand on a blue slab 11 pixels wider than they are, all
round. Each tile was judged alone, so the tile holding the overhang was
turned down and its neighbour kept: a border cut at a tile's edge.

Two rules mend it, one in the learner and its twin where panels are laid
([the generator](../world/level-design/generator.md), Tile picking):

- **The learner follows the floor's own art.** From the pixels the
  floor's tiles must draw, to every pixel of the same colour beside one of
  its own, and its outline; a tile may draw that art wherever it lies. So
  the tiles that hold a border's overhang are learned with the border, each
  marked at its place in its map.
- **A laid tile takes the next one along.** Where a laid tile draws up to
  its edge and nothing is laid beyond, the marked tile its map sets there
  is laid too, and so on from it.

Measured on a square drawn alone in Town's tiles: 34 breaks, 9 with both
rules (its slab whole all round, the steps left are under its lower sides,
where BN4 always joins a road or a hub). Park's upper edges carry BN4's
wall as one band.

Town Area needed its reading put right first. Hue could not tell Town
Area 3's roads and lower paths from Town Area 1's walkways (both pale
blue in a panel's middle), and a layer's walkways took the paths' pieces
at every end and turn. So Town Area 3 lends its squares alone
(`TILES_PADS_ALONE`) and Town Area 1 the walkways (`TILES_MORE_COLOURS`:
their colours are none of the squares'); and a tile of Town Area 3 draws
its squares' own art and nothing else, which keeps out the hub BN4 sets
against a square's corner and the road joined to its side, though they
lie where the square's faces may. Its squares' colours are taken from
what their tops show well inside and what their sides show in most of
their tiles, counted by tiles: a side's outline is a pixel or two in every
tile, a hub many pixels in a few. Tried first and dropped: telling other
levels' art by how often a colour shows far from the floor against on it
(the squares' own colours are the lower platform's too, and Town Area 1's
walkways are the upper network's in Town Area 3), and by a tile being
nearly one colour.

A walkway's end at a room drawn apart is no dead end. Its own view takes
the room for void, so with panels laid it took its map's dead-end piece,
Park's round pad or arrow head, half under the room. Where an area has no
joint piece to stand at such an end (the Undernets' bridges end in theirs),
the walkway's panel beside the room is marked (`TILE_JOINS`) and no panel
is laid on it or round it: the end is picked tile by tile, plain, at the
room's rim. Tried first and dropped: the walkway drawn as running on under
the room (it came out over the room's rim, and Oran's circuits lost their
ends at its hubs).

Two more of the owner's points on one Park room (13 November 2026), each
mended by a rule of its own:

- **Teeth on a small room's upper-right edge** ("weird rounded zigzags").
  The map's own panels over that edge have a walkway right behind them,
  whose face reaches the wall's upper tiles, so those are not lent; the
  mirror image's are clean, but a panel off the floor was laid only beside a
  rim from its own map, and a small room's rim there is the map's. A map
  and its mirror image set the very same tile where the art is the same on
  both sides, a platform's rim: so a panel also counts as lying beside what
  is laid where its map's neighbour and the laid one hold the same tiles
  in every slot along the edge the two share (`same_edge`), whatever map
  each is from. Park's breaks fell from 158 to 142 by it, Oran's from 340
  to 331; Town's rose by 10, the countries' by 9.
- **The overhang under a platform's bottom corner** ("tile bleed
  overhang"): two tiles of the walkway BN4 joins to its one bottom corner.
  The tip's clean halves exist, the left in the map and the right in its
  mirror image, each within the 3-pixel margin of the walkway's panel on
  its own side and so not lent. A panel laid in pieces and still short of
  tiles now takes more of the pieces it has (`lay_more`): their tiles that
  lie beside a panel that differs, not on it, where the map has something
  there and the floor has not; and a tile beside its own mirror image
  counts as meeting it, no map setting the two together. Only in a piece
  drawn apart, whose every neighbour in its map is away by design: with
  floors that join, a panel's own art turns with its neighbour, and Town's
  walkways took the lattice's junctions (Town 363 to 385). Taking tiles
  that near anywhere (a margin of 1 pixel) lost a corner's mark elsewhere.

- **A walkway's end at a room's upper side** stopped in steps beside the
  room's wall, a dash of its outline on the room's rim: its end is picked
  tile by tile, and tiles end at tiles' edges. There the walkway now runs
  on one panel under the room (`pieces_floor`): its own view takes the
  room's panel just below its end for more walkway, so the end is drawn
  straight, and of its tiles in the room's panel only those that reach
  back over the room's edge are set, behind the room's; a floor's top just
  behind another's upper edge counts as behind the wall that may stand
  there (`tiles_in_front`, `TileGrid.wall`). From below a walkway ends
  under the room's side face as before. Tried first: every tile of the
  walkway's in the room's panel set behind the room's (its hidden end came
  out on top of the room: Park 127 to 182).

- **A border cut off at a room's corners** ("the blue border around: they
  are sometimes cut off or still jagged", the owner, 13 November 2026). On
  a Park room drawn alone: a wall missing its last tile at the upper
  corners, a step under the bottom corner's right half, a notch under the
  right corner. The first two had one cause: a panel off the floor is laid
  only beside one laid before it, and in one pass the first by a corner
  had none yet and stayed empty, while one laid early never took what a
  later neighbour could have handed it. So **what lies off the floor is
  laid in rounds**, while any round lays a tile, and a panel in pieces
  takes the tiles it still misses on a later round (the bottom corner's
  right half, from the mirror image's face once that lies beside it). Park
  111 to 94, a room alone 13 breaks to 6. And **what is drawn off the floor
  hangs on it**: a tile laid there that no row of laid tiles joins to the
  floor's panels is taken up again (`lift_loose`), since a map's panel
  beside a floor also holds what another floor near it draws there. Town
  363 to 356.

  The notch under the right corner was the learner's (below, The art
  told apart by its floor). Tried against the first two and dropped: a panel counted as
  lying beside a neighbour in pieces by the piece that touches it (Park's
  tip came out, Oran 331 to 345 and BN5's Undernet 190 to 208); one tile
  the same along a corner contact (nothing changed).

Breaks per 100 panels against the state before, whole panels now on in
Town too, and before the art was told apart by its floor (below): Town
Area 468 to 356, Park Area 172 to 94, BN5's Oran Area 341 to 332, BN4's
countries 115 to 105, BN5's Undernet 195 to 190, BN4's Undernet 262 to
261; the other 33 areas identical. Laying any tile of the
border's art that meets its neighbours, where the map's own is missing,
set pieces where none belonged (Town 353 to 396) and is not done.

### The art told apart by its floor

The notch under a Park platform's right corner was three tiles the learner
turned down. BN4's platform ends 13 pixels past its floor's right corner,
where a tile may draw 3, in bands a pixel thick (a highlight, two shades,
an outline) that no colour of their own joins across a step: the floor's
own art stopped short of them. Taking what is drawn straight under the art
as its own, and three lines of outline, gave the corner as BN4 draws it;
but BN5's Oran Area then laid spikes off every room, a walkway's grey rim
taken for the room's (its count barely moved, 332 to 337: the picture
showed it, the breaks did not). The learner could not say whose art a
pixel is. Now it can (`src/map/tiles_art.c`):

- **Each pixel of the art carries its floor panel**, the one whose tiles
  must draw the pixel it was followed from, and a tile may draw only the
  art of the floors in and round its own panel.
- **The art is followed nearest first**, not by sweeps over the map: a
  pixel between two floors goes to the nearer one.
- **Floor of another kind has art of its own.** Its pixels begin it and it
  takes whatever is drawn beside it; a pixel the map's tiles must draw
  with none of the floor's above it is its too.
- **What hangs under the art is its own only on a map of one floor
  height.** Oran's rooms stand raised over its walkways, and a view of one
  height takes the other's floors for nothing at all: there the rule stays
  off, and on the one of BN5's Undernet's two maps that has a second
  height.

Breaks per 100 panels by it: Park 94 to 90 (a room alone 6 to 1), Town 356
to 329, BN4's countries 105 to 91, its Undernet 261 to 209, BN5's Undernet
190 to 187, Oran 332 to 333, and no spike in any of the six areas'
pictures.

Tried and dropped: a tile lent only where none of the panels whose art it
draws differs (a floor's face is one piece across its panels, and Park's
corners lost their pieces: 90 to 107); a tile that draws a far floor's art
never lent (a wall over an upper edge is followed along the edge from its
corners, so half a wall counted as far).

Not mended:

- **The other height's floors.** A view of one height should know the
  others' floors as floor of another kind; then the rule above could hold
  on Oran's maps and BN5's Undernet's too.

- **A seam at the very tip** under a Park platform's bottom corner, where
  the two halves meet, and a pixel of the walkway's pink.
- **Town:** where a square joins a walkway or another square, and rooms
  that are no square of three by three, which take a square's panels in
  pieces.

## Where the breaks lie

The count says how many breaks a layer has; `src/dev/break_places.c` says
where on its floor they lie, by the layer's cells as they stand after the
legalizer: a room's inside, edge, corner and notch, the panel where a
walkway and a room meet, a walkway's run, bend, fork and end, a pad. The
atlas writes a line a layer into `places.txt`. Over all 39 areas, two
seeds a layout (13 November 2026, 48851 breaks on 51684 panels):

| Place | Breaks | Share | Panels | Share | Breaks a panel |
| --- | --- | --- | --- | --- | --- |
| Where a walkway meets a room | 11370 | 23% | 5621 | 11% | 2.0 |
| A room's edge | 9257 | 19% | 12702 | 25% | 0.7 |
| A pad | 7717 | 16% | 7786 | 15% | 1.0 |
| A walkway's straight run | 6190 | 13% | 4415 | 9% | 1.4 |
| A room's corner | 5417 | 11% | 5367 | 10% | 1.0 |
| A room's inside | 2271 | 5% | 11276 | 22% | 0.2 |
| A room's notch | 2265 | 5% | 2693 | 5% | 0.8 |
| A walkway's end | 1882 | 4% | 600 | 1% | 3.1 |
| A walkway's fork | 1259 | 3% | 616 | 1% | 2.0 |
| A walkway's bend | 1223 | 3% | 608 | 1% | 2.0 |

The join of a walkway and a room is the first place in nearly every
area: a ninth of the panels, a quarter of the breaks. Seaside's are its
pads (2024 of its 3514 breaks, 8.6 a panel), CopyBot Comp's its rooms'
edges (1929 of 3866).

## Each area's laying

Whole panels and the rules that mended the roads
([Roads on the way](../world/level-design/roads.md), Thin books) are
general, but not every area draws better with them. So each area was
measured three ways over the atlas (two seeds a layout, 13 November 2026;
the dev atlas with `CYBERWORLD_WHOLE=1` and `CYBERWORLD_RULES=15`): as it
is, with its maps' panels laid whole, and with the rules beside them (an
end's panels lend no other panel art; a straight run is laid from its
shape's one plain panel; beside a panel laid whole, its map's own tiles; a
panel taken up is laid again). An area takes a way of laying
(`NetAreaDef.lay`, `LAY_*` in `src/map/tiles.h`) where its breaks fall by a
twentieth or more and its layers, looked at, show nothing new that is
wrong.

| Area | As it is | Whole | Whole, rules | Taken |
| --- | --- | --- | --- | --- |
| Sky | 102 | 88 | 128 | **whole** |
| Green | 73 | 67 | 67 | **whole, rules** |
| Nest | 18 | 21 | 14 | not taken: tabs on its upper edges |
| CopyBot Comp | 288 | 274 | 264 | **whole, rules** |
| BN5 ACDC | 140 | 131 | 115 | **whole, rules** |
| BN5 End | 173 | 167 | 152 | not taken: stray pieces of its ramps |
| BN5 Nebula | 241 | 218 | 191 | **whole, rules** (15 November 2026: 211 with its plates as plain platform floor and lay 31 \| 64, [Nebula Area's tiles](../world/level-design/nebula-tiles.md)) |
| BN5 Undernet | 187 | (whole today) | 164 | **rules** |
| BN5 dark 2 | 68 | 60 | 62 | not taken: a Liberation Mission's board, not measured as one |
| BN5 dark 3 | 89 | 56 | 72 | not taken: a Liberation Mission's board, not measured as one |
| BN5 dark 4 | 106 | 66 | 66 | not taken: a Liberation Mission's board, not measured as one |
| BN5 dark 6 | 63 | 62 | 56 | not taken: a Liberation Mission's board, not measured as one |
| BN5 dark 7 | 76 | 62 | 61 | not taken: a Liberation Mission's board, not measured as one |
| BN5 dark 8 | 72 | 63 | 77 | not taken: a Liberation Mission's board, not measured as one |
| BN4 ACDC | 259 | 234 | 274 | not taken: its rooms in pieces |
| BN4 countries | 91 | (whole today) | 84 | **rules** |
| BN5 Oran | 332 | (whole today) | 303 | **rules but 4, one floor** (15 November 2026: 271 with its hubs no longer drawn apart, 241 with hub cells worn to circuits drawn as circuits, [Oran Area's tiles](../world/level-design/oran-tiles.md)) |

(Breaks per 100 panels. The areas left out moved by less than a twentieth,
or rose: the Aquarium 56 to 156 whole, the Judge Tree 42 to 68, Robot
Control 25 to 40, Seaside 270 to 324. The homepages and comps count two to
four breaks in a hundred panels either way.) Over all areas 98.5 to 94.9.

Two more ways were measured the same way after it:

- **A pad's panels alone laid whole** (`LAY_PADS_WHOLE`; `CYBERWORLD_RULES=64`):
  the pads' panels from their maps' pads, each in its place, and the rest
  of the floor as before. BN5's SciLab falls from 193 to 166 and BN4's
  ACDC Area from 259 to 213, its squares on their green slabs; those two
  take it. Most other areas rise with it (the Aquarium 56 to 131, the
  Nest 18 to 28). Seaside fell with it too (270 to 242), which led to the
  fault under its pads, below; mended, Seaside draws better without it
  (136 against 144).
- **Every walkway drawn apart from the rooms**, a run a piece of its own
  laid on under the room it meets, as a road is
  (`CYBERWORLD_RULES=32` while it was built). Over all areas 94.9 to
  115.2: where an area's maps join a walkway and a room in one floor, a
  room's edge drawn whole across the walkway's mouth is a break at every
  join. It fell in BN4's countries (84 to 73) and BN5's Undernet (164 to
  131), which lost its joints of lava at its walkways' ends with it. Not
  taken, and its code not kept.

**Nothing over a pad's stamp.** Seaside's pads counted 8.6 breaks a
panel, 2024 of its 3514, though each is its map's pad cut whole
(`props_learn_pad`, `nm_paste_pads`). The stamp was set on the first tile
layer alone, and what the classes had picked for the second stayed over
it: pieces of Seaside's other pads' frames and of the boardwalk beside,
across a pad that was otherwise the map's own. The stamp now clears the
second layer where it sets the first (`src/map/netmap_paste.c`,
`paste_pad`): Seaside 270 to 136 breaks per 100 panels, its pads BN6's as
they are drawn; two of Sky's layers lose a stray mark on a pad. It clears
rather than copies the map's second layer: of the three areas whose pads
are stamped, Central's maps alone have anything there, a warp's panel, and
a pad that holds Mystery Data must not show one (measured: 28 of its
stamp's 196 tiles, none of Seaside's or Sky's). Central draws as before.

**A pad of another size is a platform.** Where an area's pads are cut whole
from its maps they are 3 x 3, and the stamp is set on a 3 x 3 pad alone. A
teleport's island is a pad of 4 x 4: picked tile by tile in the pads' look
it was a jumble of their frames, the worst spot of Central's layers (128
breaks in one window). Such a pad is drawn as a platform now (`nm_mark_pads`,
`netmap_pads.c`): Central 56 to 47 breaks per 100 panels, the island a small
field with its teleport's panel.

**Robot Control's pads.** Its layers' rooms were white slabs of every
size: none of its maps looks so, their rooms of 3 x 3 are teal pads with
orange marks, and only Comp 2 has the white platforms beside them. Its
pads are cut whole from its maps now as Central's are (`pad_hues`), and
its platforms of 3 x 3 are pads too (`pad_rooms` 9; where pads are cut
whole a pad of any other size is a platform). Three things the stamp
needed for it:

- **As deep as the map's faces** (`pad_deep`): a stamp took the faces 12
  pixels under a pad's lower edges, and Robot Control's stand 17: the
  rest was picked as a platform's, a dark band under each pad. The depth
  is the map's own measure now, 12 at least (Central, Seaside and Sky
  measure 10: their stamps are as before).
- **In one piece with the pad** (`joined_px`): Robot Control's figures
  stand beside its pads, and a tile of one came along with the stamp.
  Off the pad's top a tile is taken only where its pixels join the
  pad's.
- **A walkway's lips stay**: its walkways end in a round lip on the pad's
  own panel, and the pad the stamp is cut from has two. Taking each tile
  as most of the map's pads draw it removed one lip and half the other,
  and changed Central's, Seaside's and Sky's stamps; not taken.

Its breaks rise from 25 to 60 per 100 panels, counted along the pads'
faces and at their joins, and its layers draw 1340 of its maps' tile
pictures where they drew 1025.

**A pad against a platform.** The generator's legalizer can widen a pad's
spur until a platform meets the pad along a whole side (Robot Control,
seed 2's first layer: a white slab three panels wide). No map sets a pad
so, and the stamp, kept off any tile that touched other floor, left that
join to the classes: the pad's other look (white bumps) over its corner,
and a tile it did stamp there cut the slab's side face off beside its
corner knob, the void's grid in the gap. In the originals a pad stands at
its walkways' height, its faces only over the void, so the two now share
such a tile on its two layers (`paste_pad`, `pick_beside_pads`): a
platform behind the pad stays as the classes picked it, under the stamp;
a platform in front of it is picked again with the pad taken for void,
its own rim along the pad's edge, and goes over the stamp, hiding the
pad's faces (stamped in front of it, the pad stood raised above it, the
owner saw). A tile under a platform's side face counts as beside it,
looked up the screen past the pad's own panels: Robot Control's slab
face runs 4 pixels past its panel's corner. Walkways' mouths are as
before. Sky's fields met its pads so on four of the atlas's eight
layers, drawn in ragged scraps of both: 88 to 81 breaks per 100 panels,
its nicks up (the pad's rim against a field's, a strip no map shows).
Robot Control's two such layers count 6 and 10 breaks more for the same
reason, and draw the pads whole.

**BN5's ACDC Area's arena** was laid in its walkways' floor, as an arena is
where an area's floors are told by hue, to read apart from its rooms. Its
walkways are a green maze drawn two panels wide, and over a field of five
by five the maze came out tiled over itself, the worst spot of its layers.
Its arena takes its rooms' floor now (`TILES_ARENA_FLOOR`, as Mr. Weather
Comp's and Robot Control's): 115 to 95 breaks per 100 panels. Every other
area's arena was looked at with it and draws cleanly.

**Rooms and the walkways beside them.** Two faults showed in the worst
spots of BN4's areas, plain walkway tiles biting squares out of a square's
rim:

- **Only floor with a middle is a room** (`has_middle`, `netmap.c`). Where
  an area's floors are told by shape, a platform's rim is walkway floor and
  only its middle platform floor, and every platform was a piece drawn
  apart. Floor two wide has no middle: BN4's countries' ring road was
  labelled one piece with the square it passes and picked as one floor with
  it, and where no map sets the two so, the square's rim took the road's
  plain tiles. Such floor is the walkways' now. CopyBot 264 to 262, BN5's
  Undernet 163 to 160, BN4's ACDC 213 to 205, Park 96 to 90, the countries
  84 to 82; BN5's SciLab 165 to 170.
- **Rooms in front of the walkways beside them** (`LAY_ROOMS_OVER`, 128;
  `under_rim`, `tilemap.c`). Pieces are laid over each other by which floor
  lies nearer, so a walkway joined to a room's lower edge covered the
  room's side faces, its plain tile whole in each cell: a stair of squares
  along the edge. BN4's squares stand 17 pixels tall and its walkways 10:
  the square's rim and faces show over the walkway in its maps, and laid
  in front they do here. Taken by BN4's ACDC (205 to 199), Park (90 to 81)
  and the countries (82 to 74) and by BN5's Undernet (160 to 152); not by
  CopyBot (262 to 280: its rooms stand level with its walkways, and their
  hanging faces lay over a walkway's first panel) nor BN5's SciLab (170 to
  189). The room in front only on and beside its own panel, not under its
  faces, counted worse than either everywhere but BN5's Undernet.
- **Town Area's squares** are pieces apart too, in front of its walkways
  (`NET_APART_PLATFORMS` with `LAY_ROOMS_OVER`): it drew every floor as one
  piece, and its squares' rims broke wherever a walkway met them. 350 to
  264, each square whole. What is left there is floor two wide or
  notched, which no map of Town's draws.

- **A room's rim is no walkway** (`LAY_RIM_OWN`, 32; `lay_pieces`,
  `panels_lay.c`). Where panels are laid, a floor's panel that no map has
  whole takes its tiles piece by piece from panels alike in all the tile
  shows, and the outer tiles of a room's rim show nothing of the room: they
  came from walkways' panels. CopyBot Comp's pools stood in its walkways'
  red pattern, where its maps frame them in stone, which only its raised
  plateaus' book holds and the picker then never reached. With the rule a
  panel with platform floor beside it takes no piece of a panel with none.
  CopyBot's pools are framed in their stone (its count 262 to 274, the
  worst of all areas still); BN5's Undernet 152 to 142, Park 81 to 78, the
  countries 74 to 73, BN4's Undernet 198 to 196. Not BN5's Nebula Area,
  whose plates do lie in its walkways' cobbles (191 to 194, a plate's
  flat floor running out over them).

Over all areas 89.6 to 86.5.

The count alone misled twice more here: BN5's End Area fell by an eighth
and laid pieces of its ramps beside its walkways, the Cybeast's Nest by a
fifth and set its lower edges' tabs on its upper ones. Sky drew worse with
the rules than without (88 against 128): a rule is taken per area as
measured, none on trust.

**A notched pad, and an emblem under the floor's second layer** (issues
#1021 and #930). A room in its pads' look is laid out as a rectangle and
the legalizer may take a cell off its side; drawn so, the Aquarium's
arena had its glass cut in steps into the water (a player's layer 28).
Such a pad is drawn on the whole rectangle left in it now
([the generator](../world/level-design/generator.md), `netmap_pads.c`):
the Aquarium's two arena layers 197 to 168 and 105 to 88 breaks, Robot
Control's four notched ones 154 to 137, 140 to 129, 140 to 129 and 127
to 119, BN4's ACDC's squares 211 to 198 and 193 to 189; not BN5's
SciLab's, Oran's and End Area's hubs and pads, nor BN4's Town's squares,
whose shapes are their own (up to half again as many breaks there). An
emblem took the first layer alone, and one of BN5's
Undernet's maps draws its plates on the second: half the cross stood
under a plate's art (a player's layer 15; depth 2, seed 11063 here). It
takes its map's second layer with it now
([props](../world/level-design/props.md)): the cross whole there, and
BN5's Undernet's layers up to 8 breaks fewer each.

Not mended: **a plate's hub over a rim** in BN5's Undernet (a player's
layer 14; depth 3, seed 104753 here). The cross of a plate's middle
stands over another plate's top corner. It is laid from a void panel of
the Undernet's second map, which draws its plates on the second layer
and stands some of them raised: in the view of ground height the raised
plate's art lies over a void panel, and is learned as that panel's
(`keep_loose`, `panels.c`; the panel traced, the raised plate assumed). Two rules were tried and dropped: such a
tile held to the floor when laid (`lift_strays`), and refused at
learning where the second layer alone draws past the floor's edge. The
hub lies within the 8 pixels over an edge a wall may take, so neither
reached it, and the second cost BN5's SciLab, End and Oran Areas and
BN4's Town, whose maps set rims and floor so, a fifth to nine tenths
more breaks. The way on is the other height's
floors known as floor of another kind (A border kept whole, Not mended),
which would hold this panel's art apart too.

## Checking the last joins (#1128)

Two tiles can have the same back entry and different fronts. Once the
map is laid, `refine` in `src/map/tilemap.c` checks the four visible
strips, including those against empty space. It leaves whole panels in
place. A replacement must agree on the centre and every panel that can
show through the tile, fit the pad and layer, and join on at least one
more side. Every changed strip must occur on a source map. Changing the
outline also requires covering every required pixel and drawing none
where the floor must be clear. A neighbour assembled from two separate
picks has no known strip, so its shared edge stays as it was.

On Mr. Weather Comp, a map's sunken slots also lent their depth to
parts of an open rim. Use the area's own face and hang for all its books
(`TILES_GAPS_APART`). Tried across the board, that change alone added
316 breaks in the one-seed run of area 11. Other areas keep their own
mix of depths.

With [the stair pass](../world/level-design/heights.md) too, the same
298 layers (`tiles 2`, BN6, BN5 and BN4, compared with 334a055f8)
kept all their coordinate hashes and left no floor holes. Breaks went
from 53,338 to 52,514, nicks from 24,636 to 23,029 and seams from 40,229
to 40,058. The 134 changed rows were measured again. Undernet and
Weather stair edges can count more nicks where large breaks went away.
Weather seed 25608 went from 169 breaks and 78 nicks to 141 and 97,
losing a cloud fragment and the notch under the last step. Sky seed
31955 gained one break and lost two nicks. BN5 Undernet seed 161279
already read 68 off near on the comparison build (40 in the older
baseline) and stayed at 68, with 20 fewer breaks and 20 fewer nicks.

## Comparing the 61 areas, 20 December 2026

Use the US Gregar, Double Team DS and Red Sun cartridges together.
Compare the two-seed atlas with d1e4e107a, starting at x41 and working
back to x0, then 18 down to 0. Check the original sheet beside the
whole layer and its busiest joins. For the live view try layer 1 of
seed 1 on x20, x22 and x14, and seed 2 on x26.

- On [ElecTower and Dracky](../world/level-design/comp-floors.md)
  look along the underside of a platform above another corner. The
  posts should reach the bottom of the face. The four ElecTower layers
  lost 78 triangular gaps along the steel. The two Meteor looks lost
  26 orange switch fragments.
- On the eight homepages opposite tips share a tile. Check both planes
  together. Aqua keeps its pool highlight, Pink its bears' faces and
  Amber a single head on each duck. All nine Gold welcome signs match
  the band in the original. Breaks fell from 8,030 to 7,436 on the
  64 layers with all coordinate hashes unchanged.
- Check [Town's stair feet](../world/level-design/heights.md) in both
  directions and the straight green connector on 93/1, seed 15255.
  Only the right half of the source joint at (512, 616) carries the
  zigzag. The left includes a spur from a different branch.
- On the nine [Liberation boards](../rom/bn5-ds.md#direct-matches)
  breaks fell from 20,100 to 10,201. All 72 layers match their previous
  baseline exactly. Board 8 gained breaks on four layers relative to
  the incomplete DS view.
- Count four-way components of floor in each `cells_b*.txt`, ignoring
  dots and asterisks. Before locking the cells beside raised paths,
  eleven layers had twelve isolated pieces smaller than nine panels,
  27 panels altogether. None remained. See x38 at depth 5, seeds
  1084468 and 466786, and Secret at depth 3, seed 209464. This size
  helps locate the examples. The generator has no such minimum.

Over 470 layers and 92,595 panels, breaks fell from 83,819 to 72,404,
nicks from 38,371 to 37,220 and seams from 61,142 to 58,896. Six
layers gained breaks and 33 gained nicks. Keeping posts visible raised
the nick count on all ten ElecTower and Dracky layers. The repair pass
mended 73 tiles, down from 76, with no holes left in either run.

Of the 300 layers with saved counts, five exceeded the old allowance
for inexact panels near raised floor. On Countries hub seed 12766 a
small green projection gave way to a stepped gold rim. Seams rose
from 29 to 33 and nicks from 45 to 54. After checking those pictures
the baseline gained the 170 missing rows for areas 39–60 and new
counts for the 14 changed older rows. Seven older samples outside the
two-seed run are still on file. The atlas reports missing comparisons
and fails on an unbuilt layer or a hole left with repair enabled.

## Gold corners, steel hubs and CopyBot rims

Compare the two-seed atlas with the previous sweep above. These three
areas account for 28 layers. All 28 passed their old allowances before
the baseline changed. Their breaks fell from 9,117 to 5,866, nicks
from 4,195 to 3,797 and repairs from 19 to 13. No holes remained.

- At depth 3 on [Gold Panel](../world/level-design/comp-floors.md)
  (x34, seed 104782), follow the two gold edges above an inside corner.
  The green speck came from a join with a circuit. With ten seeds, all
  155 such joins now match the other gold corners.
- On Undernet 4 (x39, web seed 15517), look for a steel hub at each
  single red track end. The rounded pieces at (288, 736) and (128, 336)
  on 94/3 cut into nearby tracks. Even the narrower trial raised repairs
  from 16 to 56. The two approaches at (800, 448) and (800, 576) on the
  first plane share a closed side. One approach also completes the elbow
  at three-way junctions. Check both shapes on the first layer of run
  seed 1 at (220, -92). Repairs fell to 10 on the same ten maps.
- On CopyBot Comp (15, web seed 17803), follow the pale rim along both
  arms of the bent pool. Check the [wall and crystals](../world/level-design/side-pieces.md#copybot-pool-rims)
  between the close rooms on route seed 9884 and the claw between the
  small rooms at depth 3 on web seed 523660.

With ten seeds per layout, all 140 layers had fewer breaks. The cells
and coordinate hashes matched, including the claws' layer priorities.
Breaks fell from 44,398 to 28,455 and nicks from 20,709 to 18,489.
Fourteen Undernet layers gained up to 13 nicks each and one CopyBot
layer gained one. On Undernet catwalks seed 70950 the steel hubs
replace cut-off tracks, with 84 fewer breaks and 13 more nicks.
Repairs fell from 112 to 96 with no new repair sites or holes left.

## Red Sun's Net plates and rings

Compare the maps in Red Sun (USA) with the layers made by
`--atlas DIR:a29:2` and the same for 36 through 40. Check the main
source's two planes separately. A wire beside a plate, a stair across
a joint and a road behind a disc can all look like part of the floor.
The secondary maps still supply shapes to the fit. The drawing in
`src/map/bn4_net.c` reads whole pieces from the main map on the
player's cartridge, after that fit and before stairs, objects and
working arrows.

- Black Earth (94/7, x29) has green slabs and a second, teal rim on
  the upper islands. Keep the two rims separate. The small free-standing
  squares take the teal one, leaving the warp in the source map.
- On 93/0 and 93/3 (x36, x38) the gold and white plates repeat their
  middle along each edge. Leave the diamonds on the rim. Use the raised
  roads' lime and mint strips, both on the first tile plane.
- On 93/1 and 91/3 (x37, x40) the green and blue rings sit on the
  pale road. Centre a whole disc between panels on an even width.
  At a turn curve the inside, keeping the walkable outside corner.
- On 94/3 (x39) look for red on the ground, gold above the stairs.
  The eye belongs to the front plane of a wide red platform. Look at
  seed 4 at (35, 91) on the first layer. At a steel edge the teeth
  hang over the path, which must stay behind them even where just a
  corner of an eight-pixel tile reaches it.

For the motion use [a live capture](headless-shot.md) with
`--scene emu --net-biome x29 --seed 2` and each other look in turn.
Read the type 4 frames with `tools/map_anims.py` from Red Sun's
`BN4_MAP_ANIMS`, applying the tile flips. Compare their bytes with
the same VRAM range in `dump` every two frames through a full cycle.
The six steps of Black Earth take 96 frames, the two of Undernet
eight. The sixteen steps of 93/0 take 252 frames and those of the
other two countries and Town 260. Check the long holds as well as
the short changes. A still or two can miss both.

## Where a straight walkway reaches a framed square

For the last joins, `tl_visible` follows each pixel column up to the
first occupied panel. Empty space before that panel matters. A panel
hidden behind its top or face cannot change the tile and need not rule
out a matching pair from another original.

In BN4 Town a short crossing could show a slice of a round end at the
rim of the square. In ACDC the white walkway could end in two curves.
Where a straight walkway reaches either upper edge of a framed square
(`TILES_SQUARE_PADS`, `LAY_ROOMS_OVER`), `pad_approach` lets the picker
see one more panel under the rim. Only the walkway sees it. In Town
use it between rooms one or two panels apart. In ACDC, whose pads are
laid whole, require two straight walkway panels. Keep bends and forks.
BN5 Undernet's lava joints stayed in place once the rule was confined
to framed squares.

Clip the walkway's tiles inside the room to those reaching back onto
the real walkway. That includes the tiles below the extra panel. Without
the clip the room floor could be lifted onto the front plane and cover
part of the warp. Check in play, where the warp is drawn, with seed 2
in ACDC (`--net-biome x15`) at (-280, 192). Town seed 8 (`x16`) at
(-212, 170) shows the short crossing.

On the 298 layers above, against 2b70771e2, breaks fell from 52,514
to 52,142 (148 fewer where a walkway meets a room), nicks from 23,029
to 22,635 and seams from 40,058 to 39,946. The coordinate hashes
matched, with no holes. The 131 changed rows were measured again.
On another 32 layers each of ACDC and Town (`atlas a15 10` and
`atlas a16 10`, excluding the layers already counted), 63 lost breaks
and one tied. The two samples together lost 852 breaks and 89 nicks.

[The source count](map-use.md) on the 298 layers went from 23,144 to
23,119 of 49,974 different tile pictures summed over the 68 originals.
A piece of a round end in the middle of a crossing counted as reuse too.
Check where the picture landed as well as how many came through.

## Where a Town walkway runs inside a room

BN4 Town uses framed squares with one-panel branches (`TILES_BRANCHES`).
The room's bounding box can still cover a path after its floor changes.
In seed 5 (`--net-biome x16`) at (-384, 232) that put pieces of several
frames across a fork. Keep the pad mark off a cell in no 2×2 block of
floor. When drawing, keep a lone projection attached to the square if it
touches no other walkway and has no second neighbour. Otherwise a slice
of a round end can show below the rim (field layout 1, seed 60018).

The second check uses the [outlines of Town's two maps](map-use.md).
The learner records 25 floor bits around each classified floor panel,
in map orientation. The outer ring can tell an isolated path from one
running parallel to another. A missing 3×3 material pattern costs one,
a familiar 5×5 outline earns one. Only a positive cost starts a repair.
Charging for each unfamiliar outline wore away too much floor. The
locks, check on connected floor and void, and edit budget still apply.
The count of inexact panels still measures the 3×3 patterns alone.
Seed 17 at (-102, -4) shows a square and its approach.

Against c7dd0b5aa the eight Town layers of `tiles 2` all lost breaks
(3,847 to 3,526 in total). The other 290 layers kept their counts and
coordinate hashes. Refresh only those eight rows. More cyan walkway
from Town 1 counts as other colours against Town 3's squares. Some joins
still got worse. Route layout 0 seed 20423 and field seed 1057829
gained seams and nicks. More panels are now counted as walkways.
Breaks at walkway mouths rose by 44 and at ends by 28, while room
corners lost 97 and room interiors 85.

Over 40 Town layers (`atlas a16 10`, including those eight), breaks fell
from 19,695 to 17,755, nicks from 7,469 to 7,092 and seams from 4,868
to 4,279. Six layers gained breaks, at most 32. Floor panels went from
7,786 to 7,680, with no holes left. The two samples each had 2,024
panels in the navigation count, with 195 then 196 lineups and 36 then
37 junctions. A layer can have different floor under the same seed,
so an old checkpoint starts its layer afresh.

### Town's walkway ends, 13 December 2026

Town Area 3 already lent its squares alone, but a walkway could still
pick pieces of those squares. The same seed gave both to the picker,
in either order. Draw the walkways from Town Area 1 and its mirror,
using their own side faces. Keep the squares in the usual pool for
the rooms. If the other map is missing, keep the old choice.

Two more checks against the source pictures in the atlas matter here.
The pink of Town 1's warp (hue bucket 9) rules out its panels for
ordinary paths. A solid tile beyond the floor can be part of the blue
rim on a round end. Keep it where the walkway owns all 64 pixels.
Extending that exception to other styles made BN5 Undernet worse.
The headless game shows the stray warp at (22, -119) on seed 2 and a
piece of square below a corner at (134, 112) on seed 8, both on layer 1
with `--net-biome x16`, before this change.

Against b67004166 all eight Town layers of `tiles 2` lost breaks
(3,526 to 2,916), nicks (1,335 to 1,120) and seams (881 to 630).
204 fewer breaks were at walkway mouths. Refresh these eight rows.
The old comparison flags more colours outside Town 3's floor on seven
layers and more nearest matches on depth 3 seed 209493 (10% to 13.1%).
That layer lost 173 breaks, 44 nicks and 81 seams. The other 290 layers
kept their counts. All 298 coordinate hashes stayed the same.

Across the 40 Town layers of `atlas a16 10`, breaks fell from 17,755
to 14,337 and nicks from 7,092 to 6,045, both down on every layer.
Seams fell from 4,279 to 2,906. Seed 36261 gained one. No holes were
left. [The map comparison](map-use.md) counts the original groups
kept together and the distinct pictures lost.

### Town's wide platform floors, 13 December 2026

The source grid for Town 3 (`src_b35_91_2.txt` in the atlas) shows a
single centre inside a ring of eight lighter panels on each 3×3 square.
A larger platform used that centre several times side by side. Its
diagonal lines broke up where they met. See layer 1 of seed 8 with
`--net-biome x16` at (46, 30).

During drawing only, alternate the centre and the light panel where
at least two adjacent panels are also inside the rim. Keep isolated
centres and the ends of narrow blocks. A light panel surrounded by pad
floor needs the inner sides of its source panels. `panels_inset` takes
all sixteen slots from one book or leaves the usual pick in place.
It favours the side under the tile, then the uphill side, away from
the face. Using the outside halves repeated little pieces of frame.

On the 40 layers of `atlas a16 10` against 4ca45fa7c, off-near tiles
fell from 3,552 to 323, breaks from 14,337 to 11,364, nicks from 6,045
to 5,851 and seams from 2,906 to 2,847. All coordinate hashes matched
and no holes remained. The two depth-five fields in #1161 went from
170 and 137 off-near tiles to 5 and 7. On the eight baseline layers,
breaks fell from 2,916 to 2,314 and off-near tiles from 713 to 64.
All eight passed the previous limits before their rows were refreshed.

The [map comparison](map-use.md) counted the same distinct pictures
from each original. Short cuts remained at stepped rims (#1162).
Sixteen layers gained nicks. Route seed 28342 gained one break
and two layers kept the same count. The other 37 lost breaks.

### Town's stepped frames and crossings, 17 December 2026

At a step, a missing diagonal could bring an arrow into the middle.
For a frame assembled in pieces, `panels_inset` matches the four sides
of a whole source panel. Two exposed sides meet at a corner, one
exposed side takes a straight rim, and four neighbours leave the
diamond floor inside. Keep the existing fit along a three-wide strip
where the light panel behind the rim has no second row of centres.
The [road test](../world/level-design/roads.md) checks side paths separately.

The street layout changed after reports #1162 and #1164. To see the
reported shapes, compare the renderer on the floors from `0f0de2047`
with that revision's own pictures. Use run seed 8 on layer 1 at
(46, 30) with `--net-biome x16` for the step. In `atlas a16 10`, check
the two turns on field seed 12504 at depth 2 and the strips from
(400, 488) on route seed 28342. Breaks on that route fell from 257
to 246. Depth 3 seed 942596 went from 203 nicks to 161. Some old
layouts gained breaks, though the 40 together fell from 11,364 to
10,822. The same command against `06d29587e` gave 4,633 breaks before
and 4,567 after, no layer worse for breaks and no holes. Each set
kept all 40 coordinate hashes.

### Replaying Town’s two depth-five fields (#1161)

On `fe42069eb`, `tiles 2` picks 52116 and 226334 for Town’s stairs.
Both have zero off-near tiles. To check the original fields, run
`atlas a16 2` on `4ca45fa7c` and again with just the Town drawing
changes from #1163 and #1241. Keep the old generator for both runs.

| Seed | Panels | Coordinates | Unseen | Pixels | Breaks |
| --- | ---: | --- | ---: | ---: | ---: |
| 622284 | 209 | `6a99b323` | 94 → 0 | 76 → 0 | 487 → 285 |
| 1057829 | 187 | `ec368ba3` | 77 → 0 | 60 → 0 | 413 → 262 |

Both coordinate hashes held and neither floor had holes left.
Trace seed 622284 with `CYBERWORLD_TILE_AT='86,42;87,42;84,43;85,43'`.
All four tiles sat on the same pair of adjacent centres (mask `012`).
Town 3’s squares have only one centre apiece. At (688, 336) and
(696, 336) no source pair showed the required neighbourhood within
three pixels. At (672, 344) and (680, 344) an empty pair matched
the visible neighbourhood but missed all 64 required pixels.
Check the diamond lines across the whole field in the plain view
and the coloured outlines over it in the seams view.

## Where two floors cross in the picture

Seaside 1 puts most of its raised yellow boardwalk on the front plane.
Checked on the original maps by projecting floor panel centres at
height 64 into the two pictures read by `area_src.c`. Of 129 sampled
centres in Seaside 1 the front covered 123, with the rear also drawn
at 31. In Sky 2 it covered only 20 of 116 at that height. Separating
the planes throughout Sky lost pieces of its cyan catwalks.

- In Seaside 1 only, read the ground from the rear and the boardwalk
  from the front. Reuse the front mask for its colours and restore it
  before the next view. Learn the neighbours on each surface and in the
  full picture. Take the panel shapes for `legal.c` from the full
  picture too. Otherwise the change of colour at a crossing can change
  which shapes the generator knows.
- In Sky, where the rear alone misses the edge of a raised floor,
  try the front tile alone under the same pixel test. Keep both when
  the two together draw the floor. This cuts stray blue and orange
  slivers out of the lavender rim.
- In Green, lay the grassy rim over the planks (`LAY_ROOMS_OVER`).
  The purple face continues under the grass where a plank's corner
  used to stand in front of it.

Compared with 58c0d69f7 on `tiles 2`, all 298 coordinate hashes
matched. Refresh the 20 changed rows. Seaside lost 179 breaks and
140 nicks but gained 101 seams. Four rows exceeded the old seam limit
(route 8050, field 15969 and depth 3 seeds 104730 and 209459).
All six Seaside layers needed fewer nearest matches and had fewer
breaks and nicks in the finished picture. Sky lost 12 breaks, 8 nicks
and 6 seams. Green lost 14 breaks and 43 nicks with the same seams.
Green seed 8312 gained one break and lost eight nicks, seed 32086
gained one nick and lost three breaks. [The larger comparison](map-use.md)
counts what each original still lends.

## Robot Control's white arcs

Map `80:0` in the atlas shows white arcs inside the teal squares,
centred on the entrances to the purple paths. Look at an open side
and the other three sides of the same square. Pasting one square at
every pad put white arcs on closed edges, leaving a straight line
across a path's mouth. This shows particularly clearly between
[two small squares](map-use.md).

With `pad_arcs`, learn each of the four sides twice, with a path and
with no path. Check for floor at the centre of the adjacent panel
and clear space on either side. Read the rear plane of the first
matching island with the same look. Take just the tiles by the middle
of that side, up to 20 world units along it either way and eight out
from the edge. Leave the corners and the centre of the pad alone.
The stamp can now cover the tile shared with the last panel of a path
where the source shows how they meet. An absent sample leaves the
ordinary stamp and path picks in place.

A widened crossing uses the plain edge. Calling any floor beside a
pad a path brought a triangle of purple over the white slab on route
seed 9360. Layer 1 of runs 2 and 6 shows both diagonals of the narrow
link in the game with `--net-biome 11`.

Against 93340a6d8 on `atlas 11 30`, breaks fell from 11,053 to
9,707, nicks from 8,083 to 7,529 and seams from 5,075 to 4,777.
The 60 layers beyond the 30 used to try the layouts lost 648 breaks
and 338 nicks. Over all 90, 21 layers gained breaks and 24 gained
nicks. In `tiles 2` refresh Robot Control's six rows. Five changed
coordinates. In all, 130 fewer breaks and 18 fewer seams but ten
more nicks. Route seed 9360 gained 18 breaks and 29 nicks, route
17279 gained 15 nicks and crosses 17279 gained eight seams. No
other area changed its coordinates or counts.

### Robot Control strings, 17 December 2026

A single-panel link meets a white arc. At a two-panel crossing, or
where a narrow path meets a full-width join on the same square, leave
the underlying white platform visible. A closed teal rim across the
crossing made it look blocked. Run 7 at depth 2 with `--net-biome 11`
shows both arcs on the middle square at panel (21, 24). Check the
[connected groups](map-use.md) on the atlas and compare route 48955
and crosses 72712 with their seam views. Crosses 17279 shows a wide join.

Against fe42069eb over `atlas 11 30`, breaks fell from 10,028 to
9,190, nicks from 7,668 to 7,265 and seams from 5,030 to 5,025.
No floor holes remained. The six baseline layers stayed within
tolerance without changing their reference counts.

## The seams, and what was tried against them

The seams are counted only where a tile is partly drawn: two whole tiles
side by side never make one. Tried against a floor's inside mixing two of
the original's looks and dropped, each over the seam count, before the
breaks were measured: taking a panel's tiles from one panel
of the original (its most typical for the neighbourhood: the bridges read
whole, the seams doubled at every panel border, the original alternating
two), the same by the panel's parity (no better), costing an unseen pair
of whole tiles 1 (2570 seams to 6098 over three areas: the edges paid for
the insides; the strips cost only what shows, and the seams stayed where
they were, 81 to 84 per 100 panels), laying straight walkway runs by their period (the
originals have too few runs five panels long to learn one), and for
CopyBot Comp's plateaus a rim context (a walkway panel beside platform
floor is a rim: its rims took the plateaus' stone, but the seams grew by
60% where they met the walkways' lips and legs), and for the Undernet's
bridges their gem joints as a floor of their own (platform floor to the
tiles, at a generated bridge's ends, turns and crossings: the gems'
pieces left the straight runs, but brown notches came where a stripe
lies beside a joint corner to corner, the seams up a quarter and the
near picks by half). What holds instead keeps both one floor and gives
the joints the pads' look (`joint_hues`, `TILE_PAD` at a generated
bridge's ends, turns and crossings while the tiles are picked): the
straight runs are plain planks, and the count rose a tenth on three
layers, where two stripes' posts meet side by side, which the originals
rarely set (a joint stands between); the baseline records it.

The close-ups in `.build/atlas/defects_bXX.png` show each spot. It fails as
the atlas does, where a layer got worse than the baseline; `--baseline`
writes the new numbers.

The baseline keys a layer by its area, layout, depth and seed, not by
what was built there: a change to what a seed makes (`LAYER_MAKE`) builds
other layers under the same keys, and the comparison then holds one
layer's numbers against another's. On 4 November 2026 dev read 33
layers worse than it, all of BN6's and BN5's areas; the atlas draws the
same report twice and with any data folder, but at the commit that wrote
the baseline (#164, 26 October) 83 of its 172 layers already differed
from it and 10 read worse, and since then 179 of the 278 layers had
changed floor (`LAYER_MAKE` 106-109, services and gates rolled apart):
24 of the 25 flagged layers were other layers, the 25th flagged at that
commit already. A stale baseline, written again with BN4's areas'
polish (their BN6 and BN5 layers the same as before, byte for byte).
After a change to what seeds make, write it again (`--baseline`) once
the areas' pictures are looked over.

The [guardian passage](../game/bosses/sequence.md) changed the 78
depth 3 arena samples on 15 December 2026. On those whole floors the
seams went from 9,722 to 10,158, breaks from 11,915 to 12,368 and
nicks from 5,518 to 5,681. The 78 maps and their joins were checked
before recording those floors again. The other 220 stayed as they were.

The [Seaside waterfront](../world/level-design/generator.md) changed
the six Seaside floors. On its two route samples, the floor grew from
210 and 208 panels to 268 and 266, seams from 96 and 91 to 117 and 109.
Both have fewer seams per panel. Over the same 54 layers as the floor
comparison the count per 100 panels went from 51.6 to 37.3 seams,
104.7 to 73.2 breaks and 29.8 to 18.8 nicks. The six new pictures and
their joins were checked before keeping their counts.

The check sees the classes' picks, not what is pasted over them (pads,
emblems, stairs, props), so look over the pictures too. To see why a tile
was picked, `CYBERWORLD_TILE_AT="x,y;x,y" python3 build.py atlas BIOME
SEEDS` prints every pair weighed for those tiles (tile x, y of the
uncropped layer: pixel over 8, plus the offset in its `.box` file), after
a `layer bXX_...` line for each layer. In an area that lays its panels
(`TILES_WHOLE`), a `tile x,y laid:` line follows for each: the layer's
panel and its shape, the map's panel it was laid from, whether in
pieces, and its two layers' entries.
