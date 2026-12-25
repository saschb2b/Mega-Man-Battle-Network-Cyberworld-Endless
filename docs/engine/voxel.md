---
type: Feature
title: "Depth lighting: the world under a sun"
description: "Options' Display's Depth lighting (off by default, `depth_lighting` in settings.ini; the code's `voxel_` files, its first name) lights the world as the game runs, on the net, in town, in battle and on ChargeMan's train, every pixel of the game's where BN6 puts it: soft shadows in each one's own shape, platforms whose sides fall away from the light, floors lit by what shines, the sky out of focus. How a frame is read, lifted over the layer's own floor and lit, what it costs, where it runs, what it leaves alone, what the first look got wrong, and what is still open."
tags: [engine, display, options, voxel]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-25T03:05:00Z }
sources:
  - id: reference-mod
    resource: "https://github.com/scottcandy34/DramaticShapeVoxelMod-latest"
    title: "Dramatic Shape Voxel Mod (a Lua mod for a Game Boy recompilation): the owner's reference for the look, its README and the heads of lib/Voxel3D.lua and lib/TileShape.lua read on 2026-11-12; no code of it is used (it forbids redistribution)"
  - id: gbatek
    resource: "https://problemkaputt.de/gbatek.htm#gbalcdvideocontroller"
    title: "GBATEK, LCD Video Controller: BGxCNT, the scroll, OAM's attributes, BLDCNT, BLDALPHA and BLDY, which gba_layers.c and gba_world.c read"
---

# Depth lighting: the world under a sun

The owner's first step of a visual sweep (2026-11-12): a mode, off by
default, that lights BN6's isometric world, after a voxel diorama mod for
another game (the reference above). Options' Display has the line **Depth
lighting** ([the panel's rules](ui.md); it sits under [the GBA's
screen's lines](lcd.md)), kept as `depth_lighting = on` in
`settings.ini`; `--depth-lighting on|off|debug` on the command line sets
it over that. It is not offered on the Vita, nor on the 3DS, where the
same line is the 3D screen's [3D depth](stereo.md) instead.

It began as "voxel mode", and the code keeps that name (`voxel.h`,
`voxel_scene.c`, `--voxel` and `voxel =` still read): the owner renamed
what players see on 2026-11-13, since no voxels are made, only each pixel
given a place and lit.

**The rule since 25 December 2026: every pixel of the game's stays where
BN6 puts it, whole and sharp, and only its light changes.** Until then a
net layer was rebuilt as columns under a camera five degrees lower than
BN6's, the town and battles under BN6's own. The owner saw it in 0.30.0's
trailer: "it doesn't look good" ([the frames side by
side](#what-the-first-look-got-wrong)). It is still the owner's exception
to one of AGENTS.md's rules while it is on: the map is drawn by us, from
the core's video memory of that frame, rather than by BN6. Nothing of the
game's is kept or embedded.

## Where it runs

Wherever BN6 shows a map or a battle (`voxel_scene.c`'s `scene_now`, and
`lit_now` for the train):

| Scene | How |
| --- | --- |
| A generated layer | its own floor known (`netmap_floor_at`): a raised floor, its sides and shadow, stairs |
| The town, Lan's room, Lan's HP, any other map | no floor of ours: all of the map lies flat, its people and furniture standing on it, the town's hour on it |
| A battle | the same, the field from the backgrounds' screen maps (a battle has no tile map), its backdrop for a sky |
| ChargeMan's train | laid as a battle is: the tracks its field. Its passengers and boulders have the palettes a battle keeps for its marks, so none are taken for those |

Not a battle's first frames, BN6's menus, a liberation's board (its
panels' tints are the picture's), the base camp (its wall's screen and
light are) or a visit to another's Square: those show as they always do.
The owner asked for the town and battles on 2026-11-13, after a first
version that drew layers alone.

The HUD stays BN6's own pixels on the canvas, and so does everything the
engine draws over the picture (of [who stands on its
floor](#the-shadows) the light has the shadow); the canvas is clear
where the world shows, and the platform lays it over the lit picture
(`platform_set_under`), which moves with a boss's landing as the canvas's
own does. Until 25 December 2026 the HUD alone shook. The lit picture goes
under any present that shows its frame: with smooth motion on, the present comes after the frames it
mixes have ended, so the picture of the last frame or the one before it
is taken. Held to the frame under way alone, the world showed black
there and only the HUD drew (0.22.0 to 0.27.0, reported on Windows on
2026-12-12). The HUD is: BG0; BG3 where its priority puts it
before BG1 and BG2 (`gba_bg3_front`: a battle's Custom screen, measured
there as priority 1 over the field's 2 and 3, where a net map's BG3 is
the sky at priority 3); a sprite on either; a sprite all in an open chat
box's rows, or in a battle's first 40 rows (its gauge and emotion window);
in a battle a sprite in one of the palettes it gives its own marks,
whoever fights (10 the chip's icon over MegaMan, 11 and 12 his emotion
window, 14 an HP's digits);
and on a map a sprite in front of everybody (priority 0 or 1) in one of
the two upper corners: MegaMan's HP, the PET's icon in town, and what an
area's game counts, Green's grams, the light's cells, the weapons left.
People have priority 2 or 3 and no other: BN6's routine (`0x08035694`)
gives 3 inside its twelve rectangles and on a map's marked cells, else 2.
Until 24 December 2026 the icon and the gauges stood in the world as
bodies, a few pixels off and with a shadow behind them, and in the dark of
Sky's blackout the gauge was cut through. Until the 25th any sprite all in
the HP's corner was the HUD's, and so was the crest of a Navi who walked
behind it.

## The frame read

mGBA's picture names each pixel's layer in its top byte, but not
reliably (measured on a layer's frame: the floor's flags alternate in
32x16 blocks), so two readers take the frame from the GBA's video memory
as it ends:

- `src/gfx/gba_layers.c`: which layer shows at each of the frame's
  pixels, by the backgrounds' tile maps and OAM (mode 0; regular and
  affine sprites, 1D and 2D mapping, their priorities), and for the
  sprites who is behind whom, each one's palette, the pads and the blobs.
  A shadow can fall into the frame from somebody past its edge, and who the
  edge cuts stands on feet past it, so `gba_obj_past` reads the sprites 40
  columns to the left of the frame, 24 rows over it and 64 under it. BN6
  keeps a piece of somebody in OAM while its y is -32 to 192 and from some
  48 columns left of the screen, and parks the entries it has no use
  for at (0, 240) as `00F0 0000 0C00`, whose tile 0 can hold somebody's
  pixels (measured on five layers, where every piece past the edge
  had priority 2).
- `src/gfx/gba_world.c`: BG1 and BG2 (the map's two layers) drawn from
  the map's **whole** tile map in RAM (`BN6_MAP_TILEMAP`) over the frame and
  8 columns to either side, 8 rows over and 16 under it, so that a
  platform's edge is known before it shows; BG3 (the sky, wrapped) or the
  backdrop behind; BLDCNT's alpha and fades applied. What BN6 keeps of the
  sky past the frame's edge can be another map's tiles: out there it is the
  frame's own last pixel.

Where the frame lies on the tile map is found by matching: the screen
map BG1 shows (31 x 21 tiles) is looked for in the tile map, and the
place kept as an offset from the camera (verified on RoboDog Comp: the
screen's tiles equal the tile map's at +81, +2 tiles, no mismatch).
The camera itself is BG1's scroll taken as the place nearest MegaMan
modulo 256: a map's scroll is its camera's plus a multiple of 256 that
differs by area (seen: +256 on one area, +512 on another).

## The lift

`voxel_lift.c` gives each pixel its place. The lattice is the frame's own:
column x, and **ground row** gy, the row a point shows in were it at height
0; a point h high shows h rows above. `voxel_scene.c` lays the layer's floor
over it (`netmap_floor_at`, each level's panels), and a map's pixel is:

| Kind | Rule |
| --- | --- |
| A raised floor's top | its ground point lies on a panel of the raised level (walled-off floor too) |
| A stair | its ground point lies on a stair's two panels and the ramp stands there as high as the pixel shows it (`netmap_stair_height`: even from the foot to the rise) |
| A raised floor's side | the eight rows that hang under such a panel's edge |
| The ground, and scenery | everything else lies flat at its own row, the platforms pasted beside the way too |

A first rule took every unexplained pixel within 40 rows under an edge
for a side, a second told floor art by its tiles, a third measured the
art's runs; each left blocks of wrong light on the scenery's platforms
(the owner, 2026-11-12, on a Sky Area layer with a stair). A platform's
own side needs no place: [its light](#the-light) asks only where the void
is.

**The sprites** are joined into bodies: the pixels of one palette that touch,
what another covers of them too (`behind`), so somebody with a flame over them
is one body and the flame another. Each stands on the ground row of the blob
BN6 lays under them, the one in their own palette first (BN6 gives a blob its
owner's palette, so who jumps stands over theirs, not over the nearest), or,
held or worn by another, where that one stands, or on the nearest blob, or on
their lowest pixel's row. Whoever's middle is over a raised floor stands on
that. Loose pieces are bodies of their own, up to 160: who warps goes to forty
stripes, and at 48 the last of a frame ran together.

**Pads** lie on the floor and are drawn as part of it, under whoever
stands there. The engine draws its
pads at priority 2, as people are ([Floor sprites](../rom/graphics.md)), so
`src/emu/floor_sprites.c` finds them by their objects, whose centre the
engine shifts back by 64: a pad's pieces are the last run of 32x32 entries
on a grid about its place, in a palette of their own (measured: the ring's
two at (-32, -14) and (0, -14) on four layers, the six of the gate in Lan's
HP). The owner had seen a pad stand up and float before the first rule, and
from 21 December 2026, when the pads went from 3 to 2, until the 25th they
all did again.

A sprite of the last priority (3) **stands behind the map's front layer**
(BG2, priority 2), and is a body like any other whose shadow does not fall
on that layer. It was taken for one that lies on the floor until 25 December
2026: in some 130 dumped frames of 33 scenes the only ones are the Net
Cafe's cook and his blob, behind his counter, and he lay flat on it. Where
that layer stands right before their feet, as there, they cast none at all:
it would fall on its far side.

A blended sprite (BN6's shadow, a light) is nobody and shown as it is. BN6's
blobs of one colour, wider than high, are no bodies either: they darken the
floor under who stands, softened, where their own shadow starts.

## The shadows

`voxel_shadow.c`: the sun stands to the upper left, behind. A point a row
high throws its shadow 0.56 columns to the right and 0.34 ground rows nearer;
the farther it has travelled the less sun it takes, none from 95 rows up, and
the wider its edge, a twentieth of a pixel for each row.

- **Everybody's is their own.** Each body is thrown row by row as a card,
  three of it a row and a half apart (people are not flat), into a small
  picture of the ground, which the floor then reads. So a shadow has the
  shape of who throws it and walks with them frame by frame, at any height of
  the floor under it.
- **A box is one by its foot.** Where a body of 24 columns or more has its
  lowest pixels on two edges that rise half a row a column from its front
  corner, in nine of ten columns, it stands on its four edges: its footprint
  thrown from every height it has. As a card a storm's cube had its shadow
  start at a line through the corner, a gap beside it. In a battle, seen from
  its side, there are none.
- **A raised floor's slab** throws one eight rows thick, its edge spread over a
  pixel each way.
- **Those the engine draws itself** lie on the canvas over the lit picture:
  GutsMan in a battle, a [lost Navi and the
  viruses](../game/last-one-back.md#where-they-stand) about them, a
  [giant](../game/bosses/sequence.md) in the arena. The light has their shape
  alone. `voxel_ours.c` takes each one's as it is drawn, and the next
  frame's picture throws their shadow from where the camera has them then. It
  stands in for the blob they are drawn on elsewhere, or for the black shadow
  a battle's sprite has painted in; the one under Gregar, a part of its own,
  becomes what BN6's blob is under MegaMan. Where he stands before one of
  them, his own pixels go over them again from the lit picture
  (`voxel_scene_pixel`). Until 25 December 2026 GutsMan flew into the
  trailer's battle on a hard black blob, and on a layer he covered the
  MegaMan who stood in front of him.
- **Who stands in one takes half of it**: they are the eye's mark.
- **None from** less than 24 pixels (a spark, a mote) and from what
  [shines](#what-shines).

The floor in a shadow keeps 58, 62 and 74 hundredths of its red, green and
blue: cooler, never black. A first version cast hard shadows that left half
the light: too harsh (the owner, 2026-11-13).

## The light

`voxel_light.c`, for each pixel of the map:

- **A platform's sides** fall away from the light toward the void. For each
  column, the last row of the map's art over the sky is its edge; the rows up
  to the floor's last one, fourteen at the most, darken toward it, by the way
  the edge runs: a tenth where it faces left, 28 hundredths in front, 48 where
  it faces right. The way is a mean over the columns three to nine beside it
  (by one distance alone, a bulb that hangs from the edge left a band beside
  it). Fourteen rows of sky under it make it an edge wholly, three none, a
  hole in a grating; between, where two platforms meet, it is one in part, so
  that the side ends in no line. A bright colour's full channel is spared
  nearly half of the dark: a yellow side goes to orange, not to olive.
- **An edge that the sun meets**, over the sky, is a tenth lighter, and a
  body catches the light on the pixels just inside its outline toward the sun
  and falls a little behind on those away from it. The outline stays as dark as
  it is drawn.
- **The key**: the picture's upper left corner is eight hundredths lighter and
  a little warmer than its middle, the lower right as much darker and cooler.
- Light past white goes to a colour's other channels in part, so that a white
  floor by a flame takes its hue.

BN6 fades to white by its palettes (a battle's way in, a jack-in out of Lan's
room, the arrival after it), so the frame's colours come already lifted. The
light is for what lies under that: every factor above works on a pixel less
the **veil** (`VoxLook`'s `veil`), and the veil goes back on top as it was,
what light adds scaled by what it leaves. It is what the darkest of the
palettes' 512 entries shows as, since the fade lifts every one of them alike,
the unused black ones too ([measured](../rom/game-state.md)); taken through
the colour table, it has the screen's correction and the town's hour in it.
Until 25 December 2026 the light darkened the white itself: the 72 frames BN6
holds it before a battle showed the field's backdrop as a grey pattern, and
the 20 of a jack-in's flash Lan's room as white card with grey shadows, the
darkest pixel at 100 of 255 (found in the trailer's cut).

Beast Out's flash whitens the field and its backdrop alone: three frames of
white and four, black between, while the fighters and the HP keep their
colours (their palettes as they were, BLDCNT's fade at none; measured on 25
December 2026). So the map and the sky have a veil of their own where each of
their pixels is at least three quarters of what white shows as (`VoxLook`'s
`white`): the darkest of them. Any other scene has a darker one soon, and the
search ends there. With the light over that white, the field had a yellow
tint, shadows and a dark front edge for those seven frames.

## What shines

`voxel_glow.c`: a charged buster, a flame, a crystal, a warp light the floor
about them in their own colour, and have a glow over them.

- **Who is a light.** A pixel shines that is near white or of a full colour. A
  body is a light by its share of dark pixels (a tenth at the most wholly,
  none from a quarter up: whoever is drawn with an outline is none) and of
  shining ones (from 12 hundredths, wholly from 30). Somebody of 400 pixels or
  more on a blob of their own is none however bright, but a flame is one
  wherever it stands: nearly all of it warm, some of it near white, some red
  (the volcano's stand on BN6's own blob and were shaded grey). The white a
  body flashes as it is hit counts a quarter.
- **On the ground** its light is laid in cells of 4 columns by 2 rows, spread,
  and added by the ground's place, so it runs under who stands before it. The
  cells stay on the world while the camera moves: eased from frame to frame on
  the picture, the light trailed behind who threw it. It rises by two fifths
  of the way in a frame and falls by a sixth, so what flickers lights
  steadily.
- **On who stands in it** seven tenths of it, and none of what shines is
  itself lit or shaded.
- **The pads** shine a little with every pixel they have.

## The picture

`voxel_draw.c`: at the screen's scale (past 4x at half of it, the screen
scaling it up by two) each pixel of the world is a whole square, as with the
lighting off. The sky, or a battle's backdrop, lies a little out of focus:
each of its pixels a mean of the five about it each way, taken in light (their
squares: as plain numbers a grid's bright lines went grey), and drawn smooth,
and so is the glow over all of it. Nothing else is blurred, and nothing is
darker toward the picture's edges.

The world's colours go through the GBA's screen's colour correction
([the GBA's screen](lcd.md)) as the frame's sprites do; its frame
blending is not applied to them. On the [Glitch layer](../game/glitch-layer.md)
each band draws the tears and the copy's pulse into the world before
the lift. The borrowed tiles go through the same colour table.

## What the first look got wrong

Frames of the same moment, plain, in the first look and in this one, were laid
side by side on 33 scenes (the owner's call of 25 December 2026). Named there,
and gone:

- The lower camera drew the net's pixels at a height of their own: rows doubled
  or left out, straight lines in steps, the picture soft beside the town's.
- Whoever stood had two shadows: BN6's blob, black and hard, and beside it a
  smear without a shape that did not touch their feet.
- The sky was darkened about every platform, a brown cloud along the Net
  Cafe's floor.
- The floor's kinds were told by the art, so a platform's side was light and
  dark in blocks.
- What was far from MegaMan was out of focus, faces in the same room too, and
  the corners were dark: on a picture this small that reads as dirt.
- A shadow took all of a colour's channels alike, so it went grey.

Weighed and left out: reflections in the floor (it is drawn as metal, glass
and grass alike), a sky darker than BN6's (each area's colour is its own),
shadows of the scenery (below).

## A film's take

A trailer's take has no HUD over the world
([`--film`](../devtools/headless-shot.md)). The light is laid on what the
frame shows, and under the HUD that is the HUD: in 0.30.0's cut MegaMan stood
without his head for as long as BATTLE START! was over it, until somebody
looked at the shot frame by frame. `voxel_bare.c` reads a battle's frame again
with the HUD's sprites switched off, and gives whoever stood under one, or
under a window of BG0, their own colours from the sprites' palettes. A
player's picture has the HUD in front of that and pays for none of it.

## Its cost

Half the first look's. Measured in the running game on 25 December 2026, the
same 900 frames of a layer, the picture at 2x (480x320), a frame's time as
`--frame-log` says it, on an 8-core Ryzen 9 7940HS:

| The cores it may use | The first look | This one |
|---|---|---|
| all | 1.9 ms | 1.2 ms |
| four | 3.8 ms | 2.0 ms |
| one | 11.6 ms | 5.4 ms |

What makes it so:

- **What shows, no more.** The world is read over 256x184 pixels, a little more
  than the frame (the lower camera needed 432x368, later 249x210 of them).
- **The floor kept.** The layer's floor under the frame (some 97,000
  cells, each asked of the layer) is made once a layer and moved
  with the camera, only the rows and columns it brings in asked for
  (`netmap_serial` says when the layer is another).
- **Reads by the row.** The backgrounds are read a screen entry and a row
  of its tile for every eight pixels (`gba_tiles.h`), video memory copied
  whole (`emu_read_bytes`), and every colour the world shows comes from a
  table of the 32,768 made once for each colour correction and town hour.
- **Shadows by who throws them.** Each is made once over its own few hundred
  cells of the ground, not looked for from every pixel of the floor.
- **Frames that are shown.** A frame the loop plays to catch up, not shown,
  keeps the last one's world, as the core makes no picture for it either.
  With one made for it too, a system a little short of time spent it on
  two worlds for each one shown, and stayed at 30 frames a second.
- **Threads that stay awake.** The passes' rows (or columns) are handed
  out a few at a time from a counter to the workers (a core each but the
  game's, seven at most) and the game's own thread; a worker waits for the
  next pass awake for half a millisecond, spinning a moment and then
  yielding its core, before it sleeps. Woken from sleep for each pass, the
  workers came late to most of them: four threads did the frame in 3 ms,
  one in 4 (the first look's).

Where a frame takes over 11 ms for a second, the picture is made a scale
smaller for the rest of the session and the screen scales it up
(`voxel_scene.c`). `--frame-log` (`frame_log = on` on a device) adds
depth lighting's time and scale to its line each second.

## Open

- Speed on a handheld is not measured; `frame_log`'s line says it.
- Scenery casts no shadow: a tower, a cafe's table, a tree is art in the map's
  layers, and nothing says how high it stands. A stair's ramp is taken as
  even, and casts none.
- The world skips the frame blending and a liberation's panel tints.
- The wide-screen picture the whole tile map allows.

## Checked

`tests/test_voxel.c` (in `build.py test`), on video memory and scenes of the
test's own making: the two readers (a tile, a sprite, priorities, who is
behind whom, a blended sprite, a pad's halves, a blob, the sprites past the
screen's edge, a fade, the map's place, a battle's backdrop), the lift (a
raised floor, a side, scenery, a stair's height, one body under what covers
it, on their blob, in the air, cut by the edge, the HUD and a battle's marks),
the shadows (where one falls and where none does, a box's, the front layer's,
on who stands in one, and that of somebody of ours equal to BN6's own pixel
for pixel), the sides, the lamps (the floor lit, the light left
behind by none, a flame and somebody bright), the sky, the world's pixels
whole at 3x, a fade to white over the lit picture (white alone at its end,
each pixel halfway at half of it), a flash over the field and the sky alone,
and a film's frame without its HUD (who stood under a sign or a window whole).
Each of sixty-four single lines of the renderer broken on purpose makes one of
them fail. On a layer the redrawn map
equals the frame's own pixels wherever a map layer shows (26,538 of 26,538 on
a Sky Area layer, 14,350 of 14,350 on RoboDog Comp, measured with a dev print
since removed).

`tests/scenarios/depth_lighting.py` holds where it runs, by the state's `lit`: a
layer, not the PET over it, a battle to its results, Lan's room, and ChargeMan's
train, which rode unlit from its first day until 25 December 2026. `litours`
counts those of ours whose shadow it has: four about a lost Navi, GutsMan alone
as he swings into the battle.

To see it as it moves, film it ([`--film`](../devtools/headless-shot.md));
`--depth-lighting debug` shows what each pixel was taken for.