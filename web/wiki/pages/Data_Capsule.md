---
title: Data Capsule
summary: The Data Capsule is the small box at the top of the screen. It tells the news of a run, from a save to a new Emblem, and opens into a player for the song left on from the Jukebox.
categories: PET, Options
sources: docs/GUIDE.md, docs/game/data-capsule.md, docs/game/pet.md, src/director/capsule.c, src/director/capsule_player.c
redirects: Capsule, Notifications, Now_playing
image: shots/ui-player.png
caption: Open on a layer, a song playing
infobox:
  Kind: Notices, music player
  Button: Y (Triangle on a PlayStation pad, X on a Nintendo one), I on a keyboard, or a tap on it
  Where: On the net, in [[Lan's_HP]] and in town
  Set in: [[Options]] › Game › Controls
  Since: {{v|0.30.0}}
---
**The Data Capsule** is the small box at the top of the screen. It tells what has happened while MegaMan walks, one thing at a time, and opens into a player for the run's song, without a way through the [[PET]].

## What it tells

| News | What it shows | Its button |
| --- | --- | --- |
| The run was saved | "Run saved", or "Run not saved". On the week's [[DeepNet]] "Dive saved" | Opens the player |
| CONTINUE | Where the run goes on from | Opens the player |
| A [[Jobs|request]] taken, or a battle or a layer that moved it on | Its title and its count | Opens the player |
| A song found in [[Mystery_Data]] | NEW SONG and its title | Plays it on the run |
| The run's song changes | Its title | Opens the player |
| An Emblem earned | NEW EMBLEM and its name | Opens the [[Navi_Log]] on it |
| A virus that joins the BtlrCard | Its way home to the [[Virus_Den]] | Opens the player |
| SciLab's mail about the new PET, until it has been watched | NEW MAIL and The new PET | Starts [[SciLab's_keynote|the keynote]] |

News waits until MegaMan is free: a battle, a chat, the layer's map and the card that names a [[Layers|layer]] go first. Nothing is lost once it has gone by. The song is in the [[Jukebox]], the Emblem in the Navi Log and the virus in the Den.

## The song's note

![A song on, the capsule at rest](shots/ui-run-song.png)

While a song left on in the Jukebox plays on a layer, the capsule rests at the top as a note and a small level meter. It grows with news and shrinks back to the note. With no song on and no news it is not there; its button opens it all the same.

## The player

MegaMan waits while the capsule is open, and the music plays on.

| Key | Does |
| --- | --- |
| Left, Right and A | Pick one of its five buttons and press it: the mode, the song before, Play or Stop, the next song, the whole Jukebox |
| L, R | The song before, the next one |
| START or SELECT | Turn the mode: Repeat, In order, Shuffle |
| B or its own button | Closes it |

On a touch screen each of its buttons takes a tap, and a tap beside the capsule closes it.

On a layer the song picked plays at once. In Lan's HP and in town it is picked for the next run and heard while the capsule is open. **Stop** gives the layers their own music back.

## Its button

The controls screen has a **CAPSULE** row for it, which may be left empty ([[Controls#The_controls_screen]]). Where the button had been given to something else before the capsule came, it stays with that, and the capsule has none until one is picked there.

## History

- {{v|0.30.0}}: the capsule and its player.

## Gallery

![A new Emblem](shots/ui-emblem.png)
![A virus on its way to the Den](shots/ui-joins.png)
