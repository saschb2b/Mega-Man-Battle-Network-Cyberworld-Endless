---
type: Design
title: "The Data Capsule"
description: "The small box at the picture's top centre (`src/director/capsule.c`): the run's song and its player, and each passing notice in turn, from a saved run to a new Emblem or a virus come to the Den. What it shows, what opens it, its turns, its place and why it is shaped so."
tags: [game, pet, ui]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-23T07:14:05Z }
sources:
  - resource: src/director/capsule.h
  - resource: src/director/capsule.c
  - resource: src/director/capsule_draw.c
  - resource: src/director/capsule_player.c
  - resource: https://developer.apple.com/design/human-interface-guidelines/live-activities
  - resource: https://developer.apple.com/videos/play/wwdc2023/10194/
  - resource: https://developer.apple.com/videos/play/wwdc2026/223/
---

# The Data Capsule

One small box at the top centre of the picture tells what happens and
holds what goes on. While a [song left on](pet.md#the-song-on-a-run)
plays, it rests there as a note and a level meter. News makes it grow, one
piece at a time, and it shrinks back. Its button or a tap opens it.

The owner asked for it on 22 December 2026. Another song meant START,
KeyItem and the Jukebox each time, and every notice had a place of its
own: a save's note in the top right corner, a new Emblem at the lower left
behind a held START, a virus and a new song in windows of their own, the
run's song in a box at the top. The model named was the iPhone's Dynamic
Island, with touch, and a button for the handhelds that have none.

## Its name

BN6 keeps data in a capsule. The key item `TimeCpsl` is "a time capsule
stuffed with many memories", and on the Green Area MegaMan digs for it
under the trees: at the fakes "a virus has jumped out of the capsule!!"
(verified in the text of the ROM, in bn6f's
[Green Area script](https://github.com/dism-exe/bn6f/blob/d57c1968d27452de1042eff78b5dfbf124922666/data/textscript/compressed/CompText879073C.s)
and
[key item script](https://github.com/dism-exe/bn6f/blob/d57c1968d27452de1042eff78b5dfbf124922666/data/textscript/compressed/CompText873DE4C.s)).
It is also the word for the shape. The Net's other floating data, Mystery
Data, is taken by the pickup. In the code and on the Controls screen it is
the capsule. [MeddySoul's capsules](../multirom/souls.md) on the Custom
screen are something else.

## What it shows

| Shape | Size | How long |
| --- | --- | --- |
| At rest: the song's note and its level in three columns | 28 x 15 | while the song left on plays on the map |
| A line | 15 high, as wide as its words | 150 to 240 frames |
| An alert: an icon, what it is, its name, its button over what that does | 28 high, up to 184 wide | 210 frames |
| A picture | 48 high | the virus's way home, 148 frames |
| Open: the player | 148 x 58 | until it is closed |

| News | Its words | Its button |
| --- | --- | --- |
| The run saved, or not | Run saved, Run not saved; on [the week's dive](../online/weekly-net.md#telling-a-dive-from-a-run) Dive saved, Dive not saved | opens the player |
| A CONTINUE | where it goes on from, "From the layer's start" | opens the player |
| A [request](../world/home/jobs.md) taken, and its count after a battle or a layer that moved it | ACCEPTED and its title, then its title and 1/3 | opens the player |
| The song that plays now | its title between the note and the level, once each time it changes | opens the player |
| A song found | NEW SONG and its title | PLAY: it is on at once |
| An [Emblem](meta/achievements.md#the-emblem-as-a-shortcut) | NEW EMBLEM and its name, or 3 EMBLEMS and the first one's | LOG: the Navi Log, on it |
| The goal [pinned in the Navi Log](meta/achievements.md#finding-and-earning-emblems), when its count goes up | its name and 9/13 | opens the player |
| A virus from the [BtlrCard](virus-partner.md) | BTLRCARD, then VIRUS DEN and its land | opens the player |
| [SciLab's mail](keynote.md#its-mail), once a player | NEW MAIL and The new PET, the PET ringing beside it | WATCH: the keynote |

A request's count is new with it, and a pinned goal's since 23 December
2026. Until then the player had to open the Request BBS or the Navi Log to
see whether a battle had counted.

Four things keep a place of their own. Request Clear is the payment's
scene, not a notice. A partner's recovery at home stands beside the HP it
fills. A [shared dive's](../online/shared-dive.md) band tells what the
others do while MegaMan walks. The save at a guardian's door is told in
the lower bar of the scene that has begun. Battles, area cards and
guardians stage themselves.

## Its button

| | |
| --- | --- |
| Controllers | the top face button: Y on Xbox's, Triangle on PlayStation's, X on Nintendo's. A handheld's own pad and the 3DS's are read by their labels: Y there, wherever it sits |
| Keyboard | I |
| Touch | a tap on it |

Controls has it as CAPSULE, to be put on another button or key or on none.
A `pad.ini` or `keys.ini` from before that has given its button away keeps
that, and the capsule has none until one is chosen.

Where an alert is up, the button does what the alert says. Otherwise it
opens the player, with a song on or without one. The game stands still
under it and the music goes on. It is a player for two hands: MegaMan's
own controls would fight it for the same buttons.

| In the player | |
| --- | --- |
| Left, Right and A | choose one of its five buttons and press it: the mode, back, Play or Stop, next, the list |
| L and R | the song before, the next one |
| START or SELECT | the mode: Repeat, In order, Shuffle |
| B or its own button | closes it |
| Touch | its buttons take a tap each, one beside the capsule closes it |

A song picked on a layer is on at once. At home and in the places round it
the pick is for the next run: it is heard while the capsule is open, and
the place's own music is back once it closes. Stop gives the layer its own
song. The list goes on to the whole Jukebox, and B from there back to the
map. Before a song is found it says so, and where they are.

What was held as it closes stays kept from the game until it is let go, so
the B that closes it does not run and the START that turned the mode does
not open the PET.

## Its turns

It tells one thing at a time, in the order they came. Two of a kind do not
queue: the later one takes the waiting one's place.

News waits until MegaMan is free on the map. A battle, a chat, SELECT's
map, an arrival's card, L's counts, a palette about to be announced and
Bass's lines all go first. News cut
short before it could be read comes again afterwards, whole. A line that
has waited 30 seconds is news no more and is dropped. An alert waits as
long as it takes. The small one with the song stays up beside a chat and
L's counts, since it tells nothing that would need reading.

## Its place

Two pixels under the picture's top edge, at its centre. That row holds
MegaMan's HP at the left and nothing at the right, but for a dark layer's
gauge and L's counts. There it moves between them where it fits, and into
the row under them where it does not. An alert whose name and button need
more than 148 pixels starts at the HP's edge and goes on to the right.
Open it stands at the centre over the darkened field.

A finger may land 8 pixels beside it or under it. With the touch controls
shown, its place opens the player even while nothing is there. MENU stood
at the top centre on some layouts and moved under R for it
(`src/core/touch_layout.c`).

## Its motion

The box runs on a spring (`STIFF`, `DRAG`): a touch past its new size and
at rest within a third of a second. The words follow the box. What goes is
gone in 4 frames, what comes begins 3 frames after the box has started and
is up 6 frames later. The note stays at the left end and the level at the
right end from the smallest shape to the open one, so it reads as one
thing that grows. With nothing up it falls in from above the picture as a
drop, and leaves the same way.

## Why it is shaped so

Apple's [guidelines](https://developer.apple.com/design/human-interface-guidelines/live-activities)
ask for what can be read at a glance, the same relative placement of the
parts in every size, contents that sit snug and concentric in the shape,
and buttons for essential things alone, such as playing and pausing music.
Those four hold here too: one line or one alert, the note and the level in
their places, rounded ends, no button but in the open player and one on an
alert.

Four things differ, for reasons of the game:

- **It has no black.** The phone's pill hides a camera. This one is a
  piece of the PET, so it has [the PET's look](../design/): navy, a cyan
  edge, its letters.
- **It is not always there.** A 240-pixel picture shows the way north in
  that row. The capsule stays only while the player's own song plays, 28
  pixels wide.
- **A tap opens it.** On the phone a tap goes to the app and a long touch
  expands. Here the way into the whole Jukebox is its last button.
- **The edge says the kind.** Cyan for what goes on, green for good news,
  gold for something new to look at, orange for a loss.

## A new notice

A thing to know is a line: `capsule_say(name, &line, frames)`, with a mark
and a value where it has one. A thing to act on is an alert:
`capsule_post` with its icon drawn at (`CAPSULE_ICON_X`,
`CAPSULE_ICON_Y`), `capsule_alert_draw` for the rest and `act` for its
button. Its words go in `capsule_text.c`. A decision, a guardian's line
and a battle's state do not belong in it. [The part's page](../design/parts/data-capsule.md)
has the rules for its looks, and the state's `capsule` line
([Scenarios](../devtools/scenarios.md)) says what it shows.

## Checked on 22 December 2026

On the host build with BN6's ROM alone. By scenarios: the player on a
layer, at home, by touch and with no song found, and a song found
(`tests/scenarios/capsule.py`), a new Emblem, a request's count and a
virus's way home beside what brings them. By eye on whole 240 x 160 frames
of every shape. The touch controls at 720 x
480, 960 x 540 and 2400 x 1080, with MENU clear of it on each
(`tests/test_core.c`, `check_capsule_clear`). A soft reset while it is
open goes to the title, and CONTINUE goes on with the song. In the
NetCafe with a request playing, a song tried on the capsule gives the
request back.

Not on a device yet: neither a finger on a phone's glass nor the button
on a handheld's own pad, and not with a Japanese cartridge.
