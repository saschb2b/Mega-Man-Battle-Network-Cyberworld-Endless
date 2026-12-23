---
type: Engine Mechanism
title: "The loop's pacing: a frame to a refresh"
description: "How the game's 60 frames a second are laid on a display's refreshes (`src/core/frame_pace.c`): a frame to each refresh near 60 Hz, one to every second or fourth at 120 or 240, by the clock elsewhere; what a display is off by let go instead of caught up unshown; what others who play on keep, the sound's share, and how it was measured. Opens with the three causes of a player's \"it lags a tiny bit exploring\", the next layer's making the largest."
tags: [engine, display]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-23T18:45:00Z }
---

# The loop's pacing: a frame to a refresh

"Sometimes it lags a tiny bit exploring", a player wrote in December
2026, "but I figured that's cause of the random generating layout". Three
things of the engine's stopped the picture for a moment as MegaMan walks a
run, and the layout was one of them. This loop was another, and is what
this page is about.

## The three causes

| What | When | How long | Now |
| --- | --- | --- | --- |
| The next layer made on the game's thread | MegaMan steps on an exit pad, the map still up: the picture and the music stood, and then he jacked out | 50 to 155 ms on a computer, four to nine frames, and 100 to 400 more for an area's first; many times that on a handheld | Made once the warp has the screen black, the music playing on ([Leaving a layer](emulation/layer.md#leaving-a-layer)) |
| This loop: frames played and never shown | All the time, more of it the busier the machine | One frame each, 5 to 50 a minute | None on a display near a multiple of 60 Hz (below) |
| The saves' automatic copy, on Android, iPhone and iPad, and the cloud's | Three seconds after each save, as the player walks on | 21 to 30 ms on a computer | Made beside the game ([Portable saves](saves.md), The automatic copy) |

They were told apart by timing every frame of autopilot runs (124,000
frames, 58,000 of them walking) and looking at each whose work took over
3 ms: a layer's making, the copy, the arrival's first card once a start
(up to 4.5 ms), and nothing else on a layer. BN6's own lag, where a frame's
work runs past VBlank ([The core's time](emulation/time.md)), is no part of
it: in 234,622 frames over 118 layers walked all 119 lag frames fell where
MegaMan stood and pressed A.

## What was wrong with the loop

The loop asked the clock for a frame every 60th of a second and presented
each with the display's refresh. A frame the clock was owed was made up
for: one more was played first and never shown, so that a slow phone
keeps the GBA's pace.

No display refreshes 60 times a second. At 59.94 Hz, which is common, the
clock is owed a frame every 17 seconds, and MegaMan and the floor jump by
two steps where it is made up for. Where a frame's work takes more than
half a refresh it is worse: two frames then need two refreshes, and the
debt is slow to clear. A single long frame starts it on a display at 60 Hz
exactly.

The game in a window of its own compositor at a set refresh (GNOME Shell,
headless, on a computer with other work), walking layers for a minute, the
frames' work made longer where the table says so. Frames played and never
shown, a minute, over two or three runs each:

| Display | A frame's work | Before | Now |
| --- | --- | --- | --- |
| 59.94 Hz | as it is | 8 to 14 | 0 |
| 59.94 Hz | 10 ms more | 11 to 23 | 0 |
| 59.94 Hz | 12 ms more, and a long frame now and then | 28 to 34 | 0 to 1 |
| 60 Hz | as it is | 5 | 0 |
| 60 Hz | 10 ms more, and a long frame now and then | 12 to 52 | 0 to 1 |
| 119.88 Hz | as it is | 1 | 0 |
| 119.88 Hz | 6 ms more | 2 to 5 | 0 |

Two runs of the loop before lost over 400 in their minute, and others
under the same settings none of that: it depends on where the clock and
the refreshes start.

## How it decides

`frame_pace` is asked before each turn of the loop (`paced_frames`,
`src/core/frame_loop.c`) and answers with one of four: a frame, shown; two, the
first unshown; the same picture presented again; or a millisecond's wait.
It knows neither SDL nor the time, so `tests/test_frame_pace.c` runs it
against simulated displays.

- **What a frame stands.** `platform_refresh` gives the display's refresh
  as the system tells it, asked anew after the window's events. A frame
  stands one refresh at 59 to 61 Hz (and where nothing is told: a
  console's or a phone's 60), two at 119 to 121, up to four at 240
  (`frame_pace_stands`). Between its refreshes the picture is presented
  again, and the display holds the loop to its beat.
- **When a frame may begin.** A present returns a millisecond early or
  late on a machine with other work. Once the picture has had its
  refreshes nothing but the next frame can be due, so it begins up to a
  quarter of a frame early. Held to a millisecond there, the loop waited
  on the clock now and then, took the display for one that does not pace
  it, and at 120 Hz pictures stood one refresh and three again.
- **What is let go.** Where eight frames in turn stood as long as each
  other, with no wait on the clock, the display paces the game, and up to
  1.5% of a frame is let go at each: a display of 59.1 to 60.9 Hz runs the
  game at its own speed, a frame to a refresh, for as long as it is
  played. A refresh missed by a long frame is let go over the next second
  the same way. The sound makes up for what a hitch took at once
  (`frame_pace_lost`; [The core's sound](emulation/core-sound.md), After a
  hitch).
- **What is caught up.** Three frames behind, one is played unshown, as
  before, for a phone too slow to show them all or a 50 Hz display. Two
  frames are timed against one, three times in turn. Where playing one
  unshown wins no time, the next 8 frames are all shown and both are timed
  anew, then the next 32, 128 and 240 (four seconds). Until 23 December
  2026 it was four seconds at once, and wrong in two cases: the frame alone
  was timed before the game fell behind, often in a scene that cost less,
  and a hitch can fall into one of the two. In the simulation scenes of 12
  and 28 ms a frame by turns play at 58.9 frames a second instead of 48.3,
  a phone at 21 ms with a hitch every ten seconds at 59.4 instead of 54.9.
  Nothing is drawn for a frame nobody sees, neither the core's picture
  (gpSP's too since that day) nor one of ours over it. A PSP that played
  [the way into the Net](../world/home/jack-in.md) at 41 to 46 frames a
  second plays it at 54 to 57.
- **The clock alone** paces a display no whole number of refreshes fits
  (75, 90, 144, 165 Hz), one without vsync, and any display while others
  play on ([a visit to the Net Square, a shared dive or a
  NetBattle](../online/overview.md)), where nothing is let go: a hitch is
  made up for by frames played unshown, a fifth of a second of it at most.
  Until 23 December 2026 one of more than a tenth was let go whole, and in
  a NetBattle the other player's game waited for what was gone ([the late
  key](../online/arena/late-keys.md)). [Smooth
  motion](../GUIDE.md#screen) mixes frames there alone.
- **A present that returns at once** paces nothing: a display holds one
  only when its queue of them is full. Where the clock has paced half a
  second on a display that could, the picture is presented once more, and
  the queue is full from there on.

A browser's page is called once a refresh and told no rate, so there the
frames that stood alike say what a frame stands.

A frame that lasts longer makes as much more sound (`P.slow`,
`src/emu/emu_sound.c`): at 59.94 Hz 0.1%, a pitch 1.7 cents lower, and
the sound's ring stays as full as before ([The core's
sound](emulation/core-sound.md)). The share is known within a few frames
of the display pacing the loop, at the start and after each online visit:
averaged over two seconds from nothing, it left the ring dry for a
moment at 59.1 Hz.

## What is left

- A display told wrong. An iPhone told as 120 Hz that shows an app 60
  pictures a second is even all the same (the test holds it). One told as
  60, or not told, that runs at 120 is paced by the clock, as before.
- A refresh missed at 120 Hz. The loop waits for each refresh there now, so
  one the display misses holds the game and can be heard, as it always
  could at 60 Hz: in the simulation, with the display standing still for 4
  to 40 ms about every five seconds, 9 cracks a minute on a desktop's ring
  where there was 1, and 5 on a handheld's where there was half of one. It
  is the other side of 10 pictures a minute that stand too long or too
  short instead of 24.
- The clock's pace at 90 or 144 Hz shows a frame for one refresh or two
  in turn, as it has to: smooth motion is for that.
- A frame's work that ends right on a refresh, where the picture stands
  several: 8 ms at 120 Hz on a display that takes no present ahead of the
  one it shows, or at 240 Hz on one that takes one. In the simulation it
  comes a refresh early or late by turns there, more often than by the
  clock. SDL takes one ahead on the systems read for this (Wayland,
  KMSDRM, Direct3D 11), and a computer with a 240 Hz display makes a
  frame in a fraction of that.

## To look at it on a player's machine

The [frame log](../devtools/frame-log.md) says each second how many
frames were never shown, the display's refresh as told, and how much
longer a frame lasts than a 60th. The display's rate is printed once as
the game starts (`display: 59 Hz`).
