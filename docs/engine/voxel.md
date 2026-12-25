---
type: Feature
title: "Depth lighting: the world lit in 3D"
description: "Options' Display's Depth lighting (off by default, `depth_lighting` in settings.ini; the code's `voxel_` files, its first name) lights the world as the game runs, on the net, in town and in battle (a sun with soft shadows, shaded sides, a glow, what is far out of focus), and on a net layer rebuilds the picture as columns under a camera a little lower than BN6's: how a frame is read, lifted over the layer's own floor, lit and drawn at the screen's scale, what it costs a frame, where it runs, what it leaves alone, and what is still open."
tags: [engine, display, options, voxel]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-25T02:32:05Z }
sources:
  - id: reference-mod
    resource: "https://github.com/scottcandy34/DramaticShapeVoxelMod-latest"
    title: "Dramatic Shape Voxel Mod (a Lua mod for a Game Boy recompilation): the owner's reference for the look, its README and the heads of lib/Voxel3D.lua and lib/TileShape.lua read on 2026-11-12; no code of it is used (it forbids redistribution)"
  - id: gbatek
    resource: "https://problemkaputt.de/gbatek.htm#gbalcdvideocontroller"
    title: "GBATEK, LCD Video Controller: BGxCNT, the scroll, OAM's attributes, BLDCNT, BLDALPHA and BLDY, which gba_layers.c and gba_world.c read"
---

# Depth lighting: the world lit in 3D

The owner's first step of a visual sweep (2026-11-12): a mode, off by
default, that turns BN6's isometric world into something
three-dimensional and well lit, after a voxel diorama mod for another
game (the reference above). Options' Display has the line **Depth
lighting** ([the panel's rules](ui.md); it sits under [the GBA's
screen's lines](lcd.md)), kept as `depth_lighting = on` in
`settings.ini`; `--depth-lighting on|off|debug` on the command line sets
it over that. It is not offered on the Vita, nor on the 3DS, where the
same line is the 3D screen's [3D depth](stereo.md) instead.

It began as "voxel mode", and the code keeps that name (`voxel.h`,
`voxel_scene.c`, `--voxel` and `voxel =` still read): the owner renamed
what players see on 2026-11-13, since no voxels are made, only each pixel
given a place and lit.

It is the owner's exception to two of AGENTS.md's rules, and only while it
is on: the picture is no longer BN6's 240x160 at a whole scale (it is
drawn anew at the screen's scale), and the map is drawn by us rather than
by BN6. Nothing of the game's is kept or embedded: every frame is made
from the core's video memory of that frame.

## Where it runs

Wherever BN6 shows a map or a battle (`voxel_scene.c`'s `scene_now`):

| Scene | How |
| --- | --- |
| A generated layer | its own floor known (`netmap_floor_at`): slabs, sides, stairs, the camera lower (25 degrees) |
| The town, Lan's room, Lan's HP, any other map | no floor of ours: all of the map lies flat under BN6's own camera (30 degrees, every pixel where BN6 puts it), its people and furniture standing on it and casting shadows, the town's hour on it |
| A battle | the same, the field from the backgrounds' screen maps (a battle has no tile map), nothing out of focus |

Not a battle's first frames, BN6's menus, a liberation's board (its
panels' tints are the picture's) or a visit to another's Square: those
show as they always do. The owner asked for the town and battles on
2026-11-13, after a first version that drew layers alone.

The HUD stays BN6's own pixels on the canvas, and so does everything the
engine draws over the picture; the canvas is clear where the world
shows, and the platform lays it over the voxel picture
(`platform_set_under`). That picture goes under any present that shows
its frame: with smooth motion on, the present comes after the frames it
mixes have ended, so the picture of the last frame or the one before it
is taken. Held to the frame under way alone, the world showed black
there and only the HUD drew (0.22.0 to 0.27.0, reported on Windows on
2026-12-12). The HUD is: BG0; BG3 where its priority puts it
before BG1 and BG2 (`gba_bg3_front`: a battle's Custom screen, measured
there as priority 1 over the field's 2 and 3, where a net map's BG3 is
the sky at priority 3); a sprite on either; a sprite all in an open chat
box's rows, or in a battle's first 40 rows (its gauge and emotion window);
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
  affine sprites, 1D and 2D mapping, their priorities). Voxel mode takes
  the sprites and the HUD from it. A layer's lower camera shows some rows
  over the frame and under it, so there `gba_obj_past` reads the sprites
  past its edge too, 24 rows up and 64 down. BN6 keeps a piece of somebody
  in OAM while its y is -32 to 192, and parks the entries it has no use
  for at (0, 240) as `00F0 0000 0C00`, whose tile 0 can hold somebody's
  pixels (both measured on five layers, where every piece past the edge
  had priority 2).
- `src/gfx/gba_world.c`: BG1 and BG2 (the map's two layers) drawn from
  the map's **whole** tile map in RAM (`BN6_MAP_TILEMAP`), so that more
  of the world than the frame holds can be shown, with BG3 (the sky,
  wrapped) or the backdrop behind; BLDCNT's alpha and fades applied.

Where the frame lies on the tile map is found by matching: the screen
map BG1 shows (31 x 21 tiles) is looked for in the tile map, and the
place kept as an offset from the camera (verified on RoboDog Comp: the
screen's tiles equal the tile map's at +81, +2 tiles, no mismatch).
The camera itself is BG1's scroll taken as the place nearest MegaMan
modulo 256: a map's scroll is its camera's plus a multiple of 256 that
differs by area (seen: +256 on one area, +512 on another).

## The lift

The lattice is the frame's own: column x, and **ground row** gy, the row
a point shows in were it at height 0; a point h high shows h rows above.
`voxel_scene.c` lays the layer's floor over it (`netmap_floor_at`, each
level's panels), and `voxel_lift.c` sorts every map pixel:

| Kind | Rule |
| --- | --- |
| A floor's top | its ground point lies on a panel the layer draws as floor (the raised level first; walled-off floor too) |
| A stair | its ground point lies on a stair's two panels and the ramp stands there as high as the pixel shows it (`netmap_stair_height`: even from the foot to the rise) |
| A slab's side | art the floor does not explain, a run of under 28 rows down its column right under a top, the void under it, no deeper than nine in ten of the window's such runs (plus 2 rows), and no scenery within 8 columns beside it |
| Scenery | any other art the floor does not explain: the platforms pasted beside the way, lying flat on the ground |

A first rule took every unexplained pixel within 40 rows under an edge
for a side, and a second told floor art by its tiles; both left blocks
of wrong light on the scenery's platforms (the owner, 2026-11-12, on a
Sky Area layer with a stair), and stairs taken as floor of both levels
broke in two under the lower camera.

A sprite of the last priority (3) lies on the floor and is drawn as part
of it, under whoever stands there, and so does a pad. The engine draws its
pads at 2, as people are ([Floor sprites](../rom/graphics.md)), so
`src/emu/floor_sprites.c` finds them by their objects, whose centre the
engine shifts back by 64: a pad's pieces are the last run of 32x32 entries
on a grid about its place, in a palette of their own (measured: the ring's
two at (-32, -14) and (0, -14) on four layers, the six of the gate in Lan's
HP). The owner had seen a pad stand up and float before the first rule, and
from 21 December 2026, when the pads went from 3 to 2, until the 25th they
all did again.
The others are joined into bodies (8-connected) standing on the ground row
of their lowest pixel; one in the air stands over the floor found within
28 rows under it. A blended sprite (BN6's shadow blob) is left out: the
sun casts its own. Whoever the frame's edge cuts goes on past it and
stands on their own feet there. Until 25 December 2026 a body ended with
the frame, so on a layer a head was cut flat some seven rows under the
picture's top, and whoever came in from below stood cut at the knees with
floor in front of them (found filming 0.30.0's trailer, in a firestorm).

## The light and the camera

`voxel_light.c`: a sun from the front left. Each pixel loses the sun to
what stands between it and the sun (the sprites' outlines, three rows
deep, a raised level's slabs, a stair), less the farther the shadow has
travelled (to a quarter over 120 steps), and the shadow's edge is spread
over two pixels each way; a shadow leaves 62 hundredths of the light.
Sides are darker than tops and darker the deeper under their edge, the
floor a little darker where a body stands. A first version cast hard
shadows that left half the light: too harsh (the owner, 2026-11-13).
The blob BN6 lays under who stands (a sprite of one colour, wider than
high) lies on the floor with the pads.
`voxel_draw.c`: each pixel becomes a face (a top a ground row deep, a
side or a sprite's pixel a row high) projected through a camera at
`--voxel-pitch` degrees (BN6's is 30; 25 as it comes), with a z-buffer;
seams of up to two voxels between a top and its side closed (they showed the sky in dots under the lower camera; the owner, 2026-11-13); then the sky softened and dimmed under the floor (as far as the picture's edge since 25 December 2026: its first 8 columns and 13 rows, where the shadow's source lies outside it, had stayed light, a straight line down the NetCafe's), a glow off the bright
panels, what is far from MegaMan out of focus, and a vignette. Past 4x
the picture is made at half the screen's scale.

BN6 fades to white by its palettes (a battle's way in, a jack-in out of
Lan's room, the arrival after it), so the frame's colours come already
lifted. The light and the lens are for what lies under that: each factor
above works on a pixel less the **veil** (`VoxLook`'s `veil`), and the
veil goes back on top as it was. It is what the darkest of the palettes'
512 entries shows as, since the fade lifts every one of them alike, the
unused black ones too ([measured](../rom/game-state.md)); taken through
the colour table, it has the screen's correction and the town's hour in
it. Until 25 December 2026 the light darkened the white itself: the 72
frames BN6 holds it before a battle showed the field's backdrop as a grey
pattern, and the 20 of a jack-in's flash Lan's room as white card with
grey shadows, the darkest pixel at 100 of 255 (found in the trailer's
cut).

## Its cost

Measured on the development machine (16 cores) on a layer, the picture
at 2x (480x320): 1.6 ms a frame, against 10 ms before the work of
2026-11-14 (whose first version also gave up its scale under the budget
below); 2.0 ms with four threads held to four cores, a handheld's shape,
and 1.2 ms there at 1x; 1.6 ms in town, 2.1 in a battle. The picture is
the same as before to a few shades (24 of 153,600 pixels past 8 levels at
2x, where the seams are closed in another order and the last pass rounds
in whole numbers). What made it so:

- **What the camera shows, no more.** The window about the frame (for a
  lower camera or a zoom) is read, lifted, lit and drawn only as far as
  the camera can show it (`voxel_span`, from the lowest a side hangs to
  the raised floor's rise): 249x210 of the window's 432x368 under the
  camera as it comes. A camera that makes the near larger (`--voxel-depth`)
  still takes the whole window.
- **The floor kept.** The layer's floor under the window (a few hundred
  thousand cells, each asked of the layer) is made once a layer and moved
  with the camera, only the rows and columns it brings in asked for
  (`netmap_serial` says when the layer is another).
- **Reads by the row.** The backgrounds are read a screen entry and a row
  of its tile for every eight pixels (`gba_tiles.h`), video memory copied
  whole (`emu_read_bytes`), and every colour the world shows comes from a
  table of the 32,768 made once for each colour correction and town hour.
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
  one in 4.
- **Loops that run straight.** The last pass in whole numbers, a pair of
  channels at a time, with each column's and row's taps made once; the
  blurs down the columns a row at a time and across four rows at a time;
  the seams closed by runs; the faces drawn in bands of the picture's rows
  (each band only the window's rows that reach it, in one thread's order,
  so ties fall alike).

Where a frame takes over 11 ms for a second, the picture is made a scale
smaller for the rest of the session and the screen scales it up
(`voxel_scene.c`). `--frame-log` (`frame_log = on` on a device) adds
depth lighting's time and scale to its line each second.

The world's colours go through the GBA's screen's colour correction
([the GBA's screen](lcd.md)) as the frame's sprites do; its frame
blending is not applied to them. On the [Glitch layer](../game/glitch-layer.md)
each band draws the tears and the copy's pulse into the world before
the lift. The borrowed tiles go through the same colour table.

## Open

- Speed on a handheld is not measured; `frame_log`'s line says it. The
  soft layers' blurs (a quarter millisecond here) are bound by memory, in
  floats; the lift's bodies and the faces' heights stay on one thread.
- Scenery that stands (a tower's art in the map's layers) is painted
  flat; a stair's ramp is taken as even, and casts no shadow.
- The world skips the frame blending and a liberation's panel tints.
- The engine's own marks over the world (the Net Square's visitors, a
  liberation's pieces) are placed for BN6's camera, not the lower one.
- The wide-screen picture the whole tile map allows.

## Checked

`tests/test_voxel.c` (in `build.py test`): the two readers on video
memory of the test's own making (a tile, a sprite, priorities, a blended
sprite, a pad's halves, the sprites past the screen's edge, a fade, the
map's place), the lift (a top, a side, the scenery, a stair's height, a
body on its feet, one the edge cuts, the HUD), a shadow behind a body, a
fade to white over the lit picture (white alone at its end, each pixel
halfway at half of it), and the camera (BN6's angle leaves every pixel in place; a lower one
brings the floor's rows closer). On a layer the redrawn map equals the
frame's own pixels wherever a map layer shows (26,538 of 26,538 on a Sky
Area layer, 14,350 of 14,350 on RoboDog Comp, measured with a dev print
since removed).
