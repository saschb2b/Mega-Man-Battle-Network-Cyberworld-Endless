---
title: Options
summary: Options holds every setting of Cyberworld Endless on three pages, Display, Audio and Game, opened from the title's menu or the PET's in a run; this page lists each line, its choices and where it is explained.
categories: Setup, Options
sources: docs/releases/v0.27.0.md, docs/releases/v0.26.0.md, docs/releases/v0.25.0.md, docs/GUIDE.md, docs/code/core.md, docs/engine/settings-screens.md, src/core/options.c, src/core/options_text.c, src/core/display.c
redirects: Settings
image: shots/options.png
caption: Options over the title
infobox:
  Opens: OPTIONS on the title's menu (Select there too); Options in the [[PET]]'s menu; OPTIONS in the touch controls' menu
  Pages: Display, Audio, Game
  Availability: Varies by system and whether a run is open
  Kept in: `settings.ini` in the data folder
  Since: {{v|0.14.1}}
---
**Options** holds the game's settings, a press away wherever the player is. It has three pages, **Display**, **Audio** and **Game**. The available settings depend on the system and whether a run is open.

## Opening it

The title's menu has an **OPTIONS** line under NEW GAME and CONTINUE, and Select there opens it too. In a [[Run|run]] the PET's menu (Start on the map) has **Options** in the place BN6 gives Comm, which a run never used; the game waits under it, and B brings the player back to the PET where they were. On a phone or tablet the touch controls' menu has **OPTIONS** as well.

## Using it

![The Display page: a battle of BN6's own plays beside the line's note](clips/options-live.gif)

The pages are tabs across the top of the list, the one shown lit green. **L** and **R** turn from one to the next, as the Library turns its own, and a tap on a tab opens it. Left and Right turn a line's value, which is kept at once; A does too, or opens the line's own screen. B leaves, and Options opens again on the page and line it was left on. The box under the list says what the line under the cursor does as it stands.

**START** (or a tap on START:DEFAULT) puts a page's lines back as they came, after a Yes. Fullscreen, Controls, Touch controls, Statistics, Updates and Discord stay as they are set: on the Game page it is Fast forward, Run, A's reach and Real-Op HUD that go back.

On the Display page, a battle of BN6's own plays beside the note, through every Display setting as it stands: turn a line and the battle changes at once ([[Display#The_scene_beside_the_lines]]).

## Display

How the picture is shown. [[Display]] explains each line.

| Line | Choices | As it comes | Shown |
| --- | --- | --- | --- |
| **Fullscreen** | On, Off | As last left | [[Windows]], [[macOS]], [[Linux]] |
| **Scale** | Auto, Integer, Fill, Stretch | Auto | Everywhere but the [[Browser|browser]] |
| **Smooth motion** | On, Off | Off | Everywhere but the [[New_3DS]] |
| **Colour correction** | Off, GBA, VBA, DS, PSP | Off | Everywhere |
| **Frame blending** | Off, Simple, Smart, LCD, LCD fast | Off | Everywhere |
| **LCD 3x** | On, Off | Off | Everywhere but the New 3DS |
| **Depth lighting** | On, Off | Off | Everywhere but the New 3DS, the [[PS_Vita]] and the [[PSP]] |
| **3D depth** | On, Off | On | The New 3DS, in Depth lighting's place |

## Audio

What is heard, and what a controller lets the hand feel. [[Sound]] explains the first five lines, [[Controls#Rumble_and_triggers]] the last two.

| Line | Choices | As it comes | Shown |
| --- | --- | --- | --- |
| **Music** | 10 down to 1, Off | 10 | Everywhere |
| **Effects** | 10 down to 1, Off | 10 | Everywhere |
| **Output** | Speakers, Headphones, Mono | Speakers | Everywhere |
| **Sound** | GBA, Soft, mGBA | GBA | Everywhere |
| **BN5 music** | DS, GBA | DS | With a [[Sound#BN5's_music_from_the_GBA|GBA version of BN5]] beside the three ROMs |
| **Vibration** | Strong, Medium, Weak, Off | Medium | Where a controller can rumble |
| **Trigger effects** | On, Off | On | While a DualSense is the controller in use |

## Game

The rest: the buttons, the pace, and what the game sends or shows of itself.

| Line | Choices | As it comes | Shown | Explained in |
| --- | --- | --- | --- | --- |
| **Update to** a version | A opens the update box | | On the title, once a newer version is found | [[Updates]] |
| **Controls** | A opens the controls screen | | Everywhere but the New 3DS | [[Controls]] |
| **Touch controls** | Auto, Off | Auto | Where there is a touch screen | [[Controls#Touch_controls]] |
| **Fast forward** | 2x, 3x, 4x, Off | 3x | Everywhere | [[Fast_forward]] |
| **Run** | Hold B, Always | Hold B | Everywhere | [[Controls#Running]] |
| **A's reach** | BN6, Wide | BN6 | Everywhere | [[Controls#A's_reach]] |
| **Real-Op HUD** | Detailed, Simple | Detailed | Everywhere | [[Link_Relay]] |
| **Saves** | A opens SAVES | | On the title | [[Saves]] |
| **ROMs** | A opens the ROM picker | | On the title where the picker is available | [[ROMs_screen]] |
| **Statistics** | On, Off; A asks again | The first start's answer | Where the game can send them | [[Anonymous_statistics]] |
| **Updates** | On, Off | On | Where the game looks for a newer version | [[Updates#Turning_the_look_off]] |
| **Discord** | On, Off | On | Windows, macOS, Linux | [[Discord_presence]] |
| **Return to title** | A asks, then leaves the run | | In a run | Below |

### Return to title

In a run, the Game page ends with **Return to title**. It asks first and says where the run is saved (where MegaMan stands when he is free to move, as a quit saves it), then shows the title's menu: **CONTINUE** takes the run up there, and SAVES and the ROMs screen are a button away ([[Saves#When_a_run_is_saved]]). The [[Net_Square]] has its own Leave instead.

## The file

Every line is also a line of `settings.ini` in the data folder ([[Saves#Where_saves_are_kept]]), made on the first start with a comment over each line, and read at each start. A few settings are there alone, with no line in Options:

| Line of `settings.ini` | What it sets |
| --- | --- |
| `low_pass = 60` | The level of mGBA's Audio Filter, 5 to 95, while Sound is mGBA ([[Sound#The_filter]]) |
| `fast_music = off` | The music faster with the game while fast forward runs |
| `frame_log = on` | A line a second of the frames' times in `log.txt`, for a report ([[Troubleshooting]]) |

Settings stay on each device: a save file carries none of them.

## History

- {{v|0.14.1}}: Options in the PET's look, with Scale's Fill and Stretch and Sound's Soft.
- {{v|0.15.0}}: Music and Effects.
- {{v|0.15.1}}: Fast forward.
- {{v|0.16.0}}: Vibration and Trigger effects.
- {{v|0.19.0}}: Colour correction, Frame blending, LCD 3x; Music and Effects in ten steps, Output.
- {{v|0.21.1}}: Depth lighting.
- {{v|0.22.0}}: Updates, and the New 3DS's 3D depth.
- {{v|0.22.1}}: Return to title.
- {{v|0.23.0}}: Discord.
- {{v|0.25.0}}: Run, for running on the field with no button held.
- {{v|0.26.0}}: A’s reach can be set to BN6 or Wide.
- {{v|0.27.0}}: Real-Op HUD, plus Saves and ROMs on the title’s Game page.
- {{v|0.30.0}}: BN5 music, once a GBA version of BN5 is there.

## Gallery

![The Display page](shots/options-display.png)
![The Audio page](shots/options-audio.png)
![Saves and ROMs on the Game page at the title](shots/options-saves-roms.png)
![Run on Always](shots/options-run.png)
![Options in the PET's menu](shots/pet-options.png)
![Return to title asks first](shots/options-return-ask.png)
