---
title: Controls
summary: The buttons and keys Cyberworld Endless is played with on each system, what each does in a run, and how to change them: the controls screen, the touch controls, rumble and a DualSense's triggers.
categories: Setup, Options
sources: docs/releases/v0.26.0.md, docs/releases/v0.25.0.md, docs/GUIDE.md, docs/game/fidelity.md, docs/code/core.md, docs/engine/settings-screens.md, src/core/options_text.c, src/core/controls.c, src/core/touch.c, src/core/feel.c, ps4/README.md, psp/README.md, vita/README.md
redirects: Keys, Rumble
image: shots/controls.png
caption: The controls screen, a controller's tab
infobox:
  Buttons: The GBA's ten, fast forward and the Data Capsule
  Keyboard: W A S D, J, K, Q, E, Enter, R
  Changed in: [[Options]] › Game › Controls
  Kept in: `pad.ini`, `keys.ini`, `touch.ini`
---
The **controls** of Cyberworld Endless are the Game Boy Advance's buttons, and BN6 plays with them as it always has; the game adds two of its own, for [[Fast_forward|fast forward]] and the [[Data_Capsule]]. A keyboard starts with the layout of Capcom's PC version, a controller with its own buttons, a touch screen with buttons drawn on it, and all three can be changed.

## Defaults

| Button | Keyboard | Also | Controller |
| --- | --- | --- | --- |
| D-pad | W A S D | Arrow keys | D-pad, left stick |
| A | J | X | A (on a Nintendo pad, the button marked A) |
| B | K | Z | B |
| L | Q | | Left shoulder, left trigger |
| R | E | | Right shoulder |
| Start | Enter | Keypad Enter | Start |
| Select | R | Backspace | Back (Minus) |
| Fast forward | Tab | Space | Right trigger, a press of the right stick |
| Data Capsule | I | | Y (Triangle on a PlayStation pad, X on a Nintendo one) |

The keyboard's layout is the one the Legacy Collection uses on a PC: the left hand moves and opens the Custom screen, the right hand uses chips and the buster. Keys are positions, not letters, so on an AZERTY keyboard MegaMan moves with Z Q S D.

F11 or Alt+Enter switches to fullscreen, kept for the next start. Escape twice quits; on a controller, holding Back and Start for a second, twice, quits, whatever they are set to. Two Joy-Cons are one controller, on a phone too; one alone is a small one held sideways. The consoles play on their own buttons: on a Switch the button marked A is A, and on a PS Vita, a PSP, a PS4 and a PS5 Cross is A and Circle B.

A controller SDL has no layout for (an 8BitDo Micro on a PC, or a pad a browser does not know) is read as it is: its hat and first stick move, its first two buttons are A and B, and the controls screen names its buttons by number (**Btn 1**), so each can be given its GBA button there.

## What the buttons do

BN6's own uses are unchanged. What a run adds:

| Button | In the net | In battle |
| --- | --- | --- |
| A | Talk, open Mystery Data; from a step or two off with [[#A's_reach]] on Wide | Use a chip |
| B | Run (walk, with Run on Always); in a chat, hold to fast-forward the text | Fire the buster |
| L | Ask MegaMan where you are and what is ahead; the layer's Mystery Data counters show at the top right for a few seconds | Open the Custom screen; on it, try to run (never from a [[Guardians|guardian]]) |
| R | Jack in at Lan's PC; in [[Lan's_HP]], jack out | Open the Custom screen; on it, describe the chip or Cross under the cursor |
| Start | Open the [[PET]] | Pause |
| Select | The map of the [[Layers|layer]] so far: a press opens and closes it, or it shows while held | On the Custom screen, hide it to see the field |

MegaMan walks as in BN6: a single direction goes straight across the screen, and two together (like Down+Left) go along a walkway. Nothing lines him up or slides him onto a path ([[Fidelity]]).

On the title, Select opens [[Options]], L (Q on a keyboard) opens SAVES ([[Saves]]) and R the [[ROMs_screen|ROMs screen]]; the small line by the menu names each key as it is set.

### Running

![Options' Run on Always](shots/options-run.png)

As BN6 has it, MegaMan and Lan run while B is held. A player who holds B for the buster in battle may rather not hold it on the field too: Options' **Run** line, on its Game page, turns between **Hold B**, BN6's way, and **Always**, where they run with no button held and B held walks, on the net and in the real world alike. A battle, a menu, a chat and the PET keep B as they always do, and the run itself is BN6's own either way. In the file it is `run = hold_b` or `run = always` ([[Options#The_file]]).

### A's reach

As it comes, A answers on the net as in BN6: it talks to the Navi and opens the Mystery Data MegaMan faces and touches. Options' **A's reach** line, on its Game page, turns between **BN6** and **Wide**. On Wide, A turns MegaMan to the Navi or Mystery Data near him, or walks him up to one a step or two before him, for a player who would rather run through a layer than line up with each thing. It never reaches over a gap or off a ledge: there he walks, as in BN6. The real world is BN6's either way. In the file it is `reach = bn6` or `reach = wide` ([[Options#The_file]]).

### Soft reset

**A+B+Select+Start** together, as mapped, returns to the title, in a battle too, and saves nothing: **CONTINUE** takes the run up at its last checkpoint, and what came after it is lost. To leave a run and keep where MegaMan stands, use Options' **Return to title** ([[Options#Game]]).

## The controls screen

![A slot waiting for its new button](shots/controls-remap.png)

Options' **Controls** opens the controls screen, on every system but the New 3DS, whose buttons are its own. [[Options]] itself opens from **OPTIONS** on the title's menu, or from **Options** in the PET's menu in a run. It has a tab for the controller and, on a PC or in a browser, one for the keyboard: L and R (Tab on a keyboard) switch them.

Each GBA button has a row with a **MAIN** and an **ALSO** slot: choose a slot and press the button or key wanted there. A button that another GBA button had moves over, the two swapping where that one would be left with none, and the line under the rows says what moved. X (Backspace or Delete on a keyboard) clears a slot, though every GBA button keeps one. The dot at each row's end lights while its button is pressed, so a map can be tried before it is kept. Fast forward and the Data Capsule have a row too, **FAST** and **CAPSULE**, which may be left empty.

| Line | What it does |
| --- | --- |
| **D-PAD** | Asks for the four directions in turn, each a button, a stick, a hat or a key |
| **A and B** | Presets: as labeled; **B on X**, left of A as on the GBA (Square on a PlayStation pad; a Nintendo pad has its B there already); A and B swapped |
| **Set all** | Asks for every button in turn, for a pad laid out its own way; waiting skips one |
| **Defaults** | Brings the tab's device back as it came |
| **Done** | Asks for a press of the new A to keep the changes: without one within ten seconds, the old ones stay |

The screen itself always takes the controller's own A, B and D-pad, the keyboard and taps, whatever the buttons are set to. Nintendo's pads keep their buttons apart from the others', as their A sits where the others' B does.

### The files

The screen writes `pad.ini` and `keys.ini` in the data folder ([[Saves#Where_saves_are_kept]]), made with the defaults on the first start. By hand they set the sticks too. `pad.ini` names a controller's buttons as SDL does (`a`, `leftshoulder`, `lefttrigger`, `-lefty`), and those of a controller read as it is under `[joystick]`, as SDL's mappings name a joystick's: `b0`, `h0.1` (its hat up), `-a1` (its second axis one way). They stay on each device: a save file carries no controls.

## Touch controls

![The buttons under the picture on a phone held upright](shots/phone-upright.png)

A touch screen shows the buttons on it from its first touch (a Steam Deck's too), until a key or a controller is used again. The D-pad takes diagonals where MegaMan walks, as the net's walkways run along them, and four directions in battles and menus. **▶▶** is fast forward's.

Their **MENU** button pauses the game and opens their menu:

| Line | What it does |
| --- | --- |
| **SIZE**, **OPACITY** | Of all the buttons |
| **HAPTICS** | A tick under the thumb, on Android and in browsers that can |
| **OPTIONS** | The game's Options: the controls screen, the sound and the rest |
| **EDIT LAYOUT** | Tap a button to choose it, drag it where the thumb wants it, pinch it or drag a corner to size it, give it its own opacity, or take a preset: **DEFAULT**, **LEFT-HANDED**, **COMPACT**, and **LARGE** where the screen has room. **DONE** keeps it, **CANCEL** leaves it as it was |

The phone upright and on its side keep an arrangement each, in `touch.ini` in the data folder.

On a handheld with a touch screen and its own buttons, Options › Game › **Touch controls** **Off** keeps them away while a controller is connected or the keyboard plays (`touch_controls = off` in `settings.ini`). A phone with neither still shows them at a touch, so it can always be played.

## Rumble and triggers

A controller rumbles on the beats of a fight: when MegaMan is hit (harder the more of his HP it takes), when his buster's charge is full and when the charged shot fires, on a counter's Full Synchro, when a virus is deleted (a Navi longer), as he takes [[Beast_Out]] or a [[Crosses|Cross]], at his own deletion, and as he jacks in. His own attacks are felt as they sound: the rumble follows BN6's sound of each one as it plays, so a buster shot is a short tick, every bullet of a Vulcan its own, a sword a swing and a Cannon a blast with its tail. The enemies' attacks are felt only when they hit him. Each beat comes with what the screen and the sound already show, so turning it off loses nothing. Nothing rumbles while fast forward runs or online.

On a PS5 DualSense the adaptive triggers click where a pull does something. Once the Custom gauge is full, the trigger that is L or R resists and gives way halfway, as the press opens the Custom screen. Where fast forward can run, FAST's trigger has a lighter click like a switch. Elsewhere both pull free. By default L2 is L and R2 is FAST; the controls screen moves them, and the clicks follow.

Options' Audio page sets both: **Vibration** (**Strong**, **Medium**, the default, **Weak** or **Off**; `vibration` in `settings.ini`) and, while a DualSense is the controller in use, **Trigger effects** (**On** or **Off**; `trigger_effects`).

| Case | What holds |
| --- | --- |
| Where | The Linux builds (a Steam Deck's own controls too), Windows, macOS and iOS rumble a controller, iOS without the trigger effects. A [[PortMaster]] handheld and the Switch rumble where their SDL drives the motor (untested). Android, the browser and the 3DS do not yet; the PS Vita has no motor |
| Bluetooth or USB | A DualSense rumbles and clicks either way. Over Bluetooth the game asks SDL for the controller's full reports, which it keeps until it is turned off; on Windows, a game reading it through DirectInput afterwards may need the controller turned off and on again |
| Steam | With Steam Input on for the game's shortcut, the game sees Steam's own controller in the DualSense's place. Rumble still gets through, the trigger effects do not: turn Steam Input off for the shortcut (its Properties, Controller) or start the game outside Steam |

## History

- {{v|0.1.0}}: the keyboard's layout of Capcom's PC version, and controllers.
- {{v|0.3.0}}: touch controls.
- {{v|0.9.0}}: the controls screen.
- {{v|0.12.0}}: the soft reset returns to this game's title.
- {{v|0.15.1}}: fast forward's button.
- {{v|0.16.0}}: rumble, and a DualSense's adaptive triggers.
- {{v|0.25.0}}: Run in Options lets MegaMan and Lan run without holding B.
- {{v|0.26.0}}: A’s reach defaults to BN6. Wide keeps the longer reach.
- {{v|0.30.0}}: the [[Data_Capsule]]'s button. Prompts use the words printed on a PS3's or PS5's controller, a PSP and a Vita.

## Gallery

![The controls screen](shots/controls.png)
![The KEYBOARD tab](shots/controls-keyboard.png)
![The touch controls](shots/touch.png)
![The touch controls' MENU: size, opacity, Options and EDIT LAYOUT](shots/touch-menu.png)
![Options' Touch controls line](shots/options-touch.png)
![Options' Vibration line](shots/options-vibration.png)
![Options' Trigger effects line](shots/options-triggers.png)
