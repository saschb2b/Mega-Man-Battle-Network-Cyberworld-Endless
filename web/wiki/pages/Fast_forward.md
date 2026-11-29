---
title: Fast forward
summary: Fast forward runs the game at two to four times its speed wherever nothing is decided against the clock (walking, talks, fades, a battle's opening and results) and never in the fight itself, on BN6's menus or online.
categories: Setup, Options
sources: docs/GUIDE.md, src/core/fast_forward.h, src/core/options_text.c
image: shots/fast-forward-mark.png
caption: The two orange arrows in the top right corner while it runs
infobox:
  Button: Tab or Space; right trigger or a press of the right stick; ▶▶
  Speed: 2x, 3x (the default), 4x, or Off
  Runs: On the net, in town, in chats, fades and warps, a battle's opening and results
  Never: In a fight, on BN6's menus, online, on the title
  Setting: `fast_forward` in `settings.ini`
  Since: {{v|0.15.1}}
---
**Fast forward** runs the game faster where nothing is decided against the clock: walking a [[Layers|layer]], the town and its places, chats, fades and warps, a battle's opening up to its first Custom screen, and its results from the last deletion on. The fight itself always runs at BN6's speed.

## Where it runs

| It runs | It does not |
| --- | --- |
| Walking a layer and the town | A battle, from its first Custom screen to its end, the pause with it |
| Chats, fades and warps | BN6's own menus: the PET, shops, traders, mail |
| A battle's opening and its results | Online: the [[Net_Square]], [[NetBattles]], the week's [[DeepNet]] |
| A [[Virus_Battler]]'s fight, whose viruses fight on their own | His VIRUS LIST and the placing; the title |

Where it cannot run, its button does nothing and the touch controls' **▶▶** is not there. Turned on before a battle, it waits through the fight and runs again as the results show. While it runs, two orange arrows, the PET's cursor, show in the picture's top right corner.

## Its button

Press its button to turn it on and again to turn it off: **Tab** or **Space** on a keyboard, a controller's right trigger or a press of its right stick, **▶▶** on the touch controls (beside MENU upright, beside START on its side). Held instead, it runs only while held. Held while it is on, the game slows to BN6's pace until the button is let go, for a careful walk along a walkway.

The controls screen sets its button as it sets the GBA's, on its **FAST** row, which may have none ([[Controls#The_controls_screen]]). On a DualSense its trigger clicks where it can run ([[Controls#Rumble_and_triggers]]).

## Speed

![Options' Fast forward line](shots/options-fast-note.png)

The **Fast forward** line on [[Options]]' Game page sets how fast: **2x**, **3x** (the default) or **4x**, or **Off**, where its button does nothing (`fast_forward` in `settings.ini`). A machine that cannot run the game that fast runs it as fast as it can; the New 3DS gains little.

## Sound

The music plays on at its own pace while the game runs fast, and the game takes the song up where it got to when fast forward stops. The game's sounds play fast with what is on screen, at their own pitch. `fast_music = off` in `settings.ini` plays the music faster with the game instead, at its own pitch.

## What it does not change

The run's rules are the same with it or without. Random battles come as often per step, every reward is the same, and the run's minutes count the game's own time, so the week's DeepNet ranks a dive alike either way. A controller does not rumble while it runs.

## History

- {{v|0.15.1}}: fast forward, outside the fight.
- {{v|0.16.0}}: its trigger's click on a DualSense.
- {{v|0.24.0}}: the music keeps its own pace while it runs.
