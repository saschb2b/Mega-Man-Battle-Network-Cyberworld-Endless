---
type: Design
title: "Side pieces"
description: "What an original map hangs on its floor's sides (CopyBot Comp's claws, the Undernets' flames, the Aquarium's pillars), cut whole from its second tile layer with the panel it grips (`src/map/sides.c`) and set on a generated floor's panel of the same neighbourhood; the survey of what layers still miss (issue #505)."
tags: [world, level-design]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-20T20:36:07Z }
---

# Side pieces (built for five areas, issue #505)

The originals do not stop at their floors. CopyBot Comp's walkways are
gripped by purple claws at their bends, flames stand beside the catwalks of
BN4's Undernet, the Judge Tree hangs planters on its walls. A generated
layer drew its floor from the maps' tiles and none of that: a survey of 24
areas (13 November 2026, issue #505) found the layers drawing 41% of the
maps' different tile pictures, some 6,800 of the rest lying beside a floor.
The free-standing kind, which touches no floor, is the scenery
[the generator](generator.md) sets in the void (`decor.c`); this page is
the kind fixed to the floor.

## What a side piece is (`sides_learn`, verified on the maps)

A map's second tile layer holds what it sets in front of its floor. A group
of its tiles joined eight ways is a side piece where it both grips ground
floor and hangs off it: at least 8 of the pixels it draws lie on a ground
panel's top, and three tenths or more lie off every ground panel's. That
tells the three kinds on that layer apart:

- what lies on the floor alone is a pad's centrepiece or an emblem, which
  marks a warp and is set by rules of its own ([Props](props.md));
- what touches no floor is scenery;
- what does both is a claw, a flame, a lamp on a rim.

A group is refused where the map's edge cuts it, where it is smaller than 4
tiles or larger than 160 (20 by 14 at most), where a tenth of it lies over
floor of another height (a bridge, a raised floor's own tiles) and where the
panel it grips is an [arrow lane](arrow-lanes.md)'s (the lane's frame goes
with the lane).

It is kept with the panel it grips, the one most of its floor pixels lie
on, and that panel's neighbourhood in its map: which of the nine panels
round it are ground floor. With it go the panels it draws over (6 pixels or
more, 16 at most), each as ground floor or none; floor of another height
under it is left out. Each look is kept once, 24 an area at most.

## Where a layer sets one (`nm_paste_sides`)

On a ground panel of the layer whose neighbourhood is exactly a piece's, so
a claw cut at a bend stands at a bend and reaches into the same void, and
where every panel it draws over is what it is in its map: ground floor
where it lay on floor, nothing where it hung free. The Undernet's flames
come in twos and threes that reach past the nine panels, and without that
a set of three burned over a room's floor (seen on a layer). Not
on raised floor, a pad, a lane or the arena nor beside them, and not within
a panel of anything that stands on the layer (Mystery Data, a Navi, a
warp). Of the panels that fit, half are taken by the layer's seed, none
within two panels of another, 12 a layer at most; a piece goes down whole
or not at all (on the map, on its tile lattice, over nothing the second
layer already holds, nor over a pad's or a stair's art). It is the second layer's tiles alone: the floor under
it is the layer's own, and nothing about walking changes.

## Who is in front (`priorities`, `nm_sides_extra`; verified in the game)

BN6 draws MegaMan behind a claw on the panel it grips: its maps hold layer
priorities (section 2 of the coordinate data) there, 27 to 48 cells within
a panel of each of CopyBot Comp's claws, of the map's 434. A piece is cut
with the cells on its panel and the eight round it and they are written
with the layer's own, so he passes behind a claw on a generated walkway as
he does in the comp (placed on a claw's panel in a CopyBot layer, the claw
covers his legs; a panel back, he stands clear of it).

## Which areas (`net_area.sides`)

Taken per area as looked at, as every laying rule is
([the tile test](../../devtools/tile-test.md), Each area's laying):

| Area | What the rule cuts | Taken |
| --- | --- | --- |
| CopyBot Comp | its claws, 3 looks; round its plateaus, the dark crystal spikes: behind them (below) and standing in front of their faces and beside their corners ([What stands round a plateau](#what-stands-round-a-plateau-ring_learn-nm_paste_rings-verified-on-the-maps-and-in-the-game)) | yes, all |
| BN4's Undernet | the horns in front of its catwalks, 8 looks; behind them, the rows of horns on the first layer (below), both along whole catwalk runs | yes, both |
| BN4's countries | nothing; its one thing off the floor, two sockets on platforms' rims joined by a cable through the void, is a set piece no cut takes (below) | no |
| The Undernet (Undernet 1-3) | its fire bowls beside floors and bridges, alone, in twos and threes: 9 looks, and Undernet Zero's 4; behind upper edges on the second layer, gripping none, a row of five along a walkway, a bowl each, and two alone by its exits: 7 looks (below); the two in a raised ring's holes stand behind no edge and fit no layer (below) | yes, both |
| Undernet Zero | its fire bowls in threes, 4 looks, and the Undernet's 9; the rest round its floors is drawn into its rims and its bridges' faces, which no cut separates: its rims' clamps and corner pins, and the long spikes under its bridges, kept by the tile pick in both Undernets (below) | the bowls and the floor's own details |
| BN5's SciLab Area | wire tufts on straight green rims, laid with the floor (below) | by the circuit, outside the side-piece rule |
| BN5's ACDC Area | nothing; its wire tufts behind its blue walkways' upper edges are drawn into a rim no layer draws, its layers laying no blue walkway (below) | no |
| The Nest (Underground 1-2) | its crystals and their rubble beside its rims, on the second layer: behind upper edges and under lower ones (below), 17 looks; its lone spires fit no layer | yes |
| Central Area | on its second layer the Net Dealer's capsule counter, which means a shop; behind its floors one look, the overpass's shadow on a field; nothing else of these kinds (below) | no |
| Aquarium Comp | one piece on the second layer, nothing to see; under its pads, the pillars; behind its raised landings, the tanks, and on a raised platform's closed corner, the whale-topped console (all below) | the pillars, the tanks and the rows between water lanes |
| BN5's End Area | no side piece (below, End Area's survey); in a walled hole, its pagoda, the layer's landmark (below) | the pagoda |
| BN5's Oran Area | behind its floors, 4 looks that are no thing and its sprigs, which fit no layer (below) | no |
| BN5's Nebula Area | nothing: its dripping pods and pools are drawn into its plates' corners and its paths' ends, which its layers lay; no cut learns a piece from its maps (below) | - |
| BN5's Undernet | nothing that grips, hangs under or stands behind its floors; in the void beside them, on the first layer, its skull totems, which are scenery (below), 4 looks | the skull totems |
| BN4's ACDC Area | nothing: on its second layer a lid on a hub alone; behind its floors, 6 looks of floor art (dead ends' discs, an arrow's head); no scenery (below) | no |
| Robot Control Comp | nothing on its second layer; its robot figures and its wires with red lights are scenery, cut against its own faces (below); the bulbs on springs under its white platforms and the fists past its arms' ends are not placed (below) | the scenery |
| Judge Tree Comp | [the tree and console](#the-judge-tree) from Comp 3 on the second layer, tufts and planters in the walkways' own tiles (139 looks over its four maps). The red court remains a separate floor (`skip_styles`). The stumps lend their lit centres to pads, their doors, bridges and roots stay on the original maps. | the tree behind a rim and what grows on the edges |
| Mr. Weather Comp | nothing that grips its floors; on its second layer its low clouds over its field are scenery (below), 3 looks; its other clouds are walkable floor at height 64, its pads warps' places, its escalator a conveyor, none placed (below) | the low clouds |
| Seaside Area | none: its maps set no thing on, beside, under or behind their floors; the one look a cut takes is an arrow field's rim (below) | - |
| BN4's Park Area | nothing: its second layer holds its two overpasses with their stairs and its Navi's hub's centrepiece; behind its floors, 21 groups that are no thing (below) | - |
| BN4's Town Area | nothing: on its second layers a warp hub's ring with its exit arrow, a hub's centrepiece and Town Area 3's upper level, left out on purpose; under that level a rail between two lower hubs; Town Area 2 and 4 the same kinds (below) | - |
| Green Area | nothing: its second layer holds its potted bushes (set by a rule of their own), the blue-framed plates and warp discs on its raised grass, arrow panels' frames, a pad's centrepiece and its stairs, and in Green Area 2 the NetCafe desk, which means a shop; nothing stands under or behind its floors (below) | - |
| Sky Area | nothing: what its maps leave undrawn is raised floor, pods, stairs and roads, or stands on the floor alone; behind its fields' edges the cut takes a scrap of a pod's arm (below) | no |
| BN5's Liberation boards (BN5 dark 1-9) | nothing set: on their second layer the panels' middles alone, which a board's panel looks cover; on the first, slime and lava blobs on the floors' corners, fins on the back rims and drips under the faces, all drawn into the floor's own rim and face tiles (below) | no |
| The Graveyard | nothing: its one map's second layer holds only its ramps' slats; at its raised floor three scraps of floor and rim, which fit no layer; no scenery (below) | - |
| every other area | nothing | - |

## The Nest's crystals (`sides_learn_under`; verified on the maps and in the game)

The Cybeast Nest's two maps (0x93:0 and 0x93:1, the Underground) stand
crystals round their rims: squat stumps and tall spires, with loose
rubble about them. They lie on the second tile layer, as the Undernet's
bowls do (the maps' two layers drawn apart: the crystals and rubble on
the second, the floor, its rims, tabs and spikes on the first), and
none of their pixels lies on a floor's top where they stand in front of
a lower edge. So the side-piece cut takes, in this area, a group that
touches no floor's top where a ground panel lies straight above its top
row within 48 pixels, kept with that panel (bit 3 of `net_area.sides`).
With the ones behind upper edges that the cut took already, the maps give
17 looks.

Set as they were cut, a piece behind an upper edge stood over a rim's tab
its map had not had there, and each added about three breaks to the
[tile test](../../devtools/tile-test.md). So each of these looks keeps
the first layer's tiles under it (`SidePiece.over`; an entry that draws
no pixel counts as none) and goes down only where the picture round it is
the same: where the layer's first-layer tile differs from its map's, both
must lie wholly behind the crystal's own pixels (the tiles' pixels,
`voids_entry_px`). That is rare at any one panel, so these looks try
every free panel of the floor rather than half, still three apart, and a
panel takes any of the looks that fit there rather than the one its hash
names. Over 18 of the atlas's layers that sets 2.8 a layer (0 to 6, one
layer without), in three looks (a stump with its rubble in front of a
lower edge or behind an upper one, a spire behind an upper edge), and no
layer's breaks grew.

The lone spires (8 tiles) never fit: in their maps they stand in front of
a room's corner, over the stem of the tab that hangs there and the rim's
face (92 tries refused over six layers), which a layer's corner rarely
draws in the same tiles. Set without them, the stem would be cut off at
the spire's edge. The rubble alone in the void (a tile to three) is
smaller than a piece, the rubble on the floor's top is no side piece, and
the crystals along the maps' bridges stand by raised floor, beside no
ground panel.

The maps hold no layer priorities round them (none within a panel of any
look), and none are needed: BN6 draws MegaMan in front of the second
layer there, so he walks in front of a stump behind an upper edge, and
stands behind one in front of a lower edge, his feet on the floor above
it (captured on a Nest layer, seed 4). A Glitch flip into the Nest
draws them too: they are set in the tiles' own pass (`pick_map`) from
what the area learned, and need nothing but their tiles.

## What grows on a floor's edge (`edges_learn`; verified on the maps and in the game)

The Judge Tree's walkways carry two things the rules above cannot cut, as
its four maps were looked over beside the tile test's tinted copies (its
unused tiles in red; 15 November 2026). Both lie on the first layer in the
very tiles that draw the floor's rim and wall, so no group of tiles off
the floor holds them:

- **tufts of grass** on the back rims, a little mound with green blades
  rising 4 to 6 pixels over the rim, at the back corners and along the
  back edges, some 30 to 40 a map (2 to 3 tiles each, the rim's tiles
  among them);
- **planters stacked at the walls' feet**, two to four brick boxes of
  green, the upper on the wall, the lower hanging below its foot, some 9
  to 12 stacks a map, and lone planters whose box pokes below the wall.

The planters on the walls themselves are the floor's own art and were
already drawn.

A first-layer tile grows on the floor where it draws 4 pixels or more past
the floor's body: off every ground panel's top, more than 3 pixels over
it (a plain back rim's outline stands 2 over its top, the tufts' blades 4
to 6) and more than the walls' height under it (25 pixels on the Judge
Tree's maps, the book's `face`). Tiles that do, joined eight ways, are one
piece, 24 at most, cut whole with the ring of tiles round it that draw the
floor's art, 8 pixels of it or more (the mound under a tuft's blades, a
planter's top on the wall; a planter's corner that only lies where a wall
would is no wall), 48 at most. It is a tuft where more of its floor's art is rim than wall,
gripping the panel straight under it; else a planter, gripping the panel
straight over it. With it go the panels of its neighbourhood, as a side
piece's, and every panel whose top, rim or wall could draw in its tiles
(the walls of the panels over it, the rims of those under it), 32 at most,
each as ground floor or none: a wall of a walkway further back reaching
down to a tuft cut a notch in it on a layer until that was asked. A piece
is kept only where its panel and every floor round it is the area's own
walkway floor (`tiles_src_panels`), so nothing is cut from its stumps or
its court. Each look is kept once: 74 tufts and 65 planters over the four
maps, which is more than the book's 24 its other kinds keep, so a book
grows as looks come (an area without any holds none).

A layer sets one on two in three of its free ground panels of the same
neighbourhood, by its seed (on every one, a long straight edge took a tuft
every other panel), where every panel it reaches is what it is in its map,
none a panel from another; of the looks that fit there, the first from the
one the seed picks whose tiles go down cleanly. Its tiles that drew the
floor's art too go over the layer's own there, which is the same art (the
same panels round it), the rest over nothing, and each tile at its edge
must meet the layer's tile beside it as the area's maps set those two side
by side (`seams_seen`): a planter stack's top beside a planter the layer's
wall already shows cut that one in two, 31 more breaks on a layer of the
[tile test](../../devtools/tile-test.md), until that was asked. Its layers
show the same breaks with them as without, and 12 to 17 a layer, where its
maps carry some 45 on as many panels: mostly tufts and lone planters, the
stacks where the wall beside them is plain.

Nothing about walking changes: its tiles are the first layer's, and the
panels under them are what they were. MegaMan stands in front of them as
he does of the floor's rim and walls (captured on a layer: a tuft's blades
show behind his helmet as he stands on the rim's panel); none stands where
he could pass behind it, a tuft behind a rim over the void and a planter
under a wall. They are set in `pick_map`'s pastes from the area's
`Learned` alone, so a [Glitch layer](../../game/glitch-layer.md)'s flip into
the Judge Tree draws them too; they need no layer priorities.

## The Judge Tree

On [the original map](../../rom/net-maps.md) the red court is the first
tile layer's. The broad tree above it, including its console, purple base
and hanging roots, is the second's. The [map comparison](../../devtools/map-use.md)
found the brick panels a close match while the tree was missing. The
ordinary side cut stops at 160 tiles. This one spans 385.

`judge_tree_learn` reads Comp 3's first band of occupied rows on that
plane, stopping at the blank row before the walkway middles. It checks
the count and the 27 by 20 tile extent before keeping the entries.
`judge_tree_place` looks for three panels in a straight line along a back
rim, with empty space behind them. It prefers a room to a narrow path.
The console faces down-left, or down-right with the entire piece mirrored.
Every tile the tree draws must fit inside the map and be empty on both
planes. One occupied tile rules out that site, and where none fits the
layer goes without. The tree stands across the rim as scenery. It adds
no walkable court, walls or interaction.

Verified on the four Judge Tree layers of `python3 build.py atlas 13 2`.
Three took the original facing and one its reflection. Only pixels that
were empty changed, all 21,862 per tree matching the source plane. The
layers used 486 of Comp 3's 1,133 different tile pictures, up from 212.
In the game, seed 2 at depth 2 in area 13, `0:place 260 -52 7` looks
across a catwalk at the console with the background visible between them.

## Pieces the game animates (verified in the game)

The Undernet's fire bowls burn: their twelve tiles are the ones the map's
animation script writes over every 8 frames (tiles 726 to 737;
[the ROM map](../../rom/graphics.md), Net maps' own tile animations), and
the tile set as stored holds numbered placeholders there, which is how
the [tile test](../../devtools/tile-test.md)'s pictures show them
("1 2 3 4 / 5 6 7 8 / 9 10 11 12"). A layer runs on a map of its area's own
group, whose script BN6 starts by itself, so a piece set with those tile
numbers burns on a generated floor with nothing added (captured on an
Undernet layer: bowls of flame beside a bridge and a room's corner, their
flames changing between frames). Two of Undernet 1's lone bowls draw
nothing on ground floor and are no side piece: they stand behind a pad's
corner by its exits ([below](#behind-a-floor-on-the-second-layer-sides_learn_behind-verified-on-the-maps-the-atlas-and-in-the-game));
the ones that touch a rim are.

The Undernet's maps hold more in the second layer than what hangs on a
floor's side. In Undernet 1 the rest of it joins into one group of some
3,000 tiles, which the rule refuses for its size, and every piece it cuts
there holds a bowl (9 of 9, Undernet Zero's 4 of 4).

The Undernet's four maps (0x95:0 to 3) share one tile set and one palette,
byte for byte (compared: 23,232 and 5,472 bytes of tiles, the second block
loaded at tile 726, where the bowl's twelve begin). A piece is its tile
entries, so either area takes the other's too (`net_area.side_maps`):
Undernet Zero's own come in threes alone, which fit a generated floor about
once a layer, and with the Undernet's lone bowls and pairs it gets four.

## Between the water lanes (`aquarium_rows`, verified on the maps)

Aquarium Comp sets little groups of shells, stars and coral in the gaps
between its water lanes. On Gregar's map 0x81:1 three blue shells step
down to the right and four green corals up to the right, each step 32
pixels across and 16 up or down. Counted in the [atlas](../../devtools/atlas.md)
by matching the drawn pixels of each whole 32 by 32 look, pink coral
included, the four maps (0x81:0, 1, 2 and 0x85:0) show 34, 20, 9 and 35.
The ordinary scenery pass alone set 12, 12, 10 and 6 on the tile test's
layers (seeds 9491, 17410, 104741 and 209470), mostly round the outside.
Only the pink coral, cut as a row of three, kept that spacing.

After that pass `aquarium.c` takes the single looks (four tiles square)
from the same book, one look a row, up to three rows. It looks for room
for two to four copies at the maps' step, with a tile clear all round
each square on both planes and something drawn within ten tiles above
and below its middle column. It takes the longest rows first, apart from
one another, the layer seed choosing between ties and where to start in
the book. All are chosen before any is drawn. The pink trio stays whole.

The same count on the four layers then gives 19, 18, 19 and 15. Every
changed pixel lay over blank space in the earlier picture. The cells,
coordinates and break counts matched. On seed 17410 the shells sit
between a pad and a row of pink coral at the outer edge. The test for
art above and below takes scenery too.

## What stands under a raised floor (`hangs_learn`; verified on the maps and in the game)

Aquarium Comp's glass pads stand on pillars, short stubs with bubbles
rising under each and long ringed columns. They are no second-layer
piece: they lie on the first layer, under the pads' lower edges, and its
pads are raised (its maps hold the water lanes at height 0 and the pads at
16; Aquarium Comp 2, 0x81:0: 6,177 and 984 height cells). A layer's pads lie
on the ground, so a cut under ground panels found none.

They are cut in the view that brings the pads' level down to the ground
(`area_src_raise_in`, as the tiles of a raised floor are learned). A
first-layer tile belongs to such a piece where it draws, lies off that
level's floor at its four corners, and lies more than 8 pixels under any
edge of it, past the pad's own rim. Tiles joined eight ways are one piece
where no pixel of it lies on that floor and a panel of it lies straight
above its top row, within 48 pixels; the piece is kept with the panel most
of that row's columns meet, its neighbourhood and the panels it draws
over, as a side piece is. The Aquarium's four maps give more than the 24
looks kept: a lone stub or column (11 to 18 tiles) and whole sides of a pad
(27 to 55).

A layer sets one under each panel of a pad that fits: the same
neighbourhood, nothing where it hung over nothing. It begins in the tiles
of the pad's rim, so up to a third of it may go over tiles the first layer
already holds there, in its two top rows alone. No seed thins them, as none of the maps' pads lacks
its pillars: 15 to 20 a layer in the [tile test](../../devtools/tile-test.md)'s
pictures. The stubs' bubbles are the map's other animation (tiles 1 to 12,
[the ROM map](../../rom/graphics.md)) and rise on a layer as the
Undernet's bowls burn (captured: a pad on six pillars, the bubbles under
its stubs changing from frame to frame; the fish there are the
backdrop's). Nothing about walking changes: the panels under a
pillar are void in the layer as in the map.

## What stands behind a floor (`behind_learn`; verified on the maps and in the game)

BN4's Undernet sets horns along both sides of its catwalks. The ones in
front lie on the second layer and are side pieces; the ones behind, in rows
along a catwalk's upper sides, lie on the first, where the floor's own art
covers their feet (its maps 0x94:2 and 0x94:4: some two dozen, 10 or 11
tiles each; the scenery rule refused every one as touching other art).

They are cut as what stands under a raised floor is, the other way up: a
group of first-layer tiles off the floor is such a piece where the floor
lies straight below its bottom row within 16 pixels and none straight
above it (a pad's corner knob over a walkway behind it is its pad's, and
came along as a scrap until that was asked), 24 tiles at most (an exit's
arrow is larger). It is kept with the panel under it, its neighbourhood and
the panels it draws over.

A layer sets them on free floor panels as it does side pieces, but in
stretches: of the squares of four panels a side, one in three by the
layer's seed takes a piece behind every panel of it that fits, as the maps
set theirs in rows; the rest take none. BN4's Undernet's horns go along
whole catwalks instead (below), and CopyBot Comp's spikes round its
platforms ([What stands round a plateau](#what-stands-round-a-plateau-ring_learn-nm_paste_rings-verified-on-the-maps-and-in-the-game)).

### Rows along a catwalk (`SIDES_RUNS`; measured on the maps and the atlas)

BN4's Undernet's maps line whole catwalks, not stretches. The Undernet 3
(0x94:2) sets a horn behind every panel of 6 of its catwalks' straight
runs, joint to joint: rows of 10, 6, 6, 4, 3 and 2, some 31 horns over its
299 panels (counted on the map's picture), a fifth of its catwalk panels.
Two of those runs, four panels each beside a plate and beside the exit,
are lined in front too, with 3 and 2 of the big horns. The Undernet 5
(0x94:4) sets none. The cut takes 17 of the 31 (the rest have another
catwalk within 48 pixels above them, which reads as standing under a
floor) but every look: 9 behind, 8 in front. Everything else the two maps
draw that no layer draws is floor or a mark on it, out of this page's
reach: the Undernet 3's red road to a green warp plate, the Undernet 5's
grey plate and its bridge, the exits' arrows, the green arrow panels, the
plates' blue crosses and an orange warp disc, and the rims of the joints
where a catwalk ends ([map use](../../devtools/map-use.md), its tinted
maps).

The squares set them in groups of four panels at most and the ones in
front singly: 22 behind and 18 in front over the atlas's eight layers. So
the area (`NetAreaDef.sides` bit 8, `SIDES_RUNS`) sets them by run: a
walkway a panel wide, no floor either side across it, two panels long or
more, from where it begins to where it meets a joint, a turn or a room.
Every other run by the layer's seed takes a horn behind every panel of it
that fits, a third of those a horn in front of every panel too, and none
stands anywhere else. On a run a piece's neighbourhood is compared along
the run and on the side it stands (behind, the upper), not across it:
where a room's corner or a joint lies diagonally on the far side, no look
was cut there, though the horn never reaches it (every look the maps cut
behind a catwalk differs from a plain one's there alone). A layer takes
every other run where the map takes about one in seven, as its catwalks
lie closer together: a run with another catwalk just behind it has no room
for a horn. Over the atlas's eight layers: 26 behind and 9 in front, in
rows of up to seven panels.

CopyBot Comp's dark crystal spikes stand the same way behind its plateaus'
upper edges, alone and in rows. Its plateaus are raised, so the cut is
made in the views of their heights too (as the pillars' is): 6 looks, set
round the platforms alone (below). A piece behind a floor may go over
the floor's own tiles in its two bottom rows alone, where its foot meets
that floor's edge; anywhere else a tile it would cover is another floor's,
and a spike first stood in front of a plateau's underside, over the void. BN5's
End Area and Oran Area were tried and left: the cut finds 4 looks in each
and none fits a layer. End Area's are the pins along its roads' upper rims
and a raised warp pad (below, End Area's survey); Oran Area's are below.

## CopyBot pool rims

On CopyBot Comp's first plane the plateau at panel (2, -11), height
32, has a complete cyan rim and a wall of purple ovals. A tile picked
on the boundary of a generated room could show half a pink walkway.
`plateau_draw` in `src/map/rim_runs.c` fits the five-panel pool to the
room after projection. The corners and their neighbours stay in place,
the middle repeats and the two straight rims meet diagonally in an
inside corner. The round inlays repeat in screen rows so their halves
line up across adjacent panels.

The left wall supplies the right wall where the ladder dock would
show. Two pendants clipped by the other pool come from one panel
along the same face. Follow each column down to the next floor or the
foot of the wall, whichever comes first. The crystals of a pool below
can show in the gap. A transparent tile with a palette still leaves
the wall behind it visible.

Set the stair, pads and claws first and keep their tiles on both
planes. The claw's position determines [who passes in front](#who-is-in-front-priorities-nm_sides_extra-verified-in-the-game).
The [atlas checks](../../devtools/tile-test.md#gold-corners-steel-hubs-and-copybot-rims)
include a pair of rooms where placing the new rim first cost a claw.

## What stands round a plateau (`ring_learn`, `nm_paste_rings`; verified on the maps and in the game)

CopyBot Comp (0x85:4, its one map) raises two plateaus of five panels a
side to height 32, each with a stub of two panels to the ladder down its
front, and rings both with tall dark crystal spikes. The spike is one
look: 30 tiles on the second layer, its tip a tile wide for three rows and
then three wide for nine, in palette bank 10, drawn as it is or mirrored
(the entries read off the map, 15 November 2026). The map stands 23 of
them on the second layer, in the void: one beside each of the plateaus'
four outer corners, a single and a pair in front of a face, and threes on
both sides of each ladder; and 7 more on the first layer behind the
plateaus' upper edges, the floor's own art over their feet, which
[the cut behind a floor](#what-stands-behind-a-floor-behind_learn-verified-on-the-maps-and-in-the-game)
takes. Where spikes stand close, the one in front is the second layer's
whole entries over the one behind.

None of the 23 was a piece. On the second layer they join the ladders'
rails and the plateaus' own corner pieces (other palette banks) into
groups of 300 to 480 tiles, past every rule's size; those in front of a
face lie over its art, which [scenery](generator.md) refuses; and they
touch no ground floor, so no side piece grips it. In the plateaus' own
view (raised to the ground, as the pillars are cut) the tips of the ones
in front lie over the floor's top, up to a fifth of their pixels.

So the second layer is cut by palette bank: a group of one bank's tiles
joined eight ways stands round the view's raised floor where at most
three tenths of its pixels lie over that floor's top (the plateau's own
corner pieces lie on it), half over other floor (a ladder beside it), and
a quarter where the ground's floor is drawn below (a ladder's rails lie on
its ramp; a three's feet stand behind the walkway at a ladder's foot),
200 tiles and 16 by 28 at most, a pixel of it within 80 (|dx| + 2|dy|) of
a panel's middle of that floor. It is kept with that panel, its
neighbourhood, the 32 panels at most it draws over (including panels of
other-height floor such as ladders and ground walkways, recorded as
non-floor so the threes cut beside the ladders never land on a generated
platform's floor or corners; issue #1096), and the map's layer
priorities round the panel: none, for any of them, so BN6 draws MegaMan
in front of every spike. That takes 10 groups in 8 looks (the four corner
singles in three, the single and the pair in front of a face, the threes
beside the ladders, two of them standing together as a group of six),
and the map mirrored 6 more: its spikes stand in front of two of a
plateau's four faces, the mirror's in front of the other two. Area flag
`SIDES_STANDS` (bit 9).

A layer sets them round every platform (`nm_paste_rings`): each panel
drawn as a platform (no walkway's, nor a room of walkways', no pad's; the
guardian's arena too), at its own height, takes a group where the floor
it stood by is there (whatever else lies round it: the threes stood by a
ladder's stub, a layer's by any face) and the panels it draws over are as
in its map: floor of that height where it lay over floor, and where it
hung free no floor showing at any height (floor raised one level is drawn
where flat floor a panel up the screen would be). It goes down whole on
the second layer over nothing that holds, lifted by the rise round raised
floor, and no nearer than two panels to the panel another group stands by
(the map's stand in ones, twos and threes with gaps between; by every
panel that fits, a long face was a palisade). The spikes behind the upper
edges go round the platforms the same way, every panel that fits (their
neighbourhood exact), and nowhere else: the map sets none behind its
walkways. It is art alone: the panels are walked as before.

The rings go down after the [tile test](../../devtools/tile-test.md) has
measured the floor's breaks, with the scenery: they stand in the void
beside the floor, and a spike's own tile edges over a face the map never
stood it by counted as breaks (some 150 more on a layer), though the
spike runs on whole across them. Held to the floor alone, no CopyBot
layer's breaks grew (eight a little fewer, the spikes behind its edges
no longer among them), and no other area's layers changed.

Over the atlas's ten CopyBot layers (two seeds each layout), where dev's
set 30 spikes behind edges and none standing (0 to 11 a layer), they set
169 behind and 133 groups standing (1 to 34 and 0 to 23 a layer): a
platform with void round it is ringed as the map's are, one hemmed in by
walkways keeps what fits (the guardian's layer, its plateau in a ring of
walkways: 1). Raised plateaus (run seeds 4 and 5) are ringed at their
height, and a Glitch layer's flips into CopyBot Comp's look ring theirs
(43 flips: 375 groups standing, 427 behind). In the game (run seed 5,
CopyBot at depth 2) MegaMan stands at a plateau's front edge in front of
the spikes' tips, on the ground and on a raised one, as BN6 draws him
there: the map holds no layer priorities round them.

## What stands in a walled hole (`hole_learn`; verified on the maps and in the game)

End Area 2 (0x90:8) stands a pagoda on one of its grey pads: an orange
plinth under a purple roof of three tiers, 163 second-layer tiles, 16 by
17. It is no side piece, too big for one and gripping no rim: its plinth
fills a block of 2 by 2 panels the map's walls leave out of the floor (a
hole, MegaMan walks round it), ground floor all round the block, and its
roof reaches back over the pad's floor behind it and over the void past
the pad's back corner. The map's layer priorities (92 cells round it) put
MegaMan behind the roof there. It is the map's one landmark, and none of
the other two maps has one.

A second-layer group of 400 tiles at most is such a piece where the panels
it covers half of or more that are no floor and lie inside the floor
(floor within three panels of each, along world X and Y both ways: the
roof over the void past a rim is not) make a block of three a side at
most with ground floor all round it. It is kept with that block's lowest
panel, the block's size, the panels it draws over (floor or none) and the
map's layer priorities over those and one round them: one piece an area
(`Learned.hole`).

A layer stands it as its landmark (`ng_landmark_hole`, where the area sets
no landmark of BN6's): in the best room that holds it, the signature
first, then big rooms far from the way, not the arrival's, the exit's, the
arena or a pad. Its hole lies in the room, off the way, with floor all
round it, cutting nothing off; every cell its roof hangs over that is void
in its map is void on the layer (a roof over floor where its map has
none would show MegaMan standing on it), and a cell over floor is floor
or void. So it stands in a room's back corner, as in its map. The hole is
walled off (`C_SOLID`, drawn as the floor round it) and the cells it draws
over are kept clear of objects and of set pieces' floor (`ng_reserved`).
Its tiles go on the second layer whole, its priorities with the side
pieces' (`nm_sides_extra`). It stands on about one End Area layer in
six: the first layer of 7 runs in 40 (seeds 1 to 40, `--net-biome x2`),
2 of the atlas's 16 (four seeds a layout); the way through the rooms'
middles keeps it off most of the rest.

A Glitch layer's flip swaps tiles and colours alone: a flip into End
Area draws no pagoda (its hole and priorities are the layer's own), and a
flip out of one shows its hole as the other area's floor.

## End Area's survey (15 November 2026)

What End Area's three maps (0x90:7-9) set on and round their floors that
no layer drew, from the atlas's tinted maps (`build.py atlas a2 2`,
`lent_b21_*`) grouped tile by tile:

| What | Where it stands | Size, how often | Taken |
| --- | --- | --- | --- |
| The pagoda | in a walled hole of a pad, End Area 2 | 163 tiles, once | yes, above |
| The raised highway, its ramps and the posts under it | second layer, over the void and the roads | 1,200 to 2,000 tiles a map, one group | no: a road, issue #505's kind 5 |
| Raised pads, the diamond one with a warp disc | raised floor (height 32) | 25 to 48 tiles each, one or two a map | no: raised floor and a warp's centrepiece |
| Its 3x3 pads' centrepieces: a green warp disc, a purple one, a red console block | second layer, on a pad's middle alone | 24 to 32 tiles, one a map | no: pads' centrepieces, kind 4 |
| Exit arrows | at the maps' edges | about 100 tiles each, End Area 2's two | no: kind 4 |
| Arrow panels | on the roads | 15 or 16 tiles, three to eight a map | no: floor of another kind |
| Pins along the roads' upper rims | first layer, in the rim's own tiles and the row above | 2 or 3 pixels each, dozens a map | drawn already with the rims; the variants left are floor tiles |
| The rings' lower faces, road ends, bends | first layer, the floor's own | 4 to 12 tiles | floor tiles the pick does not choose, no piece |

The cut behind a floor (`behind_learn`) finds 4 looks: three rows of pins,
11 to 13 tiles, and the raised warp pad seen at the ground's level. Each
fits a layer's panels by its neighbourhood, but on every one the layer's
floor already holds all of its tiles (13 of 13, probed): the pins are
drawn in the rim's tiles, which the floor's own art lays.

## Behind a floor on the second layer (`sides_learn_behind`; verified on the maps, the atlas and in the game)

The Undernet's maps set fire bowls that grip no floor. Undernet 3 (0x95:2)
stands a row of five behind a walkway's upper edge, a bowl behind each
panel, its foot on the rim; Undernet 1 (0x95:0) stands one beside each
of two exits, behind a pad's corner. They lie on the second layer, as its
other bowls do, and none of their pixels lies on a floor's top, so the
side-piece cut refuses them (it wants 8), and `behind_learn` reads the
first layer alone (cut with a debug line per group: on-floor pixels 0, a
floor straight below, none above).

Bit 7 of `net_area.sides` (`SIDES_BEHIND_FRONT`, any area may set it) cuts
them: a group of the second layer's tiles is such a piece where it is
`behind_learn`'s, the other layer (no pixel on a floor's top, a floor
straight below its bottom row within 16 pixels, none straight above it
within 48), up to 160 tiles, at every floor height (the raised views
too). A group most of whose tiles repeat at one step is cut into its
copies, each whole with the panel it stands behind: the row of five
joins into one group of 70 tiles, its step 4 tiles across and 2 up, and
gives a bowl each. Cut by the panel each tile column stands behind
instead, a bowl came apart in two, as one stands behind the joint of two
panels' edges. With the exits' two that is 7 looks.

A layer sets them in stretches, as it sets `behind_learn`'s, but not by
the panel's neighbourhood: the row stands behind a stepped edge, each
panel a tooth with floor before it and void on both sides, which a
layer's floor never draws (matched so, 2 were set over the atlas's ten
layers). A look goes down on a free floor panel where the panels it
draws over are void, as in its map, the panels straight below its bottom
row are floor (a bowl in a step's inner corner stands where both steps
are, not off one), and the first layer under it shows what its map's did
(`SidePiece.over`, as [the Nest's crystals](#the-nests-crystals-sides_learn_under-verified-on-the-maps-and-in-the-game)):
set without that, a bowl at a room's corner covered the corner's rim with
its bottom row, and one layer's nicks went from 30 to 34 in the
[tile test](../../devtools/tile-test.md). So set, 0 to 3 a layer, 18 over
the atlas's ten (`build.py atlas 5 2`), beside the 1 to 8 that grip a rim,
about the maps' share (7 of their 32 bowls stand behind an edge so); no
layer's tile test worse. They burn as the others do.

The maps hold no layer priorities for them, and none are kept: BN6 draws
MegaMan in front of the second layer there, so he walks in front of a
bowl behind the edge he stands on. A Glitch flip into the Undernet sets
them too, in the tiles' own pass (`pick_map`).

Undernet Zero sets them too (`SIDES_BEHIND_FRONT` on its row). Its own map
stands no bowl behind an edge, so it takes the Undernet's through
`side_maps`, whose maps are cut for pieces behind a floor as well where the
area sets the bit.

Not set: the two bowls in the holes of Undernet 3's raised ring (0x95:2,
at height 120), each in a hole a panel wide, a floor straight above it
and none within 16 pixels below, so neither behind an edge nor under
one; and a layer of the Undernet has no such hole (only Mr. Weather
Comp's and the Graveyard's rooms are holed).

## What Oran Area sets round its floors (none set; measured on the maps and the atlas)

BN5's Oran Area (its maps 0x90:3 and 0x90:2, the atlas's `a4`) sets one
thing of these kinds round its floors: sprigs, a few grey pixels forking
once or twice, standing behind a walkway's upper edge, about twenty in
Oran Area 2 (counted by eye). None can reach a layer:

- Almost all stand behind its brown planks, the floor of another kind its
  layers leave out ([Oran Area's tiles](oran-tiles.md)). A sprig has a tile
  of its own in ten places (its left fork, 14 pixels, 7 looks); the rest
  of it lies in the tiles of the planks' own lip. Cut alone (the behind
  cut taking pieces of one tile, tried) and set behind a generated circuit
  or hub, it fit nowhere over the atlas's six layers: in 26 of 34 tries
  its tile was the generated floor's own rim, the circuits' and hubs' lips
  standing a tile higher than the planks', and the other 8 lay off the tile
  lattice.
- The few behind its green circuits stand behind a raised one, drawn on
  the second tile layer (no ground panel lies under it), and the area's
  layers have no raised floor.
- The behind cut's 4 looks are no thing: two are pieces of a circuit's own
  rim behind a bend, one the knob under the raised warp hub, one an
  escalator's top.

The rest of what its layers never draw (1386 tile pictures of its two
maps, [what the layers take](../../devtools/map-use.md)) is of the kinds
left to the owner (issue #505's 3 to 5) or no side piece: its brown planks,
among them the junction the survey took for a hub's piece (`b23_90_2` at
(544, 336)); its conveyors and escalators; its exit arrows; its warp
centrepieces and raised hubs; and a machine on one of Oran Area 1's hubs,
on its second tile layer over the floor alone, which this page's rule
takes for a centrepiece (whether it blocks the way in BN5 was not checked).

## What BN4's ACDC Area sets round its floors (nothing; measured on the maps and the atlas)

BN4's ACDC Area (its maps 0x90:2, 0x90:0 and 0x90:1, ACDC Area 3, 1 and
2; the atlas's `a15`) sets no thing on, beside, behind or under its
floors. Every cut on this page was run on its three maps (15 November
2026, each switched on for the area in turn and taken back):

- **Its second tile layer** holds one piece in the three maps: a
  half-open green lid on a hub of ACDC Area 2 (0x90:1, at (1014, 301) in
  the atlas's picture), over the hub's floor alone, which this page's rule
  takes for a centrepiece. The side-piece cuts, over a floor's side and
  under its lower edge, take nothing.
- **The cut behind a floor** takes 6 looks, and none is a thing: five are
  the upper halves of dead ends' round discs (5 to 18 tiles), drawn past
  the walls of the panel they end, and one is an exit arrow's head. Set on
  a layer, they put a dead end's rim behind a walkway's panel (0 to 5 a
  layer in the atlas's).
- **Scenery** (`decor.c`): none; nothing in the maps stands clear of the
  floor's art. Nor do the maps raise any floor, so nothing stands under one.

What its layers never draw beside a floor (455 tile pictures of the
three maps, [what the layers take](../../devtools/map-use.md); marked tile by tile on the
maps and looked over) is the floors' own art: the rims and sides of its
round hubs, its cyan roads and their exit arrows, some 130 of them (the
hubs and roads lend no tiles, so their edges count beside the walkways;
the arrows' edges are also all 7 pictures away from a floor); and the
green and white of its walkways: the outsides of their turns and the green filling inside
a bend, the rims of the dead ends' discs, and the rounded ends of the
deeper green skirt under some stretches of walkway. None is a piece to
set; the hubs, roads, arrows and the hub's lid are of the kinds left to
the owner (issue #505's 3 to 5).

## What Seaside Area sets round its floors (nothing; measured on the maps)

Seaside Area's three maps (0x91:0 to 2, the atlas's `1`) set no thing
round their floors: nothing in the sea, nothing gripping a rim, nothing
under a boardwalk or behind an edge. Every rule this page has was run on
each map, its two tile layers drawn apart (15 November 2026): the
side-piece cut, with and without what stands under a lower edge, the cuts
under and behind a floor at the ground and at Seaside 1's raised floor
(64), and the scenery cut with the floor's faces taken 0, 22 and 44 pixels
deep. The scenery cut and the cuts at the raised floor take nothing. The
side-piece cut takes one look, a 50-tile stretch of the rim of Seaside 3's
arrow field where it meets the yellow field, which goes with that field.
The cut under a floor, run at the ground, takes 8 groups of the first
layer in Seaside 2 and 3: two exit arrows, and yellow and blue field
panels lying under the second layer's arrow fields and yellow field. None
is a thing.

What the layers never draw (951 tile pictures, [what the layers take](../../devtools/map-use.md))
is floor and the kinds left to the owner (issue #505's 3 to 5):

- **Floor art.** The yellow fields' and boardwalks' rims, faces and turns'
  outsides in the variants no layer's floor happens to need: the small
  yellow and blue lamps along the fields' faces, the posts on the
  boardwalks, and the boardwalks' cleats, a pair of orange (Seaside 1) or
  green (Seaside 3) brackets some 3 by 5 pixels, every panel or two along
  a boardwalk's front face. A cleat shares its 8 by 8 tiles with the face
  round it, so it is no piece to cut; the layers draw some with the faces
  they lay. The blue field's panels Seaside 1's boardwalks cross over (on
  the second layer) are drawn part covered there, the same.
- **Floor of another kind.** Seaside 2's and 3's arrow fields, the
  currents (150 and 250 panels, a floor of their own,
  [Arrow lanes](arrow-lanes.md)); the boardwalks of Seaside 2 and 3 in their
  own colours.
- **Raised floor and its stairs.** Seaside 1's two framed platforms, 64
  above the field, each reached by a ramp of striped steps (kind 5).
- **What marks a warp or an exit.** The round plate with a gold cube on
  Seaside 2's blue field, the violet ring on Seaside 3's framed pad, and
  the exit arrows, two in Seaside 1 and 2 and one in Seaside 3 (kind 4).

Seaside's geysers and cyclones are the Link Navi obstacles a layer already
sets as objects ([Link Navi obstacles](link-navi-obstacles.md)), not tiles
of its maps.

## What Park Area sets round its floors (none; measured on the map and the atlas)

BN4's Park Area (its one map 0x92:0, the atlas's `a17`) sets nothing on,
beside, behind or under its floors that is not floor or a set piece. Its
layers draw 39% of the map's 837 different tile pictures (two seeds, six
layers); what they leave, looked at on the tinted map and cut by each rule
in turn (the cuts switched on for the area and every group they weighed
listed, 15 November 2026):

- **Its second tile layer** holds three groups: the two overpasses with
  the stairs up to them (553 and 665 tiles, past the 160 a side piece may
  have; heights and stairs, issue #505's kind 5) and the centrepiece of
  its Navi's round hub (21 tiles, on the floor alone: a centrepiece,
  kind 4). None hangs off a floor's side.
- **Under a floor** there is nothing to cut: the map's only floor above
  the ground is its overpasses', and no view at their height has enough
  cells to be learned.
- **Behind its floors** the cut weighs 21 groups of the first layer and
  takes none, and none is a thing: the far halves of its dead ends' round
  discs (four, 17 and 18 tiles), its walkways' S-bends under the left
  overpass (five, on floor at the overpass's height), a road's rounded end
  and a stair's foot (7 and 6 tiles), and its rims, roads, exit arrows and
  the platform's frame (24 to 759 tiles, larger than the cut takes: 24
  tiles, under 20 wide).
- **The scenery cut** takes nothing: every group off the floor touches
  other art.

The rest is floor art or the owner's kinds: its orange and yellow roads'
rims, bends and stripes ([Roads on the way](roads.md) draws the roads
themselves), the outer rims of its walkways' turns and forks, a walkway
broken off where it nears the platform (at (792, 456)), its two round
hubs, its exit arrows, and the overpasses and their stairs.

## Scenery a face's depth from the floor (Robot Control Comp; verified on the maps and in the game)

Robot Control Comp sets its robot figures, alone and in twos to fours, and
its wires with red lights, alone and in twos and threes, in the void beside
its walkways and pads, on the first tile layer. They touch no floor, and
the scenery cut ([the generator](generator.md), `decor.c`) is theirs: but it
counts 44 pixels under every panel's lower edges as the floor's own, room
for the tall faces and legs of other areas, and Robot's faces are 17
pixels deep. A figure standing closer than that was cut in two, its lower
half refused as touching the floor's art. The area sets its own depth
(`scenery_reach`, 20 pixels: the faces and 3 more), and the cut takes 11
looks from its three maps where it took 3 (a robot and two wires): the
figures alone and in pairs, the wires in their groups. A layer sets 4 to
10 as it sets any scenery. The layers draw 47 to 52% of the three maps'
different tile pictures where they drew 46 to 49% (two seeds a layout). In
the game the figures glow as the maps' do: their colours are the palette
the area's own map cycles.

### Robot Control’s rows and springs

The same 3 by 4 figure stands at (27, 35), (31, 33) and (35, 31) in
Comp 1, in tiles from the top left. The Pavilion’s map also draws rows
along the other diagonal. Verified on the atlas originals. Once the cut
has the whole figures, `decor_learn_robot` looks for three or four
on the same map, a panel apart. It keeps their poses in order. Before setting
loose pieces a layer tries one of those rows as one of its pieces. Each
figure needs a clear tile around it on both planes and the floor two or
three tiles above its head or below its feet, on the same side for the
whole row.

A bulb on a spring shares its top two rows with the white platform’s
face. The floor pick could draw those rows alone. Comp 2 supplies four
whole examples, two tiles wide, at (101, 61), (59, 80), (88, 66) and
(64, 43). The first two run five tiles deep and the last two four.
The layer matches all four entries of a bulb already in the face,
including flips and palette, before finishing its spring. Three plain
stretches at (69, 76), (56, 81) and (68, 76) also take lights, matching
six entries including the row above. The seed picks one in four such
matches on average. Both planes under the light and the front plane
over the face must be empty. A flipped or coloured tile zero is still
empty. Where a lower walkway blocks a spring, a cap with a matching
plain face loses the bulb. This leaves the teal pads alone.

Compared with 310104159 over `atlas 11 30` (90 layers), matching the
four caps and their entire strips in the finished pictures found 721
caps missing their springs before and 1,356 whole lights with none of
those caps cut after. The number of rows of three or four matching
whole figures a panel apart went from zero to 79. The
[tile groups](../../devtools/map-use.md) matching the sources rose
from 90.39% to 90.88% on average. All 90 coordinate hashes stayed the
same. The break count is taken before scenery, so it cannot check a
spring. Checked both lengths in the running game.

Left as they are:

- **Figures and wires touching a walkway or an arm**, behind its upper
  edge or against its face, share a tile with its art and are refused by
  the scenery cut (a tile of the map holds both). The cut behind a floor
  (`behind_learn`) finds 7 looks, robots and wires behind one-wide
  walkways, and none fits a layer over three layers.
- **The fists past its arms' ends** (issue #505: a dead end's art, not a
  piece), the robot's door and its striped conveyor (a set piece), its
  pads' centrepieces and exit arrows (issue #505's kind 4).

## Mr. Weather Comp's clouds (`decor_learn_floating`; verified on the maps)

Mr. Weather Comp's four maps (0x83:0 to 2 and 0x85:2) set big white
clouds over its field and round it: squares 20 by 10 and 28 by 14 tiles,
a puff 12 by 7, and long ones bent like walkways, up to 104 tiles across,
some ending in a yellow-rimmed pad. They lie on the maps' second tile
layer (the two layers drawn apart: the field, its belts and its fans on
the first; the clouds, their pads, the escalator and a console on the
second), and most of them are no scenery but floor: the maps' heights
(section 1 of the coordinate data) put them at 64, and their walls
(section 0) ring them there, 1,114 wall cells at that height in Comp 1
and 1,612 in Comp 2 against the field's 394 and 404. Measured cloud by
cloud in the view of that height, 45 to 68% of a walkable cloud's pixels
lie on its floor's top. They are raised floor of another kind, reached by
the escalator (a conveyor) and the yellow pads, which issue #505 listed
as scenery: none is set, as floor of another kind is the layouts' matter
(issue #505's kinds 3 to 5, the owner's calls).

The rest float over the field, drawn over its floor with no height and
no walls of their own: the puff (the same tiles in Comp 2, Comp 3 and
0x85:2) and 0x85:2's two squares (145 and 148 tiles). Two clouds at 64
with a yellow pad (Comp 1's 28 by 14, 0x85:2's 32 by 17) are walled at
their pads alone. The scenery cut ([the generator](generator.md),
`decor.c`) reads a map's first layer alone where its background lies in
its own tiles (`bg_in_map`), and the side-piece cut asks for a group that
hangs off a floor, so neither took a cloud. Where an area's background is
its own tiles, the scenery cut now also reads its second layer
(`decor_learn_floating`): a whole group of its tiles, joined eight ways,
32 tiles a side at most and two panels' tops in pixels at least (2,048:
what is smaller marks the floor), nine tenths or more of whose pixels lie
over ground floor and at most 8 on the top of floor at any of the map's
raised heights. That takes the puff and the two squares, and refuses every
walkable cloud, each cloud with a pad (a warp's place, issue #505's kind
4), the escalator (its top pad) and the console (most of it off the
floor). Of the three other areas whose background is their own tiles,
the Undernet's maps gave one group (Undernet 1's warp hole in its frame,
on a crossing of four plates, 24 tiles) until the size was asked;
Undernet Zero's and the Nest's give none. They are set as any scenery is: in the void beside a layer's
floor, a tile clear of both layers' tiles and within three of the floor,
4 to 10 a layer, rather than over its floor as their maps draw them,
where they would cover the floor's art (a layer draws no clouds' shadows
on its panels, which the maps' first layer does).

## What BN4's countries set round their floors (none set; measured on the map and the atlas)

BN4's countries (their area's map 0x93:2, the one of the four looks it
learns; the atlas's `a18`) set one thing off their floor: a pair of
sockets, cyan half-discs in a green rim, joined by a blue cable. One
stands in front of a platform's lower edge (map pixels (800, 150) to
(870, 200)), the other behind another platform's upper edge ((985, 335)
to (1055, 375)), and the cable between them runs through the void along
the panels' two ways, 33 tiles one way and 6 the other, turning at
(1105, 318); along each run it is the same five tile pictures a row,
two tiles further on each row. The map holds that one pair. No cut
takes it (each cut switched on in the area's row, `.sides = 1 | 4`, and
what it refused printed; reverted):

- The cut behind a floor (first layer): the sockets and the cable touch
  the platforms' faces, and with them make one group of 1,695 tiles, far
  past its 24. Its other groups (2 to 45 tiles) are corners of faces with
  no floor straight below.
- The side cut (second layer): the map's second layer holds only its
  orange arrow conveyors (groups of 24 to 420 tiles: too large, over floor
  of another kind, or lying on the floor alone) and the green shading
  along some walkways' sides (7 to 69 tiles, over floor of another kind or
  not off the floor). It holds nothing that hangs off a floor.
- Scenery: none (the learn report's "0 pieces of scenery"). The sockets
  touch the rims, and the cable alone is 33 tiles across, past scenery's
  20.
- What stands under a raised floor: the map's floor is all at one height
  where it is not a stairway.

A layer could only set it as a set piece: two platforms whose edges face
each other across the void, a socket on each, and the cable drawn along
the void panels between them from its runs and its turn. That is a rule
of its own for one pair in one map; not built.

The rest of what its layers never draw is no side piece: the two exit
arrows, the pink warp hub, the arrow conveyors, the stairway's steps,
the cyan joints where a walkway meets a platform's rim, and the rims'
pieces at walkways' turns (floor art; issue #505's kinds 3 to 5).

## What SciLab Area sets round its floors (wire tufts in the rim)

BN5's SciLab Area draws each fork across three tiles in one row on the
first plane. At (664, 216) in the atlas's `src_b20_90_5.png` the outer
prongs (0x014) lead into the two tiles of green rim beside them (0x015
and 0x016). Counting the outer tile and its reflection on the 8-pixel grid
gives 18, 19 and 20 in rooms 4, 5 and 6. This counts the locator alone,
including places where the adjoining rim differs.

The ordinary cut behind a floor needs at least four loose tiles and
48 pixels of clearance. The fork has one loose tile and the next circuit
often runs close above. An earlier trial with 17 cuts including the rim
found a cyan lip in all 42 positions. Laying just the outer tile left
two stray prongs. Laying the whole fork on cyan cut through the lip.

`circuit.c` reads the straight run in room 5 (0x90:5) for all three
[leads](lead-map.md). On the source panel grid the green entry at
(-9, 3) follows cyan. (0, 3) and (-1, 3) alternate along the run.
(2, 3) and (5, -3) end the two phases against cyan. Cutting eight world
pixels before a panel boundary keeps the fork with its rim. The gap
between the wire and the rail belongs to the source tile. Keeping that
sample in its class lets the [floor check](floor-holes.md) recognise it.

A run needs at least two straight panels with walkway at both ends and
void on both sides. The pick keeps the corners, junctions and dock panels.
The strip and its reflection fit before stacking, only if the whole run
fits and the space behind each fork is clear. No coordinate changes.
In `a1:2`, layout 3 at depth 2 with seed 18458, all three leads now
show seven complete forks. The default lead went from 174 seams and
279 picture breaks to 164 and 154 with the same 137 panels and no holes.
Check run seed 3 with `--net-biome x1` for the two circuits passing
behind one another (issues #1169 and #1175).

## What Central Area sets round its floors (none set; measured on the maps and the atlas)

Central Area's two maps (0x90:0 and 0x90:1, the atlas's `0`) set nothing
on, beside, behind or under their floors that a layer can carry. Its
layers draw 65% and 48% of the maps' different tile pictures (two seeds a
layout), and what is left is floor or one of the kinds left to the owner:

- **Its second layer** holds the Net Dealer's capsule counter (Central
  Area 2), its pads' emblems and warp discs, a bench and one arm of a rail
  on Central Area 1's yellow plaza, and all of Central Area 2's overpass.
  Of these the side-piece cut takes the capsule alone (24 tiles: it grips
  its floor and hangs off it). Switched on for a probe, it set the capsule
  bare, no dealer behind it, on 7 of the atlas's 8 layers: a counter that
  means a shop, so the area stays out.
- **Behind its floors** the cut finds one look: a field's panel drawn
  darker where the overpass's shadow falls on it (Central Area 2), the
  field's own art. No layer set it.
- **Under its raised floors** nothing: the overpass and its raised field
  stand on no legs, and no free-standing piece is left for the scenery cut
  (none learned).
- **The plaza** by Central Area 1's exit to Central Area 2 is floor of
  another kind (yellow, sunken in its middle). Its rail, an L along its
  back edges (one arm on each tile layer), and its bench on a raised slab
  stand on it alone and go with it.
- **The rest is floor art**: where a one-wide catwalk meets a pad's rim
  (its lip with a pink stripe), a catwalk's end caps (a tile each), and
  the catwalks drawn again under the overpass.

The overpass (a raised walkway over the catwalks, its raised field and two
raised pads), the plaza, the warp discs and the two exit arrows are issue
#505's kinds 3 to 5, left to the owner; the overpass also crosses over
other floor, which no layer does ([what the layers take](../../devtools/map-use.md)).

## What BN5's Liberation boards set round their floors (drips set; measured on the maps and the atlas)

The nine maps a [dark layer](../../game/liberation/building/mission-look.md)
is drawn from (0x86:0 to 8, BN5's nine Liberation Missions; the atlas's
`a6` to `a14`) share one tile set, and their layers draw 29% to 66% of each
map's different tile pictures (two seeds a layout, `build.py atlas a6 2`
and on). What is left is floor, the kinds left to the owner, or three
families of things drawn into the floor's own tiles, which no cut of these
takes yet. Each map was looked over in the atlas's tinted copy and in a
mask of its two tile layers (a probe, 15 November 2026).

- **The second tile layer** holds the framed panels' coloured middles, on
  every board one group over the whole board (2,768 to 3,920 tiles), and on
  boards 1, 3 and 4 a warp hub's disc (32 tiles, on the floor alone). On a
  board BN5 shows its panel looks on that layer's background alone (BG2,
  [the ROM map](../../rom/liberation.md)), and a dark layer does the same:
  `clear_layer` (`src/director/liberation_look.c`) empties the map's
  second layer as the board starts. So nothing on it shows on a board,
  in BN5 or here, and the side-piece cut has nothing to take (the middles'
  group is far past its size, the disc lies on the floor alone).
- **Blobs on the floors' corners**: crimson slime on boards 7 to 9 and
  orange lava on board 6, draped over a floor's outer corner (its west or
  east) and down its face, some 3 by 4 tiles, about a dozen on boards 6
  and 7, twenty on board 8 and six on board 9 (counted by eye). They lie on
  the first layer, and the half over the corner is drawn into the corner's
  own rim and face tiles. The cut behind a floor takes the other half (5
  tiles; 1 look on board 6, 2 on board 7, switched on for the probe) and
  set it on none of the atlas's layers; set alone it would be half a blob
  cut at the rim.
- **Fins on the back rims**: small wedges a tile or two high where the
  panels' frames meet along a board's upper edges, on all nine, dozens a
  map, drawn into the rim's tiles.
- **Drips under the faces**: one-tile drips hanging from the lower faces'
  tips, on all nine, dozens a map, joined to the face they hang from.

These three are what the Judge Tree Comp's cut of what grows on a floor's
edge is for (PR #645): first-layer art past the floor's body in its own rim
and wall tiles, cut with the ring of floor tiles round it. The boards take
it since 30 November 2026 (`.sides = 64` on `LIB_MAP` in `src/core/rom.c`,
the nine boards' one macro). Measured with the atlas, two seeds a layout,
each board's 8 layers beside the same layers without it (`build.py atlas
a6 2` to `a14 2`, the pictures compared pixel by pixel):

- **Learned**: 25 to 56 looks a board, 330 in all (135 on a rim, 195 at a
  wall's foot).
- **Set**: the drips alone, one-tile tips hanging under a face as the maps
  hang them, 0 to 5 a layer (15 pixels each; 38 on the 72 layers). Board 7
  (`a12`) sets none.
- **Not set**: the blobs and the fins. A blob drapes over a floor's outer
  corner and down its face, and its tiles meet the corner's own as only its
  map's corner does; the fins sit where two panels' frames meet along a back
  rim, at joins a generated board lays otherwise. None passes the cut's
  checks (every panel it reaches as in its map, each edge tile meeting the
  layer's as the maps set them), so none is set half.
- **Breaks**: the same on every board (953 to 1,686 a board's 8 layers),
  none worse.

What a board's units stand on is untouched either way: anything of these
kinds lies on the first layer, under the panel looks, and changes no panel.
The rest of what the layers never draw is no thing: boards 1 to 4's
circuit walkways and hubs (floor of another kind, counted away from the
layer's floor), the warp hubs' discs, the exit arrows on all nine, board
5's zigzag walkway and board 2's raised hub (issue #505's kinds 3 to 5),
and the panels' middles, which the looks cover.

## What Undernet Zero sets round its floors (measured on the map and the atlas)

The first survey of Undernet Zero (0x95:1, the atlas's `6`) found its layers
drawing 57% of its map's different tile pictures (two seeds a layout,
386 of 673). The layers already had their fire bowls (above, Pieces
the game animates). Of the rest, what is no floor (its raised plateaus, their ramps and its two exit
arrows are issue #505's kinds, left to the owner) is small and drawn into
the floor's own first-layer tiles, so no cut here separates it:

- **Clamps on its plateaus' upper rims**, a pale clamp at every join of
  two panels along an upper edge (2 by 1 tiles, some 50 in the map).
  Layers then drew a plain stud at those joins.
- **Pins at its plateaus' left and right corners** (a tile each, some 40).
- **Two long spikes under each bridge segment**, hanging from one face (a
  tile wide, some 60 in the map). Layers then drew a row of short stubs under
  both faces of a bridge. The first survey estimated the spikes' depth
  at 27 pixels against 22 laid. The pixel test below measures from the
  calibrated floor edge. `tl_calibrate` counts only legs seen at least
  a quarter as often as the common face, and the spikes hang under
  bridges alone.
- **Bowls over a rim**: 16 tiles where a bowl and the rim behind it are
  drawn in one tile; a bowl set whole draws them where it stands so.

The cut behind a floor (`behind_learn`) finds nothing there: switched on
for a probe, the area's 13 looks were its bowls alone, as without it. The
clamps and pins are joined into the rim's tiles, which they share, so
neither it nor scenery takes them.

The spikes were tried as a cut of their own (15 November 2026): the
first-layer tiles under a floor past the laid depth, a tile to eight,
kept with the panel above them where it is a straight run one panel wide
(a bridge's), and set under a layer's bridge panel of the same
neighbourhood where the tile over each of their columns is the one the
map's root holds. It took 6 looks; on the atlas's layers the tips stood
under no root of theirs, since the layers lay their bridges' faces with
stubs, not the map's spike roots, and where an entry matched it was a
nearly empty tile, so they floated in the void a panel below the bridge.
Under a plateau's rims and corners (before the cut kept to bridges) they
hung red posts and broke the picture (21 to 36 breaks on one layer). It
was taken out.

### Keeping the bridges and rims whole (both BN6 Undernets, 13 December 2026)

The renderer keeps all three details in the floor tiles. The same
pixel limits apply when it learns the maps and when it picks a layer's
tiles. On 0x95:0 and 0x95:1, `tl_calibrate` places the floor three
pixels down from the panel grid. The clamps reach three pixels above
that floor. The corner pins fit inside the platform's diamond shifted
nine pixels out to either side and four down. `floor_below` allows
those pixels beside platform floor alone. The bridge spikes reach
18 pixels below the calibrated edge. With the usual three pixels of
slack that takes a reach of 15, where counting the common faces gave
10. The pick can now take a spike's root and tip from the same bridge.

In the [tile test](../../devtools/tile-test.md) over ten layers per area
(`build.py atlas 5,6 2`), breaks fell from 1,254 to 520 in the Undernet
and from 805 to 379 in Zero. All twenty
had fewer breaks and the same coordinate data, with no hole left.
The layers used 424 of Undernet 1's 745 different tile pictures
(previously 412) and 388 of Zero's 673 (previously 376). In the game
at seed 8, depth 8, the spikes hang from the striped planks beside
the arrival pad in the Undernet. In Zero the clamps follow both back
edges of the arrival platform and the pin projects from its right
corner.

## What BN5's ACDC Area sets round its floors (none set; measured on the maps and the atlas)

BN5's ACDC Area (its maps 0x90:0 and 0x90:1, ACDC Area 1 and 2, the
atlas's `a0`) sets one thing of these kinds round its floors: wire tufts,
a teal fork of a few pixels standing behind a blue walkway's upper edge,
some twenty in ACDC Area 1 and twice that in Area 2 (counted by eye). None
stands behind its green walkways or its cyan platforms. A tuft lies on the
first tile layer, as SciLab's do: two tiles of its own over the void, and
one or two of the walkway's rim with the fork drawn into them. None can
reach a layer:

- **Cut alone**, a tuft's own tiles are two where the cut behind a floor
  takes 4 at least; the cut weighs 12 groups in the two maps and keeps
  none: eight are entries that draw no pixel, four are the side faces
  under a walkway's lower edge (7 to 18 tiles).
- **Cut with its rim's tiles**, it could go down only where a layer draws
  the same plain rim, as SciLab's test asked. No tile a tuft is drawn into
  is such a rim: of the 377 tile pictures the atlas's eight layers (two
  seeds a layout) never draw in the two maps, 8 are a picture some layer
  draws with up to 20 pixels added over its empty ones, and all 8 are
  joins of a platform's rim to a walkway or an exit's end, none a tuft
  (compared pixel by pixel on the atlas's pictures). The layers lay the
  area's walkways in its green circuits' tiles, and a blue walkway's upper
  rim is tinted in both maps' pictures wherever a tuft stands.
- Set over a platform's or a green walkway's edge instead, a tuft would
  stand where neither map sets one.

So the tufts come with the blue walkway's own upper edge, which is the
floor's tiles' matter, not a piece's.

The rest of what its layers never draw (86 tile pictures beside the floor,
5 away from it, [what the layers take](../../devtools/map-use.md)) is no
side piece:

- **Floor art**: the blue walkways' upper rims and their comb and zigzag
  turns (`b19_90_1` at (600, 80)), and the crest where a green walkway
  bends (`b19_90_0` at (472, 96)).
- **On the floor alone**, its second layer's every group: the warp pads'
  centrepieces (three in each map; `b19_90_0` at (456, 192)), and in ACDC
  Area 2 a purple machine on a platform (`b19_90_1` at (760, 192), 24
  tiles), which the cut takes for a centrepiece (whether it blocks the way
  in BN5 was not checked).
- **The exit arrows** at the maps' edges (`b19_90_0` at (72, 200),
  `b19_90_1` at (272, 96) and (1088, 408)).

The area has no raised floor to cut under, and the scenery cut sets none
on its layers. The centrepieces, the machine and the arrows are issue
#505's kind 4, left to the owner.

## What Nebula Area sets round its floors (none set; measured on the maps and the atlas)

BN5's Nebula Area (its maps 0x90:13 and 0x90:14, Nebula Area 2 and 4, the
atlas's `a3`; [its tiles](nebula-tiles.md)) sets two things round its
floors, both magenta and dripping, and its layers draw both already:

- **Pods at its plates' corners**, a stone hanging under each of a 3x3
  plate's four corners. They lie on the first tile layer, drawn into the
  plate's corner and face tiles, which a layer lays with the plate.
- **Pools at its paths' dead ends**, a puddle over the last cobbles with
  drips over the path's end. First layer too, in the path's own tiles,
  which a layer lays where its path ends.

Seen on the atlas's layers (`build.py atlas a3 2`, eight layers): pods
under every plate's corners, pools at paths' ends, as the maps set them.
On the maps tinted where no layer draws a tile, neither is tinted.

No cut takes anything else. With the area's `sides` set to every cut
(0, 1, 2 and 7: beside a floor, under a raised floor, behind a floor on
the first layer and on the second), its two maps give no piece, and the
scenery cut sets none (probed 15 November 2026):

- Nebula Area 2's second layer holds one group, a crate dripping magenta
  on a plate's middle. It lies on the floor alone, so the side-piece cut
  takes it for a centrepiece.
- Nebula Area 4's second layer is its raised highway (height 32) with its
  ramps and its two raised plates, joined in one group of well over a
  thousand tiles, past the 160 the cuts take.
- Off its first layer's floor lie only the pods' and pools' drips under
  lower edges, drawn into the floor's own tiles. Nothing stands behind an
  upper edge.

What its layers never draw (182 of Nebula Area 2's 773 tile pictures and
595 of Nebula Area 4's 1194, [what the layers take](../../devtools/map-use.md)),
grouped tile by tile on the tinted maps:

| What | Where it stands | Size, how often | Taken |
| --- | --- | --- | --- |
| The raised highway, its ramps, two raised plates | Nebula Area 4's second layer, at height 32 | one group, 1,606 tiles of it left | no: raised floor and stairs, issue #505's kind 5 |
| The conveyor (`b22_90_14` at (864, 576)) | Nebula Area 4, on the ground | 152 tiles, once | no: kind 4 |
| Arrow panels on its paths | on the ground, six runs in Nebula Area 2 and two in Nebula Area 4 | 17 to 66 tiles a run | no: floor of another kind |
| A crate dripping magenta (`b22_90_13` at (528, 424)) | second layer, on a plate's middle alone; the plate's panel walkable in the map's walls | 28 tiles, once | no: a pad's centrepiece, kind 4 |
| Exit arrows (`b22_90_13` at (144, 112) and (560, 792); `b22_90_14` at (112, 128)) | at the maps' edges | 26 or 27 tiles each | no: kind 4 |
| Cobble variants beside the pools, the ramps' lower faces | first layer, the floor's own | 1 to 3 tiles | floor tiles the pick does not choose; the faces go with the ramps |

Whether BN5 makes the crate block the way with an object of its own was
not checked in the game. A Glitch layer's flip into Nebula Area draws what
it drew before: its `Learned` holds no piece.

## BN5's Undernet's skull totems (scenery; verified in the ROM, the atlas and the game)

BN5's Undernet (its maps 0x90:11 and 0x90:12, BN5's Undernet 2 and 3;
the atlas's `a5`) sets one thing round its floors that its layers did not
draw: skull totems, a skull on a plinth, 4 by 5 tiles (17 drawn), in the
void beside its walkways and plates, mostly behind their upper edges, a
few in front of their lower ones, 11 in Undernet 2 and 14 in Undernet 3
(and 8 in Undernet 1, which the area does not learn). Issue #505 took them
for dark figures standing where the area's statues stand, set as objects
(`LOOK_STATUE`). They are not: they lie on the first tile layer, in palette
bank 12, and the statue a layer sets is BN6's own sprite, another thing.

They looked like figures because the maps store bank 12 black: BN5's
palette script for these two maps fills it as the map runs (its first
frame the whole bank; [the ROM map](../../rom/graphics.md), Net maps'
backdrops and animations), so the atlas's pictures drew each totem as a
black silhouette. There are two looks, each also mirrored: one whose eyes
are colour 14, which the script flashes red and lets fade every 360
frames, and one whose eyes are colour 15, which it flashes teal 160 frames
after the red has faded. Both maps hold both looks.

They touch no floor, so they are [the generator](generator.md)'s scenery
(`decor.c`), but the cut refused them: a tile of one colour is filler to
it, and a totem's middle tiles are one colour (black) where the bank is
stored blank, so the totem was cut in two and its rim refused as touching
other art. A tile of one colour is no filler where its bank is stored
blank, one colour throughout (`blank_bank`): its colours come as the map
runs. Over every area's maps only these two have such tiles (bank 12,
probed over the whole atlas), so no other area's scenery changed. The cut
takes the 4 looks, Undernet 2's (Undernet 3's are the same), and a layer
sets them as any scenery: 4 to 10 pieces a layer, each look twice at
most, in the void within three tiles of the floor (5 to 8 a layer over
the atlas's ten, `build.py atlas a5 2`). The layers draw 82% of Undernet
2's different tile pictures where they drew 78%, and 75% of Undernet 3's
where they drew 69% ([what the layers take](../../devtools/map-use.md)).

A layer of the area runs the map's own animations
([the ROM map](../../rom/graphics.md)): its totems take their colours and
their eyes flash as in BN5 (captured, below). They lie on the first layer,
behind MegaMan wherever he stands, as in the maps, which hold no layer
priorities for them: he passes in front of a totem behind a walkway's
upper edge, and one in front of a walkway's lower edge stands below his
feet. A Glitch flip into the area sets them too (`pick_map`), in the
colours of its palette scripts' first frames
([the Glitch layer](../../game/glitch-layer.md); captured), their eyes
still: a flip runs none of the look's scripts.

What else the layers never draw in its two maps is of the kinds left to
the owner or no piece: its exit arrows, the stone stairs (issue #505's
kind 5), the warp pool's octagon on a plate (a warp's centrepiece), its
magenta arrow panels (floor of another kind), and the joints of its
plates and cobbled paths and the plates' crosses round their emblems
(floor tiles the pick does not choose).

## What the Graveyard sets round its floors (none; measured on the map and the atlas)

The Graveyard has one map, Graveyard 2 (0x96:1, the atlas's `4`): its
group's 0x96:0 and 0x96:2 are empty placeholders
([BN4's ROM](../../rom/bn4.md), Net maps in 256 colours), and the atlas
measures the one. Its second tile layer holds only the slats of its three
ramps ([Net maps](../../rom/net-maps.md), Floor emblems), so nothing there
grips, hangs under or stands behind a floor. Every rule this page has was
run on it (15 November 2026: the atlas over the Graveyard, two seeds a
layout, eight layers, with every cut switched on and each learned look
printed):

- the side-piece cut, with what stands under a lower edge (bit 3) and the
  second layer's cut behind an upper edge (bit 7), takes nothing;
- the scenery cut, the floor's faces taken 44 and 12 pixels deep (its
  faces are 9), takes nothing;
- at its raised floor (64), the cut under a floor takes two strips of 4
  tiles of a raised slab's own floor, one across a cross, and the cut
  behind a floor a 12-tile stretch of a raised slab's upper rim with two of
  its clips. None is a thing, and none goes down on any of the eight
  layers.

What the layers never draw (334 of its 631 tile pictures,
[what the layers take](../../devtools/map-use.md), with the ramps
[Heights](heights.md) lays) is floor and the kinds left to the owner
(issue #505's 3 to 5):

- **Floor art**: the caps of the clips at the panels' joins along the
  slabs' upper rims, in the variants no layer's rim needs (`b04_96_1` at
  (812, 350)); the lip under a hole's lower corner (at (720, 498)).
- **Raised floor and its ramps**: the pale slabs 64 above the ground, and
  the parts of the striped ramps with magenta discs that climb to them (at
  (760, 200)) a layer's ramps do not draw (kind 5).
- **The grooved grey bridges** between the link pads (at (400, 820)).
- **An exit's arrow** (at (1120, 850), kind 4).

Its gravestones and its monument are map objects a layer sets as such
([Props](props.md)), not tiles of its map.

## What BN4's Town Area sets round its floors (nothing; measured on the maps and the atlas)

BN4's Town Area (the atlas's `a16`) learns from Town Area 3 (0x91:2), its
squares alone (`TILES_PADS_ALONE`), and Town Area 1 (0x91:0), its
walkways. Neither map sets a thing on, beside, behind or under its floors
that a layer could carry. Its layers draw 26% of Town Area 3's 680
different tile pictures and 58% of Town Area 1's 498 (two seeds, six
layers); what they leave, looked at group by group on the tinted maps and
cut by every rule on this page in turn (switched on for the area, what
each took printed, taken back; 15 November 2026):

- **No cut takes anything.** The side cut (with and without the one under
  a lower edge), the cuts under a raised floor, behind a floor on either
  layer and in a walled hole, and scenery, also at a face's depth
  (`scenery_reach` 16): each took 0 pieces (the learn report's 0 side
  pieces, 0 pieces of scenery, no hole). Nothing in either map grips a
  rim, stands behind or under an edge, or stands clear of the floor's art.
- **Town Area 1's second tile layer** holds two things, joined: the ring
  of its warp hub (at (400, 305) in the atlas's picture) and the large exit
  arrow running from it to the map's upper edge (to (415, 60)), 280 tiles
  together: a warp's centrepiece and an exit arrow, issue #505's kind 4.
  Its yellow roads (lending no tiles), their stripes (11 tiles each,
  seven) and their arrow heads at (290, 190) and (790, 630) are roads and
  exit arrows. The rest is scraps of 1 to 4 tiles: the outer rims of its
  round pads' far ends and of a walkway's rounded corners, floor art the
  pick does not choose.
- **Town Area 3** sets its upper level on its second layer (1,704 of the
  2,493 tiles of one group with the level below): white walkways, the
  yellow road over the large square, two round hubs, the ramp down. They
  are left out on purpose (Town Area 3 lends its squares alone). On the
  middle hub stands a red half-dome on the second layer, at (690, 315): a
  hub's centrepiece, on the floor alone. Under the upper level, on the
  first layer, a thin rail runs through the void between two round hubs of
  the lowest level, half-discs half hidden under the two small squares (at
  (260, 235) and (855, 530)), about 75 tiles across: part of the lower
  level a layer has none of, touching floor at both ends. The large
  square's slab faces (182 tiles) are its pad's own faces.

The two maps the area does not learn from, Town Area 2 and 4 (0x91:1 and
0x91:3, drawn with `--atlas DIR:x1` and looked over, not cut), show the
same kinds and nothing else: hubs with centrepieces, exit arrows, a yellow
road, stairs, Town Area 4's arrow conveyors, and in Town Area 2 the same
rail between two half-discs by its road's ends. A `side_maps` entry would
likely bring nothing either.

## What Green Area sets round its floors (none set; measured on the maps and the atlas)

Green Area's layers learn from Green Area 1 (0x92:0, the atlas's `3`);
Green Area 2 (0x92:1) lends its arrow panels and its NetCafe desk alone.
Neither map sets a thing on, beside, behind or under its floors that its
layers lack. Their own things are on them already: the potted bushes in
the gaps between planks (set by their own rule, [Props](props.md), Green's
potted bushes), the blue-framed red plates on the raised grass, and the
trees and signs, which are map objects, not tiles.

Every cut this page has was switched on for Green Area for a probe and
each group it weighed was printed (15 November 2026, the atlas's two seeds
a layout): the side-piece cut, what stands under a raised floor (the
grass and the pads, at 32) and what stands behind a floor, at the ground
and at 32. None kept a piece. Green Area 1's second layer holds 23 groups:

- **Its potted bushes**, alone or several joined (14 to 56 tiles, 9
  groups), all over the void: they touch no floor, so they are no side
  piece.
- **The blue-framed plates** on the raised grass (28 tiles, six; a
  seventh joined with the field's front corner, 84) and **its two warp
  discs** there (28 each): on floor of another height.
- **An arrow panel's frame** (65 tiles; a second, 25 tiles, lies mostly
  on its floor): refused as its lane's.
- **The centrepiece of the Navi's pad** (28 tiles), on that pad alone.
- **The stairs** from the grass down to the planks (68 and 137 tiles),
  which a layer lays with its raised floor ([Heights](heights.md)).

Nothing stands under the grass or the pads: their side faces are 9 pixels
deep with green and violet tabs drawn into them, and the void below is
empty. Nothing stands behind an upper edge either, and the scenery cut
finds no piece (0 learned).

Green Area 2 was probed the same way, learned beside Green Area 1 for
the probe (as one of the area's `more` maps, which it is not today).
The cuts keep four looks there, none a thing to set:

- **The NetCafe desk** on its purple deck (`b03_92_1` at (128, 200), 32
  tiles), taken by the side-piece cut: it grips the deck and hangs off
  it. It is the Net Dealer's counter, which the area's layers already set
  where a dealer stands (`net_area.counter`, [Props](props.md)); set bare
  by this cut it would be a shop with no one behind it, as Central's
  capsule would.
- **Two scraps of a potted bush** (7 tiles each, at (816, 280) and at
  (944, 344)), cut behind a plank's upper edge where a stair's foot
  splits the bush's tiles from the rest of it.
- **A raised grass field's corner** (16 tiles, at (368, 520)), drawn
  behind the planks in front of it: floor of another height.

The rest of Green Area 2 is what Green Area 1 has, and its own kinds: a
second potted-bush row, stairs up to four raised pads, its raised purple
deck, arrow panels on its grass and an exit arrow. Its nineteen
cybertrees and the giant one are map objects.

What the layers never draw of Green Area 1 (624 of its 937 tile pictures,
[what the layers take](../../devtools/map-use.md)) lies in nine groups and
some thirty lone tiles, none a thing to set:

- **The three 3x3 pads** at its corners (`b03_92_0` at (64, 448), at
  (832, 64), at (992, 528)), raised, about 220 tiles each: pads of a
  look of their own, which stand raised on the originals and are not cut
  ([Props](props.md)).
- **The two exit arrows** (`b03_92_0` at (424, 736), at (1152, 240)), kind 4.
- **The two arrow panels** on the planks (at (896, 288), at (896, 352)):
  floor of another kind ([Arrow lanes](arrow-lanes.md)), set with a lane
  where a layer has one.
- **The two warp discs** on the raised grass (at (680, 240), at (168,
  368)), kind 4.
- **Lone tiles at the planks' free ends** (some 28, e.g. at (1272, 528)),
  and two at the stairs' feet: floor art. A layer's planks end free in
  the same rounded look (seen in the atlas's pictures), drawn from other
  tiles of the map's ends; these are the variants no layer's end happened
  to take.

## What Sky Area sets round its floors (none set; measured on the maps and the atlas)

Sky Area's two maps the layers learn from (0x94:0 and 0x94:1, Sky Area 1
and 2, the atlas's `2`) set no thing beside, under or behind their floors,
and nothing stands in the sky around them. They were looked over on 15
November 2026 in three pictures each: the atlas's tinted map (`build.py
atlas 2 2`, `lent_b02_*`), the same map with the tiles no layer draws
coloured by where they lie (`lent.c`'s places), and the map's second tile
layer alone.

| What | Where it stands | Size, how often | Taken |
| --- | --- | --- | --- |
| The white fields at a height, their side faces | raised floor | most of Sky Area 2's upper half, Sky Area 1's top field | no: raised floor, the heights' ([Heights](heights.md)) |
| The raised cyan walkways and the lavender road, the posts along their edges | raised floor, on the second layer where they cross the ground | Sky Area 1's road, Sky Area 2's two | no: roads at a height |
| The round pods with four arms, Sky Area 2's raised hub | second layer, over the ground | five in Sky Area 1, one in Sky Area 2 | no: pads of another look |
| The stairs | second layer, between the ground, the fields and the pods | joined to the pods and roads they meet, 68 to 811 tiles a group | no: stairs, learned already |
| The dark patterned panels at the fields' edges | the ground floor | a few at each field's upper edge | no: floor of another kind |
| The exit arrows, the roads to them | at the maps' edges | two in Sky Area 1, three in Sky Area 2 | no: kind 4 |
| The arrow lanes' panels in green frames | second layer, on raised floor, Sky Area 2 | 24 tiles each, three | no: [arrow lanes](arrow-lanes.md) |
| The cross-shaped pad, the green-framed marks, the hub's emblem | second layer, on the floor alone, Sky Area 2 (`b02_94_1` at (384, 760), at (384, 88), at (608, 296)) | 28 tiles each; one, three, one | no: kind 4 |
| The gem on a pod | Sky Area 1's right pod | one | a teleport's ([Teleports](teleports.md)) |
| A long bar along the raised field's upper edge, a block on that field, a short bar on a pod | second layer, on the floor alone, Sky Area 1 (`b02_94_0` at (744, 120), at (832, 200), at (136, 312)) | 30, 23 and 24 tiles there, once each | no: on the floor, as a centrepiece is; what they are in the game was not looked into |

Nothing hangs under the raised floors or the pods: their faces end at
their rims, with no legs or pillars. The scenery cut sets none on the
atlas's layers (`scenery 0` on all eight).

Every rule this page has was run on Sky's maps together (15 November
2026, on `dev` after the heights came in): the side-piece cut, with what
stands under a lower edge too, over its own two maps and Sky Area 3's
(0x94:2); the cuts under and behind a floor, at the ground and at each
raised floor's height; and the cut in a walled hole. They keep two looks.
The cut behind a floor takes 23 tiles of a pod's arm, seen at a field's
level, and sets them in the void behind a field's upper edge on 2 of the
atlas's 8 layers: a scrap of raised floor, no thing. The other look fits
no layer, and the hole cut finds no hole. Sky takes none.

## What stands behind a raised floor on both layers (`stands_learn`; verified on the maps)

Aquarium Comp's maps set big glass tanks in a row beside the road of
stepping stones that leads to their exit: 4 in Aquarium Comp 3 (0x81:2), 3
in each of the other three (0x81:0, 0x81:1, 0x85:0), each standing in the
void behind an orange landing two panels wide on the road, at height 16.
A tank is the second layer's (its frame and front glass) with the first
layer's showing through it (its back panes), about 18 tiles square, and
the tile test's tinted maps showed none of it in a layer
([what the layers take from a map](../../devtools/map-use.md)). Neither
rule above takes it: the side pieces' cut is made on the ground alone, a
piece behind a floor is the first layer's or, on the second
(`sides_learn_behind`), touches none of the floor's top where a tank's
foot stands on it, and a row's tanks join into one group of 511 to 676
tiles, each in front of the last.

They are cut in the views of their heights, as the pillars are. A group of
the second layer is a row of copies where a third of its tiles or more
hold the same entry a step on (the tanks: 12 tiles across and 6 down, 683
of the row's tiles repeating, 53 not, where one tank stands over the
last); the front copy is the tiles with no copy a step on, the largest lot
of them joined, and the one whole tank (181 tiles). The map draws two
tanks in one tile where one stands over the other, so each tile of the
piece is read from the copy that shows it whole: the front one, but where
the tank behind it reaches into it, the back one, which nothing stands
over. With it go the first layer's tiles off the floor between its ends
in each row, its back panes (215 tiles in all). It is such a piece where
some of it lies on that floor (its foot), seven tenths or more off it, a
floor straight below its bottom row and none above its top. Two looks,
one a row facing each way (0x81:2's and 0x81:1's are the same).

A layer sets one in the stretches that take what stands behind a floor,
on a free panel whose panels it draws over are what they are in its map:
floor under its foot, the void behind it. The nine panels round it are not
held to the map's, as they are for a smaller piece: a tank reaches past
them, and its landing's road beside it is floor no layer draws. It goes on
both layers whole, over nothing but where its map draws its foot over the
landing; there it goes over the layer's floor, which runs on under it as
the landing does. Those tiles' edges are no strips any map shows (blue
floor under a foot the maps stand on orange) and the
[tile test](../../devtools/tile-test.md) leaves them out of its breaks, as
it leaves out a pad's (`NETMAP_PASTED_FOOT`): one tank added 10 breaks to
a layer of 82, and looked over at 4x its foot meets the floor's rim as on
its landing. 0 or 1 a layer in the atlas's four. Nothing about walking
changes: its panels are void. A tank holds no layer priorities, so a
[Glitch layer](../../game/glitch-layer.md)'s flip, which swaps tiles and colours
alone, draws it as a layer of its own area does.

Aquarium Comp 3's whale-topped console stands the same way on a raised
platform's corner, a panel its walls close, and is cut too (69 tiles), but
it fits only where a layer's floor has the same notch, which none of the
atlas's showed. Comp 2's (0x85:0) plain console is not reached: the 24
looks a book takes of a floor's sides, under or behind it (sides.c's
`LOOKS`) are the pillars' before that map.

## Not built

- **The first tile layer's other pieces.** Robot Control's pipes ending in
  red fists (above) lie on the first layer, beside or under the floor
  (probed on the maps). The Judge Tree's planters and BN5's Undernet's dark
  figures, counted here too, are set now, and Nebula Area's dripping pods
  are drawn with its plates (above).
  (The Nest's and Mr. Weather's were counted here as well; theirs lie on
  the second layer, above.) Scenery refuses a
  piece that touches other art; the rule for these is theirs to get.
- **Aquarium Comp's road and landings.** The tanks' road of stepping
  stones (fish-shaped plates on pink planks), its orange landings and its
  exit arrow are floor of another kind and a road, its stairs rising 16
  (half a panel) to the pads and platforms are stairs, and its pads' red
  marks are an exit's centrepiece: the owner's calls (issue #505).
- **The survey's kinds 4 and 5**, closed with issue #505 (30 November
  2026), each where it already stands or why it does not:
  - *Exit arrows at a map's edge* mark a walkway that leaves the map by
    walking off it. A layer is left by its exit pad, BN6's own warp, and
    never off an edge, so an edge arrow on a layer would point where
    nothing leads: not set, by the owner's rule for the pads'
    centrepieces (a piece that means something stands only where it is
    true; [Props](props.md), Pads' centrepieces).
  - *Pads' centrepieces and warp discs* are set on warps only
    ([Props](props.md)); a hub's centrepiece that marks no warp is that
    page's Next.
  - *Conveyors with art of their own* are the [arrow lanes](arrow-lanes.md),
    each area's own arrow panel where a lane carries MegaMan. BN4's
    arrow roads are plain floor in its maps' data, drawn as
    [roads](roads.md). Mr. Weather's escalator is BN6's ride onto its
    clouds at 64, which a layer climbs by the area's ladders instead.
  - *Stairs and ramps* are learned in twelve areas, Green's, Sky's and
    BN5's Undernet's among them, and set where a layer raises floor
    ([Heights](heights.md)). The Aquarium's ladders into the water rise
    16, half a panel, which no layer's floor does (Heights, what a layer
    learns).
