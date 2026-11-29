---
title: Glitch layer
summary: The Glitch layer is a rare side layer behind an exit pad that glitches, which comes apart the more of its data MegaMan takes and holds a copy at its heart that fights as three guardians in one battle.
categories: Events
sources: docs/game/glitch-layer.md, docs/game/tournament.md, docs/GUIDE.md, src/core/run_glitch.c
redirects: Glitch_layers, Glitch_copy
image: clips/glitch-layer.gif
caption: The floor of a Sky layer flips to other areas' looks and back
infobox:
  Kind: A side layer
  Comes: The second row at the exit pad of an act's first layer: acts 2 and 3 of the short net, 2 to 5 of the [[Endless_Net|endless net]]
  How often: One run in three, never twice in a run
  Needs: Nothing; other games' ROMs add their areas to its looks
  Pays: Data from up to two acts deeper; a pick of the copy's Navi chips
  Since: {{v|0.20.0}}
---
The **Glitch layer** is a rare side [[Layers|layer]] behind an exit pad that glitches. It is a layer of its area like any other, but it comes apart the more of its [[Mystery_Data]] MegaMan takes: other areas' looks flip onto the same floor, its battles grow harder and its data richer, and at its heart stands a copy that fights as three [[Guardians|guardians]] in one battle. One [[Run|run]] in three holds one.

## Where it stands

The run's seed decides whether a run holds a Glitch layer and on which act: the first layer of act 2 or 3 in the short net, of acts 2 to 5 in the endless net. In its act it takes the place of the act's other risked layer at that exit pad. It never stands on a dark layer ([[Liberation_Missions]]) or on a guardian's. The Glitch switch on the EXTRAS page of the run's setup leaves it out.

The act of a run's Glitch layer holds no [[Tournament|tournament]]: two set pieces of several Navis in one act would be one idea twice.

## The warp

![The pad switches between three pads under BN6's mosaic](clips/glitch-warp.gif)

The way in is the exit pad of the act's first layer ([[Layers#The_way_on]]). Where a Glitch layer waits behind it the pad glitches: every three to seven seconds it tears sideways for a few frames and comes back as another of three of BN6's floor pads under BN6's sprite mosaic.

Stepping on it opens the ROUTE screen. The first row is the act's second layer as it is. The second is the Glitch layer in its place: "???" for a name, its letters breaking up now and then, a torn square before it, and its price in gold, no shop and no heal. MegaMan senses it and names nothing ("W-Whoa... Lan,this one's wrong.", "It keeps changing! Like it can't decide..."), and says where its exit leads. The row takes him to a Glitch layer of the same area, whose exit leads to the guardian's layer. So the choice is the act's second layer with its dealer and heal, or the Glitch layer.

Before this the warp was a pad of its own on a short spur, asked at A, and its layer came on top of the act's three.

## How it comes apart

The Glitch layer is a fresh layout with what any side layer holds: its services at their usual odds, its locks and secrets, and an exit pad that is open from the first step. Its stage is the share of its Mystery Data taken, and it never falls. The data lie at the ends of its detours, so each one taken is a choice: a better find, a worse glitch.

| Stage | Reached at | Its look | Its battles |
| --- | --- | --- | --- |
| 0 | Arrival | The layer's own; now and then a band of rows torn sideways | The layer's own |
| 1 | The first data | Tears more often; blocks of the picture slipped by a tile | As before |
| 2 | 30% of the data | Flips: the whole floor in another area's look for a moment, under BN6's mosaic in and out | Each battle a group of any area's or net's viruses ([[Encounter_groups]]) |
| 3 | 55% | Flips longer and more often | An act deeper |
| 4 | 80% | A flip every second or two | An act deeper |

A flip is BN6's own renderer at work: the engine writes another area's tiles and colours over the floor as it stands, and the frame between, one area's map read with the other's tiles, is the corruption a GBA really shows. MegaMan, the Navis and the walls never change. The looks are up to three other [[Areas|areas]] of the run, BN5's among them where its ROM is read. While a look is on the floor the music drags, the sky turns with the floor, and from stage 3 a flip opens on a stall of a few frames.

Its data hold what a deeper layer's would, by how far off the way they lie: on the way the layer's own, on a detour an act deeper, at a detour's far end or behind a [[Set_pieces|set piece]]'s lock two acts deeper.

## The copy

![The copy standing as SpoutMan](shots/glitch-copy-spoutman.png)

A run's guardians are the Nest's copies. At the Glitch layer's heart, the farthest end of its detours, stands one that went wrong: copies written over each other. Within fourteen panels of it the glitches come up to twice as often, a warmer and colder that leads there, and its body glitches between its forms' bodies, so the fight is shown before it is chosen. It never moves and never blocks the exit. Talked to, it names the three chips its data holds and asks.

Its fight is one BN6 battle with up to three forms, one after another on the same panel:

- **One pool of HP**, one and a half times what the act's guardians have, a share a form. When a form's share is gone it glitches out in BN6's sprite mosaic and the next arrives as BN6 brings a Navi into a fight under way. There is no Custom screen between forms.
- **The forms** are the guardians the run has beaten, the last first, then the one that last deleted MegaMan in any run, then guardians of areas the run did not take. They are BN6's own Navis alone: never a [[Super_bosses|super boss]], and never the act's guardian ahead.
- **A form's leftovers:** what a form owns (DiveMan's torpedo launcher) ends as it glitches out; shots already in the air finish their flight.

It is a battle like any other: MegaMan can run from it, and [[Deletion|deleted]] there, the run is over.

### Its prize

Deleting the last form wins a pick of one of its forms' Navi chips, a version above what the act's guardians are fought at (SP at most), in the [[Folder|folder]]'s codes. B leaves them with the copy, which logs out once one is taken. With the copy deleted the glitch settles: the layer is back in its own look for good.

## Notes

- The stage is read from BN6's own data flags, so a CONTINUE keeps it.
- The first rule tried, the share of the floor walked, was dropped: a straight walk to the exit came near most of the floor and reached the late stages without a detour.
- On a New 3DS the layer keeps two other looks, not three.

## History

- {{v|0.20.0}}: the Glitch layer.
- {{v|0.22.0}}: glitchier towards its heart; the music drags and the sky flips with the floor; the copy's body glitches between its forms.

## Gallery

![The floor flipped to another area's blocks over the Sky's backdrop](shots/glitch-flip.png)
![GLITCH DATA: the deleted copy's pick of three Navi chips](shots/glitch-pick.png)
![A form deleted, the next arrives on his panel](clips/glitch-copy.gif)

## See also

- [[Liberation_Missions]], the dark layer chosen at a fork
- [[Tournament]], three Navis in a row in an act's arena
