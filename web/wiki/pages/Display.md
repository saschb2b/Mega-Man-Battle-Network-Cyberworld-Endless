---
title: Display
summary: How Cyberworld Endless shows the game's 240x160 picture: its scale (Auto, Integer, Fill, Stretch), fullscreen, Smooth motion, the GBA screen's colours and frame blending, LCD 3x, Depth lighting and the New 3DS's 3D depth.
categories: Setup, Options
sources: docs/GUIDE.md, docs/engine/lcd.md, docs/engine/voxel.md, docs/engine/stereo.md, docs/engine/settings-screens.md, src/core/display.c, src/core/options_text.c
redirects: Screen
image: shots/options-display.png
caption: Options' Display page
infobox:
  Picture: 240x160, the GBA's, at 60 frames a second
  Scale: Auto (the default), Integer, Fill, Stretch
  The GBA's screen: Colour correction, Frame blending, LCD 3x
  Lighting: Depth lighting; 3D depth on the New 3DS
  Set in: [[Options]] › Display
---
**Display** is the first page of [[Options]] and sets how the game's picture is shown. The picture is the Game Boy Advance's, 240x160 pixels at 60 frames a second, and as it comes it is scaled by a whole number so that every pixel stays sharp and the same size. Everything else on the page is off until it is turned on.

## Scale

The picture is scaled by a whole number: 5x on a 1280x960 screen and 6x on a 1920x1080 screen, with black borders around it. Where a whole number would leave it a quarter smaller or more than the screen allows, it fills the screen instead, each pixel's edge a little soft: on a 640x480 screen it is 640x427 rather than 480x320. That is **Auto**, the default. The **Scale** line has the other ways, changed at once and kept:

| Scale | The picture | `settings.ini` |
| --- | --- | --- |
| **Auto** | Whole pixels, filling a small screen | `screen = auto` |
| **Integer** | Whole pixels everywhere, every pixel the same size | `screen = whole` or `integer` |
| **Fill** | As big as the screen holds, its shape kept. On a wide screen that is the screen's whole height: 1620x1080 on a 1920x1080 screen, rather than 1440x960 | `screen = fill` |
| **Stretch** | The whole screen, no border at all, the picture pulled from the GBA's 3:2 to the screen's shape: on a 16:9 screen, about a fifth wider than the game drew it | `screen = stretch` |

Stretch is never a default: only the player chooses it. On a PC the window keeps the same rules as it is resized.

### Upright phones

![A phone held upright: the picture as wide as the screen](shots/phone-upright.png)

A phone held upright shows the picture as wide as its screen over the touch controls, filled as Auto fills a small screen (1080x720 on a 1080-wide phone, rather than 960x640), wherever the controls keep their size; Integer keeps whole scales there too. On its side the picture keeps its whole scale beside the controls. While the touch controls are shown they keep their room, so Fill and Stretch take the screen once they are away, with a controller in hand.

### The New 3DS

The [[New_3DS]]'s top screen is 400x240, where 1x is the only whole scale. It fills the screen's height at 1.5x by default (Fill); Integer shows the picture at 1x, and Stretch over the top screen's whole width.

### The browser

The [[Browser|browser]] player sizes the picture itself, at the largest whole scale its window holds, and has no Scale line.

## Fullscreen

On a PC, **Fullscreen** puts the game borderless over the whole screen, as F11 or Alt+Enter do, and the game opens as it was last left (`fullscreen = on` or `off`; `--fullscreen` or `--window` on the command line come first).

## Smooth motion

The game runs at the GBA's 60 frames a second. A 60 or 120 Hz screen shows every frame for the same time; a 90, 144 or 165 Hz one (a Steam Deck OLED, many PC monitors) shows them for one refresh or two in turn, which reads as a slight judder. **Smooth motion** mixes the two latest frames at each refresh instead: motion is even, a little blurred, and a frame later (`smooth_motion = on`). The browser player's menu has it too, and the two keep in step. A screen at 60 or 120 Hz, or one that follows the game (FreeSync, G-Sync), does not need it. The New 3DS has no such line: its screen keeps the GBA's pace.

## The GBA's screen

![The colour profiles side by side](shots/gba-profiles.png)

A GBA's own screen showed the game darker and softer than a modern screen does, and each frame faded into the next. Three lines bring that back, as RetroArch's mGBA core and its shaders do it.

| Line | Choice | What it shows | `settings.ini` |
| --- | --- | --- | --- |
| **Colour correction** | **GBA** | mGBA's Color Correction: a GBA screen's darker, softer colours | `colour_correction = gba` |
| | **VBA** | The GBA's colours as VisualBoyAdvance showed them, darker still in the middle tones | `vba` |
| | **DS** | The game on the first DS's screen: dimmer whites, softer colours | `nds` |
| | **PSP** | A PSP 1000's or 2000's screen: as bright as the game's own, its reds and greens warmer | `psp` |
| **Frame blending** | **Simple** | mGBA's Interframe Blending: each frame half and half with the last | `interframe_blending = simple` |
| | **Smart** | That, only where a pixel flickers | `smart` |
| | **LCD** | Its LCD ghosting: each frame fading out over the next four | `lcd_ghosting` |
| | **LCD fast** | A lighter one with a longer trail | `lcd_ghosting_fast` |
| **LCD 3x** | **On** | RetroArch's lcd3x shader: each pixel striped red, green and blue with a dark line through each row, the picture a little darker. It looks best at a scale of 3 or more; not on the New 3DS | `lcd3x = on` |

VBA, DS and PSP are libretro's handheld colour shaders as RetroArch runs them. Colour correction changes everything on the game's screen: the map and the game's own PET screens with the game's picture, so Options shows it as it is chosen. Frame blending changes the game's picture alone. Neither touches the [[ROMs_screen|ROMs screen]], SAVES or the touch controls.

## Depth lighting

![Depth lighting on](shots/depth-net-30.png)

**Depth lighting** lights the world as the game runs, on the net, in town, in battle and on ChargeMan's train. Everybody has a soft shadow in their own shape. Platforms have a lit and a dark side. Flames, crystals and a charged buster light the floor around them, and the sky behind lies a little out of focus. The game's pixels stay where they are and as sharp as without it. The HUD, chat boxes and BN6's menus are not lit. It is off until it is turned on (`depth_lighting = on`), and not offered on the [[PS_Vita]] or the [[PSP]].

### 3D depth

On the New 3DS the same line is **3D depth**: the 3D slider gives the picture depth, the world going back into the screen and MegaMan and the viruses with it, the HUD and chat boxes at the screen. It is on as it comes (`depth_3d`); off, the slider does nothing.

## The scene beside the lines

Under the page's lines, a battle of BN6's own plays beside the note on the line under the cursor, through every Display setting as it stands, so a line's effect is seen as it is turned. Each line has its scene: MegaMan, a Mettaur, a Piranha and a Puffy trading shots for the colours, LCD 3x and the scale; a Mettaur's wave hitting MegaMan, who flickers, for Frame blending, which a still picture could not show; MegaMan stepping across his row under a moving sky for Smooth motion.

It is BN6 itself, run on a second GBA of the game's own from the player's ROM, unheard, and only while the page is shown. On the New 3DS, whose memory holds one GBA, the paused game shows there instead.

## History

- {{v|0.4.0}}: Smooth motion.
- {{v|0.14.1}}: Fill and Stretch.
- {{v|0.19.0}}: Colour correction, Frame blending and LCD 3x.
- {{v|0.21.1}}: Depth lighting.
- {{v|0.22.0}}: 3D depth on the New 3DS.
- {{v|0.30.0}}: Depth lighting's new look: the game's own sharp pixels, one shadow each, light from what shines, and ChargeMan's train lit.

## Gallery

![Colour correction off](shots/gba-off.png)
![GBA](shots/gba-gba.png)
![VBA](shots/gba-vba.png)
![DS](shots/gba-nds.png)
![PSP](shots/gba-psp.png)
![LCD 3x](shots/gba-lcd3x.png)
![Frame blending on a flickering MegaMan](clips/gba-blend.gif)
![Depth lighting off](shots/depth-net-off-30.png)
![On a New 3DS](shots/3ds.png)
