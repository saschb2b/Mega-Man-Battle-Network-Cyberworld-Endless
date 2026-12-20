---
type: Design
title: "The generator"
description: "The layer generator's rules, measured from BN6's maps: a cap on the way's one-wide walkways (`net_way.c`), each area's layouts (`net_layouts.c`), the guardian's arena, walkway joins, tile picking and the floor legalizer (`legal.c`)."
tags: [world, level-design]
sources:
  - id: hub-walks
    resource: "Atlas a4:10 and a1:10 at 78ea0e5 (Team Colonel USA), b151d05b1 and a32a201a3 (Double Team DS USA), 20 December 2026"
    title: "Arrival to goal and dealer walks after floor fitting"
generated: { by: codex/gpt-6.3-astra, at: 2026-12-20T18:57:28Z }
---

# The generator

## Navigation

MegaMan walks as in BN6, and always will ([Fidelity](../../game/fidelity.md)): a one-wide
walkway is entered only from its own lane, and a direction held into its
mouth half a panel off that lane stops him at the edge. In Capcom's hand
made maps that costs little; in generated ones, with every room joined by
one-wide walkways and each layer new, a playtester spent a third of his
inputs lining up (sessions 55 to 58). So the maps carry the navigation:
how many mouths a platform has, where they sit, and whether a way through
keeps its lane are the generator's rules, measured from the originals.

Measured on the floor the walls give (14 of BN6's net maps against 58
generated layers; a walkway stepping corner to corner across the screen
counts as one, as MegaMan walks it with one direction):

| | Capcom's | Generated, before |
| --- | --- | --- |
| Mouths per 100 floor panels | 10.0 | 5.1 |
| One-wide walkways that are dead-end spurs, per map | 12.5 | 0.9 |
| One-wide links between the two farthest big platforms (12 panels or more) | 1.2 | 1.9, up to 4 |

Capcom's maps have twice the mouths, but seven in ten of their one-wide
walkways are spurs off the way (pads, comb teeth, stubs), and their way
across runs over wide floor: Central's fields and Seaside's, Sky's rings;
the Undernet crosses one bridge between plateaus, the Graveyard three
ramps. A cap on mouths would be wrong; the rule caps the way:

- **The way crosses few one-wide walkways.** From the arrival to the
  guardian's antechamber or the exit, the way crosses at most its area's
  count of one-wide walkways between big platforms, as its originals do
  (`net_way.c`, `way_cap`): one in Central, Seaside, Sky, Green, the
  Undernet, the Secret Area and most comps and homepages, two in the
  Nest and Robot Control, three in the Graveyard and the Judge Tree's
  catwalks. A pad's spur does not count: it leaves from the middle of
  the pad's side, where MegaMan stands already.
- **Past it, the way widens.** Its walkways become two panels wide,
  the shortest first (the long bridges are an area's own), where the new
  side touches nothing but the walkway and its two platforms and meets
  both whole; the floor draws them in the platforms' floor, a wide way.
  The guardian's own bridge stays one panel wide: his gate. The
  legalizer reads the layer as before.
- Over the tests' 1140 layers, the way's one-wide walkways between big
  platforms fell from 1.65 to 0.86 on average, and those past their
  area's count from 573 to 32 (`test_way_links` holds each area to 90%);
  the tile test's seams fell from 63.0 to 61.7 per hundred panels.
- **Every one-wide walkway on the way counts too** (3 October 2026). The
  cap above counts walkways between big platforms; a playtester lines up
  at every mouth (session 59: three on one of Central's layers). Counted
  the same way on BN6's own maps (`--nav-study`, `src/dev/navstudy.c`:
  the floor their walls give, a panel at a time, and the walkways the
  walk between a map's two farthest panels crosses, of any platforms),
  and on the layers over their way across:

  | Area | BN6's maps | Layers, before | Layers, now |
  | --- | --- | --- | --- |
  | Central | 3.3 (2, 6, 2) | 2.8 | 2.6 |
  | Seaside | 1.0 (0, 3, 0) | 3.8 | 1.8 |
  | Sky | 3.7 | 2.7 | 2.2 |
  | Green | 1.5 (2, 1) | 4.3 | 2.6 |
  | Undernet | 2.3 | 2.7 | 2.3 |
  | Secret Area | 1.0 | 3.3 | 1.8 |
  | Nest (Underground) | 3.0 | 4.2 | 3.7 |
  | Mr. Weather Comp | 0.7 | 2.5 | 1.6 |

  So past its originals' count (`narrow_cap`: Central 3, Seaside 1, Sky
  4, Green 2, the Undernet 2, the Secret Area 1, the Nest 3, Robot
  Control 3, the Aquarium 3, the Judge Tree 4, Mr. Weather 1, CopyBot's
  3), the way's walkways widen as above, before those between big
  platforms (one widened joins its platforms into a bigger one). Central's
  layers cross fewer than BN6's Central maps already: its glass bridges
  are its own. The Graveyard's slabs cross eight: it keeps the cap
  between big platforms alone. `test_way_links` holds each area to its
  count on eight ways in ten.
- **The comps and homepages cross one** (15 November 2026). Their
  originals are single small rooms: RoboDog's comp and the Lab's cross
  0.19 one-wide walkways a map over sixteen maps each, the homepages one
  (`--atlas nav`). They were held to no count, and their layers crossed
  the most of any area, RoboDog's 3.1 on the way. A playtester stopped
  at their mouths for about 25 calls (session 76): a turn off a
  platform's middle into a walkway on its side, where no edge stops
  MegaMan on its line, and a walkway stepping one panel aside, whose
  second corner he left before its wall. At each stop the arrow showed
  the single direction that freed him; the walk is BN6's. So they are
  held to one (`narrow_cap`), the fewest a way may cross, and the way's
  others widen as above. Over sixty layers of RoboDog's comp
  (`test_way_shapes`), the way's turns into a walkway on wide floor fell
  from 25 to 14 and its one-panel jogs from 3 to 1.
- **The guardian's gate meets the way on its line** (15 November 2026).
  The bridge to the guardian's arena, one panel wide by design, left the
  middle of the antechamber's side; where the way ran along that side,
  MegaMan walked past its mouth or stood beside it holding the bridge's
  way. Two playtesters of session 77 spent six and four calls so, in
  RoboDog's comp and at Green's homepage, the arrow showing the turn each
  time. A turn into a one-wide walkway is lined up for him where the walk
  runs straight on into it, or where the side it runs along ends at the
  mouth, its edge stopping him on the bridge's line, as a corner of
  Capcom's platforms does. The gate now leaves from such a place on the
  side, the one nearest its middle, wherever a side the arena fits off
  has one and the layer still fits the map (`net_arena.c`, `gate_start`),
  and from the middle as before where none does. Over the tests' layers
  (`test_way_shapes`), the ways turning into the gate off its line fell
  from 84 of BN6's 1140 to 14, and from 35 of the other games' 660 to 8;
  the turns into a walkway on wide floor from 233 to 170 and from 157 to
  131. Where the playtesters left the way's line themselves (after a
  dealer's talk, or along the side past the arrow's turn), BN6's walk
  still asks them to line up.
- **No pit between walkways** (15 November 2026). Walkways and platforms
  meeting round a single void panel left a pit, floor on its four sides
  and void on a corner, that the art draws as a walkway cut in half and
  BN6's walls keep MegaMan off; the walk went round it in a jog, where the
  same playtester stood still beside one. No original map has one; the
  holes punched in the Graveyard's slabs and Green's fields keep their
  corners floor. Such pits are filled once the way is widened
  (`fill_pits`): over the tests' 300 layers, 19 in 18 layers before, none
  between walkways now (`test_way_shapes` holds it), 5 left inside the
  fields of guardians' layers.
- **A walkway the way enters only from its line widens first** (15
  November 2026). Four playtesters stopped at walkway mouths in every
  kind of area (session 78), the walkway's own direction and the arrow's
  first one doing nothing until a straight direction held lined MegaMan
  up. Replayed, the stops sorted so: on the way, a walkway stepping one
  panel aside at its mouth (Seaside's arrival), or turned into off a
  platform's side; off it, the guardian's gate at the antechamber's
  corner after a talk to the dealer or the heal in its middle (BN4's
  ACDC and Town Areas, the Lab's comp), a Mystery Data's spur off the
  middle of a side (BN5's ACDC Area), a junction after a talk (Central).
  The gate at a corner is the friendliest one-wide mouth there is: the
  straight direction towards that corner slides him along the edges and
  in from anywhere in the room, and the arrow shows it; the stops off
  the way are BN6's walk, as in Capcom's maps. On the way, the walkways
  entered by a turn on wide floor that goes on past it, a turn within
  their first two panels or a one-panel step aside now widen to two
  panels before any other, whatever the area's cap (`net_way.c`,
  `widen_lined`): a band's width or the floor's edge takes him in. Over
  the tests' layers (`test_way_shapes`), such entries fell from 211 to
  77 in the plain areas, 118 to 58 in the comps, 40 to 9 at the
  homepages and 277 to 135 in the other games' areas (BN5's End Area and
  BN4's Town Area keep their one-wide way); the turns into a walkway on
  wide floor from 170 to 80, the jogs from 49 to 20, the short legs from
  150 to 44, and the ways past their area's count from 63 of 1140 to
  50.
  The Seaside arrival's step aside was no generator's: it widened that
  walkway, and the legalizer, keeping only what Seaside's tiles show,
  wore it back into the step, as it wore the other games' areas' ways
  before their floor was kept (below). So the way's floor is kept in
  BN6's own areas too (`layer_way_floor`, `netmap.c`). On the floor as
  built (the atlas, four seeds of every area's layouts, 556 layers), the
  lineups on the walks to the goal and the dealers fell from 279 to 215
  in the plain areas, 263 to 231 in the comps, 151 to 98 at the
  homepages and 835 to 799 in the other games' areas, the junctions from
  145 to 96, 169 to 149, 13 to 9 and 349 to 337; the widening alone,
  worn by the legalizer, had left Seaside's at 37 of 37 and raised the
  comps' to 276. The tiles' breaks fell from 58.7 to 57.1 a hundred
  panels in the plain areas and 2.4 to 1.9 at the homepages and rose
  from 79.8 to 84.2 in the comps (CopyBot's and the Aquarium's), the
  seams fell in every kind, and the panels not drawn exactly moved by
  less than one a hundred.
- **The other games' areas keep the way they were given** (15 November
  2026). BN4's and BN5's areas are laid out as the BN6 area each is like
  (`NetAreaDef.like`) and drawn in their own art, and playtesters stalled
  there as at the comps (session 76): BN4's ACDC Area's squares "only let
  you out at certain corners", a road leaving a square's side and turning
  after two panels, a knot of one-wide junctions; stops in BN5's Oran
  Area. Counted on their own maps (`--atlas nav`, [Nav
  study](../../devtools/nav-study.md)), several cross fewer one-wide
  walkways than the area they are like lets their layers: BN4's ACDC
  Area 2.3 and BN5's 1.5 against Central's 3, BN5's SciLab 2.0 and BN4's
  countries 2 against Sky's 4, BN4's Park 1 against Green's 2, BN4's
  Undernet none against the Undernet's 2, Nebula 3.5 where the Graveyard
  counts none. Those are held to their own count, at least one
  (`NetAreaDef.narrows`, `LayerKit.narrows`), and the way's walkways past
  it widen as above; Oran (6.5) and BN5's Undernet (7) cross more than
  their BN6 area's cap and keep it, BN5's End Area and BN4's Town Area
  keep their one-wide way. Over sixty layers of each (`test_way_shapes`,
  which reads their settings without the ROMs), the ways past their
  originals' count fell from 194 of 540 to 28.
  That reached the generator's floor and hardly the player's. Their art
  draws walkways one panel wide, and the legalizer, keeping only what an
  area's tiles show, wore the widened walkways back to one wide, stepped
  them aside and cut their mouths off a junction's line: over 192 layers
  of seven of them, the way on the floor as built turned at a junction
  91 times to the generator's 34, stepped aside a panel 54 times to its
  14, and had 573 mouths to its 401. So
  in another game's area the way's floor is kept as generated: its panels
  and the floor beside them are locked (`layer_way_floor`, `netmap.c`), the
  legalizer free to add floor round them; a mission's dark board is left
  as it was. Over 72 layers of seven of those areas (the atlas, three
  seeds a layout), the panels on the walks where MegaMan must stop on one
  exact panel fell from 291 to 141 and the junctions from 187 to 79; the
  tiles' breaks rose from 157.5 to 160.0 a hundred panels, their seams
  fell from 90.5 to 83.9.
- **Rungs meet a field square on** (issue #98). A comb's rung back to a
  ragged field that met its edge on a tab beside a bite was a mouth two
  panels wide on one side, the field going on past it, where the arrow's
  way held walked MegaMan over the lane (`test_arrow_mouths`, a Seaside
  layer); the panels beside a rung's landing are filled, so the edge runs
  straight past it. Seaside's ways past its count fell from 12 of the
  test's 60 to 8.
- **Art that draws one-wide floor alone keeps it** (issue #164). BN5's
  End Area is laid out as Seaside, but its maps (End Area 1 to 3, the
  atlas's `src_b21_*` views) draw no floor two panels wide but their grey
  pads: one-wide yellow roads, rings round posts, pads. Seaside's cap of
  one widened nearly every walkway on the way, and its fields were
  ragged; the legalizer, keeping only what End Area's tiles show, wore
  both into rings and stubs, a junction at every other panel, 45 cells
  changed a layer. A persona spent 35 of 134 calls there (session 75):
  junction stubs and corners that took a turn only on their exact panel,
  a 2 x 2 pocket, a dealer at the end of a road beside the one he stood
  on. Such an area (`TILES_ONE_WIDE`) draws every room as its pads, the
  signature and the arena among them, and keeps the way's walkways one
  wide (`LayerKit.one_wide`): its rooms stay whole grey plazas in yellow
  rims, its roads its own, its dealers on them. Over 36 layers (`build.py atlas a2 12`), the
  walkways' junctions on the walks to the exit and the dealers fell from
  11.4 a layer to 2.3 (Seaside's 1.8), the cells changed from 45 to 13,
  the panels not drawn exactly from 51 to 21 and the near misses from 22%
  to 13%. The panels where MegaMan must stop on one exact panel (`lineups`
  in the atlas's report) stayed at 5.3 a layer against Seaside's 2.9: each
  road is entered from a plaza's side. Widening the way into the pads'
  floor took that to 4.6 and the junctions to 0.7, but drew pale stray
  tiles where a wide road meets a plaza; it waits on those joins.
- **Who stays where he stands keeps out of a walkway's mouth** (4
  November 2026). A service or navi takes a room's spot by `room_spot`'s
  rules, which keep him off the panels beside a panel-wide stretch for
  most of their tries and give way at the last, where the room has no
  other place; the first room's spot was then taken. A hub three panels
  a side with walkways into three of its sides has none: a Recovery
  Mr.Prog stood in the mouth of one in BN5's Nebula Area (the atlas's area
  22, `web`, seed 18720), the way on through him, and the tile test
  failed on it. A spot in a mouth now sends him to the next room
  (`spot_off_mouth`: `place`, the Net Dealer standing, the heal before an
  arena), and where no room has a spot apart from others to talk to, he
  stands by one rather than in a mouth (an A meant for him may open his
  neighbour, but the way stays open). Over the atlas's 150 seeds a layout,
  20692 layers, those in a mouth fell from 78 to none and 91 layers
  changed; `test_mouths` holds the 32 of the unit test's first 30000
  seeds that had one. Mystery Data and gates still take a room's spot as
  before.

Still apart from the originals: their dead ends. Capcom's maps have about
twenty-five dead-end panels each (comb teeth on boardwalks, stubs, pads
on spurs), ours about three: the layouts ask for stubs off platform
edges, but a random cell of the window is floor one time in eight, and
few get placed. Placing every stub asked for, off any platform edge, was
tried and set aside: stubs beside rooms took the services' and
landmarks' places and blocked the way's widening, and placed last, two
panels from all that stands, they were too few (2.8 to 3.4 a layer) for
their tiles' cost (the seams 61.7 to 62.4). The originals' dead ends are
mostly teeth on their boardwalks, off the platforms: that is where to
start.

A layer is built from those parts, not from rectangles. Each area has its
own layouts (`src/net/net_layouts.c`), all made of the same pieces
(`src/net/net_shapes.c`); an act's three layers take them in a shuffled
order, so an area does not repeat one while it has others, and each is
built round its signature, the room it is remembered by (Identity,
below).

| Layout | Areas (weight) | Built from |
| --- | --- | --- |
| Route | Seaside 40, Sky 45, Green 45, Secret 25, the comps and homepage 30 | a winding chain of platforms on bridges, pad spurs, stubs, a shortcut. In Seaside the walk follows the steps of one coast |
| Field | Central 35 (around a crater), Seaside 60 (boardwalks round the landings), Comp 40 | one big field, comb boardwalks with teeth on two or three sides, pads |
| Ladder | Green 55 | four or five parallel planks joined by rungs, teeth on the outer ones, grass blocks at the ends; one line of rungs straight across every plank near its middle, the way's crossing, and one or two more a pair at random |
| Hub | Sky 55, Secret 25, Homepage 40 | an octagon centre, four mirrored spokes to pods, a ring between them |
| Slabs | Graveyard 65, Nest 40 | a chain of big slabs with punched holes, long bridges between |
| Web | Graveyard 35, Undernet 45, Secret 50, second Comp 30 | plateaus kept far apart, bridges crossing between them, many stubs |
| Crosses | Undernet 25, Nest 60, Comp 30, Homepage 30, second Comp 40 | plus-shaped platforms grown over a lattice from a big middle block; the lattice runs along the window's diagonal, as the window is narrow across the screen |
| Catwalks | Undernet 30, Aquarium and Judge Tree comps | a maze of 1-wide turns with some walls knocked through, plazas at its ends |
| Trail | Central 35 | after Central 1: a path two or three panels wide winding down the window in legs along x and y by turns (each leg's length steered back towards the middle), a bulge a panel wider here and there, pads hung off its sides on short catwalks; a room on every second leg, never raised |
| Comb | Central 30 | after Central 2: five 1-wide catwalks three apart, long and short in turn, hung off a 2-deep walkway; pads on the short ones, a rung closing one loop, the middle one leading to a plaza, the arrival behind the walkway's end |

**Seaside's waterfront.** All three [Seaside maps](method.md) have
two 3×3 pads and one large platform. It holds 190 of 238, 316 of 390
and 363 of 429 panels. In Seaside 1 MegaMan can walk under a yellow
boardwalk on the blue field. The [ramp survey](heights.md) repeated
on the three maps' coordinate tables finds two floor heights on the
first map, one each on Seaside 2 and 3 and no stairs on any of them.
The generated walks meet the blue floor at the same height on every
seed. The player can take the direct way across the blue or follow
the yellow round to the data on its outside turns.

On an ordinary BN6 Seaside layer, `net_seaside.c` grows two banks from
opposite corners of a single [field or lagoon](identity.md). Its wings
give the services rooms on the same wide floor. A lagoon keeps three
panels of floor round the opening. The field layout sends a comb round
three sides of a landing, with a much shorter bridge straight to it.
The route follows two bends in the bank and puts its pad on a spur.
Either layout can draw the shorter, straight pier on the far bank.
A guardian's layer always takes that option to leave room for the arena.
The seed turns the coast and chooses which bank has the short docks.
Only the [arrow lanes](arrow-lanes.md) that carry MegaMan use arrows.
Areas with narrow streets or [stairs](heights.md), dark boards and
side layers keep their own layouts.

Measured with `build.py atlas 1 18` before and after the change. A
panel in any 2×2 square is wide. Count the largest group of wide
panels joined along their edges and the panels in no square, each as
a share of all floor, then average the shares across maps. The 54
layers include 18 routes, 18 fields and 18 guardian layers, whose
arenas are separate platforms.

| Maps | Largest platform | One panel wide |
| --- | ---: | ---: |
| BN6 Seaside 1–3 | 81.8% | 12.7% |
| Previous generator | 68.3% | 10.5% |
| Waterfront | 78.2% | 12.9% |

Robot Control keeps its long white slabs and spends its usual pad
spurs on strings of 3×3 squares. The [lead map](lead-map.md) supplies
two counts. How many whole squares have a neighbour across one panel?
Does any have two opposite neighbours? Only a map with a straight run
can ask for a longer string, with a chance equal to the fraction of
squares with neighbours. Read the current random value so the choice
leaves the remaining rolls alone where the string cannot fit.

A route extends its first square, continuing straight where possible
and trying the other sides in turn. On crosses, try both sides of a
plus before changing it. Keep the 3×3 middle and the centre of each
connected arm, with a pad at either end of the new row. The guardian's
crosses keep their lattice for the arena approach. Spare spurs still
grow as before. The way across can still widen a link. The
[map comparison](../../devtools/map-use.md) counts the strings that
survive and the [tile test](../../devtools/tile-test.md) checks their rims.

An area can borrow proportions from the [lead map](lead-map.md) as well
as tiles. [Nebula Area](nebula-tiles.md) keeps the Graveyard's chain and
web, with square platforms and lengths of their links drawn from that
map's counts (`PlateProfile`). The signature, the minimum floor area,
the way across and the arena still go through their usual checks.

BN4 Town uses the same profile to combine two originals (#1146).
Town 1 supplies the [parallel street spacing](../../devtools/map-use.md).
Town 3 supplies the platform sizes when the lead has no platform centres.
Each lead keeps its own counts for short paths. Both route and field
keep their usual site for the signature. A field has two framed squares
at one end of the grid, with the end chosen by seed. A lagoon joins
the two around an opening and repeats the pair at the far end if it
fits. Without a usable span the ordinary signature still applies.

A bridge can continue a street straight out of its end. Check both
flanks of a new spur before filling its first panel. A rung back from
a boardwalk leaves the landing one panel wide. The whole grid is one
room for arrival and exit choice. Keep its openings as well as its
floor during tile fitting, with the [yellow road](roads.md) stopping
short of the crossing.

On a field with no boardwalk across the open street tips, line up
the first side rungs with the street beside the squares. Extend that
street to outer pads where they fit before placing the other branches
(#1165). Lagoons keep their two ways around the opening.

A route bridge can turn along the grid edge or cross a column of
gaps (#1167). Once the branches are in place, `street_open` moves
those entrances outside the grid and clears the gaps before arrival
and exit selection. For a bridge near an open tip, turn around the
end where there is room. Check the finished floor with
`python3 build.py atlas a16 10`. The alternating links should span
nine panels on both the depth-two route with seed 44180 and the
depth-five stair route with seed 2039785.

[Oran](oran-tiles.md) and SciLab use the same ground-floor counts on
routes and at the ends of ladders or spokes. A chain of small hubs gets
two more side branches so it can still reach the floor minimum with
short links. Its next step lines up with a side or leaves room on both
axes to turn clear of the corners. An Oran ladder leaves its outside
edges free for hub approaches and keeps its straight crossing.

A dock is a one-panel branch that ends there. A path turning after
one clear panel counts towards link lengths but never towards docks.
On an unused side of a three-by-three room, choose between a dock and
empty space in the proportions seen on the lead map. Check the flanks
and the far end for clearance before adding floor. The [map comparison](../../devtools/map-use.md)
counts what survives path widening and tile fitting.

SciLab's three leads have different plans. Counting their base grids
from the Team Colonel atlas (`a1:10`, group 0x90), rooms 5, 4 and 6 have
five, two and six whole squares respectively. Around one square in room
6, the paths three, five and seven panels out have one opening each.
Three spokes go into the first circuit, four into the second and three
into the third. Only a lead with this pattern gets nested paths on the
hub layout. Learn the deepest set that fits across the window, rotate
its connecting spokes together and draw a new opening between spokes
on each circuit. The smallest layout uses the two inner circuits and
an extra pad to reach the minimum floor area. Larger layouts can keep
all three. The other leads keep the ordinary spoke layout. Widening,
collision and the guardian's arena use the usual rules.

On the compact layouts, spend the first spurs on the straight crossing
(#1171). Shift a plank inward when its end would be outside the window,
where the whole plank would otherwise be lost. Oran's four planks
span −4 to +5. Rungs at 0 or 1 leave space for two hubs at either
end. The inner hubs carry the side branches. SciLab finds the pair
of opposite spokes present in every ring, orders those pads first
to settle ties and extends the approach on the arrival side. The
other paths still turn and branch. Guardian layers keep room for
the arena. Arrival, exit selection and movement are unchanged.

Against 78ea0e5, the same thirty layers per area in the Team Colonel
atlas (`a4:10` and `a1:10`, 13 December 2026) give these totals. The
outline match is the mean across layers. The walks include dealers.

| Area | Whole squares | Five-by-five floor match | Breaks per 100 panels | Lineups |
| --- | --- | --- | --- | --- |
| Oran | 85 to 157 | 9.5% to 26.4% | 281 to 193 | 89 to 82 |
| SciLab | 43 to 165 | 11.8% to 27.0% | 194 to 191 | 57 to 82 |

SciLab's routes account for most of its drop in breaks. On the ten
forced hub layouts the shorter walks through the old shapes were
simpler. The new ones have 29 lineups over 349 panels against 21 over
283, and 199 breaks per 100 panels against 184 (#1169, #1171).

### Walks through the compact hubs

The same ten seeds per row after #1171. Each entry gives lineups per
100 walked panels, with the counts in parentheses. These are turns
and lane entries counted by `walk_counts`. They do not measure time
or player stops. The goal on a guardian layer is the antechamber.[^hub-walks]

| Walk | Before compact hubs (78ea0e5) | Before #1171 (b151d05b1) | With direct crossings |
| --- | ---: | ---: | ---: |
| Oran route | 3.32 (19/573) | 3.12 (20/641) | 3.12 (20/641) |
| Oran ladder | 5.42 (30/554) | 8.57 (30/350) | 5.62 (23/409) |
| Oran guardian | 6.17 (40/648) | 8.33 (32/384) | 8.33 (32/384) |
| SciLab route | 2.52 (15/596) | 3.86 (21/544) | 3.86 (21/544) |
| SciLab hub | 7.42 (21/283) | 8.31 (29/349) | 6.84 (24/351) |
| SciLab guardian | 4.92 (21/427) | 6.56 (32/488) | 6.56 (32/488) |

On Oran ladder 50527 the walks went from five lineups over 45 panels
to three over 46. On SciLab hub 18458 they went from four over 30
to one over 24. All 60 goals remained reachable. The 20 guardian
layers kept their coordinate hashes.

All 68 pads on the ladders and 90 on the hubs kept their nine panels.
The [outline test](../../devtools/map-use.md) also requires clear flanks
outside the square. Widening some of the new links takes one of
those cells. Across the 30 layers per area that stricter count went
from 158 to 144 in Oran and 165 to 161 in SciLab. The five-by-five
match against the base maps went from 26.1% to 25.8% and 26.7% to
26.5% respectively.

Every layout an area draws must build as planned on most seeds (`build.py
test` checks 40): one that does not fit the window falls back to another
layout each time, and its share of the area is silently lost. Crosses did
so everywhere until its lattice was turned to the window.

MegaMan arrives on the pad nearest the layer's side of the screen, facing
along the way on ([Arrivals](arrivals.md)); the exit is the room farthest from it
by walking, past the layer's signature where rooms lie beyond it
(Identity). On a guardian's layer the exit is an
arena instead (`src/net/net_arena.c`): a 5x5 platform at the end of a single
bridge of 3-5 panels, attached where it lies farthest from the arrival
(past the signature too),
drawn in the area's second floor so it reads apart from the platforms.
Pads (the 3x3 rooms on spurs) are drawn with tiles learned on the
original's own pads, where those are square (not the Judge Tree's round
stumps or Sky's round pods; Robot Control's are cut whole from its maps,
as Central's are), the originals' free-standing scenery is
set in the void beside the floor (`src/map/decor.c`), and what they hang
on their floors' sides on the floor's panels ([Side pieces](side-pieces.md)). The
guardian holds its middle. Two more panels in the bridge's line lead
out of the far side, one wide. The first carries a [cyberbarrier](security-cubes.md),
the second the warp. `arena_attach` checks the void beside and beyond
the pad. `arena_fits` includes the tip in the map's bounds. The barrier's
wall spans the mouth with no A check. [Taking the Guardian Data](../../game/bosses/sequence.md)
opens it. This holds for the larger octagon too. The room the bridge
leaves from gets the heal and the Net Dealer ([Guardians and super bosses](../../game/bosses/overview.md)). Services go to the bigger platforms, the
better Mystery Data to pads, and most other Mystery Data to dead ends. A
layer has 120 to about 250 panels (depth grows the layouts) and fits a
window of 29 x 53 panels along the grid's diagonals, the screen rectangle
the game's tile map buffer holds (0x13FF4 bytes, up to the coordinate
data); `netmap.c` centres it on that rectangle.

The [census](../../multirom/status.md) caught seed 3961448323 at depth
16 in Nebula Area. After floor selection its origin in the source art
put the rightmost panel 640 pixels from centre and the leftmost 512.
The two planes needed 176 by 124 tiles, beyond the buffer. Where the
usual placement overflows, `netmap_frame.c` now counts the art's offset
in the midpoint and moves the origin by whole panels. That layer fits
at 160 by 122. The floor, objects, tile phase and padding stay intact.
`tests/test_mapslot.c` holds its extremes and a fitting map whose origin
must stay as it was.

Walkways, the floor panels in no 2x2 block of floor, are drawn in the
area's second floor, learned from the same source map by its hue
(`walk_styles` in `src/core/rom.c`): Central's blue catwalks, Seaside's
yellow boardwalks, Sky's cyan glass catwalks (not its lavender ones, whose
pieces turned up in the cyan ones' bends; its fields of framed squares share
their hue, so there the hue's panels in 2 x 2 blocks are platform floor and
those a panel wide the catwalks, `TILES_WALK_NARROW`), Green's orange planks, Graveyard's
purple bridges and the Undernet's red striped bridges, which turn and meet
the plateaus in joints with a yellow gem. The tile classes
tell platform, walkway and void apart, so the joins between the two floors
come from the places the original maps join them. The Nest's source map
(Underground 2) has no second floor.

So the generator joins them as the originals do (`src/net/net_layouts.c`):
a bridge between two rooms runs straight across where their sides face each
other, else leaves one square on and bends once into the other's near side,
else jogs halfway; either way it meets both in the middle of a side, where
floor lies on both sides of it. Spurs and stubs leave the floor square on
too. An L that ran along a platform's edge into its corner was a join no
map draws, and its tiles came out as wedges of one floor cut into the
other. In the comps and homepages (`TILES_CROSSING`), a walkway entering a
platform square on goes on straight in its own floor for as long as floor
lies on both sides of it (`netmap.c`, after the floor is made drawable),
out the far side only into another walkway, else a panel short of the edge:
a stripe ending on the rim was another join no map draws. The comp's pads,
which its map has none of, are crossed as well; pads with a look of their
own keep it.

Each tile is also held to what it shows: per pixel, which panel's top or
side face it draws and in which floor. A pair costs a point for every pixel
where its own neighbourhood would have shown otherwise, beside the
neighbourhood's distance, so of the pairs near enough the one drawing the
right floors wins (most tiles drawn with a wrong floor or edge had a right
one passed over for a nearer neighbourhood). The plain look inside the
floor may come in another shade of the same colours: the Green HP draws its
walkways a shade darker than its platforms, in tiles of their own, and
every walkway tile had failed the test. Still, a pair showing what the
tile shows beats a plain-looking one that shows other floors: where a
bridge plugs into a Graveyard slab, the originals' own join lightens the
slab around it, and the plain slab's tile left a notch there.

And each tile is held to the tiles beside it by their pictures. Across a
tile's edge lie 8 pixels of each tile, a strip; the strips the area's maps
show at their own tile edges are kept with the pairs of tiles they set
side by side (`src/map/seams.c`), and a pair costs `BREAK_COST` for each
neighbour already picked against which it shows a strip no map shows.
Inside a floor, where every tile is drawn whole and the neighbourhood is
the same everywhere, nothing else told two looks apart: each tile took
its place's most common pair, and a field came out with a panel's light
cut in half (Central), a frame's line stopping at a tile's edge, a block
of the walkway's shade in a platform (BN4's areas, where the owner saw
them). Against a tile that draws nothing no strip is asked after: the
floor's outline is the pixel test's, and a rim's own tile, the wall above
it cut off, lost to a block of plain walkway floor there. What the tile
test counts of it is in [the tile test](../../devtools/tile-test.md),
Breaks. A tile that draws nothing over part of the floor's top, a hole
where the background shows through, is mended once the map is whole:
[holes in the floor](floor-holes.md).

In Mr. Weather Comp, a gap one panel wide between two floors, open to
the void at both its ends, is drawn as the two floors apart, each with
its own edge, where its tiles as picked painted it as floor
(`TILES_GAPS_APART`; `tilemap.c`, `gaps_apart`; `tiles_pick.c`,
`tiles_gap`; issue 836). Its maps hold such a void only inside a field,
a walled slot drawn as sunken floor. Its pairs, an exact class, drew a
generated gap between two pads as floor cut straight down on the tiles'
grid, sky through it and a dark square of the slot at its end, which a
player took for a walkway. Once the map is picked, a gap's panel whose
tiles paint half or more of the background past the faces above it is
picked again, each tile's two sides as if the other were not there (the
other side of the line through the gap taken for void), the one alone
where only one draws on a tile, else the floor in front whole; a notch
(closed by floor at an end) and a pit keep their picks. Over every area
the same pass counted 19 of the tile test's 298 layers worse (Central's
comb, the Undernet, Robot Control, the Judge Tree, Sky's homepage, BN5's
dark areas; breaks 91.4 to 92.3 a hundred panels), so it is Mr. Weather
Comp's alone. Drawing every gap apart, or a gap tile by tile, left
steps along a long edge (the pull request of issue 836 holds the
variants tried).

BN4's ACDC Area leaves out its cyan roads and ringed hubs by their hues
(`skip_styles`). Any 8 pixels of the roads' hue on a panel's top did it,
and its squares' frames are drawn in teal lines of that hue: the upper
rims of both squares lent no tiles, and a room's upper edges were steps
of walkway floor. There a panel is left out only where a quarter of its
top shows the hues (`SKIP_QUARTER`: the roads' cyan, the hubs' azure,
yellow and red), and a room is the square whole.

BN4's ACDC Area's maps hold no white floor wider than a walkway but their
framed squares of four by four, which it draws its pads with
(`TILES_SQUARE_PADS`, every room up to 64 panels a pad). A larger room,
an L or a ring, was drawn in the walkways' rim round the squares' middle,
its upper edges in steps of walkway floor, and a walkway's junction or
bend that the legalizer widened to a block of two by two came out of
bends' pieces: U-shaped notches, a bend's green side face in the middle
of the floor, the void through. So while the tiles are picked, where an
area's pads are its framed squares and its rooms are drawn apart (and
its way is not kept one wide, as BN4's Town Area's is: its squares stand
on a slab and a block framed so stood over the squares beside it), every
room is drawn as one of them, and so is a block of floor two wide that
touches no room, a small square where its maps join their walkways at
squares and hubs (`framed`, `src/map/netmap.c`); the legalizer reads them
as before. Over 8 layers its breaks fell from 2541 to 1808: on rooms'
edges from 660 to 230, their corners 388 to 125, notches 115 to 63. A
block that touches a room stays walkway: framed, it joined the room's
piece and stacked a second frame on its rim.

Where an area asks for it (`TILES_WHOLE`: BN4's Park and Town Areas,
countries and Undernet, BN5's Oran Area and Undernet), its maps' panels
are laid whole
before any tile is picked (`src/map/panels.c` learns them,
`src/map/panels_lay.c` lays them): a panel is the sixteen tiles whose
centres lie in it, and a layer's panel with the very floors around it that
a panel of a map has takes that panel's sixteen, the one beside it the one
beside that where it fits too, so a room's rim, corners and walls come out
as stretches of the original. Two laid side by side as no map lays them
must still meet in strips a map shows, or the later is taken up; one whose
tiles meet the tiles picked beside it badly is tried tile by tile and kept
whichever way meets better; a look its shape seldom has in its map is not
laid. The learner keeps for a panel a tile the pixel test turns down where
it only draws up to 8 pixels over a floor's upper edge in the floor's
colours (a wall standing on it), and takes a tile from both layers where
the first draws nothing and the second the edge's rim (the Graveyard's
upper edges: laid as nothing, they lost their rims).

Where no map has a layer's panel, it is laid piece by piece. A tile shows
only the panels it lies on or within 3 pixels of, and off the floor those
within a tile of it and those whose side faces or walls could reach it; so
it is taken from any panel of a map that is like the layer's in the panels
that tile shows, whatever the rest of its neighbourhood. A room three
panels wide takes the left half of its field from the left of BN4's wider
one and the right half from the right; a square of three by three takes a
quarter from each corner. For the same reason a map's panel with floor of
another kind beside it (Park's platform's end, a conveyor one panel off),
or with one tile that is none of the floor's (its corners' tips, 4 pixels
past where a tile may draw), is no longer left out but kept in part: it
lends the tiles that show nothing of what differs. The piece lying most as
its map lays it beside what is laid already is taken first, then the one
with the most tiles still missing. What lies round the floor (its faces,
legs and walls) is laid after the floor and only so, as a map lays it
beside what is laid there: a void panel's own neighbourhood does not say
whether it lies under a platform's wall or a walkway's rim, and the
platforms' upper edges came out scalloped with walkways' rims. Each
piece's tile is still held to the floor's pixel test and to the strips
across its edges, and taken up alone where it fails.

A border is kept whole across its tiles' edges. Its art runs past the line
a tile may draw up to (a wall over an upper edge, a slab wider than its
floor), and judged alone the tile that holds the overhang was turned down:
a tooth at every other tile. The learner follows the floor's own art
through its map (`tiles_art.c`): from the pixels the floor's tiles must
draw to every pixel of the same colour beside one of its own, nearest
first, then its outline, three lines of it. Each pixel of the art carries
the floor panel it belongs to: the one whose tiles must draw the pixel it
was followed from. Floor of another kind begins art of its own and takes
whatever is drawn beside it, so its rim does not go to the floor whose rim
of the same colour it runs into. A tile may draw the art of the floors in
and round its own panel wherever it lies, and no other's, and is marked at
its place where it needed that (`TilePanel.edge`). On a map whose floors
all lie at one height, what is drawn straight under the art is its own too
(a slab's shading, down to where a tile may draw and three pixels past):
where a map has floors at several heights, a view of one height cannot see
the others' floors, and what hangs under its art may be theirs. Laying has the twin
rule (`panels_lay.c`, `follow_edges`): a laid tile that draws up to its
edge, with nothing laid beyond, takes the marked tile its map sets there
along, and that one the next. On a map that lends its pads alone
(`TILES_PADS_ALONE`: BN4's Town Area 3, whose other floor is roads, hubs
and another level's paths) the art is begun in the pads' own colours and a
tile may draw nothing else, so what BN4 sets against a square is not
taken for its base. And a walkway's end at a room drawn apart is no dead
end, though its own view sees one: where the area has no joint piece for
it, the panel is marked (`TILE_JOINS`, `tilemap.c`) and none is laid on it
or round it, so the end is picked tile by tile, plain, at the room's rim;
at a room's upper side it runs on one panel under the room, whose wall
covers its end.
A panel off the floor also counts as lying beside what is laid where the
two hold the same tiles along the edge they share, whatever map each is
from (`same_edge`: a wall from a map's mirror image over a rim from the
map); and a room drawn apart, laid in pieces and still short of tiles,
takes more of the pieces it has, their tiles that only lie beside a panel
its map has and the floor has not (`lay_more`: a corner's tip).
What lies off the floor is laid in rounds, while any round lays a tile: a
panel takes on a later round the tiles it still misses, from a neighbour
laid after it. And what is drawn off the floor hangs on it: a tile laid
there that no row of laid tiles joins to the floor's panels is taken up
again (`lift_loose`), since a map's panel beside a floor also holds what
another floor near it draws there.
What all this cannot mend, and where it made things
worse, is in [the tile test](../../devtools/tile-test.md) (A floor drawn
by hand, Panels lent tile by tile, A border kept whole).

Some areas never set one floor flush with another. Green's planks reach
its raised grass by stairs, CopyBot's walkways reach its plateaus, which
stand on pods, by ladders, and the Aquarium's glass pads stand on legs
above its water, reached by stairs, with glass walkways ending at their
rims. There each of those pieces (Green's and CopyBot's platforms, CopyBot's
red pads among them, and the Aquarium's pads) and the rest of the floor
are picked apart, each as if the others were not there, and laid over each
other on the game's two tile layers (`net_area.apart`, `src/map/tilemap.c`).
Where two draw the same tile, the one whose top covers the other's side
face goes on the second layer, which the game shows in front: a platform
keeps its whole rim, a walkway coming from below on screen ends over its
side face and one coming from above ends behind its rim. The Aquarium's
guardian arena, wider than its water ever gets, is a pool as well.

Green's and CopyBot's platforms also stand at their height wherever a
layer can raise them, up the area's own ladders, and every layer of the
twelve areas with stairs raises the rooms and terraces the rest of its
floor meets only from the front ([Heights](heights.md)); the Aquarium's
pads, whose stairs rise half a panel, stay level with the water.

A room in its pads' look is laid out as a rectangle, and the legalizer may
take a cell off its side after; no original map draws a pad with a notch.
Picked so, the pick found no pieces round the notch and left the floor
under it: the Aquarium's arena drew its glass cut in steps into the water,
its frame broken off and two rows of it gone (issue #1021, a player's
layer 28; the tile test's Aquarium arena at depth 3, seed 209470). So a
piece of pad cells is drawn in the pads' look on the whole rectangle of
floor left in it, the side the notch is in taken off, the one of least
floor first, and that row or column drawn as the floor round it
(`src/map/netmap_pads.c`): the glass whole in its frame, a strip of water
along its side joining the walkways. The layout is as it was; only the
drawing changes (breaks on the Aquarium's two arena layers 197 to 168 and
105 to 88, on Robot Control's notched pads and BN4's ACDC's squares up
to a ninth fewer). Not where every room is a pad of a shape of
the area's own, BN5's SciLab's and Oran's octagon hubs, whose cut corners
are their own, nor where the way runs one wide between pads (the End
Area, BN4's Town): there it squared the corners off and broke up to half
again as much.

The originals draw on their second tile layer what stands in front of a
floor: Seaside's boardwalks and Central's bridges where they cross a
platform, Green's and Central's pad ornaments, CopyBot's spikes and claws,
the corners of platforms that overlap others on screen. A tile keeps its
first layer alone where that draws the floor, and its second too only where
the floor needs it (the Judge Tree draws its panels' middles there), so
none of these comes along in pieces. Surfaces that share a floor's colours
but not its look are left out of its tiles, still counting as floor around
them: the Judge Tree's flat red courts (`skip_styles`).

An area's other maps (`more`), at each of their heights, fill in the
neighbourhoods its own map never shows, in the same tiles and palette. A
tile of theirs that draws a colour the own map never shows on its floors
(at any height) belongs to another surface and is left out
(`tiles_other_colours`): Central Area 2's raised plateau is yellow-green
where Central's fields are green, and its corners fitted the inner corners
where two of Central's floors meet, which Central Area 1 never shows,
better than any green tile; so did an Undernet map's raised court at
bridge ends, and stray pieces of other maps at the joins of Sky, Robot
Control Comp and Mr. Weather Comp. Their neighbourhoods still count as
seen (legal.c), so floors do not change: the nearest tile in the area's
own colours draws them. Seaside keeps its other maps' colours
(`TILES_MORE_COLOURS`): its second floor forms fields only in Seaside 2
and 3, as their yellow panels, and its guardian's arena is drawn in them;
elsewhere their pieces cost more than its own (outside a field of its
second floor they had drawn yellow panels' scraps at boardwalk joints).

Well inside the floor, a tile must look like the area's plain floor, from
about 5 pixels inside its edge. Robot Control Comp's white platforms are
framed by two light bands half a panel deep (16 pixels under their upper
edges), so its own tiles for an edge failed that test wherever they
reached that far in, and plain white or a pad's piece stood in: the
platforms read as flat white fields with ragged edges. Its platforms'
edges, like CopyBot's rims, are not held to the plain look
(`TILES_RIMMED`). So are the Graveyard's, whose slabs' rims carry a clip
at every join of two panels, and Mr. Weather Comp's: their own edge tiles
failed the test, and full panels stood in, which poked out past the rim
in a sawtooth (the Graveyard, its holes slots with straight sides) or
hung stepped blocks under the field's edge (Weather). The walls inside Comp 2's platforms ring the grey cubes
that stand on them, not holes; learned as holes, the panels beside them
taught plain white next to the void, which the inner corners of generated
platforms took. The tiles are learned with those panels as floor
(`TILES_INNER_WALLS`), while the neighbourhoods legal.c asks after keep
them as holes, so floors do not change. Comp 2's one small platform is the
striped conveyor before the robot's door, which drew the pads half striped:
the pads take the look of Comp 1's and the Pavilion's raised white
platforms alone (`TILES_MORE_PADS`).

Well inside a platform (floor all round), a tile is taken from the
original's own field as it lays it, not by its neighbourhood, which is the
same everywhere there: by the field's period, the smallest (up to 6 x 6
panels) that explains 95% of its middle (Seaside's 2 x 2, the Nest's
cracked 5 x 2), else by the largest stretch of its middle (up to 8 x 8
panels) laid whole and repeated. Mr. Weather Comp's solar panels carry
lights that cross the tiles' edges at random: picked tile by tile, its
fields came out as plain bands the length of the field, their lights gone.
Its fan belts, which run across its fields from edge to edge, and the
clouds lying on them lend no tiles (`SKIP_PALE`: panels whose tops are
pale in places, but for those beside a walkway, which its joins need):
a field cuts them anywhere, and cut, they stood as half domes at the
ends of its bands.

Before its tiles are picked, a layer's floor is made drawable
(`src/map/legal.c`): every panel whose 3x3 neighbourhood of platform,
walkway and void no original map shows is a place the tiles can only
approximate, so single floor cells are added into notches or taken away,
and walkways' bends and branches are widened into a 2x2 platform (the
originals join their walkways on platforms), where that leaves fewer such
panels around. An edit may not join, split or enclose anything (a
simple-point test, and for the 2x2 blocks a count of the floor's and
void's pieces), nor touch objects and the eight panels around each (a cell
changed beside a service could make it a walkway's mouth, where the
generator had kept it off one), rooms' anchors, pads, the arena, stairs
and raised floors. Lock the eight neighbours of each raised panel too.
An extra panel there touches the raised path in plan but stays on the
ground when drawn. This left strips of floor suspended in the void.
Straight walkways keep their width. The originals' neighbourhoods are
recorded while their tiles are learned. The fit removes about
a third of the approximated tiles; mazes of 1-wide walkways (Central's
catwalks, the Undernet's webs) have shapes no original has and stay
approximate.
