---
type: Feature
title: "3D depth: the 3DS's 3D screen"
description: "Options' Display's 3D depth on the 3DS (on by default, `depth_3d` in settings.ini) gives the picture depth through the 3DS's own 3D slider: the moving background deepest, the floor tilted back by its rows, what stands on it (MegaMan, viruses, people) upright at its feet's depth, the HUD flat at the screen; how each pixel's part is read as a frame ends and carried in its alpha, how the GPU draws each eye in layers from the frame's own texture, looked at on a computer, what it costs, the two versions before it, and what is still open."
tags: [engine, display, options, 3ds]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-25T02:32:05Z }
sources:
  - id: charge
    resource: "https://github.com/saschb2b/Mega-Man-Battle-Network-Cyberworld-Endless/issues/1216"
    title: "pvanstra's second MegaMan behind the charging buster"
  - id: chip-order
    resource: "https://github.com/saschb2b/Mega-Man-Battle-Network-Cyberworld-Endless/issues/1217"
    title: "pvanstra's split CHIP ORDER heading"
  - id: battle-overlap
    resource: "https://github.com/saschb2b/Mega-Man-Battle-Network-Cyberworld-Endless/issues/1218"
    title: "pvanstra's photographs of overlapping viruses and HP in Custom and PAUSE"
  - id: ground-contact
    resource: "https://github.com/saschb2b/Mega-Man-Battle-Network-Cyberworld-Endless/issues/1158"
    title: "pvanstra's report of ground viruses floating above their shadows on a New 3DS"
  - id: ground-mockup
    resource: "https://github.com/saschb2b/Mega-Man-Battle-Network-Cyberworld-Endless/issues/1158#issuecomment-7677608979"
    title: "pvanstra's mockup of ground contact on both sides of the field"
  - id: libctru
    resource: "https://libctru.devkitpro.org/gfx_8h.html"
    title: "libctru's gfx.h (gfxSet3D, gfxIs3D) and os.h (osGet3DSliderState), as installed in the 3DS build's image (docker/Dockerfile.3ds), read on 2026-11-14"
  - id: citro3d
    resource: "https://github.com/devkitPro/citro3d"
    title: "citro3d's C3D_RenderTargetSetOutput (a target for the top screen's right eye) and citro2d's C2D_DrawImageAt, as the 3DS's present already uses them"
---

# 3D depth: the 3DS's 3D screen

The owner, 2026-11-14, with [depth lighting](voxel.md) made fast: "the
perfect entry to add an additional way to enable 3d mode on a 3ds to give
everything some depth". Depth lighting itself is too heavy for the 3DS's
ARM11 cores; its 3D screen is the 3DS's own way to give the picture
depth, and needs far less.

On the 3DS, Options' Display's depth lighting line is **3D depth** ([the
panel's rules](ui.md)), on as it comes (the owner's call, 2026-11-14: the
slider is the switch a 3DS player reaches for, and costs nothing down),
kept as `depth_3d` in `settings.ini`, a key of its own: builds before it
wrote `depth_lighting = off` into every `settings.ini`, the 3DS's too,
where no line could set it, so the 3DS reads `depth_3d` alone. START's
DEFAULT puts it back on. On, the screen is put in 3D (`gfxSet3D`) and
the 3D slider sets how deep the picture goes; at the slider's bottom the
screen shows the left eye alone and nothing is sorted. Off, the screen is
not in 3D and the slider does nothing. Its notes: "The 3D slider sets the
world's depth" and "The picture flat, as BN6 draws it".

## What goes where

Nothing comes out of the screen: the picture goes back into it, so the
HUD, at the screen, is never behind what the world shows, and the
picture's edges never cut through something in front of them. The
owner, 2026-11-15, of the version that tilted the whole picture by its
rows: "it seems to just tilt the layer. yet no elements really reflect
their z axis state as 3d depth", and "we don't need pixel based 3d. just
giving the elements, player, and moving background some real depth".
So the picture is three kinds of thing, each at a depth of its own:

| What | Its depth (the eyes' parting with the slider at its top, in the frame's pixels) |
| --- | --- |
| The moving background: BG3 on a net layer and BG1 behind a battle's field (mGBA's tag on each pixel of the core's picture, that layer's or the `0xFC` backdrop's; in a battle BG3 is the Custom HUD and never sky, issue #1102) | Tilted back by its rows behind the map: 5 at the last row, 10 at the first |
| The map: the floor's backgrounds, the sprites lying on it (priority 3, [the engine's pads](voxel.md#the-lift), and the one-colour blob BN6 lays under one who stands), blended ones, and what the engine draws over the game | By its row, tilted back as BN6's camera looks down on it: 0 at the last row (at the screen, as the HUD), 7.5 at the first, the background 2.5 to 5 behind it at every row |
| What stands: each sprite drawn plainly (not blended, not lying), outside the HUD's places; sprites that touch or overlap joined into one body (a Navi's or a virus's parts) | Upright, the whole body at the map's depth under its feet (its box's last row): its head no deeper than its feet |
| The HUD's sprites: priority 0-1 sprites in the HP/PET corner (`0..48`, `0..36`), sprites in an open chat box's rows, priority 0-1 sprites and the priority-2 Emotion Window in a battle's top 40 rows (so jumping enemies like Quaker stay 3D bodies), and priority 0-1 sprites over flat HUD cells (the Custom screen's cursor and buttons, chat portraits) | Flat, at the screen, trimmed to their opaque pixel bounds and merged by row band; sprites already covered by flat cells add no extra rects |
| BG0's tiles (the chat's text) and those of a BG3 in front of the map's backgrounds (a battle's Custom screen) | Flat, at the screen, each 8x8 cell of the frame with a pixel of theirs |

In town and Lan's HP the background stays with the map. A net layer,
another map and a battle keep their depth during dialogue and chip
selection (issues #1089 and #1090). A menu, a liberation board and a
visit to another Square stay flat. HUD backgrounds covering two thirds
of the picture make a map flat. A battle uses a higher threshold so
the stage still shows around the Result window.

An engine screen can hold the core on the last frame of a map. Its
sprite mask cut through the O in CHIP ORDER while choosing from
ProtoMan's folder (#1217). `stereo_scene_frame` checks what covers the
picture at draw time, including the first frame of a pick, the closing
halves of ROUTE, the Battle Lab while its field loads, the Den, a cafe
game or [a friend's scene on a dive](../game/friend-duties/four-jobs.md)
with their wipes, the map panel, the PET's own screens drawn by the
engine, Options and the quit question. Both eyes see the same canvas
until the screen clears.
A card or a jolt that moves the whole picture off its mask also draws
flat. None of these checks reads the running core.

## Falling snow

[December's storm](../game/seasons/december.md) is the exception to the
front BG3 rule. Counting a flake as a HUD tile pulled whole patches of
pavement and people to the screen as the storm moved. A capture by the
plaza counted 105 flat cells from the weather alone.

With depth on, `stereo_scene_weather` leaves BG3 out of mGBA's drawing
while [the snow effect](../rom/net-maps.md) runs on the map. The game
keeps scrolling it and playing the wind. After the frame,
`stereo_snow_read` reads the visible tiles at that scroll, including
partial tiles at the edges. The HUD scan sees a copy of the registers
with BG3 off. In the same capture the weather now accounts for zero
flat cells.

Three tiles share the first eight rows of the unused battle floor strip.
The GPU draws their visible copies after the bodies and before the HUD,
at the same coordinates for both eyes. Clear pixels leave the scene
underneath at its own depth. The stereo capture on a computer composes
the same tiles. With the slider down the core draws the storm as usual.

## How a frame is drawn

`src/gfx/stereo.c` says what is flat and what stands;
`src/emu/stereo_scene.c` reads it; `src/emu/emu_picture.c` marks each
pixel's part; `src/core/present_3ds.c` draws the eyes.

1. **What is flat and what stands, as the frame ends.** On the New 3DS
   the GBA core runs the next frame on its own core while this one is
   drawn ([3ds/README.md](../../3ds/README.md)), so the drawing must not
   read the game: a read would wait for the next frame. A step after each
   frame the core ends (`emu_after_frame`, as the frame's picture is taken
   in) reads the sprites' table and the backgrounds' VRAM where the core
   keeps them (`emu_memory`: copying their 65 KB cost the 3DS a
   millisecond a frame) and the IO registers, and from them (`stereo_analyze`,
   sharing a single `gba_obj_boxes` OAM scan) the HUD's sprites' boxes and
   the cells of BG0 and a BG3 in front that have a pixel, then the standing
   sprites' pixels, each one's own (`gba_obj_pixels`), and their boxes
   joined into bodies where they touch (48 at most, the rest joined to the
   last). Row bands of identical flat spans (`Present3dsBand`) are
   precomputed once whenever `flat` changes rather than rescanned on every
   frame.
2. **Each map pixel's part in its alpha.** The picture is turned into the
   3DS's texture order a pixel at a time already; in 3D each pixel's
   alpha says its part: a standing sprite's 0xFF, the moving
   background's 0x00, the map's 0x80. What the engine draws over the
   picture on the canvas lands at 0xFF.
3. **Each eye on the GPU on a map.** The canvas's picture is the GPU's
   texture; each eye is drawn from it with replacing blending (the
   alpha the GPU tests, not one it blends by):
   - the background (an alpha test passing at or under 0x40, `GPU_LEQUAL`,
     so `GPU_LINEAR` leaves no gap at 0x40): over world spans alone, first
     at the map's shear with exact-texel-centre edge gap fills (no HUD
     border bleed and no black outer edge wedges), then at its own shear;
   - the map and what stands (passing over 0x40), over world spans alone
     with edge gap fills and sheared as the map (leaving flat HUD out of
     the sheared passes so the HP box, chat box and Custom screen never
     ghost beside themselves);
   - each body (passing over 0xC0: the sprites' own pixels, none of the
     floor in its box and none occluded by flat HUD), unsheared at its
     feet's depth;
   - the flat spans where they are, rows of the same spans drawn as
     one.

   Each eye is scissored to the game's screen rectangle so shifted quads
   never bleed into the pillarboxes, and the left eye's picture goes to
   the top screen's own target, the right's to its right one.

A depth of 1 parts the eyes by 10 of the frame's pixels with the slider
at its top (15 of the screen's at the 3DS's 1.5x), the slider's share of
it below; each eye moves half of that, the left one left. A first parting
of 6 (9 of the screen's) left the slider's part in it too small for the
owner to see.

### The versions before

The first build of 2026-11-14 sorted every pixel on the main core: the
sprites' pixels read and joined into bodies, each standing at its feet's
depth, the engine's drawing found by the canvas's pixels against the
game's, the world behind a body filled, and three layers made and copied
to the GPU each frame. On the owner's New 3DS it held 30 frames a second
with the slider up (59 down): the drawing took 16 ms of the main core's
frame where it took 11, the present 17 where it took 5, against a
16.7 ms frame of which the main core had about half a millisecond to
spare (`log.txt`'s frame lines).

The second tilted the whole world by its rows, one sheared quad, the HUD
flat: it held 60, and the owner saw a tilted picture, nothing standing
in it. This one keeps its quad and gives the elements their depth on the
GPU: the main core marks pixels it already turns into the texture, and
the GPU tests their alpha, drawing the picture two more times and each
body once.

### Battle floor perspective tilt

In a battle (`stereo_battle.c`), BN6's 6x3 panels sit on BG2 (`y = 72..142`
top surface, `y = 143..148` vertical front lip, offset by `BG2VOFS` during
shakes and intro slide-in) over a repeating 256x256 cyber-background on BG1
(mode 0, `size = 0`). With the 3D slider up, battles switch from flat row
shearing to a true 3D perspective stage:

- **BG1 sky** is decoded from VRAM and palette into a repeating 256x256
  `GPU_RGB565` VRAM texture (128 KB, double-buffered for async GX transfers)
  only when its referenced tilemap, palette banks, or tiles change, and
  drawn behind everything at depth `0.78..1.00` (with `BLDCNT`/`BLDY` fade
  tints). Broken-panel holes on BG2 naturally reveal the scrolling BG1
  through the floor.
- **The 6x3 floor** occupies rows `160..237` of the 256x256 top-screen
  texture. It keeps shadows and blended panel effects from the live
  picture. It uses clean BG2 pixels under bodies, banners and flat HUD,
  with holes open to BG1. During a shake, a screen tile can straddle two
  BG2 tiles. The decoder changes tile at the boundary even when the first
  covered pixel comes later. The top surface draws through a single
  projective transform (`C2D_ViewRestore`, back row narrowing to
  `1 / (1 + 0.22 * slider)`, depth `0..0.65`). The front lip stays
  vertical at the screen.
- **Standing bodies** sort from back to front by their projected scale.
  A chip stack over a Navi inherits his depth. The mask gives each
  body a separate number. The old two numbers, shared by alternate
  rows and reduced to one during a banner, let the transparent middle
  of a charge draw a second MegaMan and one virus draw part of another
  (#1216 and #1218). `gba_obj_pixels` paints back to front by sprite
  priority, earlier OAM entries winning ties. Each box draws only its
  own pixels. The GPU tests the exact number with a nearest sampler
  on the same texture. Filtering between two numbers could give the
  number of a third body.
- **Which parts belong together.** Touching sprites of one palette bank
  join. A rule splitting tall groups ending 16 rows apart cut CircusMan
  in two and Gunner's head off (#1122). Separate HP plates at the feet
  distinguish neighbours. For a repeated pose, matching tiles, bank,
  size and column one or two panel rows apart distinguish even the
  pieces that overlap the other enemy. With Gunners at (6, 1) and (6, 2) and
  a Mettaur at (6, 3), Custom's OAM held nine matching pieces per
  Gunner, 24 pixels apart, with the shadows centred at 97 and 121.
  The digits in bank 14 sit in the right part of a plate up to 16
  pixels high. Favour the body centred over those digits when two
  reach the plate. Allow up to 20 rows below the body's bottom and
  a gap of four (Champy's plate ended 18 below him). Checked against
  the OAM of CircusMan, three Mettaurs, Champy and Gunner in
  [a battle on demand](../devtools/battle-on-demand.md).
- **What one eye sees behind another sprite.** An HP number can cover
  the next virus's helmet in the flat picture. Moving the two apart
  would leave a hole the shape of the number. `stereo_battle_patch`
  recovers covered pixels of overlapping bodies, including under
  banners and the top HUD, from the current sprite tiles and palette.
  It borrows the floor buffer before BG2 is decoded. Up to twelve slices
  fit side by side in rows `238..255`, the strip already used for a chip
  stack behind the Emotion Window. Each slice uses its body's exact
  transform and draws with it. If space runs out, remaining slices
  are skipped. The HP plates draw over the bodies, each with its
  enemy's scale and depth.
- **Ground contact** works the same on both sides of the field, as in
  pvanstra's mockup for #1158. A body stands upright at the depth and
  scale of its shadow's centre. Using the last row of the group's box,
  which includes padding and HP digits, lifted viruses off the panels.
  At frame 1320 of a [scripted battle](../devtools/battle-on-demand.md)
  with `01@61/3D@52/01@43`, the back Mettaur's shadow centred on row 84
  while the group's box extended through 99. OldStove's shadow centred
  two rows below the top of its HP plate. The sprite pass already finds
  the one-colour shadows to leave on the floor. Of those centred within
  the plate's columns, the nearest to its top within half its height
  sets the ground row. This keeps three Mettaurs in a column on their own
  shadows even where one touches another's. For MegaMan and for enemies
  appearing before the digits, a shadow in the same sprite group counts
  if its centre falls within the bottom 20 rows of the body. Without a
  match the usual projection still applies.
  With MegaMan charging at (2, 2) in the same battle, the sparks
  included four 32x32 pieces in another bank around MegaMan's
  chest. The 64x64 group takes the shadow just below its centre, even
  if the left edge clips the effect or the Navi blinks out.
- **What the engine draws over a battle.** The canvas starts with
  alpha `0x80`. Writing a timer, a Real-Op control or a fade changes it.
  At upload, `canvas_upload_battle` gives those pixels the same mark
  as a priority-0 banner, and the untouched ones their original mask.
  A single flat pass draws the marked pixels over the stage. ProtoMan's
  times (#1124) stay at the screen without taking the rest of each
  8x8 cell with them.
- **Custom screen and Battle Result continuity:** `stereo_battle_read`
  accepts vertical shifts up to 20 px (covering the Custom screen's `-15 px`
  `BG2VOFS` shift and slide-in/out), and battle mode only switches to
  whole-flat past 90% HUD coverage, so both the Custom screen and the
  centered Result window float flat at depth `0` over the live 3D stage.
- **The flat HUD** (HP, Custom bar, Emotion Window, chip name)
  draws with alpha test off and `C2D_ViewReset()` after the bodies.
  The reset works around the PICA200 dropping the flat pass after
  a batch of three bodies. The marked banner pass follows it.

## A look on a computer

`CYBERWORLD_STEREO_SHOT=FRAME:PATH` saves that frame's two eyes side by
side (left then right, at 2x, the slider at its top). The desktop
capture reads the completed canvas, including screens drawn over the
game. In a battle it builds the floor from the picture before the
engine drew, and holds the changed pixels flat. The software drawing
uses nearest sampling throughout. The 3DS can smooth the floor,
background and HUD at its fractional scale. Two eyes side
by side, or the pair flicked between, show the depth without a 3D
screen ([headless captures](../devtools/headless-shot.md)). On a layer of
2026-11-15 the pair parted the background by 10 of the frame's pixels,
MegaMan by 4 at his head and his feet alike, the floor under him by 4
and its nearest rows by 3, the HP's box by none; in a battle the field's
background stood behind the panels, MegaMan and the Gunner upright on
them. That pair's background was a wall at one depth, and its floor
tilted from 1.5 to 6: the owner, 2026-11-15, on the 3DS: "the moving
background looked good before in 3d. now it just flat". With the
background tilted by its rows again and the floor from the screen to
7.5, the pair parts the background's top by 9, MegaMan by 3 at head and
feet, the HP's box by none.

## Its cost

Nothing with the slider at its bottom (or the line off): `present_3ds.c`
disables `gfxSet3D` when the slider reads 0 so the GPU renders only the
left eye with no right-eye clear, draw, or transfer. With the slider
up, as each frame ends the main core reads the sprites' table and two
maps' cells in place and marks the standing sprites' pixels (a few
thousand), and sets each pixel's alpha as it already turns the picture
into the texture; the GPU draws each eye's picture three times (the
background twice, the map once) and each body's box once, with a few
quads for the HUD's spans and the gaps beside them. A battle adds
the plates, any recovered slices and at most one banner pass per eye.
A screen of BN6's
menus drawn flat costs one quad an eye. `frame_log`'s line on the 3DS
says whether it holds 60 frames a second ([Frame
log](../devtools/frame-log.md)).

Measured on the owner's New 3DS, 2026-11-15: on a layer it held 59, the
GPU drawing a frame in 7 ms; in a battle and at a layer's card it fell
to 35-49, the GPU at 12-15 ms with only 1-3 bodies and 9-16 quads a
frame, and the canvas's blit into its texture taking twice its time
beside it. Neither the quads nor the layers were the cost: the GPU read
the canvas's texture from the main memory, where the GBA core's core and
the main core work, and read and wrote a depth buffer at each pixel it
drew. The texture now lives in VRAM and the targets have no depth
buffer (the picture is drawn in order).

## Open

- Measured on a New 3DS, by its owner: this version's frames on a layer
  and in a battle; how deep is comfortable.
- The raised floor of a layer is the map's by its row, not by its
  height (depth lighting's floor model would raise it, at a cost).
- What the engine draws over the game (a layer's name, the Net Square's
  visitors) is the map's by its row.
- A body's map copy under it, a pixel off at most, shows at its edge
  where the floor's tilt is steepest.

## Checked

`tests/test_stereo.c` (in `build.py test`): what is flat on video memory
of the test's own making (the HP's corner, a battle's top rows and a
chat box's rows by their sprites, BG0's tile and a BG3 in front by their
cells, a standing sprite not), each row's spans (the world, the HP's
box, the world; a row of many spans ending flat), the depths (the map
tilted short of the background, a body at its feet's map depth), the
standing sprites (their pixels marked, two touching joined into one
body, a lying one and a blended one not, the HP's corner not), and the
eyes (the background moved 5 each way, the map at its row's depth, a
body's head moved as its feet, the HP's box the same in both), and in a
battle a Navi's stacked sprites with his HP plate one body, three of a
virus family in one column on their plates three (issue #1122, failing on
the rule before it). For #1158 both eyes project the point at the
shadow's centre to the same place on the body and floor on all three
rows, including a taller shadow. A missing shadow leaves the next row's
alone. Both sides keep their footing with no HP digits in the picture.
The tests for #1216 and #1218 cover all three charging rows, the
winning pixel at a crossing, a stacked pair of tall enemies, the colour
behind a displaced HP number and a shaken panel. Full-depth desktop
captures on 2026-12-16 included the five Gregar Crosses, two and three
Gunners in a column, PAUSE and the duel clock. At seed 15, depth 2,
`--dev quiet,duels=1 --talk official:700`, the chip order capture
at frame 1130 showed identical eyes (#1217).
